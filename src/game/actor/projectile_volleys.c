/* @unit 0c16af78-0c16bd38 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"

typedef ColorArgb Color4;

typedef ModelPartRgba Model;

typedef struct {
    signed char timer;
    signed char frame;
    signed char col;
    signed char row;
} AnimState;

typedef struct Object {
    unsigned char pad00;
    signed char player_id;
    signed char variant;
    unsigned char pad03;
    void (*tick)(struct Object *);
    unsigned char pad08[8];
    struct Object *parent;
    signed char phase;
    signed char substate;
    unsigned char pad16[6];
    short timer;
    short subtimer;
    short delay;
    unsigned char pad22[6];
    Vec3 pos;
    Ang3 rot;
    Vec3 scale;
    Vec3 vel;
    Vec3 acc;
    unsigned char pad64[68];
    signed char visible;
    signed char prio;
    unsigned char padAA[2];
    short flags;
    unsigned char padAE[6];
    float color_r;
    float color_g;
    float color_b;
    unsigned char padC0[4];
    Model *models[5];
    unsigned char padD8[82];
    short hit_mask[3];
    unsigned char pad130;
    signed char hit_flag;
    unsigned char pad132[746];
    AnimState anim;
} Object;


extern GamePlayer player_table[];
extern int effect_model_bank;
extern int projectile_spread_shell_yaws[];
extern float projectile_beam_chain_scales[];
extern float projectile_beam_chain_max_depths[];

extern float vector3_point_distance(Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Object *);
extern void actor_transform_elevated_offset(Object *, float);
extern void actor_track_target_yaw_pitch(Object *, Vec3 *, int, float);
extern int actor_compute_target_pitch(Object *, Vec3 *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern int collision_body_rising(GamePlayer *);
extern Object *effect_spawn_table_model_set(int, int);
extern void vec3_transform_vector_with_matrix(Vec3 *, void *);
extern void vec3_transform_point_with_matrix(Vec3 *, void *);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);
extern Object *object_create_with_initializer(int, int, int);
extern int rand(void);

void projectile_beam_trail_spawn(Object *, int);
void projectile_volley_dispatch_tick(Object *);
void projectile_muzzle_flash_tick(Object *);
void projectile_muzzle_flash_spawn(Object *, int);

void projectile_anim_state_init(Object *e, int period, int start_frame)
{
    AnimState *s = &e->anim;
    s->timer = period;
    s->frame = start_frame;
}

int projectile_anim_state_step(Object *e, int period, int min_frame, signed char max_frame)
{
    AnimState *s = &e->anim;
    if (--s->timer <= 0) {
        s->timer = period;
        if (++s->frame > max_frame)
            s->frame = min_frame;
        return 1;
    }
    return 0;
}

int projectile_find_nearest_opponent(Object *e)
{
    int i;
    int best_idx = 0;
    float best_dist = 10000.0f;
    float d;
    for (i = 0; i < 4; i++) {
        if (e->player_id != player_table[i].player) {
            d = vector3_point_distance(&e->pos, &player_table[i].position);
            if (d <= best_dist) {
                best_idx = i;
                best_dist = d;
            }
        }
    }
    return best_idx;
}

void projectile_spread_shell_tick(Object *e)
{
    AnimState *s = &e->anim;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->flags = 561;
        e->scale.x = e->scale.y = e->scale.z = 2.0f;
        e->rot.y += projectile_spread_shell_yaws[s->col];
        projectile_anim_state_init(e, 4, 0);
        actor_transform_elevated_offset(e, 15.0f);
        e->color_r = 0.0f;
        e->color_g = 0.0f;
        e->color_b = 0.0f;
        e->scale.x = e->scale.y = e->scale.z = 0.5f;
        e->hit_mask[0] = e->hit_mask[1] = e->hit_mask[2] = 0;
        e->timer = s->row * 5;
    case 1:
        if (--e->timer > 0)
            return;
        e->phase++;
        e->timer = 30;
        e->hit_mask[0] = ~(1 << e->player_id);
        return;
    case 2:
        switch (e->substate) {
        case 0:
            e->color_b += 0.1f;
            e->color_r = e->color_g = e->color_b;
            if (1.0f > e->color_b)
                break;
            e->color_r = e->color_g = e->color_b = 1.0f;
            e->delay = 20;
            e->substate++;
            break;
        case 1:
            if (--e->delay <= 0)
                e->substate++;
            break;
        case 2:
            e->color_b -= 0.05f;
            e->color_r = e->color_g = e->color_b;
            if (e->color_b > 0.0f)
                break;
            e->color_r = e->color_g = e->color_b = 0.0f;
            e->phase++;
            break;
        }
        e->scale.z += 0.02f;
        e->scale.x = e->scale.y = e->scale.z;
        vector3_add_in_place(&e->pos, &e->vel);
        vector3_add_in_place(&e->vel, &e->acc);
        if (projectile_anim_state_step(e, 4, 0, 7))
            model_bank_bind_part_origin(e->models[0], s->frame, 9, effect_model_bank);
        if (--e->timer <= 0)
            e->phase = 99;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void projectile_beam_trail_tick(register Object *e)
{
    AnimState *s = &e->anim;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 30;
    case 1:
        if (--e->timer <= 0)
            e->phase = 99;
        if (projectile_anim_state_step(e, 4, 3, 6))
            model_bank_bind_part_origin(e->models[0], s->frame, 67, effect_model_bank);
        vector3_add_in_place(&e->pos, &e->vel);
        vector3_add_in_place(&e->vel, &e->acc);
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void projectile_beam_trail_spawn(register Object *owner, int kind)
{
    register Object *o;
    AnimState *s;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->visible = 1;
        o->flags = 33;
        o->prio = 33;
        o->tick = projectile_beam_trail_tick;
        o->variant = kind;
        o->pos = owner->pos;
        s = &o->anim;
        projectile_anim_state_init(o, 4, 3);
        model_bank_bind_part_origin(o->models[0], s->frame, 67, effect_model_bank);
        o->models[0]->active = 1;
        o->models[0]->flags = 15;
        o->parent = owner;
        o->vel.x = -(owner->vel.x * 0.5f);
        o->vel.z = -(owner->vel.z * 0.5f);
        o->vel.y = -(owner->vel.y * 0.5f);
        o->pos.y += (float)(50 - rand() % 51);
    }
}

void projectile_beam_chain_tick(Object *e)
{
    AnimState *s = &e->anim;
    GamePlayer *pl = &player_table[e->player_id];
    Vec3 v;
    int r;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        if (pl->kind == 13) {
            e->rot.x = 0;
        } else if (collision_body_rising(pl) == 0) {
            v = pl->aim;
            v.y += 100.0f;
            r = actor_compute_target_pitch(e, &v);
            if (r > 16384)
                r = 0;
            else if (r > 14563)
                r = 14563;
            else if (r < 0)
                r = 0;
            e->rot.x = r;
        }
        actor_transform_elevated_offset(e, 15.0f);
        e->flags = 49;
        e->scale.x = e->scale.y = e->scale.z = projectile_beam_chain_scales[s->row];
        e->subtimer = 0;
        e->timer = s->row * 5;
        if (s->row)
            e->hit_mask[0] = 0;
        e->hit_mask[2] = 0;
    case 1:
        if (--e->timer <= 0) {
            e->phase++;
            e->timer = 240;
        }
        break;
    case 2:
        if (s->row) {
            Object *q = e->parent;
            if (q != 0 && (q->phase == 3 || q->phase == 99 || q->tick == 0))
                e->phase = 99;
        }
        e->models[0]->rotation.z += 1820;
        if (!(e->scale.z > projectile_beam_chain_max_depths[s->row]))
            e->scale.z += 0.02f;
        e->scale.x = e->scale.y = e->scale.z;
        if (s->row == 0 && --e->subtimer <= 0) {
            e->subtimer = 10;
            projectile_beam_trail_spawn(e, 0);
        }
        if (e->hit_flag) {
            e->phase++;
        } else {
            vector3_add_in_place(&e->pos, &e->vel);
            vector3_add_in_place(&e->vel, &e->acc);
        }
        if (--e->timer <= 0)
            e->phase = 99;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void projectile_homing_cluster_tick(Object *e)
{
    GamePlayer *pl = &player_table[e->player_id];
    AnimState *s = &e->anim;
    Vec3 v;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 180;
        e->visible = 1;
        e->flags = 31;
        e->scale.x = e->scale.y = e->scale.z = 1.5f;
        e->models[0]->flags = 15;
        e->models[1]->flags = 49;
        e->models[2]->flags = 15;
        e->models[3]->flags = 15;
        e->models[4]->flags = 15;
        projectile_anim_state_init(e, 2, 2);
        e->hit_mask[2] = 0;
        e->models[2]->rotation.x = 16384;
        e->models[3]->rotation.x = 0;
        e->models[4]->rotation.x = -16384;
    case 1:
        if (e->hit_flag) {
            e->phase++;
            e->substate = 0;
        }
        if (--e->timer <= 0)
            e->phase = 99;
        e->models[0]->rotation.y -= 5461;
        e->models[1]->scale.x = (e->timer & 1) ? 1.0f : 1.5f;
        e->models[1]->scale.y = e->models[1]->scale.z = e->models[1]->scale.x;
        e->models[2]->rotation.x += 1820;
        e->models[2]->rotation.y += 7281;
        e->models[3]->rotation.x += 1820;
        e->models[3]->rotation.y += 7281;
        e->models[4]->rotation.x += 1820;
        e->models[4]->rotation.y += 7281;
        if (pl->kind == 13)
            v = player_table[projectile_find_nearest_opponent(e)].position;
        else
            v = pl->aim;
        v.y += 100.0f;
        actor_track_target_yaw_pitch(e, &v, 728, 10.0f);
        if (projectile_anim_state_step(e, 2, 2, 4)) {
            model_bank_bind_part_origin(e->models[2], s->frame, 64, effect_model_bank);
            model_bank_bind_part_origin(e->models[3], s->frame, 64, effect_model_bank);
            model_bank_bind_part_origin(e->models[4], s->frame, 64, effect_model_bank);
        }
        vector3_add_in_place(&e->pos, &e->vel);
        vector3_add_in_place(&e->vel, &e->acc);
        break;
    case 2:
        switch (e->substate) {
        case 0:
            e->substate++;
            e->models[0]->active = 0;
            e->models[1]->active = 0;
            e->models[2]->flags |= 528;
            e->models[3]->flags |= 528;
            e->models[4]->flags |= 528;
            e->models[4]->scale.x = e->models[4]->scale.y = e->models[4]->scale.z = 1.0f;
            e->models[2]->scale = e->models[3]->scale = e->models[4]->scale;
            e->models[4]->color.red = e->models[4]->color.green = e->models[4]->color.blue = 1.0f;
            e->models[2]->color = e->models[3]->color = e->models[4]->color;
        default:
            e->models[4]->scale.z += 1.0f;
            e->models[4]->scale.x = e->models[4]->scale.y = e->models[4]->scale.z;
            e->models[2]->scale = e->models[3]->scale = e->models[4]->scale;
            e->models[4]->color.blue -= 0.2f;
            if (e->models[4]->color.blue <= 0.0f) {
                e->models[4]->color.blue = 0.0f;
                e->phase++;
            }
            e->models[4]->color.red = e->models[4]->color.green = e->models[4]->color.blue;
            e->models[2]->color = e->models[3]->color = e->models[4]->color;
            e->models[2]->rotation.x += 1820;
            e->models[2]->rotation.y += 7281;
            e->models[3]->rotation.x += 1820;
            e->models[3]->rotation.y += 7281;
            e->models[4]->rotation.x += 1820;
            e->models[4]->rotation.y += 7281;
        }
        return;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void projectile_volley_dispatch_tick(Object *e)
{
    switch (e->variant) {
    case 0:
        projectile_spread_shell_tick(e);
        break;
    case 1:
        projectile_beam_chain_tick(e);
        break;
    default:
        projectile_homing_cluster_tick(e);
        break;
    }
}

void projectile_volley_spawn(Object *owner, Vec3 *pos, Ang3 *dir, int kind)
{
    Object *o;
    Object *lead;
    AnimState *s;
    int i, j;
    switch (kind) {
    case 0:
        for (i = 0; i < 5; i++) {
            for (j = 0; j < 3; j++) {
                if ((o = effect_spawn_table_model_set(owner->player_id, kind)) != 0) {
                    o->tick = projectile_volley_dispatch_tick;
                    o->variant = kind;
                    o->pos = *pos;
                    o->rot = *dir;
                    s = &o->anim;
                    s->col = j;
                    s->row = i;
                }
                continue;
            }
            continue;
        }
        break;
    case 1:
        for (j = 0; j < 3; j++) {
            if ((o = effect_spawn_table_model_set(owner->player_id, kind)) != 0) {
                o->tick = projectile_volley_dispatch_tick;
                o->variant = kind;
                o->pos = *pos;
                o->rot = *dir;
                s = &o->anim;
                s->row = j;
                if (s->row == 0)
                    lead = o;
                else
                    o->parent = lead;
            }
            continue;
        }
        break;
    default:
        if ((o = effect_spawn_table_model_set(owner->player_id, kind)) != 0) {
            o->tick = projectile_volley_dispatch_tick;
            o->variant = kind;
            o->pos = *pos;
            o->rot = *dir;
        }
        break;
    }
    projectile_muzzle_flash_spawn(owner, kind);
}

void projectile_muzzle_flash_tick(Object *e)
{
    Vec3 v;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 30;
        e->visible = 1;
        v.x = 0.0f;
        v.y = 110.0f;
        v.z = 0.0f;
        vec3_transform_vector_with_matrix(&v, (unsigned char *)e->parent->models[0] + 40);
        e->pos = v;
        v.x = 0.0f;
        v.y = 110.0f;
        v.z = 0.0f;
        vec3_transform_point_with_matrix(&v, (unsigned char *)e->parent->models[0] + 40);
        e->rot.y = math_atan2_angle16(v.x, v.z);
        e->rot.x = math_atan2_angle16(math_signed_sqrt(v.x * v.x + v.z * v.z), v.y);
    case 1:
        if (--e->timer <= 0)
            e->phase = 99;
        switch (e->substate) {
        case 0:
            e->scale.z += 0.2f;
            if (1.0f > e->scale.z)
                break;
            e->scale.z = 1.0f;
            e->substate++;
            e->flags |= 512;
            e->color_r = e->color_g = e->color_b = 1.0f;
            break;
        case 1:
            e->scale.z += 0.01f;
            e->color_b -= 0.1f;
            if (e->color_b <= 0.0f) {
                e->color_b = 0.0f;
                e->substate++;
            }
            e->color_r = e->color_g = e->color_b;
            break;
        default:
            e->phase++;
            break;
        }
        e->scale.x = e->scale.y = e->scale.z;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void projectile_muzzle_flash_spawn(Object *owner, int kind)
{
    register Object *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->flags = 31;
        o->prio = 33;
        o->tick = projectile_muzzle_flash_tick;
        o->variant = kind;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        model_bank_bind_part_origin(o->models[0], o->variant & 3, 75, effect_model_bank);
        o->models[0]->active = 1;
        o->models[0]->flags = 15;
        o->parent = owner;
    }
}
