/* @unit 0c0b931c-0c0ba1c4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_effect.h"
extern void anim_apply_root_motion_delta();
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern int actor_heading_to_goal_point(void *);
extern int actor_snap_floor_height_ahead(void *);
extern void actor_spawn_heavy_landing_effect(void *);
extern int actor_set_action();
extern void actor_return_to_neutral();
extern void vector3_add_in_place(void *, void *);
extern void actor_integrate_fall_height();
extern int actor_landing_check();
extern void actor_launch_ballistic_to_target(void *, float, float, float, float);
extern int actor_select_nearest_target(void *, char *);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern int anim_channels_update_playback();
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
/* ---- section 1 ---- */
#define Model Model_s1
#define Actor Actor_s1
#ifndef ACTION_FIELDS_W4_H
#define ACTION_FIELDS_W4_H


typedef struct ActionActor {
    EffectObject object;
    char pad104[0x118 - 0x104];
    EffectPart *limb[2];
    char pad120[0x12e - 0x120];
    short mask;
    char pad130[0x168 - 0x130];
    float ground;
    char pad16c[0x445 - 0x16c];
    signed char release[3];
    char pad448[0x3715 - 0x448];
    signed char action;
    char pad3716[0x3728 - 0x3716];
    signed char carry_state;
    char pad3729[0x3747 - 0x3729];
    signed char flight_stage;
    char pad3748[0x374b - 0x3748];
    signed char grabbed;
    char pad374c[0x3759 - 0x374c];
    signed char action_stage, action_mode;
    char pad375b[0x3770 - 0x375b];
    struct ActionActor *partner;
    char pad3774[0x3780 - 0x3774];
    float distance;
    char pad3784[0x3790 - 0x3784];
    float horizontal_speed;
    char pad3794[0x3810 - 0x3794];
    float target_y;
    char pad3814[0x3830 - 0x3814];
    short partner_mask;
} ActionActor;
#endif

#define B_ctx4(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern unsigned int game_frame_counter;
#define FRAME_COUNT game_frame_counter
extern char player_table_node2[];
#define PLAYER_OBJ_A player_table_node2
extern char actor_target_search_table[];
#define ACTION_TABLE actor_target_search_table
#define LIMB_SCALE(x, v)                           \
    do {                                           \
        char *a_ = P(x, 0x118), *b_ = P(x, 0x11c); \
        F(b_, 0xa0) = (v);                         \
        F(b_, 0x9c) = (v);                         \
        F(a_, 0xa0) = (v);                         \
        F(a_, 0x9c) = (v);                         \
    } while (0)
#define LIMB_SIZE(x, v)                            \
    do {                                           \
        char *a_ = P(x, 0x118), *b_ = P(x, 0x11c); \
        F(b_, 0x98) = (v);                         \
        F(a_, 0x98) = (v);                         \
        F(b_, 0x94) = (v);                         \
        F(a_, 0x94) = (v);                         \
    } while (0)
#define LIMBS_ONE(x)         \
    do {                     \
        LIMB_SCALE(x, 1.0f); \
        LIMB_SIZE(x, 1.0f);  \
    } while (0)
#define B_ctx6(p, n) (*(signed char *)((char *)(p) + (n)))

extern int actor_buttons_match_mask(int, int);
extern void player_sfx_play_footstep_variant(int, int);


extern void actor_push_along_heading(char *, int, float);

extern int actor_find_tagged_opponent_b(char *);


extern void actor_select_player_animation(char *, int);
extern void smoke_puff_spawn_colored_single(int, char *);


extern void matrix_extract_origin_thunk(char *, void *);
void actor_action26_button_frame_tick(char *obj);
void actor_set_bank1_anim0_pair(EffectObject *obj);
void actor_set_bank1_anim1_pair(EffectObject *obj);
void actor_set_bank1_anim2_pair(EffectObject *obj);
void actor_set_bank1_anim3_pair(EffectObject *obj);
void actor_set_bank1_anim6_pair(EffectObject *obj);
void actor_fall_height_landing_step(int actor);
void actor_set_bank2_anim3_footstep(EffectObject *actor);
void actor_braking_flight_launch(ActionActor *actor);
void actor_braking_flight_cruise(ActionActor *a);
void actor_braking_slide_finish(EffectObject *actor);
void actor_braking_glide_descent(ActionActor *actor);
void actor_braking_flight_dispatch(EffectObject *actor);
void actor_set_bank2_anim11_footstep(EffectObject *actor);

void actor_action26_button_frame_tick(char *obj)
{
    ActionActor *actor = (ActionActor *)obj;
    if (actor->action == 26 && (actor->action_mode == 1 || actor->action_mode == 4) &&
        actor->object.subphase == 2) {
        actor->action_stage = 2;
        if (actor_buttons_match_mask((int)actor, 0x200))
            actor->object.frame++;
    }
}

void actor_set_bank1_anim0_pair(EffectObject *obj)
{
    actor_set_animation_pair(obj, obj->player, 1, 0, obj->player, 1, 0);
}

void actor_set_bank1_anim1_pair(EffectObject *obj)
{
    actor_set_animation_pair(obj, obj->player, 1, 1, obj->player, 1, 1);
}

void actor_set_bank1_anim2_pair(EffectObject *obj)
{
    actor_set_animation_pair(obj, obj->player, 1, 2, obj->player, 1, 2);
}

void actor_set_bank1_anim3_pair(EffectObject *obj)
{
    actor_set_animation_pair(obj, obj->player, 1, 3, obj->player, 1, 3);
}

void actor_set_bank1_anim6_pair(EffectObject *obj)
{
    actor_set_animation_pair(obj, obj->player, 1, 6, obj->player, 1, 6);
}

void actor_fall_height_landing_step(int actor)
{
    int landing;
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    if ((landing = actor_landing_check(actor, 0, 0)) != 0) {
        if (landing != 1) {
            actor_set_action(actor, 6, 0);
            return;
        }
    }
    actor_integrate_fall_height(actor);
    anim_apply_root_motion_delta(actor);
}

void actor_set_bank2_anim3_footstep(EffectObject *actor)
{
    actor_set_animation_pair(actor, -1, 2, 3, -1, 2, 3);
    player_sfx_play_footstep_variant(actor->player, 1);
}

void actor_braking_flight_launch(ActionActor *actor)
{
    if (!(unsigned char)anim_channels_update_playback((int)(char *)actor))
        return;
    matrix_extract_origin_thunk(*(char **)(PLAYER_OBJ_A + actor->object.player * 0x3938) + 40,
                                &actor->object.position);
    actor_set_animation_pair((char *)actor, actor->object.player, 2, 14, actor->object.player, 2,
                             14);
    actor->limb[0]->scale_x = actor->limb[0]->scale_y = actor->limb[1]->scale_x =
        actor->limb[1]->scale_y = 1.0f;
    actor->limb[0]->width = actor->limb[1]->width = actor->limb[0]->height =
        actor->limb[1]->height = 1.0f;
    actor->object.rotation_y = (unsigned short)(actor->object.rotation_y + 0x8000);
    actor_select_nearest_target((char *)actor, ACTION_TABLE + actor->object.kind * 120);
    actor->object.rotation_y = actor_heading_to_goal_point((char *)actor);
    actor_push_along_heading((char *)actor, 44, 22.7273006f);
    actor->object.velocity.y = 0.0f;
    actor->object.acceleration.y = 0.0f;
    actor->flight_stage = 4;
    actor->object.timer = 15;
    actor->object.counter = 1;
    actor->object.delay = 3;
    actor->object.subphase++;
}

void actor_braking_flight_cruise(ActionActor *a)
{
    if (!(FRAME_COUNT & 3))
        smoke_puff_spawn_colored_single(a->object.player, (char *)&a->object.position);
    actor_snap_floor_height_ahead((char *)a);
    vector3_add_in_place((char *)&a->object.position, (char *)&a->object.velocity);
    vector3_add_in_place((char *)&a->object.velocity, (char *)&a->object.acceleration);
    if (a->object.timer != 0) {
        a->object.timer--;
        if (a->object.timer <= 0) {
            if (a->object.counter > 0) {
                actor_select_player_animation((char *)a, 21);
                a->object.counter = 0;
            }
        }
    }
    if (B_ctx4(a, 305) && actor_find_tagged_opponent_b((char *)a) && a->object.counter > 0) {
        if (--a->object.delay <= 0) {
            if (a->object.counter != 1) {
                actor_select_player_animation((char *)a, 20);
                a->object.delay = 5;
            } else {
                actor_select_player_animation((char *)a, 21);
            }
            a->object.counter--;
        }
    }
    if (!(unsigned char)anim_channels_update_playback((int)a))
        return;
    if (actor_landing_check((int)a, 0, 0)) {
        actor_set_animation_pair(a, a->object.player, 2, 16, a->object.player, 2, 16);
        a->limb[0]->width = a->limb[0]->height = 5.0f;
        a->limb[1]->width = a->limb[1]->height = 5.0f;
        a->object.velocity.x *= 0.5f;
        a->object.velocity.z *= 0.5f;
        a->object.subphase = a->object.subphase + 1;
    } else {
        actor_set_animation_pair(a, a->object.player, 2, 15, a->object.player, 2, 15);
        a->object.frame = 120;
        a->object.timer = 20;
        a->object.acceleration.x = -(a->object.velocity.x / 20.0f);
        a->object.acceleration.z = -(a->object.velocity.z / 20.0f);
        a->object.velocity.y = -3.5f;
        a->object.acceleration.y = -2.0f;
        a->limb[0]->scale_x = a->limb[0]->scale_y = a->limb[1]->scale_x = a->limb[1]->scale_y =
            1.0f;
        a->limb[0]->width = a->limb[1]->width = a->limb[0]->height = a->limb[1]->height = 1.0f;
        a->object.subphase = 3;
    }
}

void actor_braking_slide_finish(EffectObject *actor)
{
    vector3_add_in_place((char *)&actor->position, (char *)&actor->velocity);
    if ((unsigned char)anim_channels_update_playback((int)actor))
        actor_return_to_neutral((int)actor);
}

void actor_braking_glide_descent(ActionActor *actor)
{
    float stopped = 0.0f;
    int r;
    if ((r = actor_landing_check((int)actor, 0, 0)) != 0 || --actor->object.frame == 0) {
        if (r != 1) {
            actor_set_action((int)actor, 6, 0);
            return;
        }
        actor_set_animation_pair(actor, actor->object.player, 2, 16, actor->object.player, 2, 16);
        {
            float speed = 5.0f;
            actor->limb[0]->width = actor->limb[0]->height = speed;
            actor->limb[1]->width = actor->limb[1]->height = speed;
            actor->object.velocity.y = stopped;
            actor->object.velocity.x = math_sin_angle16(actor->object.rotation_y) * speed;
            actor->object.velocity.z = math_cos_angle16(actor->object.rotation_y) * speed;
            actor->object.subphase = 2;
        }
        return;
    }
    if (actor->object.timer) {
        actor->object.timer--;
    } else {
        actor->object.velocity.x = actor->object.velocity.z = actor->object.acceleration.x =
            actor->object.acceleration.z = stopped;
    }
    vector3_add_in_place((char *)&actor->object.position, (char *)&actor->object.velocity);
    vector3_add_in_place((char *)&actor->object.velocity, (char *)&actor->object.acceleration);
    anim_channels_update_playback((int)actor);
}

void actor_braking_flight_dispatch(EffectObject *actor)
{
    switch (actor->subphase) {
    case 0:
        actor_braking_flight_launch((ActionActor *)actor);
        return;
    case 1:
        actor_braking_flight_cruise((ActionActor *)actor);
        return;
    case 2:
        actor_braking_slide_finish(actor);
        return;
    case 3:
        actor_braking_glide_descent((ActionActor *)actor);
        return;
    }
}

void actor_set_bank2_anim11_footstep(EffectObject *actor)
{
    actor_set_animation_pair(actor, actor->player, 2, 11, actor->player, 2, 11);
    player_sfx_play_footstep_variant(actor->player, 1);
    anim_channels_update_playback((int)actor);
}
#undef Model
#undef Actor
/* ---- section 2 ---- */
#define Model Model_s2
#define Actor Actor_s2
/* Actor turn, launch and landing states run by dispatcher 0c0b9bac (from 0c0ba0c8). */
typedef ModelBlend Model;
typedef struct Actor {
    char tag;
    signed char player, kind;
    char pad3[18];
    signed char phase;
    char pad16[18];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[14124 - 288];
    signed char landed;
} Actor;
extern char actor_target_search_table[];


void actor_turn_launch_anim12(Actor *p)
{
    int target;
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->heading = (unsigned short)(p->heading + 0x8000);
        target = actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 24);
        if (target && p->player + 1 != target)
            p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 40.0f, -2.6f, 400.0f, 100.0f);
        p->phase++;
    }
}

void actor_launch_fall_land_anim13(Actor *p)
{
    int landing;
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && (landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        actor_spawn_heavy_landing_effect(p);
        actor_set_animation_pair(p, p->player, 2, 13, p->player, 2, 13);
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

void actor_turn_land_finish_action15(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->landed = 1;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_set_action(p, 15, 0);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
    }
}

void actor_turn_launch_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_turn_launch_anim12(p);
        break;
    case 1:
        actor_launch_fall_land_anim13(p);
        break;
    case 2:
        actor_turn_land_finish_action15(p);
        break;
    }
}
#undef Model
#undef Actor
/* ---- section 3 ---- */
#define Model Model_s3
#define Actor Actor_s3
/* Actor hold-aim, launch and landing states: setup called by 0c0b9fc0, the rest run by dispatcher 0c0b9e58. */
typedef ModelBlend Model;
typedef struct Actor {
    char tag;
    signed char player, kind;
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
    char pad120[10];
    short angles[3];
    char pad130[14124 - 304];
    signed char landed;
    char pad372d[30];
    signed char hold;
    char pad374c[228];
    short shade;
} Actor;
extern char actor_target_search_table[];


extern int actor_align_position_to_pole(Actor *, float);

void actor_hold_aim_setup_anim7(Actor *p)
{
    p->shade = p->angles[2] ^ 64;
    p->hold = 1;
    actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
    p->timer = 10;
    actor_align_position_to_pole(p, 0.1f);
    actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 48);
    p->heading = actor_heading_to_goal_point(p);
}

void actor_hold_launch_anim12(Actor *p)
{
    p->hold = 1;
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_launch_ballistic_to_target(p, 40.0f, -2.6f, 400.0f, 100.0f);
        p->phase++;
    }
}

void actor_hold_fall_land_anim13(Actor *p)
{
    int landing;
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && (landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        actor_spawn_heavy_landing_effect(p);
        actor_set_animation_pair(p, p->player, 2, 13, p->player, 2, 13);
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

void actor_hold_land_finish_action15(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->landed = 1;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_set_action(p, 15, 0);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
    }
}

void actor_hold_launch_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_hold_launch_anim12(p);
        break;
    case 1:
        actor_hold_fall_land_anim13(p);
        break;
    case 2:
        actor_hold_land_finish_action15(p);
        break;
    }
}
#undef Model
#undef Actor
/* ---- section 4 ---- */
#define Model Model_s4
#define Actor Actor_s4
typedef struct Actor {
    signed char active, id;
    char pad2[26];
    short timer;
    char pad1e[10];
    Vec3 position;
    int rotation[3];
    Vec3 scale, velocity, acceleration;
    char pad64[14224 - 100];
    float saved_acceleration;
} Actor;


void actor_begin_braking_jump(Actor *a)
{
    float speed;
    actor_set_animation_pair(a, a->id, 1, 10, a->id, 1, 10);
    speed = 13.600000381469727f;
    a->velocity.x = math_sin_angle16(a->rotation[1]) * speed;
    a->velocity.z = math_cos_angle16(a->rotation[1]) * speed;
    a->acceleration.x = -a->velocity.x / 25.0f;
    a->acceleration.z = -a->velocity.z / 25.0f;
    a->velocity.y = 20.0f;
    a->saved_acceleration = a->acceleration.y;
    a->acceleration.y = -1.0f;
    a->timer = 22;
}
void actor_tick_braking_jump(Actor *a)
{
    anim_channels_update_playback(a);
    if (!(a->velocity.y > 0.0f) && actor_landing_check(a, 0, 0)) {
        actor_set_action(a, 6, 0);
        return;
    }
    if (--a->timer == 0) {
        a->velocity.x = a->velocity.z = a->acceleration.x = a->acceleration.z = 0.0f;
        a->acceleration.y = a->saved_acceleration;
    }
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}
#undef Model
#undef Actor
/* ---- section 5 ---- */
#define Model Model_s5
#define Actor Actor_s5
typedef ModelBlend Model;
typedef struct Actor {
    char pad0[0x118];
    Model *models[2];
    char pad120[0x3732 - 0x120];
    signed char action, action_kind;
} Actor;


typedef void (*ActionFn)(Actor *);
extern ActionFn actor_bank1_anim_pair_handlers[];
extern void actor_hop_kind_anim_start(Actor *);
extern void actor_hop_turn_begin(Actor *);
extern void actor_hop_launch_begin(Actor *);
extern void actor_kind_leap_anim_start(Actor *);
extern void actor_item_grab_or_turn_begin(Actor *);
extern void actor_face_target_anim28_begin(Actor *);


extern void actor_hop_settle_tick(Actor *);
extern void actor_hop_state_tick(Actor *);
extern void actor_drop_approach_dispatch(Actor *);
extern void actor_air_combo_dispatch(Actor *);
extern void actor_turn_or_grab_dispatch(Actor *);
extern void actor_pitched_launch_dispatch(Actor *);

void actor_special_action_begin(Actor *p)
{
    switch (p->action) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_bank1_anim_pair_handlers[p->action_kind](p);
        break;
    case 2:
        actor_begin_braking_jump((void *)p);
        break;
    case 3:
        actor_hop_kind_anim_start(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_hop_launch_begin(p);
        break;
    case 6:
        actor_set_bank1_anim6_pair((void *)p);
        break;
    case 7:
        actor_set_bank2_anim3_footstep((void *)p);
        break;
    case 8:
        actor_set_bank2_anim11_footstep((void *)p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_hold_aim_setup_anim7((void *)p);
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

void actor_special_action_tick(Actor *p)
{
    switch (p->action) {
    case 0:
    default:
        if ((unsigned char)anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        break;
    case 2:
        actor_tick_braking_jump((void *)p);
        break;
    case 3:
        actor_hop_settle_tick(p);
        break;
    case 4:
        actor_hop_state_tick(p);
        break;
    case 5:
        actor_drop_approach_dispatch(p);
        break;
    case 6:
        actor_fall_height_landing_step((int)p);
        break;
    case 7:
        actor_braking_flight_dispatch((void *)p);
        break;
    case 8:
        actor_turn_launch_dispatch((void *)p);
        break;
    case 9:
        actor_air_combo_dispatch(p);
        break;
    case 12:
        actor_hold_launch_dispatch((void *)p);
        break;
    case 13:
        actor_turn_or_grab_dispatch(p);
        break;
    case 14:
        actor_pitched_launch_dispatch(p);
        break;
    }
}
#undef Model
#undef Actor
