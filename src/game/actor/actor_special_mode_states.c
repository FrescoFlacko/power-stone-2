/* @unit 0c0a8a7c-0c0aa974 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_effect.h"
#include "ps2_actor.h"
#include "ps2_camera.h"
typedef struct {
    char bytes[120];
} MotionSet_g;
typedef FighterBlock PlayerSlot_g;
extern char actor_target_search_table[];
#define actor_target_search_table ((MotionSet_g *)actor_target_search_table) /* this unit's view */
extern char actor_anim22_leap_target_query[];
extern GamePlayer player_table[];
extern unsigned int game_frame_counter;
extern int game_scene_0c241c20[];
extern void (*const actor_airborne_mode_handlers[])(void *);
extern unsigned char anim_channels_update_playback(void *);
extern void actor_set_animation_pair();
extern void player_sfx_play_footstep_variant(int, int);
extern int actor_select_nearest_target(void *, void *);
extern int actor_select_nearest_opponent(void *, void *);
extern int actor_heading_to_goal_point(void *);
extern void actor_push_along_heading(void *, float, signed char);
extern int actor_snap_floor_height_ahead(void *);
extern int actor_landing_check(void *, int, int);
extern void actor_return_to_neutral(void *);
extern void smoke_puff_spawn_colored_single(int, void *);
extern void vector3_add_in_place(void *, void *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_anchor_beam_spawn(void *, int);
extern void camera_all_slots_apply_shake(int);
extern void actor_spawn_heavy_landing_effect(void *);
extern void actor_launch_ballistic_to_target(void *, float, float, float, float);
extern void actor_launch_ballistic_to_actor(void *, float, float, float, float);
extern int vec_heading_toward(void *, void *);
extern void player_voice_play(void *, int);
extern int actor_find_tagged_opponent_b(void *);
extern int actor_check_tagged_opponent_grab(void *);
extern void actor_set_action(void *, int, int);
extern void actor_spawn_landing_surface_effect(void *);
extern void actor_hop_leap_dispatch(void *);
extern int actor_align_position_to_pole(int, float);
extern void actor_hop_settle_tick(void *);
extern void actor_hop_state_tick(void *);
extern void actor_launch_fall_dispatch(void *);
extern void actor_start_launch_fall(void *);
extern void actor_integrate_fall_height(void *);
extern void actor_air_combo_dispatch(void *);
extern void actor_turn_or_grab_dispatch(void *);
extern void actor_pitched_launch_dispatch(void *);
extern void actor_drain_gauge(void *, int);
extern void effect_spawn_angled_launch_part(void *, int, int);
extern void effect_spawn_hand_burst(void *, int);

#define Actor Actor_s0
#define Model Model_s0
#define MotionSet MotionSet_s0
#define PlayerSlot PlayerSlot_s0
#define Limb Limb_s0
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag;
    signed char player; /* 0x01 */
    signed char kind; /* 0x02 */
    char pad_3[18];
    signed char phase; /* 0x15 */
    signed char step; /* 0x16 */
    signed char sub; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short brake; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[4];
    Vec3 position; /* 0x28 */
    int pitch; /* 0x34 */
    int heading; /* 0x38 */
    int spin; /* 0x3c */
    char pad_40[12];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Model *models[2]; /* 0x118 */
    char pad_120[0x446 - 0x120];
    signed char flag446; /* 0x446 */
    signed char flag447; /* 0x447 */
    char pad_448[0x1650 - 0x448];
    int spin_rate; /* 0x1650 */
    char pad_1654[0x371c - 0x1654];
    signed char variant; /* 0x371c */
    char pad_371d[0x3747 - 0x371d];
    signed char motion; /* 0x3747 */
};
typedef struct {
    char bytes[120];
} MotionSet;
void actor_anim12_heading_launch(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->flag446 = 1;
        p->flag447 = 1;
        anim_channels_update_playback(p);
        player_sfx_play_footstep_variant(p->player, 0);
        actor_select_nearest_target(p, &actor_target_search_table[p->kind]);
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 30.0f, 44);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->motion = 4;
        p->phase++;
    }
}

void actor_bounce_landing_tick(Actor *a)
{
    if ((game_frame_counter & 3) == 0)
        smoke_puff_spawn_colored_single(a->player, &a->position);
    actor_snap_floor_height_ahead(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (anim_channels_update_playback(a) || --a->timer == 0) {
        if (actor_landing_check(a, 0, 0)) {
            actor_set_animation_pair(a, a->player, 2, 14, a->player, 2, 14);
            a->models[0]->blend94 = a->models[0]->blend98 = 5.0f;
            a->models[1]->blend94 = a->models[1]->blend98 = 5.0f;
            a->velocity.x *= 0.5f;
            a->velocity.z *= 0.5f;
            a->phase++;
        } else {
            a->timer = 120;
            a->brake = 20;
            a->acceleration.x = -(a->velocity.x / 20.0f);
            a->acceleration.z = -(a->velocity.z / 20.0f);
            a->velocity.y = -3.5f;
            a->acceleration.y = -2.0f;
            a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
                a->models[1]->blenda0 = 1.0f;
            a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
                a->models[1]->blend98 = 1.0f;
            a->phase = 3;
        }
    }
}

void actor_bounce_landing_finish(Actor *a)
{
    vector3_add_in_place(&a->position, &a->velocity);
    if (anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}

void actor_skid_then_bounce_anim14(Actor *p)
{
    if (actor_landing_check(p, 0, 0) != 0 || --p->timer == 0) {
        actor_set_animation_pair(p, p->player, 2, 14, p->player, 2, 14);
        p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
        p->velocity.y = 0.0f;
        p->velocity.x = math_sin_angle16(p->heading) * 5.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 5.0f;
        p->phase = 2;
        return;
    }
    if (p->brake)
        p->brake--;
    else {
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}

void actor_turnaround_spin_brake(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 19, p->player, 2, 19);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        p->flag446 = 1;
        p->flag447 = 1;
        p->heading = (unsigned short)(p->heading + 0x8000);
        player_sfx_play_footstep_variant(p->player, 0);
        actor_select_nearest_target(p, &actor_target_search_table[p->kind]);
        p->heading = actor_heading_to_goal_point(p);
        if (p->kind != 4)
            actor_push_along_heading(p, 30.0f, 44);
        else
            actor_push_along_heading(p, 15.0f, 84);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->motion = 4;
        p->phase++;
        p->sub = 0;
        p->spin_rate = 5461;
    }
}

void actor_beam_bounce_landing_tick(Actor *a)
{
    if ((game_frame_counter & 3) == 0)
        smoke_puff_spawn_colored_single(a->player, &a->position);
    if ((game_frame_counter & 1) == 0)
        effect_anchor_beam_spawn(a, 1);
    actor_snap_floor_height_ahead(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (anim_channels_update_playback(a) || --a->timer == 0) {
        if (actor_landing_check(a, 0, 0)) {
            actor_set_animation_pair(a, a->player, 2, 20, a->player, 2, 20);
            a->spin_rate = 0;
            a->models[0]->blend94 = a->models[0]->blend98 = 5.0f;
            a->models[1]->blend94 = a->models[1]->blend98 = 5.0f;
            a->velocity.x *= 0.5f;
            a->velocity.z *= 0.5f;
            a->phase++;
            a->sub = 1;
        } else {
            actor_set_animation_pair(a, a->player, 2, 21, a->player, 2, 21);
            a->timer = 120;
            a->brake = 20;
            a->acceleration.x = -(a->velocity.x / 20.0f);
            a->acceleration.z = -(a->velocity.z / 20.0f);
            a->velocity.y = -3.5f;
            a->acceleration.y = -2.0f;
            a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
                a->models[1]->blenda0 = 1.0f;
            a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
                a->models[1]->blend98 = 1.0f;
            a->phase = 3;
        }
    }
}

void actor_beam_bounce_landing_finish(Actor *a)
{
    vector3_add_in_place(&a->position, &a->velocity);
    if (anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}

void actor_skid_then_bounce_anim20(Actor *p)
{
    if (actor_landing_check(p, 0, 0) != 0 || --p->timer == 0) {
        actor_set_animation_pair(p, p->player, 2, 20, p->player, 2, 20);
        p->spin_rate = 0;
        p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
        p->velocity.y = 0.0f;
        p->velocity.x = math_sin_angle16(p->heading) * 5.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 5.0f;
        p->phase = 2;
        p->sub = 1;
        return;
    }
    if (p->brake)
        p->brake--;
    else {
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}

void actor_bounce_variant_dispatch(Actor *p)
{
    if (p->variant) {
        switch (p->phase) {
        case 0:
            actor_turnaround_spin_brake(p);
            break;
        case 1:
            actor_beam_bounce_landing_tick(p);
            break;
        case 2:
            actor_beam_bounce_landing_finish(p);
            break;
        case 3:
            actor_skid_then_bounce_anim20(p);
            break;
        }
    } else {
        switch (p->phase) {
        case 0:
            actor_anim12_heading_launch(p);
            break;
        case 1:
            actor_bounce_landing_tick(p);
            break;
        case 2:
            actor_bounce_landing_finish(p);
            break;
        case 3:
            actor_skid_then_bounce_anim14(p);
            break;
        }
    }
}
#undef Actor
#undef Model
#undef MotionSet
#undef PlayerSlot
#undef Limb

#define Actor Actor_s1
#define Model Model_s1
#define MotionSet MotionSet_s1
#define PlayerSlot PlayerSlot_s1
#define Limb Limb_s1
typedef struct {
    char pad[0x8c];
    float frame;
    float pad90;
    float b94, b98, b9c, ba0;
} Model;
typedef struct Actor {
    signed char tag;
    signed char player;
    signed char kind;
    char pad3[18];
    signed char phase;
    signed char subphase;
    signed char state;
    char pad18[4];
    short timer;
    short effect_timer;
    char pad20[8];
    Vec3 position;
    int pitch;
    int heading;
    char pad3c[16];
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char pending;
    char pad132[74];
    float ground_delta;
    char pad180[710];
    signed char flag446;
    signed char flag447;
    char pad448[4616];
    int effect_mask;
    char pad1654[0x371c - 0x1654];
    signed char launch_variant;
    char pad371d[0x3728 - 0x371d];
    signed char pickup_mode;
    char pad3729[1];
    signed char pickup_kind;
    char pad372b[28];
    signed char motion;
    char pad3748[3];
    signed char active;
} Actor;
typedef struct {
    char bytes[120];
} MotionSet;

void actor_anim13_target_launch(Actor *p)
{
    int target;
    if (!anim_channels_update_playback(p))
        return;
    actor_set_animation_pair(p, p->player, 2, 13, p->player, 2, 13);
    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
    anim_channels_update_playback(p);
    p->heading = (unsigned short)(p->heading + 0x8000);
    player_sfx_play_footstep_variant(p->player, 0);
    target = actor_select_nearest_target(p, (char *)&actor_target_search_table[p->kind] + 24);
    if (target && p->player + 1 != target)
        p->heading = actor_heading_to_goal_point(p);
    actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
    p->phase++;
}

void actor_land_anim4_scene_cue(Actor *p)
{
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 4, p->player, 2, 4);
        p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
        p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
        p->phase++;
        camera_all_slots_apply_shake(game_scene_0c241c20[0]);
        actor_spawn_heavy_landing_effect(p);
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_advance_to_anim5(Actor *e)
{
    if (anim_channels_update_playback(e)) {
        e->phase++;
        actor_set_animation_pair(e, e->player, 2, 5, e->player, 2, 5);
    }
}

void actor_end_after_anim(Actor *e)
{
    if (anim_channels_update_playback(e))
        actor_return_to_neutral(e);
}

void actor_turn_launch_anim22(Actor *p)
{
    int target;
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 22, p->player, 2, 22);
        p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
        p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
        anim_channels_update_playback(p);
        p->heading = (unsigned short)(p->heading + 0x8000);
        player_sfx_play_footstep_variant(p->player, 0);
        target =
            actor_select_nearest_target(p, (char *)actor_target_search_table + p->kind * 120 + 24);
        if (target && p->player + 1 != target)
            p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -2.8f, 500.0f, 1.0f);
        p->phase++;
    }
}

void actor_launch_beam_flight_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->models[0]->frame >= 8.0f) {
        p->effect_mask = 5461;
        effect_anchor_beam_spawn(p, game_frame_counter & 1);
    }
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 20, p->player, 2, 20);
        p->effect_mask = 0;
        p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
        p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
        p->phase++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_variant_end_after_anim(Actor *e)
{
    if (anim_channels_update_playback(e))
        actor_return_to_neutral(e);
}

void actor_target_launch_dispatch(Actor *p)
{
    if (p->launch_variant) {
        switch (p->phase) {
        case 0:
            actor_turn_launch_anim22(p);
            break;
        case 1:
            actor_launch_beam_flight_tick(p);
            break;
        case 2:
            actor_variant_end_after_anim(p);
            break;
        }
    } else {
        switch (p->phase) {
        case 0:
            actor_anim13_target_launch(p);
            break;
        case 1:
            actor_land_anim4_scene_cue(p);
            break;
        case 2:
            actor_advance_to_anim5(p);
            break;
        case 3:
            actor_end_after_anim(p);
            break;
        }
    }
}
#undef Actor
#undef Model
#undef MotionSet
#undef PlayerSlot
#undef Limb

#define Actor Actor_s2
#define Model Model_s2
#define MotionSet MotionSet_s2
#define PlayerSlot PlayerSlot_s2
#define Limb Limb_s2
/* Straight-line functions with calls and guards (batch gen_be): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

float math_cos_angle16(int);
float math_sin_angle16(int);
float vector3_subtract(int, int, int);

void actor_begin_flagged_animation(int a4)
{
    *(unsigned short *)((a4 + 0x3830)) = ((*(short *)((a4 + 0x12E))) ^ 0x800);
    *(unsigned char *)((a4 + 0x374B)) = 1;
    if (*(signed char *)(a4 + 0x371C)) {
        actor_set_animation_pair(a4, *(signed char *)(a4 + 1), 2, 23, *(signed char *)(a4 + 1), 2,
                                 23);
    } else {
        actor_set_animation_pair(a4, -1, 2, 31, -1, 2, 31);
    }
    *(unsigned short *)((a4 + 0x1C)) = 0xA;
    actor_align_position_to_pole(a4, 0.100000001f);
}
#undef Actor
#undef Model
#undef MotionSet
#undef PlayerSlot
#undef Limb

#define Actor Actor_s3
#define Model Model_s3
#define MotionSet MotionSet_s3
#define PlayerSlot PlayerSlot_s3
#define Limb Limb_s3
typedef struct {
    char pad[0x8c];
    float frame;
    float pad90;
    float b94, b98, b9c, ba0;
} Model;
typedef struct Actor {
    signed char tag;
    signed char player;
    signed char kind;
    char pad3[18];
    signed char phase;
    signed char subphase;
    signed char state;
    char pad18[4];
    short timer;
    short effect_timer;
    char pad20[8];
    Vec3 position;
    int pitch;
    int heading;
    char pad3c[16];
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char pending;
    char pad132[74];
    float ground_delta;
    char pad180[710];
    signed char flag446;
    signed char flag447;
    char pad448[4616];
    int effect_mask;
    char pad1654[0x371c - 0x1654];
    signed char held;
    char pad371d[0x3728 - 0x371d];
    signed char pickup_mode;
    char pad3729[1];
    signed char pickup_kind;
    char pad372b[28];
    signed char motion;
    char pad3748[3];
    signed char active;
} Actor;
typedef struct {
    char bytes[120];
} MotionSet;
typedef FighterBlock PlayerSlot;
extern PlayerSlot player_table_positions[];
void actor_anim22_leap_start(Actor *p)
{
    int t;
    p->active = 1;
    anim_channels_update_playback(p);
    if (--p->timer > 0)
        return;
    if ((t = actor_select_nearest_opponent(p, actor_anim22_leap_target_query)) != 0)
        p->heading = vec_heading_toward(&p->position, &player_table_positions[t - 1]);
    actor_set_animation_pair(p, p->player, 2, 22, p->player, 2, 22);
    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
    actor_launch_ballistic_to_actor(p, 45.0f, -2.8f, 400.0f, 1.0f);
    p->timer = 5;
    p->subphase++;
    p->state = 0;
}
void actor_anim22_leap_tick(Actor *p)
{
    if (--p->timer > 0)
        p->active = 1;
    anim_channels_update_playback(p);
    if (p->ground_delta < 0.0f)
        p->velocity.y = p->velocity.y / 2.0f;
    if (!(p->models[0]->frame < 8.0f)) {
        p->effect_mask = 0x1555;
        effect_anchor_beam_spawn(p, game_frame_counter & 1);
    }
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 20, p->player, 2, 20);
        p->effect_mask = 0;
        p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
        p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
        camera_all_slots_apply_shake(game_scene_0c241c20[0]);
        actor_spawn_heavy_landing_effect(p);
        p->flag446 = 1;
        p->timer = 35;
        p->subphase++;
        p->state = 1;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_anim22_turn_settle_tick(Actor *p)
{
    short t;
    int d;
    t = p->timer;
    if (t < 20 && t) {
        d = (unsigned short)(actor_heading_to_goal_point(p) - p->heading);
        if (d & 0x8000)
            d |= 0xffff0000;
        d = d / p->timer;
        p->heading = (unsigned short)(p->heading + d);
    }
    if (p->timer)
        p->timer--;
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_anim22_leap_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_anim22_leap_start(p);
        return;
    case 1:
        actor_anim22_leap_tick(p);
        return;
    case 2:
        actor_anim22_turn_settle_tick(p);
        return;
    }
}
void actor_anim22_leap_entry(Actor *p)
{
    if (p->held)
        actor_anim22_leap_dispatch(p);
    else
        actor_hop_leap_dispatch(p);
}
void actor_anim22_fall_land_tick(Actor *p)
{
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_set_action(p, 6, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}
#undef Actor
#undef Model
#undef MotionSet
#undef PlayerSlot
#undef Limb

#define Actor Actor_s4
#define Model Model_s4
#define MotionSet MotionSet_s4
#define PlayerSlot PlayerSlot_s4
#define Limb Limb_s4
typedef ModelBlend Model;
typedef struct {
    char pad0[120];
    int lean;
    char pad7c[0x1170 - 124];
} Limb;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char phase;
    char pad16[30 - 22];
    short frame, steps;
    char pad22[0x38 - 0x22];
    int heading;
    char pad3c[0x4c - 0x3c];
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x468 - 0x120];
    Limb limbs[2];
    char pad1cc8[0x3731 - 0x468 - 2 * sizeof(Limb)];
    signed char grabbed, mode, variant;
    char pad3734[0x375a - 0x3734];
    signed char flag375a;
    char pad375b[0x3850 - 0x375b];
    int target_heading;
} Actor;

void actor_airborne_mode_dispatch(Actor *p)
{
    switch (p->mode) {
    case 0:
        actor_airborne_mode_handlers[p->variant](p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        break;
    case 2:
        actor_anim22_fall_land_tick((void *)p);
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
        actor_launch_fall_dispatch(p);
        break;
    case 6:
        actor_start_launch_fall(p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        break;
    case 7:
        actor_bounce_variant_dispatch((void *)p);
        break;
    case 8:
        actor_target_launch_dispatch((void *)p);
        break;
    case 9:
        actor_air_combo_dispatch(p);
        break;
    case 12:
        actor_anim22_leap_entry((void *)p);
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

void actor_turn_burst_anim14_start(Actor *p)
{
    p->phase++;
    actor_drain_gauge(p, 0);
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 9);
    p->frame = 0;
    if (p->grabbed == 0) {
        p->steps = 4;
        p->target_heading = actor_heading_to_goal_point(p);
    } else {
        p->steps = 0;
    }
}

void actor_turn_burst_lean_tick(Actor *p)
{
    int delta;
    if (p->steps) {
        delta = (unsigned short)(*(short *)&p->target_heading - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        p->heading = (unsigned short)(p->heading + delta / p->steps);
        p->steps--;
    }
    if (anim_channels_update_playback(p)) {
        p->flag375a = 0;
        actor_return_to_neutral(p);
        return;
    }
    p->frame++;
    if (p->frame >= 12 && p->frame <= 24)
        p->limbs[1].lean = 0x1555;
    else
        p->limbs[1].lean = 0;
    if (p->frame == 19) {
        effect_spawn_angled_launch_part(p, 1, 0);
        effect_spawn_hand_burst(p, 0);
        player_voice_play(p, 36);
    }
}

void actor_turn_burst_anim14_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_turn_burst_anim14_start(p);
        break;
    default:
        actor_turn_burst_lean_tick(p);
        break;
    }
}

void actor_turn_burst_anim15_start(Actor *p)
{
    p->phase++;
    actor_drain_gauge(p, 0);
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 15, p->player, 1, 15);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 9);
    p->frame = 0;
    if (p->grabbed == 0) {
        p->steps = 4;
        p->target_heading = actor_heading_to_goal_point(p);
    } else {
        p->steps = 0;
    }
}
#undef Actor
#undef Model
#undef MotionSet
#undef PlayerSlot
#undef Limb

#define Actor Actor_s5
#define Limb Limb_s5
/* Steer toward the target heading, then fan out seven effect parts at frame 16 and lean the body in frames 12-24. */
typedef struct {
    char pad0[120];
    int lean;
    char pad7c[0x1170 - 124];
} Limb;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char phase;
    char pad16[30 - 22];
    short frame, steps;
    char pad22[0x38 - 0x22];
    int heading;
    char pad3c[0x58 - 0x3c];
    Vec3 acceleration;
    char pad64[0x468 - 0x64];
    Limb limbs[2];
    char pad[0x3850 - 0x468 - 2 * sizeof(Limb)];
    int target_heading;
} Actor;
extern void effect_angled_part_burst_spawn(void *, int, int);

void actor_steer_lean_fan_frame16(Actor *p)
{
    int delta, i;
    if (p->steps) {
        delta = (unsigned short)(*(short *)&p->target_heading - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        p->heading = (unsigned short)(p->heading + delta / p->steps);
        p->steps--;
    }
    if (anim_channels_update_playback(p)) {
        p->phase++;
        p->acceleration.y = -2.0f;
        return;
    }
    p->frame++;
    if (p->frame >= 12 && p->frame <= 24)
        p->limbs[1].lean = 0x1555;
    else
        p->limbs[1].lean = 0;
    if (p->frame == 16) {
        for (i = 0; i < 7; i++)
            effect_angled_part_burst_spawn(p, 1, i);
        effect_spawn_hand_burst(p, 1);
        player_voice_play(p, 37);
    }
}
#undef Actor
#undef Limb

#define Actor Actor_s6
typedef Vec3 Vec3_s6;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char phase;
    char pad16[0x28 - 0x16];
    Vec3_s6 position;
    char pad34[0x4c - 0x34];
    Vec3_s6 velocity;
    Vec3_s6 acceleration;
    char pad64[0x135 - 0x64];
    signed char effect;
    char pad136[0x375a - 0x136];
    char flag375a;
} Actor;
extern void player_env_cue_play_bank1(int, int);
void actor_turn_burst_fall_land_tick(Actor *p);
void actor_turn_burst_recover_tick(Actor *p);

void actor_turn_burst_fall_land_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f) {
        if (actor_landing_check(p, 0, 0)) {
            p->phase++;
            actor_set_animation_pair(p, p->player, 0, 10, p->player, 0, 10);
            player_env_cue_play_bank1(p->player, p->effect);
        }
    }
}

void actor_turn_burst_recover_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        p->flag375a = 0;
        actor_return_to_neutral(p);
    }
}

void actor_turn_burst_anim15_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_turn_burst_anim15_start((void *)p);
        break;
    case 1:
        actor_steer_lean_fan_frame16((void *)p);
        break;
    case 2:
        actor_turn_burst_fall_land_tick(p);
        break;
    default:
        actor_turn_burst_recover_tick(p);
        break;
    }
}
#undef Actor
extern void effect_spawn_growing_ring(void *, int);
extern void effect_spawn_spinning_pair(void *, int);
extern int actor_stick_heading(void *);
extern void effect_spawn_owner_rising_glow(void *, int);
extern void effect_spawn_owner_spin_aura(void *, int);
extern void effect_spawn_owner_anchor_pair(void *);
extern void anim_apply_root_motion_delta(void *);

#define Model Model_h
#define Actor Actor_h
#define PlayerHeading PlayerHeading_h
/* Spinning hop action: enter (animation 16), launch, the spinning hop update, the finish, its dispatcher, and the
   animation-19 variant entry with its own dispatcher. */
typedef struct {
    char pad[0x8c];
    float frame, pad90, b94, b98, b9c, ba0;
} Model;
typedef struct {
    char tag;
    signed char player;
    char pad2[19];
    signed char phase, subphase, state;
    char pad18[4];
    short timer, effect_timer, aux_timer, ring_index;
    char pad24[4];
    Vec3 position;
    int pitch, heading;
    char pad3c[16];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[21];
    signed char landing_sound;
    char pad136[0x42c - 0x136];
    unsigned short move_flags;
    char pad42e[2];
    unsigned short hop_flags;
    char pad432[0x1650 - 0x432];
    int effect_mask;
    char pad1654[0x3731 - 0x1654];
    signed char heading_locked;
    char pad3732[0x375a - 0x3732];
    signed char mode;
    char pad375b[0x3850 - 0x375b];
    int target_heading;
} Actor;
typedef struct {
    int heading;
    char rest[756];
} PlayerHeading;
extern CameraHeading player_camera_headings[];
#define player_camera_headings ((PlayerHeading *)player_camera_headings) /* this unit's view */


void actor_spinning_hop_enter(Actor *p)
{
    p->phase++;
    if (p->heading_locked == 0)
        p->heading = actor_heading_to_goal_point(p);
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
    player_voice_play(p, 10);
    p->effect_timer = 0;
    p->aux_timer = 0;
}

void actor_spinning_hop_launch(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        ++p->phase;
        actor_set_animation_pair(p, p->player, 1, 17, p->player, 1, 17);
        p->timer = 180;
        p->effect_timer = 0;
        p->aux_timer = 13;
        p->ring_index = 0;
        p->acceleration.y = -2.0f;
        effect_spawn_owner_rising_glow(p, 0);
        player_voice_play(p, 32);
        actor_drain_gauge(p, 1);
        if (actor_landing_check(p, 0, 0))
            p->subphase = 0;
        else
            p->subphase = 1;
    }
    if (!(p->models[0]->frame < 28.0f)) {
        if (p->effect_timer % 40 == 0)
            effect_spawn_spinning_pair(p, 0);
        ++p->effect_timer;
    }
}

void actor_spinning_hop_update(Actor *e)
{
    anim_channels_update_playback(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (--e->timer <= 0 && actor_landing_check(e, 0, 0)) {
        ++e->phase;
        actor_set_animation_pair(e, e->player, 1, 18, e->player, 1, 18);
        player_voice_play(e, 33);
        return;
    }
    switch (e->subphase) {
    case 1:
        if (e->velocity.y < 0.0f && actor_landing_check(e, 0, 0)) {
            player_env_cue_play_bank1(e->player, e->landing_sound);
            e->subphase = 0;
            if (e->velocity.y < 0.0f)
                e->velocity.y = 0.0f;
        }
        break;
    default:
        if (actor_landing_check(e, 0, 0) && e->velocity.y < 0.0f)
            e->velocity.y = 0.0f;
        if (e->hop_flags & 0x100) {
            e->velocity.y = 38.69999694824219f;
            e->acceleration.y = -2.0f;
            player_sfx_play_footstep_variant(e->player, 0);
            e->subphase = 1;
        }
        break;
    }
    e->effect_mask = 0x1555;
    if (e->effect_timer % 2 == 0) {
        e->ring_index ^= 1;
        effect_spawn_growing_ring(e, e->ring_index);
    }
    if (e->effect_timer % 40 == 0)
        effect_spawn_spinning_pair(e, 0);
    if (e->aux_timer % 40 == 0)
        effect_spawn_spinning_pair(e, 1);
    e->heading += 0x71c;
    actor_snap_floor_height_ahead(e);
    if (e->move_flags & 0x3c00) {
        e->target_heading = player_camera_headings[e->player].heading + actor_stick_heading(e);
        e->velocity.x = math_sin_angle16(e->target_heading) * 6.0f;
        e->velocity.z = math_cos_angle16(e->target_heading) * 6.0f;
    } else {
        e->velocity.z = 0.0f;
        e->velocity.x = 0.0f;
    }
    ++e->effect_timer;
    ++e->aux_timer;
}

void actor_spinning_hop_finish(Actor *p)
{
    p->effect_mask = 0;
    if (anim_channels_update_playback(p)) {
        p->mode = 0;
        actor_return_to_neutral(p);
    }
}

void actor_spinning_hop_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_spinning_hop_enter(p);
        return;
    case 1:
        actor_spinning_hop_launch(p);
        return;
    case 2:
        actor_spinning_hop_update(p);
        return;
    default:
        actor_spinning_hop_finish(p);
        return;
    }
}

void actor_spinning_hop_enter_alt(Actor *p)
{
    p->phase++;
    if (p->heading_locked == 0)
        p->heading = actor_heading_to_goal_point(p);
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 19, p->player, 1, 19);
    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
    player_voice_play(p, 10);
    p->effect_timer = 0;
    p->aux_timer = 0;
}

void actor_spinning_hop_alt_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_spinning_hop_enter_alt(p);
        return;
    case 1:
        actor_spinning_hop_launch(p);
        return;
    case 2:
        actor_spinning_hop_update(p);
        return;
    default:
        actor_spinning_hop_finish(p);
        return;
    }
}
#undef Model
#undef Actor
#undef PlayerHeading

#define Model Model_p22
#define Actor Actor_p22
typedef EffectPart Model;
typedef struct Actor {
    signed char active, id;
    char pad2[19];
    signed char phase;
    char pad16[6];
    short timer, aux1, aux2;
    char pad22[6];
    Vec3 position;
    int rotation[3];
    Vec3 scale, velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[309 - 288];
    signed char land_effect;
    char pad136[14129 - 310];
    signed char heading_locked;
    char pad3732[0x375a - 0x3732];
    signed char special;
} Actor;
void actor_pose22_hold_enter(Actor *a)
{
    a->phase++;
    if (a->heading_locked == 0)
        a->rotation[1] = actor_heading_to_goal_point(a);
    a->velocity.z = 0.0f;
    a->velocity.x = 0.0f;
    a->acceleration.z = 0.0f;
    a->acceleration.x = 0.0f;
    a->velocity.y = 0.0f;
    actor_set_animation_pair(a, a->id, 1, 22, a->id, 1, 22);
    a->models[0]->scale_x = a->models[0]->scale_y = a->models[1]->scale_x = a->models[1]->scale_y =
        1.0f;
    a->models[0]->width = a->models[1]->width = a->models[0]->height = a->models[1]->height = 1.0f;
    player_voice_play(a, 11);
    a->timer = 0;
    a->aux1 = 0;
    a->aux2 = 0;
    effect_spawn_owner_spin_aura(a, 0);
    player_voice_play(a, 34);
    effect_spawn_owner_anchor_pair(a);
}

void actor_pose22_hold_wait(Actor *a)
{
    *((float *)(((char *)a) + 380)) = 0.0f;
    if ((unsigned char)anim_channels_update_playback(a)) {
        a->phase++;
        a->timer = 180;
        actor_drain_gauge(a, 2);
    }
    anim_apply_root_motion_delta(a);
}

void actor_pose22_hold_release(Actor *a)
{
    anim_channels_update_playback(a);
    if ((--a->timer) <= 0) {
        a->phase++;
        actor_set_animation_pair(a, a->id, 1, 25, a->id, 1, 25);
        a->acceleration.y = -1.0f;
    }
}

void actor_pose22_fall_land_tick(Actor *a)
{
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    anim_channels_update_playback(a);
    if (a->velocity.y < 0.0f && actor_landing_check(a, 0, 0)) {
        a->phase++;
        actor_set_animation_pair(a, a->id, 1, 23, a->id, 1, 23);
        player_env_cue_play_bank1(a->id, a->land_effect);
    }
}

void actor_pose22_finish_tick(Actor *a)
{
    if ((unsigned char)anim_channels_update_playback(a)) {
        a->special = 0;
        actor_return_to_neutral(a);
    }
}

void actor_pose22_hold_dispatch(Actor *a)
{
    switch (a->phase) {
    case 0:
        actor_pose22_hold_enter(a);
        break;
    case 1:
        actor_pose22_hold_wait(a);
        break;
    case 2:
        actor_pose22_hold_release(a);
        break;
    case 3:
        actor_pose22_fall_land_tick(a);
        break;
    default:
        actor_pose22_finish_tick(a);
        break;
    }
}
#undef Model
#undef Actor

#define Model Model_p24
#define Actor Actor_p24
typedef EffectPart Model;
typedef struct Actor {
    signed char active, id;
    char pad2[19];
    signed char phase;
    char pad16[6];
    short timer, aux1, aux2;
    char pad22[6];
    Vec3 position;
    int rotation[3];
    Vec3 scale, velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[14129 - 288];
    signed char heading_locked;
} Actor;
void actor_pose24_hold_enter(Actor *a)
{
    a->phase++;
    if (a->heading_locked == 0)
        a->rotation[1] = actor_heading_to_goal_point(a);
    a->velocity.z = 0.0f;
    a->velocity.x = 0.0f;
    a->acceleration.z = 0.0f;
    a->acceleration.x = 0.0f;
    a->velocity.y = 0.0f;
    actor_set_animation_pair(a, a->id, 1, 24, a->id, 1, 24);
    a->models[0]->scale_x = a->models[0]->scale_y = a->models[1]->scale_x = a->models[1]->scale_y =
        1.0f;
    a->models[0]->width = a->models[1]->width = a->models[0]->height = a->models[1]->height = 1.0f;
    player_voice_play(a, 11);
    a->timer = 0;
    a->aux1 = 0;
    a->aux2 = 0;
    effect_spawn_owner_spin_aura(a, 1);
    effect_spawn_owner_anchor_pair(a);
}

void actor_pose24_hold_wait(Actor *a)
{
    if ((unsigned char)anim_channels_update_playback(a)) {
        a->phase++;
        a->timer = 180;
        actor_drain_gauge(a, 1);
    }
    anim_apply_root_motion_delta(a);
}

void actor_pose24_hold_release(Actor *a)
{
    anim_channels_update_playback(a);
    if ((--a->timer) <= 0) {
        a->phase++;
        actor_set_animation_pair(a, a->id, 1, 25, a->id, 1, 25);
        a->acceleration.y = -1.0f;
    }
}
#undef Model
#undef Actor

#define Actor Actor_s7
typedef Vec3 Vec3_s7;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char phase;
    char pad16[0x28 - 0x16];
    Vec3_s7 position;
    char pad34[0x4c - 0x34];
    Vec3_s7 velocity;
    Vec3_s7 acceleration;
    char pad64[0x135 - 0x64];
    signed char effect;
    char pad136[0x375a - 0x136];
    signed char mode;
} Actor;

void actor_pose23_fall_land_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f) {
        if (actor_landing_check(p, 0, 0)) {
            p->phase++;
            actor_set_animation_pair(p, p->player, 1, 23, p->player, 1, 23);
            player_env_cue_play_bank1(p->player, p->effect);
        }
    }
}

void actor_pose23_recover_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        p->mode = 0;
        actor_return_to_neutral(p);
    }
}

void actor_special_mode_dispatch(Actor *p)
{
    switch (p->mode) {
    case 0:
        actor_turn_burst_anim14_dispatch((void *)p);
        break;
    case 1:
        actor_spinning_hop_dispatch((void *)p);
        break;
    case 2:
        actor_pose22_hold_dispatch((void *)p);
        break;
    case 3:
        actor_turn_burst_anim15_dispatch((void *)p);
        break;
    case 4:
        actor_spinning_hop_alt_dispatch((void *)p);
        break;
    case 5:
        actor_pose22_hold_dispatch((void *)p);
        break;
    }
}
#undef Actor
