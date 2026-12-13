/* @unit 0c0e79f4-0c0e8190 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_stage.h"
/* Controller-linked stage pieces: notify-and-show helper, landing probe, a piece that follows the stage
   controller and rises away, one that follows a paired controller and waits for its partner, one that bounces
   and blinks, one that sinks, the reset handler and the dispatcher by piece mode. */
typedef Vec3 Vector;
typedef ModelPart Sprite;
typedef struct Stage {
    char pad000;
    signed char player; /* 0x001 */
    signed char index; /* 0x002 */
    signed char pair; /* 0x003 */
    char pad004[20 - 4];
    signed char phase; /* 0x014 */
    signed char sub; /* 0x015 */
    char pad016[28 - 22];
    short timer; /* 0x01c */
    char pad01e[40 - 30];
    Vector pos; /* 0x028 */
    struct {
        int x, y, z;
    } rot; /* 0x034 */
    char pad040[76 - 64];
    Vector vel; /* 0x04c */
    char pad058[4];
    float base_y; /* 0x05c */
    char pad060[168 - 96];
    signed char visible; /* 0x0a8 */
    char pad0a9;
    signed char f170, f171; /* 0x0aa */
    char pad0ac[192 - 172];
    int nchild; /* 0x0c0 */
    Sprite *child[24]; /* 0x0c4 */
    char pad124[294 - 292];
    signed char shadow; /* 0x126 */
    char pad127[298 - 295];
    short sound[3]; /* 0x12a */
    char pad130[306 - 304];
    signed char landed; /* 0x132 */
    char pad133[352 - 307];
    float hp; /* 0x160 */
    char pad164[1052 - 356];
    unsigned char kind; /* 0x41c */
    signed char mode; /* 0x41d */
    char pad41e[2];
    short max_hp; /* 0x420 */
    char pad422;
    signed char f1059; /* 0x423 */
    signed char f1060; /* 0x424 */
} Stage;
typedef struct KindInfo {
    signed char sound;
    char pad01[7];
    short hp; /* 0x08 */
    char pad0a[52 - 10];
} KindInfo;
extern StageControl stage_control;
extern short stage_control_timer;
extern KindInfo item_definition_anims[];
extern int common_model_bank;
extern short stage_piece_pair_delays[];
void object_destroy_and_unlink(Stage *);
int item_apply_model_and_clear_masks(Stage *, int);
void item_enter_state(Stage *, int, int);
int round_is_active_stage_three(void);
int model_bank_update_object_bounds(Stage *, int, int);
void vector3_subtract(Vector *, Vector *, Vector *);
float vector3_length(Vector *);
void audio_send_indexed_command_pair(int, Vector *);
int collision_region_find_by_kind(Stage *, int);
int collision_body_rising(Stage *);
float math_sin_angle16(int);
void smoke_puff_spawn_rgb_single(Vector *, float, float, float, float);
void item_animation_flags_clear(Stage *);
void item_dispatch_ground_motion(Stage *);
void item_attach_to_player_slot(Stage *);
void item_held_variant_dispatch(Stage *);
void item_recoil_arc_dispatch(Stage *);
void item_floor_anim_kind_dispatch(Stage *);
void item_floor_kind_dispatch(Stage *);

void stage_piece_notify_and_show_children(Stage *o, int event, int player)
{
    int i;

    item_enter_state(o, event, player);
    for (i = 0; i < o->nchild; i++)
        o->child[i]->active = 1;
}

int stage_piece_landing_probe(Stage *o)
{
    if (collision_region_find_by_kind(o, 2))
        return 2;
    if (collision_body_rising(o))
        return 1;
    return 0;
}

void stage_piece_follow_controller_rise(Stage *obj)
{
    Stage *owner = stage_control.controllers[16];
    obj->pos.x = owner->pos.x;
    obj->pos.z = owner->pos.z + 1100.0f;
    obj->pos.y = owner->pos.y - 70.0f;
    switch (obj->sub) {
    case 0:
        obj->timer = 15;
        obj->visible = 0;
        obj->vel.y = 0.0f;
        ++obj->sub;
    case 1:
        if (--obj->timer <= 0) {
            obj->timer = 15;
            obj->visible = 1;
            ++obj->sub;
        }
        break;
    case 2:
        obj->vel.y += 8.0f;
        obj->pos.y += obj->vel.y;
        if (--obj->timer <= 0) {
            stage_piece_notify_and_show_children(obj, 2, obj->player);
            item_apply_model_and_clear_masks(obj, item_definition_anims[obj->kind].sound);
            obj->sound[0] = 0;
            obj->sound[2] = 240;
            obj->sound[1] = -1;
            obj->shadow = 0;
        }
        break;
    }
}

void stage_piece_follow_wait_partner(Stage *obj)
{
    Stage *owner = stage_control.controllers[16];
    Stage *partner = stage_control.controllers[18 - obj->pair];
    int i, phase;
    Vector delta;
    if (!owner) {
        stage_control.controllers[17 + obj->pair] = 0;
        object_destroy_and_unlink(obj);
        return;
    }
    switch (obj->sub) {
    case 0:
        obj->visible = 0;
        obj->shadow = 1;
        item_apply_model_and_clear_masks(obj, item_definition_anims[obj->kind].sound);
        obj->sound[0] = obj->sound[2] = obj->sound[1] = 0;
        if (!round_is_active_stage_three()) {
            obj->timer = stage_piece_pair_delays[obj->pair];
            return;
        }
        obj->timer = 240;
        obj->rot.x = obj->rot.y = obj->rot.z = 0;
        model_bank_update_object_bounds(obj, 65, common_model_bank);
        for (i = 0; i < obj->nchild; ++i)
            obj->child[i]->active = 1;
        obj->landed = 0;
        ++obj->sub;
    case 1:
        obj->pos.x = owner->pos.x;
        obj->pos.z = owner->pos.z + 1100.0f;
        obj->pos.y = owner->pos.y - 70.0f;
        --obj->timer;
        phase = owner->sub;
        if (phase != 4 && phase != 5 && phase != 6 && phase != 7 && phase != 8 &&
            (phase != 2 || (float)stage_control_timer < (float)obj->timer + 30.0f))
            return;
        delta = obj->pos;
        vector3_subtract(&delta, &delta, &partner->pos);
        delta.y = 0.0f;
        if ((partner->mode == 0 || partner->mode == 2 || partner->mode == 10) &&
            100.0f > vector3_length(&delta)) {
            obj->timer = 60;
            return;
        }
        if (obj->timer <= 0)
            stage_piece_notify_and_show_children(obj, 0, obj->player);
        break;
    }
}

void stage_piece_bounce_blink(Stage *p)
{
    int hit;
    switch (p->sub) {
    case 0:
        ++p->sub;
        p->timer = 120;
        item_apply_model_and_clear_masks(p, item_definition_anims[p->kind].sound);
        p->sound[0] = p->sound[1] = 0;
        p->sound[2] = 240;
        p->shadow = 0;
        p->landed = 0;
        p->vel.x = p->vel.z = 0.0f;
        p->vel.y = 10.0f;
        p->rot.z = 0;
        p->rot.y = 0;
        p->rot.x = 0;
        audio_send_indexed_command_pair(79, &p->pos);
        p->base_y = p->child[1]->position.y;
    case 1:
        p->child[1]->position.y = p->base_y + 20.0f * math_sin_angle16((int)p->timer << 13) - 20.0f;
        hit = stage_piece_landing_probe(p);
        if (p->vel.y < 0.0f && hit) {
            p->sub = 2;
            p->vel.y = 6.0f;
            break;
        }
        goto falling;
    case 2:
        p->child[1]->position.y = p->base_y + 20.0f * math_sin_angle16((int)p->timer << 13) - 20.0f;
        hit = stage_piece_landing_probe(p);
        if (p->vel.y < 0.0f && hit)
            goto blinking;
    falling:
        if (--p->timer <= 0) {
        blinking:
            p->sub = 3;
            p->timer = 60;
            break;
        }
        p->vel.y -= 0.5f;
        p->pos.y += p->vel.y;
        break;
    case 3:
        p->child[1]->position.y = p->base_y + 20.0f * math_sin_angle16((int)p->timer << 13) - 20.0f;
        p->visible = (p->timer & 2) >> 1;
        if (--p->timer <= 0) {
            stage_piece_notify_and_show_children(p, 1, p->player);
            smoke_puff_spawn_rgb_single(&p->pos, 1.0f, 1.0f, 1.0f, 1.0f);
            p->visible = 0;
        }
        break;
    }
}

void stage_piece_sink_away(Stage *o)
{
    switch (o->sub) {
    case 0:
        o->sub++;
        item_apply_model_and_clear_masks(o, item_definition_anims[o->kind].sound);
        o->sound[0] = o->sound[2] = o->sound[1] = 0;
        o->shadow = 1;
        o->timer = 60;
    case 1:
        o->pos.y -= 3.3333333f;
        if (--o->timer <= 0) {
            stage_piece_notify_and_show_children(o, 1, o->player);
            o->visible = 0;
        }
        break;
    }
}

void stage_piece_reset(Stage *e)
{
    item_apply_model_and_clear_masks(e, item_definition_anims[e->kind].sound);
    e->sound[0] = e->sound[2] = e->sound[1] = 0;
    stage_piece_notify_and_show_children(e, 1, e->player);
}

void stage_piece_tick(Stage *obj)
{
    switch (obj->phase) {
    case 0:
        obj->visible = 1;
        obj->pair = obj->index;
        obj->kind = 195;
        obj->f1060 = 2;
        stage_piece_notify_and_show_children(obj, 1, obj->player);
        item_apply_model_and_clear_masks(obj, item_definition_anims[obj->kind].sound);
        item_animation_flags_clear(obj);
        obj->max_hp = (obj->hp = (float)item_definition_anims[obj->kind].hp);
        obj->f1059 = -1;
        ++obj->phase;
        obj->f170 = 1;
        obj->f171 = 1;
    case 1:
        switch (obj->mode) {
        case 0:
            stage_piece_follow_controller_rise(obj);
            break;
        case 1:
            stage_piece_follow_wait_partner(obj);
            break;
        case 2:
            item_dispatch_ground_motion(obj);
            if (obj->landed)
                stage_piece_notify_and_show_children(obj, 10, obj->player);
            break;
        case 3:
            stage_piece_sink_away(obj);
            break;
        case 4:
            item_attach_to_player_slot(obj);
            break;
        case 5:
            item_held_variant_dispatch(obj);
            break;
        case 6:
            item_recoil_arc_dispatch(obj);
            break;
        case 7:
            item_floor_anim_kind_dispatch(obj);
            break;
        case 8:
            item_floor_kind_dispatch(obj);
            break;
        case 9:
        case 10:
            stage_piece_bounce_blink(obj);
            break;
        default:
            stage_piece_reset(obj);
            break;
        }
        break;
    }
}
