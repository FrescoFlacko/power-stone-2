/* @unit 0c070320-0c072c6c @fill 00 -extra=a=400 */
#include "ps2_object.h"
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* Falling height, ballistic launches, hop/drop/stagger states and the rear-facing launch sequence (one source file). */
/* Callees shared by every section of the file; each section keeps its own actor view. */
extern void anim_apply_root_motion_delta(void *);
extern void actor_install_indexed_timeline(void *, int);
extern int actor_heading_to_goal_point(void *);
extern int actor_snap_floor_height_ahead(void *);
extern void actor_spawn_landing_surface_effect(void *);
extern void actor_set_action(void *, int, int);
extern void actor_return_to_neutral(void *);
extern void item_enter_state_eight(void *, int, int);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern int actor_find_tagged_opponent_b(void *);
extern int actor_landing_check(void *, int, int);
extern int actor_select_nearest_target(void *, void *);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern unsigned char anim_channels_update_playback(void *);
extern int collision_body_rising(void *);
extern int item_check_player_interaction(void *, int, void *);
extern float math_cos_angle16(int);
extern float math_signed_sqrt(float);
extern float math_sin_angle16(int);
extern void player_sfx_play(int, int);
extern void player_sfx_play_footstep_variant(int, int);
extern void smoke_puff_spawn_colored_single(int, Vec3 *);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern float vector3_length(Vec3 *);

/* Falling height, ballistic launches, heading pushes, hop and dropping-approach states, slide start. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char step, phase, subphase;
    char pad18[4];
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char hit;
    char pad132[0x446 - 0x132];
    signed char turn_flags[2];
    char pad448[0x3721 - 0x448];
    signed char hit_lock;
    char pad3722[0x3747 - 0x3722];
    signed char control;
    char pad3748[0x3760 - 0x3748];
    struct Actor *launch_target;
    char pad3764[0x3768 - 0x3764];
    struct Actor *opponent;
    char pad376c[0x377c - 0x376c];
    struct Actor *target;
    float range;
    char pad3784[0x3790 - 0x3784];
    float jump[2]; /* [0] apex height, [1] flight time */
    char pad3798[0x37a0 - 0x3798];
    float fall_accel, fall_speed;
    char pad37a8[0x380c - 0x37a8];
    Vec3 destination;
} Actor;
extern char actor_hop_turn_target_query[];
extern char actor_target_search_table[];

void actor_integrate_fall_height(Actor *p)
{
    if (!collision_body_rising(p)) {
        p->fall_speed += p->fall_accel;
        p->position.y += p->fall_speed;
    } else {
        p->fall_speed = 0.0f;
    }
}

void actor_launch_ballistic_to_actor(Actor *p, float speed, float gravity, float maximum,
                                     float minimum)
{
    float distance, t, height;
    distance = p->range;
    if (p->kind == 4)
        distance += 100.0f;
    if (distance <= minimum)
        distance = minimum;
    if (distance >= maximum)
        distance = maximum;
    t = -(speed / gravity);
    height = (speed * t - gravity * t * t) / 2.0f;
    p->jump[0] = height + _builtin_fabsf(p->position.y - p->launch_target->position.y);
    p->jump[1] = math_signed_sqrt(p->jump[0] * 2.0f / -gravity) + t;
    distance /= p->jump[1];
    p->velocity.x = math_sin_angle16(p->heading) * distance;
    p->velocity.z = math_cos_angle16(p->heading) * distance;
    p->velocity.y = speed;
    p->acceleration.y = gravity;
    p->acceleration.x = p->acceleration.z = 0.0f;
}

void actor_launch_ballistic_to_target(Actor *p, float speed, float gravity, float maximum,
                                      float minimum)
{
    Vec3 d;
    float distance, t, height;
    d = p->destination;
    d.x -= p->position.x;
    d.y = 0.0f;
    d.z -= p->position.z;
    distance = vector3_length(&d);
    if (p->kind == 4)
        distance += 100.0f;
    if (distance <= minimum)
        distance = minimum;
    if (distance >= maximum)
        distance = maximum;
    t = -(speed / gravity);
    height = (speed * t - gravity * t * t) / 2.0f;
    p->jump[0] = height + _builtin_fabsf(p->position.y - p->destination.y);
    p->jump[1] = math_signed_sqrt(p->jump[0] * 2.0f / -gravity) + t;
    distance /= p->jump[1];
    p->velocity.x = math_sin_angle16(p->heading) * distance;
    p->velocity.z = math_cos_angle16(p->heading) * distance;
    p->velocity.y = speed;
    p->acceleration.y = gravity;
    p->acceleration.x = p->acceleration.z = 0.0f;
}

void actor_push_along_heading(Actor *p, float speed, signed char frames)
{
    p->velocity.x = math_sin_angle16(p->heading) * speed;
    p->velocity.z = math_cos_angle16(p->heading) * speed;
    p->acceleration.x = -p->velocity.x / frames;
    p->acceleration.z = -p->velocity.z / frames;
    p->velocity.y = p->acceleration.y = 0.0f;
    p->timer = frames;
}

void actor_hop_anim_start(Actor *p)
{
    actor_set_animation_pair(p, p->player, 1, 10, p->player, 1, 10);
}

void actor_hop_flight_tick(Actor *p)
{
    if (p->velocity.y <= 0.0f && actor_landing_check(p, 0, 0)) {
        actor_set_action(p, 6, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_hop_kind_anim_start(Actor *p)
{
    if (p->kind != 2 && p->kind != 3)
        actor_set_animation_pair(p, p->player, 1, 8, p->player, 1, 8);
    else
        actor_set_animation_pair(p, p->player, 1, 9, p->player, 1, 9);
}

void actor_hop_settle_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    actor_integrate_fall_height(p);
}

int actor_hop_hit_opponent_light(Actor *p)
{
    if (p->opponent != 0) {
        if (item_check_player_interaction(p->opponent, 2, p) != 0) {
            item_enter_state_eight(p->opponent, p->player, 2);
            player_sfx_play(p->player, 29);
            return 1;
        }
        return 0;
    }
    return 0;
}

int actor_hop_hit_opponent_heavy(Actor *p)
{
    if (p->opponent != 0) {
        if (item_check_player_interaction(p->opponent, 2, p) != 0) {
            item_enter_state_eight(p->opponent, p->player, 3);
            player_sfx_play(p->player, 29);
            return 1;
        }
        return 0;
    }
    return 0;
}

void actor_hop_turn_begin(Actor *p)
{
    int difference;
    if (!p->opponent) {
        actor_set_animation_pair(p, p->player, 1, 12, p->player, 1, 12);
        return;
    }
    actor_select_nearest_target(p, actor_hop_turn_target_query);
    difference = ((p->heading = actor_heading_to_goal_point(p)) -
                  vec_heading_toward(&p->position, &p->opponent->position)) &
                 0xffff;
    if (difference & 0x8000) {
        difference |= 0xffff0000;
    }
    if (difference < 0x4000 && difference > -0x4000) {
        actor_set_animation_pair(p, p->player, 1, 12, p->player, 1, 12);
        p->phase = 0;
    } else {
        p->heading = (p->heading + 0x8000) & 0xffff;
        actor_set_animation_pair(p, -1, 2, 32, -1, 2, 32);
        p->turn_flags[0] = 1;
        p->turn_flags[1] = 1;
        p->phase = 1;
    }
    actor_install_indexed_timeline(p, 44);
}

void actor_hop_strike_tick(Actor *p)
{
    if (p->models[0]->frame == 8.0f) {
        actor_hop_hit_opponent_light(p);
    }
    if (anim_channels_update_playback(p)) {
        p->hit_lock = 0;
        actor_return_to_neutral(p);
    }
}

void actor_hop_dash_tick(Actor *p)
{
    switch (p->subphase) {
    case 0:
        if (anim_channels_update_playback(p)) {
            actor_set_animation_pair(p, p->player, 2, 1, p->player, 2, 1);
            p->velocity.x = math_sin_angle16(p->heading) * 4.0816326f;
            p->velocity.z = math_cos_angle16(p->heading) * 4.0816326f;
            p->velocity.y = 0.0f;
            p->subphase++;
        }
        break;
    case 1:
        if (p->models[0]->frame == 6.0f) {
            actor_hop_hit_opponent_heavy(p);
        }
        vector3_add_in_place(&p->position, &p->velocity);
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
        }
        break;
    }
}

void actor_hop_state_tick(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_hop_strike_tick(p);
        break;
    case 1:
        actor_hop_dash_tick(p);
        break;
    }
}

void actor_hop_launch_begin(Actor *p)
{
    actor_set_animation_pair(p, p->player, 2, 3, p->player, 2, 3);
    p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.y = 20.0f;
    p->acceleration.y = -2.8f;
}

void actor_hop_fall_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p)) {
        p->velocity.y = -20.0f;
        p->acceleration.y = -2.0f;
        actor_set_animation_pair(p, p->player, 2, 4, p->player, 2, 4);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->step++;
    }
}

void actor_drop_approach_tick(Actor *p)
{
    int landing;
    anim_channels_update_playback(p);
    if (!p->target->tag) {
        if (collision_body_rising(p->target) && p->position.y > p->destination.y &&
            math_signed_sqrt(
                (p->position.x - p->destination.x) * (p->position.x - p->destination.x) +
                (p->position.z - p->destination.z) * (p->position.z - p->destination.z)) < 200.0f) {
            p->position.x += (p->destination.x - p->position.x) / 6.0f;
            p->position.z += (p->destination.z - p->position.z) / 6.0f;
        }
    }
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
        p->step++;
        return;
    }
    if ((landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        if (p->kind != 15)
            actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
        else
            actor_set_animation_pair(p, p->player, 2, 9, p->player, 2, 9);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_spawn_landing_surface_effect(p);
        p->step = 5;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_drop_approach_fall_tick(Actor *p)
{
    int hit;
    if (!p->target->tag) {
        if (collision_body_rising(p->target) && p->position.y > p->destination.y &&
            math_signed_sqrt(
                (p->position.x - p->destination.x) * (p->position.x - p->destination.x) +
                (p->position.z - p->destination.z) * (p->position.z - p->destination.z)) < 200.0f) {
            p->position.x += (p->destination.x - p->position.x) / 6.0f;
            p->position.z += (p->destination.z - p->position.z) / 6.0f;
        }
    }
    if (anim_channels_update_playback(p))
        vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->position.y += 180.0f;
        actor_set_animation_pair(p, p->player, 2, 6, p->player, 2, 6);
        p->step++;
        return;
    }
    if (p->velocity.y < 0.0f && (hit = actor_landing_check(p, 0, 0)) != 0) {
        if (hit == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        if (p->kind != 15)
            actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
        else
            actor_set_animation_pair(p, p->player, 2, 9, p->player, 2, 9);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_spawn_landing_surface_effect(p);
        p->step = 5;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_hop_launch_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        p->velocity.x = math_sin_angle16(p->heading) * 1.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 1.0f;
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->velocity.y = 20.0f;
        p->acceleration.y = -1.5f;
        actor_set_animation_pair(p, p->player, 0, 11, p->player, 0, 11);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->step++;
    }
}

void actor_drop_fall_land_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        if (p->kind != 15)
            goto seven;
        actor_set_animation_pair(p, p->player, 2, 9, p->player, 2, 9);
        goto done;
    seven:
        actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
    done:
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_spawn_landing_surface_effect(p);
        p->step++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_drop_landed_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
    }
}

void actor_drop_approach_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_hop_fall_tick(p);
        break;
    case 1:
        actor_drop_approach_tick(p);
        break;
    case 2:
        actor_drop_approach_fall_tick(p);
        break;
    case 3:
        actor_hop_launch_tick(p);
        break;
    case 4:
        actor_drop_fall_land_tick(p);
        break;
    case 5:
        actor_drop_landed_tick(p);
        break;
    }
}

void actor_hop_generic_anim_start(Actor *p)
{
    actor_set_animation_pair(p, -1, 2, 3, -1, 2, 3);
}

void actor_hop_slide_turn_start(Actor *p)
{
    if (!anim_channels_update_playback(p))
        return;
    actor_set_animation_pair(p, p->player, 2, 14, p->player, 2, 14);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->turn_flags[0] = 1;
    p->turn_flags[1] = 1;
    p->heading = (unsigned short)(p->heading + 0x8000);
    player_sfx_play_footstep_variant(p->player, 0);
    actor_select_nearest_target(p, actor_target_search_table + p->kind * 120);
    p->heading = actor_heading_to_goal_point(p);
    if (p->kind != 4)
        actor_push_along_heading(p, 30.0f, 44);
    else
        actor_push_along_heading(p, 15.0f, 84);
    p->velocity.y = 0.0f;
    p->acceleration.y = 0.0f;
    p->control = 4;
    p->step++;
}

typedef ModelBlend Node;
typedef struct SettleActor SettleActor;
struct SettleActor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[19];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    char pad_17[0x1c - 0x17];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    char pad_20[0x28 - 0x20];
    Vec3 position; /* 0x28 */
    char pad_34[0x4c - 0x34];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x131 - 0x120];
    signed char pending; /* 0x131 */
};
extern unsigned int game_frame_counter;

/* Dizzy/stagger tick: trail effect every fourth frame, integrate motion; when grounded or timed out, either stumble (move 2/16) or fall back (move 2/15). */
void actor_stagger_settle_tick(SettleActor *a)
{
    if (!(game_frame_counter & 3)) {
        smoke_puff_spawn_colored_single(a->player, &a->position);
    }
    actor_snap_floor_height_ahead(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (!anim_channels_update_playback(a) && --a->timer != 0) {
        return;
    }
    if (actor_landing_check(a, 0, 0)) {
        actor_set_animation_pair(a, a->player, 2, 16, a->player, 2, 16);
        a->nodes[0]->blend94 = a->nodes[0]->blend98 = 5.0f;
        a->nodes[1]->blend94 = a->nodes[1]->blend98 = 5.0f;
        a->velocity.x *= 0.5f;
        a->velocity.z *= 0.5f;
        a->substep++;
    } else {
        actor_set_animation_pair(a, a->player, 2, 15, a->player, 2, 15);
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
        a->substep = 3;
    }
}

typedef ModelBlend Part;
typedef struct FallActor {
    signed char tag, player;
    char pad2[19];
    signed char step;
    char pad16[6];
    short timer, delay;
    char pad20[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Part *parts[2];
} FallActor;

void actor_hop_drift_wait(FallActor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_hop_fall_land_tick(FallActor *p)
{
    int hit;
    float scale, zero;
    Part *part;

    zero = 0.0f;
    if ((hit = actor_landing_check(p, 0, 0)) != 0 || --p->timer == 0) {
        if (hit != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        actor_set_animation_pair(p, p->player, 2, 16, p->player, 2, 16);
        scale = 5.0f;
        part = p->parts[0];
        part->blend98 = scale;
        part->blend94 = scale;
        part = p->parts[1];
        part->blend98 = scale;
        part->blend94 = scale;
        p->velocity.y = zero;
        p->velocity.x = math_sin_angle16(p->heading) * scale;
        p->velocity.z = math_cos_angle16(p->heading) * scale;
        p->step = 2;
    } else {
        if (p->delay)
            p->delay--;
        else {
            p->acceleration.z = zero;
            p->acceleration.x = zero;
            p->velocity.z = zero;
            p->velocity.x = zero;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        anim_channels_update_playback(p);
    }
}

typedef struct DispatchActor {
    char pad[0x15];
    signed char step;
} DispatchActor;
void actor_hop_slide_state_dispatch(DispatchActor *p)
{
    switch (p->step) {
    case 0:
        actor_hop_slide_turn_start((void *)p);
        break;
    case 1:
        actor_stagger_settle_tick((void *)p);
        break;
    case 2:
        actor_hop_drift_wait((void *)p);
        break;
    case 3:
        actor_hop_fall_land_tick((void *)p);
        break;
    }
}

/* Launch sequence: start animation 3, turn and launch (kind-specific arc), land, then recover. */
typedef ModelBlend LaunchModel;
typedef struct LaunchActor {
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
    LaunchModel *models[2];
    char pad120[17];
    signed char hit;
    char pad132[0x372c - 0x132];
    signed char launch_ready;
} LaunchActor;
extern char actor_target_search_table[];

void actor_rear_launch_anim_start(LaunchActor *p)
{
    actor_set_animation_pair(p, -1, 2, 3, -1, 2, 3);
    anim_channels_update_playback(p);
}

void actor_rear_launch_begin_tick(LaunchActor *p)
{
    int target;
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 13, p->player, 2, 13);
        {
            LaunchModel **models = p->models;
            LaunchModel *second = models[1];
            models[0]->blend9c = models[0]->blenda0 = second->blend9c = second->blenda0 = 1.0f;
        }
        {
            LaunchModel **models = p->models;
            LaunchModel *first = models[0];
            first->blend94 = models[1]->blend94 = first->blend98 = models[1]->blend98 = 1.0f;
        }
        anim_channels_update_playback(p);
        p->heading = (unsigned short)(p->heading + 0x8000);
        player_sfx_play_footstep_variant(p->player, 0);
        target = actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 24);
        if (target && p->player + 1 != target)
            p->heading = actor_heading_to_goal_point(p);
        if (p->kind == 5)
            actor_launch_ballistic_to_target((void *)p, 40.0f, -2.6f, 500.0f, 100.0f);
        else
            actor_launch_ballistic_to_target((void *)p, 35.0f, -3.5f, 500.0f, 100.0f);
        p->phase++;
    }
}

void actor_rear_launch_flight_tick(LaunchActor *p)
{
    int landing;
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && (landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing != 1)
            goto die;
        if (p->hit && actor_find_tagged_opponent_b(p)) {
        die:
            actor_set_action(p, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->phase++;
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_rear_launch_recover_tick(LaunchActor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_rear_launch_finish_tick(LaunchActor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->launch_ready = 1;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_set_action(p, 15, 0);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
    }
}

void actor_rear_launch_dispatch(LaunchActor *p)
{
    switch (p->phase) {
    case 0:
        actor_rear_launch_begin_tick(p);
        break;
    case 1:
        actor_rear_launch_flight_tick(p);
        break;
    case 2:
        actor_rear_launch_recover_tick(p);
        break;
    case 3:
        actor_rear_launch_finish_tick(p);
        break;
    }
}

typedef struct {
    char bytes[120];
} Config;
void actor_select_player_animation(ObjectHead *, int);
void actor_kind_leap_anim_start(ObjectHead *p)
{
    switch (p->kind) {
    case 0:
    case 15:
        actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
        anim_channels_update_playback(p);
        break;
    case 1:
        actor_set_animation_pair(p, p->player, 2, 16, p->player, 2, 16);
        anim_channels_update_playback(p);
        actor_select_player_animation(p, 24);
        break;
    case 2:
        actor_set_animation_pair(p, p->player, 2, 24, p->player, 2, 24);
        anim_channels_update_playback(p);
        break;
    case 3:
        actor_set_animation_pair(p, p->player, 2, 18, p->player, 2, 18);
        anim_channels_update_playback(p);
        break;
    case 5:
        actor_set_animation_pair(p, p->player, 2, 18, p->player, 2, 18);
        anim_channels_update_playback(p);
        break;
    case 4:
        actor_set_animation_pair(p, p->player, 1, 17, p->player, 1, 17);
        anim_channels_update_playback(p);
        break;
    case 6:
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        anim_channels_update_playback(p);
        actor_select_player_animation(p, 26);
        break;
    case 7:
        actor_set_animation_pair(p, p->player, 2, 14, p->player, 2, 14);
        anim_channels_update_playback(p);
        break;
    case 10:
    case 14:
        actor_set_animation_pair(p, p->player, 2, 27, p->player, 2, 27);
        anim_channels_update_playback(p);
        break;
    case 9:
        actor_set_animation_pair(p, p->player, 2, 15, p->player, 2, 15);
        anim_channels_update_playback(p);
        break;
    case 11:
        actor_set_animation_pair(p, p->player, 2, 15, p->player, 2, 15);
        anim_channels_update_playback(p);
        break;
    default:
        actor_set_animation_pair(p, p->player, 2, 13, p->player, 2, 13);
        anim_channels_update_playback(p);
        actor_select_player_animation(p, 24);
        break;
    }
    actor_select_nearest_target(p, &((Config *)actor_target_search_table)[p->kind].bytes[72]);
    p->rotation.y = actor_heading_to_goal_point(p);
    actor_launch_ballistic_to_target((void *)p, 35.0f, -2.0f, 800.0f, 100.0f);
    player_sfx_play_footstep_variant(p->player, 0);
}

#undef Actor
#undef Model
#undef Node
#undef SpeedEntry
#define Actor AirActor
#define Node AirNode
/* Air combo: land or catch, then the landing hold; a launch toward the heading at the kind's speed, the fall into
   animation 189 until landing, the touchdown into animation 197/188, the drift until the landing animation ends,
   and the fall-phase dispatcher. */
typedef struct Actor {
    char tag;
    signed char player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad18[4];
    short timer, w30, w32, w34;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    ModelBlend *nodes[2];
    char pad120[0x131 - 0x120];
    signed char hit;
    char pad132[0x371c - 0x132];
    signed char speed_slot;
    char pad371d[0x3728 - 0x371d];
    signed char landed_kind;
    char pad3729;
    signed char combo;
    char pad372b[0x3790 - 0x372b];
    float speed;
} Actor;
typedef ModelBlend Node;
extern ActorMoveSpeeds actor_move_speed_table[][2];
typedef struct {
    char pad0[0x3720];
    signed char busy;
    char pad3721[0x3938 - 0x3721];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern int actor_check_tagged_opponent_grab(Actor *);
extern void audio_play_default_effect(int);

void actor_air_combo_landing_tick(Actor *p)
{
    int next;
    anim_channels_update_playback(p);
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->hit = 0;
        if ((next = actor_check_tagged_opponent_grab(p)) != 0) {
            p->combo = next - 1;
            switch (p->kind) {
            default:
                p->landed_kind = 0;
                break;
            case 6:
                p->landed_kind = 1;
                break;
            }
            actor_set_action(p, 33, 0);
            if (player_table[p->player].busy == 0)
                audio_play_default_effect(179 + p->player);
            return;
        }
    }
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        if (p->kind == 5) {
            actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
            p->velocity.x = p->velocity.y = p->velocity.z = 0.0f;
            p->acceleration.x = p->acceleration.y = p->acceleration.z = 0.0f;
            p->subphase++;
        } else {
            actor_set_action(p, 6, 0);
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_air_combo_settle_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_air_combo_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_air_combo_landing_tick(p);
        break;
    case 1:
        actor_air_combo_settle_tick(p);
        break;
    }
}

void actor_air_combo_launch_start(Actor *p)
{
    if (collision_body_rising(p)) {
        actor_set_animation_pair(p, -1, 3, 195, -1, 3, 195);
        p->speed = actor_move_speed_table[p->kind][p->speed_slot].speed;
        p->velocity.x = math_sin_angle16(p->heading) * p->speed;
        p->velocity.z = math_cos_angle16(p->heading) * p->speed;
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->velocity.y = 30.0f;
        p->acceleration.y = -1.8f;
        p->timer = 0;
        p->subphase = 0;
    } else {
        actor_set_animation_pair(p, -1, 3, 196, -1, 3, 196);
        p->speed = actor_move_speed_table[p->kind][p->speed_slot].speed;
        p->velocity.x = math_sin_angle16(p->heading) * p->speed;
        p->velocity.z = math_cos_angle16(p->heading) * p->speed;
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->velocity.y = 30.0f;
        p->acceleration.y = -1.8f;
        p->subphase = 1;
    }
    p->hit = 0;
}

void actor_air_combo_fall_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f) {
        if (!p->timer) {
            actor_set_animation_pair(p, -1, 3, 189, -1, 3, 189);
            {
                float scale = 20.0f;
                Node *n = p->nodes[0];
                n->blend98 = scale;
                n->blend94 = scale;
                n = p->nodes[1];
                n->blend98 = scale;
                n->blend94 = scale;
            }
            p->timer++;
        }
        if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
            actor_spawn_landing_surface_effect(p);
            actor_return_to_neutral(p);
            return;
        }
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_air_combo_touchdown_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        if (p->hit)
            actor_set_animation_pair(p, -1, 3, 197, -1, 3, 197);
        else
            actor_set_animation_pair(p, -1, 3, 188, -1, 3, 188);
        actor_spawn_landing_surface_effect(p);
        p->velocity.y = p->acceleration.y = 0.0f;
        p->subphase++;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_air_combo_drift_finish(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_air_combo_fall_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_air_combo_fall_tick(p);
        return;
    case 1:
        actor_air_combo_touchdown_tick(p);
        return;
    case 2:
        actor_air_combo_drift_finish(p);
        return;
    }
}

#undef Actor
#undef Model
#undef Node
#undef SpeedEntry
#define Actor DiveActor
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[16];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad100[205];
    signed char hit;
    char pad306[0x371c - 306];
    signed char b371c;
    char pad371d[0x3790 - 0x371d];
    float f3790;
    char pad3794[0x3818 - 0x3794];
    unsigned short w3818;
};
extern void actor_select_common_animation(Actor *, int);
extern void actor_linked_hit_spawn(Actor *, int);

void actor_dive_drop_begin(Actor *p)
{
    if (collision_body_rising(p)) {
        actor_set_animation_pair(p, -1, 3, 178, -1, 3, 178);
        p->velocity.y = p->acceleration.x = p->acceleration.z = 0.0f;
        p->acceleration.y = -2.0f;
        actor_select_common_animation(p, 6);
        p->subphase = 0;
    } else {
        if (p->w3818 != 927)
            actor_set_animation_pair(p, -1, 3, 159, -1, 3, 159);
        p->f3790 = actor_move_speed_table[p->kind][p->b371c].speed * 1.8f;
        p->velocity.x = math_sin_angle16(p->heading) * p->f3790;
        p->velocity.z = math_cos_angle16(p->heading) * p->f3790;
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->velocity.y = -18.0f;
        p->acceleration.y = 0.0f;
        p->subphase = 1;
        actor_linked_hit_spawn(p, 3);
        p->hit = 0;
    }
}

void actor_dive_drop_hover_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    actor_snap_floor_height_ahead(p);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        p->velocity.y = 0.0f;
        p->acceleration.y = -2.0f;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_dive_drop_fall_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, -1, 3, 160, -1, 3, 160);
        p->velocity.y = p->acceleration.y = 0.0f;
        p->subphase++;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_dive_drop_land_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_dive_drop_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_dive_drop_hover_tick(p);
        break;
    case 1:
        actor_dive_drop_fall_tick(p);
        break;
    case 2:
        actor_dive_drop_land_tick(p);
        break;
    }
}

#undef Actor
#undef Model
#undef Node
#undef SpeedEntry
#define Model TurnModel
#define Actor TurnActor
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase;
    char pad17[5];
    short timer;
    char pad1e[4];
    short count;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130[1];
    signed char hit;
    char pad132[0x168 - 0x132];
    float floor;
    char pad16c[0x17c - 0x16c];
    float lift;
    char pad180[0x446 - 0x180];
    signed char turn_flag, move_flag;
    char pad448[0x371c - 0x448];
    signed char launch;
    char pad371d[0x374b - 0x371d];
    signed char busy;
    char pad374c[0x3768 - 0x374c];
    Actor *target;
    void *held;
    char pad3770[0x3830 - 0x3770];
    short throw_facing;
    char pad3832[0x3850 - 0x3832];
    short target_heading;
};
typedef struct ActorSlot {
    Actor *actor;
    char pad[0x3938 - 4];
} ActorSlot;
extern int game_scene_0c241c20[];
extern ActorSlot player_table_node18[];
extern int actor_align_position_to_pole(Actor *, float);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void camera_all_slots_apply_shake(int);
extern void item_apply_explicit_model_timing(Actor *, int);
extern void item_enter_state_seven(void *, int, int);
extern void actor_attach_picked_item(Actor *, Actor *);
extern void actor_release_held_item_flagged(Actor *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);

#define RESET_BLENDS(p)                                                           \
    (p)->models[0]->blend9c = (p)->models[0]->blenda0 = (p)->models[1]->blend9c = \
        (p)->models[1]->blenda0 = 1.0f;                                           \
    (p)->models[0]->blend94 = (p)->models[1]->blend94 = (p)->models[0]->blend98 = \
        (p)->models[1]->blend98 = 1.0f

void actor_hop_leap_windup_begin(Actor *p)
{
    p->throw_facing = p->facing ^ 0x40;
    p->busy = 1;
    actor_set_animation_pair(p, -1, 2, 31, -1, 2, 31);
    p->timer = 10;
    actor_align_position_to_pole(p, 0.1f);
}

void actor_hop_leap_windup_tick(Actor *p)
{
    p->busy = 1;
    anim_channels_update_playback(p);
    if (--p->timer <= 0) {
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 48);
        p->heading = actor_heading_to_goal_point(p);
        actor_set_animation_pair(p, p->player, 2, 11, p->player, 2, 11);
        RESET_BLENDS(p);
        switch (p->kind) {
        case 3:
            actor_launch_ballistic_to_target((void *)p, 35.0f, -3.5f, 500.0f, 1.0f);
            break;
        case 5:
            actor_launch_ballistic_to_target((void *)p, 45.0f, -2.8f, 500.0f, 1.0f);
            break;
        case 7:
            actor_select_player_animation((void *)p, 23);
            actor_launch_ballistic_to_target((void *)p, 35.0f, -3.5f, 500.0f, 1.0f);
            break;
        case 4:
            actor_launch_ballistic_to_target((void *)p, 45.0f, -2.8f, 400.0f, 1.0f);
            break;
        case 9:
            actor_launch_ballistic_to_target((void *)p, 45.0f, -2.8f, 400.0f, 1.0f);
            break;
        default:
            actor_launch_ballistic_to_target((void *)p, 35.0f, -3.5f, 500.0f, 1.0f);
            break;
        }
        p->timer = 5;
        p->phase++;
    }
}

void actor_hop_leap_flight_tick(Actor *p)
{
    int hit;

    if (--p->timer > 0)
        p->busy = 1;
    anim_channels_update_playback(p);
    if (p->lift < 0.0f)
        p->velocity.y /= 2.0f;
    if (!(p->velocity.y > 0.0f) && (hit = actor_landing_check(p, 0, 0)) != 0) {
        if (hit != 1)
            goto fail;
        if (p->kind == 4) {
            actor_spawn_heavy_landing_effect(p);
            camera_all_slots_apply_shake(game_scene_0c241c20[0]);
            actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
            RESET_BLENDS(p);
            p->phase = 3;
            return;
        }
        if (p->kind == 9) {
            actor_spawn_heavy_landing_effect(p);
            camera_all_slots_apply_shake(game_scene_0c241c20[0]);
            p->heading = (unsigned short)(p->heading + 0x8000);
            actor_set_animation_pair(p, p->player, 2, 4, p->player, 2, 4);
            RESET_BLENDS(p);
            p->phase = 4;
            return;
        }
        if (p->hit && actor_find_tagged_opponent_b(p)) {
            if (p->kind == 7) {
                actor_set_animation_pair(p, p->player, 1, 7, p->player, 1, 7);
                RESET_BLENDS(p);
                p->phase = 3;
            } else
                goto fail;
        } else {
            if (p->kind == 7) {
            fail:
                actor_set_action(p, 6, 0);
                return;
            }
            if (p->kind != 2)
                p->heading = (unsigned short)(p->heading + 0x8000);
            actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
            RESET_BLENDS(p);
            actor_spawn_landing_surface_effect(p);
            p->turn_flag = 1;
            p->timer = 35;
            p->phase++;
            return;
        }
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_hop_leap_land_turn_tick(Actor *p)
{
    int delta, step;

    if (p->timer < 20 && p->timer) {
        delta = (unsigned short)(actor_heading_to_goal_point(p) - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        step = delta / p->timer;
        p->heading = (unsigned short)(p->heading + step);
    }
    if (p->timer)
        p->timer--;
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_hop_leap_recover_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_hop_leap_rebound_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        p->phase--;
        actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
    }
}

void actor_hop_leap_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_hop_leap_windup_tick(p);
        break;
    case 1:
        actor_hop_leap_flight_tick(p);
        break;
    case 2:
        actor_hop_leap_land_turn_tick(p);
        break;
    case 3:
        actor_hop_leap_recover_tick(p);
        break;
    case 4:
        actor_hop_leap_rebound_tick(p);
        break;
    }
}

void actor_item_grab_begin(Actor *p)
{
    actor_set_animation_pair(p, -1, 2, 0, -1, 2, 0);
    item_apply_explicit_model_timing(p, 200);
    *(int *)&p->target_heading = actor_heading_to_goal_point(p);
    p->timer = 10;
    p->count = 0;
}

void actor_item_grab_tick(Actor *p)
{
    int delta, step;

    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, -1, 2, 1, -1, 2, 1);
        if (p->held)
            item_enter_state_seven(p->held, p->player, 0);
        p->phase++;
        return;
    }
    if (!(p->models[0]->frame < 9.0f) && !p->count) {
        if (p->target) {
            if (item_check_player_interaction(p->target, 3, p)) {
                actor_attach_picked_item(p, p->target);
                player_sfx_play(p->player, 47);
            } else {
                actor_release_held_item_flagged(p);
                actor_return_to_neutral(p);
                return;
            }
        }
        p->count++;
    }
    if (p->models[0]->frame > 35.0f && p->timer) {
        delta = (unsigned short)(p->target_heading - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        step = delta / p->timer;
        p->heading = (unsigned short)(p->heading + step);
        p->timer--;
    }
}

void actor_item_grab_release_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 0, p->player, 2, 0);
        actor_release_held_item_flagged(p);
        p->phase++;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_item_grab_finish_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_item_grab_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_item_grab_tick(p);
        break;
    case 1:
        actor_item_grab_release_tick(p);
        break;
    case 2:
        actor_item_grab_finish_tick(p);
        break;
    }
}

void actor_item_grab_or_turn_begin(Actor *p)
{
    int kind = p->kind;

    if (kind != 6 && kind != 7 &&
        (kind == 4 || kind == 5 || kind == 9 || kind == 15 || p->launch)) {
        actor_item_grab_begin(p);
    } else {
        if (p->target) {
            if (item_check_player_interaction(p->target, 3, p)) {
                p->heading = vec_heading_toward(&p->position, &p->target->position);
                p->position.x = p->target->position.x;
                p->position.z = p->target->position.z;
            }
        }
        player_sfx_play(p->player, 14);
        p->throw_facing = p->facing ^ 0x40;
        p->busy = 1;
        *(int *)&p->target_heading = actor_heading_to_goal_point(p);
        actor_set_animation_pair(p, -1, 2, 30, -1, 2, 30);
        p->timer = 20;
    }
}

void actor_turn_toward_hop_brake(Actor *p)
{
    int step;
    unsigned short diff;
    p->busy = 1;
    if (p->timer) {
        diff = p->target_heading - p->heading;
        step = diff / p->timer;
        p->heading = (unsigned short)(p->heading + step);
        p->timer--;
    }
    if (anim_channels_update_playback(p)) {
        p->position.y += 50.0f;
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading((void *)p, 33.0f, 30);
        switch (p->kind) {
        case 7:
            actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
            actor_select_player_animation((void *)p, 22);
            break;
        default:
            actor_set_animation_pair(p, p->player, 2, 9, p->player, 2, 9);
            break;
        }
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->turn_flag = 1;
        p->move_flag = 1;
        p->phase++;
    }
    actor_align_position_to_pole(p, 0.0f);
}

void actor_turn_fall_land_tick(Actor *p)
{
    Vec3 v;
    int hit;

    if (p->kind != 2 && (game_frame_counter & 3) == 0) {
        matrix_extract_origin_thunk(&player_table_node18[p->player].actor->position, &v);
        v.y = p->floor;
        smoke_puff_spawn_colored_single(p->player, &v);
    }
    if ((hit = actor_landing_check(p, 0, 0)) != 0 && hit != 1) {
        actor_set_action(p, 6, 0);
        return;
    }
    if (p->timer) {
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        p->timer--;
    }
    actor_integrate_fall_height((void *)p);
    if ((unsigned char)anim_channels_update_playback(p)) {
        if ((hit = actor_landing_check(p, 0, 0)) != 0 && hit != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        switch (p->kind) {
        case 7:
            actor_return_to_neutral(p);
            return;
        }
        actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
        p->turn_flag = 1;
        p->move_flag = 1;
        p->phase++;
    }
}

void actor_turn_anim_end_handoff(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_turn_or_grab_dispatch(Actor *p)
{
    int kind = p->kind;

    if (kind != 6 && kind != 7 &&
        (kind == 4 || kind == 5 || kind == 9 || kind == 15 || p->launch)) {
        actor_item_grab_dispatch(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_turn_toward_hop_brake(p);
        break;
    case 1:
        actor_turn_fall_land_tick(p);
        break;
    case 2:
        actor_turn_anim_end_handoff(p);
        break;
    }
}

void actor_face_target_anim28_begin(Actor *p)
{
    p->heading = actor_heading_to_goal_point(p);
    actor_set_animation_pair(p, -1, 2, 28, -1, 2, 28);
}
