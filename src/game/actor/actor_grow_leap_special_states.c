/* @unit 0c098558-0c09a4a8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_camera.h"
extern void actor_drain_gauge(void *, int);
extern int actor_landing_check(void *, int, int);
extern int vector3_add_in_place(void *, const void *);
extern int camera_all_slots_apply_shake(char *);
extern void effect_create_aimed_projectile(void *, int);
extern void actor_spawn_heavy_landing_effect(void *);
extern int player_voice_play(void *, int);
extern void effect_spawn_spinning_ring_fade(void *, int);
extern unsigned char anim_channels_update_playback(void *);
extern void anim_apply_root_motion_delta(void *);
extern void actor_return_to_neutral(void *);
extern void actor_set_action(void *, int, int);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_linked_strike_notify_opponents(void *, int);
extern int actor_heading_to_goal_point(void *);
extern int game_scene_0c241c20[];
#define game_scene_0c241c20 ((char **)game_scene_0c241c20) /* this unit's view */
/* @unit 0c098558-0c0997c0 @fill 00 -extra=a=400 */
typedef ModelPart Part;
typedef struct Actor {
    char tag;
    signed char player;
    char pad2[0xc4 - 2];
    Part *parts[16];
    char pad104[0x118 - 0x104];
    Part *model;
} Actor;
typedef ModelBlend Model;
typedef struct F1_Actor {
    char tag;
    signed char player;
    char pad2[18];
    signed char state, phase;
    char pad22[6];
    short timer, frame;
    char pad32[8];
    Vec3 position;
    int angles[3];
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *model;
    char pad284[14224 - 284];
    float speed;
    char pad14228[14412 - 14228];
    short angle_offset;
    char pad14414[2];
    unsigned int direction;
} F1_Actor;
typedef Vec3 F3_Vec3;
typedef ModelBlend F3_Model;
typedef struct Target {
    signed char active;
} Target;
typedef struct F3_Actor {
    char tag;
    signed char player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad18[4];
    short timer, count, w32, w34;
    char pad24[4];
    F3_Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    F3_Vec3 velocity, acceleration;
    char pad64[180];
    F3_Model *models[2];
    char pad120[0x446 - 0x120];
    signed char turn_flag, move_flag;
    char pad448[0x3747 - 0x448];
    signed char action;
    char pad3748[0x377c - 0x3748];
    Target *target;
    char pad3780[0x380c - 0x3780];
    F3_Vec3 goal;
} F3_Actor;
typedef Vec3 F4_Vec3;
typedef ModelBlend F4_Model;
typedef struct F4_Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    F4_Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    F4_Vec3 velocity, acceleration;
    char pad64[180];
    F4_Model *models[2];
} F4_Actor;
extern int actor_kind_leap_anim_start();
extern int actor_hop_leap_windup_begin();
extern int actor_item_grab_or_turn_begin();
extern int actor_face_target_anim28_begin();
extern int actor_snap_floor_height_ahead();
extern int actor_hop_generic_anim_start();
extern int actor_hop_turn_begin();
extern int actor_integrate_fall_height();
extern int actor_launch_ballistic_to_target();
extern int actor_push_along_heading();
extern int actor_rear_launch_anim_start();
extern int actor_select_nearest_target();
extern int collision_body_rising();
extern float math_cos_angle16();
extern float math_signed_sqrt();
extern float math_sin_angle16();
extern int player_model_display_init();
extern int player_sfx_play_footstep_variant();
extern int smoke_puff_spawn_colored_single();
void actor_scale_part_in_model_window(Actor *actor, int index, float start, float end, float scale);
void actor_start_pair_action_four();
void actor_start_pair_action_zero();
void actor_start_pair_action_one();
void actor_start_pair_action_two();
void actor_start_pair_action_eleven();
void actor_start_pair_action_eight();
void actor_start_pair_action_six();
void actor_wait_pair_frame_event();
void actor_launch_pair_action_three();
void actor_init_pair_action_dispatch();
void actor_dive_drift_land_tick();
void actor_bounce_launch_tick();
void actor_bounce_fall_tick();
void actor_dive_bounce_dispatch();
void actor_start_dive_braking();
void actor_tick_dive_braking();
void actor_tick_dive_brake_recovery();
void actor_dispatch_dive_braking();
void actor_turn_launch_anim10();
void actor_turn_launch_land_anim12();
void actor_turn_launch_finish_tick();
void actor_turn_launch_anim10_dispatch();
void actor_tick_pair_scale_windows();
void actor_pair_action_move_tick();
void actor_grow_sequence_begin();
void actor_grow_sequence_charge_tick();
void actor_grow_sequence_swell_tick();
void actor_grow_sequence_settle_tick();
void actor_grow_sequence_leap_tick();
void actor_grow_sequence_rampage_tick();
void actor_grow_sequence_shrink_tick();
void actor_grow_sequence_finish();
void actor_grow_sequence_dispatch();
void actor_grow_sequence_variant_begin();
void actor_grow_sequence_variant_dispatch();
extern char actor_target_search_table[];
extern unsigned int game_frame_counter;

void actor_scale_part_in_model_window(Actor *actor, int index, float start, float end, float scale)
{
    Part *model;
    if (!(actor->model->scale.z < end + 4.0f)) {
        actor->parts[index]->flags = 31;
        actor->parts[index]->scale.z += (1.0f - scale) / 4.0f;
        if (1.0f > actor->parts[index]->scale.z)
            actor->parts[index]->scale.z = 1.0f;
        actor->parts[index]->scale.x = actor->parts[index]->scale.y = actor->parts[index]->scale.z;
    } else if (!(start > (model = actor->model)->scale.z) && !(model->scale.z > end)) {
        actor->parts[index]->flags = 31;
        actor->parts[index]->scale.z += (scale + -1.0f) / (end - start);
        if (actor->parts[index]->scale.z > scale)
            actor->parts[index]->scale.z = scale;
        actor->parts[index]->scale.x = actor->parts[index]->scale.y = actor->parts[index]->scale.z;
    }
}
void actor_start_pair_action_four(actor) Actor *actor;
{
    actor_set_animation_pair(actor, actor->player, 1, 4, actor->player, 1, 4);
}
void actor_start_pair_action_zero(actor) Actor *actor;
{
    actor_set_animation_pair(actor, actor->player, 1, 0, actor->player, 1, 0);
}
void actor_start_pair_action_one(actor) Actor *actor;
{
    actor_set_animation_pair(actor, actor->player, 1, 1, actor->player, 1, 1);
}
void actor_start_pair_action_two(p) F1_Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 2, p->player, 1, 2);
}
void actor_start_pair_action_eleven(p) F1_Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 11, p->player, 1, 11);
}
void actor_start_pair_action_eight(p) F1_Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 8, p->player, 1, 8);
}
void actor_start_pair_action_six(p) F1_Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 6, p->player, 1, 6);
    p->frame = 0;
}
void actor_wait_pair_frame_event(p) F1_Actor *p;
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    if (++p->frame == 50)
        actor_spawn_heavy_landing_effect(p);
    anim_apply_root_motion_delta(p);
}
void actor_launch_pair_action_three(p) F1_Actor *p;
{
    actor_set_animation_pair(p, p->player, 2, 3, p->player, 2, 3);
    p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.y = 20.0f;
    p->acceleration.y = -2.799999952316284f;
    p->timer = 5;
}
typedef struct PairActionActor {
    unsigned char pad0[0x118];
    F4_Model *models[2];
    unsigned char pad120[0x3732 - 0x120];
    signed char move, kind_3733;
} PairActionActor;
extern void (*const actor_pair_action_start_handlers[])(PairActionActor *);

void actor_init_pair_action_dispatch(PairActionActor *p)
{
    player_model_display_init(p);
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_pair_action_start_handlers[p->kind_3733](p);
        break;
    case 2:
        actor_start_pair_action_eleven(p);
        break;
    case 3:
        actor_start_pair_action_eight(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_launch_pair_action_three(p);
        break;
    case 6:
        actor_start_pair_action_six(p);
        break;
    case 7:
        actor_hop_generic_anim_start(p);
        break;
    case 8:
        actor_rear_launch_anim_start(p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_hop_leap_windup_begin(p);
        break;
    case 13:
        actor_item_grab_or_turn_begin(p);
        break;
    case 14:
        actor_face_target_anim28_begin(p);
        break;
    }
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
}
void actor_dive_drift_land_tick(p) F3_Actor *p;
{
    int contact;
    if (p->timer) {
        if (--p->timer <= 0) {
            p->velocity.y = -20.0f;
            p->acceleration.y = -2.0f;
        }
    }
    anim_channels_update_playback(p);
    if (!p->target->active) {
        if (collision_body_rising(p->target) && p->position.y > p->goal.y &&
            math_signed_sqrt((p->position.x - p->goal.x) * (p->position.x - p->goal.x) +
                             (p->position.z - p->goal.z) * (p->position.z - p->goal.z)) < 200.0f) {
            p->position.x += (p->goal.x - p->position.x) / 6.0f;
            p->position.z += (p->goal.z - p->position.z) / 6.0f;
        }
    }
    if ((contact = actor_landing_check(p, 0, 0)) != 0) {
        if (contact == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        actor_set_animation_pair(p, p->player, 2, 4, p->player, 2, 4);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->subphase++;
        camera_all_slots_apply_shake(game_scene_0c241c20[0]);
        actor_spawn_heavy_landing_effect(p);
        p->velocity.y = 0.0f;
        p->acceleration.y = -1.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_bounce_launch_tick(p) F3_Actor *p;
{
    if (anim_channels_update_playback(p)) {
        p->subphase++;
        actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
        p->velocity.x = math_sin_angle16(p->heading) * 10.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 10.0f;
        p->acceleration.y = -1.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_bounce_fall_tick(p) F3_Actor *p;
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0))
        p->velocity.y = 0.0f;
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_dive_bounce_dispatch(p) F3_Actor *p;
{
    switch (p->subphase) {
    case 0:
        actor_dive_drift_land_tick(p);
        break;
    case 1:
        actor_bounce_launch_tick(p);
        break;
    case 2:
        actor_bounce_fall_tick(p);
        break;
    }
}
void actor_start_dive_braking(p) F3_Actor *p;
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 9, p->player, 2, 9);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->turn_flag = 1;
        p->move_flag = 1;
        anim_channels_update_playback(p);
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120);
        p->heading = actor_heading_to_goal_point(p);
        p->count = 42;
        actor_push_along_heading(p, 25.0f, p->count);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->action = 4;
        p->subphase++;
        p->phase = 0;
    }
}
void actor_tick_dive_braking(p) F3_Actor *p;
{
    switch (p->phase) {
    case 0:
        if (!(game_frame_counter & 3))
            smoke_puff_spawn_colored_single(p->player, &p->position);
        if (--p->count <= 0) {
            actor_push_along_heading(p, 5.0f, 30);
            p->phase++;
        }
        break;
    case 1:
        if (!(p->models[0]->frame < 70.0f))
            p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        break;
    }
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_tick_dive_brake_recovery(p) F3_Actor *p;
{
    if (actor_landing_check(p, 0, 0) || --p->timer == 0) {
        actor_return_to_neutral(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}
void actor_dispatch_dive_braking(p) F3_Actor *p;
{
    switch (p->subphase) {
    case 0:
        actor_start_dive_braking(p);
        break;
    case 1:
        actor_tick_dive_braking(p);
        break;
    case 2:
        actor_tick_dive_brake_recovery(p);
        break;
    }
}
void actor_turn_launch_anim10(p) F4_Actor *p;
{
    int target;
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        p->heading = (unsigned short)(p->heading + 0x8000);
        player_sfx_play_footstep_variant(p->player, 0);
        target = actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 24);
        if (target && p->player + 1 != target)
            p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
        p->phase++;
    }
}
void actor_turn_launch_land_anim12(p) F4_Actor *p;
{
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_spawn_heavy_landing_effect(p);
        camera_all_slots_apply_shake(game_scene_0c241c20[0]);
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_turn_launch_finish_tick(p) F4_Actor *p;
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
    }
}
void actor_turn_launch_anim10_dispatch(p) F4_Actor *p;
{
    switch (p->phase) {
    case 0:
        actor_turn_launch_anim10(p);
        break;
    case 1:
        actor_turn_launch_land_anim12(p);
        break;
    case 2:
        actor_turn_launch_finish_tick(p);
        break;
    }
}
void actor_tick_pair_scale_windows(PairActionActor *p)
{
    switch (p->kind_3733) {
    case 0:
        actor_scale_part_in_model_window((void *)p, 16, 12.0f, 13.0f, 1.4f);
        break;
    case 1:
        actor_scale_part_in_model_window((void *)p, 6, 5.0f, 9.0f, 1.4f);
        break;
    case 2:
        break;
    case 3:
        actor_scale_part_in_model_window((void *)p, 6, 17.0f, 21.0f, 1.4f);
        actor_scale_part_in_model_window((void *)p, 10, 17.0f, 21.0f, 1.4f);
        break;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}
typedef struct SeqSlot {
    char pad0[13];
    signed char active;
} SeqSlot;
typedef struct SeqActor {
    char tag;
    signed char player;
    char pad2[0x15 - 2];
    signed char phase;
    char pad16[0x1b - 0x16];
    signed char mode_1b;
    short timer, frame, delay, index;
    char pad24[4];
    F4_Vec3 position;
    int pitch, heading, spin;
    F4_Vec3 scale, velocity, acceleration;
    char pad64[0x118 - 0x64];
    F4_Model *models[2];
    char pad120[0x42c - 0x120];
    unsigned short buttons;
    char pad42e[2];
    unsigned short pressed;
    char pad432[0x3732 - 0x432];
    signed char move;
    char pad3733[0x375a - 0x3733];
    signed char flag_375a;
    char pad375b[0x378c - 0x375b];
    float size;
    char pad3790[0x3850 - 0x3790];
    int target_heading;
    char pad3854[0x38f8 - 0x3854];
    SeqSlot slot;
} SeqActor;
typedef struct {
    int heading;
    char pad[756];
} PadHeading;
extern CameraHeading player_camera_headings[];
#define player_camera_headings ((PadHeading *)player_camera_headings) /* this unit's view */
extern int camera_shake_presets[];
#define camera_shake_presets ((char **)camera_shake_presets) /* this unit's view */
extern int actor_hop_flight_tick();
extern int actor_hop_settle_tick();
extern int actor_hop_state_tick();
extern int actor_air_combo_dispatch();
extern int actor_hop_leap_dispatch();
extern int actor_turn_or_grab_dispatch();
extern int actor_pitched_launch_dispatch();
extern int effect_spawn_growing_model();
extern int actor_select_player_animation();
extern int effect_spawn_debris_burst_variant();
extern int smoke_puff_spawn_double_player_ring();
extern int actor_stick_heading();
void actor_pair_action_move_tick(p) SeqActor *p;
{
    switch (p->move) {
    case 0:
        actor_tick_pair_scale_windows((void *)p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        break;
    case 2:
        actor_hop_flight_tick(p);
        break;
    case 3:
        actor_hop_settle_tick(p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        break;
    case 4:
        actor_hop_state_tick(p);
        break;
    case 5:
        actor_dive_bounce_dispatch(p);
        break;
    case 6:
        actor_wait_pair_frame_event(p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        break;
    case 7:
        actor_dispatch_dive_braking(p);
        break;
    case 8:
        actor_turn_launch_anim10_dispatch(p);
        break;
    case 9:
        actor_air_combo_dispatch(p);
        break;
    case 12:
        actor_hop_leap_dispatch(p);
        break;
    case 13:
        actor_turn_or_grab_dispatch(p);
        break;
    case 14:
        actor_pitched_launch_dispatch(p);
        break;
    }
    if (actor_landing_check(p, 0, 0) == 2)
        actor_set_action(p, 6, 0);
}
void actor_grow_sequence_begin(p) SeqActor *p;
{
    SeqSlot *slot = &p->slot;
    p->phase++;
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    slot->active = 1;
    p->timer = 48;
    p->frame = 58;
    p->delay = 65;
    p->index = 111;
    p->mode_1b = 0;
}
void actor_grow_sequence_charge_tick(p) SeqActor *p;
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (--p->timer == 0) {
        actor_drain_gauge(p, 1);
        effect_spawn_growing_model(p, 0);
        player_voice_play(p, 10);
        p->phase++;
    }
    p->frame--;
    p->delay--;
    p->index--;
}
void actor_grow_sequence_swell_tick(p) SeqActor *p;
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    p->scale.x += 0.1f;
    p->scale.y += 0.1f;
    p->scale.z += 0.1f;
    if (--p->frame == 0)
        p->phase++;
    p->delay--;
    p->index--;
}
void actor_grow_sequence_settle_tick(p) SeqActor *p;
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    p->scale.x -= 0.01f;
    p->scale.y -= 0.01f;
    p->scale.z -= 0.01f;
    if (--p->delay == 0)
        p->phase++;
    p->index--;
}
void actor_grow_sequence_leap_tick(p) SeqActor *p;
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (--p->index == 0) {
        actor_select_player_animation(p, 100);
        player_voice_play(p, 32);
        p->velocity.x = math_sin_angle16(p->heading) * 20.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 20.0f;
        p->velocity.y = 10.0f;
        p->acceleration.y = -2.0f;
        p->timer = 180;
        p->frame = 10;
        p->delay = 25;
        p->index = 10;
        p->phase++;
    }
}
void actor_grow_sequence_rampage_tick(p) SeqActor *p;
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (--p->frame <= 0) {
        p->frame = 10;
        actor_select_player_animation(p, 100);
    }
    if (--p->delay <= 0) {
        player_voice_play(p, 32);
        p->delay = 25;
    }
    if (--p->timer <= 0) {
        actor_set_animation_pair(p, p->player, 1, 22, p->player, 1, 22);
        p->phase++;
    } else {
        if (actor_landing_check(p, 0, 0)) {
            if (p->pressed & 0x100) {
                p->velocity.y = 38.699997f;
                p->acceleration.y = -2.0f;
            }
            if (p->velocity.y < 0.0f)
                p->velocity.y = 0.0f;
            effect_spawn_debris_burst_variant(p, 1);
            if (--p->index == 0) {
                p->index = 10;
                camera_all_slots_apply_shake(camera_shake_presets[0]);
                smoke_puff_spawn_double_player_ring(p->player, &p->position);
            }
        }
        actor_snap_floor_height_ahead(p);
        if (p->buttons & 0x3c00) {
            p->target_heading = player_camera_headings[p->player].heading + actor_stick_heading(p);
            p->heading = p->target_heading;
        }
        p->velocity.x = math_sin_angle16(p->heading) * 16.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 16.0f;
    }
}
void actor_grow_sequence_shrink_tick(p) SeqActor *p;
{
    if (!(p->scale.x > p->size)) {
        p->scale.x = p->scale.y = p->scale.z = p->size;
    } else {
        p->scale.x -= 0.1f;
        p->scale.y -= 0.1f;
        p->scale.z -= 0.1f;
    }
    if (anim_channels_update_playback(p)) {
        p->phase++;
        p->scale.x = p->scale.y = p->scale.z = p->size;
    } else {
        anim_apply_root_motion_delta(p);
    }
}
void actor_grow_sequence_finish(p) SeqActor *p;
{
    p->flag_375a = 0;
    actor_return_to_neutral(p);
}
void actor_grow_sequence_dispatch(p) SeqActor *p;
{
    switch (p->phase) {
    case 0:
        actor_grow_sequence_begin(p);
        break;
    case 1:
        actor_grow_sequence_charge_tick(p);
        break;
    case 2:
        actor_grow_sequence_swell_tick(p);
        break;
    case 3:
        actor_grow_sequence_settle_tick(p);
        break;
    case 4:
        actor_grow_sequence_leap_tick(p);
        break;
    case 5:
        actor_grow_sequence_rampage_tick(p);
        break;
    case 6:
        actor_grow_sequence_shrink_tick(p);
        break;
    case 7:
        actor_grow_sequence_finish(p);
        break;
    }
}
void actor_grow_sequence_variant_begin(p) SeqActor *p;
{
    p->phase++;
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->timer = 48;
    p->frame = 58;
    p->delay = 65;
    p->index = 111;
    p->mode_1b = 16;
}
void actor_grow_sequence_variant_dispatch(p) SeqActor *p;
{
    switch (p->phase) {
    case 0:
        actor_grow_sequence_variant_begin(p);
        break;
    case 1:
        actor_grow_sequence_charge_tick(p);
        break;
    case 2:
        actor_grow_sequence_swell_tick(p);
        break;
    case 3:
        actor_grow_sequence_settle_tick(p);
        break;
    case 4:
        actor_grow_sequence_leap_tick(p);
        break;
    case 5:
        actor_grow_sequence_rampage_tick(p);
        break;
    case 6:
        actor_grow_sequence_shrink_tick(p);
        break;
    case 7:
        actor_grow_sequence_finish(p);
        break;
    }
}

/* ---- section 1: state/w3/o15/t1/sec2.c ---- */
#define Actor S1_Actor
#define Model S1_Model
#define ResetModel S1_ResetModel
#define ModelActor S1_ModelActor
#define Part S1_Part
#define Target S1_Target
typedef ModelBlend ResetModel;
typedef struct {
    char pad00;
    signed char player;
    char pad02[19];
    signed char phase;
    char pad16[54];
    float vx, vy, vz, ax, ay, az;
    char pad64[180];
    ResetModel *models[2];
} ModelActor;

void actor_stop_anim23_drain_gauge(int actor)
{
    ModelActor *p = (ModelActor *)actor;
    p->phase++;
    p->vy = 0.0f;
    p->vz = 0.0f;
    p->vx = 0.0f;
    p->ay = 0.0f;
    p->az = 0.0f;
    p->ax = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 23, p->player, 1, 23);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_drain_gauge(p, 0);
}
#undef Actor
#undef Model
#undef ResetModel
#undef ModelActor
#undef Part
#undef Target

/* ---- section 2: state/w3/o15/t1/sec3.c ---- */
#define Actor S2_Actor
#define Model S2_Model
#define ResetModel S2_ResetModel
#define ModelActor S2_ModelActor
#define Part S2_Part
#define Target S2_Target
/* High leap after the animation, landing cues, frame-one and timer events, and their wrappers. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[21];
    signed char effect;
    char pad136[0x375a - 0x136];
    signed char busy;
} Actor;
extern void player_sfx_play(int, int);
extern void player_env_cue_play_bank0(int, int);

void actor_leap_after_anim16(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->velocity.y = 77.399994f;
        p->acceleration.y = -4.0f;
        actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
        player_voice_play(p, 9);
        p->phase++;
        player_sfx_play(p->player, 13);
    } else {
        anim_apply_root_motion_delta(p);
    }
}

void actor_leap_land_anim18(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        camera_all_slots_apply_shake(game_scene_0c241c20[5]);
        effect_spawn_spinning_ring_fade(p, 0);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
        actor_linked_strike_notify_opponents(p, 103);
        p->timer = 0;
        p->phase++;
        player_env_cue_play_bank0(p->player, p->effect);
    }
}

void actor_landed_frame_cues(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 1, 20, p->player, 1, 20);
        p->phase++;
    } else {
        anim_apply_root_motion_delta(p);
        if (p->models[0]->frame == 1.0f)
            actor_spawn_heavy_landing_effect(p);
        if (--p->timer <= 0) {
            p->timer = 20;
            effect_spawn_spinning_ring_fade(p, 1);
        }
    }
}

void actor_advance_after_anim(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        p->phase++;
    else
        anim_apply_root_motion_delta(p);
}

void actor_release_busy_flag(Actor *p)
{
    p->busy = 0;
    actor_return_to_neutral(p);
}

void actor_start_leap_anim16(Actor *p)
{
    p->phase++;
    p->velocity.y = 77.399994f;
    p->acceleration.y = -4.0f;
    actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_drain_gauge(p, 0);
    player_voice_play(p, 9);
}
#undef Actor
#undef Model
#undef ResetModel
#undef ModelActor
#undef Part
#undef Target

/* ---- section 3: state/w3/o15/t1/sec4.c ---- */
#define Actor S3_Actor
#define Model S3_Model
#define ResetModel S3_ResetModel
#define ModelActor S3_ModelActor
#define Part S3_Part
#define Target S3_Target

typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[6];
    short timer, cue, burst, count;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x42c - 0x120];
    unsigned short buttons;
    char pad42e[0x3731 - 0x42e];
    signed char locked;
    char pad3732[0x3749 - 0x3732];
    signed char busy;
    char pad374a[0x375a - 0x374a];
    signed char aim;
    char pad375b[0x3850 - 0x375b];
    union {
        int full;
        short half;
    } target_heading;
} Actor;
extern void vib_actor_start_pattern(Actor *, int);
extern void effect_spawn_falling_scatter(Actor *, signed char);
extern void smoke_puff_spawn_double_scaled_ring(int, Vec3 *, float, float);

void actor_stop_anim23_cue(Actor *p)
{
    p->phase++;
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 23, p->player, 1, 23);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 2);
}

void actor_leap_after_anim23(Actor *p)
{
    p->busy = 2;
    if (anim_channels_update_playback(p)) {
        p->velocity.y = 77.399994f;
        p->acceleration.y = -4.0f;
        actor_set_animation_pair(p, p->player, 1, 24, p->player, 1, 24);
        p->phase++;
    } else
        anim_apply_root_motion_delta(p);
}

void actor_rise_until_falling16(Actor *p)
{
    p->busy = 2;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->velocity.y < 0.0f) {
        actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
        p->timer = 24;
        p->phase++;
    }
}

void actor_hover_countdown_anim24(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 1, 24, p->player, 1, 24);
        p->phase++;
        p->timer = 180;
    } else {
        if (--p->timer == 0)
            actor_drain_gauge(p, 2);
        anim_apply_root_motion_delta(p);
    }
}

void actor_release_hold_drop(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->buttons & 0x200 || p->buttons & 0x80) {
        if (--p->timer != 0)
            return;
    }
    p->phase++;
    p->velocity.y = -10.0f;
    p->acceleration.y = -4.0f;
}

void actor_land_burst_on_contact(Actor *p)
{
    Vec3 pos;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        camera_all_slots_apply_shake(game_scene_0c241c20[5]);
        pos = p->position;
        pos.y += 50.0f;
        smoke_puff_spawn_double_scaled_ring(p->player, &pos, 2.0f, 150.0f);
        effect_spawn_spinning_ring_fade(p, 0);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
        actor_linked_strike_notify_opponents(p, 103);
        p->timer = 0;
        p->phase++;
        actor_spawn_heavy_landing_effect(p);
        vib_actor_start_pattern(p, 35);
    }
}

void actor_burst_countdown_start(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 1, 19, p->player, 1, 19);
        player_voice_play(p, 11);
        effect_spawn_falling_scatter(p, 127);
        p->timer = 90;
        p->cue = 10;
        p->burst = 24;
        p->count = 0;
        p->phase++;
    } else {
        anim_apply_root_motion_delta(p);
        if (--p->timer <= 0) {
            p->timer = 20;
            effect_spawn_spinning_ring_fade(p, 1);
        }
    }
}

void actor_burst_countdown_tick(Actor *p)
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (--p->burst == 0) {
        camera_all_slots_apply_shake(game_scene_0c241c20[0]);
        actor_spawn_heavy_landing_effect(p);
        p->burst = 24;
        effect_spawn_spinning_ring_fade(p, 1);
    }
    if (--p->cue == 0) {
        effect_spawn_falling_scatter(p, p->count);
        p->count++;
        p->cue = 2;
    }
    if (--p->timer == 0) {
        actor_set_animation_pair(p, p->player, 1, 20, p->player, 1, 20);
        p->phase++;
    }
}

void actor_advance_after_anim_or_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        p->phase++;
    else
        anim_apply_root_motion_delta(p);
}

/* Clear the aim flag +0x375a and end the action. */
void actor_leap23_clear_aim_end(Actor *p)
{
    p->aim = 0;
    actor_return_to_neutral(p);
}

/* Leap again: velocity 77.4 up with gravity -4, animation 16, unit model scale, sound 2. */
void actor_leap23_releap_start(Actor *p)
{
    p->phase++;
    p->velocity.y = 77.399994f;
    p->acceleration.y = -4.0f;
    actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 2);
}

void actor_leap23_hover_state_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_stop_anim23_cue(p);
        break;
    case 1:
        actor_leap_after_anim23(p);
        break;
    case 2:
        actor_rise_until_falling16(p);
        break;
    case 3:
        actor_hover_countdown_anim24(p);
        break;
    case 4:
        actor_release_hold_drop(p);
        break;
    case 5:
        actor_land_burst_on_contact(p);
        break;
    case 6:
        actor_burst_countdown_start(p);
        break;
    case 7:
        actor_burst_countdown_tick(p);
        break;
    case 8:
        actor_advance_after_anim_or_tick(p);
        break;
    case 9:
        actor_leap23_clear_aim_end(p);
        break;
    }
}

void actor_releap_hover_state_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_leap23_releap_start(p);
        break;
    case 1:
        actor_rise_until_falling16(p);
        break;
    case 2:
        actor_hover_countdown_anim24(p);
        break;
    case 3:
        actor_release_hold_drop(p);
        break;
    case 4:
        actor_land_burst_on_contact(p);
        break;
    case 5:
        actor_burst_countdown_start(p);
        break;
    case 6:
        actor_burst_countdown_tick(p);
        break;
    case 7:
        actor_advance_after_anim_or_tick(p);
        break;
    case 8:
        actor_leap23_clear_aim_end(p);
        break;
    }
}

void actor_anim15_turn_start(Actor *p)
{
    p->phase++;
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 15, p->player, 1, 15);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_drain_gauge(p, 0);
    p->timer = 13;
    p->cue = 23;
    if (p->locked == 0) {
        p->burst = 4;
        p->target_heading.full = actor_heading_to_goal_point(p);
    } else {
        p->burst = 0;
    }
}

void actor_anim15_turn_tick(Actor *p)
{
    int diff;
    if (p->burst) {
        diff = (unsigned short)(p->target_heading.half - p->heading);
        if (diff & 0x8000)
            diff |= 0xffff0000;
        p->heading = (unsigned short)(p->heading + diff / p->burst);
        p->burst--;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->phase++;
    } else {
        anim_apply_root_motion_delta(p);
        if (--p->timer == 0) {
        }
        if (--p->cue == 0) {
            effect_create_aimed_projectile(p, 0);
            player_voice_play(p, 9);
        }
    }
}

void actor_anim15_clear_aim_end(Actor *p)
{
    p->aim = 0;
    actor_return_to_neutral(p);
}

void actor_anim15_turn_state_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_anim15_turn_start(p);
        break;
    case 1:
        actor_anim15_turn_tick(p);
        break;
    case 2:
        actor_anim15_clear_aim_end(p);
        break;
    }
}
#undef Actor
#undef Model
#undef ResetModel
#undef ModelActor
#undef Part
#undef Target

/* ---- section 4: state/w3/o15/t1/sec5b.c ---- */
#define Actor S4_Actor
#define Model S4_Model
#define ResetModel S4_ResetModel
#define ModelActor S4_ModelActor
#define Part S4_Part
#define Target S4_Target
/* Stop, play animation 14 and turn in steps toward a target heading; events at the countdowns. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[6];
    short timer, fall_timer, turn_steps;
    char pad22[6];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x3731 - 0x120];
    signed char grounded;
    char pad3732[0x375a - 0x3732];
    signed char aim;
    char pad375b[0x3850 - 0x375b];
    union {
        int full;
        short half;
    } turn_target;
} Actor;

void actor_stop_turn_anim14(Actor *p)
{
    p->phase++;
    p->velocity.y = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_drain_gauge(p, 0);
    p->timer = 19;
    p->fall_timer = 37;
    if (p->grounded == 0) {
        p->turn_steps = 4;
        p->turn_target.full = actor_heading_to_goal_point(p);
    } else {
        p->turn_steps = 0;
    }
}

void actor_step_turn_and_fall(Actor *p)
{
    int delta;
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (p->turn_steps) {
        delta = (unsigned short)(p->turn_target.half - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        p->heading = (unsigned short)(p->heading + delta / p->turn_steps);
        p->turn_steps--;
    }
    if (--p->timer == 0) {
        effect_create_aimed_projectile(p, 1);
        player_voice_play(p, 9);
    }
    if (--p->fall_timer == 0) {
        p->velocity.y = -12.0f;
        p->acceleration.y = -1.2f;
        p->phase++;
    }
}

void actor_stepped_turn_fall_land(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        actor_set_action(p, 6, 0);
    }
}

void actor_stepped_turn_phase_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_stop_turn_anim14(p);
        break;
    case 1:
        actor_step_turn_and_fall(p);
        break;
    case 2:
        actor_stepped_turn_fall_land(p);
        break;
    }
}

void actor_grow_leap_special_dispatch(Actor *p)
{
    switch (p->aim) {
    case 0:
        actor_anim15_turn_state_dispatch((S3_Actor *)p);
        break;
    case 1:
        actor_grow_sequence_dispatch((SeqActor *)p);
        break;
    case 2:
        actor_leap23_hover_state_dispatch((S3_Actor *)p);
        break;
    case 3:
        actor_stepped_turn_phase_dispatch(p);
        break;
    case 4:
        actor_grow_sequence_variant_dispatch((SeqActor *)p);
        break;
    case 5:
        actor_releap_hover_state_dispatch((S3_Actor *)p);
        break;
    }
}
#undef Actor
#undef Model
#undef ResetModel
#undef ModelActor
#undef Part
#undef Target
