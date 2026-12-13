/* @unit 0c06adac-0c06b484 @fill 00 */
#include "ps2_math.h"
#include "ps2_camera.h"
typedef struct {
    char reserved_00[0x10];
    int value;
    char reserved_14[0x94 - 0x14];
    float scale_x;
    float scale_y;
} ActorLink;
typedef struct {
    char reserved_00[0x24];
    short id;
    char reserved_26[0x28 - 0x26];
    Vec3 position;
    char reserved_34[0x38 - 0x34];
    int heading;
    char reserved_3c[0x41c - 0x3c];
    unsigned char kind;
} Target;
typedef struct {
    char reserved_00;
    signed char player;
    signed char kind;
    char reserved_03[0x15 - 0x03];
    signed char mode;
    char reserved_16[0x1c - 0x16];
    short timer;
    short delay;
    char reserved_20[0x28 - 0x20];
    Vec3 position;
    char reserved_34[0x38 - 0x34];
    int heading;
    char reserved_3c[0x4c - 0x3c];
    float vel_x, vel_y, vel_z;
    char reserved_58[0x5c - 0x58];
    float fall;
    char reserved_60[0x118 - 0x60];
    ActorLink *model;
    ActorLink *link;
    char reserved_120[0x131 - 0x120];
    signed char grounded_pending;
    char reserved_132[0x160 - 0x132];
    float steer;
    char reserved_164[0x430 - 0x164];
    unsigned short input;
    char reserved_432[0x3717 - 0x432];
    signed char action;
    signed char phase;
    char reserved_3719;
    signed char lit;
    char reserved_371b;
    signed char toggled;
    char reserved_371d[0x3749 - 0x371d];
    signed char charging;
    char reserved_374a[0x3768 - 0x374a];
    Target *target;
    char reserved_376c[0x3790 - 0x376c];
    float speed;
    char reserved_3794[0x37b8 - 0x3794];
    float glow;
    char reserved_37bc[0x37c4 - 0x37bc];
    Vec3 goal;
} Actor;

void actor_set_action(Actor *, signed char, signed char);
void player_reload_form_model(Actor *);
int actor_landing_check(Actor *, int, int);
int actor_button_100_pressed(Actor *);
int actor_set_stance_on_flag80(Actor *);
void actor_play_knockdown_pose_secondary(Actor *);
void actor_select_common_animation(Actor *, int);
void actor_play_knockdown_pose_primary(Actor *);
int actor_stick_held(Actor *);
float math_sin_angle16(int);
float math_cos_angle16(int);
int actor_stick_heading(Actor *);
int vec_heading_toward(Vec3 *, Vec3 *);
int item_check_player_interaction(Target *, int, Actor *);
void score_table_record_unique_item(int, int, int);
void actor_attach_picked_item(Actor *, Target *);
typedef CameraHeading ControlSlot;
extern ControlSlot player_camera_headings[];

void actor_charge_glow_tick(Actor *actor)
{
    if (actor->timer > 180) {
        actor->action = 64;
        actor->phase = 0;
        actor_set_action(actor, 64, 0);
        return;
    }
    if (actor->timer == 30) {
        if (actor->toggled == 0) {
            actor->toggled = 1;
            actor->glow = 100.0f;
            if (actor->kind == 14)
                goto count;
            actor->lit = 1;
        } else {
            actor->lit = 0;
            actor->toggled = 0;
        }
        player_reload_form_model(actor);
    }
count:
    actor->timer++;
    switch (actor->mode) {
    case 0:
        break;
    case 1:
        if (actor_landing_check(actor, 0, 0)) {
            actor->action = 6;
            actor->phase = 0;
            actor_set_action(actor, 6, 0);
            return;
        }
        break;
    }
}

void actor_mode_noop(void)
{
}

int actor_try_start_dash_mode(Actor *actor)
{
    if (actor_button_100_pressed(actor) || actor_set_stance_on_flag80(actor) ||
        (actor->input & 0x200)) {
        actor_play_knockdown_pose_secondary(actor);
        actor_select_common_animation(actor, 2);
        actor->speed = 30.0f;
        actor->delay = 40;
        actor->link->value = 0;
        actor->mode = 3;
        return 1;
    }
    return 0;
}

void actor_charge_height_clamp_tick(Actor *actor)
{
    if (actor->position.y > 1000.0f)
        return;
    actor_play_knockdown_pose_primary(actor);
    actor->link->value = 0;
    actor->position.y = 1000.0f;
    actor->mode++;
}

void actor_charge_glide_tick(Actor *actor)
{
    int spin;

    if (actor_landing_check(actor, 0, 0)) {
        actor->fall = 0.0f;
        actor->vel_y = 0.0f;
    }
    if (actor->speed > 0.0f)
        /* Unary plus keeps the subtraction of the positive constant (fsub, constant loaded first). */
        actor->speed = actor->speed - +0.11111111f;
    else
        actor->speed = 0.0f;
    actor->vel_x = math_sin_angle16(actor->heading) * actor->speed;
    actor->vel_z = math_cos_angle16(actor->heading) * actor->speed;
    if (actor->steer) {
        if (actor_try_start_dash_mode(actor))
            return;
        if (actor_stick_held(actor)) {
            actor_play_knockdown_pose_secondary(actor);
            if (actor->speed < 8.0f)
                actor->speed = 8.0f;
            actor_select_common_animation(actor, 1);
            actor->mode++;
        }
    } else {
        actor->heading += 182;
    }
    if ((spin = actor->link->value) != 0) {
        if (spin & 0x8000)
            spin |= 0xffff0000;
        if (spin > 0)
            actor->link->value -= 109;
        else
            actor->link->value += 109;
    }
}

void actor_charge_steer_tick(Actor *actor)
{
    int delta, turn;

    if (actor_landing_check(actor, 0, 0))
        actor->vel_y = actor->fall = 0.0f;
    if (actor->grounded_pending)
        actor_select_common_animation(actor, 1);
    if (actor_try_start_dash_mode(actor))
        return;
    if (actor_stick_held(actor)) {
        delta = (player_camera_headings[actor->player].angle + actor_stick_heading(actor)) & 0xffff;
        delta = (delta - actor->heading) & 0xffff;
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (delta <= -1456) {
            actor->heading -= 1456;
            actor->link->value += 182;
        } else if (delta >= 1456) {
            actor->heading += 1456;
            actor->link->value -= 182;
        } else {
            actor->heading += delta / 2;
            if ((turn = actor->link->value) != 0) {
                if (turn & 0x8000)
                    turn |= 0xffff0000;
                if (turn > 0)
                    actor->link->value -= 109;
                else
                    actor->link->value += 109;
            }
        }
        actor->heading &= 0xffff;
        actor->link->value &= 0xffff;
        actor->speed = actor->speed + 0.25f;
        if (actor->speed > 10.0f)
            actor->speed = 10.0f;
        actor->vel_x = math_sin_angle16(actor->heading) * actor->speed;
        actor->vel_z = math_cos_angle16(actor->heading) * actor->speed;
    } else {
        actor_play_knockdown_pose_primary(actor);
        actor->model->scale_x = actor->model->scale_y = 10.0f;
        actor->link->scale_x = actor->link->scale_y = 10.0f;
        actor->mode = 1;
        return;
    }
    actor->charging = 0;
    turn = actor->link->value;
    if (turn & 0x8000)
        turn |= 0xffff0000;
    if (turn > 8192)
        actor->link->value = 8192;
    if (turn < -8192)
        actor->link->value = -8192;
}

void actor_charge_brake_tick(Actor *actor)
{
    float *speed = &actor->speed;

    *speed -= (*speed - 5.0f) / (float)actor->delay;
    if (--actor->delay == 0) {
        actor->speed = 0.0f;
        actor->mode = 1;
        return;
    }
    if (actor->delay == 10) {
        actor_play_knockdown_pose_primary(actor);
        actor->model->scale_x = actor->model->scale_y = 15.0f;
        actor->link->scale_x = actor->link->scale_y = 15.0f;
    }
    actor->charging = 0;
    actor->vel_x = math_sin_angle16(actor->heading) * actor->speed;
    actor->vel_z = math_cos_angle16(actor->heading) * actor->speed;
}

void actor_charge_mode_dispatch(Actor *actor)
{
    actor->charging = 1;
    switch (actor->mode) {
    case 0:
        actor_charge_height_clamp_tick(actor);
        break;
    case 1:
        actor_charge_glide_tick(actor);
        break;
    case 2:
        actor_charge_steer_tick(actor);
        break;
    case 3:
        actor_charge_brake_tick(actor);
        break;
    }
}

void actor_charge_unused_hook_a(void)
{
}

void actor_charge_unused_hook_b(void)
{
}

void actor_pursue_carried_target_tick(Actor *actor)
{
    Target *target;
    int landed, angle, delta;

    if (actor->target == 0 || (actor->target->kind != 72 && actor->target->kind != 70)) {
        if (!(actor->vel_y < 0.0f) || !(landed = actor_landing_check(actor, 0, 0)))
            return;
        if (landed == 2) {
            actor->action = 6;
            actor->phase = 1;
            actor_set_action(actor, 6, 1);
        } else {
            actor->action = 6;
            actor->phase = 0;
            actor_set_action(actor, 6, 0);
        }
        return;
    }
    actor->goal = actor->target->position;
    if (actor->vel_y < 0.0f && !(actor->position.y > actor->goal.y + 50.0f)) {
        if (item_check_player_interaction(actor->target, 0, actor)) {
            score_table_record_unique_item(actor->player, target->kind,
                                           (target = actor->target)->id);
            actor_attach_picked_item(actor, actor->target);
        }
        actor->action = 64;
        actor->phase = 0;
        actor_set_action(actor, 64, 0);
        return;
    }
    angle = vec_heading_toward(&actor->position, &actor->goal);
    actor->vel_x = -(math_sin_angle16(angle) * actor->speed);
    actor->vel_z = -(math_cos_angle16(angle) * actor->speed);
    delta = (unsigned short)(actor->heading - actor->target->heading);
    if (delta & 0x8000)
        delta |= 0xffff0000;
    actor->heading += delta / actor->timer;
}
