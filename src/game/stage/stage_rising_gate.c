/* @unit 0c0e0c78-0c0e0fec @fill 00 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* Rising gate: while the round runs, wait for the round's step 5, then hold, shake, lift its gate part
   with dust bursts, and lower it again shedding sparks before re-arming. */
typedef struct Child {
    char pad0[6];
    short flags;
    char pad8[0x28 - 8];
    Vec3 position;
    char pad34[0x6c - 0x34];
    Vec3 offset;
    char axes[0x10];
} Child;
typedef struct Obj {
    signed char active, owner_id, variant;
    char pad3[0x14 - 3];
    signed char phase, step, sub;
    char pad17[0x1c - 0x17];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    char axes[0xa8 - 0x34];
    signed char hidden;
    char pada9[3];
    short flags;
    char padae[0xc0 - 0xae];
    int count;
    Child *children[2];
    char padcc[0x12a - 0xcc];
    short glow;
    char pad12c[0x136 - 0x12c];
    signed char glow_step;
} Obj;
extern signed char stage_area;
extern int stage_rising_gate_timers[4];
extern int stage_rising_gate_sounds[];
extern StageControl stage_control;
extern void object_destroy_and_unlink(Obj *);
extern void actor_select_stage_animation(Obj *, int);
extern void actor_build_axis_flags(void *, void *);
extern void stage_object_set_state(Obj *, int);
extern int rand(void);
extern float math_cos_angle16(int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void matrix_extract_translation_vec3(Vec3 *, Vec3 *);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern void smoke_puff_spawn_rgb_with_vel(Vec3 *, Vec3 *, float, float, float, float);

void stage_rising_gate_tick(Obj *p)
{
    int i;
    Vec3 v, vel;
    if (stage_area != 2) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->phase++;
        p->hidden = 1;
        actor_select_stage_animation(p, 6);
        actor_build_axis_flags(&p->flags, p->axes);
        for (i = 0; i < p->count; i++) {
            actor_build_axis_flags(&p->children[i]->flags, p->children[i]->axes);
        }
    case 1:
        switch (p->step) {
        case 0:
            if (((Obj *)stage_control.controllers[7])->step != 5)
                return;
            stage_object_set_state(p, 1);
            p->sub = 0;
            p->timer = stage_rising_gate_timers[rand() % 4];
            return;
        case 1:
            switch (p->sub) {
            case 0:
                if (--p->timer <= 0) {
                    p->sub++;
                    p->timer = 30;
                }
                break;
            case 1:
                p->children[0]->offset.x = math_cos_angle16(p->timer << 13) * 10.0f;
                if (--p->timer <= 0) {
                    p->sub++;
                    p->children[0]->offset.x = 0.0f;
                    p->glow = 15;
                    p->glow_step = 0;
                    audio_send_indexed_command_pair(stage_rising_gate_sounds[p->variant],
                                                    &p->position);
                }
                break;
            case 2:
                p->children[0]->offset.z += 86.66666412353516f;
                if (!(p->children[0]->offset.z < 1300.0f)) {
                    p->sub++;
                    p->glow = 0;
                }
                matrix_extract_translation_vec3(&p->children[0]->position, &v);
                v.z += 180.0f;
                v.y -= 20.0f;
                v.x += 180.0f;
                smoke_puff_spawn_rgb_single(&v, 0.9f, 0.83f, 0.63f, 3.0f);
                v.x -= 360.0f;
                smoke_puff_spawn_rgb_single(&v, 0.9f, 0.83f, 0.63f, 3.0f);
                break;
            case 3:
                p->children[0]->offset.z -= 23.636363983154297f;
                if (!(p->children[0]->offset.z > 0.0f)) {
                    p->sub++;
                    stage_object_set_state(p, 0);
                    return;
                }
                p->timer++;
                if (p->timer & 1)
                    return;
                matrix_extract_translation_vec3(&p->children[0]->position, &v);
                v.z += 180.0f;
                v.y -= 20.0f;
                v.x += ((float)(rand() % 32) - 16.0f) / 16.0f * 120.0f;
                vel.x = vel.y = 0.0f;
                vel.z = -15.757575988769531f;
                smoke_puff_spawn_rgb_with_vel(&v, &vel, 0.9f, 0.83f, 0.63f, 3.0f);
                break;
            }
            break;
        }
        break;
    }
}
