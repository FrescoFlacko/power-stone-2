/* @unit 0c06ee64-0c070320 @fill 00 -extra=a=400 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_camera.h"
#include "ps2_main_state.h"
#include "ps2_render.h"
typedef CameraHeading StickInput;
extern StickInput player_camera_headings[];
extern int anim_channels_update_playback(void *);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_set_action(void *, int, int);
extern void vector3_add_in_place(void *, void *);
extern int actor_stick_held(void *);
extern int actor_stick_heading(void *);
typedef Vec3 CanonVec3;
typedef Ang3 CanonAng3;
typedef struct CanonModel {
    unsigned char before_velocity[0x90];
    CanonVec3 velocity, acc;
} CanonModel;
typedef struct CanonActor {
    signed char tag, player, kind;
    unsigned char before_phase[0x13];
    signed char phase_16;
    unsigned char before_frame[7];
    short frame, delay, index;
    unsigned char before_position[4];
    CanonVec3 position;
    CanonAng3 rotation;
    unsigned char before_velocity[12];
    CanonVec3 velocity, acceleration;
    unsigned char before_models[0x118 - 0x64];
    CanonModel *models[2];
    unsigned char before_launch[0x371c - 0x120];
    signed char launch;
} CanonActor;
typedef struct {
    int tag;
    CanonActor *body;
} Target;

extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern Target *actor_find_interactive_pole_node(CanonActor *, int);
extern int item_query_ground_height(CanonActor *, float *);
extern int vec_heading_toward(CanonVec3 *, CanonVec3 *);
extern void actor_return_to_neutral(CanonActor *);
extern void actor_spawn_charge_sparks(CanonActor *);
extern void anim_apply_root_motion_delta(CanonActor *);
#define RESET_ANIM(p, v)                                                                       \
    {                                                                                          \
        (p)->models[0]->acc.x = (p)->models[0]->acc.y = (p)->models[1]->acc.x =                \
            (p)->models[1]->acc.y = (v);                                                       \
        (p)->models[0]->velocity.y = (p)->models[1]->velocity.y = (p)->models[0]->velocity.z = \
            (p)->models[1]->velocity.z = (v);                                                  \
    }

void actor_hover_target_entry(CanonActor *p)
{
    Target *target;
    float height;
    int angle;
    if (!(unsigned char)anim_channels_update_playback(p))
        goto integrate;
    switch (p->kind) {
    case 8:
        if (p->launch)
            actor_set_animation_pair(p, p->player, 0, 34, p->player, 0, 34);
        else
            actor_set_animation_pair(p, p->player, 0, 17, p->player, 0, 17);
        break;
    case 10:
        if (p->launch)
            actor_set_animation_pair(p, p->player, 0, 37, p->player, 0, 37);
        else
            actor_set_animation_pair(p, p->player, 0, 17, p->player, 0, 17);
        /* fall through */
    default:
        actor_set_animation_pair(p, p->player, 0, 17, p->player, 0, 17);
        break;
    }
    RESET_ANIM(p, 1.0f);
    anim_channels_update_playback(p);
    p->frame = 6;
    if ((target = actor_find_interactive_pole_node(p, 4)) &&
        item_query_ground_height(target->body, &height)) {
        p->position.y = height;
        angle = vec_heading_toward(&p->position, &target->body->position);
        p->position.x += 50.0f * math_sin_angle16(angle);
        p->position.z += 50.0f * math_cos_angle16(angle);
        goto advance;
    }
recover:
    switch (p->kind) {
    case 8:
        if (p->launch)
            actor_set_animation_pair(p, p->player, 0, 34, p->player, 0, 34);
        else
            actor_set_animation_pair(p, p->player, 0, 18, p->player, 0, 18);
        break;
    case 10:
        if (p->launch)
            actor_set_animation_pair(p, p->player, 0, 38, p->player, 0, 38);
        else
            actor_set_animation_pair(p, p->player, 0, 18, p->player, 0, 18);
        /* fall through */
    default:
        actor_set_animation_pair(p, p->player, 0, 18, p->player, 0, 18);
        break;
    }
    RESET_ANIM(p, 1.0f);
    p->phase_16 = 2;
    p->delay = 0;
    return;
advance:
    ++p->phase_16;
integrate:
    vector3_add_in_place(&p->position, &p->velocity);
}

void actor_hover_target_steer_tick(CanonActor *p)
{
    Target *target;
    actor_spawn_charge_sparks(p);
    if (!p->frame) {
        target = actor_find_interactive_pole_node(p, 4);
        if (!target || target->body->position.y > p->position.y) {
            switch (p->kind) {
            case 8:
                if (p->launch)
                    actor_set_animation_pair(p, p->player, 0, 34, p->player, 0, 34);
                else
                    actor_set_animation_pair(p, p->player, 0, 18, p->player, 0, 18);
                break;
            case 10:
                if (p->launch)
                    actor_set_animation_pair(p, p->player, 0, 38, p->player, 0, 38);
                else
                    actor_set_animation_pair(p, p->player, 0, 18, p->player, 0, 18);
                /* fall through */
            default:
                actor_set_animation_pair(p, p->player, 0, 18, p->player, 0, 18);
                break;
            }
            RESET_ANIM(p, 1.0f);
            if (p->kind == 8 && p->launch) {
                actor_set_action(p, 1, 1);
                return;
            }
            p->delay = 0;
            p->index = 12;
            p->position.y -= 100.0f;
            p->phase_16 = p->phase_16 + 1;
            return;
        }
    } else
        --p->frame;
    if (actor_stick_held(p) || p->frame) {
        if (!p->frame) {
            p->rotation.y =
                (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
        }
        p->velocity.x = (math_sin_angle16(p->rotation.y) * 300.0f) / 25.0f;
        p->velocity.z = (math_cos_angle16(p->rotation.y) * 300.0f) / 25.0f;
        vector3_add_in_place(&p->position, &p->velocity);
        anim_channels_update_playback(p);
        return;
    }
    if (p->kind == 8 && p->launch) {
        actor_set_animation_pair(p, p->player, 0, 35, p->player, 0, 35);
        p->phase_16 = 3;
    } else {
        actor_return_to_neutral(p);
        RESET_ANIM(p, 1.0f);
    }
}

void actor_hover_target_recover_tick(CanonActor *a4)
{
    if (!actor_stick_held(a4))
        ++a4->delay;
    if (!(unsigned char)anim_channels_update_playback(a4)) {
        if (--a4->index > 0 || a4->delay != 0)
            goto waiting;
    }
    if (a4->delay) {
        actor_return_to_neutral(a4);
        return;
    }
    {
        if (a4->kind != 3)
            actor_set_action(a4, 1, 0);
        else
            actor_set_action(a4, 1, 1);
    }
    return;
waiting:
    anim_apply_root_motion_delta(a4);
}

void actor_hover_target_finish_tick(CanonActor *a4)
{
    if ((unsigned char)anim_channels_update_playback(a4))
        actor_return_to_neutral(a4);
}

void actor_hover_target_dispatch(CanonActor *actor)
{
    switch (actor->phase_16) {
    case 0:
        actor_hover_target_entry(actor);
        break;
    case 1:
        actor_hover_target_steer_tick(actor);
        break;
    case 2:
        actor_hover_target_recover_tick(actor);
        break;
    case 3:
        actor_hover_target_finish_tick(actor);
        break;
    }
}

typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char step;
    char pad16[6];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0xac - 0x64];
    short flags;
    char padae[2];
    float fade;
    char padb4[0x118 - 0xb4];
    Model *models[2];
    char pad120[0x168 - 0x120];
    float ground_y;
    char pad16c[0x3716 - 0x16c];
    signed char state_kind;
    char pad3717[5];
    signed char variant;
    char pad371d[0x374a - 0x371d];
    signed char link_hold, tracking;
    char pad374c[0x3768 - 0x374c];
    struct Actor *carrier, *target;
    char pad3770[0x3790 - 0x3770];
    float speed;
    char pad3794[0x37c0 - 0x3794];
    float rest_y;
    Vec3 destination;
} Actor;
extern ActorMoveSpeeds actor_move_speed_table[][2];
extern signed char current_stage;
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void player_sfx_play(int, int);
extern int actor_check_ledge_grab_state(Actor *);
extern int actor_button_100_pressed(Actor *);
extern int actor_resolve_attack_command(Actor *);
extern int actor_landing_check(Actor *, int, int);

void actor_hover_anim5_advance(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, -1, 2, 5, -1, 2, 5);
        p->step++;
    }
}

void actor_hover_stick_turn_begin(Actor *p)
{
    anim_channels_update_playback(p);
    if (actor_stick_held(p)) {
        p->heading =
            (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
        actor_set_animation_pair(p, -1, 2, 6, -1, 2, 6);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->step++;
    }
}

void actor_hover_stick_steer_tick(Actor *p)
{
    int delta;
    if (!actor_stick_held(p)) {
        actor_set_animation_pair(p, -1, 2, 5, -1, 2, 5);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->step = 1;
        return;
    }
    delta = (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p) -
                             p->heading);
    if (delta & 0x8000)
        delta |= 0xffff0000;
    if (delta <= -1820)
        p->heading -= 1820;
    else if (delta >= 1820)
        p->heading += 1820;
    else
        p->heading += delta / 2;
    p->heading &= 0xffff;
    p->speed = actor_move_speed_table[p->kind][p->variant].speed;
    p->velocity.x = math_sin_angle16(p->heading) * p->speed;
    p->velocity.z = math_cos_angle16(p->heading) * p->speed;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->velocity.y = 0.0f;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    switch ((int)p->models[0]->frame) {
    case 19:
    case 39:
        player_sfx_play(p->player, 14);
        break;
    }
}

void actor_hover_rise_dispatch(Actor *p)
{
    if (p->state_kind != 32 && actor_check_ledge_grab_state(p) != 1) {
        actor_set_action(p, 39, 0);
        return;
    }
    if (actor_button_100_pressed(p) || !actor_check_ledge_grab_state(p)) {
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        actor_set_action(p, 5, 7);
        p->position.y -= 0.01f;
        p->rest_y = p->ground_y;
        return;
    }
    if (current_stage == 5)
        p->position.y += 5.0f;
    else
        p->position.y += 1.0f;
    if (actor_resolve_attack_command(p)) {
        actor_set_action(p, 7, 14);
        return;
    }
    switch (p->step) {
    case 0:
        actor_hover_anim5_advance(p);
        break;
    case 1:
        actor_hover_stick_turn_begin(p);
        break;
    case 2:
        actor_hover_stick_steer_tick(p);
        break;
    }
}

void actor_hover_fall_motion_tick(Actor *p)
{
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        actor_set_action(p, 6, 0);
        return;
    }
    anim_channels_update_playback(p);
    switch (p->step) {
    case 0:
        p->position.y += p->velocity.y;
        p->velocity.y += p->acceleration.y;
        if (p->velocity.y < 0.0f)
            p->step++;
        break;
    case 1:
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    }
}

void actor_hover_fall_anim5_advance(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, -1, 2, 5, -1, 2, 5);
        p->step++;
    }
}

void actor_hover_fall_anim_playback(Actor *p)
{
    anim_channels_update_playback(p);
}

extern int item_check_player_interaction(Actor *, int, Actor *);
extern void actor_clear_link_state(Actor *);
extern void item_effect_slot_start(Actor *, int);
extern void item_positioned_actor_spawn(Actor *, int);
extern void item_enter_state(void *, int, int);
extern float vector3_length(Vec3 *);

void actor_hover_carried_tick(Actor *p)
{
    if (p->carrier != 0) {
        if (item_check_player_interaction(p->carrier, 5, p)) {
            p->position.x = p->carrier->position.x;
            p->position.z = p->carrier->position.z;
            p->position.y = p->carrier->position.y - 200.0f;
            p->heading = p->carrier->heading;
        }
    }
    if (actor_button_100_pressed(p) || p->carrier == 0) {
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        actor_set_action(p, 5, 7);
        p->position.y -= 0.01f;
        p->rest_y = p->ground_y;
        return;
    }
    switch (p->step) {
    case 0:
        actor_hover_fall_anim5_advance(p);
        break;
    case 1:
        actor_hover_fall_anim_playback(p);
        break;
    }
}

void actor_hover_lift_off_tick(Actor *p)
{
    p->link_hold = 10;
    p->tracking = 10;
    anim_channels_update_playback(p);
    if (++p->timer > 300) {
        actor_clear_link_state(p);
        return;
    }
    switch (p->step) {
    case 0:
        if (p->timer == 19)
            item_effect_slot_start(p, 74);
        if (p->timer >= 40) {
            p->velocity.y = 3.0f;
            p->fade = 1.0f;
            if (current_stage == 4)
                item_positioned_actor_spawn(p, 0);
            p->step++;
        }
        break;
    case 1:
        p->flags |= 0x400;
        p->position.y += p->velocity.y;
        if (p->fade > 0.5f || p->timer > 240)
            p->fade *= 0.95f;
        break;
    }
}

void actor_hover_jump_to_target_tick(Actor *p)
{
    int angle;
    int delta;
    p->destination = p->target->position;
    p->destination.x -= p->position.x;
    p->destination.y -= p->position.y;
    p->destination.z -= p->position.z;
    if (vector3_length(&p->destination) > 350.0f) {
        p->step = 3;
        goto move;
    }
    p->tracking = 1;
    p->destination = p->target->position;
    if (p->velocity.y < 0.0f && !(p->position.y > p->destination.y + 30.0f)) {
        p->heading = p->target->heading;
        item_enter_state(p->target, 5, p->player);
        p->velocity.y = 30.0f;
        p->acceleration.y = 0.0f;
        p->acceleration.z = 0.0f;
        p->acceleration.x = 0.0f;
        p->velocity.z = 0.0f;
        p->velocity.x = 0.0f;
        actor_set_animation_pair(p, -1, 2, 35, -1, 2, 35);
        p->step++;
        return;
    }
    angle = vec_heading_toward((CanonVec3 *)&p->position, (CanonVec3 *)&p->destination);
    p->velocity.x = -(math_sin_angle16(angle) * p->speed);
    p->velocity.z = -(math_cos_angle16(angle) * p->speed);
    delta = (unsigned short)(p->heading - p->target->heading);
    if (delta & 0x8000)
        delta |= 0xffff0000;
    p->heading += delta / p->timer;
    p->timer--;
move:
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

#define Model RiseModel
#define Actor RiseActor
/* Rising float states: lift to the ceiling, then steer by stick input and strike the opponent's guard. */
typedef ModelBlend Model;
typedef struct Guard {
    char pad0[0x420];
    short count;
} Guard;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char step;
    char pad16[6];
    short hit_timer, cooldown, combo, window;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x430 - 0x120];
    unsigned short input;
    char pad432[0x374b - 0x432];
    signed char struck;
    char pad374c[0x376c - 0x374c];
    Guard *opponent;
    char pad3770[0x3850 - 0x3770];
    int target_heading;
} Actor;

extern void audio_send_indexed_command_pair(int, Vec3 *);
extern int collision_region_find_by_kind(Actor *, int);
extern void item_enter_state_seven(Guard *, int, int);
extern unsigned int game_frame_counter;
extern GameState game_state;

void actor_hover_rise_tick(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (!(p->position.y < 400.0f)) {
        p->position.y = 400.0f;
        p->hit_timer = 0;
        p->cooldown = 0;
        p->combo = 0;
        p->window = 0;
        p->step++;
    }
    if (game_frame_counter % 20 == 0) {
        audio_send_indexed_command_pair(80, &p->position);
    }
}

void actor_hover_steer_tick(Actor *p)
{
    int difference;
    int blocked;
    if (actor_stick_held(p)) {
        p->target_heading =
            (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
        difference = (*(short *)&p->target_heading - p->heading) & 0xffff;
        if (difference & 0x8000) {
            difference |= 0xffff0000;
        }
        if (difference <= -728) {
            p->heading -= 728;
            if (game_state.frame % 25 == 0) {
                audio_send_indexed_command_pair(80, &p->position);
            }
        } else if (difference >= 728) {
            p->heading += 728;
            if (game_state.frame % 25 == 0) {
                audio_send_indexed_command_pair(80, &p->position);
            }
        } else {
            p->heading += difference / 2;
        }
        p->velocity.z = math_cos_angle16(p->heading) * 16.0f;
        p->velocity.x = math_sin_angle16(p->heading) * 16.0f;
    } else {
        p->velocity.x *= 0.97f;
        p->velocity.z *= 0.97f;
    }
    p->position.x += p->velocity.x;
    p->position.z += p->velocity.z;
    if ((p->input & 0x80) || (p->input & 0x100) ||
        (blocked = collision_region_find_by_kind(p, 2)) != 0 || !p->opponent->count) {
        p->velocity.y = 30.0f;
        p->acceleration.y = -2.5f;
        p->velocity.x = -(math_sin_angle16(p->heading) * 5.0f);
        p->velocity.z = -(math_cos_angle16(p->heading) * 5.0f);
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->struck = 1;
        item_enter_state(p->opponent, 2, p->player);
        actor_set_animation_pair(p, p->player, 0, 8, p->player, 0, 8);
        p->step++;
        return;
    }
    if (p->hit_timer) {
        if (--p->hit_timer == 0) {
            actor_set_animation_pair(p, -1, 2, 35, -1, 2, 35);
            p->models[0]->blend94 = p->models[0]->blend98 = 10.0f;
            p->models[1]->blend94 = p->models[1]->blend98 = 10.0f;
        }
    }
    if (!p->cooldown) {
        if ((p->input & 0x200) && p->opponent->count) {
            item_enter_state_seven(p->opponent, p->player, 0);
            actor_set_animation_pair(p, -1, 2, 36, -1, 2, 36);
            p->hit_timer = 8;
            if (++p->combo < 3) {
                p->cooldown = 10;
            } else {
                p->cooldown = 25;
                p->combo = 0;
            }
            p->opponent->count--;
            p->window = 60;
        }
    } else {
        p->cooldown--;
    }
    if (p->window) {
        if (--p->window == 0) {
            p->combo = 0;
        }
    }
    p->position.y += math_sin_angle16(game_state.frame << 10) * 2.0f;
}
#undef Model
#undef Actor

typedef struct PerchActor {
    signed char tag, player, kind;
    char pad3[13];
    struct PerchActor *owner;
    char pad14[1];
    signed char step;
    char pad16[6];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0xac - 0x64];
    short flags;
    char padae[2];
    float fade;
    char padb4[0x3721 - 0xb4];
    signed char grab_kind;
    char pad3722[0x374a - 0x3722];
    signed char link_hold, tracking;
    char pad374c[0x3756 - 0x374c];
    signed char locked;
    char pad3757[0x376c - 0x3757];
    Guard *opponent;
    char pad3770[0x3778 - 0x3770];
    struct PerchActor *mount;
    char pad377c[0x37dc - 0x377c];
    float orbit_x;
    char pad37e0[4];
    float orbit_z;
    char pad37e8[0x382e - 0x37e8];
    short spin_timer;
    short throw_facing;
} PerchActor;
extern void stage_slot_pick_spawn_position(void *);

void actor_hover_drop_land_tick(PerchActor *p)
{
    int landed;
    if (p->velocity.y < 0.0f && (landed = actor_landing_check((void *)p, 0, 0)) != 0) {
        actor_set_action(p, 6, 0);
        return;
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_hover_strike_dispatch(PerchActor *p)
{
    Guard *o;
    if (p->step < 3) {
        o = p->opponent;
        if (!o || o->pad0[0x41c] != p->grab_kind) {
            actor_return_to_neutral((void *)p);
            return;
        }
    }
    switch (p->step) {
    case 0:
        actor_hover_jump_to_target_tick((void *)p);
        break;
    case 1:
        actor_hover_rise_tick((void *)p);
        break;
    case 2:
        actor_hover_steer_tick((void *)p);
        break;
    case 3:
        actor_hover_drop_land_tick(p);
        break;
    }
}

void actor_mount_hold_fade_out(PerchActor *p)
{
    PerchActor *m = p->mount;
    p->position.x = m->position.x;
    p->position.z = m->position.z;
    p->position.y = m->position.y - 151.0f;
    p->flags |= 0x400;
    p->fade -= 1.0f / p->timer;
    if (--p->timer <= 0) {
        p->locked = 1;
        p->timer = 10;
        p->throw_facing = 0;
        p->tracking = 10;
        p->step++;
    }
}

void actor_mount_glide_to_owner(PerchActor *p)
{
    PerchActor *o = p->owner;
    p->locked = 1;
    p->tracking = 10;
    p->position.x += (o->position.x - p->position.x) / p->timer;
    p->position.z += (o->position.z - p->position.z) / p->timer;
    p->position.y += (o->position.y - p->position.y - 151.0f) / p->timer;
    if (--p->timer <= 0) {
        p->flags |= 0x400;
        p->fade = 0.0f;
        p->locked = 0;
        p->tracking = 0;
        p->timer = 30;
        p->step++;
    }
}

void actor_mount_hold_fade_in(PerchActor *p)
{
    PerchActor *o = p->owner;
    p->position.x = o->position.x;
    p->position.z = o->position.z;
    p->position.y = o->position.y - 151.0f;
    p->flags |= 0x400;
    p->fade += 1.0f / p->timer;
    if (p->fade > 1.0f)
        p->fade = 1.0f;
    if (--p->timer <= 0) {
        p->fade = 1.0f;
        actor_return_to_neutral((void *)p);
    }
}

void actor_mount_transfer_dispatch(PerchActor *p)
{
    switch (p->step) {
    case 0:
        actor_mount_hold_fade_out(p);
        break;
    case 1:
        actor_mount_glide_to_owner(p);
        break;
    case 2:
        actor_mount_hold_fade_in(p);
        break;
    }
    p->spin_timer = 0;
    p->link_hold = 2;
}

void actor_turn_about_on_anim_end(PerchActor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_set_action(p, 5, 3);
    }
}

void actor_orbit_swing_tick(PerchActor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer > 0) {
        p->heading = (unsigned short)(p->heading + (0x8000 - p->heading) / p->timer);
        p->position.x = p->orbit_x + math_sin_angle16(p->heading) * 25.0f;
        p->position.z = p->orbit_z + math_cos_angle16(p->heading) * 25.0f;
    } else {
        p->timer = 10;
        p->step++;
    }
}

void actor_respawn_countdown_tick(PerchActor *p)
{
    if (--p->timer <= 0)
        stage_slot_pick_spawn_position(p);
}

void actor_orbit_respawn_dispatch(PerchActor *p)
{
    switch (p->step) {
    case 0:
        actor_orbit_swing_tick(p);
        break;
    case 1:
        actor_respawn_countdown_tick(p);
        break;
    }
    p->link_hold = 2;
    p->tracking = 2;
}
