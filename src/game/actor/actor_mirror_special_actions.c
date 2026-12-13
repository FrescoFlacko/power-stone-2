/* @unit 0c0ab85c-0c0acc8c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"

/* ---- actor_knockback_flight ---- */
#define Node Node_0
#define Actor Actor_0
#define ScaleNode ScaleNode_0
#define ActorState ActorState_0
#define Model Model_0
#define ModelPair ModelPair_0
#define Stk3 Stk3_0
typedef ModelBlend Node;
typedef struct Actor {
    char pad_0[1];
    signed char player;
    signed char kind;
    char pad_3[18];
    signed char stage;
    signed char state;
    char pad_17[5];
    short timer;
    short timer2;
    char pad_20[8];
    Vec3 position;
    char pad_34[4];
    unsigned int heading;
    char pad_3c[16];
    Vec3 velocity;
    Vec3 acceleration;
    char pad_64[0x118 - 0x64];
    Node *nodes[2];
    char pad_120[0x12e - 0x120];
    short f12e;
    char pad_130[1];
    signed char pending;
    char pad_132[0x446 - 0x132];
    signed char flag446;
    signed char flag447;
    char pad_448[0x3747 - 0x448];
    signed char mode3747;
    char pad_3748[3];
    signed char inhibited;
    char pad_374c[0x3830 - 0x374c];
    unsigned short f3830;
} Actor;

extern unsigned int game_frame_counter;
extern unsigned char anim_channels_update_playback(void *);
extern void player_sfx_play_footstep_variant(int, int);
extern int actor_snap_floor_height_ahead(void *);
extern int actor_landing_check(void *, int, int);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_turn_toward_goal_point(void *, int);
extern void actor_return_to_neutral(void *);
extern void actor_push_along_heading(void *, int, float);
extern void smoke_puff_spawn_colored_single(int, void *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void vector3_add_in_place(void *, void *);
extern int actor_heading_to_goal_point(void *);
extern void actor_launch_ballistic_to_target(void *, float, float, float, float);
extern int actor_find_tagged_opponent_b(void *);

void actor_pose33_voice(Actor *a)
{
    actor_set_animation_pair(a, -1, 2, 33, -1, 2, 33);
    player_sfx_play_footstep_variant(a->player, 1);
}

void actor_turnaround_push_start(Actor *a)
{
    int dist;
    float speed;

    if (!anim_channels_update_playback(a))
        return;
    actor_set_animation_pair(a, a->player, 2, 24, a->player, 2, 24);
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    a->flag446 = 1;
    a->flag447 = 1;
    a->heading = (unsigned short)(a->heading + 0x8000);
    actor_turn_toward_goal_point(a, 0x4000);
    if (a->kind != 4) {
        dist = 44;
        speed = 30.0f;
    } else {
        dist = 84;
        speed = 15.0f;
    }
    actor_push_along_heading(a, dist, speed);
    a->velocity.y = 0.0f;
    a->acceleration.y = 0.0f;
    a->mode3747 = 4;
    a->stage++;
}

void actor_knockback_flight_tick(Actor *a)
{
    Node *n;
    if ((game_frame_counter & 3) == 0)
        smoke_puff_spawn_colored_single(a->player, &a->position);
    actor_snap_floor_height_ahead(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (!anim_channels_update_playback(a) && --a->timer != 0)
        return;
    if (actor_landing_check(a, 0, 0)) {
        actor_set_animation_pair(a, a->player, 2, 25, a->player, 2, 25);
        (n = a->nodes[0])->blend98 = 5.0f;
        n->blend94 = 5.0f;
        (n = a->nodes[1])->blend98 = 5.0f;
        n->blend94 = 5.0f;
        a->velocity.x *= 0.5f;
        a->velocity.z *= 0.5f;
        a->stage++;
    } else {
        actor_set_animation_pair(a, a->player, 2, 25, a->player, 2, 25);
        a->timer = 120;
        a->timer2 = 20;
        a->acceleration.x = -(a->velocity.x / 20.0f);
        a->acceleration.z = -(a->velocity.z / 20.0f);
        a->velocity.y = -3.5f;
        a->acceleration.y = -2.0f;
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        a->stage = 3;
    }
}

void actor_knockback_hop_tick(Actor *a)
{
    vector3_add_in_place(&a->position, &a->velocity);
    if (anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}

void actor_knockback_slide_tick(Actor *a)
{
    Node *n;

    if (actor_landing_check(a, 0, 0) || --a->timer == 0) {
        actor_set_animation_pair(a, a->player, 2, 16, a->player, 2, 16);
        (n = a->nodes[0])->blend98 = 5.0f;
        n->blend94 = 5.0f;
        (n = a->nodes[1])->blend98 = 5.0f;
        n->blend94 = 5.0f;
        a->velocity.y = 0.0f;
        a->velocity.x = math_sin_angle16(a->heading) * 5.0f;
        a->velocity.z = math_cos_angle16(a->heading) * 5.0f;
        a->stage = 2;
        return;
    }
    if (a->timer2)
        a->timer2--;
    else {
        a->acceleration.z = 0.0f;
        a->acceleration.x = 0.0f;
        a->velocity.z = 0.0f;
        a->velocity.x = 0.0f;
    }
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    anim_channels_update_playback(a);
}

void actor_knockback_stage_dispatch(Actor *a)
{
    switch (a->stage) {
    case 0:
        actor_turnaround_push_start(a);
        break;
    case 1:
        actor_knockback_flight_tick(a);
        break;
    case 2:
        actor_knockback_hop_tick(a);
        break;
    case 3:
        actor_knockback_slide_tick(a);
        break;
    }
}

void actor_homing_leap_pose7_voice(Actor *e)
{
    actor_set_animation_pair(e, e->player, 2, 7, e->player, 2, 7);
    anim_channels_update_playback(e);
    player_sfx_play_footstep_variant(e->player, 1);
}

void actor_homing_leap_launch(Actor *e)
{
    if (anim_channels_update_playback(e)) {
        actor_set_animation_pair(e, e->player, 2, 13, e->player, 2, 13);
        e->heading = actor_heading_to_goal_point(e);
        actor_turn_toward_goal_point(e, 0x4000);
        actor_launch_ballistic_to_target(e, 35.0f, -3.5f, 600.0f, 100.0f);
        e->pending = 0;
        e->state = 1;
    }
}

void actor_homing_leap_airborne_tick(Actor *e)
{
    anim_channels_update_playback(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (e->pending && actor_find_tagged_opponent_b(e)) {
        e->pending = 0;
        actor_set_animation_pair(e, e->player, 0, 10, e->player, 0, 10);
        e->state = 2;
        return;
    }
    if (e->velocity.y < 0.0f && actor_landing_check(e, 0, 0)) {
        actor_set_animation_pair(e, e->player, 2, 17, e->player, 2, 17);
        e->state = 3;
    }
}

void actor_homing_leap_followup_fall(Actor *e)
{
    anim_channels_update_playback(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (e->velocity.y < 0.0f && actor_landing_check(e, 0, 0)) {
        e->state = 3;
    }
}

void actor_homing_leap_recover_tick(Actor *e)
{
    if (anim_channels_update_playback(e)) {
        actor_return_to_neutral(e);
    }
}

void actor_homing_leap_state_dispatch(Actor *e)
{
    switch (e->state) {
    case 0:
        actor_homing_leap_launch(e);
        break;
    case 1:
        actor_homing_leap_airborne_tick(e);
        break;
    case 2:
        actor_homing_leap_followup_fall(e);
        break;
    case 3:
        actor_homing_leap_recover_tick(e);
        break;
    }
}

void actor_homing_pose33_inhibit_voice(Actor *e)
{
    e->f3830 = e->f12e ^ 0x40;
    e->inhibited = 1;
    actor_set_animation_pair(e, -1, 2, 33, -1, 2, 33);
    anim_channels_update_playback(e);
    player_sfx_play_footstep_variant(e->player, 1);
}

#undef Node
#undef Actor
#undef ScaleNode
#undef ActorState
#undef Model
#undef ModelPair
#undef Stk3

/* ---- actor_targeted_ballistic_hop_states ---- */
#define Node Node_1
#define Actor Actor_1
#define ScaleNode ScaleNode_1
#define ActorState ActorState_1
#define Model Model_1
#define ModelPair ModelPair_1
#define Stk3 Stk3_1
typedef struct Actor {
    signed char active, player;
    char pad2[20];
    signed char state;
    char pad17[5];
    short timer;
    char pad1e[10];
    Vec3 position;
    int rx, angle, rz;
    Vec3 scale, velocity, acceleration;
    char pad64[205];
    signed char triggered;
    char pad132[0x374b - 0x132];
    signed char inhibited;
} Actor;
/* dup */
/* dup */
/* dup */
/* dup */
void actor_targeted_hop_prepare(Actor *e)
{
    e->inhibited = 1;
    if (anim_channels_update_playback(e)) {
        actor_set_animation_pair(e, e->player, 2, 19, e->player, 2, 19);
        e->angle = actor_heading_to_goal_point(e);
        actor_turn_toward_goal_point(e, 16384);
        actor_launch_ballistic_to_target(e, 35.0f, -3.5f, 600.0f, 100.0f);
        e->triggered = 0;
        e->timer = 5;
        e->state = 1;
    }
}
void actor_targeted_hop_airborne(Actor *e)
{
    if (--e->timer > 0)
        e->inhibited = 1;
    anim_channels_update_playback(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (e->triggered && actor_find_tagged_opponent_b(e)) {
        e->triggered = 0;
        actor_set_animation_pair(e, e->player, 2, 21, e->player, 2, 21);
        actor_push_along_heading(e, 100, -7.0f);
        e->velocity.y = 15.0f;
        e->acceleration.y = -1.0f;
    } else {
        if (!(e->velocity.y < 0.0f) || !actor_landing_check(e, 0, 0))
            return;
        actor_set_animation_pair(e, e->player, 2, 22, e->player, 2, 22);
        e->velocity.x = 0;
        e->acceleration.x = 0;
        e->velocity.y = 0;
        e->acceleration.y = 0;
        e->velocity.z = 0;
        e->acceleration.z = 0;
    }
    e->state = 3;
}
void actor_targeted_hop_retry(Actor *e)
{
    if (anim_channels_update_playback(e)) {
        actor_set_animation_pair(e, e->player, 2, 21, e->player, 2, 21);
        actor_push_along_heading(e, -24, -10.0f);
        e->velocity.y = 15.0f;
        e->acceleration.y = -1.0f;
        e->state = 3;
    }
}
void actor_targeted_hop_recover(Actor *e)
{
    if (anim_channels_update_playback(e))
        actor_return_to_neutral(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
}
void actor_targeted_hop_dispatch(Actor *e)
{
    switch (e->state) {
    case 0:
        actor_targeted_hop_prepare(e);
        break;
    case 1:
        actor_targeted_hop_airborne(e);
        break;
    case 2:
        actor_targeted_hop_retry(e);
        break;
    case 3:
        actor_targeted_hop_recover(e);
        break;
    }
}

#undef Node
#undef Actor
#undef ScaleNode
#undef ActorState
#undef Model
#undef ModelPair
#undef Stk3

/* ---- actor_target_hop_states ---- */
#define Node Node_2
#define Actor Actor_2
#define ScaleNode ScaleNode_2
#define ActorState ActorState_2
#define Model Model_2
#define ModelPair ModelPair_2
#define Stk3 Stk3_2

/* dup */
extern void anim_apply_root_motion_delta(void *);
/* dup */
extern int vec_heading_toward(void *, void *);
/* dup */
/* dup */
extern int actor_align_position_to_pole(void *, float);
/* dup */
extern int item_check_player_interaction(void *, int, void *);
extern void item_enter_state_seven(void *, int, int);
extern void actor_release_held_item_flagged(void *);
/* dup */
/* dup */
extern void matrix_extract_origin_thunk(void *, void *);
extern unsigned int game_frame_counter;
extern char player_table_node18[];
typedef ModelBlend Node;

typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player;
    char pad_2[20];
    signed char phase;
    char pad_17[5];
    unsigned short timer;
    char pad_1e[10];
    float position_x;
    float position_y;
    float position_z;
    char pad_34[4];
    unsigned int rotation_y;
    char pad_3c[16];
    Vec3 motion_a;
    Vec3 motion_b;
    char pad_64[0x118 - 0x64];
    Node *nodes[2];
    char pad_120[0x12e - 0x120];
    short field_12e;
    char pad_130[13851];
    unsigned char field_374b;
    char pad_374c[28];
    Actor *target;
};
void actor_target_hop_start(char *e)
{
    Actor *a = (Actor *)e;
    if (a->target != 0) {
        if (item_check_player_interaction((char *)a->target, 3, (char *)a) != 0) {
            a->rotation_y =
                vec_heading_toward((char *)(&a->position_x), (char *)(&a->target->position_x));
            a->position_x = a->target->position_x;
            a->position_z = a->target->position_z;
        }
    }
    actor_set_animation_pair((char *)a, a->player, 2, 10, a->player, 2, 10);
    *((short *)(((char *)a) + 0x3830)) = a->field_12e ^ 0x40;
    a->field_374b = 1;
    a->timer = 20;
}

void actor_target_hop_turn_tick(char *e)
{
    *((signed char *)(((char *)e) + 0x374b)) = 1;
    if (*((short *)(((char *)e) + 28))) {
        int step =
            ((unsigned short)(actor_heading_to_goal_point(e) - (*((int *)(((char *)e) + 56))))) /
            (*((short *)(((char *)e) + 28)));
        *((int *)(((char *)e) + 56)) = (unsigned short)((*((int *)(((char *)e) + 56))) + step);
        (*((short *)(((char *)e) + 28)))--;
    }
    if (anim_channels_update_playback(e)) {
        if (!(*((signed char *)(((char *)e) + 0x371a))))
            actor_set_animation_pair(e, *((signed char *)(((char *)e) + 1)), 2, 11,
                                     *((signed char *)(((char *)e) + 1)), 2, 11);
        else
            actor_set_animation_pair(e, *((signed char *)(1 + ((char *)e))), 2, 30,
                                     *((signed char *)(((char *)e) + 1)), 2, 30);
        ((Actor *)e)->nodes[0]->blend9c = ((Actor *)e)->nodes[0]->blenda0 =
            ((Actor *)e)->nodes[1]->blend9c = ((Actor *)e)->nodes[1]->blenda0 = 1.0f;
        ((Actor *)e)->nodes[0]->blend94 = ((Actor *)e)->nodes[1]->blend94 =
            ((Actor *)e)->nodes[0]->blend98 = ((Actor *)e)->nodes[1]->blend98 = 1.0f;
        *((signed char *)(0x446 + ((char *)e))) = 1;
        *((signed char *)(((char *)e) + 0x447)) = 1;
        *((int *)(((char *)e) + 56)) = actor_heading_to_goal_point(e);
        actor_push_along_heading(e, 30, 30.0f);
        ((Actor *)e)->motion_b.y = -1.5f;
        ((Actor *)e)->position_y += 50.0f;
        ((Actor *)e)->phase++;
    }
    actor_align_position_to_pole(e, 0.0f);
}

void actor_target_hop_air_tick(char *e)
{
    Vec3 v;
    if (((*((signed char *)(((char *)e) + 2))) != 2) && ((game_frame_counter & 3) == 0)) {
        matrix_extract_origin_thunk(
            (*((char **)(player_table_node18 + ((*((signed char *)(((char *)e) + 1))) * 0x3938)))) +
                40,
            &v);
        v.y = *((float *)(((char *)e) + 0x168));
        smoke_puff_spawn_colored_single(*((signed char *)(((char *)e) + 1)), &v);
    }
    if (*((short *)(((char *)e) + 28))) {
        vector3_add_in_place((char *)(&((Actor *)e)->position_x),
                             (char *)(&((Actor *)e)->motion_a));
        vector3_add_in_place((char *)(&((Actor *)e)->motion_a), (char *)(&((Actor *)e)->motion_b));
        (*((short *)(((char *)e) + 28)))--;
    }
    if (anim_channels_update_playback(e)) {
        if (!(*((signed char *)(((char *)e) + 0x371a))))
            actor_set_animation_pair(e, *((signed char *)(((char *)e) + 1)), 2, 12,
                                     *((signed char *)(((char *)e) + 1)), 2, 12);
        else
            actor_set_animation_pair(e, *((signed char *)(((char *)e) + 1)), 2, 31,
                                     *((signed char *)(((char *)e) + 1)), 2, 31);
        *((signed char *)(((char *)e) + 0x446)) = 1;
        *((signed char *)(((char *)e) + 0x447)) = 1;
        ((Actor *)e)->phase++;
    }
}

void actor_target_hop_land_tick(char *e)
{
    if (anim_channels_update_playback(e))
        actor_return_to_neutral(e);
}

void actor_target_hop_phase_dispatch(char *e)
{
    switch (((Actor *)e)->phase) {
    case 0:
        actor_target_hop_turn_tick(e);
        break;
    case 1:
        actor_target_hop_air_tick(e);
        break;
    case 2:
        actor_target_hop_land_tick(e);
        break;
    }
}

void actor_linked_handoff_frame_tick(int object)
{
    if (anim_channels_update_playback((char *)object)) {
        actor_set_animation_pair((char *)object, -1, 2, 1, -1, 2, 1);
        ((Actor *)object)->phase++;
        return;
    }
    if (((Node *)(*((char **)(((char *)object) + 0x118))))->frame == 9.0f) {
        if ((*((int *)(((char *)object) + 0x376c))) &&
            ((*((signed char *)(0x41d + ((char *)(*((int *)(((char *)object) + 0x376c))))))) ==
             5)) {
            item_enter_state_seven(*((char **)(((char *)object) + 0x376c)),
                                   *((signed char *)(1 + ((char *)object))), 0);
        } else {
            actor_release_held_item_flagged((char *)object);
            actor_return_to_neutral((char *)object);
            return;
        }
    }
    anim_apply_root_motion_delta((char *)object);
}

#undef Node
#undef Actor
#undef ScaleNode
#undef ActorState
#undef Model
#undef ModelPair
#undef Stk3

/* ---- actor_variant_action_handlers ---- */
#define Node Node_3
#define Actor Actor_3
#define ScaleNode ScaleNode_3
#define ActorState ActorState_3
#define Model Model_3
#define ModelPair ModelPair_3
#define Stk3 Stk3_3
/* Player action handlers and state dispatchers. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define US(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
extern void effect_spawn_orbiting_halo_pillar(void *, int);
/* dup */
/* dup */
extern void actor_set_action(void *, int, int);
extern void player_sfx_play_on_model_level(void *, int, int);
extern void player_voice_play_on_model_level(void *, int, int);
extern void actor_aimed_throw_start(void *);
extern void actor_aimed_throw_windup_tick(void *);
extern void actor_aimed_throw_fall_tick(void *);
extern void actor_aimed_throw_face_target_tick(void *);
extern void actor_linked_throw_begin(void *);
extern void actor_linked_throw_timer_tick(void *);
extern void actor_reversed_fall_pair_tick(void *);
extern void actor_spark_pulse_tick(void *);
extern void actor_finish_on_motion_end(void *);
extern void entity_init_linked_fields(void *);
extern void actor_pull_players_swing_tick(void *);
extern void actor_pull_finish_on_motion_end(void *);
extern void actor_pose_reset_anim_start(void *);
extern void actor_outer_step_on_motion_end(void *);
extern void actor_command_leap_home(void *);
extern void actor_command_leap_relaunch(void *);
extern void actor_command_leap_projectile_drop(void *);
extern void actor_command_leap_finish(void *);
extern void actor_knockback_turn_launch(void *);
extern void actor_knockback_flight_landing(void *);
extern void actor_timed_motion_tick(void *);
extern void actor_landing_turn_launch(void *);
extern void actor_command_airborne_tick(void *);
extern void actor_command_finish_on_motion(void *);

typedef struct {
    char unused[22];
    unsigned char state;
} ActorState;

typedef ModelBlend Model;

typedef struct {
    Model *first, *second;
} ModelPair;

typedef struct {
    char reserved0;
    signed char id;
    char reserved1[0x4c - 2];
    float f4c, f50, f54, f58, f5c, f60;
    char reserved2[0x118 - 0x64];
    ModelPair models;
    char reserved3[0x371a - 0x120];
    signed char mode;
} Actor;

/* manual: select the completion or fallback handler from the low result byte. */
void actor_transition_setup_and_advance(char *object)
{
    if ((unsigned char)anim_channels_update_playback(object)) {
        actor_set_animation_pair(object, (signed char)object[1], 2, 0, (signed char)object[1], 2,
                                 0);
        actor_release_held_item_flagged(object);
        ((ActorState *)object)->state++;
        return;
    }
    anim_apply_root_motion_delta(object);
}

void actor_transition_select_handler(char *e)
{
    if ((unsigned char)anim_channels_update_playback(e)) {
        actor_return_to_neutral(e);
        return;
    }
    anim_apply_root_motion_delta(e);
}

void actor_variant_setup_models_motion(int a4)
{
    Actor *object = (Actor *)a4;

    if (!object->mode) {
        actor_set_animation_pair((char *)object, object->id, 2, 3, object->id, 2, 3);
    } else {
        actor_set_animation_pair((char *)object, object->id, 2, 18, object->id, 2, 18);
    }
    {
        ModelPair *models = &object->models;
        Model *first = models->first;
        models->second->blend9c = models->second->blenda0 = 1.0f;
        first->blenda0 = 1.0f;
        first->blend9c = 1.0f;
    }
    {
        ModelPair *models = &object->models;
        models->first->blend94 = models->second->blend94 = models->first->blend98 =
            models->second->blend98 = 1.0f;
    }
    object->f60 = 0.0f;
    object->f58 = 0.0f;
    object->f54 = 0.0f;
    object->f4c = 0.0f;
    object->f50 = 0.0f;
    object->f5c = -1.0f;
}

/* manual: dispatch the four substates stored at byte 23. */
extern void actor_aimed_throw_state_dispatch(void *);

/* manual: initialize the timer from the form byte and advance the substate. */
extern void actor_select_pair_wait_timer(void *);

/* manual: original handler consists only of rts and nop. */
extern void actor_spark_empty_callback_a(void);

/* manual: original handler consists only of rts and nop. */
extern void actor_spark_empty_callback_b(void);

/* manual: original handler consists only of rts and nop. */
extern void actor_spark_empty_callback_c(void);

/* manual: dispatch nine substates, including three empty handlers. */
extern void actor_linked_throw_phase_dispatch(void *);

/* manual: damp velocity, integrate twice, and release six slots on timer 30. */
extern void actor_dampen_motion_and_advance(void *);

/* manual: dispatch the four movement substates at byte 23. */
extern void actor_pull_state_dispatch(void *);

/* manual: dispatch the two action states at byte 22. */
extern void actor_pose_reset_dispatch(void *);

/* manual: linked object's state 2 invokes fallback and refreshes its backlink. */
extern void actor_paired_launch_partner_tick(void *);

/* manual: configure two groups of action slots from the current action identifier. */
extern void actor_paired_action_sfx_voice_play(void *);

/* manual: original handler consists only of rts and nop. */
extern void actor_command_noop_callback(void);

/* manual: integrate motion, then set the next animation and restore node scales on completion. */
extern void actor_command_leap_descent(void *);

/* manual: dispatch five action phases at byte 21. */
extern void actor_command_leap_dispatch(void *);

/* manual: integrate velocity, choose collision recovery, or finish the animation. */
extern void actor_integrate_and_transition(void *);

/* manual: dispatch four action phases at byte 21. */
extern void actor_knockback_phase_dispatch(void *);

/* manual: dispatch three action phases at byte 21. */
extern void actor_landing_launch_dispatch(void *);

/* manual: invoke the completion handler only when the low result byte is nonzero. */
extern void actor_command_reaim_finish_tick(void *);

/* from src/gen_ai.c */
typedef struct {
    int w[3];
} Stk3;
extern int text_entry_get_charset_mode(void);
extern int text_entry_is_kana_mode(void);
extern int text_entry_is_romaji_mode(void);
extern int menu_sprite_spawn_with_callback(int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(int, int, int);
extern int model_bank_bind_single_part(int, int, int, int);
extern void stage_light_set_slot_distance(int, float);
extern int stage_light_configure_slot(int, int, int, int, float);
extern int object_create_with_initializer(int, int, int);
extern void player_sfx_play(int, int);
extern void player_voice_play(int, int);
extern void collision_body_config_set(int, int, int, int, int, int, int, int);
extern int collision_body_rising(int);
extern int collision_regions_heading_wall_probe(int, int, int, int, float);
extern void actor_item_grab_begin(int);
extern float actor_target_actor_band_distance(int, int, int);
extern void actor_drain_gauge(int, int);
/* dup */
/* dup */
extern void actor_select_player_animation(int, int);
extern int actor_stick_heading(int);
extern void actor_apply_uniform_model_scale(int, float);
extern void item_apply_type_scale(int);
extern int item_not_held_by_owner(int);
extern int item_apply_model_and_clear_masks(int, int);
extern void item_enter_state(int, int, int);
/* dup */
extern void item_update_owner_attachment(int);
extern int item_check_floor_drop(int);
extern void item_turn_toward_camera(int);
extern int shop_scene_menu_object_spawn(void);
extern void shop_mode_enter_five(void);
extern void effect_spawn_mirrored_anchor_models(int, int);
extern void object_set_mode_timer(int, int, int);
extern int smoke_puff_alloc_and_init_effect(int, int, int, int, int, int);
extern void texture_slot_free(int);
extern void matrix_copy_or_load(void *, void *);
extern int matrix_store_current(int);
extern void matrix_load_scalar_bank(int);
extern float vector3_add(int, int, int);
extern float vector3_point_distance(int, int);
extern float vector3_cross_product(int, int, int);
extern float vector3_normalize_and_get_length(void *);
extern void render_light_set_direction_vector(int);
extern int nlsnd_g2_write_u32(int, int);
extern int nlsnd_g2_copy_words(int, int, int);
extern int nlsnd_enqueue_command(int);
extern int access_debug_trace_noop(void);
extern int network_ppp_serial_status(int);
extern int channel_check_open(int);
extern void network_pp_chap_init(int);
extern void network_pp_lcp_init(int);
extern void ppp_pap_init(int);
extern void network_pp_ipcp_init(int);
extern void modem_write_dp_ram(int, int, int);
extern int modem_dp_get_tx_bit_rate(void);
extern int modem_dp_get_rx_bit_rate(void);
extern int modem_target_is_dp_irq_installed(void);
extern void modem_target_install_dp_irq(int);
extern int maple_decide_presence(int);
extern int maple_read_response(int, int);
extern int maple_read_device_info(int, int, int);
extern int maple_clear_device_info(int);
extern int mpdrv_swaplong(int, int);
extern void modem_v14_initialize_rx(void);
extern void modem_init_dce_hdlc_rx(void);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
extern int gdFsReopenHn(int, int, int, int);
extern int kmFreeTexture(int);
extern int memset(int, int, int);
extern int rand(void);
extern int gdFsDaGetInfoG(int a4);
extern void modem_dp_enter_remote_digital_loop(void);
extern void menu_mode_selection_sprites_spawn(void);
extern int deform_extract_flagged_model_vertices(int a4, int a5, int a6);
extern void actor_hop_fall_tick(int a4);
extern int actor_can_start_owned_item_action(int a4);
extern void actor_grow_sequence_variant_begin(int a4);
extern void actor_turn_projectile_start(int a4);
extern void actor_dash_face_target_begin(int a4);
extern void actor_plunge_strike_begin(int a4);
extern void actor_guard_pulse_turn_begin(int a4);
extern void actor_anim49_pose_states(int a4);
extern int item_check_state8_team_mask(int a4, int a5);
extern void stage_spawn_thrown_debris(int a4, int a5);
extern void item_wobble_roll_tick(int a4);
extern void stage_item_blink_and_shrink(int a4);
extern void shop_scene_stage_four_handler(void);
extern void effect_action26_homing_missile_spawn(int a4, int a5, int a6, int a7);
extern int actor_dual_model_effect_spawn(int a4, int a5);
extern void smoke_puff_spawn_single_sized(int a4, int a5, float f4);
extern void smoke_puff_spawn_quad_burst(int a4, int a5, int a6);
extern void smoke_puff_spawn_rgb_delayed(void *, float, float, float, float, int);
extern int effect_spawn_model_frame_cycle(int a4, int a5, int a6, float f4);
extern void matrix_set_upper3x3_cofactors(void *);
extern int nlsnd_send_track_command(int a4, int a5, int a6, int a7);
extern void sound_stream_set_channel_header(int a4, int a5);
extern void render_texture_slot_release(int a4);
extern int network_ppp_session_init(void);
extern void kmyiSetScreenSize(int a4);
extern int maple_update_root(int a4, int a5, int a6, int a7);
extern void modem_reset_first_tx_queue(void);
extern int vmu_ready_save_capacity_mask(void);
extern void stage_light_apply_stage_preset(void);
extern int menu_spawn_upper_status_label(void);
extern int menu_spawn_lower_status_label(void);
extern void actor_grab_frame_cue_counter(int a4);
extern int actor_try_acquire_link_target(int a4);
extern int actor_select_nearest_opponent(int a4, int a5);
extern void actor_setup_target_snap(int a4);
extern void actor_variant_setup_models_motion(int a4);
extern void actor_spin_bounce_air_enter(int a4);
extern int item_attach_to_player_slot(int a4);
extern void item_bounce_select_player_target(void *, int);
extern void glow_anchor_marker_spawn(int a4);
extern void stage_anchored_model_spawn(int a4);
extern void effect_spawn_owner_flash_model(int a4);
extern int object_mode_blink_in(int a4);
extern void effect_target_marker_spawn(int a4);
extern void smoke_puff_spawn_rgb_with_vel(int a4, int a5, float f4, float f5, float f6, float f7);
extern int nlsnd_free_pack_slot(int a4, int a5, int a6);
extern int access_tcp_set_sockopt(int a4, int a5, int a6, int a7);
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */

/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */

/* from src/manual_boundary18.c */
/* dup */
extern int kamui_is_native_buffer_desc(void *);

extern unsigned int kmySetDitherMode(void *context, unsigned int enabled);

#undef Node
#undef Actor
#undef ScaleNode
#undef ActorState
#undef Model
#undef ModelPair
#undef Stk3

/* ---- actor_homing_leap_states ---- */
#define Node Node_4
#define Actor Actor_4
#define ScaleNode ScaleNode_4
#define ActorState ActorState_4
#define Model Model_4
#define ModelPair ModelPair_4
#define Stk3 Stk3_4

typedef ModelBlend ScaleNode;

typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player;
    char pad_2[20];
    signed char state;
    char pad_17[17];
    Vec3 position;
    char pad_34[24];
    Vec3 velocity;
    Vec3 acceleration;
    char pad_64[0x118 - 0x64];
    ScaleNode *nodes[2];
    char pad_120[0x131 - 0x120];
    signed char flag131;
    char pad_132[0x371a - 0x132];
    signed char flag371a;
    char pad_371b[0x3760 - 0x371b];
    Actor *target;
    char pad_3764[0x3780 - 0x3764];
    float distance;
};

/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */
/* dup */

void actor_homing_leap_start(Actor *e)
{
    if (anim_channels_update_playback(e)) {
        actor_set_animation_pair(e, e->player, 2, 4, e->player, 2, 4);
        e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
            1.0f;
        e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
            1.0f;
        e->flag131 = 0;
        e->state++;
    }
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
}

void actor_homing_leap_airborne(Actor *e)
{
    anim_channels_update_playback(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (actor_landing_check(e, 0, 0)) {
        if (!e->flag371a)
            actor_set_animation_pair(e, e->player, 2, 17, e->player, 2, 17);
        else
            actor_set_animation_pair(e, e->player, 2, 26, e->player, 2, 26);
        e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
            1.0f;
        e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
            1.0f;
        e->state = 4;
        return;
    }
    if (collision_body_rising((int)e->target) && (e->position.y > e->target->position.y) &&
        (e->distance < 200.0f)) {
        e->position.x += (e->target->position.x - e->position.x) / 6.0f;
        e->position.z += (e->target->position.z - e->position.z) / 6.0f;
    }
    if (e->flag131 && actor_find_tagged_opponent_b(e)) {
        actor_set_animation_pair(e, e->player, 2, 5, e->player, 2, 5);
        e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
            1.0f;
        e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
            1.0f;
        e->flag131 = 0;
        e->state++;
    }
}

void actor_homing_leap_rebound(Actor *e)
{
    if (anim_channels_update_playback(e) != 0) {
        e->state = 3;
        return;
    }
    if (collision_body_rising((int)e->target) && (e->position.y > e->target->position.y) &&
        (e->distance < 200.0f)) {
        e->position.x += (e->target->position.x - e->position.x) / 6.0f;
        e->position.z += (e->target->position.z - e->position.z) / 6.0f;
    }
    if (e->flag131 && actor_find_tagged_opponent_b(e)) {
        actor_set_animation_pair(e, e->player, 2, 6, e->player, 2, 6);
        e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
            1.0f;
        e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
            1.0f;
        e->velocity.y = 20.0f;
        e->acceleration.y = -1.0f;
        e->flag131 = 0;
        e->state++;
    }
}

void actor_homing_leap_fall(Actor *e)
{
    anim_channels_update_playback(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (actor_landing_check(e, 0, 0))
        e->state++;
}

void actor_homing_leap_recover(Actor *e)
{
    if (anim_channels_update_playback(e))
        actor_return_to_neutral(e);
}

void actor_homing_leap_dispatch(Actor *e)
{
    switch (e->state) {
    case 0:
        actor_homing_leap_start(e);
        break;
    case 1:
        actor_homing_leap_airborne(e);
        break;
    case 2:
        actor_homing_leap_rebound(e);
        break;
    case 3:
        actor_homing_leap_fall(e);
        break;
    case 4:
        actor_homing_leap_recover(e);
        break;
    }
}

#undef Node
#undef Actor
#undef ScaleNode
#undef ActorState
#undef Model
#undef ModelPair
#undef Stk3

/* ---- new ---- */
#define Node Node_5
#define Actor Actor_5
#define ScaleNode ScaleNode_5
#define ActorState ActorState_5
#define Model Model_5
#define ModelPair ModelPair_5
#define Stk3 Stk3_5

typedef ModelBlend ScaleNode;
typedef struct Actor Actor;
struct Actor {
    char pad_0[0x118];
    ScaleNode *nodes[2];
    char pad_120[0x371a - 0x120];
    signed char flag371a;
    char pad_371b[0x3732 - 0x371b];
    signed char move;
    signed char kind;
};

typedef void (*ActorFn)(Actor *);
extern ActorFn actor_mirror_group_one_handlers[];
extern void actor_mirror_hop_start(void *);
extern void actor_hop_kind_anim_start(void *);
extern void actor_hop_turn_begin(void *);
extern void actor_mirror_launch_start(void *);
extern void actor_mirror_group_two_anim_seven(void *);
extern void actor_kind_leap_anim_start(void *);
extern void actor_face_target_anim28_begin(void *);
extern void actor_mirror_hop_tick(void *);
extern void actor_hop_settle_tick(void *);
extern void actor_hop_state_tick(void *);
extern void actor_mirror_launch_damp(void *);
extern void actor_integrate_fall_height(void *);
extern void actor_knockdown_phase_dispatch(void *);
extern void actor_air_combo_dispatch(void *);
extern void actor_pitched_launch_dispatch(void *);

void actor_mirror_special_action_begin(Actor *e)
{
    switch (e->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_mirror_group_one_handlers[e->kind](e);
        break;
    case 2:
        actor_mirror_hop_start(e);
        break;
    case 3:
        actor_hop_kind_anim_start(e);
        break;
    case 4:
        actor_hop_turn_begin(e);
        break;
    case 5:
        actor_variant_setup_models_motion((int)e);
        break;
    case 6:
        actor_mirror_launch_start(e);
        break;
    case 7:
        if (!e->flag371a)
            actor_mirror_group_two_anim_seven(e);
        else
            actor_pose33_voice((void *)e);
        break;
    case 8:
        if (!e->flag371a)
            actor_homing_leap_pose7_voice((void *)e);
        else
            actor_homing_pose33_inhibit_voice((void *)e);
        break;
    case 9:
        actor_kind_leap_anim_start(e);
        break;
    case 12:
        if (!e->flag371a)
            actor_homing_leap_pose7_voice((void *)e);
        else
            actor_homing_pose33_inhibit_voice((void *)e);
        break;
    case 13:
        if (!e->flag371a)
            actor_target_hop_start((void *)e);
        else
            actor_target_hop_start((void *)e);
        break;
    case 14:
        actor_face_target_anim28_begin(e);
        break;
    }
    e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
        1.0f;
    e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
        1.0f;
}

void actor_mirror_special_action_tick(Actor *e)
{
    switch (e->move) {
    default:
    case 0:
        if (anim_channels_update_playback((void *)e)) {
            actor_return_to_neutral((void *)e);
            return;
        }
        anim_apply_root_motion_delta((void *)e);
        actor_snap_floor_height_ahead((void *)e);
        actor_integrate_fall_height(e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 2:
        actor_mirror_hop_tick(e);
        break;
    case 3:
        actor_hop_settle_tick(e);
        actor_snap_floor_height_ahead((void *)e);
        actor_integrate_fall_height(e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 4:
        actor_hop_state_tick(e);
        break;
    case 5:
        actor_homing_leap_dispatch((void *)e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 6:
        actor_mirror_launch_damp(e);
        actor_snap_floor_height_ahead((void *)e);
        actor_integrate_fall_height(e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 7:
        if (!e->flag371a)
            actor_knockdown_phase_dispatch(e);
        else
            actor_knockback_stage_dispatch((void *)e);
        actor_snap_floor_height_ahead((void *)e);
        actor_integrate_fall_height(e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 8:
        if (!e->flag371a)
            actor_homing_leap_state_dispatch((void *)e);
        else
            actor_targeted_hop_dispatch((void *)e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 9:
        actor_air_combo_dispatch(e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 12:
        if (!e->flag371a)
            actor_homing_leap_state_dispatch((void *)e);
        else
            actor_targeted_hop_dispatch((void *)e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 13:
        if (!e->flag371a)
            actor_target_hop_phase_dispatch((void *)e);
        else
            actor_target_hop_phase_dispatch((void *)e);
        actor_snap_floor_height_ahead((void *)e);
        actor_integrate_fall_height(e);
        if (actor_landing_check((void *)e, 0, 0) == 2)
            actor_set_action((void *)e, 6, 0);
        break;

    case 14:
        actor_pitched_launch_dispatch(e);
        break;
    }
}

#undef Node
#undef Actor
#undef ScaleNode
#undef ActorState
#undef Model
#undef ModelPair
#undef Stk3
