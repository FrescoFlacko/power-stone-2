/* @unit 0c069a04-0c06a264 @fill 00 -extra=a=400 */
#include "ps2_camera.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Actor {
    char pad0[0x1];
    signed char player;
    char pad2[0x15 - 0x2];
    signed char subphase;
    signed char sub;
    signed char mode;
    char pad18[0x1c - 0x18];
    short timer;
    short countdown;
    short counter;
    char pad22[0x2c - 0x22];
    float y;
    char pad30[0x38 - 0x30];
    int heading;
    char pad3c[0x4c - 0x3c];
    float vx;
    float vy;
    float vz;
    char pad58[0x118 - 0x58];
    Model *models[2];
    char pad120[0x130 - 0x120];
    signed char b130;
    char pad131[0x160 - 0x131];
    float f160;
    char pad164[0x430 - 0x164];
    unsigned short buttons;
    char pad432[0x3717 - 0x432];
    signed char next_state;
    signed char next_sub;
    char pad3719[0x371d - 0x3719];
    signed char b371d;
    char pad371e[0x3732 - 0x371e];
    signed char b3732;
    signed char b3733;
    signed char b3734;
    unsigned char b3735;
    char pad3736[0x3737 - 0x3736];
    signed char b3737;
    char pad3738[0x3741 - 0x3738];
    signed char b3741;
    char pad3742[0x3744 - 0x3742];
    signed char b3744[4];
    char pad3748[0x37b0 - 0x3748];
    float speed_scale;
    float ground_y;
    char pad37b8[0x37bc - 0x37b8];
    float f37bc;
} Actor;
typedef CameraHeading AngleEntry;
extern AngleEntry player_camera_headings[];
extern int actor_resolve_attack_command(Actor *);
extern int actor_dispatch_context_action(Actor *, int);
extern int actor_check_target_dash_direction(Actor *);
extern int actor_apply_special_grab_action(Actor *, int);
extern int actor_button_100_pressed(Actor *);
extern int actor_stick_held(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, signed char, signed char);
extern int actor_command_pair_select(Actor *);
extern int actor_set_stance_on_flag80(Actor *);
extern int actor_check_opponent_grab_range(Actor *);
extern int actor_target_within_attack_range(Actor *);
extern void actor_apply_uniform_model_scale(Actor *, float);
extern void actor_snap_to_ground_shape(Actor *);
extern void actor_spawn_landing_surface_effect(Actor *);
extern int actor_stick_heading(Actor *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern int actor_enter_knockback_state(Actor *);
extern int actor_tick_press_counter(Actor *, signed char *);

void actor_neutral_input_poll(Actor *p)
{
    int r;
    switch (p->subphase) {
    case 0:
        if (p->b371d != 2)
            goto move;
        p->next_state = 0;
        p->next_sub = 0;
        actor_set_action(p, 0, 0);
        break;
    move:
        if (actor_resolve_attack_command(p) && actor_dispatch_context_action(p, 0))
            return;
        if ((r = actor_check_target_dash_direction(p)) != 0)
            actor_apply_special_grab_action(p, r);
        return;
    case 1:
        if (actor_button_100_pressed(p)) {
            p->next_state = 5;
            p->next_sub = 6;
            actor_set_action(p, 5, 6);
            return;
        }
        break;
    }
}

void actor_air_attack_landing_check(Actor *p)
{
    int result;
    int land;
    if (p->b3732 == 0 && p->b3737 <= p->b3735) {
        if ((signed char)(result = actor_command_pair_select(p))) {
            if (p->b130)
                p->b3734 = result;
            else {
                p->b3733 = result - 1;
                actor_set_action(p, 7, 0);
                return;
            }
        }
        if (actor_set_stance_on_flag80(p)) {
            actor_set_action(p, 7, 6);
            return;
        }
    }
    switch (p->b3732) {
    case 0:
    case 1:
        if (!(land = actor_landing_check(p, 0, 0)))
            break;
        if (land == 1)
            break;
        p->next_state = 6;
        p->next_sub = 0;
        actor_set_action(p, 6, 0);
        return;
    }
}

void actor_air_state_noop_a(void)
{
}

void actor_grab_range_countdown(Actor *p)
{
    switch (p->subphase) {
    case 0:
    default:
        if (--p->timer == 0 && actor_check_opponent_grab_range(p) == 1) {
            actor_set_action(p, 11, 0);
            return;
        }
        break;
    case 1:
        if (--p->timer == 0 && actor_target_within_attack_range(p)) {
            actor_set_action(p, 28, 0);
            return;
        }
        break;
    }
}

void actor_air_state_noop_b(void)
{
}

void actor_air_state_noop_c(void)
{
}

void actor_air_state_noop_d(void)
{
}

void actor_speed_scale_run_tick(Actor *p)
{
    if (actor_button_100_pressed(p)) {
        p->next_state = 5;
        p->next_sub = 6;
        actor_set_action(p, 5, 6);
        return;
    }
    if (p->countdown) {
        if (--p->countdown == 0)
            actor_apply_uniform_model_scale(p, 1.0f);
        else {
            p->speed_scale -= (p->speed_scale - 1.0f) / p->countdown;
            actor_apply_uniform_model_scale(p, p->speed_scale);
        }
    }
    if (p->buttons & 0x280) {
        actor_apply_uniform_model_scale(p, 2.0f);
        p->countdown = 120;
    }
    if (actor_stick_held(p) ? 1 : 0) {
        if (actor_landing_check(p, 0, 0) == 2 && !(_builtin_fabsf(p->y - p->ground_y) > 10.0f))
            goto snap;
        p->b371d = 0;
    }
    p->next_state = 0;
    p->next_sub = 0;
    actor_set_action(p, 0, 0);
    return;
snap:
    actor_snap_to_ground_shape(p);
}

void actor_landing_recovery_tick(Actor *p)
{
    int land;
    if (p->timer)
        p->timer--;
    if (land = actor_landing_check(p, 0, 0)) {
        p->vy = 0.0f;
        if (land == 2) {
            if (--p->countdown < 0) {
                if (p->f160 > 0.0f)
                    goto wake;
                else {
                    actor_set_action(p, 22, 0);
                    return;
                }
            }
            actor_snap_to_ground_shape(p);
            if (p->counter == 0) {
                actor_spawn_landing_surface_effect(p);
                p->counter++;
            }
        } else if (!(p->f160 > 0.0f))
            p->countdown = 120;
    } else if (p->f160) {
        p->next_state = 5;
        p->next_sub = 7;
        actor_set_action(p, 5, 7);
        return;
    }
    if (p->f160 > 0.0f && !p->timer) {
    wake:
        p->next_state = 15;
        p->next_sub = 0;
        actor_set_action(p, 15, 0);
        return;
    }
}

signed char actor_stick_steer_velocity_tick(Actor *p)
{
    int d;
    float speed;
    if (actor_stick_held(p) || p->countdown) {
        if (p->countdown == 0) {
            d = (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
            d = (unsigned short)(d - p->heading);
            if (d & 0x8000)
                d |= 0xffff0000;
            if (d <= -1456)
                p->heading -= 1456;
            else if (d >= 1456)
                p->heading += 1456;
            else
                p->heading += d / 2;
            p->heading &= 0xffff;
        }
        if (p->mode == 0)
            speed = 12.0f;
        else
            speed = 8.0f;
        p->vx = math_sin_angle16(p->heading) * speed;
        p->vz = math_cos_angle16(p->heading) * speed;
        p->counter = 4;
    } else if (--p->counter <= 0) {
        actor_set_animation_pair(p, -1, 4, 62, -1, 4, 62);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->mode = 2;
        return 1;
    }
    if (p->countdown)
        p->countdown--;
    return 0;
}

void actor_hold_timer_exit_tick(Actor *p)
{
    if (p->buttons & 0x100) {
        p->next_state = 5;
        p->next_sub = 0;
        actor_set_action(p, 5, 0);
        return;
    }
    if (--p->timer > 0)
        return;
    if (p->f37bc) {
        p->next_state = 64;
        p->next_sub = 0;
        actor_set_action(p, 64, 0);
        return;
    } else {
        p->next_state = 17;
        p->next_sub = p->b3741;
        actor_set_action(p, 17, p->b3741);
        return;
    }
}

void actor_dash_landing_tick(Actor *p)
{
    int r;
    if (actor_stick_steer_velocity_tick(p))
        return;
    if (r = actor_landing_check(p, 1, 0)) {
        if (r == 2) {
            p->next_state = 13;
            p->next_sub = 0;
            actor_set_action(p, 13, 0);
            return;
        }
    } else {
        p->next_state = 5;
        p->next_sub = 7;
        actor_set_action(p, 5, 7);
        return;
    }
}

void actor_dash_timer_tick(Actor *p)
{
    int r;
    if (actor_stick_steer_velocity_tick(p))
        return;
    if (!--p->timer || (p->buttons & 0x280)) {
        actor_set_animation_pair(p, -1, 4, 62, -1, 4, 62);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->timer = 10;
        p->mode++;
        return;
    }
    if (p->buttons & 0x100) {
        p->next_state = 5;
        p->next_sub = 0;
        actor_set_action(p, 5, 0);
        return;
    }
    if (r = actor_landing_check(p, 1, 0)) {
        if (r == 2) {
            p->next_state = 13;
            p->next_sub = 0;
            actor_set_action(p, 13, 0);
            return;
        }
    } else {
        p->next_state = 5;
        p->next_sub = 7;
        actor_set_action(p, 5, 7);
        return;
    }
}

void actor_dash_mode_dispatch(Actor *p)
{
    switch (p->mode) {
    case 0:
        actor_dash_landing_tick(p);
        break;
    case 1:
        actor_dash_timer_tick(p);
        break;
    case 2:
        break;
    }
}

void actor_dash_state_dispatch(Actor *p)
{
    switch (p->sub) {
    case 0:
        actor_hold_timer_exit_tick(p);
        break;
    case 1:
        actor_dash_mode_dispatch(p);
        break;
    }
}

void actor_stand_input_tick(Actor *p)
{
    int r;
    switch (p->counter) {
    case 0:
    default:
        if (actor_resolve_attack_command(p) && actor_dispatch_context_action(p, 0))
            return;
        if ((r = actor_check_target_dash_direction(p)) != 0) {
            actor_apply_special_grab_action(p, r);
            return;
        }
        if (r = actor_landing_check(p, 0, 0)) {
            if (r == 2) {
                p->next_state = 0;
                p->next_sub = 0;
                actor_set_action(p, 0, 0);
            }
        } else {
            p->next_state = 5;
            p->next_sub = 7;
            actor_set_action(p, 5, 7);
        }
        if (actor_button_100_pressed(p)) {
            p->next_state = 4;
            p->next_sub = 0;
            actor_set_action(p, 4, 0);
            return;
        }
        if (actor_stick_held(p))
            actor_enter_knockback_state(p);
        return;
    case 4:
    case 9:
        if (!p->timer) {
            if (actor_resolve_attack_command(p) && actor_dispatch_context_action(p, 2))
                return;
        } else
            p->timer = p->timer - 1;
        return;
    case 5:
    case 6:
    case 7:
    case 8:
        return;
    }
}

void actor_press_counter_tail(int p)
{
    actor_tick_press_counter((Actor *)p, ((Actor *)p)->b3744);
}
