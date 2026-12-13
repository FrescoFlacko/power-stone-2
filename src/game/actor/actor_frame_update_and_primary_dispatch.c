/* @unit 0c06bb0c-0c06bfd4 @fill 00 -extra=a=400 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef struct {
    unsigned char type;
    char pad;
    short initial, time, limit;
} ActorTimer;
typedef struct {
    char pad0[0x90];
    float scale;
} Model;
typedef struct Actor {
    char pad0[1];
    signed char player;
    signed char kind;
    char pad3[0x14 - 3];
    signed char control;
    char pad15[0x28 - 0x15];
    Vec3 position;
    char pad34[0xac - 0x34];
    unsigned short flags;
    char padae[2];
    float glow;
    char padb4[0x118 - 0xb4];
    Model *models[2];
    char pad120[0x12a - 0x120];
    short rotation[3];
    char pad130[0x430 - 0x130];
    short motion;
    char pad432[0x3715 - 0x432];
    signed char action;
    char pad3716[1];
    signed char request;
    char pad3718[0x371c - 0x3718];
    signed char launch;
    signed char launch_mode;
    char pad371e[0x3721 - 0x371e];
    unsigned char command;
    char pad3722[0x3749 - 0x3722];
    signed char rotation_timer[3];
    char pad374c[0x3752 - 0x374c];
    signed char flag;
    signed char form;
    char pad3754[1];
    signed char old_form;
    char pad3756[0x375b - 0x3756];
    signed char paused;
    char pad375c[0x376c - 0x375c];
    int motion_flags;
    int launch_flags;
    char pad3774[0x37b0 - 0x3774];
    float size;
    char pad37b4[0x37c4 - 0x37b4];
    float step_x;
    char pad37c8[4];
    float step_z;
    char pad37d0[0x37f4 - 0x37d0];
    float smooth_x;
    char pad37f8[4];
    float smooth_z;
    char pad3800[0x3818 - 0x3800];
    short anim;
    char pad381a[2];
    short old_anim;
    char pad381e[0x382c - 0x381e];
    short rotation_hold[3];
    char pad3832[2];
    short old_motion;
    short older_motion;
    char pad3838[2];
    short request1;
    short request2;
    short pending;
    char pad3840[0x389c - 0x3840];
    ActorTimer timers[6];
    char pad38cc[0x38e5 - 0x38cc];
    signed char was_launched;
} Actor;

extern GameState game_state;
extern RoundPlayerFlags stage_control_round_player_flags;
extern void player_update_action_group(Actor *);
extern void boss_actor_tick_meters_and_phase(Actor *);
extern void actor_hit_reaction_dispatch(Actor *);
extern void actor_grab_carry_state_dispatch(Actor *);
extern void actor_carried_state_dispatch(Actor *);
extern int actor_update_hold_timers(Actor *);
extern void effect_spawn_linked_model_chains(Actor *);
extern float math_sin_angle16(int);
extern int collision_region_find_by_kind(Actor *, int);
extern int actor_stick_held(Actor *);
extern void actor_counter_38d4_update_thunk(Actor *);
extern void actor_update_form_model_visibility(Actor *);
extern float _builtin_fabsf(float);
void actor_dispatch_primary_state(Actor *actor);

void actor_frame_update(Actor *p)
{
    Vec3 old;
    GameState *round;
    float phase, step;
    if (p->kind == 12) {
        player_update_action_group(p);
        return;
    }
    if (p->kind == 13) {
        boss_actor_tick_meters_and_phase(p);
        return;
    }
    old = p->position;
    if (p->paused)
        return;
    if (p->request == 99) {
        switch (p->control) {
        case 0:
            actor_dispatch_primary_state(p);
            break;
        case 1:
            actor_hit_reaction_dispatch(p);
            break;
        case 2:
            actor_grab_carry_state_dispatch(p);
            break;
        case 3:
            actor_carried_state_dispatch(p);
            break;
        }
    }
    if (p->command == 41 && !p->control && p->action != 10) {
        actor_update_hold_timers(p);
    } else {
        p->request2 = 0;
        p->request1 = 0;
    }
    round = &game_state;
    if (round->stage == 2 && round->position_set == 1) {
        if (round->phase < 2) {
            p->rotation_timer[1] = 60;
            p->rotation_hold[1] = 0;
        }
        if (stage_control_round_player_flags.flags & (1 << p->player)) {
            p->rotation_timer[1] = 2;
            p->rotation_hold[1] = 0;
        }
    }
    if (!round->phase) {
        p->rotation_timer[1] = 2;
        p->rotation_hold[1] = 0;
    }
    if (p->rotation_timer[0]) {
        p->rotation_timer[0]--;
        p->rotation[0] = p->rotation_hold[0];
    }
    if (p->rotation_timer[1]) {
        p->rotation_timer[1]--;
        p->rotation[1] = p->rotation_hold[1];
    }
    if (p->rotation_timer[2]) {
        p->rotation_timer[2]--;
        p->rotation[2] = p->rotation_hold[2];
    }
    if (p->size != 1.0f && (p->old_form != p->form || p->old_anim != p->anim)) {
        p->size = 1.0f;
        p->models[1]->scale = p->models[0]->scale = p->size;
    }
    p->motion_flags = 0;
    if (p->launch_mode == 1)
        p->launch_flags = 0;
    if (p->kind == 14 && p->launch && !p->was_launched)
        effect_spawn_linked_model_chains(p);
    p->was_launched = 0;
    if (p->timers[3].type == 65) {
        p->flags |= 0x400;
        if (p->timers[3].time > p->timers[3].limit) {
            p->glow = 0.0f;
        } else {
            if ((phase = (float)((p->timers[3].limit - p->timers[3].time) % 180)) < 50.0f) {
                p->glow = _builtin_fabsf(
                    math_sin_angle16((int)((float)(int)(phase * 3.6f) * 65536.0f / 360.0f)));
            } else {
                p->glow = 0.0f;
            }
            if (p->glow > 1.0f)
                p->glow = 1.0f;
        }
    }
    if (!p->control) {
        int action = p->action;
        if (action != 20 && action != 26) {
            if (round->stage == 3 && collision_region_find_by_kind(p, 7)) {
                p->step_x = p->position.x - old.x;
                p->step_z = p->position.z - old.z;
                step = actor_stick_held(p) ? 0.35f : 0.04f;
                if ((p->step_x - p->smooth_x < 0.0f ? -p->step_x + p->smooth_x
                                                    : p->step_x - p->smooth_x) > step) {
                    if (p->step_x > p->smooth_x)
                        p->smooth_x += step;
                    else
                        p->smooth_x -= step;
                } else {
                    p->smooth_x = p->step_x;
                }
                if ((p->step_z - p->smooth_z < 0.0f ? -p->step_z + p->smooth_z
                                                    : p->step_z - p->smooth_z) > step) {
                    if (p->step_z > p->smooth_z)
                        p->smooth_z += step;
                    else
                        p->smooth_z -= step;
                } else {
                    p->smooth_z = p->step_z;
                }
                p->position.x = old.x + p->smooth_x;
                p->position.z = old.z + p->smooth_z;
            }
        }
    }
    actor_counter_38d4_update_thunk(p);
    actor_update_form_model_visibility(p);
    p->older_motion = p->old_motion;
    p->old_motion = p->motion;
}

extern int actor_update_animation_flags(Actor *);
extern int round_is_active_stage_three(void);
extern int actor_recoil_slide_step(Actor *);
extern void (*const actor_primary_state_handlers[])(Actor *);
void actor_dispatch_primary_state(Actor *actor)
{
    int state = actor->action;
    int result;
    if (state != 7 && state != 26) {
        if ((result = actor_update_animation_flags(actor)) != 0)
            return;
    }
    if ((actor->pending && (actor->action != 26)) && round_is_active_stage_three()) {
        if (actor_recoil_slide_step(actor)) {
            if ((state = actor->action) == 38) {
                actor->position.y += 1.0f;
                return;
            }
            return;
        }
    } else
        actor->flag = 0;
    actor_primary_state_handlers[actor->action](actor);
}

extern unsigned char anim_channels_update_playback(void *);
void actor_state_update_playback(void *actor)
{
    anim_channels_update_playback(actor);
}
