/* @unit 0c0df294-0c0df782 @fill 00:EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* Rolling stage drum: wobble until the round's step 9, then roll with dust, knock back players it hits,
   emit per-wave paired effects, and stop when the round reaches step 11. */
typedef struct Model {
    char pad0[0x28];
    Vec3 position;
    char pad34[0x80 - 0x34];
    int roll;
} Model;
typedef struct Obj {
    char pad0[0x14];
    signed char phase, step;
    char pad16[0x1c - 0x16];
    short timer, wobble, ticks, wave;
    char pad24[0x28 - 0x24];
    Vec3 position;
    char pad34[0x4c - 0x34];
    Vec3 velocity;
    Vec3 home;
    char pad64[0xa8 - 0x64];
    signed char hidden, pada9, solid, layer;
    char padac[0xc4 - 0xac];
    Model *models[2];
    char padcc[0x128 - 0xcc];
    short reach, glow;
    char pad12c[2];
    short flags[1];
    char pad130[0x136 - 0x130];
    signed char glow_step;
} Obj;
typedef struct Wave {
    float x, y;
    int pair, count;
} Wave;
typedef struct Pair {
    int a, b;
} Pair;
typedef Ang3 Turn;
extern StageControl stage_control;
extern signed char stage_area;
extern Wave stage_drum_waves[];
extern Pair stage_drum_wave_turn_pairs[];
extern Turn stage_drum_wave_turns[2];
extern Vec3 stage_drum_wave_origin;
extern void effect_pair_vectors_spawn(signed char, Vec3 *, Turn *, Turn *, int);
extern void object_destroy_and_unlink(Obj *);
extern int rand(void);
extern void matrix_extract_translation_vec3(Vec3 *, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void smoke_puff_spawn_rgb_with_vel(Vec3 *, Vec3 *, float, float, float, float);
extern int round_is_active_stage_three(void);
extern void actor_select_stage_animation(Obj *, int);
extern int collision_regions_contains_object(Obj *, Obj *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void adxt_play_track_from_entry(int, int);
extern void camera_all_slots_start_shake(int, int, int, int, int);
void stage_drum_wave_effect(Obj *p);

void stage_drum_wave_effect(Obj *p)
{
    Wave *w = &stage_drum_waves[p->wave];
    stage_drum_wave_origin.x = w->y;
    stage_drum_wave_turns[0].y = stage_drum_wave_turn_pairs[w->pair].a;
    stage_drum_wave_turns[1].y = stage_drum_wave_turn_pairs[w->pair].b;
    effect_pair_vectors_spawn(1, &stage_drum_wave_origin, &stage_drum_wave_turns[0],
                              &stage_drum_wave_turns[1], w->count);
    p->wave++;
}

void stage_drum_wave_check(Obj *p)
{
    Wave *w = &stage_drum_waves[p->wave];
    if (!(p->position.x < w->x))
        stage_drum_wave_effect(p);
}

void stage_drum_dust(Obj *p)
{
    Vec3 pos, vel, origin;
    int angle, i;
    if (p->ticks & 7)
        return;
    angle = (rand() % 16) * 512;
    matrix_extract_translation_vec3(&p->models[0]->position, &origin);
    for (i = 0; i < 4; i++) {
        pos = origin;
        pos.y -= 375.0f;
        pos.z += 300.0f * math_cos_angle16(angle);
        pos.x += 300.0f * math_sin_angle16(angle);
        vel.x = p->velocity.x;
        vel.y = vel.z = 0.0f;
        angle += 6553;
        smoke_puff_spawn_rgb_with_vel(&pos, &vel, 0.63f, 0.58f, 0.44f, 3.0f);
    }
}

void stage_drum_tick(Obj *p)
{
    int i;
    if (stage_area != 1) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->phase++;
        p->hidden = 1;
        p->solid = 1;
        p->layer = 8;
        p->home = p->position;
        p->reach = 64;
        actor_select_stage_animation(p, 2);
        p->flags[0] |= 16;
        p->wave = 0;
    case 1:
        if (!round_is_active_stage_three())
            return;
        switch (p->step) {
        case 0:
            p->position = p->home;
            p->glow = 0;
        case 1:
            if (stage_control.subphase == 8) {
                p->step++;
                p->wobble = 0;
            }
            break;
        case 2:
            p->wobble++;
            if (p->wobble & 1)
                p->position.z += 10.0f;
            else
                p->position.z -= 10.0f;
            if (stage_control.timer == 120)
                stage_drum_wave_effect(p);
            if (stage_control.subphase == 9) {
                p->step++;
                p->position.z = p->home.z;
                p->velocity.x = 0.0f;
                p->glow = -1;
                p->glow_step = 0;
                p->ticks = 0;
                audio_send_indexed_command_pair(67, &p->position);
                adxt_play_track_from_entry(8, 0);
            }
            break;
        case 3:
            p->velocity.x += 0.2f;
            if (p->velocity.x > 5.6f)
                p->velocity.x = 5.6f;
            p->position.x += p->velocity.x;
            p->models[0]->roll -= (int)(p->velocity.x * 26214.4f / 360.0f);
            stage_drum_dust(p);
            if (stage_control.subphase == 11) {
                p->step = 5;
                camera_all_slots_start_shake(2, 30, 256, 30, 0);
                return;
            }
            for (i = 0; i < 4; i++) {
                if (stage_control.controllers[i + 1]) {
                    if (collision_regions_contains_object(p, stage_control.controllers[i + 1])) {
                        p->step = 4;
                        p->timer = 30;
                        p->wobble = 20;
                        p->glow = 0;
                        audio_send_indexed_command_pair(68, &p->position);
                        camera_all_slots_start_shake(2, 20, 256, 30, 0);
                        break;
                    }
                }
            }
            if (++p->ticks >= 60) {
                p->glow_step = 0;
                p->ticks = 0;
                audio_send_indexed_command_pair(67, &p->position);
            }
            stage_drum_wave_check(p);
            break;
        case 4:
            if (p->wobble) {
                --p->wobble;
                if (p->wobble & 1)
                    p->position.z += (float)(p->wobble * 2);
                else
                    p->position.z -= (float)(p->wobble * 2);
                if (!p->wobble)
                    p->position.z = p->home.z;
            }
            if (--p->timer <= 0) {
                p->step = 3;
                p->velocity.x = 0.0f;
                p->glow = -1;
                p->glow_step = 0;
                p->ticks = 0;
            }
            break;
        case 5:
            break;
        }
        break;
    }
}
