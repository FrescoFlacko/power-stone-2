/* @unit 0c0d1754-0c0d1d44 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_actor.h"


typedef struct {
    char pad0[0x15];
    signed char phase;
    char pad16[0x38 - 0x16];
    int heading;
    char pad3c[0x3715 - 0x3c];
    signed char form;
    char pad3716[0x3721 - 0x3716];
    signed char held_item;
    char pad3722[0x376c - 0x3722];
    void *held;
    char pad3770[0x3938 - 0x3770];
} Player;

typedef struct {
    signed char tag;
    signed char player;
    signed char kind;
    signed char variant;
    char pad4[0x14 - 4];
    signed char state;
    signed char phase;
    signed char step;
    char pad17[4];
    signed char mode;
    char pad1c[2];
    short timer;
    char pad20[8];
    Vec3 position;
    char pad34[4];
    int heading;
    char pad3c[0x64 - 0x3c];
    float matrix[16];
    float *anchor_matrix;
    signed char visible;
    char pada9[3];
    unsigned short render_flags;
    char padae[6];
    float color_b4;
    float color_b8;
    float color_bc;
    char padc0[4];
    ModelPartRgba *parts[3];
    char padd0[0x12a - 0xd0];
    short exclusions[3];
    signed char flash;
    char pad131;
    signed char hit_flag;
    char pad133[0x160 - 0x133];
    float hp;
    char pad164[0x41c - 0x164];
    unsigned char item_id;
    signed char subtype;
    char pad41e[2];
    short param_420;
} Item;

typedef struct {
    signed char model;
    char pad1[7];
    short param;
    char pad10[42];
} ItemInfo;

typedef struct {
    int kind;
    int count;
    float duration;
    float speed;
    float vertical;
    char pad14[24];
    Vec3 positions[2];
} SpawnPattern;

extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern ItemInfo item_definition_anims[];
extern SpawnPattern item196_radial_spawn_patterns[];
typedef ObjectHead StageAnchor;
extern StageAnchor *stage_anchor_objects[];
extern signed char stage_area;
extern float item_default_recoil;

extern void matrix_extract_translation_vec3(float *, Vec3 *);
extern void effect_spawn_audible_puff(int, Vec3 *, int, float);
extern void item_enter_state(Item *, int, int);
extern int item_apply_model_and_clear_masks(Item *, int);
extern void item_animation_flags_clear(Item *);
extern void object_destroy_and_unlink(Item *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void item_spawn_random_thrown(Vec3 *, int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void effect_spawn_stage_contact_trail(int, int, Vec3 *, Vec3 *);
extern void smoke_puff_spawn_rgb_scaled_accel(Vec3 *, float, float, float, float, float);
extern void item_poll_drop_update_gate(Item *);

void item_tick_damage_flash(Item *p)
{
    Vec3 pos;
    if (p->hit_flag) {
        p->flash = 10;
        p->hit_flag = 0;
    }
    if (p->flash) {
        p->color_b8 = p->color_bc = 0.3f;
        p->flash--;
    } else {
        p->color_b4 = p->color_b8 = p->color_bc = 1.0f;
    }
    if (!p->hp) {
        matrix_extract_translation_vec3(p->matrix, &pos);
        effect_spawn_audible_puff(p->player, &pos, 2, 0.5f);
        item_enter_state(p, 10, p->player);
    }
}

void item_request_player_release(Item *p)
{
    item_enter_state(p, 2, p->player);
}

void item_apply_held_model_once(Item *p)
{
    switch (p->phase) {
    case 0:
        item_apply_model_and_clear_masks(p, item_definition_anims[p->item_id].model);
        p->phase++;
        break;
    case 1:
        break;
    }
}

void item_set_transformed_player_held(Item *p)
{
    Player *owner = &player_table[p->player];
    if (owner->held_item != (signed char)p->item_id || owner->form != 18) {
        item_enter_state(p, 2, p->player);
        return;
    }
    owner->held = p;
}

void item_update_transformed_hold(Item *p)
{
    Player *owner = &player_table[p->player];
    if (owner->held_item != (signed char)p->item_id || owner->form != 18) {
        item_enter_state(p, 2, p->player);
        return;
    }
    switch (p->phase) {
    case 0:
        item_enter_state(p, 5, p->player);
        item_apply_model_and_clear_masks(p, item_definition_anims[p->item_id].model);
        p->exclusions[2] &= ~(1 << p->player);
        p->phase++;
        break;
    case 1:
        if (owner->phase < 2) {
            p->heading = owner->heading;
        }
        break;
    }
    owner->held = p;
}

void item_emit_radial_spawn_pattern(Item *p)
{
    Player *owner = &player_table[p->player];
    SpawnPattern *pat = &item196_radial_spawn_patterns[p->variant];
    Vec3 origin, dir, pos;
    float s, c;
    int i;

    p->heading = owner->heading;
    switch (p->phase) {
    case 0:
        matrix_extract_translation_vec3(p->matrix, &origin);
        s = math_cos_angle16(p->heading);
        c = math_sin_angle16(p->heading);
        for (i = 0; i < pat->count; i++) {
            {
                Vec3 *r = &pat->positions[i];
                pos.x = origin.x + s * r->x + c * r->z;
                pos.z = origin.z - r->x * c + r->z * s;
                pos.y = origin.y + r->y;
                dir.z = s * pat->speed;
                dir.x = c * pat->speed;
                dir.y = pat->vertical;
                effect_spawn_stage_contact_trail(p->player, pat->kind, &pos, &dir);
            }
            {
                Vec3 *r = &pat->positions[i];
                pos.x = origin.x + s * r->x + c * r->z;
                pos.z = origin.z - r->x * c + r->z * s;
                pos.y = origin.y + r->y;
                smoke_puff_spawn_rgb_scaled_accel(&pos, 0.1f, 0.1f, 0.1f, pat->duration, 4.0f);
            }
            p->parts[1]->flags |= 16;
            p->parts[2]->flags |= 16;
            p->parts[2]->scale.z = 0.5f;
            p->parts[1]->scale.z = 0.8f;
            p->timer = 10;
            audio_send_indexed_command_pair(70, &p->position);
        }
        p->phase++;
        break;
    case 1:
        if (p->timer) {
            p->timer--;
            if (p->timer)
                p->parts[1]->scale.z = -p->parts[1]->scale.z + (1.0f + 1.0f);
            else
                p->parts[1]->scale.z = 1.0f;
        }
        p->parts[2]->scale.z += 0.02f;
        if (!(1.0f > p->parts[2]->scale.z)) {
            p->parts[2]->scale.z = 1.0f;
            p->parts[0]->flags &= 0xffef;
            p->parts[1]->flags &= 0xffef;
            p->parts[2]->flags &= 0xffef;
            item_enter_state(p, 5, p->player);
        }
        break;
    }
    owner->held = p;
}

void item196_tick_lifecycle(Item *p)
{
    if (stage_area) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->state) {
    case 0:
        p->visible = 1;
        if (p->mode >= 0) {
            p->anchor_matrix = stage_anchor_objects[p->mode]->matrix;
        }
        p->render_flags |= 0x200;
        p->color_b4 = p->color_b8 = p->color_bc = 1.0f;
        p->variant = p->kind;
        p->item_id = 196;
        item_enter_state(p, 0, p->player);
        item_apply_model_and_clear_masks(p, item_definition_anims[p->item_id].model);
        item_animation_flags_clear(p);
        p->param_420 = item_definition_anims[p->item_id].param;
        p->hp = item_default_recoil;
        p->state++;
        /* Fall through to the active state. */
    case 1:
        item_tick_damage_flash(p);
        switch (p->subtype) {
        case 0:
            item_request_player_release(p);
            break;
        case 1:
            item_poll_drop_update_gate(p);
            break;
        case 2:
            item_apply_held_model_once(p);
            break;
        case 4:
            item_set_transformed_player_held(p);
            break;
        case 3:
        case 5:
            item_update_transformed_hold(p);
            break;
        case 7:
            item_emit_radial_spawn_pattern(p);
            break;
        case 6:
        case 9:
        case 10:
        case 11:
            audio_send_indexed_command_pair(74, &p->position);
            item_spawn_random_thrown(&p->position, 0, 0);
            object_destroy_and_unlink(p);
            break;
        }
        break;
    }
}
