/* @unit 0c085eac-0c08cc74 @fill 00 -extra=a=400 */
#include "ps2_item_tables.h"
#include "ps2_math.h"
#include "ps2_item.h"
#include "ps2_camera.h"
#include "ps2_render.h"
/* Held-item launch, swing, throw, strike and combo action states (one source file: 0c085eac-0c08cc74). */
/* Section-local types carry a _sN suffix; calls across sections use K&R declarations. */
extern void actor_snap_floor_height_ahead();
extern void actor_apply_run_table_velocity();
extern void item_toss_spawn_reward_table();
extern void particle_effect_spawn_by_kind();
extern void actor_part_shrink_blink_spawn();
extern int vector3_add_in_place();
int actor_choose_masked_action_branch();
extern int actor_find_partner_opponent();
extern void actor_grab_hand_point_cue_tick();
void actor_guarded_owner_air_finish();
void actor_guarded_owner_air_tick();
int actor_held_item_can_continue();
extern void actor_install_indexed_timeline();
extern void actor_integrate_fall_height();
void actor_item_arc_throw_flight_tick();
void actor_item_arc_throw_hold_tick();
void actor_item_pitched_step_dispatch();
void actor_item_set_down_air_tick();
void actor_item_set_down_phase_dispatch();
void actor_item_set_down_tick();
void actor_item_swing_tick();
extern int actor_landing_check();
extern int actor_linked_hit_spawn();
void actor_owner_notify_at_frame16();
extern void actor_release_held_item_flagged();
extern void actor_return_to_neutral();
extern void actor_rise_step();
extern int actor_select_nearest_target();
int actor_select_target_from_hold_pose();
extern void actor_set_action(void *, signed char, signed char);
extern void actor_set_animation_pair();
extern void actor_start_reaction_height_offset();
extern int actor_stick_heading();
extern int actor_stick_held();
extern int actor_update_animation_flags();
extern void anim_apply_root_motion_delta();
extern void anim_channel_start_animation();
extern unsigned char anim_channels_update_playback();
extern int collision_body_rising();
extern void effect_spawn_at_position();
extern void effect_spawn_item_strike_fragments();
extern void effect_spawn_pop_shrink();
extern void effect_three_model_burst_spawn();
extern void item_apply_owner_model_timing();
extern void item_apply_pickup_timing();
extern void item_effect_slot_start();
extern void item_enter_state(void *, signed char, signed char);
extern void item_enter_state_eight(void *, signed char, signed char);
extern void item_enter_state_seven(void *, signed char, signed char);
extern int math_atan_angle16(float);
extern float math_cos_angle16(int);
extern float math_signed_sqrt(float);
extern float math_sin_angle16(int);
extern void matrix_extract_origin_thunk();
extern int player_sfx_play();
extern int render_spawn_colored_owner_attachment();
extern void smoke_puff_spawn_colored_single();
extern void smoke_puff_spawn_player_ring();
extern int vec_heading_toward();
extern float vector3_length();
typedef Vec3 Vec3_s12;
typedef ModelBlend ActorModel_s12;
typedef struct {
    char pad0;
    signed char player;
    char pad02[20];
    signed char motion_state, phase;
    char pad24[6];
    short delay, pad32, life;
    char pad36[4];
    Vec3_s12 position;
    int pitch, heading;
    char pad60[16];
    Vec3_s12 velocity, accel;
    char pad100[180];
    ActorModel_s12 *model;
    char pad284[21];
    signed char can_retarget;
    char pad306[74];
    float height_gate;
    char pad384[0x371d - 384];
    signed char posture;
    char pad371e[10];
    signed char request, pad3729, target;
    char pad372b[6];
    signed char motion_guard;
    char pad3732[0x376c - 0x3732];
    int held;
    char pad3770[0x380c - 0x3770];
    Vec3_s12 destination;
    char pad3818[0x3938 - 0x3818];
} Action_s12;
/* ---- section 1: actor_held_item_launch_states.c ---- */
typedef Vec3 Vector_s1;
typedef struct Model_s1 {
    char reserved[0x84];
    signed char landed;
    char pad85[7];
    float height;
} Model_s1;
typedef ItemInfo ItemDef_s1;
typedef struct {
    char data[24];
} HoldPose_s1;
typedef struct Actor_s1 Actor_s1;
struct Actor_s1 {
    signed char active, player, variant;
    char pad3[19];
    signed char b22;
    char pad23[5];
    short timer, w30, w32, h34;
    char pad36[4];
    Vector_s1 position;
    char pad52[4];
    int heading;
    char pad60[16];
    Vector_s1 velocity;
    float f88, f92, f96;
    char pad100[0x118 - 100];
    Model_s1 *models[2];
    char pad120[380 - 0x120];
    float f380;
    char pad384[1052 - 384];
    unsigned char item_kind;
    signed char b1053;
    char pad1054[2];
    short h1056;
    char pad1058[10];
    unsigned short h1068;
    char pad1070[2];
    unsigned short h1072;
    char pad1074[14102 - 1074];
    signed char b14102;
    char pad14103[5];
    signed char b14108;
    signed char mode;
    char pad14110[3];
    unsigned char item;
    char pad14114[2];
    signed char b14116;
    char pad14117[8];
    signed char b14125;
    char pad14126[3];
    signed char b14129;
    char pad14130[14151 - 14130];
    signed char b14151;
    char pad14152[14163 - 14152];
    signed char b14163;
    char pad14164[14176 - 14164];
    Actor_s1 *target2;
    char pad14180[8];
    Actor_s1 *held;
    char pad14192[12];
    Actor_s1 *target;
    char pad14208[0x37a0 - 14208];
    float ground_accel;
    float f14244;
    char pad37a8[14348 - 0x37a8];
    Vector_s1 target_pos;
    unsigned short h14360;
    char pad14362[14416 - 14362];
    int turn;
    char pad14420[14648 - 14420];
};
extern ItemDef_s1 item_definitions[];
extern signed char actor_hold_pose_indices[][16];
extern HoldPose_s1 actor_hold_pose_targets[];
extern Action_s12 player_table[];

int actor_select_target_from_hold_pose(p, kind)
Actor_s1 *p;
int kind;
{
    Actor_s1 *t;
    int h;
    if (collision_body_rising(p)) {
        h = actor_select_nearest_target(
            p,
            (HoldPose_s1 *)((char *)actor_hold_pose_targets +
                            (actor_hold_pose_indices[item_definitions[p->item].pose_a][p->variant] *
                             3) *
                                8));
    } else {
        h = actor_select_nearest_target(
            p,
            (HoldPose_s1 *)((char *)actor_hold_pose_targets +
                            (actor_hold_pose_indices[item_definitions[p->item].pose_b][p->variant] *
                             3) *
                                8));
    }
    if (h) {
        p->b14125 = kind;
        if (h != p->player + 1) {
            p->target = t = (Actor_s1 *)player_table + (h - 1);
            p->target2 = t;
            p->target_pos = p->target->position;
        }
    } else
        p->b14129 = 2;
    return 0;
}

int actor_held_item_can_continue(p)
Actor_s1 *p;
{
    if (!p->held)
        return 0;
    switch (item_definitions[p->held->item_kind].hold_class) {
    case 0:
        if (p->held->b1053 == 4 || p->held->b1053 == 7)
            return 1;
        break;
    case 1:
        if (p->held->h1056)
            return 1;
        break;
    case 2:
        if (p->held->h1056)
            return 1;
        break;
    }
    return 0;
}

int actor_choose_masked_action_branch(p, mask)
Actor_s1 *p;
int mask;
{
    if (p->h1072 & mask & 512) {
        p->b14129 = 0;
        return 1;
    }
    if (p->h1072 & mask & 128) {
        p->b14129 = 2;
        return 1;
    }
    return 0;
}

void actor_reset_early_action_groups(Actor_s1 *p)
{
    actor_return_to_neutral(p);
}

void actor_reset_late_action_groups(Actor_s1 *p)
{
    actor_return_to_neutral(p);
}

void actor_begin_contact_or_launch(Actor_s1 *p)
{
    if (p->f380 > 0.0f) {
        if (p->variant == 8 && p->b14108)
            actor_set_animation_pair(p, p->player, 2, 25, p->player, 2, 25);
        else
            actor_set_animation_pair(p, p->player, 2, 2, p->player, 2, 2);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->b22 = 0;
    } else {
        actor_set_animation_pair(p, -1, 2, 22, -1, 2, 22);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->velocity.x = math_sin_angle16(p->heading) * 5.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 5.0f;
        p->velocity.y = 18.0f;
        p->f92 = -1.225f;
        p->f88 = p->f96 = 0.0f;
        p->b22 = 1;
    }
    p->h34 = 0;
}

void actor_item_release_finish_tick(Actor_s1 *p)
{
    signed char state = p->b22;
    if ((!state && !(p->models[0]->height < 14.0f) && !p->h34) ||
        (state && !(p->models[0]->height < 12.0f) && !p->h34)) {
        p->h34++;
        item_enter_state_eight(p->held, p->player, !p->b14129 ? 0 : 1);
        item_apply_pickup_timing(p, p->held);
    }
    if (!p->b22) {
        if (anim_channels_update_playback(p))
            actor_return_to_neutral(p);
    } else {
        anim_channels_update_playback(p);
        if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            actor_set_action(p, 6, 0);
            return;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, (Vector_s1 *)&p->f88);
    }
}

#define B_s1(p, o) (*(signed char *)((char *)(p) + (o)))
#define W_s1(p, o) (*(short *)((char *)(p) + (o)))
#define I_s1(p, o) (*(int *)((char *)(p) + (o)))
#define F_s1(p, o) (*(float *)((char *)(p) + (o)))
#define P_s1(p, o) (*(Actor_s1 **)((char *)(p) + (o)))

extern unsigned int game_frame_counter;
typedef struct {
    unsigned char pad[40];
} ModelTransform_s1;
typedef struct {
    ModelTransform_s1 *model;
    char pad[0x3938 - 4];
} ActorAttachment_s1;
extern ActorAttachment_s1 player_table_node18[];
extern ActorAttachment_s1 player_table_node15[];
#define STAGE_SMOKE_LEFT_s1 player_table_node15


/* manual: select grounded/airborne launch parameters and initialize a timed acceleration. */
void actor_begin_held_item_launch(Actor_s1 *e)
{
    if (e->f380 > 0.0f) {
        actor_set_animation_pair(e, -1, 3, 28, -1, 3, 28);
        item_apply_owner_model_timing(e, e->held);
        actor_select_target_from_hold_pose(e, 6);
        e->timer = 9;
        e->velocity.x = -4.0f;
        e->f88 = -e->velocity.x / (float)e->timer;
        e->velocity.y = e->f92 = 0.0f;
        e->b22 = 0;
    } else {
        actor_set_animation_pair(e, -1, 3, 29, -1, 3, 29);
        item_apply_owner_model_timing(e, e->held);
        actor_select_target_from_hold_pose(e, 6);
        e->timer = 20;
        e->velocity.x = -4.0f;
        e->f88 = -e->velocity.x / (float)e->timer;
        e->velocity.y = 18.0f;
        if (!(e->f92 < 0.0f))
            e->f92 = e->ground_accel;
        e->b22 = 1;
    }
    e->h34 = 0;
}


/* manual: preserve animation-gated horizontal motion, periodic effects and the next burst. */
void actor_tick_grounded_item_launch(Actor_s1 *e)
{
    Vector_s1 vector;
    if (anim_channels_update_playback(e)) {
        if (!actor_held_item_can_continue(e))
            actor_release_held_item_flagged(e);
        else
            item_enter_state(e->held, 5, e->player);
        actor_return_to_neutral(e);
        return;
    }
    if (!(18.0f > e->models[0]->height) && !e->h34) {
        e->h34++;
        item_enter_state_seven(e->held, e->player, 0);
        item_apply_pickup_timing(e, e->held);
    }
    if (e->models[0]->height > 18.0f && e->timer) {
        e->position.x += math_sin_angle16(e->heading) * e->velocity.x;
        e->position.z += math_cos_angle16(e->heading) * e->velocity.x;
        e->velocity.x -= e->f88;
        e->timer--;
        if (!(game_frame_counter & 3)) {
            matrix_extract_origin_thunk(player_table_node18[e->player].model + 1, &vector);
            vector.y = F_s1(e, 0x168);
            smoke_puff_spawn_colored_single(e->player, &vector);
            matrix_extract_origin_thunk(STAGE_SMOKE_LEFT_s1[e->player].model + 1, &vector);
            vector.y = F_s1(e, 0x168);
            smoke_puff_spawn_colored_single(e->player, &vector);
        }
    }
    if (actor_held_item_can_continue(e) && e->models[0]->height > 38.0f &&
        actor_choose_masked_action_branch(e, 640)) {
        actor_set_animation_pair(e, -1, 3, 28, -1, 3, 28);
        item_apply_owner_model_timing(e, e->held);
        B_s1(e, 0x372d) = 6;
        e->timer = 9;
        e->h34 = 0;
        e->velocity.x = -4.0f;
        e->f88 = -e->velocity.x / (float)e->timer;
        e->velocity.y = e->f92 = 0.0f;
    }
}


/* manual: combine animation-driven horizontal motion with vertical integration and stopping. */
void actor_tick_airborne_item_launch(Actor_s1 *e)
{
    if (anim_channels_update_playback(e) ||
        (!(e->velocity.y > 0.0f) && actor_landing_check(e, 0, 0))) {
        if (!actor_held_item_can_continue(e))
            actor_release_held_item_flagged(e);
        else
            item_enter_state(e->held, 5, e->player);
        actor_return_to_neutral(e);
        return;
    }
    if (!(18.0f > e->models[0]->height) && !e->h34) {
        e->h34++;
        item_enter_state_seven(e->held, e->player, 0);
        item_apply_pickup_timing(e, e->held);
        e->velocity.y /= 2.0f;
    }
    if (e->models[0]->height > 18.0f && e->timer) {
        e->position.x += math_sin_angle16(e->heading) * e->velocity.x;
        e->position.z += math_cos_angle16(e->heading) * e->velocity.x;
        e->velocity.x -= e->f88;
        e->timer--;
    }
    e->position.y += e->velocity.y;
    e->velocity.y += e->f92;
    if (e->models[0]->height > 40.0f) {
        e->velocity.x = e->velocity.z = e->f88 = e->f96 = 0.0f;
    }
}


/* manual: dispatch the two action substates. */
void actor_dispatch_held_item_launch(Actor_s1 *p)
{
    switch (p->b22) {
    case 0:
        actor_tick_grounded_item_launch(p);
        return;
    case 1:
        actor_tick_airborne_item_launch(p);
        return;
    }
}

void actor_prepare_held_item_landing(Actor_s1 *e)
{
    if (e->f380 > 0.0f) {
        actor_set_animation_pair(e, -1, 3, 30, -1, 3, 30);
        actor_select_target_from_hold_pose(e, 6);
        e->h34 = 30;
        e->b22 = 0;
    } else {
        actor_set_animation_pair(e, -1, 3, 31, -1, 3, 31);
        e->velocity.x = e->velocity.z = e->f88 = e->f96 = 0.0f;
        e->velocity.y /= 8.0f;
        if (e->f92 < 0.0f) {
            ;
        } else
            e->f92 = e->ground_accel;
        e->f92 /= 16.0f;
        actor_select_target_from_hold_pose(e, 6);
        e->w32 = 50;
        e->h34 = 30;
        e->b22 = 1;
    }
    item_enter_state_seven(e->held, e->player, 0);
}

typedef CameraHeading StickSlot_s1;
extern StickSlot_s1 player_camera_headings[];

void actor_tick_grounded_item_steer(Actor_s1 *e)
{
    if ((e->h1068 & 0x280) || e->h34) {
        if (actor_stick_held(e)) {
            e->turn = (unsigned short)(player_camera_headings[e->player].angle +
                                       actor_stick_heading(e) - e->heading);
            if (e->turn & 0x8000)
                e->turn |= 0xffff0000;
            if (e->turn > 364 || e->turn < -364) {
                if (e->turn > 0)
                    e->turn = 364;
                else
                    e->turn = -364;
                e->heading = (unsigned short)(e->heading + (short)e->turn);
            }
        }
        anim_channels_update_playback(e);
        if (!actor_held_item_can_continue(e)) {
            actor_release_held_item_flagged(e);
            actor_return_to_neutral(e);
            return;
        }
        if (e->h34)
            e->h34--;
    } else {
        if (!actor_held_item_can_continue(e))
            actor_release_held_item_flagged(e);
        else
            item_enter_state(e->held, 4, e->player);
        actor_return_to_neutral(e);
        return;
    }
    if (actor_landing_check(e, 0, 0)) {
        if (e->mode == 2)
            actor_set_action(e, 13, 0);
    } else {
        actor_return_to_neutral(e);
        return;
    }
    actor_integrate_fall_height(e);
}

void actor_tick_airborne_item_steer(Actor_s1 *e)
{
    int landed;
    if ((e->h1068 & 0x280) || e->h34) {
        if (actor_stick_held(e)) {
            e->turn = (unsigned short)(player_camera_headings[e->player].angle +
                                       actor_stick_heading(e) - e->heading);
            if (e->turn & 0x8000)
                e->turn |= 0xffff0000;
            if (e->turn > 364 || e->turn < -364) {
                if (e->turn > 0)
                    e->turn = 364;
                else
                    e->turn = -364;
                e->heading = (unsigned short)(e->heading + (short)e->turn);
            }
        }
        anim_channels_update_playback(e);
        if (!actor_held_item_can_continue(e)) {
            e->f92 = e->ground_accel;
            actor_release_held_item_flagged(e);
            actor_return_to_neutral(e);
            return;
        }
        if (e->h34)
            e->h34--;
    } else {
        e->f92 = e->ground_accel;
        if (!actor_held_item_can_continue(e))
            actor_release_held_item_flagged(e);
        else
            item_enter_state(e->held, 4, e->player);
        actor_return_to_neutral(e);
        return;
    }
    if (!(e->velocity.y > 0.0f) && (landed = actor_landing_check(e, 0, 0))) {
        if (!actor_held_item_can_continue(e))
            actor_release_held_item_flagged(e);
        if (e->mode == 2)
            actor_set_action(e, 6, 0);
        else {
            actor_set_animation_pair(e, -1, 3, 30, -1, 3, 30);
            e->b22 = 0;
        }
        return;
    }
    if (--e->w32 == 0)
        e->f92 *= 10.0f;
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, (Vector_s1 *)&e->f88);
}

void actor_dispatch_held_item_steer(Actor_s1 *e)
{
    switch (e->b22) {
    case 0:
        actor_tick_grounded_item_steer(e);
        return;
    case 1:
        actor_tick_airborne_item_steer(e);
        return;
    }
}

void actor_begin_held_item_flurry(Actor_s1 *e)
{
    if (e->f380 > 0.0f) {
        if (e->b14102 == 1) {
            int s = e->b14163;
            if ((s == -1 && e->h14360 == 537) || (e->variant == 10 && s == -1 && e->h14360 == 4)) {
                anim_channel_start_animation(e, 1, -1, 3, 153);
                e->b14151 = 4;
                e->f14244 = 0.0f;
                e->b14125 = 0;
                e->w30 = 0;
                e->b22 = 2;
                goto done;
            }
        }
        actor_set_animation_pair(e, -1, 3, 92, -1, 3, 92);
        item_apply_owner_model_timing(e, e->held);
        actor_select_target_from_hold_pose(e, 3);
        e->w30 = 0;
        e->b22 = 0;
    } else {
        actor_set_animation_pair(e, -1, 3, 94, -1, 3, 94);
        item_apply_owner_model_timing(e, e->held);
        actor_select_target_from_hold_pose(e, 3);
        e->w30 = 0;
        e->b22 = 1;
    }
done:
    e->w32 = 0;
    e->h34 = 20;
}

void actor_tick_grounded_item_flurry(Actor_s1 *e)
{

    if (anim_channels_update_playback(e)) {
        if (e->item == 13)
            player_sfx_play(e->player, 70);
        if (!actor_held_item_can_continue(e))
            actor_release_held_item_flagged(e);
        else
            item_enter_state(e->held, 4, e->player);
        actor_return_to_neutral(e);
        return;
    }
    if (!(e->models[0]->height < 10.0f) && !e->w30 && !e->w32) {
        e->w32++;
        item_enter_state_seven(e->held, e->player, 0);
        item_apply_pickup_timing(e, e->held);
        e->w30++;
    }
    if (actor_held_item_can_continue(e)) {
        if (e->w30 < 5) {
            if ((e->w30 == 1 && !(e->models[0]->height < 24.0f)) ||
                (e->w30 >= 2 && !(e->models[0]->height < 13.0f))) {
                if (actor_choose_masked_action_branch(e, 640)) {
                    actor_set_animation_pair(e, -1, 3, 93, -1, 3, 93);
                    item_apply_pickup_timing(e, e->held);
                    item_enter_state_seven(e->held, e->player, 0);
                    e->w30++;
                }
            }
        }
    }
}

void actor_tick_airborne_item_flurry(Actor_s1 *e)
{
    if (anim_channels_update_playback(e)) {
        if (e->item == 13)
            player_sfx_play(e->player, 70);
        if (!actor_held_item_can_continue(e))
            actor_release_held_item_flagged(e);
        else
            item_enter_state(e->held, 4, e->player);
        e->velocity.y = 0.0f;
        actor_return_to_neutral(e);
        return;
    }
    if (!(e->models[0]->height < 10.0f) && !e->w30 && !e->w32) {
        e->w32++;
        item_enter_state_seven(e->held, e->player, 0);
        item_apply_pickup_timing(e, e->held);
        e->w30++;
    }
    if (actor_held_item_can_continue(e) && e->w30 < 5 && e->b14116 < 3) {
        int n = e->w30;
        if ((n == 1 && !(e->models[0]->height < 28.0f)) ||
            (n >= 2 && !(e->models[0]->height < 13.0f))) {
            if (actor_choose_masked_action_branch(e, 640)) {
                actor_set_animation_pair(e, -1, 3, 95, -1, 3, 95);
                item_apply_pickup_timing(e, e->held);
                item_enter_state_seven(e->held, e->player, 0);
                e->b14116++;
                e->w30++;
            }
        }
    }
}

void actor_tick_steered_item_flurry(Actor_s1 *e)
{
    int delta, landed;
    anim_channels_update_playback(e);
    if (e->models[1]->landed) {
        if (e->item == 13)
            player_sfx_play(e->player, 70);
        if (!actor_held_item_can_continue(e))
            actor_release_held_item_flagged(e);
        else
            item_enter_state(e->held, 4, e->player);
        actor_set_action(e, 1, 1);
        return;
    }
    if (!(e->models[1]->height < 10.0f) && !e->w30 && !e->w32) {
        e->w32++;
        item_enter_state_seven(e->held, e->player, 1);
        e->w30++;
    }
    if (actor_held_item_can_continue(e)) {
        if (e->w30 < 5) {
            if ((e->w30 == 1 && !(e->models[1]->height < 24.0f)) ||
                (e->w30 >= 2 && !(e->models[1]->height < 13.0f))) {
                if (actor_choose_masked_action_branch(e, 640)) {
                    anim_channel_start_animation(e, 1, -1, 3, 154);
                    item_enter_state_seven(e->held, e->player, 1);
                    e->w30++;
                }
            }
        }
    }
    if (actor_stick_held(e)) {
        e->turn =
            (unsigned short)(player_camera_headings[e->player].angle + actor_stick_heading(e));
        delta = (unsigned short)((short)e->turn - e->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (delta <= -3640)
            e->heading -= 3640;
        else if (delta >= 3640)
            e->heading += 3640;
        else
            e->heading += delta / 2;
    } else if (e->models[1]->height > 24.0f) {
        if (e->item == 13)
            player_sfx_play(e->player, 70);
        actor_apply_run_table_velocity(e);
        actor_set_action(e, 2, 0);
        return;
    }
    if ((landed = actor_landing_check(e, 1, 0)) != 0) {
        if (landed == 2) {
            actor_set_action(e, 13, 0);
            return;
        }
    } else {
        actor_set_action(e, 5, 7);
        return;
    }
    {
        actor_snap_floor_height_ahead(e);
        actor_apply_run_table_velocity(e);
        actor_grab_hand_point_cue_tick(e);
        vector3_add_in_place(&e->position, &e->velocity);
        actor_rise_step(e);
    }
}

void actor_dispatch_held_item_flurry(Actor_s1 *e)
{
    switch (e->b22) {
    case 0:
        actor_tick_grounded_item_flurry(e);
        return;
    case 1:
        actor_tick_airborne_item_flurry(e);
        return;
    case 2:
        actor_tick_steered_item_flurry(e);
        return;
    }
}
/* ---- section 2: actor_item_swing_states.c ---- */
typedef Vec3 Vec3_s2;
typedef ModelBlend Model_s2;
typedef struct Actor_s2 {
    signed char tag, player, kind;
    char pad3[19];
    signed char phase, step;
    char pad18[4];
    short w28, w30, w32, w34;
    char pad24[4];
    Vec3_s2 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s2 velocity, acceleration;
    char pad64[180];
    Model_s2 *models[2];
    char pad120[0x131 - 0x120];
    signed char hit;
    char pad132[0x135 - 0x132];
    signed char b135;
    char pad136[0x160 - 0x136];
    float power;
    char pad164[0x17c - 0x164];
    float charge;
    char pad180[0x371d - 0x180];
    signed char b371d;
    char pad371e[0x3721 - 0x371e];
    unsigned char grab_kind;
    char pad3722[0x3731 - 0x3722];
    signed char grounded;
    char pad3732[0x376c - 0x3732];
    void *held;
    char pad3770[0x378c - 0x3770];
    float lift;
    char pad3790[0x37a0 - 0x3790];
    float fall_accel;
    char pad37a4[0x380c - 0x37a4];
    Vec3_s2 target;
} Actor_s2;

void actor_item_swing_begin(Actor_s2 *p)
{
    if (p->charge > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 3, -1, 3, 3);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->held, p->player, 0);
        p->w34 = 0;
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 7, -1, 3, 7);
        actor_select_target_from_hold_pose(p, 6);
        p->w30 = 13;
        item_enter_state_seven(p->held, p->player, 1);
        p->phase = 1;
        p->step = 0;
    }
    if (p->grab_kind == 23) {
        p->power += 30.0f;
        if (p->power > 1000.0f)
            p->power = 1000.0f;
    }
}

void actor_item_swing_tick(p) Actor_s2 *p;
{
    Vec3_s2 v;
    if (anim_channels_update_playback(p)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    if (p->grab_kind == 207 && !(p->models[0]->frame < 14.0f) && !p->w34) {
        v.x = p->position.x + 160.0f * math_sin_angle16(p->heading);
        v.y = p->position.y + 90.0f * p->lift;
        v.z = p->position.z + 160.0f * math_cos_angle16(p->heading);
        actor_part_shrink_blink_spawn(p, &v);
        p->w34++;
    }
}

void actor_item_pitched_launch_tick(Actor_s2 *p)
{
    float dy, distance;
    anim_channels_update_playback(p);
    if (--p->w30 == 0) {
        dy = p->position.y - p->target.y + -50.0f;
        if (!p->grounded || dy > 0.0f) {
            distance =
                math_signed_sqrt((p->position.x - p->target.x) * (p->position.x - p->target.x) +
                                 (p->position.z - p->target.z) * (p->position.z - p->target.z));
            if (distance == 0.0f)
                distance = 1e-5f;
            p->pitch = math_atan_angle16(dy / distance);
            if (p->pitch < 0x2000)
                p->pitch = 0x2000;
            if (p->pitch > 0x31c7)
                p->pitch = 0x31c7;
            p->velocity.y = -(math_sin_angle16(p->pitch) * 24.7f);
            p->velocity.x = math_sin_angle16(p->heading) * math_cos_angle16(p->pitch) * 24.7f;
            p->velocity.z = math_cos_angle16(p->heading) * math_cos_angle16(p->pitch) * 24.7f;
            p->acceleration.z = 0.0f;
            p->acceleration.y = 0.0f;
            p->acceleration.x = 0.0f;
            p->pitch -= 0x1555;
        } else {
            p->velocity.y = -17.5f;
            p->acceleration.y = 0.0f;
            p->velocity.x = math_sin_angle16(p->heading) * 17.5f;
            p->velocity.z = math_cos_angle16(p->heading) * 17.5f;
        }
        p->w34 = 180;
        p->step++;
    }
}

void actor_item_pitched_fall_tick(Actor_s2 *p)
{
    anim_channels_update_playback(p);
    if (--p->w34 == 0 || (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0))) {
        if (p->b371d == 2)
            actor_set_action(p, 13, 0);
        else {
            if (!actor_held_item_can_continue(p))
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->held, 4, p->player);
            actor_set_action(p, 6, 0);
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
}

void actor_item_pitched_step_dispatch(p) Actor_s2 *p;
{
    switch (p->step) {
    case 0:
        actor_item_pitched_launch_tick(p);
        break;
    case 1:
        actor_item_pitched_fall_tick(p);
        break;
    }
}

void actor_item_swing_phase_dispatch(Actor_s2 *p)
{
    switch (p->phase) {
    case 0:
        actor_item_swing_tick(p);
        break;
    case 1:
        actor_item_pitched_step_dispatch(p);
        break;
    }
}

void actor_item_strike_begin(Actor_s2 *p)
{
    if (p->charge > 0.0f) {
        if (p->grab_kind != 32)
            actor_set_animation_pair(p, -1, 3, 41, -1, 3, 41);
        else
            actor_set_animation_pair(p, -1, 3, 209, -1, 3, 209);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->w28 = 20;
        item_enter_state_seven(p->held, p->player, 0);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 42, -1, 3, 42);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->w28 = 20;
        item_enter_state_seven(p->held, p->player, 1);
        p->phase = 1;
    }
    p->w34 = 0;
    p->w32 = 0;
}

void actor_item_strike_impact_tick(Actor_s2 *p)
{
    Vec3_s2 position;
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 19.0f) && !p->w34) {
        p->w34++;
        position.x = p->position.x + 200.0f * math_sin_angle16(p->heading);
        position.z = p->position.z + 200.0f * math_cos_angle16(p->heading);
        position.y = p->position.y;
        if (p->b135 == 2)
            effect_spawn_at_position(1, &position);
        else {
            smoke_puff_spawn_player_ring(p->player, &position);
            effect_spawn_pop_shrink(&position, (unsigned short)(p->heading + 0x8000));
        }
        if (p->grab_kind == 29) {
            particle_effect_spawn_by_kind(p, &position, 0);
            player_sfx_play(p->player, 82);
        }
        if (p->grab_kind == 30)
            effect_spawn_item_strike_fragments(p, &position, 0);
        p->w34++;
    }
    if (p->grab_kind == 31 && !(p->models[0]->frame < 22.0f) && !p->w32) {
        if (!p->hit) {
            position.x = p->position.x + 200.0f * math_sin_angle16(p->heading);
            position.z = p->position.z + 200.0f * math_cos_angle16(p->heading);
            position.y = p->position.y;
            item_toss_spawn_reward_table(p, 38, &position);
        }
        p->w32++;
    }
}

void actor_item_strike_leap_tick(Actor_s2 *p)
{
    Vec3_s2 position;
    switch (p->step) {
    case 0:
        if (anim_channels_update_playback(p)) {
            if (!actor_held_item_can_continue(p))
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->held, 4, p->player);
            p->velocity.y = 0.0f;
            actor_return_to_neutral(p);
            return;
        }
        if (!(p->models[0]->frame < 20.0f) && !p->w34) {
            if (p->grab_kind == 29 && p->hit != 0) {
                player_sfx_play(p->player, 82);
                position.x = p->position.x + 200.0f * math_sin_angle16(p->heading);
                position.z = p->position.z + 200.0f * math_cos_angle16(p->heading);
                position.y = p->position.y;
                particle_effect_spawn_by_kind(p, &position, 0);
            }
            p->w34++;
        }
        if (!(p->models[0]->frame < 35.0f)) {
            p->velocity.y = 0.0f;
            p->acceleration.y = p->fall_accel;
            p->step++;
        }
        break;
    case 1:
        anim_channels_update_playback(p);
        if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            if (!actor_held_item_can_continue(p))
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->held, 4, p->player);
            actor_set_action(p, 6, 0);
            return;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    }
}

void actor_item_strike_phase_dispatch(Actor_s2 *p)
{
    switch (p->phase) {
    case 0:
        actor_item_strike_impact_tick(p);
        break;
    case 1:
        actor_item_strike_leap_tick(p);
        break;
    }
}

void actor_item_set_down_begin(Actor_s2 *p)
{
    if (p->charge > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 12, -1, 3, 12);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 13, -1, 3, 13);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 1;
    }
    p->w34 = 0;
}

void actor_item_set_down_tick(p) Actor_s2 *p;
{
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 10.0f) && !p->w34) {
        p->w34++;
        if (!p->grounded)
            item_enter_state_eight(p->held, p->player, 0);
        else
            item_enter_state_eight(p->held, p->player, 1);
        item_apply_pickup_timing(p, p->held);
    }
}

void actor_item_set_down_air_tick(p) Actor_s2 *p;
{
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        p->velocity.y = 0.0f;
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 10.0f) && !p->w34) {
        p->w34++;
        if (!p->grounded)
            item_enter_state_eight(p->held, p->player, 0);
        else
            item_enter_state_eight(p->held, p->player, 1);
        item_apply_pickup_timing(p, p->held);
    }
}

void actor_item_set_down_phase_dispatch(p) Actor_s2 *p;
{
    switch (p->phase) {
    case 0:
        actor_item_set_down_tick(p);
        break;
    case 1:
        actor_item_set_down_air_tick(p);
        break;
    }
}
/* ---- section 3: player_held_item_throw.c ---- */
typedef Vec3 Vec3_s3;
typedef struct Actor_s3 {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[6];
    short w30, w32, w34;
    char pad24[4];
    Vec3_s3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s3 velocity, acceleration;
    char pad64[205];
    signed char hit;
    char pad132[0x17c - 0x132];
    float charge;
    char pad180[0x376c - 0x180];
    void *held;
    char pad3770[0x3790 - 0x3770];
    float drop;
    char pad3794[0x380c - 0x3794];
    Vec3_s3 target;
} Actor_s3;

void player_start_held_item_throw(Actor_s3 *p)
{
    if (p->charge > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 55, -1, 3, 55);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->held, p->player, 0);
        p->w30 = 13;
        p->hit = 0;
        p->phase = 0;
        p->b23 = 0;
    } else {
        Vec3_s3 v;
        float length;
        actor_set_animation_pair(p, -1, 3, 57, -1, 3, 57);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->held, p->player, 1);
        p->w30 = 13;
        p->phase = 1;
        p->b23 = 0;
        v = p->target;
        v.x -= p->position.x;
        v.y -= p->position.y;
        v.z -= p->position.z;
        length = vector3_length(&v);
        if (length < 200.0f)
            length = 200.0f;
        if (length == 0.0f)
            length = 0.0001f;
        p->drop = (p->position.y - p->target.y) + -50.0f;
        p->pitch = math_atan_angle16(p->drop / length);
    }
    p->w34 = 0;
}
/* ---- section 4: actor_hold_recovery_states.c ---- */
/* Hold recovery: two three-phase actor states. Each waits for its motion to finish (playing the cue once
   the motion passes its frame), counts down a recovery timer with an optional extra wait, then either
   resumes on the spot or drops with gravity until it lands, and finally ends the hold. */
typedef Vec3 Vec3_s4;
typedef ModelBlend Motion_s4;
typedef struct Actor_s4 {
    char pad00;
    signed char player; /* 0x01 */
    char pad02[0x16 - 0x02];
    signed char state; /* 0x16 */
    signed char phase; /* 0x17 */
    char pad18[0x1e - 0x18];
    short timer; /* 0x1e */
    short wait; /* 0x20 */
    short cued; /* 0x22 */
    char pad24[0x28 - 0x24];
    Vec3_s4 position; /* 0x28 */
    int flags; /* 0x34 */
    char pad38[0x4c - 0x38];
    Vec3_s4 velocity; /* 0x4c */
    Vec3_s4 acceleration; /* 0x58 */
    char pad64[0x118 - 0x64];
    Motion_s4 *motion; /* 0x118 */
    char pad11c[0x131 - 0x11c];
    signed char extended; /* 0x131 */
    char pad132[0x3721 - 0x132];
    unsigned char guard; /* 0x3721 */
    char pad3722[0x376c - 0x3722];
    int effect; /* 0x376c */
    char pad3770[0x37a0 - 0x3770];
    float gravity; /* 0x37a0 */
} Actor_s4;

void actor_hold_recover_wait_motion(Actor_s4 *a)
{
    if (anim_channels_update_playback(a)) {
        a->timer = 15;
        a->wait = 0;
        a->cued = 0;
        a->phase++;
        return;
    }
    if (a->motion->frame < 9.0f)
        return;
    if (a->cued == 0) {
        player_sfx_play(a->player, 113);
        a->cued++;
    }
}

void actor_hold_recover_countdown(Actor_s4 *a)
{
    if ((--a->timer) > 0)
        return;
    if (a->guard != 14 && !a->cued) {
        if (a->extended)
            a->wait = 22;
        else
            a->wait = 0;
        a->cued++;
    }
    if ((a->wait == 0) || (a->guard == 14)) {
        actor_set_animation_pair(a, -1, 3, 56, -1, 3, 56);
        a->phase++;
    } else {
        a->wait--;
    }
}

void actor_hold_recover_finish(Actor_s4 *a)
{
    if (!anim_channels_update_playback(a))
        return;
    if (actor_held_item_can_continue(a) == 0)
        actor_release_held_item_flagged(a);
    else
        item_enter_state((void *)a->effect, 4, a->player);
    actor_return_to_neutral(a);
}

void actor_hold_recover_phases(Actor_s4 *a)
{
    switch (a->phase) {
    case 0:
        actor_hold_recover_wait_motion(a);
        break;
    case 1:
        actor_hold_recover_countdown(a);
        break;
    case 2:
        actor_hold_recover_finish(a);
        break;
    }
}

void actor_hold_drop_wait_motion(Actor_s4 *a)
{
    if (anim_channels_update_playback(a)) {
        a->timer = 6;
        a->wait = 0;
        a->cued = 0;
        a->phase++;
        return;
    }
    if (a->motion->frame < 18.0f)
        return;
    if (!a->cued) {
        a->cued++;
        player_sfx_play(a->player, 113);
    }
}

void actor_hold_drop_countdown(Actor_s4 *a)
{
    if ((--a->timer) > 0)
        return;
    if (a->guard != 14 && !a->cued) {
        if (a->extended)
            a->wait = 22;
        else
            a->wait = 0;
        a->cued++;
    }
    if ((a->wait == 0) || (a->guard == 14)) {
        actor_set_animation_pair(a, -1, 3, 58, -1, 3, 58);
        a->flags = 0;
        a->acceleration.z = 0.0f;
        a->acceleration.x = 0.0f;
        a->velocity.z = 0.0f;
        a->velocity.x = 0.0f;
        a->velocity.y = 0.0f;
        a->acceleration.y = a->gravity;
        a->phase++;
    } else {
        a->wait--;
    }
}

void actor_hold_drop_fall_land(Actor_s4 *a)
{
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (a->velocity.y > 0.0f)
        return;
    if (!actor_landing_check(a, 0, 0))
        return;
    if (actor_held_item_can_continue(a) == 0)
        actor_release_held_item_flagged(a);
    else
        item_enter_state((void *)a->effect, 4, a->player);
    actor_return_to_neutral(a);
}

void actor_hold_drop_phases(Actor_s4 *a)
{
    switch (a->phase) {
    case 0:
        actor_hold_drop_wait_motion(a);
        break;
    case 1:
        actor_hold_drop_countdown(a);
        break;
    case 2:
        actor_hold_drop_fall_land(a);
        break;
    }
}

void actor_hold_recovery_dispatch(Actor_s4 *a)
{
    switch (a->state) {
    case 0:
        actor_hold_recover_phases(a);
        break;
    case 1:
        actor_hold_drop_phases(a);
        break;
    }
}
/* ---- section 5: actor_form_landing_setup.c ---- */
typedef struct Actor_s5 {
    char pad00[22];
    signed char landing_mode;
    signed char landing_phase;
    char pad18[6];
    short elapsed;
    short interval;
    short landing_timer;
    char pad24[40];
    float accel_x;
    float speed_y;
    float accel_y;
    float speed_z;
    float speed_x;
    float accel_z;
    char pad64[280];
    float form;
    char pad180[0x376c - 0x180];
    void *attachment;
    char pad3770[48];
    float landing_speed;
    char pad37a4[48];
    float stored_speed;
} Actor_s5;

void actor_prepare_form_landing(Actor_s5 *actor)
{
    if (actor->form > 0.0f) {
        actor_set_animation_pair(actor, -1, 3, 79, -1, 3, 79);
        item_apply_owner_model_timing(actor, actor->attachment);
        actor_select_target_from_hold_pose(actor, 3);
        actor->elapsed = 0;
        actor->interval = 30;
        actor->landing_mode = 0;
        actor->landing_phase = 0;
        actor->landing_timer = 0;
        return;
    } else {
        actor_set_animation_pair(actor, -1, 3, 81, -1, 3, 81);
        item_apply_owner_model_timing(actor, actor->attachment);
        actor_select_target_from_hold_pose(actor, 3);
        actor->elapsed = 0;
        actor->interval = 30;
        actor->accel_x = actor->accel_y = actor->speed_z = actor->accel_z = 0.0f;
        actor->speed_y /= 8.0f;
        actor->stored_speed = actor->speed_x;
        if (!(actor->speed_x < 0.0f))
            actor->speed_x = actor->landing_speed;
        actor->speed_x /= 16.0f;
        actor->landing_mode = 1;
        actor->landing_phase = 0;
        actor->landing_timer = 0;
    }
}
/* ---- section 6: actor_guarded_owner_states.c ---- */
/* Actor_s6 guarded-throw states run by dispatcher 0c0882ac. */
typedef ModelBlend Model_s6;
typedef struct Owner_s6 Owner_s6;
typedef struct Actor_s6 {
    char tag;
    signed char player;
    char pad2[20];
    signed char phase;
    signed char step;
    char pad18[8];
    short wait, count;
    char pad24[4];
    Vec3 position;
    char pad34[4];
    int heading;
    char pad3c[16];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model_s6 *models[2];
    char pad120[0x42c - 0x120];
    unsigned short flags;
    char pad42e[0x371a - 0x42e];
    signed char guard;
    char pad371b[2];
    signed char mode;
    char pad371e[0x376c - 0x371e];
    Owner_s6 *owner;
    char pad3770[0x37b8 - 0x3770];
    float charge;
    char pad37bc[0x37d4 - 0x37bc];
    float gravity;
    char pad37d8[0x3850 - 0x37d8];
    int turn;
} Actor_s6;
typedef CameraHeading Slot_s6;
#define player_camera_headings ((Slot_s6 *)player_camera_headings)

void actor_owner_notify_at_frame20(Actor_s6 *p)
{
    anim_channels_update_playback(p);
    if (!(p->models[0]->frame < 20.0f) && !p->count) {
        p->count++;
        item_enter_state_seven(p->owner, p->player, 0);
        p->step++;
    }
}

void actor_guarded_owner_state4_tick(Actor_s6 *p)
{
    anim_channels_update_playback(p);
    if (!p->wait) {
        signed char guard = p->guard;
        if (!guard || guard && p->charge) {
            if (!(p->flags & 0x280)) {
                actor_set_animation_pair(p, -1, 3, 80, -1, 3, 80);
                item_enter_state(p->owner, 4, p->player);
                p->step++;
            }
        }
    } else
        p->wait--;
    if (actor_landing_check(p, 0, 0)) {
        if (p->mode == 2)
            actor_set_action(p, 13, 0);
    } else {
        actor_return_to_neutral(p);
        return;
    }
    actor_integrate_fall_height(p);
}

void actor_finish_on_anim_done(Actor_s6 *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_guarded_owner_dispatch(Actor_s6 *p)
{
    if (!actor_held_item_can_continue(p)) {
        actor_release_held_item_flagged(p);
        actor_return_to_neutral(p);
        return;
    }
    if (p->step == 1 && actor_stick_held(p)) {
        p->turn = (unsigned short)(player_camera_headings[p->player].angle +
                                   actor_stick_heading(p) - p->heading);
        if (p->turn & 0x8000)
            p->turn |= 0xffff0000;
        if (p->turn > 364 || p->turn < -364) {
            if (p->turn > 0)
                p->turn = 364;
            else
                p->turn = -364;
            p->heading = (unsigned short)(p->heading + (short)p->turn);
        }
    }
    switch (p->step) {
    case 0:
        actor_owner_notify_at_frame20(p);
        break;
    case 1:
        actor_guarded_owner_state4_tick(p);
        break;
    case 2:
        actor_finish_on_anim_done(p);
        break;
    }
}

void actor_owner_notify_at_frame16(Actor_s6 *p)
{
    anim_channels_update_playback(p);
    if (!(p->models[0]->frame < 16.0f) && !p->count) {
        p->count++;
        item_enter_state_seven(p->owner, p->player, 0);
        p->step++;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_guarded_owner_air_tick(Actor_s6 *p)
{
    anim_channels_update_playback(p);
    if (!p->wait) {
        signed char guard = p->guard;
        if (!guard || guard && p->charge) {
            if (!(p->flags & 0x280)) {
                actor_set_animation_pair(p, -1, 3, 82, -1, 3, 82);
                item_enter_state(p->owner, 4, p->player);
                p->acceleration.y = p->gravity;
                p->step++;
            }
        }
    } else
        p->wait--;
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        if (p->mode == 2) {
            actor_set_action(p, 13, 0);
            return;
        } else {
            actor_set_animation_pair(p, -1, 3, 79, -1, 3, 79);
            p->wait = 30;
            p->count = 0;
            p->phase = 0;
            p->step = 0;
            return;
        }
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_guarded_owner_air_finish(Actor_s6 *p)
{
    if ((unsigned char)anim_channels_update_playback(p) ||
        !(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_return_to_neutral(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_guarded_owner_air_dispatch(Actor_s6 *p)
{
    if (!actor_held_item_can_continue(p)) {
        actor_release_held_item_flagged(p);
        p->acceleration.y = p->gravity;
        actor_return_to_neutral(p);
        return;
    }
    if (p->step == 1 && actor_stick_held(p)) {
        p->turn = (unsigned short)(player_camera_headings[p->player].angle +
                                   actor_stick_heading(p) - p->heading);
        if (p->turn & 0x8000)
            p->turn |= 0xffff0000;
        if (p->turn > 364 || p->turn < -364) {
            if (p->turn > 0)
                p->turn = 364;
            else
                p->turn = -364;
            p->heading = (unsigned short)(p->heading + (short)p->turn);
        }
    }
    switch (p->step) {
    case 0:
        actor_owner_notify_at_frame16(p);
        break;
    case 1:
        actor_guarded_owner_air_tick(p);
        break;
    case 2:
        actor_guarded_owner_air_finish(p);
        break;
    }
}

void actor_guarded_owner_phase_dispatch(Actor_s6 *p)
{
    switch (p->phase) {
    case 0:
        actor_guarded_owner_dispatch(p);
        break;
    case 1:
        actor_guarded_owner_air_dispatch(p);
        break;
    }
}
#undef player_camera_headings
/* ---- section 7: actor_item_lob_states.c ---- */
typedef Vec3 Vec3_s7;
typedef ModelBlend Model_s7;
typedef struct Actor_s7 {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[6];
    short w30, w32, w34;
    char pad24[4];
    Vec3_s7 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s7 velocity, acceleration;
    char pad64[180];
    Model_s7 *models[2];
    char pad120[0x17c - 0x120];
    float charge;
    char pad180[0x3721 - 0x180];
    unsigned char grab_kind;
    char pad3722[0x376c - 0x3722];
    void *held;
    char pad3770[0x37a0 - 0x3770];
    float fall_gravity;
} Actor_s7;

void actor_item_lob_begin(Actor_s7 *p)
{
    if (p->charge > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 121, -1, 3, 121);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 122, -1, 3, 122);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 1;
        p->b23 = 0;
    }
    item_enter_state_seven(p->held, p->player, 0);
}

void actor_item_lob_ground_check(Actor_s7 *p)
{
    if (anim_channels_update_playback(p)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_return_to_neutral(p);
    }
}

void actor_item_lob_air_tick(Actor_s7 *p)
{
    switch (p->b23) {
    case 0:
        anim_channels_update_playback(p);
        if (!(p->models[0]->frame < 44.0f)) {
            if (actor_held_item_can_continue(p) == 0) {
                actor_release_held_item_flagged(p);
                p->velocity.y = 0.0f;
                actor_return_to_neutral(p);
                return;
            }
            item_enter_state(p->held, 4, p->player);
            p->velocity.y = 0.0f;
            p->acceleration.y = p->fall_gravity;
            p->b23++;
        }
        break;
    case 1:
        anim_channels_update_playback(p);
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    }
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_set_action(p, 6, 0);
    }
}

void actor_item_lob_dispatch(Actor_s7 *p)
{
    switch (p->phase) {
    case 0:
        actor_item_lob_ground_check(p);
        break;
    case 1:
        actor_item_lob_air_tick(p);
        break;
    }
}
/* ---- section 8: actor_grab_repeat_begin.c ---- */
typedef Vec3 Vec3_s8;
typedef ModelBlend Model_s8;
typedef struct Actor_s8 {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[6];
    short w30, w32, w34;
    char pad24[4];
    Vec3_s8 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s8 velocity, acceleration;
    char pad64[180];
    Model_s8 *models[2];
    char pad120[0x17c - 0x120];
    float charge;
    char pad180[0x3716 - 0x180];
    signed char form;
    char pad3717[0x3721 - 0x3717];
    unsigned char grab_kind;
    char pad3722[0x372d - 0x3722];
    signed char clear_372d;
    char pad372e[0x3747 - 0x372e];
    signed char action;
    char pad3748[0x3753 - 0x3748];
    signed char variant;
    char pad3754[0x376c - 0x3754];
    void *held;
    char pad3770[0x37a0 - 0x3770];
    float fall_gravity, blend;
    char pad37a8[0x3818 - 0x37a8];
    unsigned short anim;
} Actor_s8;

void actor_grab_repeat_begin(Actor_s8 *p)
{
    if (p->charge > 0.0f) {
        if (p->form == 1) {
            int picked = p->variant;
            if ((picked == -1 && p->anim == 0x219) ||
                (p->kind == 10 && picked == -1 && p->anim == 4)) {
                anim_channel_start_animation(p, 1, -1, 3, 153);
                p->action = 4;
                p->blend = 0.0f;
                p->clear_372d = 0;
                p->w30 = 0;
                p->w32 = 0;
                p->w34 = 20;
                p->phase = 2;
                return;
            }
        }
        actor_set_animation_pair(p, -1, 3, 149, -1, 3, 149);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->w30 = 0;
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 151, -1, 3, 151);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->w30 = 0;
        p->phase = 1;
    }
    p->w32 = 0;
    p->w34 = 20;
}
/* ---- section 9: actor_grab_repeat_hits.c ---- */
typedef Vec3 Vec3_s9;
typedef struct {
    char pad[0x84];
    signed char ended;
    char pad85[7];
    float frame;
} Model_s9;
typedef struct Object_s9 {
    char p0;
    signed char id;
    char p2[20];
    signed char phase, step;
    char p24[4];
    short timer, hits, swings, grabs;
    char p24b[0x28 - 0x24];
    Vec3_s9 position;
    int rx, heading, rz;
    Vec3_s9 scale;
    Vec3_s9 vel;
    Vec3_s9 accel;
    char p64[0x118 - 0x64];
    Model_s9 *models[2];
    char p120[0x17c - 0x120];
    float rise;
    char p180[0x371a - 0x180];
    signed char airborne;
    char p371b[0x3724 - 0x371b];
    signed char throws;
    char p3725[0x376c - 0x3725];
    struct Object_s9 *target;
    char p3770[0x37a0 - 0x3770];
    float gravity;
    char p37a4[0x37b8 - 0x37a4];
    float lift;
    char p37bc[0x3850 - 0x37bc];
    int target_heading;
} Object_s9;
typedef CameraHeading AngleEntry_s9;
#define player_camera_headings ((AngleEntry_s9 *)player_camera_headings)
void actor_grab_repeat_hits_tick(Object_s9 *p)
{
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->target, 4, p->id);
        actor_return_to_neutral(p);
        return;
    }
    if (p->models[0]->frame >= 12.0f && !p->hits && !p->swings) {
        p->swings++;
        item_enter_state_seven(p->target, p->id, 0);
        item_apply_pickup_timing(p, p->target);
        p->hits++;
    }
    if (actor_held_item_can_continue(p)) {
        if (p->hits < 5) {
            if ((p->hits == 1 && p->models[0]->frame >= 32.0f) ||
                (p->hits >= 2 && p->models[0]->frame >= 25.0f)) {
                if (actor_choose_masked_action_branch(p, 640)) {
                    actor_set_animation_pair(p, -1, 3, 150, -1, 3, 150);
                    item_apply_pickup_timing(p, p->target);
                    item_enter_state_seven(p->target, p->id, 0);
                    p->hits++;
                }
            }
        }
    }
}

void actor_grab_repeat_throw_tick(Object_s9 *p)
{
    signed char air;
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->target, 4, p->id);
        p->vel.y = 0.0f;
        actor_return_to_neutral(p);
        return;
    }
    if (p->models[0]->frame >= 10.0f && !p->hits && !p->swings) {
        p->swings++;
        item_enter_state_seven(p->target, p->id, 0);
        item_apply_pickup_timing(p, p->target);
        p->hits++;
    }
    if (actor_held_item_can_continue(p)) {
        air = p->airborne;
        if ((!air || (air && p->lift)) && p->hits < 5 && p->throws < 3) {
            if ((p->hits == 1 && p->models[0]->frame >= 32.0f) ||
                (p->hits >= 2 && p->models[0]->frame >= 25.0f)) {
                if (actor_choose_masked_action_branch(p, 640)) {
                    actor_set_animation_pair(p, -1, 3, 152, -1, 3, 152);
                    item_enter_state_seven(p->target, p->id, 0);
                    item_apply_pickup_timing(p, p->target);
                    p->throws++;
                    p->hits++;
                }
            }
        }
    }
}

/* Third grab phase: carry the grabbed target, steering the heading toward the stick angle, until the carry ends or the actor lands. */
void actor_grab_repeat_carry_tick(Object_s9 *p)
{
    int delta, landing;
    anim_channels_update_playback(p);
    if (p->models[1]->ended) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->target, 4, p->id);
        actor_set_action(p, 1, 1);
        return;
    }
    if (p->models[1]->frame >= 13.0f && !p->hits && !p->swings) {
        item_enter_state_seven(p->target, p->id, 0);
        p->hits++;
    }
    if (actor_held_item_can_continue(p)) {
        if (p->hits < 5) {
            if ((p->hits == 1 && p->models[1]->frame >= 32.0f) ||
                (p->hits >= 2 && p->models[1]->frame >= 25.0f)) {
                if (actor_choose_masked_action_branch(p, 640)) {
                    anim_channel_start_animation(p, 1, -1, 3, 154);
                    item_enter_state_seven(p->target, p->id, 0);
                    p->hits++;
                }
            }
        }
    }
    if (actor_stick_held(p)) {
        p->target_heading =
            (unsigned short)(player_camera_headings[p->id].angle + actor_stick_heading(p));
        delta = (unsigned short)(*(short *)&p->target_heading - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (delta <= -3640)
            p->heading -= 3640;
        else if (delta >= 3640)
            p->heading += 3640;
        else
            p->heading += delta / 2;
    } else if (p->models[1]->frame > 32.0f) {
        actor_apply_run_table_velocity(p);
        actor_set_action(p, 2, 0);
        return;
    }
    if ((landing = actor_landing_check(p, 1, 0))) {
        if (landing == 2) {
            actor_set_action(p, 13, 0);
            return;
        }
    } else {
        actor_set_action(p, 5, 7);
        return;
    }
    actor_snap_floor_height_ahead(p);
    actor_apply_run_table_velocity(p);
    actor_grab_hand_point_cue_tick(p);
    vector3_add_in_place(&p->position, &p->vel);
    actor_rise_step(p);
}

/* Dispatches the three repeat-grab phases. */
void actor_grab_repeat_dispatch(Object_s9 *p)
{
    switch (p->phase) {
    case 0:
        actor_grab_repeat_hits_tick(p);
        break;
    case 1:
        actor_grab_repeat_throw_tick(p);
        break;
    case 2:
        actor_grab_repeat_carry_tick(p);
        break;
    }
}

/* Starts the pull grab: grounded (rise > 0) or airborne animation, attaches the target. */
void actor_grab_pull_start(Object_s9 *p)
{
    if (p->rise > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 172, -1, 3, 172);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 173, -1, 3, 173);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 1;
        p->step = 0;
    }
    p->grabs = 0;
}

/* Pull grab, grounded: one hit at frame 20, finish when the animation ends. */
void actor_grab_pull_hit_tick(Object_s9 *p)
{
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->target, 4, p->id);
        actor_return_to_neutral(p);
        return;
    }
    if (p->models[0]->frame >= 20.0f && !p->grabs) {
        p->grabs++;
        item_enter_state_seven(p->target, p->id, 0);
        item_apply_pickup_timing(p, p->target);
    }
    anim_apply_root_motion_delta(p);
}

/* Pull grab, airborne: one hit at frame 19, finish when the animation ends. */
void actor_grab_pull_late_hit_tick(Object_s9 *p)
{
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->target, 4, p->id);
        actor_return_to_neutral(p);
        return;
    }
    if (p->models[0]->frame >= 19.0f && !p->grabs) {
        p->grabs++;
        item_enter_state_seven(p->target, p->id, 0);
        item_apply_pickup_timing(p, p->target);
    }
    anim_apply_root_motion_delta(p);
}

/* Dispatches the two pull-grab phases. */
void actor_grab_pull_dispatch(Object_s9 *p)
{
    switch (p->phase) {
    case 0:
        actor_grab_pull_hit_tick(p);
        break;
    case 1:
        actor_grab_pull_late_hit_tick(p);
        break;
    }
}

/* Starts the hold grab with a 50-frame timer. */
void actor_grab_hold_start(Object_s9 *p)
{
    if (p->rise > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 174, -1, 3, 174);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        p->timer = 50;
        p->phase = 0;
        p->step = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 175, -1, 3, 175);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        p->timer = 50;
        p->phase = 1;
        p->step = 0;
    }
    p->grabs = 0;
}

/* Hold grab on the ground: one hit at frame 18, then the release animation after the timer. */
void actor_grab_hold_hit_tick(Object_s9 *p)
{
    switch (p->step) {
    case 0:
        anim_channels_update_playback(p);
        if (p->models[0]->frame >= 18.0f && !p->grabs) {
            p->grabs++;
            item_enter_state_seven(p->target, p->id, 0);
            item_apply_pickup_timing(p, p->target);
        }
        anim_apply_root_motion_delta(p);
        if (--p->timer <= 0) {
            actor_set_animation_pair(p, -1, 3, 233, -1, 3, 233);
            p->step++;
        }
        break;
    case 1:
        if (anim_channels_update_playback(p)) {
            if (!actor_held_item_can_continue(p))
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->target, 4, p->id);
            actor_return_to_neutral(p);
        }
        break;
    }
}

/* Hold grab with a leap: as above, then falls under the stored gravity until landing. */
void actor_grab_hold_leap_tick(Object_s9 *p)
{
    switch (p->step) {
    case 0:
        anim_channels_update_playback(p);
        if (p->models[0]->frame >= 18.0f && !p->grabs) {
            p->grabs++;
            item_enter_state_seven(p->target, p->id, 0);
            item_apply_pickup_timing(p, p->target);
        }
        anim_apply_root_motion_delta(p);
        if (--p->timer <= 0) {
            actor_set_animation_pair(p, -1, 3, 234, -1, 3, 234);
            p->vel.y = 0.0f;
            p->accel.y = p->gravity;
            p->step++;
        }
        break;
    case 1:
        if (anim_channels_update_playback(p)) {
            if (!actor_held_item_can_continue(p))
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->target, 4, p->id);
            actor_return_to_neutral(p);
            return;
        }
        if (!(p->vel.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            if (!actor_held_item_can_continue(p))
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->target, 4, p->id);
            actor_set_action(p, 6, 0);
            return;
        }
        vector3_add_in_place(&p->position, &p->vel);
        vector3_add_in_place(&p->vel, &p->accel);
        break;
    }
}

/* Dispatches the two hold-grab phases. */
void actor_grab_hold_dispatch(Object_s9 *p)
{
    switch (p->phase) {
    case 0:
        actor_grab_hold_hit_tick(p);
        break;
    case 1:
        actor_grab_hold_leap_tick(p);
        break;
    }
}

/* Starts the slam grab: animation and hit flag depend on rise > 0. */
void actor_grab_slam_start(Object_s9 *p)
{
    if (p->rise > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 207, -1, 3, 207);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->target, p->id, 0);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 208, -1, 3, 208);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->target, p->id, 1);
        p->phase = 1;
    }
}

/* Slam grab: finish when the animation ends, otherwise advance it. */
void actor_grab_slam_tick(Object_s9 *p)
{
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->target, 4, p->id);
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_grab_slam_land_tick(Object_s9 *p)
{
    if (anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->target, 4, p->id);
        p->vel.y = 0.0f;
        actor_return_to_neutral(p);
    }
}

void actor_grab_slam_dispatch(Object_s9 *p)
{
    switch (p->phase) {
    case 0:
        actor_grab_slam_tick(p);
        break;
    case 1:
        actor_grab_slam_land_tick(p);
        break;
    }
}

void actor_grab_slam_alt_start(Object_s9 *p)
{
    if (p->rise > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 131, -1, 3, 131);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 3);
        p->phase = 0;
        p->step = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 133, -1, 3, 133);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        p->vel.y = 0.0f;
        p->accel.y = -0.08f;
        p->vel.x = p->vel.z = p->accel.x = p->accel.z = 0.0f;
        p->phase = 1;
        p->step = 0;
    }
}
#undef player_camera_headings
/* ---- section 10: actor_anim16_anim19_mode_states.c ---- */
typedef Vec3 Vec3_s10;
typedef ModelBlend Model_s10;
typedef struct Logic_s10 {
    char pad[0x420];
    short pending;
} Logic_s10;
typedef struct Actor_s10 {
    signed char tag, player, kind;
    char pad3[19];
    signed char mode, state;
    char pad24[4];
    short timer, delay;
    char pad32[2];
    short count;
    char pad36[4];
    Vec3_s10 position;
    int pitch, heading, spin;
    Vec3_s10 scale, velocity, acceleration;
    char pad100[180];
    Model_s10 *models[2];
    char pad288[0x17c - 288];
    float force;
    char pad384[0x371a - 384];
    signed char alternate;
    char pad14107[0x3721 - 0x371b];
    unsigned char item;
    char pad14114[0x3731 - 0x3722];
    signed char locked;
    char pad14130[0x376c - 0x3732];
    Logic_s10 *logic;
} Actor_s10;

void actor_anim16_hold_release_states(Actor_s10 *p)
{
    switch (p->state) {
    case 0:
        if ((unsigned char)anim_channels_update_playback(p)) {
            actor_set_animation_pair(p, -1, 3, 16, -1, 3, 16);
            p->models[0]->blend94 = p->models[0]->blend98 = 20.0f;
            p->models[1]->blend94 = p->models[1]->blend98 = 20.0f;
            p->timer = 30;
            item_enter_state_seven(p->logic, p->player, 0);
            p->state++;
        }
        break;
    case 1:
        anim_channels_update_playback(p);
        if (--p->timer <= 0) {
            actor_set_animation_pair(p, -1, 3, 132, -1, 3, 132);
            item_apply_pickup_timing(p, p->logic);
            p->state++;
        }
        break;
    case 2:
        if ((unsigned char)anim_channels_update_playback(p)) {
            if (!actor_held_item_can_continue(p))
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->logic, 4, p->player);
            actor_return_to_neutral(p);
        }
        break;
    }
}

void actor_anim134_launch_fall_states(Actor_s10 *p)
{
    switch (p->state) {
    case 0:
        if (!(unsigned char)anim_channels_update_playback(p))
            return;
        actor_set_animation_pair(p, -1, 3, 134, -1, 3, 134);
        p->models[0]->blend94 = p->models[0]->blend98 = 20.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 20.0f;
        p->timer = 30;
        p->delay = 10;
        p->state++;
        break;
    case 1:
        anim_channels_update_playback(p);
        if (--p->delay == 0)
            item_enter_state_seven(p->logic, p->player, 1);
        if (--p->timer > 0)
            return;
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->logic, 4, p->player);
        actor_set_animation_pair(p, -1, 3, 135, -1, 3, 135);
        item_apply_pickup_timing(p, p->logic);
        p->velocity.y = 0.0f;
        p->acceleration.y = -2.0f;
        p->state++;
        break;
    case 2:
        anim_channels_update_playback(p);
        if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            if (!actor_held_item_can_continue(p))
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->logic, 4, p->player);
            actor_set_action(p, 6, 0);
            return;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    }
}

void actor_anim16_134_mode_dispatch(Actor_s10 *p)
{
    switch (p->mode) {
    case 0:
        actor_anim16_hold_release_states(p);
        break;
    case 1:
        actor_anim134_launch_fall_states(p);
        break;
    }
}

void actor_anim13_14_mode_enter(Actor_s10 *p)
{
    if (p->locked == 2 || !(p->force > 0.0f)) {
        actor_set_animation_pair(p, -1, 3, 13, -1, 3, 13);
        item_apply_owner_model_timing(p, p->logic);
        actor_select_target_from_hold_pose(p, 6);
        p->mode = 1;
    } else {
        if (p->kind != 10)
            actor_set_animation_pair(p, -1, 3, 14, -1, 3, 14);
        else
            actor_set_animation_pair(p, p->player, 3, 0, p->player, 3, 0);
        item_apply_owner_model_timing(p, p->logic);
        p->mode = 0;
    }
    p->count = 0;
}

void actor_anim19_item_use_states(Actor_s10 *p)
{
    switch (p->state) {
    case 0:
        if (!(unsigned char)anim_channels_update_playback(p))
            return;
        if (p->kind != 10)
            actor_set_animation_pair(p, -1, 3, 19, -1, 3, 19);
        else if (!p->alternate)
            actor_set_animation_pair(p, p->player, 3, 1, p->player, 3, 1);
        else
            actor_set_animation_pair(p, p->player, 3, 2, p->player, 3, 2);
        p->models[0]->blend94 = p->models[0]->blend98 = 10.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 10.0f;
        player_sfx_play(p->player, 44);
        if (p->item == 64) {
            actor_start_reaction_height_offset(p);
            player_sfx_play(p->player, 43);
        } else {
            item_effect_slot_start(p, 65);
            player_sfx_play(p->player, 88);
        }
        p->state++;
        break;
    case 1:
        if ((unsigned char)anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        if (!(p->models[0]->frame < 14.0f) && !p->count) {
            p->count++;
            if (p->logic)
                p->logic->pending = 0;
            actor_release_held_item_flagged(p);
        }
        anim_apply_root_motion_delta(p);
        break;
    }
}

void actor_item_use_finish_tick(Actor_s10 *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        if (!actor_held_item_can_continue(p))
            actor_release_held_item_flagged(p);
        p->velocity.y = 0.0f;
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 10.0f) && !p->count) {
        p->count++;
        item_enter_state_eight(p->logic, p->player, !p->locked ? 0 : 1);
        item_apply_pickup_timing(p, p->logic);
    }
}

void actor_item_use_mode_dispatch(Actor_s10 *p)
{
    if (!(p->force > 0.0f)) {
        actor_item_set_down_phase_dispatch(p);
        return;
    }
    switch (p->mode) {
    case 0:
        actor_anim19_item_use_states(p);
        break;
    case 1:
        actor_item_use_finish_tick(p);
        break;
    }
}
/* ---- section 11: actor_item_hurl_states.c ---- */
typedef Vec3 Vec3_s11;
typedef ModelBlend Model_s11;
typedef struct Actor_s11 {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[6];
    short w30, w32, w34;
    char pad24[4];
    Vec3_s11 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s11 velocity, acceleration;
    char pad64[180];
    Model_s11 *models[2];
    char pad120[0x17c - 0x120];
    float charge;
    char pad180[0x3721 - 0x180];
    unsigned char grab_kind;
    char pad3722[0x376c - 0x3722];
    void *held;
    char pad3770[0x37a0 - 0x3770];
    float fall_gravity;
} Actor_s11;

void actor_item_hurl_begin(Actor_s11 *p)
{
    if (p->charge > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 182, -1, 3, 182);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->held, p->player, 0);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 183, -1, 3, 183);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->held, p->player, 0);
        p->phase = 1;
        p->b23 = 0;
    }
}

void actor_item_hurl_ground_tick(Actor_s11 *p)
{
    if (anim_channels_update_playback(p)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_item_hurl_air_tick(Actor_s11 *p)
{
    switch (p->b23) {
    case 0:
        anim_channels_update_playback(p);
        if (!(p->models[0]->frame < 37.0f)) {
            if (actor_held_item_can_continue(p) == 0) {
                actor_release_held_item_flagged(p);
                p->velocity.y = 0.0f;
                actor_return_to_neutral(p);
                return;
            }
            item_enter_state(p->held, 4, p->player);
            p->velocity.y = -0.0f;
            p->acceleration.y = p->fall_gravity;
            p->b23++;
        }
        break;
    case 1:
        anim_channels_update_playback(p);
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    }
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_set_action(p, 6, 0);
    }
}

void actor_item_hurl_dispatch(Actor_s11 *p)
{
    switch (p->phase) {
    case 0:
        actor_item_hurl_ground_tick(p);
        break;
    case 1:
        actor_item_hurl_air_tick(p);
        break;
    }
}
/* ---- section 12: actor_item_arc_throw_states.c ---- */

void actor_item_arc_throw_begin(Action_s12 *object)
{
    if (object->height_gate > 0.0f) {
        actor_set_animation_pair((int)object, -1, 3, 145, -1, 3, 145);
        item_apply_owner_model_timing((int)object, object->held);
        actor_select_target_from_hold_pose((int)object, 6);
        item_enter_state_seven((void *)object->held, object->player, 0);
        object->motion_state = 0;
    } else {
        actor_set_animation_pair((int)object, -1, 3, 147, -1, 3, 147);
        item_apply_owner_model_timing((int)object, object->held);
        actor_select_target_from_hold_pose((int)object, 6);
        item_enter_state_seven((void *)object->held, object->player, 0);
        object->delay = 17;
        object->motion_state = 1;
        object->phase = 0;
    }
    object->life = 0;
}

void actor_item_arc_throw_hold_tick(Action_s12 *object)
{
    int target;

    if ((unsigned char)anim_channels_update_playback((int)object) != 0) {
        if (actor_held_item_can_continue((int)object) == 0)
            actor_release_held_item_flagged((int)object);
        else
            item_enter_state((void *)object->held, 4, object->player);
        actor_return_to_neutral((int)object);
        return;
    }
    if (!(object->model->frame < 18.0f)) {
        if (!object->life) {
            object->life = object->life + 1;
            if (object->can_retarget) {
                if ((target = actor_find_partner_opponent((int)object)) != 0) {
                    object->target = target - 1;
                    object->request = 0;
                    actor_set_action((void *)object, 33, 3);
                    return;
                }
            }
        }
    }
    anim_apply_root_motion_delta((int)object);
}

void actor_item_arc_throw_flight_tick(Action_s12 *object)
{
    int angle;
    int target;
    unsigned int index;
    float height;
    float dx, dz;
    float distance;

    switch (object->phase) {
    case 0:
        anim_channels_update_playback((int)object);
        if (--object->delay != 0)
            return;
        height = object->position.y - object->destination.y + -50.0f;
        if (object->motion_guard == 0 || height > 0.0f) {
            distance = math_signed_sqrt((dx = object->position.x - object->destination.x) * dx +
                                        (dz = object->position.z - object->destination.z) * dz);
            if (distance == 0.0f)
                distance = 0.00001f;
            object->pitch = math_atan_angle16(height / distance);
            if (object->pitch < 8192)
                object->pitch = 8192;
            if (object->pitch > 12743)
                object->pitch = 12743;
            object->velocity.y = -(math_sin_angle16(object->pitch) * 24.7f);
            object->velocity.x =
                math_sin_angle16(object->heading) * math_cos_angle16(object->pitch) * 24.7f;
            object->velocity.z =
                math_cos_angle16(object->heading) * math_cos_angle16(object->pitch) * 24.7f;
            object->accel.z = 0.0f;
            object->accel.y = 0.0f;
            object->accel.x = 0.0f;
            object->pitch -= 5461;
        } else {
            object->velocity.y = -17.5f;
            object->accel.y = 0.0f;
            object->velocity.x = math_sin_angle16(object->heading) * 17.5f;
            object->velocity.z = math_cos_angle16(object->heading) * 17.5f;
        }
        object->life = 180;
        object->phase++;
        break;
    case 1:
        anim_channels_update_playback((int)object);
        if (--object->life == 0 ||
            (!(object->velocity.y > 0.0f) && actor_landing_check((int)object, 0, 0))) {
            if (object->posture == 2)
                actor_set_action((void *)object, 13, 0);
            else {
                if (actor_held_item_can_continue((int)object) == 0)
                    actor_release_held_item_flagged((int)object);
                else
                    item_enter_state((void *)object->held, 4, object->player);
                actor_set_action((void *)object, 6, 0);
            }
            return;
        }
        if (object->can_retarget) {
            object->can_retarget = 0;
            if ((target = actor_find_partner_opponent((int)object)) != 0) {
                if (collision_body_rising((int)&player_table[target - 1])) {
                    object->position.y = player_table[target - 1].position.y - 1.0f;
                    target--;
                    object->target = target;
                    object->request = 0;
                    actor_set_action((void *)object, 33, 3);
                    return;
                }
            }
        }
        vector3_add_in_place((int)&object->position, (int)&object->velocity);
        break;
    }
}

void actor_item_arc_throw_dispatch(Action_s12 *object)
{
    switch (object->motion_state) {
    case 0:
        actor_item_arc_throw_hold_tick(object);
        break;
    case 1:
        actor_item_arc_throw_flight_tick(object);
        break;
    }
}
/* ---- section 13: actor_item_power_throw_states.c ---- */
typedef Vec3 Vec3_s13;
typedef ModelBlend Model_s13;
typedef struct Actor_s13 {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[4];
    short level, w30, w32, w34;
    char pad24[4];
    Vec3_s13 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s13 velocity, acceleration;
    char pad64[180];
    Model_s13 *models[2];
    char pad120[0x17c - 0x120];
    float charge;
    char pad180[0x3721 - 0x180];
    unsigned char grab_kind;
    char pad3722[0x376c - 0x3722];
    void *held;
    char pad3770[0x37a0 - 0x3770];
    float fall_gravity;
    char pad37a4[0x383a - 0x37a4];
    short hold_a, hold_b;
} Actor_s13;

void actor_item_power_throw_begin(Actor_s13 *p)
{
    int charge;
    if (p->charge > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 28, -1, 3, 28);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 3);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 29, -1, 3, 29);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 1;
    }
    p->w34 = 0;
    if (p->hold_a > p->hold_b)
        charge = p->hold_a;
    else
        charge = p->hold_b;
    if (charge > 600)
        p->level = 4;
    else if (charge > 360)
        p->level = 3;
    else if (charge > 120)
        p->level = 2;
    else if (charge > 60)
        p->level = 1;
    else
        p->level = 0;
    p->hold_b = 0;
    p->hold_a = 0;
}

void actor_item_power_throw_ground_tick(Actor_s13 *p)
{
    if (anim_channels_update_playback(p)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 19.0f) && !p->w34) {
        p->w34++;
        item_enter_state_seven(p->held, p->player, p->level);
        item_apply_pickup_timing(p, p->held);
    }
}

void actor_item_power_throw_air_tick(Actor_s13 *p)
{
    if (anim_channels_update_playback(p)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        p->velocity.y = 0.0f;
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 19.0f) && !p->w34) {
        p->w34++;
        item_enter_state_seven(p->held, p->player, p->level);
        item_apply_pickup_timing(p, p->held);
    }
}

void actor_item_power_throw_dispatch(Actor_s13 *p)
{
    switch (p->phase) {
    case 0:
        actor_item_power_throw_ground_tick(p);
        break;
    case 1:
        actor_item_power_throw_air_tick(p);
        break;
    }
}
/* ---- section 14: actor_item_throw_variant_states.c ---- */
typedef ModelBlend Model_s14;
typedef struct {
    signed char tag, player;
    char pad2[20];
    signed char state, sub;
    char pad18[4];
    short t0, t1, t2, timer;
    char pad24[4];
    float x, y, z;
    int pitch, yaw, roll;
    float sx, sy, sz, vx, vy, vz, ax, ay, az;
    char pad64[0x118 - 0x64];
    Model_s14 *model[2];
    char pad120[0x17c - 0x120];
    float power;
    char pad180[0x42c - 0x180];
    unsigned short buttons;
    char pad42e[0x3731 - 0x42e];
    signed char held;
    char pad3732[0x376c - 0x3732];
    int link;
    char pad3770[0x37a0 - 0x3770];
    float fall_accel;
} Actor_s14;
void actor_item_leap_throw_begin(Actor_s14 *a)
{
    if (a->power > 0.0f) {
        actor_set_animation_pair(a, -1, 3, 0x94, -1, 3, 0x94);
        item_apply_owner_model_timing(a, a->link);
        actor_select_target_from_hold_pose(a, 3);
        a->state = 0;
    } else {
        actor_set_animation_pair(a, -1, 2, 22, -1, 2, 22);
        item_apply_owner_model_timing(a, a->link);
        actor_select_target_from_hold_pose(a, 6);
        a->vx = math_sin_angle16(a->yaw) * 5.0f;
        a->vz = math_cos_angle16(a->yaw) * 5.0f;
        a->vy = 18.0f;
        a->ay = -1.225f;
        a->ax = a->az = 0.0f;
        a->state = 1;
    }
    a->timer = 0;
}
void actor_item_leap_throw_ground_tick(Actor_s14 *a)
{
    if ((unsigned char)anim_channels_update_playback(a)) {
        if (actor_held_item_can_continue(a) == 0)
            actor_release_held_item_flagged(a);
        else
            item_enter_state((void *)a->link, 4, a->player);
        actor_return_to_neutral(a);
        return;
    }
    if (!(a->model[0]->frame < 13.0f)) {
        if (!a->timer) {
            a->timer++;
            item_enter_state_seven((void *)a->link, a->player, 0);
            item_apply_pickup_timing(a, a->link);
        }
    }
}

void actor_item_leap_throw_air_tick(Actor_s14 *a)
{
    if (!(a->model[0]->frame < 15.0f)) {
        if (!a->timer) {
            a->timer++;
            item_enter_state_eight((void *)a->link, a->player, !a->held ? 0 : 1);
            item_apply_pickup_timing(a, a->link);
        }
    }
    anim_channels_update_playback(a);
    if (!(a->vy > 0.0f) && actor_landing_check(a, 0, 0)) {
        actor_set_action(a, 6, 0);
        return;
    }
    vector3_add_in_place(&a->x, &a->vx);
    vector3_add_in_place(&a->vx, &a->ax);
}

void actor_item_leap_throw_dispatch(Actor_s14 *a)
{
    switch (a->state) {
    case 0:
        actor_item_leap_throw_ground_tick(a);
        break;
    case 1:
        actor_item_leap_throw_air_tick(a);
        break;
    }
}

void actor_item_drop_throw_begin(Actor_s14 *a)
{
    if (a->power > 0.0f) {
        actor_set_animation_pair(a, -1, 3, 225, -1, 3, 225);
        item_apply_owner_model_timing(a, a->link);
        actor_select_target_from_hold_pose(a, 6);
        item_enter_state_seven((void *)a->link, a->player, 0);
        a->state = 0;
    } else {
        actor_set_animation_pair(a, -1, 3, 232, -1, 3, 232);
        actor_select_target_from_hold_pose(a, 6);
        item_enter_state_seven((void *)a->link, a->player, 1);
        a->vy = 0.0f;
        a->ay = -2.0f;
        a->state = 1;
        a->sub = 0;
    }
}

void actor_item_drop_throw_ground_tick(Actor_s14 *a)
{
    if ((unsigned char)anim_channels_update_playback(a)) {
        if (actor_held_item_can_continue(a) == 0)
            actor_release_held_item_flagged(a);
        else
            item_enter_state((void *)a->link, 4, a->player);
        actor_return_to_neutral(a);
        return;
    }
    anim_apply_root_motion_delta(a);
}

void actor_item_drop_throw_air_tick(Actor_s14 *a)
{
    switch (a->sub) {
    case 0:
        anim_channels_update_playback(a);
        if (!(a->model[0]->frame < 30.0f)) {
            if (!actor_held_item_can_continue(a)) {
                actor_release_held_item_flagged(a);
                a->vy = 0.0f;
                actor_return_to_neutral(a);
                return;
            }
            item_enter_state((void *)a->link, 4, a->player);
            a->vy = -0.0f;
            a->ay = a->fall_accel;
            a->sub++;
        }
        break;
    case 1:
        anim_channels_update_playback(a);
        vector3_add_in_place(&a->x, &a->vx);
        vector3_add_in_place(&a->vx, &a->ax);
        break;
    }
    if (!(a->vy > 0.0f) && actor_landing_check(a, 0, 0)) {
        if (!actor_held_item_can_continue(a))
            actor_release_held_item_flagged(a);
        else
            item_enter_state((void *)a->link, 4, a->player);
        actor_set_action(a, 6, 0);
    }
}

void actor_item_drop_throw_dispatch(Actor_s14 *a)
{
    switch (a->state) {
    case 0:
        actor_item_drop_throw_ground_tick(a);
        break;
    case 1:
        actor_item_drop_throw_air_tick(a);
        break;
    }
}

void actor_item_charge_throw_begin(Actor_s14 *a)
{
    if (a->power > 0.0f) {
        actor_set_animation_pair(a, -1, 3, 226, -1, 3, 226);
        item_apply_owner_model_timing(a, a->link);
        actor_select_target_from_hold_pose(a, 6);
        item_enter_state_seven((void *)a->link, a->player, 0);
        a->t0 = 0;
        a->state = 0;
    } else {
        actor_set_animation_pair(a, -1, 3, 229, -1, 3, 229);
        actor_select_target_from_hold_pose(a, 6);
        item_enter_state_seven((void *)a->link, a->player, 1);
        a->vx = a->vz = a->ax = a->az = 0.0f;
        a->vy /= 10.0f;
        if (!(a->ay < 0.0f))
            a->ay = a->fall_accel;
        a->ay /= 16.0f;
        a->t0 = 0;
        a->state = 1;
        a->sub = 0;
    }
}

void actor_item_charge_throw_ground_tick(Actor_s14 *a)
{
    switch (a->sub) {
    case 0:
        if ((unsigned char)anim_channels_update_playback(a)) {
            actor_set_animation_pair(a, -1, 3, 227, -1, 3, 227);
            a->t0 = 120;
            a->t1 = 0;
            a->t2 = 0;
            a->sub++;
        }
        if (!(a->model[0]->frame < 21.0f) && !a->t0) {
            actor_linked_hit_spawn(a, 6);
            a->t0++;
        }
        break;
    case 1:
        a->t2++;
        if ((unsigned char)anim_channels_update_playback(a))
            a->t2 = 0;
        if (a->t2 == 12)
            player_sfx_play(a->player, 11);
        if (!(a->buttons & 0x280))
            a->t1++;
        if (--a->t0 <= 0 || (a->t2 == 12 && a->t1)) {
            actor_set_animation_pair(a, -1, 3, 228, -1, 3, 228);
            a->sub++;
        }
        break;
    case 2:
        if ((unsigned char)anim_channels_update_playback(a)) {
            if (!actor_held_item_can_continue(a))
                actor_release_held_item_flagged(a);
            else
                item_enter_state((void *)a->link, 4, a->player);
            actor_return_to_neutral(a);
        }
        break;
    }
}

void actor_item_charge_throw_air_tick(Actor_s14 *a)
{
    switch (a->sub) {
    case 0:
        if ((unsigned char)anim_channels_update_playback(a)) {
            actor_set_animation_pair(a, -1, 3, 230, -1, 3, 230);
            a->t0 = 90;
            a->t1 = 0;
            a->t2 = 0;
            a->sub++;
        }
        if (!(a->model[0]->frame < 18.0f) && !a->t0) {
            actor_linked_hit_spawn(a, 6);
            a->t0++;
        }
        break;
    case 1:
        a->t2++;
        if ((unsigned char)anim_channels_update_playback(a))
            a->t2 = 0;
        if (a->t2 == 12)
            player_sfx_play(a->player, 11);
        if (!(a->buttons & 0x280))
            a->t1++;
        if (--a->t0 <= 0 || (a->t2 == 12 && a->t1)) {
            actor_set_animation_pair(a, -1, 3, 231, -1, 3, 231);
            a->ay = a->fall_accel;
            a->sub++;
        }
        break;
    case 2:
        if ((unsigned char)anim_channels_update_playback(a)) {
            if (!actor_held_item_can_continue(a))
                actor_release_held_item_flagged(a);
            else
                item_enter_state((void *)a->link, 4, a->player);
            actor_return_to_neutral(a);
            return;
        }
        break;
    }
    if (!(a->vy > 0.0f) && actor_landing_check(a, 0, 0)) {
        if (!actor_held_item_can_continue(a))
            actor_release_held_item_flagged(a);
        else
            item_enter_state((void *)a->link, 4, a->player);
        actor_set_action(a, 6, 0);
        return;
    }
    vector3_add_in_place(&a->x, &a->vx);
    vector3_add_in_place(&a->vx, &a->ax);
}

void actor_item_charge_throw_dispatch(Actor_s14 *a)
{
    switch (a->state) {
    case 0:
        actor_item_charge_throw_ground_tick(a);
        break;
    case 1:
        actor_item_charge_throw_air_tick(a);
        break;
    }
}

void actor_item_drop_strike_begin(Actor_s14 *a)
{
    if (a->power > 0.0f) {
        actor_set_animation_pair(a, -1, 3, 3, -1, 3, 3);
        item_apply_owner_model_timing(a, a->link);
        actor_select_target_from_hold_pose(a, 6);
        item_enter_state_seven((void *)a->link, a->player, 0);
        a->state = 0;
    } else {
        actor_set_animation_pair(a, -1, 3, 232, -1, 3, 232);
        actor_select_target_from_hold_pose(a, 6);
        item_enter_state_seven((void *)a->link, a->player, 1);
        a->vy = 0.0f;
        a->ay = -2.0f;
        a->state = 1;
        a->sub = 0;
    }
}

void actor_item_drop_strike_ground_tick(Actor_s14 *a)
{
    if ((unsigned char)anim_channels_update_playback(a)) {
        if (actor_held_item_can_continue(a) == 0)
            actor_release_held_item_flagged(a);
        else
            item_enter_state((void *)a->link, 4, a->player);
        actor_return_to_neutral(a);
        return;
    }
    anim_apply_root_motion_delta(a);
}

void actor_item_drop_strike_air_tick(Actor_s14 *a)
{
    switch (a->sub) {
    case 0:
        anim_channels_update_playback(a);
        if (!(a->model[0]->frame < 30.0f)) {
            if (!actor_held_item_can_continue(a)) {
                actor_release_held_item_flagged(a);
                a->vy = 0.0f;
                actor_return_to_neutral(a);
                return;
            }
            item_enter_state((void *)a->link, 4, a->player);
            a->vy = 0.0f;
            a->ay = a->fall_accel;
            a->sub++;
        }
        break;
    case 1:
        anim_channels_update_playback(a);
        vector3_add_in_place(&a->x, &a->vx);
        vector3_add_in_place(&a->vx, &a->ax);
        break;
    }
    if (!(a->vy > 0.0f) && actor_landing_check(a, 0, 0)) {
        if (!actor_held_item_can_continue(a))
            actor_release_held_item_flagged(a);
        else
            item_enter_state((void *)a->link, 4, a->player);
        actor_set_action(a, 6, 0);
    }
}

void actor_item_drop_strike_dispatch(Actor_s14 *a)
{
    switch (a->state) {
    case 0:
        actor_item_drop_strike_ground_tick(a);
        break;
    case 1:
        actor_item_drop_strike_air_tick(a);
        break;
    }
}

void actor_item_toss_mode_begin(Actor_s14 *a)
{
    if (a->power > 0.0f) {
        actor_set_animation_pair(a, -1, 3, 0x6c, -1, 3, 0x6c);
        item_apply_owner_model_timing(a, a->link);
        actor_select_target_from_hold_pose(a, 3);
        a->t1 = 0;
        a->state = 0;
    } else {
        actor_set_animation_pair(a, -1, 3, 0x6e, -1, 3, 0x6e);
        item_apply_owner_model_timing(a, a->link);
        actor_select_target_from_hold_pose(a, 3);
        a->t1 = 0;
        a->state = 1;
    }
    a->t2 = 0;
}
/* ---- section 15: actor_item_toss_states.c ---- */
typedef Vec3 Vec3_s15;
typedef ModelBlend Model_s15;
typedef struct Actor_s15 {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[6];
    short w30, w32, w34;
    char pad24[4];
    Vec3_s15 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s15 velocity, acceleration;
    char pad64[180];
    Model_s15 *models[2];
    char pad120[0x17c - 0x120];
    float charge;
    char pad180[0x376c - 0x180];
    void *held;
} Actor_s15;

void actor_item_toss_release_check(Actor_s15 *p)
{
    if (anim_channels_update_playback(p)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 11.0f) && !p->w30 && !p->w32) {
        p->w32++;
        item_enter_state_seven(p->held, p->player, 0);
        item_apply_pickup_timing(p, p->held);
        p->w30++;
    }
}

void actor_item_toss_recover_check(Actor_s15 *p)
{
    if (anim_channels_update_playback(p) || !(p->models[0]->frame < 29.0f)) {
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        p->velocity.y = 0.0f;
        actor_return_to_neutral(p);
        p->models[0]->blend94 = p->models[0]->blend98 = 10.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 10.0f;
        return;
    }
    if (!(p->models[0]->frame < 11.0f) && !p->w30 && !p->w32) {
        p->w32++;
        item_enter_state_seven(p->held, p->player, 0);
        item_apply_pickup_timing(p, p->held);
        p->w30++;
    }
}

void actor_item_toss_dispatch(Actor_s15 *p)
{
    switch (p->phase) {
    case 0:
        actor_item_toss_release_check(p);
        break;
    case 1:
        actor_item_toss_recover_check(p);
        break;
    }
}

void actor_item_toss_begin(Actor_s15 *p)
{
    if (p->charge > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 92, -1, 3, 92);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 3);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 94, -1, 3, 94);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 3);
        p->phase = 1;
    }
    p->w32 = 0;
}
/* ---- section 16: actor_item_heave_states.c ---- */
typedef Vec3 Vec3_s16;
typedef ModelBlend Model_s16;
typedef struct Actor_s16 {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[6];
    short w30, w32, w34;
    char pad24[4];
    Vec3_s16 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s16 velocity, acceleration;
    char pad64[180];
    Model_s16 *models[2];
    char pad120[0x17c - 0x120];
    float charge;
    char pad180[0x3721 - 0x180];
    unsigned char grab_kind;
    char pad3722[0x376c - 0x3722];
    void *held;
    char pad3770[0x37a0 - 0x3770];
    float fall_gravity;
} Actor_s16;

void actor_item_heave_release_check(Actor_s16 *p)
{
    if (anim_channels_update_playback(p)) {
        if (p->grab_kind == 13)
            player_sfx_play(p->player, 70);
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 10.0f) && !p->w32) {
        p->w32++;
        item_enter_state_seven(p->held, p->player, 0);
        item_apply_pickup_timing(p, p->held);
    }
}

void actor_item_heave_recover_check(Actor_s16 *p)
{
    if (anim_channels_update_playback(p)) {
        if (p->grab_kind == 13)
            player_sfx_play(p->player, 70);
        if (actor_held_item_can_continue(p) == 0)
            actor_release_held_item_flagged(p);
        else
            item_enter_state(p->held, 4, p->player);
        p->velocity.y = 0.0f;
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 10.0f) && !p->w32) {
        p->w32++;
        item_enter_state_seven(p->held, p->player, 0);
        item_apply_pickup_timing(p, p->held);
    }
}

void actor_item_heave_dispatch(Actor_s16 *p)
{
    switch (p->phase) {
    case 0:
        actor_item_heave_release_check(p);
        break;
    case 1:
        actor_item_heave_recover_check(p);
        break;
    }
}

void actor_item_heave_begin(Actor_s16 *p)
{
    if (p->charge > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 207, -1, 3, 207);
        item_apply_owner_model_timing(p, p->held);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->held, p->player, 0);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 239, -1, 3, 239);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->held, p->player, 1);
        p->velocity.y = 0.0f;
        p->acceleration.y = p->fall_gravity;
        p->phase = 1;
        p->b23 = 0;
    }
}
/* ---- section 17: game_c08b5a8.c ---- */
typedef Vec3 Vec3_s17;
typedef ModelBlend Model_s17;
typedef struct Object_s17 {
    char p0;
    signed char id;
    char p2[20];
    signed char phase, step;
    char p24[4];
    short timer;
    short delay;
    char p32[8];
    Vec3_s17 pos;
    int angle;
    char p56[20];
    Vec3_s17 vel, acc;
    char p100[180];
    Model_s17 *models[2];
    char p288[92];
    float height;
    char p384[13804];
    struct Object_s17 *target;
    char p14192[32];
    float rise;
    char p14228[12];
    float gravity;
    char p14244[104];
    Vec3_s17 destination;
} Object_s17;
#define FINISH_s17(p)                              \
    {                                              \
        if (!actor_held_item_can_continue(p))      \
            actor_release_held_item_flagged(p);    \
        else                                       \
            item_enter_state(p->target, 4, p->id); \
    }

void actor_held_strike_ground_tick(Object_s17 *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        FINISH_s17(p);
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}
void actor_held_strike_air_tick(Object_s17 *p)
{
    switch (p->step) {
    case 0:
        anim_channels_update_playback(p);
        if (!(p->models[0]->frame < 41.0f)) {
            if (!actor_held_item_can_continue(p)) {
                actor_release_held_item_flagged(p);
                p->vel.y = 0.0f;
                actor_return_to_neutral(p);
                return;
            }
            item_enter_state(p->target, 4, p->id);
            p->vel.y = 0.0f;
            p->acc.y = p->gravity;
            p->step++;
        }
        break;
    case 1:
        anim_channels_update_playback(p);
        vector3_add_in_place(&p->pos, &p->vel);
        vector3_add_in_place(&p->vel, &p->acc);
        break;
    }
    if (!(p->vel.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        FINISH_s17(p);
        actor_set_action(p, 6, 0);
    }
}
void actor_held_strike_dispatch(Object_s17 *p)
{
    switch (p->phase) {
    case 0:
        actor_held_strike_ground_tick(p);
        break;
    case 1:
        actor_held_strike_air_tick(p);
        break;
    }
}
void actor_held_strike_begin(Object_s17 *p)
{
    if (p->height > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 238, -1, 3, 238);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->target, p->id, 0);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 7, -1, 3, 7);
        actor_select_target_from_hold_pose(p, 6);
        p->delay = 13;
        item_enter_state_seven(p->target, p->id, 1);
        p->phase = 1;
        p->step = 0;
    }
}
/* ---- section 18: actor_attack_dispatch.c ---- */
/* Attack states: the landing finish, the countdown launch toward the target point (or a flat fallback hop),
   the airborne recovery and the two state dispatchers. */
typedef struct Actor_s18 {
    signed char tag, player, kind;
    char pad3[19];
    signed char state, phase;
    char pad18[6];
    short delay, timer20, recover;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x371d - 0x64];
    signed char mode;
    char pad371e[0x3731 - 0x371e];
    signed char grounded;
    char pad3732[0x376c - 0x3732];
    int link;
    char pad3770[0x380c - 0x3770];
    Vec3 target;
} Actor_s18;

void actor_attack_land_tick(Actor_s18 *p)
{
    if ((unsigned char)anim_channels_update_playback(p) != 0) {
        if (actor_held_item_can_continue(p) == 0) {
            actor_release_held_item_flagged(p);
        } else {
            item_enter_state((void *)p->link, 4, p->player);
        }
        actor_return_to_neutral(p);
        return;
    }
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    anim_apply_root_motion_delta(p);
}

void actor_launch_when_delay_expires(Actor_s18 *p)
{
    float dy, dx, dz, distance;
    anim_channels_update_playback(p);
    if (--p->delay == 0) {
        dy = p->position.y - p->target.y + -50.0f;
        if (!p->grounded || dy > 0.0f) {
            dx = p->position.x - p->target.x;
            distance = math_signed_sqrt(dx * dx + (dz = p->position.z - p->target.z, dz * dz));
            if (distance == 0.0f)
                distance = 1e-5f;
            p->pitch = math_atan_angle16(dy / distance);
            if (p->pitch < 0x2000)
                p->pitch = 0x2000;
            if (p->pitch > 0x31c7)
                p->pitch = 0x31c7;
            p->velocity.y = -(math_sin_angle16(p->pitch) * 24.7f);
            p->velocity.x = math_sin_angle16(p->heading) * math_cos_angle16(p->pitch) * 24.7f;
            p->velocity.z = math_cos_angle16(p->heading) * math_cos_angle16(p->pitch) * 24.7f;
            p->acceleration.z = 0.0f;
            p->acceleration.y = 0.0f;
            p->acceleration.x = 0.0f;
            p->pitch -= 0x1555;
        } else {
            p->velocity.y = -17.5f;
            p->acceleration.y = 0.0f;
            p->velocity.x = math_sin_angle16(p->heading) * 17.5f;
            p->velocity.z = math_cos_angle16(p->heading) * 17.5f;
        }
        p->recover = 180;
        p->phase++;
    }
}

void actor_launch_air_tick(Actor_s18 *p)
{
    anim_channels_update_playback(p);
    if (--p->recover == 0 || !(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        if (p->mode == 2) {
            actor_set_action(p, 13, 0);
        } else {
            if (actor_held_item_can_continue(p) == 0) {
                actor_release_held_item_flagged(p);
            } else {
                item_enter_state((void *)p->link, 4, p->player);
            }
            actor_set_action(p, 6, 0);
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
}

void actor_delayed_launch_dispatch(Actor_s18 *p)
{
    switch (p->phase) {
    case 0:
        actor_launch_when_delay_expires(p);
        break;
    case 1:
        actor_launch_air_tick(p);
        break;
    }
}

void actor_attack_state_dispatch(Actor_s18 *p)
{
    switch (p->state) {
    case 0:
        actor_attack_land_tick(p);
        break;
    case 1:
        actor_delayed_launch_dispatch(p);
        break;
    }
}
/* ---- section 19: actor_held_link_action_states.c ---- */
typedef Vec3 Vec3_s19;
typedef ModelBlend Model_s19;
typedef struct Object_s19 {
    char p0;
    signed char id;
    char p2[20];
    signed char phase, step;
    char p24[4];
    short timer;
    char p30[10];
    Vec3_s19 pos;
    int angle;
    char p56[20];
    Vec3_s19 vel, acc;
    char p100[180];
    Model_s19 *models[2];
    char p288[92];
    float height;
    char p384[13804];
    struct Object_s19 *target;
    char p14192[32];
    float rise;
    char p14228[12];
    float gravity;
    char p14244[104];
    Vec3_s19 destination;
} Object_s19;
#define RESTORE_s19(p)                                                          \
    {                                                                           \
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = \
            p->models[1]->blenda0 = 1.0f;                                       \
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = \
            p->models[1]->blend98 = 1.0f;                                       \
    }
#define FINISH_s19(p)                              \
    {                                              \
        if (!actor_held_item_can_continue(p))      \
            actor_release_held_item_flagged(p);    \
        else                                       \
            item_enter_state(p->target, 4, p->id); \
    }
void actor_held_link_recovery_begin(Object_s19 *p)
{
    Vec3_s19 v;
    float distance;
    if (p->height > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 55, -1, 3, 55);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->target, p->id, 0);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 57, -1, 3, 57);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->target, p->id, 1);
        v = p->destination;
        v.x -= p->pos.x;
        v.y -= p->pos.y;
        v.z -= p->pos.z;
        distance = vector3_length(&v);
        if (200.0f > distance)
            distance = 200.0f;
        if (distance == 0.0f)
            distance = 0.0001f;
        p->rise = p->pos.y - p->destination.y + -50.0f;
        p->angle = math_atan_angle16(p->rise / distance);
        p->phase = 1;
        p->step = 0;
    }
}
void actor_held_link_recovery_ground_tick(Object_s19 *p)
{
    switch (p->step) {
    case 0:
        if (!(unsigned char)anim_channels_update_playback(p))
            return;
        p->timer = 19;
        p->step++;
        break;
    case 1:
        if (--p->timer > 0)
            return;
        actor_set_animation_pair(p, -1, 3, 56, -1, 3, 56);
        RESTORE_s19(p);
        p->step++;
        break;
    case 2:
        if (!(unsigned char)anim_channels_update_playback(p))
            return;
        FINISH_s19(p);
        actor_return_to_neutral(p);
        break;
    }
}
void actor_held_link_recovery_air_tick(Object_s19 *p)
{
    switch (p->step) {
    case 0:
        if (!(unsigned char)anim_channels_update_playback(p))
            return;
        p->timer = 10;
        p->step++;
        break;
    case 1:
        if (--p->timer > 0)
            return;
        actor_set_animation_pair(p, -1, 3, 58, -1, 3, 58);
        RESTORE_s19(p);
        p->vel.y = -0.0f;
        p->acc.y = p->gravity;
        p->step++;
        break;
    case 2:
        if ((unsigned char)anim_channels_update_playback(p)) {
            FINISH_s19(p);
            actor_return_to_neutral(p);
            return;
        }
        if (!(p->vel.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            p->angle = 0;
            FINISH_s19(p);
            actor_set_action(p, 6, 0);
            return;
        }
        vector3_add_in_place(&p->pos, &p->vel);
        vector3_add_in_place(&p->vel, &p->acc);
        break;
    }
}
void actor_held_link_recovery_dispatch(Object_s19 *p)
{
    switch (p->phase) {
    case 0:
        actor_held_link_recovery_ground_tick(p);
        break;
    case 1:
        actor_held_link_recovery_air_tick(p);
        break;
    }
}

void actor_held_link_burst_enter(Object_s19 *p)
{
    if (p->height > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 226, -1, 3, 226);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 229, -1, 3, 229);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        p->phase = 1;
        p->step = 0;
    }
}

void actor_held_link_burst_ground_tick(Object_s19 *p)
{
    switch (p->step) {
    case 0:
        if ((unsigned char)anim_channels_update_playback(p)) {
            item_enter_state_seven(p->target, p->id, 0);
            p->timer = 0;
            p->step++;
        }
        break;
    case 1:
        if (p->timer == 10)
            effect_three_model_burst_spawn(p);
        if (++p->timer >= 120) {
            actor_set_animation_pair(p, -1, 3, 228, -1, 3, 228);
            p->step++;
        }
        break;
    case 2:
        if ((unsigned char)anim_channels_update_playback(p)) {
            if (actor_held_item_can_continue(p) == 0)
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->target, 4, p->id);
            actor_return_to_neutral(p);
        }
        break;
    }
}

void actor_held_link_burst_air_tick(Object_s19 *p)
{
    switch (p->step) {
    case 0:
        if ((unsigned char)anim_channels_update_playback(p)) {
            item_enter_state_seven(p->target, p->id, 0);
            p->timer = 0;
            p->step++;
        }
        break;
    case 1:
        if (p->timer == 10)
            effect_three_model_burst_spawn(p);
        if (++p->timer >= 120) {
            actor_set_animation_pair(p, -1, 3, 231, -1, 3, 231);
            p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
            p->vel.y = 0.0f;
            p->acc.y = p->gravity;
            p->step++;
        }
        break;
    case 2:
        anim_channels_update_playback(p);
        if (!(p->vel.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            if (actor_held_item_can_continue(p) == 0)
                actor_release_held_item_flagged(p);
            else
                item_enter_state(p->target, 4, p->id);
            actor_set_action(p, 6, 0);
            return;
        }
        vector3_add_in_place(&p->pos, &p->vel);
        vector3_add_in_place(&p->vel, &p->acc);
        break;
    }
}

void actor_held_link_burst_dispatch(Object_s19 *p)
{
    switch (p->phase) {
    case 0:
        actor_held_link_burst_ground_tick(p);
        break;
    case 1:
        actor_held_link_burst_air_tick(p);
        break;
    }
}
/* ---- section 20: t1sec.c ---- */
/* ItemObject-item throw actions: attachment spawns, throw/hop phase ticks and their dispatchers. */
typedef ModelBlend Model_s20;
typedef Ang3 Angles_s20;
typedef struct Object_s20 {
    char p0;
    signed char id;
    char p2[19];
    signed char group;
    signed char phase, step, pending;
    char p25[5];
    short wait, count, fall;
    char p36[4];
    Vec3 pos;
    Angles_s20 rot;
    char p64[12];
    Vec3 vel, acc;
    char p100[180];
    Model_s20 *models[2];
    char p288[92];
    float height;
    char p384[13717];
    signed char action;
    char p14102;
    signed char land_state, land_sub;
    char p14105[4];
    signed char hold_kind;
    char p14110[3];
    unsigned char attach_kind;
    char p14114[11];
    signed char turns;
    char p14126[3];
    signed char hold_mode;
    char p14130[3];
    unsigned char level;
    char p14134[54];
    struct Object_s20 *target;
    char p14192[156];
    Vec3 destination;
    char p14360[80];
    int turn;
} Object_s20;
typedef struct {
    signed char start, end, colour;
    char pad;
    Vec3 from, to;
} Attach_s20;
typedef struct {
    signed char rising, falling;
    signed char attach[2];
} KindAttach_s20;
typedef struct {
    int value;
    char pad[756];
} PlayerRow_s20;
typedef void (*ActionFn_s20)(Object_s20 *);
typedef struct {
    char pad[1132];
    int *list;
} World_s20;
extern Attach_s20 actor_held_attachment_effects[];
extern KindAttach_s20 actor_held_attachment_kinds[];
extern World_s20 *effect_model_bank;
#define player_camera_headings ((PlayerRow_s20 *)player_camera_headings)
extern ItemLaunchClassColumn item_definition_launch_classes[];
extern ActionFn_s20 const actor_held_item_begin_handlers[];
extern ActionFn_s20 const actor_held_item_tick_handlers[];
#define RESTORE_s20(p)                                                          \
    {                                                                           \
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = \
            p->models[1]->blenda0 = 1.0f;                                       \
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = \
            p->models[1]->blend98 = 1.0f;                                       \
    }
#define FINISH_s20(p)                              \
    {                                              \
        if (!actor_held_item_can_continue(p))      \
            actor_release_held_item_flagged(p);    \
        else                                       \
            item_enter_state(p->target, 4, p->id); \
    }

void actor_spawn_held_attachment_effect(Object_s20 *p, int kind)
{
    Attach_s20 *e = &actor_held_attachment_effects[kind];
    render_spawn_colored_owner_attachment(p->id, (char *)p->target + 100, p->target,
                                          *effect_model_bank->list, e->end - e->start, 82, &e->from,
                                          &e->to, e->colour);
}

void actor_held_combo_begin(Object_s20 *p)
{
    if (p->height > 0.0f) {
        actor_set_animation_pair(p, -1, 3, 235, -1, 3, 235);
        item_apply_owner_model_timing(p, p->target);
        actor_select_target_from_hold_pose(p, 6);
        item_enter_state_seven(p->target, p->id, 0);
        p->phase = p->count = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 7, -1, 3, 7);
        actor_select_target_from_hold_pose(p, 6);
        p->wait = 13;
        item_enter_state_seven(p->target, p->id, 1);
        p->phase = 1;
        p->step = 0;
    }
}

void actor_held_combo_first_hit_tick(Object_s20 *p)
{
    Model_s20 *m;
    if ((unsigned char)anim_channels_update_playback(p)) {
        FINISH_s20(p);
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 6.0f) && !p->count) {
        actor_spawn_held_attachment_effect(p, 32);
        p->count++;
    }
    if (!(12.0f > (m = p->models[0])->frame) && !(m->frame > 22.0f))
        if (actor_choose_masked_action_branch(p, 640)) {
            actor_set_animation_pair(p, -1, 3, 236, -1, 3, 236);
            RESTORE_s20(p);
            actor_select_target_from_hold_pose(p, 6);
            p->count = 0;
            p->step++;
            return;
        }
    anim_apply_root_motion_delta(p);
}

void actor_held_combo_second_hit_tick(Object_s20 *p)
{
    Model_s20 *m;
    if ((unsigned char)anim_channels_update_playback(p)) {
        FINISH_s20(p);
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 9.0f) && !p->count) {
        actor_spawn_held_attachment_effect(p, 35);
        p->count++;
    }
    if (!(13.0f > (m = p->models[0])->frame) && !(m->frame > 24.0f))
        if (actor_choose_masked_action_branch(p, 640)) {
            actor_set_animation_pair(p, -1, 3, 237, -1, 3, 237);
            RESTORE_s20(p);
            actor_select_target_from_hold_pose(p, 6);
            p->count = 0;
            p->step++;
            return;
        }
    anim_apply_root_motion_delta(p);
}

void actor_held_combo_final_hit_tick(Object_s20 *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        FINISH_s20(p);
        actor_return_to_neutral(p);
        return;
    }
    if (!(p->models[0]->frame < 2.0f) && !p->count) {
        actor_spawn_held_attachment_effect(p, 36);
        p->count = p->count + 1;
    }
    anim_apply_root_motion_delta(p);
}

void actor_held_combo_dive_aim_tick(Object_s20 *p)
{
    float height, x, z, distance;
    anim_channels_update_playback(p);
    if (--p->wait != 0)
        return;
    height = p->pos.y - p->destination.y + -50.0f;
    if (p->hold_mode == 0 || height > 0.0f) {
        distance = math_signed_sqrt((x = p->pos.x - p->destination.x) * x +
                                    (z = p->pos.z - p->destination.z) * z);
        if (distance == 0.0f)
            distance = 0.00001f;
        p->rot.x = math_atan_angle16(height / distance);
        if (p->rot.x < 8192)
            p->rot.x = 8192;
        if (p->rot.x > 12743)
            p->rot.x = 12743;
        p->vel.y = -(math_sin_angle16(p->rot.x) * 24.7f);
        p->vel.x = math_sin_angle16(p->rot.y) * math_cos_angle16(p->rot.x) * 24.7f;
        p->vel.z = math_cos_angle16(p->rot.y) * math_cos_angle16(p->rot.x) * 24.7f;
        p->acc.z = 0.0f;
        p->acc.y = 0.0f;
        p->acc.x = 0.0f;
        p->rot.x -= 5461;
    } else {
        p->vel.y = -17.5f;
        p->acc.y = 0.0f;
        p->vel.x = math_sin_angle16(p->rot.y) * 17.5f;
        p->vel.z = math_cos_angle16(p->rot.y) * 17.5f;
    }
    p->fall = 180;
    ++p->step;
}

void actor_held_combo_dive_fall_tick(Object_s20 *p)
{
    anim_channels_update_playback(p);
    if (--p->fall == 0 || (!(p->vel.y > 0.0f) && actor_landing_check(p, 0, 0))) {
        if (p->hold_kind == 2) {
            actor_set_action(p, 13, 0);
        } else {
            FINISH_s20(p);
            actor_set_action(p, 6, 0);
        }
        return;
    }
    vector3_add_in_place(&p->pos, &p->vel);
}

void actor_held_combo_state_dispatch(Object_s20 *p)
{
    int r;
    switch (p->phase) {
    case 0:
        if ((r = actor_landing_check(p, 0, 0)) != 0 && r != 1) {
            p->land_state = 6;
            p->land_sub = 0;
            actor_set_action(p, 6, 0);
            return;
        }
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        switch (p->step) {
        case 0:
            actor_held_combo_first_hit_tick(p);
            break;
        case 1:
            actor_held_combo_second_hit_tick(p);
            break;
        case 2:
            actor_held_combo_final_hit_tick(p);
            break;
        }
        break;
    case 1:
        switch (p->step) {
        case 0:
            actor_held_combo_dive_aim_tick(p);
            break;
        case 1:
            actor_held_combo_dive_fall_tick(p);
            break;
        }
        break;
    }
}

void actor_held_swing_setdown_begin(Object_s20 *p)
{
    if (p->hold_mode != 2) {
        if (p->height > 0.0f) {
            actor_set_animation_pair(p, -1, 3, 3, -1, 3, 3);
            item_apply_owner_model_timing(p, p->target);
            actor_select_target_from_hold_pose(p, 6);
            item_enter_state_seven(p->target, p->id, 0);
            p->fall = 0;
            p->phase = 0;
        } else {
            actor_set_animation_pair(p, -1, 3, 7, -1, 3, 7);
            actor_select_target_from_hold_pose(p, 6);
            p->wait = 13;
            item_enter_state_seven(p->target, p->id, 1);
            p->phase = 1;
            p->step = 0;
        }
        p->hold_mode = 0;
    } else {
        if (p->height > 0.0f) {
            actor_set_animation_pair(p, -1, 3, 12, -1, 3, 12);
            item_apply_owner_model_timing(p, p->target);
            actor_select_target_from_hold_pose(p, 6);
            p->phase = 0;
        } else {
            actor_set_animation_pair(p, -1, 3, 13, -1, 3, 13);
            item_apply_owner_model_timing(p, p->target);
            actor_select_target_from_hold_pose(p, 6);
            p->phase = 1;
        }
        p->fall = 0;
        p->hold_mode = 2;
    }
}

void actor_held_swing_setdown_tick(Object_s20 *p)
{
    if (p->hold_mode == 0) {
        switch (p->phase) {
        case 0:
            actor_item_swing_tick(p);
            break;
        case 1:
            actor_item_pitched_step_dispatch(p);
            break;
        }
    } else {
        switch (p->phase) {
        case 0:
            actor_item_set_down_tick(p);
            break;
        case 1:
            actor_item_set_down_air_tick(p);
            break;
        }
    }
}

void actor_held_pending_attachment_spawn(Object_s20 *p)
{
    Attach_s20 *e;
    switch (p->pending) {
    default:
        break;
    case 0:
        break;
    case 1:
        if (actor_held_attachment_kinds[p->attach_kind].attach[0]) {
            e = &actor_held_attachment_effects[actor_held_attachment_kinds[p->attach_kind]
                                                   .attach[0]];
            if (!(p->models[0]->frame < (float)e->start)) {
                render_spawn_colored_owner_attachment(p->id, (char *)p->target + 100, p->target,
                                                      *effect_model_bank->list, e->end - e->start,
                                                      82, &e->from, &e->to, e->colour);
                p->pending = 0;
            }
        }
        break;
    case 2:
        if (actor_held_attachment_kinds[p->attach_kind].attach[1]) {
            e = &actor_held_attachment_effects[actor_held_attachment_kinds[p->attach_kind]
                                                   .attach[1]];
            if (!(p->models[0]->frame < (float)e->start)) {
                render_spawn_colored_owner_attachment(p->id, (char *)p->target + 100, p->target,
                                                      *effect_model_bank->list, e->end - e->start,
                                                      82, &e->from, &e->to, e->colour);
                p->pending = 0;
            }
        }
        break;
    }
}

void actor_begin_held_item_action(Object_s20 *p)
{
    p->action = 8;
    p->level = 1;
    p->turns = 0;
    if (actor_stick_held(p) && p->hold_mode == 2)
        p->rot.y = (int)((unsigned int)player_camera_headings[p->id].value +
                         (unsigned int)actor_stick_heading(p));
    actor_held_item_begin_handlers
        [item_definition_launch_classes[((ItemObject *)p->target)->item_kind].launch_class](p);
    p->group = item_definition_launch_classes[((ItemObject *)p->target)->item_kind].launch_class;
    if (collision_body_rising(p)) {
        if (actor_held_attachment_kinds[p->attach_kind].rising != 99)
            actor_install_indexed_timeline(p, actor_held_attachment_kinds[p->attach_kind].rising);
        p->pending = 1;
    } else {
        if (actor_held_attachment_kinds[p->attach_kind].falling != 99)
            actor_install_indexed_timeline(p, actor_held_attachment_kinds[p->attach_kind].falling);
        p->pending = 2;
    }
}

void actor_held_item_action_tick(Object_s20 *p)
{
    if (actor_update_animation_flags(p))
        return;
    if (p->hold_mode == 0 && p->turns) {
        p->turn = (unsigned short)(vec_heading_toward(&p->pos, &p->destination) - p->rot.y);
        if (p->turn & 0x8000)
            p->turn |= 0xffff0000;
        if (p->turns > 0)
            p->rot.y = (unsigned short)(p->rot.y + p->turn / p->turns);
        p->turns--;
    }
    p->level++;
    actor_held_item_tick_handlers[p->group](p);
    actor_held_pending_attachment_spawn(p);
}
#undef player_camera_headings
