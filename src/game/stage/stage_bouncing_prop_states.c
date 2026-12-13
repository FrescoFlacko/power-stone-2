/* @unit 0c0dd728-0c0ddde8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
typedef struct {
    char pad0[21];
    signed char phase;
} Anchor;
typedef struct {
    char pad0[6];
    char axes[106];
    float spin;
    char pad116[4];
    Vec3 rotation;
} Part;
typedef struct {
    char pad0[2];
    signed char variant;
    char pad3[17];
    signed char state, phase, sub, dir, bounce;
    char pad25[2];
    signed char owner;
    short timer, tick, count;
    char pad34[6];
    Vec3 position;
    Vec3 angle;
    char pad64[12];
    Vec3 velocity;
    char pad88[8];
    float rest_z;
    char pad100[68];
    signed char visible;
    char pad169;
    signed char b170, b171;
    char axes[20];
    int nparts;
    Part *parts[24];
    char pad124[2];
    signed char b126;
    char pad127;
    short s128, status[3];
    char pad130[6];
    signed char b136;
    char pad137[0x178 - 0x137];
    float probe_x;
    char pad17c[4];
    float probe_z;
} Obj;
extern GameState game_state;
extern StageControl stage_control;
extern Vec3 stage_bouncing_prop_start_positions[];
extern signed char stage_bouncing_prop_random_dirs[2];
extern signed char stage_bouncing_prop_variant_dirs[];
extern Vec3 stage_bouncing_prop_dir_velocities[];
extern Vec3 stage_bouncing_prop_spin_steps[];
extern Vec3 stage_prop_reset_zero_velocity;
extern int rand(void);
extern void actor_build_axis_flags(void *, void *);
extern int collision_body_rising(Obj *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void effects_spawn_configured_burst(Vec3 *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void actor_select_stage_animation(Obj *, int);
extern float math_sin_angle16(int);
extern int collision_regions_contains_object(Obj *, void *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vec3_int_add(Vec3 *, Vec3 *, Vec3 *);
extern void item_spawn_random_thrown(Vec3 *, int, int);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);

void stage_prop_reset_motion_phase(Obj *o, int phase)
{
    o->phase = phase;
    o->sub = 0;
    o->velocity = stage_prop_reset_zero_velocity;
}

void stage_prop_select_landing_phase(Obj *o)
{
    if (o->bounce) {
        stage_prop_reset_motion_phase(o, 2);
        o->dir = 0;
        o->bounce = 0;
    } else {
        stage_prop_reset_motion_phase(o, 3);
    }
    camera_all_slots_start_shake(2, 20, 256, 30, 0);
    o->status[0] = 0;
}

void stage_prop_emit_periodic_smoke(Obj *o)
{
    Vec3 position;
    o->tick++;
    if (o->tick & 3)
        return;
    position = o->position;
    position.y -= 100.0f;
    smoke_puff_spawn_rgb_single(&position, 0.9f, 0.83f, 0.63f, 4.0f);
}

void stage_prop_emit_smoke_puff(Obj *o)
{
    Vec3 position;
    position = o->position;
    position.y -= 100.0f;
    smoke_puff_spawn_rgb_single(&position, 0.9f, 0.83f, 0.63f, 4.0f);
}

void stage_bouncing_prop_tick(Obj *o)
{
    int i;
    if (game_state.position_set) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
        o->visible = 1;
        o->s128 = 64;
        o->position = stage_bouncing_prop_start_positions[o->variant];
        actor_select_stage_animation(o, 5);
        o->status[2] = -1;
        o->parts[0]->spin -= 10.0f;
        o->b170 = 1;
        o->b171 = 4;
        actor_build_axis_flags(o->axes, &o->angle);
        for (i = 1; i < o->nparts; i++) {
            actor_build_axis_flags(o->parts[i]->axes, &o->parts[i]->rotation);
        }
    case 1:
        switch (o->phase) {
        case 0:
            if (o->owner >= 0) {
                if (((Anchor *)stage_control.controllers[o->owner])->phase != 2)
                    return;
                stage_prop_reset_motion_phase(o, 1);
                o->dir = -1;
                o->bounce = 1;
            } else if (collision_regions_contains_object(o, stage_control.controllers[12])) {
                stage_prop_reset_motion_phase(o, 1);
                o->dir = 2;
                o->bounce = 0;
            }
            break;
        case 1:
            if (++o->count >= 60) {
                o->b136 = 0;
                o->count = 0;
                audio_send_indexed_command_pair(64, &o->position);
            }
            switch (o->sub) {
            case 0:
                o->b126 = 0;
                o->status[2] = 240;
                o->status[0] = -1;
                o->b136 = 0;
                o->count = 0;
                if (o->bounce) {
                    o->dir = stage_bouncing_prop_random_dirs[rand() % 2];
                    o->sub++;
                } else {
                    o->dir = stage_bouncing_prop_variant_dirs[o->variant];
                    o->sub = 3;
                }
                o->timer = 30;
                o->velocity = stage_bouncing_prop_dir_velocities[o->dir];
                return;
            case 1:
                o->velocity.y -= 5.5f;
                if (collision_body_rising(o))
                    o->velocity.y = 0.0f;
                vector3_add(&o->position, &o->position, &o->velocity);
                vec3_int_add(&o->parts[0]->rotation, &o->parts[0]->rotation,
                             &stage_bouncing_prop_spin_steps[o->dir]);
                stage_prop_emit_periodic_smoke(o);
                if (--o->timer <= 0)
                    o->sub++;
                return;
            case 2:
                o->velocity.y -= 5.5f;
                if (collision_body_rising(o)) {
                    stage_prop_select_landing_phase(o);
                    goto impact;
                } else {
                    vector3_add(&o->position, &o->position, &o->velocity);
                    vec3_int_add(&o->parts[0]->rotation, &o->parts[0]->rotation,
                                 &stage_bouncing_prop_spin_steps[o->dir]);
                    return;
                }
            case 3:
                o->velocity.y -= 5.5f;
                if (collision_body_rising(o)) {
                    if (o->velocity.y < -27.5f) {
                        stage_prop_reset_motion_phase(o, 2);
                    impact:
                        audio_send_indexed_command_pair(84, &o->position);
                        camera_all_slots_start_shake(2, 20, 256, 30, 0);
                        return;
                    }
                    o->velocity.y = 0.0f;
                }
                vector3_add(&o->position, &o->position, &o->velocity);
                vec3_int_add(&o->parts[0]->rotation, &o->parts[0]->rotation,
                             &stage_bouncing_prop_spin_steps[o->dir]);
                stage_prop_emit_periodic_smoke(o);
                switch (o->dir) {
                case 0:
                    if (o->probe_x < 0.0f)
                        goto landing;
                    return;
                case 1:
                    if (!(o->probe_x > 0.0f))
                        return;
                    break;
                case 2:
                    if (!(o->probe_z < 0.0f))
                        return;
                    break;
                case 3:
                    if (!(o->probe_z > 0.0f))
                        return;
                    break;
                default:
                    return;
                }
            landing:
                stage_prop_select_landing_phase(o);
                return;
            }
            break;
        case 2:
            switch (o->sub) {
            case 0:
                o->sub++;
                o->timer = 10;
                o->rest_z = o->position.z;
                stage_prop_emit_smoke_puff(o);
            case 1:
                o->position.z =
                    o->rest_z + math_sin_angle16((int)o->timer << 13) * ((float)o->timer / 5.0f);
                o->timer--;
                if (o->timer <= 0) {
                    stage_prop_reset_motion_phase(o, 1);
                    o->position.z = o->rest_z;
                    return;
                }
            }
            break;
        case 3:
            o->visible = 0;
            o->status[0] = (o->status[1] = (o->status[2] = 0));
            stage_prop_reset_motion_phase(o, 4);
            audio_send_indexed_command_pair(65, &o->position);
            effects_spawn_configured_burst(&o->position, 1, 0, 0);
            item_spawn_random_thrown(&o->position, 0, 0);
            break;
        case 4:
            switch (o->sub) {
            case 0:
                o->sub++;
                o->timer = 180;
            case 1:
                o->timer--;
                if (o->timer <= 0) {
                    stage_prop_reset_motion_phase(o, 5);
                    o->position = stage_bouncing_prop_start_positions[o->variant];
                }
            }
            break;
        case 5:
            switch (o->sub) {
            case 0:
                o->sub++;
                o->timer = 60;
            case 1:
                o->timer--;
                if (o->timer & 4)
                    o->visible = 1;
                else
                    o->visible = 0;
                if (o->timer <= 0) {
                    stage_prop_reset_motion_phase(o, 0);
                    o->b126 = 1;
                    o->status[2] = -1;
                    o->visible = 1;
                }
            }
        }
    }
    return;
}
