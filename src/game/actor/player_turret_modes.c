/* @unit 0c144924-0c1453c2 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"
#include "ps2_render.h"
#include "ps2_actor.h"
extern char turret_collision_kinds[];
typedef struct {
    int w[3];
} Entry;
typedef struct {
    char pad0;
    signed char player;
    char pad2[19];
    char mode;
    char flag;
    char pad17[5];
    short timer;
    char pad1e[100 - 0x1e];
    Vec3 position;
    char pad70[0xac - 0x70];
    unsigned short state;
    char padae[0xb4 - 0xae];
    float alpha;
    float sx, sy;
    char padc0[0x128 - 0xc0];
    short set;
    short clear[2];
    short mask;
    signed char count;
    char pad131;
    char hit;
    char pad133[0x160 - 0x133];
    float life;
} Ent;
#define kinds ((Entry *)turret_collision_kinds)
extern GamePlayer player_table[];
#define player_table ((char(*)[14648])player_table) /* this unit's view */
extern void collision_body_config_copy(Ent *, Entry *);
extern void matrix_extract_translation_vec3(Vec3 *, Vec3 *);
extern void player_voice_play_at(void *, int, Vec3 *);
void entity_set_mode_and_timer(char *e, int mode, int timer);

void entity_init_collision_masks(Ent *p, int kind)
{
    collision_body_config_copy(p, &kinds[kind]);
    p->set = 1 << p->player;
    p->clear[0] = ~(1 << p->player) & p->clear[0];
    p->clear[1] = ~(1 << p->player) & p->clear[1];
    p->mask = ~(1 << p->player);
}

void entity_set_mode_and_timer(char *e, int mode, int timer)
{
    Ent *p = (Ent *)e;
    p->mode = mode;
    p->flag = 0;
    if (mode == 1) {
        p->timer = timer;
    }
}

void entity_update_hit_flash(Ent *p)
{
    Vec3 v;
    if (p->hit) {
        p->hit = 0;
        p->count = 10;
        matrix_extract_translation_vec3(&p->position, &v);
        player_voice_play_at(player_table[p->player], 11, &v);
        if (p->life <= 0.0f) {
            entity_set_mode_and_timer((char *)p, 6, 0);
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

typedef Ang3 Angles;
typedef ColorArgb Color4;

typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state, sub, step;
    char pad17[4];
    signed char field1b;
    short timer, count, frame, delay;
    char pad24[2];
    char field26;
    char pad27;
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad58[0x64 - 0x58];
    char matrix[0x40];
    void *link;
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color4 color;
    int nmodels;
    EffectModel *models[16];
    char pad104[0x130 - 0x104];
    signed char flash;
} Object;

typedef struct {
    char pad0[0x28];
    Vec3 position;
    char pad34[0x160 - 0x34];
    float life;
    char pad164[0x3714 - 0x164];
    signed char alive;
    signed char action;
    char pad3716[0x3732 - 0x3716];
    signed char move;
    char pad3733[0x3938 - 0x3733];
} Player;

typedef struct {
    signed char alive;
    char pad1[0x3938 - 1];
} PlayerFlag;
typedef ModelBankRef Resource;
typedef struct {
    int wait, respawn;
} TierTimes;

extern PlayerFlag player_table_present[];
extern Resource player_model_banks_b[];
extern Vec3 turret_lowered_positions[];
extern Vec3 turret_raised_positions[];
extern int turret_variant_yaws[];
extern TierTimes turret_tier_timings[];
#define players ((Player *)player_table) /* the same array as player_table above, typed */

extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern Object *object_create_with_initializer(int, int, int);
extern void player_init_health_for_stage_tier(Object *, int);
extern int stage_select_level_tier(void);
extern int round_is_active_stage_three(void);
extern void effect_quad_flare_spawn(Object *, int);
extern void effect_spawn_homing_shot(Object *, int, int);
extern float math_sin_angle16(int);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_normalize_and_get_length(Vec3 *);
extern float vector3_dot_product(Vec3 *, Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, void *);

/* Per-frame driver: start once the owner exists, force hiding while the owner is busy, run the hit flash and the mode handler. */
void turret_update_tick(Object *e);

/* Spawn the owner's turret piece `variant` at its lowered home position with the owner's model bank. */
void turret_spawn_for_owner(Object *p, int variant)
{
    Object *e;
    if ((e = object_create_with_initializer(
             2, 0, model_bank_get_part_count(0, player_model_banks_b[p->id].bank))) == 0)
        return;
    model_bank_bind_object_parts(e, 0, player_model_banks_b[p->id].bank);
    e->flags = 31;
    e->kind = 33;
    e->color.r = e->color.g = e->color.b = 1.0f;
    e->update = turret_update_tick;
    e->id = p->id;
    e->owner = p;
    e->variant = variant;
    e->scale.x = e->scale.y = e->scale.z = 0.68f;
    e->link = p->models[0]->matrix;
    e->position = turret_lowered_positions[e->variant];
    e->rotation.x = e->rotation.z = 0;
    e->rotation.y = turret_variant_yaws[e->variant];
    if (e->variant >= 4)
        e->models[0]->rotation.x = 0x4000;
    entity_init_collision_masks((Ent *)e, 1);
    player_init_health_for_stage_tier(e, 5);
}

/* Whether the owning player is in an action that lets its turrets work (0, 3, 33, or 7 with move 1/2). */
int turret_owner_action_ready(Object *e)
{
    if (players[e->id].action == 0 || players[e->id].action == 3 || players[e->id].action == 33 ||
        players[e->id].action == 7 && (players[e->id].move == 1 || players[e->id].move == 2))
        return 1;
    return 0;
}

/* Find a living opponent within 300 units, or within 1500 units inside the turret's 15-degree facing cone; store its index in count. */
int turret_find_target_player(Object *e)
{
    int i;
    Player *pl;
    Vec3 delta, pos;
    float distance;
    i = 0;
    while (i < 4) {
        if (i == e->id)
            goto next;
        if (!(pl = &players[i])->alive || !(pl->life > 0.0f))
            goto next;
        pos = pl->position;
        pos.y = 0.0f;
        matrix_extract_translation_vec3((Vec3 *)e->matrix, &delta);
        delta.y = 0.0f;
        vector3_subtract(&delta, &pos, &delta);
        distance = vector3_normalize_and_get_length(&delta);
        if (!(300.0f > distance)) {
            if (!(1500.0f > distance))
                goto next;
            pos.x = pos.y = 0.0f;
            pos.z = 1.0f;
            vec3_transform_point_with_matrix(&pos, e->matrix);
            pos.y = 0.0f;
            vector3_normalize_and_get_length(&pos);
            if (0.9659f > vector3_dot_product(&delta, &pos))
                goto next;
        }
        e->count = i;
        return 1;
    next:
        i++;
    }
    return 0;
}

/* Mode 1: lowered and hidden; once the timer runs out and the owner is ready, rise. */
void turret_mode_lowered_wait(Object *e)
{
    switch (e->step) {
    case 0:
        e->enabled = 0;
        e->position = turret_lowered_positions[e->variant];
        e->scale.x = e->scale.y = e->scale.z = 0.68f;
        e->models[1]->rotation.y = 0;
        e->models[1]->rotation.x = 0;
        e->models[2]->rotation.x = 0;
        entity_init_collision_masks((Ent *)e, 1);
        if (!round_is_active_stage_three())
            return;
        e->step++;
    case 1:
        if (e->timer > 0)
            e->timer--;
        if (e->timer == 0 && turret_owner_action_ready(e))
            entity_set_mode_and_timer((char *)e, 2, 0);
        break;
    }
}

/* Mode 2: grow from 0.68 to full scale, then glide from the lowered to the raised position over 10 frames. */
void turret_mode_rise_up(Object *e)
{
    Vec3 d;
    int k = e->variant;
    switch (e->step) {
    case 0:
        e->enabled = 1;
        e->scale.x = e->scale.y = e->scale.z = 0.68f;
        e->models[1]->rotation.y = 0;
        e->models[1]->rotation.x = 0;
        e->models[2]->rotation.x = 0;
        e->step++;
    case 1:
        e->scale.z += (1.0f - 0.68f) / 10;
        if (e->scale.z >= 1.0f) {
            e->scale.z = 1.0f;
            e->timer = 10;
            e->step++;
        }
        e->scale.x = e->scale.y = e->scale.z;
        break;
    case 2:
        vector3_subtract(&d, &turret_raised_positions[k], &turret_lowered_positions[k]);
        vec3_scale_components(&d, 0.1f, 0.1f, 0.1f);
        vector3_add(&e->position, &e->position, &d);
        if (--e->timer <= 0) {
            e->position = turret_raised_positions[k];
            entity_set_mode_and_timer((char *)e, 3, 0);
        }
        break;
    }
}

/* Mode 3: wait a stage-tier time, then attack when a target is found; drop back if the owner stops. */
void turret_mode_raised_watch(Object *e)
{
    switch (e->step) {
    case 0:
        e->timer = turret_tier_timings[stage_select_level_tier()].wait;
        entity_init_collision_masks((Ent *)e, 0);
        e->step++;
    case 1:
        if (!turret_owner_action_ready(e)) {
            entity_set_mode_and_timer((char *)e, 5, 0);
            return;
        }
        if (e->timer > 0)
            e->timer--;
        if (e->timer <= 0 && turret_find_target_player(e))
            entity_set_mode_and_timer((char *)e, 4, 0);
        break;
    }
}

/* Mode 4: spin up, fire a homing shot at the target, bob and spin down, then wait again. */
void turret_mode_fire_attack(Object *e)
{
    Vec3 v;
    switch (e->step) {
    case 0:
        e->timer = 20;
        e->frame = 0;
        matrix_extract_translation_vec3((Vec3 *)e->matrix, &v);
        player_voice_play_at(&players[e->id], 9, &v);
        e->step++;
    case 1:
        if (turret_owner_action_ready(e)) {
            e->models[2]->rotation.x -= 273;
            e->models[1]->rotation.x = e->models[2]->rotation.x;
            if (e->timer <= 4 && e->frame == 0) {
                effect_quad_flare_spawn(e, 0);
                e->frame = 1;
            }
            if (--e->timer > 0)
                break;
            e->timer = 10;
            e->step++;
            break;
        }
        goto fail;
    case 2:
        if (turret_owner_action_ready(e)) {
            e->models[2]->rotation.x += 1092;
            e->models[1]->rotation.x = e->models[2]->rotation.x;
            if (e->timer == 5) {
                effect_spawn_homing_shot(e, e->count, 0);
                e->count = 20;
            }
            if (e->timer <= 5) {
                e->count--;
                e->position.z = (&turret_raised_positions[e->variant])->z +
                                (float)(e->count * 2) * math_sin_angle16(e->count << 13);
            }
            if (--e->timer > 0)
                break;
            e->timer = 20;
            e->step++;
            break;
        }
        goto fail;
    case 3:
        if (!turret_owner_action_ready(e)) {
        fail:
            entity_set_mode_and_timer((char *)e, 5, 0);
            break;
        }
        if (e->count > 0) {
            e->count--;
            e->position.z = turret_raised_positions[e->variant].z +
                            (float)(e->count * 2) * math_sin_angle16(e->count << 13);
        }
        e->models[2]->rotation.x -= 273;
        e->models[1]->rotation.x = e->models[2]->rotation.x;
        if (--e->timer > 0)
            break;
        e->position = turret_raised_positions[e->variant];
        entity_set_mode_and_timer((char *)e, 3, 0);
        break;
    }
}

/* Mode 5: glide back to the lowered position and shrink to 0.68, then hide for 60 frames. */
void turret_mode_lower_down(Object *e)
{
    Vec3 v;
    int k = e->variant;
    switch (e->step) {
    case 0:
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        entity_init_collision_masks((Ent *)e, 1);
        e->timer = 10;
        e->step++;
    case 1:
        vector3_subtract(&v, &turret_lowered_positions[k], &turret_raised_positions[k]);
        vec3_scale_components(&v, 0.1f, 0.1f, 0.1f);
        vector3_add(&e->position, &e->position, &v);
        if (--e->timer > 0)
            break;
        e->position = turret_lowered_positions[k];
        e->step++;
        break;
    case 2:
        e->scale.z -= (1.0f - 0.68f) / 10;
        if (e->scale.z <= 0.68f) {
            e->scale.z = 0.68f;
            entity_set_mode_and_timer((char *)e, 1, 60);
        }
        e->scale.x = e->scale.y = e->scale.z;
        break;
    }
}

/* Mode 6: blink for 60 frames after being destroyed, then restore health and hide for a stage-tier time. */
void turret_mode_destroyed_blink(Object *e)
{
    Vec3 v;
    switch (e->step) {
    case 0:
        e->timer = 60;
        entity_init_collision_masks((Ent *)e, 1);
        matrix_extract_translation_vec3((Vec3 *)e->matrix, &v);
        player_voice_play_at(&players[e->id], 3, &v);
        e->step++;
    case 1:
        e->enabled = (e->timer & 4) >> 2;
        if (--e->timer <= 0) {
            player_init_health_for_stage_tier(e, 5);
            e->flash = 0;
            entity_set_mode_and_timer((char *)e, 1,
                                      turret_tier_timings[stage_select_level_tier()].respawn);
        }
        break;
    }
}

void turret_update_tick(Object *e)
{
    switch (e->state) {
    case 0:
        if (!player_table_present[e->id].alive) {
            e->enabled = 0;
            return;
        } else {
            e->state++;
            e->sub = 0;
            e->field26 = 1;
            e->enabled = 1;
        }
    case 1:
        if (e->variant < 4 && e->owner->field1b)
            entity_set_mode_and_timer((char *)e, 1, 1200);
        entity_update_hit_flash((Ent *)e);
        switch (e->sub) {
        case 0:
            entity_set_mode_and_timer((char *)e, 1, 120);
        case 1:
            turret_mode_lowered_wait(e);
            break;
        case 2:
            turret_mode_rise_up(e);
            break;
        case 3:
            turret_mode_raised_watch(e);
            break;
        case 4:
            turret_mode_fire_attack(e);
            break;
        case 5:
            turret_mode_lower_down(e);
            break;
        case 6:
            turret_mode_destroyed_blink(e);
            break;
        }
        break;
    }
}
