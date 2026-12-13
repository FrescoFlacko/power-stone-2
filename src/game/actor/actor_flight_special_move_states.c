/* @unit 0c0a3058-0c0a5c50 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Section-local types carry a _sN suffix; calls across sections use K&R declarations. */
extern int actor_heading_to_goal_point();
extern int actor_snap_floor_height_ahead();
extern void actor_spawn_landing_surface_effect();
extern void actor_apply_run_table_velocity();
void actor_flight_pursuit_dispatch();
void actor_spin_dash_step_enter();
extern void effect_action26_homing_ring_spawn();
extern int vector3_add_in_place();
extern void vector3_subtract();
extern void actor_ballistic_hop_dispatch();
extern int actor_ballistic_leap_begin();
extern void actor_ballistic_leap_tick();
extern void actor_drain_gauge();
extern void actor_drop_brake_dispatch();
extern int actor_face_target_anim28_begin();
extern int actor_find_tagged_opponent();
extern int actor_find_tagged_opponent_b();
void actor_flight_buttons_steer();
void actor_flight_descend_land_tick();
void actor_flight_dive_launch_tick();
void actor_flight_landing_effect_wait();
void actor_flight_turn_to_command();
extern int actor_hop_leap_windup_begin();
extern void actor_hop_state_tick();
void actor_idle_move_tick();
void actor_idle_variant0_enter();
void actor_idle_variant1_enter();
void actor_idle_variant2_enter();
void actor_idle_variant3_enter();
void actor_idle_variant_dispatch();
extern void actor_integrate_fall_height();
extern int actor_item_pickup_face_begin();
void actor_jump_airborne_tick();
void actor_jump_fall_land_tick();
void actor_jump_launch_enter();
void actor_jump_launch_tick();
void actor_jump_rebound_tick();
extern int actor_landing_check();
void actor_lunge_move_enter();
void actor_lunge_move_tick();
void actor_move_state_enter();
void actor_move_state_tick();
extern void actor_pitched_launch_dispatch();
extern int actor_play_idle_anim_notify();
extern int actor_predicate_always_true();
void actor_pursuit_move_enter();
extern void actor_return_to_neutral();
void actor_scale_move_enter();
void actor_scale_move_tick();
extern int actor_select_player_animation();
extern void actor_set_action();
extern void actor_set_animation_pair();
void actor_set_mirrored_anim_pair();
void actor_state_dash_spin_move();
extern int actor_stick_heading();
void actor_stick_heading_step();
extern int actor_stick_held();
void actor_stick_velocity_update();
extern void actor_tumble_launch_dispatch();
extern int actor_turnaround_idle_notify();
extern void actor_turnaround_launch_dispatch();
extern void anim_apply_root_motion_delta();
extern unsigned char anim_channels_update_playback();
extern void camera_all_slots_start_shake();
extern int collision_body_rising();
extern void effect_action26_limb_group_spawn();
extern void effect_action26_pillar_storm_create();
extern void effect_fan_tables_build_spawn();
extern void effect_spawn_copy_id_vectors();
extern void effect_spawn_id_callback_vectors();
extern void float_remap_int_range(float *, float, float, float, int, int);
extern void heading_step_toward_angle();
extern int item_check_player_interaction();
extern int math_atan2_angle16(float, float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void player_env_cue_play_bank0();
extern int player_env_cue_play_bank2();
extern void player_palette_select_variant();
extern void player_voice_play();
extern void smoke_puff_spawn_at_position();
extern void smoke_puff_spawn_colored_single();
extern void smoke_puff_spawn_double_player_ring();
extern int smoke_puff_spawn_quad_burst();
extern void spawn_actor_spin_effect();
extern int vec_heading_toward();
/* ---- section 1: actor_flight_move_states.c ---- */
typedef struct CanonModel_s1 CanonModel_s1;
typedef struct CanonActor_s1 {
    unsigned char _l3p0[0x1];
    signed char player; /* +0x01 */
    unsigned char _l3p1[0x13];
    signed char phase; /* +0x15 */
    unsigned char _l3p2[0x6];
    short timer; /* +0x1C */
    short frame; /* +0x1E */
    unsigned char _l3p3[0x8];
    Vec3 position; /* +0x28 */
    Ang3 rotation; /* +0x34 */
    unsigned char _l3p4[0xC];
    Vec3 velocity; /* +0x4C */
    Vec3 acceleration; /* +0x58 */
    unsigned char _l3p5[0xB4];
    CanonModel_s1 *models[2]; /* +0x118 */
    unsigned char _l3p6[0x11];
    signed char hit_131; /* +0x131 */
    unsigned char _l3p6b[0x3];
    signed char effect; /* +0x135 */
    unsigned char _l3p7[0x35E6];
    signed char launch; /* +0x371C */
    unsigned char _l3p8[0x15];
    signed char move; /* +0x3732 */
    signed char kind_3733; /* +0x3733 */
    unsigned char _l3p9[0x2C];
    struct CanonActor_s1 *body_3760; /* +0x3760 */
    unsigned char _l3p10[0x4];
    struct CanonActor_s1 *target_3768; /* +0x3768 */
    unsigned char _l3p11[0x14];
    float body_distance; /* +0x3780 */
} CanonActor_s1;
typedef struct CanonMenu_Panel_s1 {
    unsigned char _l3p0[0x1];
    signed char tag; /* +0x01 */
    unsigned char _l3p1[0xFE];
    int second_scores[10]; /* +0x100 */
} CanonMenu_Panel_s1;
struct CanonModel_s1 {
    unsigned char _l3p0[0x8c];
    float frame; /* +0x8c */
    Vec3 velocity; /* +0x90 */
    Vec3 acc; /* +0x9C */
};
typedef struct CanonActor_GameState_s1 {
    unsigned char _l3p0[0x50];
    float unk_50; /* +0x50 */
    unsigned char _l3p1[0xAC];
    int scores_b_0; /* +0x100 */
    unsigned char _l3p2[0x8];
    int scores_b_3; /* +0x10C */
    unsigned char _l3p3[0x8];
    int scores_b_6; /* +0x118 */
} CanonActor_GameState_s1;
typedef struct {
    signed char tag, player;
    char pad2[54];
    int angle;
    char pad60[16];
    float vx, vy, vz;
    char pad88[0x42c - 88];
    unsigned short flags;
} Actor_s1;
typedef struct {
    union {
        int full;
        short half;
    } angle;
    char pad[756];
} Command_s1;
typedef Vec3 Vec3_s1;
typedef struct F1_Actor_s1 {
    signed char tag, player;
    char pad2[0x28 - 2];
    Vec3_s1 position;
    int pitch, heading;
    char pad3c[0x4c - 0x3c];
    Vec3_s1 velocity, acceleration;
    char pad64[0x168 - 0x64];
    float floor;
    char pad16c[0x42c - 0x16c];
    unsigned short buttons;
    char pad42e[0x3850 - 0x42e];
    int target_heading;
} F1_Actor_s1;
extern Vec3_s1 actor_zero_vector;
extern Vec3_s1 actor_unit_scale;
extern int actor_scale_move_key_frames[];
extern float actor_scale_move_primary_keys[], actor_scale_move_secondary_keys[];
extern float actor_jump_launch_vertical_motion[];
extern unsigned int game_frame_counter;
extern void (*const actor_idle_variant_enter_handlers[])(int);
extern Command_s1 player_camera_headings[];
void actor_set_mirrored_anim_pair(a4, a5, a6, a7) int a4;
int a5;
int a6;
int a7;
{
    actor_set_animation_pair(a4, a5, a6, a7, a5, a6, a7);
}
void actor_stick_velocity_update(e, speed) Actor_s1 *e;
float speed;
{
    if (e->flags & 0x3c00) {
        e->angle = player_camera_headings[e->player].angle.full + actor_stick_heading(e);
        e->vx = math_sin_angle16(e->angle) * speed;
        e->vz = math_cos_angle16(e->angle) * speed;
    } else {
        e->vx = 0.0f;
        e->vz = 0.0f;
    }
}
void actor_stick_heading_step(e) Actor_s1 *e;
{
    int delta =
        (unsigned short)(player_camera_headings[e->player].angle.half + actor_stick_heading(e));
    heading_step_toward_angle(&e->angle, delta, e->angle, 256);
}
void actor_flight_buttons_steer(p) F1_Actor_s1 *p;
{
    float step;
    int turn, mask;
    mask = 0xffff;
    turn = 0x300;
    if (p->buttons & 0x800) {
        p->heading += turn;
        p->heading &= mask;
    }
    if (p->buttons & 0x400) {
        p->heading -= turn;
        p->heading &= mask;
    }
    step = 4.0f;
    if (p->buttons & 0x2000) {
        if (p->acceleration.y + 500.0f > p->position.y) {
            p->position.y += step;
            p->velocity.y += step;
        }
    }
    if (p->buttons & 0x1000) {
        if (p->position.y > p->acceleration.y + -500.0f) {
            p->position.y -= step;
            if (p->floor > p->position.y)
                p->position.y = p->floor;
            p->velocity.y -= step;
        }
    }
}
void actor_flight_turn_to_command(p) F1_Actor_s1 *p;
{
    int delta, limit;
    if (actor_stick_held(p)) {
        p->target_heading =
            (unsigned short)(player_camera_headings[p->player].angle.half + actor_stick_heading(p));
        limit = 3640;
        delta = (unsigned short)(*(short *)&p->target_heading - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (delta <= -limit)
            p->heading -= limit;
        else if (delta >= limit)
            p->heading += limit;
        else
            p->heading += delta / 2;
        actor_apply_run_table_velocity(p);
    } else {
        p->velocity = actor_zero_vector;
        p->acceleration = actor_zero_vector;
    }
}
#define RESET_PAIR_s1(p)                                                                   \
    (p)->models[0]->acc.x = (p)->models[0]->acc.y = (p)->models[1]->acc.x =                \
        (p)->models[1]->acc.y = 1.0f;                                                      \
    (p)->models[0]->velocity.y = (p)->models[1]->velocity.y = (p)->models[0]->velocity.z = \
        (p)->models[1]->velocity.z = 1.0f
void actor_move_state_enter(int p)
{
    switch (((CanonActor_s1 *)p)->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_idle_variant_dispatch(p);
        break;
    case 2:
        actor_scale_move_enter(p);
        break;
    case 3:
        actor_lunge_move_enter(p);
        break;
    case 4:
        actor_pursuit_move_enter(p);
        break;
    case 5:
        actor_jump_launch_enter(p);
        break;
    case 6:
        actor_spin_dash_step_enter(p);
        break;
    case 7:
        actor_play_idle_anim_notify(p);
        break;
    case 8:
        actor_turnaround_idle_notify(p);
        break;
    case 9:
        actor_ballistic_leap_begin(p);
        break;
    case 12:
        actor_hop_leap_windup_begin(p);
        break;
    case 13:
        actor_item_pickup_face_begin(p);
        break;
    case 14:
        actor_face_target_anim28_begin(p);
        break;
    }
    RESET_PAIR_s1(((CanonActor_s1 *)p));
}
void actor_move_state_tick(int p)
{
    switch (((CanonActor_s1 *)p)->move) {
    case 0:
        actor_idle_move_tick(p);
        goto move;
    case 2:
        actor_scale_move_tick((CanonActor_GameState_s1 *)p);
        goto land;
    case 3:
        actor_lunge_move_tick(p);
        goto apply_motion;
    apply_motion:
        goto move;
    case 4:
        actor_hop_state_tick(p);
        goto land;
    case 5:
        actor_flight_pursuit_dispatch(p);
        goto land;
    case 6:
        actor_state_dash_spin_move(p);
    move:
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        goto land;
    case 7:
        actor_tumble_launch_dispatch(p);
        goto land;
    case 8:
        actor_turnaround_launch_dispatch(p);
        goto land;
    case 9:
        actor_ballistic_leap_tick(p);
        goto land;
    case 12:
        actor_ballistic_hop_dispatch(p);
        goto land;
    case 13:
        actor_drop_brake_dispatch(p);
        goto land;
    case 14:
        actor_pitched_launch_dispatch(p);
        goto land;
    }
land:
    if (actor_landing_check(p, 0, 0) == 2)
        actor_set_action(p, 6, 0);
}
void actor_idle_variant1_enter(int a4)
{
    actor_set_mirrored_anim_pair(a4, ((CanonActor_s1 *)a4)->player, 0x1, 0x1);
}
void actor_idle_variant0_enter(int a4)
{
    actor_set_mirrored_anim_pair(a4, ((CanonActor_s1 *)a4)->player, 0x1, 0x0);
}
void actor_idle_variant2_enter(int a4)
{
    *(unsigned short *)((a4 + 0x1C)) = 0x0;
    actor_set_mirrored_anim_pair(a4, ((((CanonActor_s1 *)(a4))->player)), 0x1, 0x2);
}
void actor_idle_variant3_enter(int a4)
{
    actor_set_mirrored_anim_pair(a4, ((CanonActor_s1 *)a4)->player, 0x1, 0x3);
}
void actor_idle_variant_dispatch(int a4)
{
    actor_idle_variant_enter_handlers[((CanonActor_s1 *)a4)->kind_3733](a4);
}
void actor_idle_move_tick(int p)
{
    CanonActor_s1 *actor = (CanonActor_s1 *)p;
    float frame;
    float speed;
    int cue;
    switch (actor->kind_3733) {
    case 0:
    case 1: {
        if (!(5.0f > actor->models[0]->frame) && !(actor->models[0]->frame > 21.0f)) {
            speed = 4.0f;
            actor->position.x += speed * math_sin_angle16(actor->rotation.y);
            actor->position.z += speed * math_cos_angle16(actor->rotation.y);
        }
        break;
    }
    case 2:
        if (actor->timer % 4 == 0)
            actor_select_player_animation(actor, 3);
        actor->timer++;
        break;
    case 3:
        cue = (int)actor->models[0]->frame;
        switch (cue) {
        case 15:
        case 36:
            player_env_cue_play_bank2(actor->player, actor->effect, 0);
            break;
        case 26:
        case 40:
            player_env_cue_play_bank2(actor->player, actor->effect, 1);
            break;
        }
        break;
    }
    goto update;
update:
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        actor->timer = 0;
    } else {
        goto advance;
    advance:
        anim_apply_root_motion_delta(actor);
        return;
    }
}
typedef struct {
    char pad[6];
    unsigned short flags;
} FlagModel_s1;
typedef ModelPart ScaleModel_s1;
void actor_scale_move_enter(int a4)
{
    int t6;
    register short mask = 31;
    int t7;
    float velocity;

    ((FlagModel_s1 *)((CanonMenu_Panel_s1 *)a4)->second_scores[0])->flags = mask;
    {
        ((ScaleModel_s1 *)((CanonMenu_Panel_s1 *)a4)->second_scores[0])->scale = actor_unit_scale;
    }
    ((FlagModel_s1 *)((CanonMenu_Panel_s1 *)a4)->second_scores[3])->flags = mask;
    {
        ((ScaleModel_s1 *)((CanonMenu_Panel_s1 *)a4)->second_scores[3])->scale = actor_unit_scale;
    }
    actor_set_mirrored_anim_pair(a4, ((((CanonMenu_Panel_s1 *)(a4))->tag)), 0x1, 0xB);
    velocity = 5.0f;
    t6 = (((CanonMenu_Panel_s1 *)(a4))->second_scores[6]);
    (((CanonModel_s1 *)(t6))->velocity.y) = (((CanonModel_s1 *)(t6))->velocity.z) = velocity;
    t7 = (((CanonMenu_Panel_s1 *)(a4))->second_scores[7]);
    (((CanonModel_s1 *)(t7))->velocity.z) = velocity;
    (((CanonModel_s1 *)(t7))->velocity.y) = velocity;
}
typedef struct {
    char pad[60];
    int first;
    char gap[8];
    int second;
} MotionSlots_s1;
void actor_scale_move_tick(CanonActor_GameState_s1 *p)
{
    float *scale2 = actor_scale_move_secondary_keys;
    float *scale1 = actor_scale_move_primary_keys;
    int *keys = actor_scale_move_key_frames;
    MotionSlots_s1 *slots = (MotionSlots_s1 *)((char *)p + 196);
    Vec3_s1 *node1 = &((ScaleModel_s1 *)slots->first)->scale;
    Vec3_s1 *node2 = &((ScaleModel_s1 **)((char *)slots + 72))[0]->scale;
    float *anim = &((ScaleModel_s1 *)p->scores_b_6)->scale.z;
    if (!(p->unk_50 > 0.0f) && actor_landing_check(p, 0, 0)) {
        ((ScaleModel_s1 *)p->scores_b_0)->scale = actor_unit_scale;
        ((ScaleModel_s1 *)p->scores_b_3)->scale = actor_unit_scale;
        actor_set_action(p, 6, 0);
        return;
    }
    if (game_frame_counter % 3 == 0)
        actor_select_player_animation(p, 12);
    if (!((float)keys[5] > *anim)) {
        *node1 = actor_unit_scale;
        *node2 = actor_unit_scale;
    } else if (!((float)keys[4] > *anim)) {
        float_remap_int_range(&node1->x, scale1[5], scale1[4], *anim, keys[5], keys[4]);
        node1->y = node1->z = node1->x;
        float_remap_int_range(&node2->x, scale2[5], scale2[4], *anim, keys[5], keys[4]);
        node2->y = node2->z = node2->x;
    } else if (!((float)keys[3] > *anim)) {
        float_remap_int_range(&node1->x, scale1[4], scale1[3], *anim, keys[4], keys[3]);
        node1->y = node1->z = node1->x;
        float_remap_int_range(&node2->x, scale2[4], scale2[3], *anim, keys[4], keys[3]);
        node2->y = node2->z = node2->x;
    } else if (!((float)keys[2] > *anim)) {
        float_remap_int_range(&node1->x, scale1[3], scale1[2], *anim, keys[3], keys[2]);
        node1->y = node1->z = node1->x;
        float_remap_int_range(&node2->x, scale2[3], scale2[2], *anim, keys[3], keys[2]);
        node2->y = node2->z = node2->x;
    } else if (!((float)keys[1] > *anim)) {
        float_remap_int_range(&node1->x, scale1[2], scale1[1], *anim, keys[2], keys[1]);
        node1->y = node1->z = node1->x;
        float_remap_int_range(&node2->x, scale2[2], scale2[1], *anim, keys[2], keys[1]);
        node2->y = node2->z = node2->x;
    } else if (!((float)keys[0] > *anim)) {
        float_remap_int_range(&node1->x, scale1[1], scale1[0], *anim, keys[1], keys[0]);
        node1->y = node1->z = node1->x;
        float_remap_int_range(&node2->x, scale2[1], scale2[0], *anim, keys[1], keys[0]);
        node2->y = node2->z = node2->x;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        *node1 = actor_unit_scale;
        *node2 = actor_unit_scale;
        actor_return_to_neutral(p);
        return;
    }
    vector3_add_in_place((char *)p + 40, (char *)p + 76);
    vector3_add_in_place((void *)((unsigned int)p + 76), (char *)p + 88);
}
void actor_lunge_move_enter(int a4)
{
    (((CanonActor_s1 *)(a4))->velocity.x) =
        ((math_sin_angle16(((((CanonActor_s1 *)(a4))->rotation.y)))) * 9.0f);
    (((CanonActor_s1 *)(a4))->velocity.y) = 0.0f;
    (((CanonActor_s1 *)(a4))->velocity.z) =
        ((math_cos_angle16(((((CanonActor_s1 *)(a4))->rotation.y)))) * 9.0f);
    (((CanonActor_s1 *)(a4))->acceleration.x) =
        ((-((math_sin_angle16(((((CanonActor_s1 *)(a4))->rotation.y)))) * 6.0f)) / 20.0f);
    (((CanonActor_s1 *)(a4))->acceleration.y) = 0.0f;
    (((CanonActor_s1 *)(a4))->acceleration.z) =
        ((-((math_cos_angle16(((((CanonActor_s1 *)(a4))->rotation.y)))) * 6.0f)) / 20.0f);
    *(unsigned short *)((a4 + 0x1C)) = 0x0;
    actor_set_mirrored_anim_pair(a4, ((((CanonActor_s1 *)(a4))->player)), 0x1, 0x8);
}
void actor_lunge_move_tick(int a4)
{
    CanonActor_s1 *actor = (CanonActor_s1 *)a4;
    float start = 7.0f;
    {
        if (!(start > actor->models[0]->frame) && !(actor->models[0]->frame > 36.0f)) {
            if (!(actor->models[0]->frame < 16.0f)) {
                vector3_add_in_place(&actor->position, &actor->velocity);
                vector3_add_in_place(&actor->velocity, &actor->acceleration);
            } else {
                vector3_add_in_place(&actor->position, &actor->velocity);
            }
        }
    }
    {
        if (!(start > actor->models[0]->frame) && !(actor->models[0]->frame > 29.0f) &&
            !(game_frame_counter & 3))
            smoke_puff_spawn_quad_burst(actor->player, &actor->position, 2);
    }
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    anim_apply_root_motion_delta(actor);
}
void actor_pursuit_move_enter(int p)
{
    int target = (int)((CanonActor_s1 *)p)->target_3768;
    if (target && item_check_player_interaction(target, 2, p)) {
        int bearing = (unsigned short)(actor_heading_to_goal_point(p) -
                                       vec_heading_toward(p + 40, target + 40));
        if (bearing & 0x8000)
            ((CanonActor_s1 *)p)->rotation.y = actor_heading_to_goal_point(p);
        else
            ((CanonActor_s1 *)p)->rotation.y = actor_heading_to_goal_point(p);
        actor_set_mirrored_anim_pair(p, (((CanonActor_s1 *)(p))->player), 1,
                                     (((CanonActor_s1 *)(p))->launch) ? 10 : 12);
        ((CanonActor_s1 *)p)->timer = 8;
    } else {
        actor_set_mirrored_anim_pair(p, (((CanonActor_s1 *)(p))->player), 1,
                                     (((CanonActor_s1 *)(p))->launch) ? 10 : 12);
        ((CanonActor_s1 *)p)->timer = 13;
    }
    (((CanonActor_s1 *)(p))->phase) = 0;
}
void actor_jump_launch_enter(int a4)
{
    float u0;

    u0 = 20.0f;
    if (((((CanonActor_s1 *)(a4))->launch)) != 0) {
        actor_set_mirrored_anim_pair(a4, ((((CanonActor_s1 *)(a4))->player)), 0x2, 0x11);
        *(Vec3_s1 *)((a4 + 0x4C)) = actor_zero_vector;
        *(Vec3_s1 *)((a4 + 0x58)) = actor_zero_vector;
        (((CanonActor_s1 *)(a4))->velocity.y) = u0;
    } else {
        actor_set_mirrored_anim_pair(a4, ((((CanonActor_s1 *)(a4))->player)), 0x2, 0x3);
        *(Vec3_s1 *)((a4 + 0x4C)) = actor_zero_vector;
        *(Vec3_s1 *)((a4 + 0x58)) = actor_zero_vector;
        (((CanonActor_s1 *)(a4))->velocity.y) = u0;
        (((CanonActor_s1 *)(a4))->acceleration.y) = (-2.799999952316284f);
    }
}
void actor_jump_launch_tick(a4) int a4;
{
    if ((unsigned char)anim_channels_update_playback(a4)) {
        ((CanonActor_s1 *)a4)->phase++;
        (((CanonActor_s1 *)(a4))->frame) = 0x0;
        (((CanonActor_s1 *)(a4))->velocity.y) = actor_jump_launch_vertical_motion[0];
        (((CanonActor_s1 *)(a4))->acceleration.y) = actor_jump_launch_vertical_motion[1];
        actor_set_mirrored_anim_pair(a4, ((((CanonActor_s1 *)(a4))->player)), 0x2, 0x4);
        RESET_PAIR_s1(((CanonActor_s1 *)a4));
    }
    vector3_add_in_place((a4 + 0x28), (a4 + 0x4C));
    vector3_add_in_place((char *)a4 + 0x4C, (char *)a4 + 0x58);
}
#define PULL_TO_BODY_s1(a, k)                                                                    \
    if (collision_body_rising((a)->body_3760) && (a)->position.y > (a)->body_3760->position.y && \
        (a)->body_distance < 200.0f) {                                                           \
        (a)->position.x += ((a)->body_3760->position.x - (a)->position.x) / (k);                 \
        (a)->position.z += ((a)->body_3760->position.z - (a)->position.z) / (k);                 \
    }
void actor_jump_airborne_tick(a) CanonActor_s1 *a;
{
    int result;
    if (++a->frame == 10)
        player_env_cue_play_bank0(a->player, a->effect);
    PULL_TO_BODY_s1(a, 6.0f) if (a->hit_131 && actor_find_tagged_opponent_b(a))
    {
        a->phase++;
        actor_set_mirrored_anim_pair((int)a, a->player, 2, 5);
        return;
    }
    if ((result = actor_landing_check(a, 0, 0)) != 0) {
        if (result == 2) {
            actor_set_action(a, 6, 0);
            return;
        }
        a->phase = 5;
        actor_set_mirrored_anim_pair((int)a, a->player, 2, 7);
        RESET_PAIR_s1(a);
        actor_spawn_landing_surface_effect(a);
        return;
    }
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}
void actor_jump_rebound_tick(a) CanonActor_s1 *a;
{
    float k = 6.0f;
    int result;
    PULL_TO_BODY_s1(a, k) if (a->models[0]->frame < 42.0f)
    {
        anim_channels_update_playback(a);
        anim_apply_root_motion_delta(a);
    }
    else
    {
        vector3_add_in_place(&a->position, &a->velocity);
        vector3_add_in_place(&a->velocity, &a->acceleration);
    }
    if (a->hit_131 && actor_find_tagged_opponent_b(a)) {
        a->phase++;
        actor_set_mirrored_anim_pair((int)a, a->player, 2, 6);
        a->velocity.x = -(math_sin_angle16(a->rotation.y) * k);
        a->velocity.z = -(math_cos_angle16(a->rotation.y) * k);
        a->acceleration.x = a->acceleration.z = 0.0f;
        a->velocity.y = 30.0f;
        a->acceleration.y = -1.8f;
        return;
    }
    if (a->velocity.y < 0.0f && (result = actor_landing_check(a, 0, 0)) != 0) {
        if (result == 2) {
            actor_set_action(a, 6, 0);
            return;
        }
        a->phase = 5;
        actor_set_mirrored_anim_pair((int)a, a->player, 2, 7);
        actor_spawn_landing_surface_effect(a);
    }
}
void actor_jump_fall_land_tick(a) CanonActor_s1 *a;
{
    if (a->velocity.y < 0.0f && actor_landing_check(a, 0, 0)) {
        a->phase = 5;
        actor_set_mirrored_anim_pair((int)a, a->player, 2, 8);
        RESET_PAIR_s1(a);
        player_env_cue_play_bank0(a->player, a->effect);
        actor_spawn_landing_surface_effect(a);
        return;
    }
    if ((unsigned char)anim_channels_update_playback(a)) {
        a->phase++;
        return;
    }
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    anim_apply_root_motion_delta(a);
}
/* ---- section 2: actor_flight_landing_states.c ---- */
typedef Vec3 Vec3_s2;
typedef ModelBlend Model_s2;
typedef struct Actor_s2 {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[0x28 - 0x16];
    Vec3_s2 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3_s2 velocity, acceleration;
    char pad64[180];
    Model_s2 *models[2];
    char pad120[21];
    signed char effect;
} Actor_s2;

void actor_flight_descend_land_tick(p) Actor_s2 *p;
{
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        p->phase++;
        actor_set_mirrored_anim_pair(p, p->player, 2, 8);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_spawn_landing_surface_effect(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_flight_landing_effect_wait(p) Actor_s2 *p;
{
    int frame;

    frame = (int)p->models[0]->frame;
    switch (frame) {
    case 0:
        player_env_cue_play_bank0(p->player, p->effect);
        break;
    }
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_flight_dive_launch_tick(p) Actor_s2 *p;
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->phase++;
        p->velocity.y = -25.0f;
        p->acceleration.y = -1.5f;
        actor_set_mirrored_anim_pair(p, p->player, 2, 18);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
/* ---- section 3: s3b.c ---- */
/* Airborne pursuit: a hit records the attacker and clamps height; landing plays animation 21. */
typedef ModelBlend Model_s3;
typedef struct Actor_s3 {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[8];
    short attacker, reset;
    char pad22[6];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model_s3 *models[2];
    char pad120[17];
    signed char hit;
    char pad132[3];
    signed char effect;
    char pad136[0x168 - 0x136];
    float height_limit;
    char pad16c[0x371c - 0x16c];
    signed char launch;
    char pad371d[0x3760 - 0x371d];
    struct Actor_s3 *target;
    char pad3764[0x3780 - 0x3764];
    float range;
    char pad3784[0x3938 - 0x3784];
} Actor_s3;
extern Actor_s3 player_table[];
extern float stage_fall_out_y;

void actor_pursue_hit_or_land(Actor_s3 *p)
{
    int landing;
    float limit;
    anim_channels_update_playback(p);
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->phase++;
        p->attacker = actor_find_tagged_opponent(p) - 1;
        actor_set_mirrored_anim_pair(p, p->player, 2, 19);
        limit = stage_fall_out_y;
        if (p->height_limit > limit && player_table[p->attacker].height_limit > limit)
            p->position.y = p->height_limit < player_table[p->attacker].height_limit
                                ? p->height_limit
                                : player_table[p->attacker].height_limit;
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        return;
    }
    if ((landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        player_env_cue_play_bank0(p->player, p->effect);
        actor_set_animation_pair(p, p->player, 2, 21, p->player, 2, 21);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        smoke_puff_spawn_at_position(p->player, &p->position, 1);
        p->phase = 4;
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_turn_toward_attacker(Actor_s3 *p)
{
    Vec3 d;
    vector3_subtract(&d, &player_table[p->attacker].position, &p->position);
    p->heading = math_atan2_angle16(d.x, d.z);
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 2, 20, p->player, 2, 20);
        p->reset = 0;
    }
}

void actor_face_attacker_burst_tick(Actor_s3 *p)
{
    Vec3 delta;
    vector3_subtract(&delta, &player_table[p->attacker].position, &p->position);
    p->heading = math_atan2_angle16(delta.x, delta.z);
    if (p->models[0]->frame <= 16.0f) {
        if ((int)p->models[0]->frame % 8 == 0) {
            player_voice_play(p, 32);
            effect_spawn_copy_id_vectors(p->player, &p->position, &p->pitch, p->reset);
            p->reset++;
        }
    }
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_anim_end_return_neutral(Actor_s3 *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_flight_pursuit_dispatch(p) Actor_s3 *p;
{
    if (p->launch) {
        switch (p->phase) {
        case 0:
            actor_flight_dive_launch_tick(p);
            break;
        case 1:
            actor_pursue_hit_or_land(p);
            break;
        case 2:
            actor_turn_toward_attacker(p);
            break;
        case 3:
            actor_face_attacker_burst_tick(p);
            break;
        case 4:
            actor_anim_end_return_neutral(p);
            break;
        }
    } else {
        switch (p->phase) {
        case 0:
            actor_jump_launch_tick(p);
            break;
        case 1:
            actor_jump_airborne_tick(p);
            break;
        case 2:
            actor_jump_rebound_tick(p);
            break;
        case 3:
            actor_jump_fall_land_tick(p);
            break;
        case 4:
            actor_flight_descend_land_tick(p);
            break;
        case 5:
            actor_flight_landing_effect_wait(p);
            break;
        }
    }
}
/* ---- section 4: s5.c ---- */
typedef Vec3 Vec3_s4;
typedef struct Object_s4 {
    signed char flags, id;
    char pad2[26];
    short timer, timer2;
    char pad32[8];
    Vec3_s4 pos;
    int ax, angle, az;
    char pad64[14038];
    signed char mode;
    char pad14103[28];
    signed char submode;
} Object_s4;
/* manual: typed compound vector-component updates reproduce the original fused multiply-add operations */
void actor_spin_dash_step_enter(o) Object_s4 *o;
{
    if (o->mode == 7 && o->submode == 2) {
        o->pos.x += 80.0f * math_sin_angle16(o->angle);
        o->pos.z += 80.0f * math_cos_angle16(o->angle);
    }
    o->timer = 0;
    o->timer2 = 0;
    actor_select_player_animation(o, 5);
    actor_set_mirrored_anim_pair(o, o->id, 1, 6);
}
/* ---- section 5: g_Bb_r_b.c ---- */
typedef Vec3 Vec3_s5;

typedef ModelBlend Part_s5;

typedef struct {
    int cam_yaw;
    char pad4[756];
} PlayerCam_s5;

typedef struct {
    signed char flags;
    signed char id;
    char pad2[19];
    signed char state;
    signed char phase;
    char pad23[5];
    short timer;
    short timer2;
    short wave_angle;
    char pad34[6];
    Vec3_s5 pos;
    int rx;
    int angle;
    int rz;
    char pad64[12];
    Vec3_s5 vel;
    Vec3_s5 acc;
    char pad100[180];
    Part_s5 *parts[2];
    char pad288[21];
    signed char sfx_id;
    char pad310[50];
    float ground_y;
    char pad364[704];
    unsigned short pad_flags;
    char pad1070[0x3716 - 0x42e];
    signed char variant;
    char pad3717[5];
    signed char alt_pose;
    char pad371d[0x375a - 0x371d];
    signed char mode;
    char pad375b[0x37b8 - 0x375b];
    float f37b8;
    char pad14268[148];
    union {
        int full;
        short half;
    } heading2;
    char pad3854[0x38f8 - 0x3854];
    int use_count;
} Actor_s5;

#define player_camera_headings ((PlayerCam_s5 *)player_camera_headings)
#define actor_zero_vector (*(Vec3_s5 *)&actor_zero_vector)
extern float actor_dash_spin_move_params[];
extern int actor_flight_special_durations[];

extern const char actor_special_variant_query_a[];
extern const char actor_special_variant_query_b[];

#define FRONT_NODES_s5(o, v)                                   \
    do {                                                       \
        (o)->parts[0]->blend94 = (o)->parts[0]->blend98 = (v); \
        (o)->parts[1]->blend94 = (o)->parts[1]->blend98 = (v); \
    } while (0)

#define RESET_NODES_s5(o, v)                                                       \
    do {                                                                           \
        (o)->parts[0]->blend9c = (o)->parts[0]->blenda0 = (o)->parts[1]->blend9c = \
            (o)->parts[1]->blenda0 = (v);                                          \
        (o)->parts[0]->blend94 = (o)->parts[1]->blend94 = (o)->parts[0]->blend98 = \
            (o)->parts[1]->blend98 = (v);                                          \
    } while (0)

void actor_state_dash_spin_move(o) Actor_s5 *o;
{
    int i;
    if (o->pad_flags & 0x3c00) {
        o->heading2.full = player_camera_headings[o->id].cam_yaw + actor_stick_heading(o);
        o->vel.x = math_sin_angle16(o->heading2.full) * actor_dash_spin_move_params[1];
        o->vel.z = math_cos_angle16(o->heading2.full) * actor_dash_spin_move_params[1];
    } else {
        o->vel.x = math_sin_angle16(o->angle) * actor_dash_spin_move_params[1];
        o->vel.z = math_cos_angle16(o->angle) * actor_dash_spin_move_params[1];
    }
    if (o->parts[0]->frame >= 12.0f && o->parts[0]->frame <= 30.0f) {
        if (o->timer % 8 == 0)
            actor_select_player_animation(o, 5);
    }
    i = (int)o->parts[0]->frame;
    if (i == 30)
        actor_select_player_animation(o, 6);
    if (anim_channels_update_playback(o)) {
        o->vel = actor_zero_vector;
        o->acc = actor_zero_vector;
        actor_return_to_neutral(o);
        return;
    }
    if (o->parts[0]->frame >= 16.0f && o->parts[0]->frame <= 42.0f) {
        i = (int)o->parts[0]->frame;
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        if (i % 8 == 0)
            smoke_puff_spawn_colored_single(o->id, &o->pos);
    }
    o->timer++;
    anim_apply_root_motion_delta(o);
}

void actor_state_spin_flight_attack(Actor_s5 *o)
{
    int f;
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
        actor_set_mirrored_anim_pair(o, o->id, 1, 17);
        FRONT_NODES_s5(o, 5.0f);
    case 1:
        anim_channels_update_playback(o);
        if (++o->timer == 22) {
            o->state++;
            o->timer = 0;
            player_voice_play(o, 10);
            actor_drain_gauge(o, 1);
            spawn_actor_spin_effect(o->id);
        }
        break;
    case 2:
        anim_channels_update_playback(o);
        actor_flight_turn_to_command(o);
        vector3_add_in_place(&o->pos, &o->vel);
        vector3_add_in_place(&o->vel, &o->acc);
        o->angle += 0x200;
        player_palette_select_variant(o);
        if (++o->timer > actor_flight_special_durations[0]) {
            actor_return_to_neutral(o);
            FRONT_NODES_s5(o, 8.0f);
        }
        break;
    case 3:
        f = (int)o->parts[0]->frame;
        if (f == 25)
            player_env_cue_play_bank0(o->id, o->sfx_id);
        if (anim_channels_update_playback(o))
            o->state++;
        break;
    case 4:
        o->state++;
        actor_set_mirrored_anim_pair(o, -1, 4, 53);
        if (o->f37b8 <= 0.0f) {
            o->pos.x += math_sin_angle16(o->angle) * actor_dash_spin_move_params[2];
            o->pos.z += math_cos_angle16(o->angle) * actor_dash_spin_move_params[2];
        } else {
            o->pos.x += math_sin_angle16(o->angle) * actor_dash_spin_move_params[3];
            o->pos.z += math_cos_angle16(o->angle) * actor_dash_spin_move_params[3];
        }
        RESET_NODES_s5(o, 1.0f);
        anim_channels_update_playback(o);
        break;
    default:
        actor_set_action(o, 14, 0);
        RESET_NODES_s5(o, 1.0f);
        break;
    }
}

void actor_state_pillar_storm_flight(Actor_s5 *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 0;
        o->timer2 = 0;
        actor_set_mirrored_anim_pair(o, o->id, 1, 19);
        FRONT_NODES_s5(o, 5.0f);
        o->vel = actor_zero_vector;
        if (o->ground_y + 300.0f > o->pos.y)
            o->vel.y = o->ground_y + 300.0f;
        else
            o->vel.y = o->pos.y;
        o->acc = actor_zero_vector;
        break;
    case 1:
        o->timer++;
        o->pos.y = (o->vel.y - o->pos.y) * o->parts[0]->frame / 53.0f + o->pos.y;
        anim_channels_update_playback(o);
        if (o->parts[0]->frame >= 53.0f) {
            o->state++;
            o->vel = actor_zero_vector;
            actor_drain_gauge(o, 1);
            effect_action26_pillar_storm_create(o->id);
            effect_action26_limb_group_spawn(o->id);
            player_voice_play(o, 10);
        }
        break;
    case 2:
        o->timer++;
        if (o->timer2 == 0) {
            if (o->pos.y >= o->ground_y + 60.0f && o->pos.y <= o->ground_y + -60.0f) {
                o->timer2 = 10;
                o->vel.y = o->pos.y;
                o->acc.y = o->ground_y - o->pos.y + 300.0f;
            }
        } else if (--o->timer2 > 0) {
            o->pos.y = o->vel.y + o->acc.y * (float)(10 - o->timer2) / 10.0f;
        }
        actor_stick_velocity_update(o, 7.0f);
        o->pos.x += o->vel.x;
        o->pos.z += o->vel.z;
        o->pos.y += math_sin_angle16(++o->wave_angle << 11) * 5.0f;
        anim_channels_update_playback(o);
        player_palette_select_variant(o);
        if (o->timer > actor_flight_special_durations[1]) {
            o->state++;
            actor_set_mirrored_anim_pair(o, o->id, 1, 20);
            RESET_NODES_s5(o, 1.0f);
            break;
        }
        return;
    case 3:
        o->state++;
        actor_set_mirrored_anim_pair(o, o->id, 1, 20);
        RESET_NODES_s5(o, 1.0f);
        break;
    case 4:
        anim_channels_update_playback(o);
        if (o->parts[0]->frame >= 33.0f) {
            o->state++;
            o->vel.y = -13.5f;
            o->acc.y = -2.0f;
        }
        break;
    case 5:
        anim_channels_update_playback(o);
        if (o->vel.y <= 0.0f && actor_landing_check(o, 0, 0)) {
            o->state++;
            actor_set_mirrored_anim_pair(o, -1, 4, 42);
            player_env_cue_play_bank0(o->id, o->sfx_id);
            smoke_puff_spawn_double_player_ring(o->id, &o->pos);
            return;
        }
        vector3_add_in_place(&o->pos, &o->vel);
        vector3_add_in_place(&o->vel, &o->acc);
        break;
    case 6:
        if (anim_channels_update_playback(o))
            actor_set_action(o, 14, 0);
        break;
    }
}

void actor_spawn_lateral_smoke_bursts(Actor_s5 *o)
{
    Vec3_s5 effect;

    effect = o->pos;
    effect.x += 40.0f * math_sin_angle16(o->angle + 0x4000);
    effect.z += 40.0f * math_cos_angle16(o->angle + 0x4000);
    smoke_puff_spawn_quad_burst(o->id, &effect, 2);

    effect = o->pos;
    effect.x += 40.0f * math_sin_angle16(o->angle - 0x4000);
    effect.z += 40.0f * math_cos_angle16(o->angle - 0x4000);
    smoke_puff_spawn_quad_burst(o->id, &effect, 2);
}

void actor_special23_steer_flight_states(Actor_s5 *o)
{
    int *uses = &o->use_count;
    int frame;
    switch (o->state) {
    case 0:
        o->state++;
        effect_spawn_id_callback_vectors(o->id, &o->pos, &o->rx);
        actor_drain_gauge(o, 0);
        (*uses)++;
        if (*uses == 1)
            player_voice_play(o, 10);
        actor_set_mirrored_anim_pair(o, o->id, 1, 23);
        FRONT_NODES_s5(o, 5.0f);
        actor_flight_turn_to_command(o);
        vector3_add_in_place(&o->pos, &o->vel);
        vector3_add_in_place(&o->vel, &o->acc);
        break;
    case 1:
        frame = (int)o->parts[0]->frame;
        if (frame == 5)
            player_voice_play(o, 32);
        actor_flight_turn_to_command(o);
        vector3_add_in_place(&o->pos, &o->vel);
        vector3_add_in_place(&o->vel, &o->acc);
        if (!(game_frame_counter & 1))
            actor_spawn_lateral_smoke_bursts(o);
        if (anim_channels_update_playback(o))
            o->state++;
        break;
    case 2:
        if (actor_stick_held(o)) {
            actor_set_action(o, 1, 1);
            FRONT_NODES_s5(o, 5.0f);
        } else {
            actor_return_to_neutral(o);
            FRONT_NODES_s5(o, 9.0f);
        }
        break;
    }
}

void actor_special23_ground_states(Actor_s5 *o)
{
    int *uses = &o->use_count;
    int frame;
    switch (o->state) {
    case 0:
        o->state++;
        effect_spawn_id_callback_vectors(o->id, &o->pos, &o->rx);
        actor_drain_gauge(o, 0);
        (*uses)++;
        if (*uses == 1)
            player_voice_play(o, 10);
        actor_set_mirrored_anim_pair(o, o->id, 1, 23);
        FRONT_NODES_s5(o, 5.0f);
        break;
    case 1:
        frame = (int)o->parts[0]->frame;
        if (frame == 5)
            player_voice_play(o, 32);
        if (anim_channels_update_playback(o))
            o->state++;
        break;
    case 2:
        actor_return_to_neutral(o);
        FRONT_NODES_s5(o, 9.0f);
        break;
    }
}

void actor_special21_hop_states(Actor_s5 *o)
{
    int *uses = &o->use_count;
    int frame;
    switch (o->state) {
    case 0:
        o->state++;
        effect_spawn_id_callback_vectors(o->id, &o->pos, &o->rx);
        actor_drain_gauge(o, 0);
        (*uses)++;
        if (*uses == 1)
            player_voice_play(o, 10);
        actor_set_mirrored_anim_pair(o, o->id, 1, 21);
        FRONT_NODES_s5(o, 5.0f);
        o->vel = actor_zero_vector;
        o->vel.y = 15.0f;
        o->acc = actor_zero_vector;
        o->acc.y = -2.0f;
        vector3_add_in_place(&o->pos, &o->vel);
        vector3_add_in_place(&o->vel, &o->acc);
        break;
    case 1:
        frame = (int)o->parts[0]->frame;
        if (frame == 5)
            player_voice_play(o, 32);
        vector3_add_in_place(&o->pos, &o->vel);
        vector3_add_in_place(&o->vel, &o->acc);
        if (o->vel.y <= 0.0f && actor_landing_check(o, 0, 0)) {
            o->state++;
            smoke_puff_spawn_at_position(o->id, &o->pos, 1);
            return;
        }
        if (anim_channels_update_playback(o))
            o->state++;
        break;
    case 2:
        actor_return_to_neutral(o);
        FRONT_NODES_s5(o, 9.0f);
        break;
    }
}

void actor_special22_states(Actor_s5 *o)
{
    int *uses = &o->use_count;
    int frame;
    switch (o->state) {
    case 0:
        o->state++;
        effect_spawn_id_callback_vectors(o->id, &o->pos, &o->rx);
        actor_drain_gauge(o, 0);
        (*uses)++;
        if (*uses == 1)
            player_voice_play(o, 10);
        actor_set_mirrored_anim_pair(o, o->id, 1, 22);
        FRONT_NODES_s5(o, 5.0f);
        break;
    case 1:
        frame = (int)o->parts[0]->frame;
        if (frame == 5)
            player_voice_play(o, 32);
        if (anim_channels_update_playback(o))
            o->state++;
        break;
    case 2:
        actor_return_to_neutral(o);
        FRONT_NODES_s5(o, 9.0f);
        break;
    }
}

void actor_special_variant_dispatch(Actor_s5 *o)
{
    switch (o->variant) {
    case 1:
        actor_special23_steer_flight_states(o);
        break;
    case 2:
        actor_special23_ground_states(o);
        break;
    case 5:
        actor_special21_hop_states(o);
        break;
    default:
        actor_special22_states(o);
        break;
    }
}

void actor_special14_turn_fan_states(Actor_s5 *o)
{
    int d;
    int frame;
    switch (o->state) {
    case 0:
        o->state++;
        actor_set_mirrored_anim_pair(o, o->id, 1, 14);
        RESET_NODES_s5(o, 1.0f);
        o->timer = 0;
        o->timer2 = 4;
        o->heading2.full = actor_heading_to_goal_point(o);
        break;
    case 1:
        if (o->timer2 >= 0) {
            d = (unsigned short)(o->heading2.half - o->angle);
            if (d & 0x8000)
                d |= 0xffff0000;
            o->angle = (unsigned short)(o->angle + d / o->timer2);
            o->timer2--;
        }
        if (o->timer == 4) {
            actor_drain_gauge(o, 2);
            effect_fan_tables_build_spawn(o);
        }
        anim_channels_update_playback(o);
        frame = (int)o->parts[0]->frame;
        if (frame == 30)
            player_voice_play(o, 11);
        actor_stick_heading_step(o);
        if (++o->timer > actor_flight_special_durations[2]) {
            o->state++;
            actor_return_to_neutral(o);
            FRONT_NODES_s5(o, 8.0f);
        }
        break;
    case 2:
        o->state++;
        actor_set_mirrored_anim_pair(o, o->id, 1, 18);
    case 3:
        if (anim_channels_update_playback(o)) {
            o->state++;
            o->timer = 0;
        }
        break;
    case 4:
        if (++o->timer > 10) {
            o->state++;
            actor_set_mirrored_anim_pair(o, -1, 4, 55);
            o->pos.x += math_sin_angle16(o->angle) * 45.0f;
            o->pos.z += math_cos_angle16(o->angle) * 45.0f;
            FRONT_NODES_s5(o, 4.0f);
            anim_channels_update_playback(o);
        }
        break;
    case 5:
        if (anim_channels_update_playback(o))
            actor_return_to_neutral(o);
        break;
    }
}

void actor_special15_hover_steer_states(Actor_s5 *o)
{
    int d;
    switch (o->state) {
    case 0:
        o->state++;
        actor_set_mirrored_anim_pair(o, o->id, 1, 15);
        RESET_NODES_s5(o, 1.0f);
        o->timer = 0;
        o->timer2 = 4;
        o->heading2.full = actor_heading_to_goal_point(o);
        o->vel.y = o->pos.y;
        o->acc = o->pos;
        break;
    case 1:
        actor_flight_buttons_steer(o);
        if (o->timer2 >= 0) {
            d = (unsigned short)(o->heading2.half - o->angle);
            if (d & 0x8000)
                d |= 0xffff0000;
            o->angle = (unsigned short)(o->angle + d / o->timer2);
            o->timer2--;
        }
        if (o->timer == 4) {
            actor_drain_gauge(o, 2);
            effect_action26_homing_ring_spawn(o);
        }
        anim_channels_update_playback(o);
        if (++o->timer == 180) {
            o->state++;
            o->vel = actor_zero_vector;
            o->acc = actor_zero_vector;
            actor_set_mirrored_anim_pair(o, o->id, 1, 20);
            RESET_NODES_s5(o, 1.0f);
        }
        break;
    case 2:
        anim_channels_update_playback(o);
        if (o->parts[0]->frame >= 33.0f) {
            o->state++;
            o->vel.y = -13.5f;
            o->acc.y = -2.0f;
        }
        break;
    case 3:
        anim_channels_update_playback(o);
        if (o->vel.y <= 0.0f && actor_landing_check(o, 0, 0)) {
            o->state++;
            actor_set_mirrored_anim_pair(o, -1, 4, 42);
            smoke_puff_spawn_double_player_ring(o->id, &o->pos);
            player_env_cue_play_bank0(o->id, o->sfx_id);
            return;
        }
        vector3_add_in_place(&o->pos, &o->vel);
        vector3_add_in_place(&o->vel, &o->acc);
        break;
    case 4:
        if (anim_channels_update_playback(o))
            actor_set_action(o, 14, 0);
        break;
    }
}

void actor_flight_special_mode_dispatch(Actor_s5 *o)
{
    switch (o->mode) {
    case 0:
        actor_special_variant_dispatch(o);
        break;
    case 1:
        actor_special14_turn_fan_states(o);
        break;
    case 2:
        actor_state_spin_flight_attack(o);
        break;
    case 3:
        actor_special_variant_dispatch(o);
        break;
    case 4:
        actor_special15_hover_steer_states(o);
        break;
    case 5:
        actor_state_pillar_storm_flight(o);
        break;
    }
}

void actor_pose6_16_enter(Actor_s5 *o)
{
    actor_set_mirrored_anim_pair(o, o->id, 6, 16);
    RESET_NODES_s5(o, 1.0f);
    o->phase++;
}

void actor_pose_anim_end_advance(Actor_s5 *o)
{
    if (anim_channels_update_playback(o))
        o->state++;
}

void actor_pose6_9_enter(Actor_s5 *o)
{
    actor_set_mirrored_anim_pair(o, o->id, 6, 9);
    RESET_NODES_s5(o, 1.0f);
    o->phase++;
}

void actor_pose_alt_anim_end_advance(Actor_s5 *o)
{
    if (anim_channels_update_playback(o))
        o->state++;
}

void actor_pose6_dispatch(Actor_s5 *o)
{
    if (o->alt_pose) {
        switch (o->phase) {
        case 0:
            actor_pose6_9_enter(o);
            break;
        case 1:
            actor_pose_alt_anim_end_advance(o);
            break;
        }
    } else {
        switch (o->phase) {
        case 0:
            actor_pose6_16_enter(o);
            break;
        case 1:
            actor_pose_anim_end_advance(o);
            break;
        }
    }
}

int actor_choose_special_variant(Actor_s5 *o)
{
    if (actor_predicate_always_true(o, actor_special_variant_query_b))
        return 1;
    if (actor_predicate_always_true(o, actor_special_variant_query_a))
        return 0;
    return 99;
}
#undef actor_zero_vector
#undef player_camera_headings
