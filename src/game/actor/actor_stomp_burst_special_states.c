/* @unit 0c09b3dc-0c09e190 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* unified declarations */
extern float math_cos_angle16();
extern float math_signed_sqrt(float);
extern float math_sin_angle16();
extern int actor_heading_to_goal_point();
extern int actor_check_tagged_opponent_grab();
extern int actor_find_tagged_opponent_b();
extern int actor_landing_check();
extern int actor_select_nearest_target();
extern int collision_body_rising();
extern int math_atan2_angle16(float, float);
extern unsigned char anim_channels_update_playback();
extern void camera_all_slots_start_shake();
extern void actor_snap_floor_height_ahead();
extern void actor_spawn_landing_surface_effect();
extern void actor_spawn_heavy_landing_effect();
extern void actor_apply_uniform_model_scale(void *, float);
extern int actor_align_position_to_pole(void *, float);
extern void effect_spawn_falling_models();
extern void vector3_add_in_place();
extern void vector3_subtract();
extern void actor_aim_setup_anim16();
extern void actor_air_combo_dispatch();
extern void actor_delayed_launch_anim8();
extern void actor_dive_after_timer();
extern void actor_dive_rebound_tick();
extern void actor_drain_gauge();
extern void actor_face_target_anim28_begin();
extern void actor_hold_halve_fall_tick();
extern void actor_hop_anim_start();
extern void actor_hop_flight_tick();
extern void actor_hop_state_tick();
extern void actor_hop_turn_begin();
extern void actor_integrate_fall_height();
extern void actor_item_grab_or_turn_begin();
extern void actor_kind_leap_anim_start();
extern void actor_land_recover_tick();
extern void actor_launch_ballistic_to_target(void *, float, float, float, float);
extern void actor_pitched_launch_dispatch();
extern void actor_play_anim11_notify();
extern void actor_play_neutral_anim_notify();
extern void actor_push_along_heading(void *, float, signed char);
extern void actor_rebound_fall_tick();
extern void actor_return_to_neutral();
extern void actor_select_player_animation();
extern void actor_set_action(void *, signed char, signed char);
extern void actor_set_animation_pair();
extern void actor_slow_dive_state_dispatch();
extern void actor_stomp_air_landing_tick();
extern void actor_stomp_move_dispatch();
extern void actor_stomp_start_anim8();
extern void actor_stomp_start_anim9();
extern void actor_sync_lower_height();
extern void actor_turn_or_grab_dispatch();
extern void actor_turnaround_air_tick();
extern void actor_turnaround_brake_launch();
extern void actor_turnaround_dispatch();
extern void actor_turnaround_fall_tick();
extern void actor_turnaround_land_tick();
extern void actor_turnaround_leap_air_tick();
extern void actor_turnaround_leap_begin_tick();
extern void actor_turnaround_leap_dispatch();
extern void actor_turnaround_leap_land_tick();
extern void anim_apply_root_motion_delta();
extern void effect_spawn_mirrored_anchor_models(void *, signed char);
extern void effect_spawn_parent_attachment();
extern void effect_spawn_pose_attachment();
extern void effect_spawn_variant_projectile();
extern void matrix_extract_origin_thunk();
extern void player_sfx_play();
extern void player_sfx_play_footstep_variant();
extern void player_voice_play();
extern void smoke_puff_spawn_colored_single();
/* ==== section 1: actor_stomp_dash_combo_states.c ==== */
#define Actor s1_Actor
#define Actor_turn s1_Actor_turn
#define CanonActor s1_CanonActor
#define ComboActor s1_ComboActor
#define DashActor s1_DashActor
#define F1_Actor s1_F1_Actor
#define F2_Actor s1_F2_Actor
#define HitActor s1_HitActor
#define Input s1_Input
#define Model s1_Model
#define Model_turn s1_Model_turn
#define PlayerSlot s1_PlayerSlot
#define RecoveryActor s1_RecoveryActor
#define RecoveryModel s1_RecoveryModel
#define StompEffectsActor s1_StompEffectsActor
#define Vec3_turn s1_Vec3_turn
/* Stomp action: the hop (begin, ground and air ticks), the airborne approach toward the target
   +0x3760, the landing check and recovery, the turn-back step and the closing countdown, and the
   dispatcher on the state byte +21. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase, b22, b23;
    char pad24[4];
    short timer, w30;
    char pad32[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[17];
    signed char hit;
    char pad306[0x3760 - 306];
    struct Actor *target;
    char pad3764[0x3780 - 0x3764];
    float range;
} Actor;

void actor_stomp_hop_ground_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
}

void actor_stomp_hop_begin(Actor *p)
{
    actor_set_animation_pair(p, p->player, 2, 3, p->player, 2, 3);
    p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.y = 40.0f;
    p->acceleration.y = -2.8f;
    p->timer = 18;
}

void actor_stomp_hop_air_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 4, p->player, 2, 4);
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        p->velocity.y = -20.0f;
        p->acceleration.y = -1.0f;
        p->timer = 10;
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
    }
}

void actor_stomp_air_approach_tick(Actor *p)
{
    int result;
    anim_channels_update_playback(p);
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
    if (p->hit) {
        p->phase++;
        return;
    }
    result = actor_landing_check(p, 0, 0);
    if (p->velocity.y < 0.0f && result) {
        if (result == 2) {
            actor_set_action(p, 6, 0);
            return;
        } else {
            camera_all_slots_start_shake(2, 20, 256, 30, 0);
            actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            actor_spawn_heavy_landing_effect(p);
            p->phase = 3;
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_stomp_landing_check_tick(Actor *actor)
{
    int result;
    anim_channels_update_playback(actor);
    result = actor_landing_check(actor, 0, 0);
    if (actor->velocity.y < 0.0f && result) {
        if (result == 2) {
            actor_set_action(actor, 6, 0);
            return;
        } else {
            camera_all_slots_start_shake(2, 20, 256, 30, 0);
            actor_set_animation_pair(actor, actor->player, 2, 5, actor->player, 2, 5);
            actor->models[0]->blend9c = actor->models[0]->blenda0 = actor->models[1]->blend9c =
                actor->models[1]->blenda0 = 1.0f;
            actor->models[0]->blend94 = actor->models[1]->blend94 = actor->models[0]->blend98 =
                actor->models[1]->blend98 = 1.0f;
            actor_spawn_heavy_landing_effect(actor);
            ++actor->phase;
        }
        return;
    }
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
}

void actor_stomp_landing_recovery_tick(Actor *actor)
{
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_set_animation_pair(actor, -1, 4, 56, -1, 4, 56);
        actor->timer = 30;
        ++actor->phase;
    }
}

/* Count the timer down; in its last 16 frames turn the heading back toward actor_heading_to_goal_point's direction by up
   to 10 degrees a frame. When the animation ends, start the neutral pose and scale both models by the timer. */
void actor_stomp_turn_back_tick(Actor *p)
{
    if (--p->timer <= 16) {
        int d = (unsigned short)(p->heading - actor_heading_to_goal_point(p));
        if (d & 0x8000)
            d |= 0xffff0000;
        if (d <= -1820 || d >= 1820) {
            if (d < 0)
                p->heading += 1820;
            else
                p->heading -= 1820;
            p->heading &= 0xffff;
        }
    }
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 0, 0, p->player, 0, 0);
        p->models[0]->blend94 = p->models[0]->blend98 = (signed char)p->timer;
        p->models[1]->blend94 = p->models[1]->blend98 = (signed char)p->timer;
        p->phase++;
    }
}

/* Run the hit check and end the action (actor_return_to_neutral) when the timer runs out. */
void actor_stomp_end_countdown_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer <= 0)
        actor_return_to_neutral(p);
}

void actor_stomp_state_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_stomp_hop_air_tick(p);
        break;
    case 1:
        actor_stomp_air_approach_tick(p);
        break;
    case 2:
        actor_stomp_landing_check_tick(p);
        break;
    case 3:
        actor_stomp_landing_recovery_tick(p);
        break;
    case 4:
        actor_stomp_turn_back_tick(p);
        break;
    case 5:
        actor_stomp_end_countdown_tick(p);
        break;
    }
}

typedef Vec3 Vec3_turn;
typedef ModelBlend Model_turn;
typedef struct Actor_turn {
    char tag;
    signed char player, kind;
    char pad3[18];
    signed char subphase, phase;
    char pad17[5];
    short timer, w30, w32, w34;
    char pad24[4];
    Vec3_turn position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_turn velocity, acceleration;
    char pad64[180];
    Model_turn *models[2];
    char pad120[0x131 - 0x120];
    signed char hit;
    char pad132[0x3747 - 0x132];
    signed char action;
} Actor_turn;
typedef struct F1_Actor F1_Actor;
struct F1_Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer, w30;
    char pad32[8];
    Vec3_turn position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3_turn velocity, acceleration;
    char pad100[180];
    Model_turn *models[2];
    char pad288[17];
    signed char hit;
    char pad306[0x446 - 306];
    signed char turn_flag, move_flag;
    char pad448[0x372c - 0x448];
    signed char b372c;
};
typedef struct F2_Actor {
    signed char tag, player, kind;
    char pad3[19];
    signed char phase;
    char pad17[5];
    short timer, recover;
    char pad20[8];
    Vec3_turn position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_turn velocity, acceleration;
    char pad64[180];
    Model_turn *models[2];
    char pad120[10];
    short angles[3];
    char pad130;
    signed char hit;
    char pad132[0x17c - 0x132];
    float depth;
    char pad180[0x374b - 0x180];
    signed char hold;
    char pad374c[0x3830 - 0x374c];
    short shade;
} F2_Actor;
extern char actor_target_search_table[];
extern unsigned int game_frame_counter;
void actor_play_neutral_anim_notify(p) Actor_turn *p;
{
    actor_set_animation_pair(p, -1, 2, 3, -1, 2, 3);
    player_sfx_play_footstep_variant(p->player, 1);
}
void actor_turnaround_brake_launch(p) Actor_turn *p;
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120);
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 22.7273f, 44);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->action = 4;
        p->w30 = 15;
        p->w32 = 1;
        p->w34 = 3;
        p->subphase++;
    }
}
void actor_turnaround_air_tick(p) Actor_turn *p;
{
    int r;
    if (!(game_frame_counter & 3))
        smoke_puff_spawn_colored_single(p->player, &p->position);
    actor_snap_floor_height_ahead(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->w30) {
        p->w30--;
        if (p->w30 <= 0 && p->w32 > 0) {
            actor_select_player_animation(p, 19);
            p->w32 = 0;
        }
    }
    if (p->hit && actor_find_tagged_opponent_b(p) && p->w32 > 0) {
        if (--p->w34 <= 0) {
            if (p->w32 != 1) {
                actor_select_player_animation(p, 17);
                p->w34 = 5;
            } else {
                actor_select_player_animation(p, 19);
            }
            p->w32--;
        }
    }
    if (!anim_channels_update_playback(p))
        return;
    r = actor_landing_check(p, 0, 0);
    if (r) {
        if (r == 2) {
            actor_set_action(p, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 2, 15, p->player, 2, 15);
            p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
            p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
            p->velocity.x *= 0.5f;
            p->velocity.z *= 0.5f;
            p->subphase++;
        }
    } else {
        actor_set_animation_pair(p, p->player, 2, 14, p->player, 2, 14);
        p->timer = 120;
        p->w30 = 20;
        p->acceleration.x = -(p->velocity.x / 20.0f);
        p->acceleration.z = -(p->velocity.z / 20.0f);
        p->velocity.y = -3.5f;
        p->acceleration.y = -2.0f;
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->subphase = 3;
    }
}
void actor_turnaround_land_tick(p) Actor_turn *p;
{
    vector3_add_in_place(&p->position, &p->velocity);
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_turnaround_fall_tick(p) Actor_turn *p;
{
    int r = actor_landing_check(p, 0, 0);
    if (r || --p->timer == 0) {
        if (r == 2) {
            actor_set_action(p, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 2, 15, p->player, 2, 15);
            p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
            p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
            p->velocity.y = 0.0f;
            p->velocity.x = math_sin_angle16(p->heading) * 5.0f;
            p->velocity.z = math_cos_angle16(p->heading) * 5.0f;
            p->subphase = 2;
        }
        return;
    }
    if (p->w30)
        p->w30--;
    else {
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}
void actor_turnaround_dispatch(p) Actor_turn *p;
{
    switch (p->subphase) {
    case 0:
        actor_turnaround_brake_launch(p);
        break;
    case 1:
        actor_turnaround_air_tick(p);
        break;
    case 2:
        actor_turnaround_land_tick(p);
        break;
    case 3:
        actor_turnaround_fall_tick(p);
        break;
    }
}
void actor_play_anim11_notify(p) Actor_turn *p;
{
    actor_set_animation_pair(p, p->player, 2, 11, p->player, 2, 11);
    player_sfx_play_footstep_variant(p->player, 1);
    anim_channels_update_playback(p);
}
void actor_turnaround_leap_begin_tick(p) F1_Actor *p;
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 24);
        p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 40.0f, -2.6f, 400.0f, 100.0f);
        p->subphase++;
    }
}
void actor_turnaround_leap_air_tick(p) F1_Actor *p;
{
    int hit;
    anim_channels_update_playback(p);
    hit = actor_landing_check(p, 0, 0);
    if (p->velocity.y <= 0.0f && hit) {
        if (hit == 2) {
            actor_set_action(p, 6, 0);
        } else {
            camera_all_slots_start_shake(2, 20, 256, 30, 0);
            actor_spawn_heavy_landing_effect(p);
            actor_set_animation_pair(p, p->player, 2, 13, p->player, 2, 13);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->subphase++;
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_turnaround_leap_land_tick(p) F1_Actor *p;
{
    if (anim_channels_update_playback(p)) {
        p->b372c = 1;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_set_action(p, 15, 0);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
    }
}
void actor_turnaround_leap_dispatch(p) F1_Actor *p;
{
    switch (p->subphase) {
    case 0:
        actor_turnaround_leap_begin_tick(p);
        break;
    case 1:
        actor_turnaround_leap_air_tick(p);
        break;
    case 2:
        actor_turnaround_leap_land_tick(p);
        break;
    }
}
void actor_aim_setup_anim16(p) F2_Actor *p;
{
    p->shade = p->angles[2] ^ 64;
    p->hold = 1;
    actor_set_animation_pair(p, p->player, 2, 16, p->player, 2, 16);
    p->timer = 10;
    actor_align_position_to_pole(p, 0.1f);
}
void actor_delayed_launch_anim8(p) F2_Actor *p;
{
    p->hold = 1;
    anim_channels_update_playback(p);
    if (--p->timer <= 0) {
        if (actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 48))
            p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 45.0f, -2.8f, 500.0f, 1.0f);
        actor_set_animation_pair(p, p->player, 2, 8, p->player, 2, 8);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->timer = 5;
        p->recover = 10;
        p->phase++;
    }
}
void actor_hold_halve_fall_tick(p) F2_Actor *p;
{
    if (--p->timer > 0)
        p->hold = 1;
    anim_channels_update_playback(p);
    if (p->depth < 0.0f)
        p->velocity.y /= 2.0f;
    if (--p->recover <= 0) {
        p->recover = 10;
        p->phase++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_dive_after_timer(p) F2_Actor *p;
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (--p->recover <= 0) {
        p->velocity.x *= 2.0f;
        p->velocity.z *= 2.0f;
        p->velocity.y = -40.0f;
        p->acceleration.y = 0.0f;
        p->recover = 10;
        p->phase++;
    }
}
void actor_dive_rebound_tick(p) F2_Actor *p;
{
    int contact;
    anim_channels_update_playback(p);
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->velocity.z = -(math_cos_angle16(p->heading) * 5.0f);
        p->velocity.x = -(math_sin_angle16(p->heading) * 5.0f);
        p->acceleration.z = 0.0f;
        p->acceleration.x = 0.0f;
        p->velocity.y = 30.0f;
        p->acceleration.y = -2.0f;
        p->phase = 4;
        return;
    }
    contact = actor_landing_check(p, 0, 0);
    if (!(p->velocity.y > 0.0f) && contact) {
        if (contact == 2) {
            actor_set_action(p, 6, 0);
            return;
        } else {
            actor_set_animation_pair(p, p->player, 2, 15, p->player, 2, 15);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->velocity.z /= 2.0f;
            p->velocity.x /= 2.0f;
            p->acceleration.z = 0.0f;
            p->acceleration.x = 0.0f;
            p->velocity.y = 0.0f;
            p->acceleration.y = 0.0f;
            p->phase = 5;
            return;
        }
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_rebound_fall_tick(p) F2_Actor *p;
{
    int contact;
    anim_channels_update_playback(p);
    contact = actor_landing_check(p, 0, 0);
    if (!(p->velocity.y > 0.0f) && contact) {
        if (contact == 2) {
            actor_set_action(p, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 0, 10, p->player, 0, 10);
            p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
                p->acceleration.y = 0.0f;
            p->phase = 5;
        }
        return;
    }
    anim_apply_root_motion_delta(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_land_recover_tick(p) F2_Actor *p;
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    vector3_add_in_place(&p->position, &p->velocity);
}
void actor_slow_dive_state_dispatch(p) F2_Actor *p;
{
    switch (p->phase) {
    case 0:
        actor_delayed_launch_anim8(p);
        break;
    case 1:
        actor_hold_halve_fall_tick(p);
        break;
    case 2:
        actor_dive_after_timer(p);
        break;
    case 3:
        actor_dive_rebound_tick(p);
        break;
    case 4:
        actor_rebound_fall_tick(p);
        break;
    case 5:
        actor_land_recover_tick(p);
        break;
    }
}
typedef struct CanonActor {
    char reserved[0x118];
    Model_turn *models[2];
    char pad[0x3732 - 0x120];
    signed char move, kind_3733;
} CanonActor;
extern void (*const actor_stomp_start_anim_handlers[])(CanonActor *);
void actor_stomp_move_dispatch(e) CanonActor *e;
{
    switch (e->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_stomp_start_anim_handlers[e->kind_3733](e);
        break;
    case 2:
        actor_hop_anim_start(e);
        break;
    case 3:
        actor_stomp_start_anim9(e);
        break;
    case 4:
        actor_hop_turn_begin(e);
        break;
    case 5:
        actor_stomp_hop_begin((void *)e);
        break;
    case 6:
        actor_stomp_start_anim8(e);
        break;
    case 7:
        actor_play_neutral_anim_notify(e);
        break;
    case 8:
        actor_play_anim11_notify(e);
        break;
    case 9:
        actor_kind_leap_anim_start(e);
        break;
    case 12:
        actor_aim_setup_anim16(e);
        break;
    case 13:
        actor_item_grab_or_turn_begin(e);
        break;
    case 14:
        actor_face_target_anim28_begin(e);
        break;
    }
    e->models[0]->blend9c = e->models[0]->blenda0 = e->models[1]->blend9c = e->models[1]->blenda0 =
        1.0f;
    e->models[0]->blend94 = e->models[1]->blend94 = e->models[0]->blend98 = e->models[1]->blend98 =
        1.0f;
}


void actor_stomp_move_tick_dispatch(CanonActor *e)
{
    switch (e->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        if (anim_channels_update_playback(e)) {
            actor_return_to_neutral(e);
            return;
        }
        anim_apply_root_motion_delta(e);
        actor_snap_floor_height_ahead(e);
        actor_integrate_fall_height(e);
        break;
    case 2:
        actor_hop_flight_tick(e);
        break;
    case 3:
        actor_stomp_hop_ground_tick((void *)e);
        break;
    case 4:
        actor_hop_state_tick(e);
        break;
    case 5:
        actor_stomp_state_dispatch((void *)e);
        break;
    case 6:
        actor_stomp_air_landing_tick(e);
        break;
    case 7:
        actor_turnaround_dispatch(e);
        break;
    case 8:
        actor_turnaround_leap_dispatch(e);
        break;
    case 9:
        actor_air_combo_dispatch(e);
        break;
    case 12:
        actor_slow_dive_state_dispatch(e);
        break;
    case 13:
        actor_turn_or_grab_dispatch(e);
        break;
    case 14:
        actor_pitched_launch_dispatch(e);
        break;
    }
}

typedef struct {
    signed char tag, player, kind;
    char pad3[20];
    signed char step;
    char pad18[4];
    short timer, frame;
    char pad20[24];
    int heading;
    char pad3c[16];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
} StompEffectsActor;

void actor_stomp_effects_begin(StompEffectsActor *e)
{
    e->step++;
    e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
    e->acceleration.x = e->acceleration.y = e->acceleration.z = 0.0f;
    actor_set_animation_pair(e, e->player, 1, 22, e->player, 1, 22);
    e->models[0]->blend9c = e->models[0]->blenda0 = e->models[1]->blend9c = e->models[1]->blenda0 =
        1.0f;
    e->models[0]->blend94 = e->models[1]->blend94 = e->models[0]->blend98 = e->models[1]->blend98 =
        1.0f;
    actor_apply_uniform_model_scale(e, 1.0f);
    e->heading = actor_heading_to_goal_point(e);
    effect_spawn_pose_attachment(e, 1);
    effect_spawn_parent_attachment(e, 0);
    effect_spawn_variant_projectile(e, 0);
    e->timer = 1;
    e->frame = 10;
}
typedef ModelBlend RecoveryModel;

typedef struct {
    char pad00;
    signed char player;
    char pad02[21];
    signed char substate;
    char pad24[4];
    short timer;
    short frame;
    char pad32[280 - 32];
    RecoveryModel *model;
    char pad284[14170 - 284];
    unsigned char stomp_active;
} RecoveryActor;


void actor_stomp_recovery_countdown(RecoveryActor *actor)
{
    anim_channels_update_playback(actor);
    anim_apply_root_motion_delta(actor);
    if (--actor->frame < 0) {
        player_voice_play(actor, 34);
        actor->substate++;
    }
}

void actor_stomp_recovery_landing(RecoveryActor *actor)
{
    int i;

    if (actor->timer && actor->model->frame > 63.0f) {
        actor_drain_gauge(actor, 1);
        for (i = 0; i < 10; i++)
            effect_spawn_falling_models(actor, i);
        player_voice_play(actor, 33);
        actor->timer = 0;
    }
    anim_apply_root_motion_delta(actor);
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor->timer = 30;
        actor->substate++;
    }
}

void actor_stomp_recovery_animation(RecoveryActor *actor)
{
    anim_channels_update_playback(actor);
    anim_apply_root_motion_delta(actor);
    if (--actor->timer == 0) {
        actor_set_animation_pair(actor, actor->player, 1, 23, actor->player, 1, 23);
        actor->substate++;
    }
}

void actor_stomp_recovery_advance(RecoveryActor *actor)
{
    anim_apply_root_motion_delta(actor);
    if ((unsigned char)anim_channels_update_playback(actor))
        actor->substate++;
}

void actor_stomp_recovery_finish(RecoveryActor *actor)
{
    actor->stomp_active = 0;
    actor_return_to_neutral(actor);
}

void actor_stomp_recovery_dispatch(RecoveryActor *actor)
{
    switch (actor->substate) {
    case 0:
        actor_stomp_effects_begin((void *)actor);
        break;
    case 1:
        actor_stomp_recovery_countdown(actor);
        break;
    case 2:
        actor_stomp_recovery_landing(actor);
        break;
    case 3:
        actor_stomp_recovery_animation(actor);
        break;
    case 4:
        actor_stomp_recovery_advance(actor);
        break;
    case 5:
        actor_stomp_recovery_finish(actor);
        break;
    }
}

typedef struct {
    char pad[1068];
    unsigned short held;
    char gap[2];
    unsigned short pressed;
} Input;
int input_combo_action_type(Input *p)
{
    if ((p->pressed & 0x200) && (p->held & 0x100))
        return 2;
    if ((p->pressed & 0x200) && (p->held & 0x80))
        return 3;
    if ((p->pressed & 0x200) || (p->pressed & 0x80))
        return 1;
    return 0;
}
/* Air combo action: the combo type from the pressed/held buttons, the combo start check, the dash
   start and its aimed launch toward the target, the flight with the landing animations, the bounce
   and the falling tick. State byte +23, timers +28/+30/+32, combo counter +0x38f8. */
typedef struct ComboActor {
    signed char tag, player;
    char pad2[14];
    struct ComboActor *target;
    char pad14[3];
    signed char phase;
    char pad18[3];
    signed char step;
    short timer, timer2, count;
    char pad22[6];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x430 - 0x120];
    unsigned short pressed;
    char pad432[0x371a - 0x432];
    signed char enabled;
    char pad371b[0x3731 - 0x371b];
    signed char grounded;
    char pad3732[0x375a - 0x3732];
    signed char kind;
    char pad375b[0x3760 - 0x375b];
    struct ComboActor *opponent;
    char pad3764[0x37b8 - 0x3764];
    float energy;
    char pad37bc[0x38f8 - 0x37bc];
    int combo;
} ComboActor;
typedef struct {
    char *model;
    char pad[0x3938 - 4];
} PlayerSlot;
extern PlayerSlot player_table_node4[];

int actor_dash_combo_try_start(ComboActor *p, int mode)
{
    int *combo = &p->combo;
    int type;
    if (p->enabled == 0 || p->energy < 0.0f)
        return 0;
    if ((type = input_combo_action_type((Input *)p)) != 0) {
        if (type == 3)
            goto can_start;
        if (2 > *combo) {
        can_start:
            if (mode == 1 ? type == 0 : mode != 2 || type != 0) {
                if (actor_landing_check(p, 0, 0) == 0)
                    type += 3;
                p->kind = type - 1;
                if (type == 1) {
                    if (p->pressed & 0x200)
                        p->grounded = 0;
                    else
                        p->grounded = 2;
                }
                actor_set_action(p, 26, 0);
                return 1;
            }
        }
    }
    return 0;
}

void actor_dash_combo_begin(ComboActor *p)
{
    int *combo = &p->combo;
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    if (p->grounded == 0) {
        p->heading = actor_heading_to_goal_point(p);
        p->target = p->opponent;
    } else
        p->target = 0;
    actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_drain_gauge(p, 0);
    effect_spawn_mirrored_anchor_models(p, 0);
    p->step = 0;
    p->timer = 15;
    (*combo)++;
    p->phase++;
}

void actor_dash_combo_aimed_launch(ComboActor *p)
{
    Vec3 a, b;
    float h, v;
    if (--p->timer <= 0) {
        actor_set_animation_pair(p, p->player, 1, 17, p->player, 1, 17);
        if (p->target == 0)
            p->pitch = 0;
        else {
            matrix_extract_origin_thunk(player_table_node4[p->target->player].model + 40, &a);
            matrix_extract_origin_thunk(player_table_node4[p->player].model + 40, &b);
            vector3_subtract(&a, &a, &b);
            p->pitch = math_atan2_angle16(-a.y, math_signed_sqrt(a.x * a.x + a.z * a.z));
            if (p->pitch & 0x8000)
                p->pitch |= 0xffff8000;
            else
                p->pitch &= 0x7fff;
            if (p->pitch > 0)
                p->pitch = 0;
            else if (p->pitch < -10922)
                p->pitch = -10922;
        }
        h = math_cos_angle16(p->pitch) * 40.0f;
        v = -(math_sin_angle16(p->pitch) * 40.0f);
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * h;
        p->velocity.y = v;
        p->acceleration.y = 0.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * h;
        p->timer = 12;
        p->timer2 = 2;
        p->count = 5;
        p->phase++;
        p->step++;
        return;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
}

void actor_dash_combo_flight_tick(ComboActor *p)
{
    int r;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    if (p->count != 0 && --p->timer2 <= 0) {
        p->count--;
        if (p->count)
            actor_select_player_animation(p, 98);
        else
            actor_select_player_animation(p, 101);
    }
    if (--p->timer <= 0) {
        r = actor_landing_check(p, 0, 0);
        if (r) {
            if (r == 2) {
                actor_set_action(p, 6, 0);
                return;
            } else {
                actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
                actor_apply_uniform_model_scale(p, 0.675f);
                p->velocity.y = -3.0f;
                p->phase = 6;
            }
        } else {
            actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
            p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 5.0f;
            p->velocity.y = 1.0f;
            p->acceleration.y = 0.0f;
            p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 5.0f;
            p->phase++;
        }
        p->pitch = 0;
        p->step++;
    }
}

void actor_dash_combo_bounce_tick(ComboActor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p)) {
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 3.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 3.0f;
        p->velocity.y = -3.0f;
        p->acceleration.y = -1.0f;
        p->phase++;
    }
}

void actor_dash_combo_fall_tick(ComboActor *p)
{
    int r;
    if (actor_dash_combo_try_start(p, 0))
        return;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    r = actor_landing_check(p, 0, 0);
    if (p->velocity.y < 0.0f && r) {
        if (r == 2) {
            actor_set_action(p, 6, 0);
            return;
        } else {
            actor_spawn_landing_surface_effect(p);
            p->velocity.y = 0.0f;
            p->acceleration.y = 0.0f;
            p->phase++;
        }
    }
}

/* Second dash combo: neutral exit, the landing tick and the dispatcher on +23, then the
   dash start (animation 19) and its timed launch with the five-step count at +34. */
typedef struct DashActor {
    signed char tag, player;
    char pad2[14];
    struct DashActor *target;
    char pad14[3];
    signed char phase;
    char pad18[3];
    signed char step;
    short timer, timer2, count, count2;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x3731 - 0x120];
    signed char grounded;
    char pad3732[0x375a - 0x3732];
    signed char kind;
    char pad375b[0x3760 - 0x375b];
    struct DashActor *opponent;
    char pad3764[0x38f8 - 0x3764];
    int combo;
} DashActor;

void actor_dash_combo_exit_neutral(DashActor *p)
{
    p->kind = 0;
    actor_return_to_neutral(p);
}

void actor_dash_combo_land_tick(DashActor *p)
{
    if (actor_dash_combo_try_start((ComboActor *)p, 0))
        return;
    if (anim_channels_update_playback(p)) {
        actor_apply_uniform_model_scale(p, 1.0f);
        p->phase = 5;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_dash_combo_dispatch(DashActor *p)
{
    switch (p->phase) {
    case 0:
        actor_dash_combo_begin((ComboActor *)p);
        break;
    case 1:
        actor_dash_combo_aimed_launch((ComboActor *)p);
        break;
    case 2:
        actor_dash_combo_flight_tick((ComboActor *)p);
        break;
    case 3:
        actor_dash_combo_bounce_tick((ComboActor *)p);
        break;
    case 4:
        actor_dash_combo_fall_tick((ComboActor *)p);
        break;
    case 5:
        actor_dash_combo_exit_neutral(p);
        break;
    case 6:
        actor_dash_combo_land_tick(p);
        break;
    }
}

void actor_dash_strike_begin(DashActor *p)
{
    int *combo = &p->combo;
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    if (p->grounded == 0) {
        p->heading = actor_heading_to_goal_point(p);
        p->target = p->opponent;
    } else
        p->target = 0;
    actor_set_animation_pair(p, p->player, 1, 19, p->player, 1, 19);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_drain_gauge(p, 0);
    effect_spawn_mirrored_anchor_models((ComboActor *)p, 0);
    p->step = 0;
    p->timer = 15;
    (*combo)++;
    p->phase++;
}

void actor_dash_strike_launch_tick(DashActor *p)
{
    float h;
    if (--p->timer <= 0) {
        actor_set_animation_pair(p, p->player, 1, 20, p->player, 1, 20);
        h = 20.0f;
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * h;
        p->velocity.y = -20.0f;
        p->acceleration.y = -0.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * h;
        p->phase++;
        p->step++;
        p->timer2 = 2;
        p->count = 0;
        p->count2 = 5;
        return;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
}

typedef struct HitActor {
    char tag;
    signed char player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad18[3];
    signed char bounces;
    short timer, w30, contact, hits;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[205];
    signed char hit;

    char pad132[0x375a - 0x132];
    signed char flag375a;
} HitActor;

void actor_hit_countdown_bounce_tick(HitActor *p)
{
    if (p->hit != 0 && p->hits > 0) {
        if (--p->w30 <= 0) {
            p->hits--;
            if (p->hits > 0)
                actor_select_player_animation(p, 99);
            else
                actor_select_player_animation(p, 102);
        }
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->velocity.y < 0.0f && p->contact > 0) {
        actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
        actor_apply_uniform_model_scale(p, 0.675f);
        p->velocity.x = p->velocity.y = p->velocity.z = 0.0f;
        p->acceleration.x = p->acceleration.y = p->acceleration.z = 0.0f;
        p->b23++;
        p->bounces++;
        return;
    }
    p->contact = actor_landing_check(p, 0, 0);
    if (p->contact > 0 && p->hits > 0) {
        if (p->contact == 2) {
            p->flag375a = 0;
            actor_set_action(p, 6, 0);
            return;
        }
        actor_select_player_animation(p, 102);
    }
}

void actor_dash_strike_land_tick(DashActor *p)
{
    if (actor_dash_combo_try_start((ComboActor *)p, 0))
        return;
    if (anim_channels_update_playback(p)) {
        actor_apply_uniform_model_scale(p, 1.0f);
        p->phase++;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_dash_strike_exit_neutral(DashActor *p)
{
    p->kind = 0;
    actor_return_to_neutral(p);
}

void actor_dash_strike_dispatch(DashActor *p)
{
    switch (p->phase) {
    case 0:
        actor_dash_strike_begin(p);
        break;
    case 1:
        actor_dash_strike_launch_tick(p);
        break;
    case 2:
        actor_hit_countdown_bounce_tick((void *)p);
        break;
    case 3:
        actor_dash_strike_land_tick(p);
        break;
    case 4:
        actor_dash_strike_exit_neutral(p);
        break;
    }
}

void actor_dash_face_target_begin(DashActor *p)
{
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->heading = actor_heading_to_goal_point(p);
    actor_set_animation_pair(p, p->player, 1, 26, p->player, 1, 26);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    effect_spawn_mirrored_anchor_models((ComboActor *)p, 1);
    p->step = 0;
    p->timer = 10;
    p->phase++;
}
#undef Actor
#undef Actor_turn
#undef CanonActor
#undef ComboActor
#undef DashActor
#undef F1_Actor
#undef F2_Actor
#undef HitActor
#undef Input
#undef Model
#undef Model_turn
#undef PlayerSlot
#undef RecoveryActor
#undef RecoveryModel
#undef StompEffectsActor
#undef Vec3_turn
/* ==== section 2: actor_bounce_hop_states.c ==== */
#define Actor s2_Actor
#define Player s2_Player
typedef struct Actor {
    char tag;
    signed char player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad18[3];
    signed char bounces;
    short timer, w30, w32, w34;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[205];
    signed char hit;
    char pad132[0x3728 - 0x132];
    signed char landed_kind;
    char pad3729;
    signed char combo;
} Actor;
typedef struct {
    char pad[0x3938];
} Player;
extern GamePlayer player_table[];

void actor_bounce_hop_launch(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        anim_apply_root_motion_delta(p);
        actor_drain_gauge(p, 2);
        actor_set_animation_pair(p, p->player, 1, 28, p->player, 1, 28);
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 30.0f;
        p->velocity.y = 40.0f;
        p->acceleration.y = -1.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 30.0f;
        p->timer = 15;
        p->b23++;
        p->bounces++;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_bounce_hop_rise_tick(Actor *p)
{
    int next;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->hit = 0;
        if ((next = actor_check_tagged_opponent_grab(p)) != 0) {
            actor_sync_lower_height(p, &player_table[next - 1]);
            p->combo = next - 1;
            p->landed_kind = 5;
            actor_set_action(p, 33, 0);
            player_sfx_play(p->combo, 24);
            return;
        }
    }
    if (--p->timer == 0) {
        actor_set_animation_pair(p, p->player, 1, 29, p->player, 1, 29);
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 5.0f;
        p->velocity.y = 1.0f;
        p->acceleration.y = 0.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 5.0f;
        p->b23++;
        p->bounces++;
    }
}

void actor_bounce_hop_drift_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p)) {
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 3.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 3.0f;
        p->velocity.y = -5.0f;
        p->acceleration.y = -1.0f;
        p->b23++;
    }
}

void actor_bounce_hop_fall_tick(Actor *p)
{
    int contact;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    contact = actor_landing_check(p, 0, 0);
    if (p->velocity.y < 0.0f && contact) {
        if (contact == 2) {
            actor_set_action(p, 6, 0);
        } else {
            actor_spawn_landing_surface_effect(p);
            p->velocity.y = 0.0f;
            p->acceleration.y = 0.0f;
            p->b23++;
        }
    }
}
#undef Actor
#undef Player
/* ==== section 3: s3.c ==== */
#define HopActor s3_HopActor
#define Model s3_Model
#define Player s3_Player
typedef ModelBlend Model;
typedef struct HopActor {
    signed char tag, player;
    char pad2[21];
    signed char phase;
    char pad24[3];
    signed char step;
    short timer;
    char pad30[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad100[0x118 - 0x64];
    Model *models[2];
    char pad120[0x131 - 0x120];
    signed char hit;
    char pad132[0x3728 - 0x132];
    signed char landed_kind;
    char pad3729;
    signed char combo;
    char pad372b[0x375a - 0x372b];
    signed char kind;
} HopActor;
typedef struct {
    char pad[0x3938];
} Player;
#define player_table ((Player *)player_table)

void actor_bounce_hop_exit_neutral(HopActor *p)
{
    p->kind = 0;
    actor_return_to_neutral(p);
}

void actor_bounce_hop_dispatch(HopActor *p)
{
    switch (p->phase) {
    case 0:
        actor_dash_face_target_begin((void *)p);
        break;
    case 1:
        actor_bounce_hop_launch((void *)p);
        break;
    case 2:
        actor_bounce_hop_rise_tick((void *)p);
        break;
    case 3:
        actor_bounce_hop_drift_tick((void *)p);
        break;
    case 4:
        actor_bounce_hop_fall_tick((void *)p);
        break;
    case 5:
        actor_bounce_hop_exit_neutral(p);
        break;
    }
}

void actor_plunge_strike_begin(HopActor *p)
{
    actor_set_animation_pair(p, p->player, 1, 27, p->player, 1, 27);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->heading = actor_heading_to_goal_point(p);
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    effect_spawn_mirrored_anchor_models(p, 1);
    p->step = 0;
    p->timer = 10;
    p->phase++;
}

void actor_plunge_strike_launch(HopActor *p)
{
    anim_apply_root_motion_delta(p);
    if (anim_channels_update_playback(p)) {
        actor_drain_gauge(p, 2);
        actor_set_animation_pair(p, p->player, 1, 32, p->player, 1, 32);
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 20.0f;
        p->velocity.y = -20.0f;
        p->acceleration.y = -0.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 20.0f;
        p->timer = 15;
        p->phase++;
        p->step++;
    }
}

void actor_plunge_strike_fall_tick(HopActor *p)
{
    int next;
    int contact;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->hit = 0;
        if ((next = actor_check_tagged_opponent_grab(p)) != 0) {
            actor_sync_lower_height(p, &player_table[next - 1]);
            p->combo = next - 1;
            p->landed_kind = 5;
            actor_set_action(p, 33, 0);
            player_sfx_play(p->combo, 24);
            return;
        }
    }
    contact = actor_landing_check(p, 0, 0);
    if (p->velocity.y < 0.0f && contact) {
        if (contact == 2) {
            p->kind = 0;
            actor_set_action(p, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
            actor_spawn_landing_surface_effect(p);
            p->velocity.z = 0.0f;
            p->velocity.x = 0.0f;
            p->velocity.y = 0.0f;
            p->acceleration.y = 0.0f;
            p->phase++;
            p->step++;
        }
    }
}

void actor_plunge_strike_rebound_tick(HopActor *p)
{
    if (anim_channels_update_playback(p)) {
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 3.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 3.0f;
        p->velocity.y = -5.0f;
        p->acceleration.y = -1.0f;
        p->phase++;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_plunge_strike_exit_neutral(HopActor *p)
{
    p->kind = 0;
    actor_return_to_neutral(p);
}

void actor_plunge_strike_dispatch(HopActor *p)
{
    switch (p->phase) {
    case 0:
        actor_plunge_strike_begin(p);
        break;
    case 1:
        actor_plunge_strike_launch(p);
        break;
    case 2:
        actor_plunge_strike_fall_tick(p);
        break;
    case 3:
        actor_plunge_strike_rebound_tick(p);
        break;
    case 4:
        actor_plunge_strike_exit_neutral(p);
        break;
    }
}
#undef HopActor
#undef Model
#undef Player
#undef player_table

/* ---- section 1 ---- */
#define Actor S1_Actor
#define Node S1_Node
typedef ModelBlend Node;
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[19];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[4];
    Vec3 position; /* 0x28 */
    int pitch; /* 0x34 */
    int heading; /* 0x38 */
    char pad_3c[16];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x131 - 0x120];
    signed char pending; /* 0x131 */
    char pad_132[0x168 - 0x132];
    float field_168; /* 0x168 */
    char pad_16c[0x17c - 0x16c];
    float field_17c; /* 0x17c */
    char pad_180[0x446 - 0x180];
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x3715 - 0x448];
    signed char field_3715; /* 0x3715 */
    char pad_3716[0x371a - 0x3716];
    signed char airborne; /* 0x371a */
    char pad_371b[0x3728 - 0x371b];
    signed char field_3728; /* 0x3728 */
    char pad_3729;
    signed char field_372a; /* 0x372a */
    char pad_372b[0x3739 - 0x372b];
    signed char field_3739; /* 0x3739 */
    char pad_373a[5];
    signed char field_373f; /* 0x373f */
    char pad_3740[0x3746 - 0x3740];
    signed char field_3746; /* 0x3746 */
    char pad_3747[0x374b - 0x3747];
    signed char active; /* 0x374b */
    char pad_374c[0x375a - 0x374c];
    signed char mode_375a; /* 0x375a */
    char pad_375b[0x378c - 0x375b];
    float field_378c; /* 0x378c */
    char pad_3790[0x37c0 - 0x3790];
    float field_37c0; /* 0x37c0 */
    char pad_37c4[0x380c - 0x37c4];
    Vec3 goal; /* 0x380c */
    char pad_3818[0x382a - 0x3818];
    short field_382a; /* 0x382a */
};

void actor_turn_projectile_start(Actor *a)
{
    a->step++;
    a->velocity.z = 0.0f;
    a->velocity.y = 0.0f;
    a->velocity.x = 0.0f;
    a->acceleration.z = 0.0f;
    a->acceleration.y = 0.0f;
    a->acceleration.x = 0.0f;
    actor_set_animation_pair(a, a->player, 1, 24, a->player, 1, 24);
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    actor_apply_uniform_model_scale(a, 0.8f);
    a->heading = actor_heading_to_goal_point(a);
    a->timer = 1;
    a->timer2 = 27;
}

void actor_turn_projectile_tick(Actor *a)
{
    anim_channels_update_playback(a);
    anim_apply_root_motion_delta(a);
    if (--a->timer2) {
        effect_spawn_pose_attachment(a, 2);
        effect_spawn_parent_attachment(a, 0);
        effect_spawn_variant_projectile(a, 10);
        player_voice_play(a, 34);
        a->step++;
    }
}

#undef Actor
#undef Node

/* ---- section 2 ---- */
#define Actor S2_Actor
#define Model S2_Model
/* Burst event past model frame 63, countdown into animation 25, then start a slow fall. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[20];
    signed char phase;
    char pad18[4];
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x375a - 0x120];
    signed char mode;
} Actor;

void actor_burst_after_frame63(Actor *p)
{
    int i;
    if (p->timer && p->models[0]->frame > 63.0f) {
        actor_drain_gauge(p, 1);
        for (i = 0; i < 10; i++)
            effect_spawn_falling_models(p, i);
        player_voice_play(p, 33);
        p->timer = 0;
    }
    anim_apply_root_motion_delta(p);
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->timer = 30;
        p->phase++;
    }
}

void actor_countdown_anim25(Actor *p)
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (--p->timer == 0) {
        actor_set_animation_pair(p, p->player, 1, 25, p->player, 1, 25);
        p->phase++;
    }
}

void actor_start_slow_fall(Actor *p)
{
    anim_apply_root_motion_delta(p);
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->velocity.y = -1.0f;
        p->acceleration.y = -1.2f;
        p->phase++;
    }
}

void actor_slow_fall_land_end(Actor *p)
{
    int landed;
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    landed = actor_landing_check(p, 0, 0);
    if (p->velocity.y < 0.0f && landed) {
        actor_spawn_landing_surface_effect(p);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->mode = 0;
        actor_set_action(p, 6, 0);
    }
}

void actor_turn_burst_fall_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_turn_projectile_start((S1_Actor *)p);
        break;
    case 1:
        actor_turn_projectile_tick((S1_Actor *)p);
        break;
    case 2:
        actor_burst_after_frame63(p);
        break;
    case 3:
        actor_countdown_anim25(p);
        break;
    case 4:
        actor_start_slow_fall(p);
        break;
    case 5:
        actor_slow_fall_land_end(p);
        break;
    }
}

void actor_stomp_special_variant_dispatch(Actor *p)
{
    switch (p->mode) {
    case 0:
        actor_dash_combo_dispatch((s1_DashActor *)p);
        break;
    case 1:
        actor_stomp_recovery_dispatch((s1_RecoveryActor *)p);
        break;
    case 2:
        actor_bounce_hop_dispatch((s3_HopActor *)p);
        break;
    case 3:
        actor_dash_strike_dispatch((s1_DashActor *)p);
        break;
    case 4:
        actor_turn_burst_fall_dispatch(p);
        break;
    case 5:
        actor_plunge_strike_dispatch((s3_HopActor *)p);
        break;
    }
}

#undef Actor
#undef Model

/* ---- section 3 ---- */
#define BlendActor S3_BlendActor
#define BlendNode S3_BlendNode
typedef ModelBlend BlendNode;

typedef struct {
    signed char tag, player;
    char pad_02[19];
    signed char phase;
    signed char action, variant;
    signed char move, pad_19[2];
    signed char emitted;
    short timer;
    char pad_1e[2];
    short event_sent;
    char pad_22[0x118 - 0x22];
    BlendNode *parts[2];
    char pad_120[0x371a - 0x120];
    signed char transformed;
} BlendActor;

extern int actor_bank6_select_query_b[];
extern int actor_bank6_select_query_a[];
extern int actor_predicate_always_true(BlendActor *, int *);

void actor_bank6_pose6_blend_start(BlendActor *actor)
{
    actor_set_animation_pair(actor, actor->player, 6, 6, actor->player, 6, 6);
    actor->parts[0]->blend9c = actor->parts[0]->blenda0 = actor->parts[1]->blend9c =
        actor->parts[1]->blenda0 = 1.0f;
    actor->parts[0]->blend94 = actor->parts[1]->blend94 = actor->parts[0]->blend98 =
        actor->parts[1]->blend98 = 1.0f;
    actor->action++;
}

void actor_bank6_wait_advance_phase(BlendActor *actor)
{
    if (anim_channels_update_playback(actor))
        actor->phase++;
}

void actor_bank6_pose6_blend_dispatch(BlendActor *actor)
{
    switch (actor->action) {
    case 0:
        actor_bank6_pose6_blend_start(actor);
        break;
    case 1:
        actor_bank6_wait_advance_phase(actor);
        break;
    }
}

void actor_bank6_variant_blend_start(BlendActor *actor)
{
    if (actor->variant) {
        actor_set_animation_pair(actor, actor->player, 6, 0, actor->player, 6, 0);
    } else {
        actor_set_animation_pair(actor, actor->player, 6, 1, actor->player, 6, 1);
    }
    actor->parts[0]->blend9c = actor->parts[0]->blenda0 = actor->parts[1]->blend9c =
        actor->parts[1]->blenda0 = 1.0f;
    actor->parts[0]->blend94 = actor->parts[1]->blend94 = actor->parts[0]->blend98 =
        actor->parts[1]->blend98 = 1.0f;
    actor->action++;
    actor->event_sent = 0;
}

void actor_bank6_variant_pitch_tick(BlendActor *actor)
{
    if (actor->variant && !actor->event_sent && actor->parts[0]->frame >= 56.0f) {
        actor->event_sent++;
        actor_spawn_landing_surface_effect(actor);
    }
    if (anim_channels_update_playback(actor))
        actor_return_to_neutral(actor);
}

void actor_bank6_variant_blend_dispatch(BlendActor *actor)
{
    switch (actor->action) {
    case 0:
        actor_bank6_variant_blend_start(actor);
        break;
    case 1:
        actor_bank6_variant_pitch_tick(actor);
        break;
    }
}

void actor_bank6_transform_blend_tick(BlendActor *actor)
{
    switch (actor->phase) {
    case 0:
        switch (actor->variant) {
        case 0:
            if (!actor->transformed) {
                actor_set_animation_pair(actor, actor->player, 6, 2, actor->player, 6, 2);
                actor->move = 0;
            } else {
                actor_set_animation_pair(actor, actor->player, 6, 13, actor->player, 6, 13);
                actor->move = 1;
            }
            break;
        case 1:
            if (!actor->transformed) {
                actor_set_animation_pair(actor, actor->player, 6, 3, actor->player, 6, 3);
                actor->move = 2;
            } else {
                actor_set_animation_pair(actor, actor->player, 6, 13, actor->player, 6, 13);
                actor->move = 3;
            }
            break;
        case 2:
            actor_set_animation_pair(actor, actor->player, 6, 4, actor->player, 6, 4);
            actor->move = 4;
            break;
        case 3:
            actor_set_animation_pair(actor, actor->player, 6, 5, actor->player, 6, 5);
            actor->move = 5;
            break;
        }
        actor->parts[0]->blend9c = actor->parts[0]->blenda0 = actor->parts[1]->blend9c =
            actor->parts[1]->blenda0 = 1.0f;
        actor->parts[0]->blend94 = actor->parts[1]->blend94 = actor->parts[0]->blend98 =
            actor->parts[1]->blend98 = 1.0f;
        actor->phase++;
        actor->timer = 0;
    case 1:
        switch (actor->move) {
        case 1:
        case 3:
            actor->timer++;
            if (actor->timer == 93) {
                effect_spawn_mirrored_anchor_models(actor, 0);
                actor->emitted = 0;
            }
            break;
        }
        anim_channels_update_playback(actor);
        break;
    }
}

int actor_bank6_select_predicate(BlendActor *actor)
{
    if (actor_predicate_always_true(actor, actor_bank6_select_query_b))
        return 1;
    if (actor_predicate_always_true(actor, actor_bank6_select_query_a))
        return 0;
    return 99;
}

#undef BlendActor
#undef BlendNode
