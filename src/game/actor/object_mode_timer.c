/* @unit 0c148d04-0c149560 @fill 00 -extra=a=400 */
#include "ps2_object.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* GamePlayer-linked bobbing object: collision masks, mode/timer setter, hit flash, spawn, the nearby-player
   test and its five mode handlers with the top-level update. */
extern char object_mode_timer_collision_kinds[];
typedef struct {
    int w[3];
} Entry;
typedef ModelBankRef BankRef;
typedef struct Model {
    char pad0[0x28 - 0x0];
    Vec3 pos;
    char pad34[0x78 - 0x34];
    int yaw;
    int pitch;
} Model;
typedef struct Ent {
    char pad0[0x1 - 0x0];
    signed char player;
    signed char kind;
    char pad3[0x4 - 0x3];
    void (*callback)(struct Ent *);
    char pad8[0x10 - 0x8];
    struct Ent *owner;
    signed char top;
    char mode;
    char flag;
    char pad17[0x1c - 0x17];
    short timer;
    short t1e;
    short t20;
    char pad22[0x26 - 0x22];
    signed char b26;
    char pad27[0x28 - 0x27];
    Vec3 pos;
    Ang3 rot;
    Vec3 scale;
    char pad4c[0x64 - 0x4c];
    Vec3 position;
    char pad70[0xa4 - 0x70];
    Vec3 *anchor;
    signed char visible;
    signed char kind2;
    char padaa[0xac - 0xaa];
    unsigned short state;
    char padae[0xb4 - 0xae];
    float alpha;
    float sx;
    float sy;
    char padc0[0xc4 - 0xc0];
    Model *models[3];
    char padd0[0x128 - 0xd0];
    short set;
    short clear[2];
    short mask;
    signed char count;
    char pad131[0x132 - 0x131];
    char hit;
    char pad133[0x160 - 0x133];
    float life;
} Ent;
typedef struct {
    signed char present;
    char pad1[0x3938 - 1];
} PlayerFlag;
#define kinds ((Entry *)object_mode_timer_collision_kinds)
extern GamePlayer player_table[];
extern PlayerFlag player_table_present[];
extern BankRef player_model_banks_b[];
extern Vec3 object_bobber_positions[];
extern void collision_body_config_copy(Ent *, Entry *);
extern void matrix_extract_translation_vec3(Vec3 *, Vec3 *);
extern void player_voice_play_at(void *, int, Vec3 *);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Ent *, int, int);
extern Ent *object_create_with_initializer(int, int, int);
extern void player_init_health_for_stage_tier(Ent *, int);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_normalize_and_get_length(Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, Vec3 *);
extern float vector3_dot_product(Vec3 *, Vec3 *);
extern int round_is_active_stage_three(void);
extern void effect_quad_flare_spawn(Ent *, int);
extern void effect_spawn_homing_shot(Ent *, int, int);
extern float math_sin_angle16(int);
void object_set_mode_timer(char *e, int mode, int timer);
void object_player_bobber_tick(Ent *p);

void object_init_collision_masks(Ent *p, int kind)
{
    collision_body_config_copy(p, &kinds[kind]);
    p->set = 1 << p->player;
    p->clear[0] = ~(1 << p->player) & p->clear[0];
    p->clear[1] = ~(1 << p->player) & p->clear[1];
    p->mask = ~(1 << p->player);
}


/* manual: Store the mode and reset its substate; only mode one initializes the timer. */
void object_set_mode_timer(register char *e, register int mode, register int timer)
{
    ObjectHead *state = (ObjectHead *)e;
    state->subphase = mode;
    state->step = 0;
    if (mode == 1) {
        state->timer = timer;
    }
}

void object_update_hit_flash(Ent *p)
{
    Vec3 v;
    if (p->hit) {
        p->hit = 0;
        p->count = 10;
        matrix_extract_translation_vec3(&p->position, &v);
        player_voice_play_at(&player_table[p->player], 11, &v);
        if (p->life <= 0.0f) {
            object_set_mode_timer((char *)p, 5, 0);
            p->count = 0;
            return;
        }
    }
    if (p->count > 0) {
        p->state |= 0x200;
        p->alpha = 1.0f;
        p->sx = p->sy = 0.3f;
        p->count--;
    } else {
        p->state &= ~0x200;
    }
}

void *object_spawn_player_bobber(Ent *owner, int kind)
{
    Ent *o;
    if ((o = object_create_with_initializer(
             2, 0, model_bank_get_part_count(2, player_model_banks_b[owner->player].bank))) != 0) {
        model_bank_bind_object_parts(o, 2, player_model_banks_b[owner->player].bank);
        o->state = 31;
        o->kind2 = 33;
        o->alpha = o->sx = o->sy = 1.0f;
        o->callback = object_player_bobber_tick;
        o->player = owner->player;
        o->owner = owner;
        o->kind = kind;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        o->anchor = &owner->models[0]->pos;
        o->pos = object_bobber_positions[o->kind];
        o->rot.x = o->rot.y = o->rot.z = 0;
        object_init_collision_masks(o, 1);
        player_init_health_for_stage_tier(o, 6);
        return o;
    }
    return 0;
}

int object_player_in_front_check(Ent *p)
{
    int i;
    GamePlayer *pl;
    Vec3 delta, pos;
    float distance;
    i = 0;
    while (i < 4) {
        if (i == p->player)
            goto next;
        if (!(pl = &player_table[i])->present || !(pl->health > 0.0f))
            goto next;
        pos = pl->position;
        pos.y = 0.0f;
        matrix_extract_translation_vec3(&p->position, &delta);
        delta.y = 0.0f;
        vector3_subtract(&delta, &pos, &delta);
        distance = vector3_normalize_and_get_length(&delta);
        if (!(500.0f > distance)) {
            if (!(1000.0f > distance))
                goto next;
            pos.x = pos.y = 0.0f;
            pos.z = 1.0f;
            vec3_transform_point_with_matrix(&pos, &p->position);
            pos.y = 0.0f;
            vector3_normalize_and_get_length(&pos);
            if (0.9659f > vector3_dot_product(&delta, &pos))
                goto next;
        }
        p->t1e = i;
        return 1;
    next:
        i++;
    }
    return 0;
}

void object_mode_hidden_wait(Ent *p)
{
    switch (p->flag) {
    case 0:
        p->visible = 0;
        p->pos = object_bobber_positions[p->kind];
        p->scale.x = p->scale.y = p->scale.z = 0.0f;
        p->models[1]->pitch = 0;
        p->models[1]->yaw = 0;
        p->models[2]->yaw = 0;
        object_init_collision_masks(p, 1);
        p->flag++;
    case 1:
        if (p->timer > 0)
            p->timer--;
        if (!p->timer)
            object_set_mode_timer((char *)p, 2, 0);
        break;
    }
}

void object_mode_blink_in(Ent *p)
{
    switch (p->flag) {
    case 0:
        p->visible = 1;
        p->pos = object_bobber_positions[p->kind];
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        p->models[1]->pitch = 0;
        p->models[1]->yaw = 0;
        p->models[2]->yaw = 0;
        p->timer = 30;
        p->flag++;
    case 1:
        if (p->timer & 4)
            p->visible = 0;
        else
            p->visible = 1;
        if (--p->timer <= 0) {
            p->visible = 1;
            object_set_mode_timer((char *)p, 3, 0);
        }
        break;
    }
}

void object_mode_idle_watch(Ent *p)
{
    switch (p->flag) {
    case 0:
        p->timer = 120;
        p->visible = 1;
        p->pos = object_bobber_positions[p->kind];
        p->scale.x = p->scale.y = p->scale.z = 1.0f;
        object_init_collision_masks(p, 0);
        p->flag++;
    case 1:
        if (round_is_active_stage_three()) {
            if (p->timer > 0)
                p->timer--;
            if (p->timer <= 0 && object_player_in_front_check(p))
                object_set_mode_timer((char *)p, 4, 0);
        }
        break;
    }
}

void object_mode_swing_attack(Ent *p)
{
    Vec3 origin;
    float amplitude;
    short angle;
    switch (p->flag) {
    case 0:
        p->timer = 20;
        p->t20 = 0;
        matrix_extract_translation_vec3(&p->position, &origin);
        player_voice_play_at(&player_table[p->player], 9, &origin);
        p->flag++;
    case 1:
        p->models[2]->yaw -= 273;
        p->models[1]->yaw = p->models[2]->yaw;
        if (p->timer <= 4 && p->t20 == 0) {
            effect_quad_flare_spawn(p, 1);
            p->t20 = 1;
        }
        if (--p->timer <= 0) {
            p->timer = 10;
            p->flag++;
        }
        break;
    case 2:
        p->models[2]->yaw += 1092;
        p->models[1]->yaw = p->models[2]->yaw;
        if (p->timer == 5) {
            effect_spawn_homing_shot(p, p->t1e, 1);
            p->t1e = 20;
        }
        if (p->timer <= 5) {
            p->t1e--;
            p->pos.y = (&object_bobber_positions[p->kind])->y +
                       1.5f * ((float)p->t1e * math_sin_angle16(p->t1e << 13));
        }
        if (--p->timer <= 0) {
            p->timer = 20;
            p->flag++;
        }
        break;
    case 3:
        if (p->t1e > 0) {
            p->t1e--;
            p->pos.y = object_bobber_positions[p->kind].y +
                       1.5f * ((float)p->t1e * math_sin_angle16(p->t1e << 13));
        }
        p->models[2]->yaw -= 273;
        p->models[1]->yaw = p->models[2]->yaw;
        if (--p->timer <= 0) {
            p->pos = object_bobber_positions[p->kind];
            object_set_mode_timer((char *)p, 3, 0);
        }
        break;
    }
}

void object_mode_blink_return(Ent *p)
{
    Vec3 origin;
    switch (p->flag) {
    case 0:
        p->timer = 60;
        object_init_collision_masks(p, 1);
        matrix_extract_translation_vec3(&p->position, &origin);
        player_voice_play_at(&player_table[p->player], 3, &origin);
        p->flag++;
    case 1:
        p->visible = (p->timer & 4) >> 1 >> 1;
        if (--p->timer <= 0) {
            player_init_health_for_stage_tier(p, 6);
            p->count = 0;
            object_set_mode_timer((char *)p, 1, 300);
        }
        break;
    }
}

void object_player_bobber_tick(Ent *p)
{
    switch (p->top) {
    case 0:
        if (!player_table_present[p->player].present) {
            p->visible = 0;
            return;
        } else {
            p->top++;
            p->mode = 0;
            p->visible = 1;
            object_set_mode_timer((char *)p, 3, 0);
            p->b26 = 1;
        }
    case 1:
        object_update_hit_flash(p);
        switch (p->mode) {
        case 0:
            object_set_mode_timer((char *)p, 3, 0);
            break;
        case 1:
            object_mode_hidden_wait(p);
            break;
        case 2:
            object_mode_blink_in(p);
            break;
        case 3:
            object_mode_idle_watch(p);
            break;
        case 4:
            object_mode_swing_attack(p);
            break;
        case 5:
            object_mode_blink_return(p);
            break;
        }
        break;
    }
}
