/* @unit 0c06b484-0c06bb0c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_camera.h"
/* Jump toward the held target, then transition or integrate motion. */
/* Ride the held target: steer by the stick toward the command angle, strike or release on the buttons,
   escape on the guard buttons, and keep following the target's position. */
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind, type;
    char pad4[0x15 - 4];
    signed char phase, sub;
    char pad17[0x1b - 0x17];
    signed char effect_on;
    short timer, cooldown, strikes, timer4;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[0x4c - 0x40];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x41c - 0x120];
    signed char grab_id;
    char pad41d[0x430 - 0x41d];
    unsigned short buttons;
    char pad432[0x3717 - 0x432];
    signed char next_state, next_sub;
    char pad3719[0x3721 - 0x3719];
    signed char grab_state;
    char pad3722[0x374b - 0x3722];
    signed char busy;
    char pad374c[0x376c - 0x374c];
    Actor *held;
    char pad3770[0x3790 - 0x3770];
    float speed;
    char pad3794[0x37c4 - 0x3794];
    Vec3 destination;
    char pad37d0[0x3850 - 0x37d0];
    int steer_angle;
};
typedef struct {
    union {
        int full;
        short half;
    } angle;
    char pad[756];
} Command;
extern CameraHeading player_camera_headings[];
#define player_camera_headings ((Command *)player_camera_headings) /* this unit's view */
extern GameState game_state;
extern int actor_stick_held(Actor *);
extern int actor_stick_heading(Actor *);
extern int collision_region_find_by_kind(Actor *, int);
extern void actor_capture_pulse_effect(Actor *);
extern void actor_capture_close_effect(Actor *);
extern void vib_actor_start_pattern(Actor *, int);
extern void item_enter_state_seven(Actor *, int, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern float vector3_length(Vec3 *);
extern int anim_channels_update_playback(Actor *);
extern int vector3_add_in_place(Vec3 *, Vec3 *);
extern void item_enter_state(Actor *, int, int);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern int actor_button_100_pressed(Actor *);
extern int actor_resolve_attack_command(Actor *);
extern int actor_dispatch_context_action(Actor *, int);
void actor_ride_held_target_tick(Actor *e);
void actor_ride_landing_check_tick(Actor *e);

/* manual: share the integration tail and heading update after the landing test. */
void actor_hover_jump_to_target_tick(Actor *actor);


/* manual: share target steering after the landing test, preserving the signed angle quotient. */
void actor_update_jump_toward_target(Actor *actor)
{
    int angle, step;
    actor->busy = 1;
    actor->destination = actor->held->position;
    if (actor->velocity.y < 0.0f && !(actor->position.y > actor->destination.y + 50.0f)) {
        actor->position.x = actor->destination.x;
        actor->position.z = actor->destination.z;
        actor->position.y = actor->destination.y + 50.0f;
        actor->timer = 0;
        actor->cooldown = 0;
        actor->strikes = 0;
        actor->timer4 = 0;
        actor->heading = actor->held->heading;
        actor_set_animation_pair(actor, -1, 2, 35, -1, 2, 35);
        item_enter_state(actor->held, 5, actor->player);
        ++actor->phase;
        actor->effect_on = 0;
        return;
    }
    angle = vec_heading_toward(&actor->position, &actor->destination);
    actor->velocity.x = -(math_sin_angle16(angle) * actor->speed);
    actor->velocity.z = -(math_cos_angle16(angle) * actor->speed);
    step = (actor->heading - actor->held->heading) & 65535;
    if (step & 32768)
        step |= 0xffff0000;
    actor->heading += step / actor->timer;
}

void actor_ride_held_target_tick(Actor *e)
{
    int delta, hit;
    Vec3 pos;
    e->busy = 1;
    if (actor_stick_held(e)) {
        e->steer_angle =
            (unsigned short)(player_camera_headings[e->player].angle.half + actor_stick_heading(e));
        delta = (unsigned short)(*(short *)&e->steer_angle - e->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (delta <= -364) {
            e->heading -= 364;
            actor_capture_pulse_effect(e);
        } else if (delta >= 364) {
            e->heading += 364;
            actor_capture_pulse_effect(e);
        } else {
            e->heading += delta / 2;
        }
        if (game_state.frame % 20 == 0)
            vib_actor_start_pattern(e, 32);
    } else {
        actor_capture_close_effect(e);
    }
    if (e->buttons & 0x80 || e->buttons & 0x100 || (hit = collision_region_find_by_kind(e, 2))) {
        e->velocity.y = 30.0f;
        e->acceleration.y = -2.5f;
        e->velocity.x = -(math_sin_angle16(e->heading) * 5.0f);
        e->velocity.z = -(math_cos_angle16(e->heading) * 5.0f);
        e->acceleration.x = e->acceleration.z = 0.0f;
        e->busy = 1;
        e->position.y += 50.0f;
        actor_set_animation_pair(e, e->player, 0, 8, e->player, 0, 8);
        actor_capture_close_effect(e);
        e->grab_state = 0;
        e->phase++;
        return;
    }
    if (e->timer) {
        if (--e->timer == 0) {
            actor_set_animation_pair(e, -1, 2, 35, -1, 2, 35);
            e->models[0]->blend94 = e->models[0]->blend98 = 10.0f;
            e->models[1]->blend94 = e->models[1]->blend98 = 10.0f;
        }
    }
    if (!e->cooldown) {
        if (!e->strikes) {
            if (e->buttons & 0x200) {
                vib_actor_start_pattern(e, 33);
                item_enter_state_seven(e->held, e->player, 0);
                actor_set_animation_pair(e, -1, 2, 36, -1, 2, 36);
                e->timer = 8;
                e->cooldown = 12;
                e->strikes = 1;
                audio_send_indexed_command_pair(70, &e->position);
            }
        } else {
            item_enter_state_seven(e->held, e->player, 0);
            actor_set_animation_pair(e, -1, 2, 36, -1, 2, 36);
            e->timer = 8;
            e->cooldown = 14;
            e->strikes = e->strikes - 1;
        }
    } else {
        e->cooldown--;
    }
    pos = e->held->position;
    e->position.x = pos.x - math_sin_angle16(e->heading) * 30.0f;
    e->position.z = pos.z - math_cos_angle16(e->heading) * 30.0f;
    e->position.y = pos.y + 50.0f;
}

void actor_ride_landing_check_tick(Actor *e)
{
    int hit;
    if (e->velocity.y < 0.0f && (hit = actor_landing_check(e, 0, 0)) != 0) {
        actor_capture_close_effect(e);
        e->next_state = 6;
        e->next_sub = 0;
        actor_set_action(e, 6, 0);
    }
}

void actor_ride_state_dispatch(Actor *e)
{
    if ((!e->held || e->held->grab_id != e->grab_state) && e->phase != 2) {
        actor_capture_close_effect(e);
        e->next_state = 64;
        e->next_sub = 0;
        actor_set_action(e, 64, 0);
        return;
    }
    switch (e->phase) {
    case 0:
        actor_update_jump_toward_target(e);
        break;
    case 1:
        actor_ride_held_target_tick(e);
        break;
    case 2:
        actor_ride_landing_check_tick(e);
        break;
    }
}

void actor_dodge_step_or_attack_transition(Actor *e)
{
    if (actor_button_100_pressed(e)) {
        if (actor_stick_held(e))
            e->steer_angle = (unsigned short)(player_camera_headings[e->player].angle.half +
                                              actor_stick_heading(e));
        else
            e->steer_angle = (unsigned short)(e->heading + 0x8000);
        e->position.x += 50.0f * math_sin_angle16(e->steer_angle);
        e->position.z += 50.0f * math_cos_angle16(e->steer_angle);
        e->next_state = 5;
        e->next_sub = 0;
        actor_set_action(e, 5, 0);
        return;
    }
    if (!actor_resolve_attack_command(e))
        return;
    e->next_state = 7;
    e->next_sub = 12;
    actor_set_action(e, 7, 12);
    return;
}

void actor_ride_noop_a(void)
{
}

void actor_substate_dodge_or_action_dispatch(Actor *e)
{
    switch (e->sub) {
    case 0:
    case 1:
    case 3:
        if (actor_button_100_pressed(e)) {
            e->next_state = 5;
            e->next_sub = 0;
            actor_set_action(e, 5, 0);
            return;
        }
        if (actor_resolve_attack_command(e) && actor_dispatch_context_action(e, 0))
            ;
        break;
    case 2:
        break;
    }
}

void actor_ride_noop_b(void)
{
}

void actor_ride_noop_c(void)
{
}

void actor_ride_noop_d(void)
{
}

void actor_ride_noop_e(void)
{
}

void actor_ride_noop_f(void)
{
}

void actor_ride_noop_g(void)
{
}

void actor_ride_noop_h(void)
{
}

void actor_ride_noop_i(void)
{
}
