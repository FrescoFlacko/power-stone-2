/* @unit 0c0b74bc-0c0b8c84 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
extern unsigned char anim_channels_update_playback();
extern void anim_apply_root_motion_delta();
extern void actor_set_animation_pair();
extern void actor_set_action();
extern void actor_return_to_neutral();
extern int actor_landing_check();
extern void vector3_add_in_place();
extern void actor_snap_floor_height_ahead();
extern int actor_heading_to_goal_point();
extern int actor_find_tagged_opponent_b();
extern void smoke_puff_spawn_colored_single();
extern void actor_push_along_heading(void *, int, float);
extern void player_sfx_play_footstep_variant();
#undef Vec3
#undef Model
#define Model S1Model
#undef Actor
#define Actor S1Actor
typedef struct {
    signed char active, player;
    char pad2[38];
    Vec3 position;
    int rx, angle, rz;
    Vec3 scale, velocity, acceleration;
} Actor;

extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_st_ext(float (*)[4]);
void actor_heading_group_one_anim_two(Actor *a4);
void actor_heading_group_one_anim_three(Actor *a4);
void actor_heading_group_one_anim_one(Actor *a4);
float math_cos_angle16(int);
float math_sin_angle16(int);
void actor_heading_launch_damp(Actor *a4);
void actor_heading_hop_tick(Actor *a4);
void actor_heading_launch_start(Actor *a4);
void actor_heading_hop_start(Actor *a4);
void actor_heading_group_one_anim_zero(Actor *a4);
void actor_heading_group_one_anim_zero(Actor *a4)
{

    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x0, ((a4->player)), 0x1, 0x0));
    return;
}

void actor_heading_group_one_anim_one(Actor *a4)
{

    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x1, ((a4->player)), 0x1, 0x1));
    return;
}

void actor_heading_group_one_anim_two(Actor *a4)
{

    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x2, ((a4->player)), 0x1, 0x2));
    return;
}

void actor_heading_group_one_anim_three(Actor *a4)
{

    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x3, ((a4->player)), 0x1, 0x3));
    return;
}

void actor_heading_launch_start(Actor *a4)
{
    float u0;

    u0 = 10.0f;
    a4->velocity.x = ((math_sin_angle16((a4->angle))) * u0);
    a4->velocity.z = ((math_cos_angle16((a4->angle))) * u0);
    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x9, ((a4->player)), 0x1, 0x9));
    return;
}

void actor_heading_launch_damp(Actor *a4)
{
    float divisor;
    a4->position.x += a4->velocity.x;
    a4->position.z += a4->velocity.z;
    divisor = 20.0f;
    a4->velocity.x -= a4->velocity.x / divisor;
    a4->velocity.z -= a4->velocity.z / divisor;
    if ((unsigned char)anim_channels_update_playback(a4)) {
        actor_return_to_neutral(a4);
        return;
    }
    anim_apply_root_motion_delta(a4);
}

void actor_heading_hop_start(Actor *a4)
{

    actor_set_animation_pair(a4, (a4->player), 0x1, 0xA, ((a4->player)), 0x1, 0xA);
    a4->velocity.y = (5.0f);
    a4->acceleration.y = (-0.4000000059604645f);
    return;
}

void actor_heading_hop_tick(Actor *a4)
{
    if (!(a4->velocity.y > 0.0f)) {
        if (actor_landing_check(a4, 0, 0)) {
            actor_set_action(a4, 6, 0);
            return;
        }
    }
    vector3_add_in_place(&a4->position.x, &a4->velocity.x);
    vector3_add_in_place(&a4->velocity.x, &a4->acceleration.x);
    if ((unsigned char)anim_channels_update_playback(a4))
        actor_return_to_neutral(a4);
}

#undef Model
#define Model S2Model
#undef Actor
#define Actor S2Actor
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[19];
    signed char phase;
    char pad17[0x28 - 0x17];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char hit;
    char pad132[0x377c - 0x132];
    char *link;
    char pad3780[0x380c - 0x3780];
    Vec3 anchor;
} Actor;
extern int collision_body_rising(char *);
extern float math_signed_sqrt(float);

typedef ModelBlend ScalePart;
typedef Vec3 ScaleVec3;
typedef struct ScaleActor {
    char pad;
    signed char player;
    char pad2[0x16 - 2];
    signed char phase;
    char pad17[0x28 - 0x17];
    ScaleVec3 position;
    char pad34[0x4c - 0x34];
    ScaleVec3 velocity;
    ScaleVec3 acceleration;
    char pad64[0x118 - 0x64];
    ScalePart *parts[2];
    char pad120[0x131 - 0x120];
    unsigned char field131;
} ScaleActor;


void actor_pair_reset_hover_scales(int actor)
{
    actor_set_animation_pair((Actor *)actor, ((ScaleActor *)actor)->player, 2, 3,
                             ((ScaleActor *)actor)->player, 2, 3);
    ((ScaleActor *)actor)->parts[0]->blend9c = ((ScaleActor *)actor)->parts[0]->blenda0 =
        ((ScaleActor *)actor)->parts[1]->blend9c = ((ScaleActor *)actor)->parts[1]->blenda0 = 1.0f;
    ((ScaleActor *)actor)->parts[0]->blend94 = ((ScaleActor *)actor)->parts[1]->blend94 =
        ((ScaleActor *)actor)->parts[0]->blend98 = ((ScaleActor *)actor)->parts[1]->blend98 = 1.0f;
    ((ScaleActor *)actor)->acceleration.z = 0.0f;
    ((ScaleActor *)actor)->acceleration.x = 0.0f;
    ((ScaleActor *)actor)->velocity.z = 0.0f;
    ((ScaleActor *)actor)->velocity.x = 0.0f;
    ((ScaleActor *)actor)->velocity.y = 0.0f;
    ((ScaleActor *)actor)->acceleration.y = -1.0f;
}

void actor_pair_advance_hover_motion(Actor *actor)
{
    if ((unsigned char)anim_channels_update_playback((Actor *)actor)) {
        actor_set_animation_pair((Actor *)actor, ((ScaleActor *)actor)->player, 2, 4,
                                 ((ScaleActor *)actor)->player, 2, 4);
        ((ScaleActor *)actor)->parts[0]->blend9c = ((ScaleActor *)actor)->parts[0]->blenda0 =
            ((ScaleActor *)actor)->parts[1]->blend9c = ((ScaleActor *)actor)->parts[1]->blenda0 =
                1.0f;
        ((ScaleActor *)actor)->parts[0]->blend94 = ((ScaleActor *)actor)->parts[1]->blend94 =
            ((ScaleActor *)actor)->parts[0]->blend98 = ((ScaleActor *)actor)->parts[1]->blend98 =
                1.0f;
        ((ScaleActor *)actor)->field131 = 0;
        ((ScaleActor *)actor)->phase++;
    }
    vector3_add_in_place((Vec3 *)&((ScaleActor *)actor)->position,
                         (Vec3 *)&((ScaleActor *)actor)->velocity);
    vector3_add_in_place((Vec3 *)&((ScaleActor *)actor)->velocity,
                         (Vec3 *)&((ScaleActor *)actor)->acceleration);
}

void actor_pair_hover_land_tick(Actor *p)
{
    float one;

    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    one = 1.0f;
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = one;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = one;
        p->phase = 4;
        return;
    }
    if (!*p->link) {
        if (collision_body_rising(p->link) && p->position.y > p->anchor.y &&
            math_signed_sqrt((p->position.x - p->anchor.x) * (p->position.x - p->anchor.x) +
                             (p->position.z - p->anchor.z) * (p->position.z - p->anchor.z)) <
                200.0f) {
            p->position.x += (p->anchor.x - p->position.x) / 6.0f;
            p->position.z += (p->anchor.z - p->position.z) / 6.0f;
        }
    }
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = one;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = one;
        p->hit = 0;
        p->phase++;
    }
}

void actor_pair_rise_hit_tick(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->phase = 3;
        return;
    }
    if (!*p->link) {
        if (collision_body_rising(p->link) && p->position.y > p->anchor.y &&
            math_signed_sqrt((p->position.x - p->anchor.x) * (p->position.x - p->anchor.x) +
                             (p->position.z - p->anchor.z) * (p->position.z - p->anchor.z)) <
                200.0f) {
            p->position.x += (p->anchor.x - p->position.x) / 6.0f;
            p->position.z += (p->anchor.z - p->position.z) / 6.0f;
        }
    }
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        actor_set_animation_pair(p, p->player, 2, 6, p->player, 2, 6);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->velocity.y = 20.0f;
        p->acceleration.y = -1.0f;
        p->hit = 0;
        p->phase++;
    }
}

void actor_pair_fall_land_advance(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0))
        p->phase++;
}


void actor_pair_finish_hover_animation(Actor *actor)
{
    if ((unsigned char)anim_channels_update_playback(actor))
        actor_return_to_neutral(actor);
}

void actor_pair_dispatch_hover_phase(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor_pair_advance_hover_motion(actor);
        return;
    case 1:
        actor_pair_hover_land_tick(actor);
        return;
    case 2:
        actor_pair_rise_hit_tick(actor);
        return;
    case 3:
        actor_pair_fall_land_advance(actor);
        return;
    case 4:
        actor_pair_finish_hover_animation(actor);
        return;
    }
}

void actor_pair_play_hover_step(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 2, 7, actor->player, 2, 7);
    player_sfx_play_footstep_variant(actor->player, 1);
}

#undef Model
#define Model S3Model
#undef Actor
#define Actor S3Actor
typedef ModelBlend Model;
typedef struct {
    signed char active, player;
    char pad2[19];
    signed char phase;
    char pad16[6];
    short timer, brake;
    char pad20[8];
    Vec3 position;
    int rx, angle, rz;
    Vec3 scale, velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x446 - 0x120];
    unsigned char flag446, flag447;
    char pad448[0x3747 - 0x448];
    unsigned char mode;
} Actor;

extern unsigned int game_frame_counter;
extern void actor_turn_toward_goal_point(Actor *, int);
extern float math_sin_angle16(int), math_cos_angle16(int);

void actor_begin_component_phase(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 8, p->player, 2, 8);
        {
            Model **pair = p->models;
            register Model *first = pair[0];
            first->blend9c = first->blenda0 = pair[1]->blend9c = pair[1]->blenda0 = 1.0f;
        }
        {
            register Model **pair = p->models;
            pair[0]->blend94 = pair[1]->blend94 = pair[0]->blend98 = pair[1]->blend98 = 1.0f;
        }
        p->flag446 = 1;
        p->flag447 = 1;
        p->angle = (unsigned short)(p->angle + 0x8000);
        actor_turn_toward_goal_point(p, 0x4000);
        actor_push_along_heading(p, 0x2c, 30.0f);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->mode = 4;
        p->phase += 1;
    }
}

void actor_pair_leap_recovery_tick(Actor *p)
{
    if ((game_frame_counter & 3) == 0)
        smoke_puff_spawn_colored_single(p->player, &p->position);
    actor_snap_floor_height_ahead(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p) || --p->timer == 0) {
        if (actor_landing_check(p, 0, 0)) {
            actor_set_animation_pair(p, p->player, 2, 9, p->player, 2, 9);
            p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
            p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
            p->velocity.x *= 0.5f;
            p->velocity.z *= 0.5f;
            ++p->phase;
        } else {
            actor_set_animation_pair(p, p->player, 2, 9, p->player, 2, 9);
            p->timer = 120;
            p->brake = 20;
            p->acceleration.x = -(p->velocity.x / 20.0f);
            p->acceleration.z = -(p->velocity.z / 20.0f);
            p->velocity.y = -3.5f;
            p->acceleration.y = -2.0f;
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->phase = 3;
        }
    }
}

void actor_pair_slide_finish_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_pair_land_or_brake_tick(Actor *p)
{
    if (actor_landing_check(p, 0, 0) || --p->timer == 0) {
        actor_set_animation_pair(p, p->player, 2, 16, p->player, 2, 16);
        p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
        p->velocity.y = 0.0f;
        p->velocity.x = math_sin_angle16(p->angle) * 5.0f;
        p->velocity.z = math_cos_angle16(p->angle) * 5.0f;
        p->phase = 2;
        return;
    }
    if (p->brake)
        p->brake--;
    else
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}

void actor_pair_leap_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_begin_component_phase(p);
        return;
    case 1:
        actor_pair_leap_recovery_tick(p);
        return;
    case 2:
        actor_pair_slide_finish_tick(p);
        return;
    case 3:
        actor_pair_land_or_brake_tick(p);
        return;
    }
}
extern void actor_launch_ballistic_to_target(Actor *, float, float, float, float);

#define PICKUP(p) (*(signed char *)((char *)(p) + 0x131))
typedef struct {
    char pad[22];
    signed char phase;
} LeapState;
#define LEAP_PHASE(p) (((LeapState *)(p))->phase)

void actor_pair_leap_step_cue(Actor *p)
{
    actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
    anim_channels_update_playback(p);
    player_sfx_play_footstep_variant(p->player, 1);
}

void actor_pair_ballistic_launch(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 13, p->player, 2, 13);
        p->angle = actor_heading_to_goal_point(p);
        actor_turn_toward_goal_point(p, 0x4000);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 600.0f, 100.0f);
        PICKUP(p) = 0;
        LEAP_PHASE(p) = 1;
    }
}

void actor_pair_fall_or_pickup(Actor *p)
{
    int landing;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (PICKUP(p) && actor_find_tagged_opponent_b(p)) {
        PICKUP(p) = 0;
        actor_set_animation_pair(p, p->player, 0, 10, p->player, 0, 10);
        LEAP_PHASE(p) = 2;
        return;
    }
    if (p->velocity.y < 0.0f && (landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
        LEAP_PHASE(p) = 3;
    }
}

void actor_pair_pickup_landing(Actor *p)
{
    int landing;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->velocity.y < 0.0f && (landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        LEAP_PHASE(p) = 3;
    }
}

void actor_pair_landing_anim_finish(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_pair_ballistic_phase_dispatch(Actor *p)
{
    switch (LEAP_PHASE(p)) {
    case 0:
        actor_pair_ballistic_launch(p);
        return;
    case 1:
        actor_pair_fall_or_pickup(p);
        return;
    case 2:
        actor_pair_pickup_landing(p);
        return;
    case 3:
        actor_pair_landing_anim_finish(p);
        return;
    }
}

#undef Model
#define Model S4Model
#undef Actor
#define Actor S4Actor
typedef ModelBlend Part;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[19];
    signed char phase;
    char pad17[5];
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Part *parts[2];
    char pad120[0x12e - 0x120];
    short buttons;
    char pad130[0x168 - 0x130];
    float floor;
    char pad16c[0x446 - 0x16c];
    unsigned char lock446, lock447;
    char pad448[0x374b - 0x448];
    signed char held;
    char pad374c[0x3768 - 0x374c];
    struct Actor *opponent;
    char pad376c[0x3830 - 0x376c];
    short mirror_buttons;
} Actor;
extern int item_check_player_interaction(Actor *, int, Actor *);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern int actor_align_position_to_pole(Actor *, float);
typedef struct ActorSlot {
    Actor *actor;
    char pad[0x3938 - 4];
} ActorSlot;
extern unsigned int game_frame_counter;
extern ActorSlot player_table_node18[];
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);

void actor_pair_grab_begin(Actor *p)
{
    if (p->opponent) {
        if (item_check_player_interaction(p->opponent, 3, p)) {
            p->heading = vec_heading_toward(&p->position, &p->opponent->position);
            p->position.x = p->opponent->position.x;
            p->position.z = p->opponent->position.z;
        }
    }
    actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
    p->mirror_buttons = p->buttons ^ 64;
    p->held = 1;
    p->timer = 20;
}

void actor_pair_grab_launch_tick(Actor *p)
{
    int delta;

    p->held = 1;
    if (p->timer) {
        delta = (unsigned short)(actor_heading_to_goal_point(p) - p->heading) / p->timer;
        p->heading = (unsigned short)(p->heading + delta);
        p->timer--;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 11, p->player, 2, 11);
        p->parts[0]->blend9c = p->parts[0]->blenda0 = p->parts[1]->blend9c = p->parts[1]->blenda0 =
            1.0f;
        p->parts[0]->blend94 = p->parts[1]->blend94 = p->parts[0]->blend98 = p->parts[1]->blend98 =
            1.0f;
        p->lock446 = 1;
        p->lock447 = 1;
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 30, 30.0f);
        p->acceleration.y = -1.5f;
        p->position.y += 50.0f;
        p->phase++;
    }
    actor_align_position_to_pole(p, 0.0f);
}

void actor_pair_grab_launch_air_tick(Actor *p)
{
    Vec3 v;

    if (p->kind != 2 && (game_frame_counter & 3) == 0) {
        matrix_extract_origin_thunk(&player_table_node18[p->player].actor->position, &v);
        v.y = p->floor;
        smoke_puff_spawn_colored_single(p->player, &v);
    }
    if (p->timer) {
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        p->timer--;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->lock446 = 1;
        p->lock447 = 1;
        p->phase++;
    }
}

void actor_pair_grab_launch_finish(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_pair_grab_launch_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_pair_grab_launch_tick(p);
        break;
    case 1:
        actor_pair_grab_launch_air_tick(p);
        break;
    case 2:
        actor_pair_grab_launch_finish(p);
        break;
    }
}

#undef Model
#define Model S5Model
#undef Actor
#define Actor S5Actor
typedef ModelBlend Model;
typedef struct {
    signed char active, player;
    char pad2[19];
    signed char phase, step;
    char pad17[5];
    short hits, turn_frames, hold;
    char pad22[0x38 - 0x22];
    int heading;
    char pad3c[0x4c - 0x3c];
    Vec3 velocity;
    char pad58[0x118 - 0x58];
    Model *models[2];
    char pad120[0x3732 - 0x120];
    signed char move, kind_3733;
    char pad3734[0x375a - 0x3734];
    signed char variant;
    char pad375b[0x3850 - 0x375b];
    int turn_delta;
} Actor;
extern void (*const actor_heading_group_one_handlers[])(Actor *);
extern void actor_hop_kind_anim_start(Actor *);
extern void actor_hop_turn_begin(Actor *);
extern void actor_kind_leap_anim_start(Actor *);
extern void actor_face_target_anim28_begin(Actor *);
extern void actor_hop_settle_tick(Actor *);
extern void actor_hop_state_tick(Actor *);
extern void actor_air_combo_dispatch(Actor *);
extern void actor_pitched_launch_dispatch(Actor *);
extern void actor_integrate_fall_height(Actor *);
extern void actor_apply_uniform_model_scale(Actor *, float);
extern void player_voice_play(Actor *, int);
extern void actor_drain_gauge(Actor *, int);
extern void effect_spawn_eight_ring_models(Actor *, int);
extern void effect_spawn_bouncing_particles(Actor *, int);
extern void effect_drift_emitter_spawn(Actor *, int);

void actor_pair_action_begin(Actor *p)
{
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_heading_group_one_handlers[p->kind_3733](p);
        break;
    case 2:
        actor_heading_hop_start((void *)p);
        break;
    case 3:
        actor_hop_kind_anim_start(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_pair_reset_hover_scales((int)p);
        break;
    case 6:
        actor_heading_launch_start((void *)p);
        break;
    case 7:
        actor_pair_play_hover_step((void *)p);
        break;
    case 8:
        actor_pair_leap_step_cue((void *)p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_pair_leap_step_cue((void *)p);
        break;
    case 13:
        actor_pair_grab_begin((void *)p);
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

void actor_pair_action_tick(Actor *p)
{
    switch (p->move) {
    case 0:
    default:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        goto integrate;
    case 2:
        actor_heading_hop_tick((void *)p);
        return;
    case 3:
        actor_hop_settle_tick(p);
        actor_snap_floor_height_ahead(p);
        goto fall;
    case 4:
        actor_hop_state_tick(p);
        return;
    case 5:
        actor_pair_dispatch_hover_phase((void *)p);
        goto land;
    case 6:
        actor_heading_launch_damp((void *)p);
        actor_snap_floor_height_ahead(p);
        goto fall;
    case 7:
        actor_pair_leap_dispatch((void *)p);
        goto integrate;
    case 8:
        actor_pair_ballistic_phase_dispatch((void *)p);
        return;
    case 9:
        actor_air_combo_dispatch(p);
        return;
    case 12:
        actor_pair_ballistic_phase_dispatch((void *)p);
        return;
    case 13:
        actor_pair_grab_launch_dispatch((void *)p);
    integrate:
        actor_snap_floor_height_ahead(p);
    fall:
        actor_integrate_fall_height(p);
    land:
        if (actor_landing_check(p, 0, 0) == 2)
            actor_set_action(p, 6, 0);
        break;
    case 14:
        actor_pitched_launch_dispatch(p);
        return;
    }
}

void actor_pair_ring_burst_states(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_set_animation_pair(p, p->player, 6, 56, p->player, 6, 56);
        actor_apply_uniform_model_scale(p, 2.0f);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        player_voice_play(p, 9);
        p->hits = 0;
        p->turn_frames = 20;
        p->phase++;
    case 1:
        anim_channels_update_playback(p);
        if (p->turn_frames) {
            p->turn_delta = (unsigned short)(actor_heading_to_goal_point(p) - p->heading);
            if (p->turn_delta & 0x8000)
                p->turn_delta |= 0xffff0000;
            p->heading += p->turn_delta / p->turn_frames;
            p->turn_frames--;
        }
        if (!(p->models[0]->frame < 30.0f) && !p->hits) {
            actor_drain_gauge(p, 0);
            player_voice_play(p, 32);
            effect_spawn_eight_ring_models(p, 0);
            p->hits++;
        }
        if (!(p->models[0]->frame < 110.0f)) {
            actor_set_animation_pair(p, p->player, 6, 57, p->player, 6, 57);
            actor_apply_uniform_model_scale(p, 2.0f);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->phase++;
        }
        break;
    default:
        if (anim_channels_update_playback(p)) {
            player_voice_play(p, 33);
            p->velocity.y = 0.0f;
            actor_return_to_neutral(p);
        }
        break;
    }
}

void actor_pair_particle_burst_states(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_set_animation_pair(p, p->player, 6, 63, p->player, 6, 63);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->hits = 0;
        p->turn_frames = 20;
        player_voice_play(p, 10);
        p->phase++;
    case 1:
        anim_channels_update_playback(p);
        if (p->turn_frames) {
            p->turn_delta = (unsigned short)(actor_heading_to_goal_point(p) - p->heading);
            if (p->turn_delta & 0x8000)
                p->turn_delta |= 0xffff0000;
            p->heading += p->turn_delta / p->turn_frames;
            p->turn_frames--;
        }
        if (!(p->models[0]->frame < 45.0f) && !p->hits) {
            actor_drain_gauge(p, 1);
            player_voice_play(p, 34);
            effect_spawn_bouncing_particles(p, 0);
            p->hits++;
        }
        if (anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}

void actor_pair_drift_burst_states(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_set_animation_pair(p, p->player, 6, 56, p->player, 6, 56);
        actor_apply_uniform_model_scale(p, 2.0f);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->hits = 0;
        p->turn_frames = 20;
        p->hold = 80;
        player_voice_play(p, 11);
        p->phase++;
    case 1:
        anim_channels_update_playback(p);
        if (p->turn_frames) {
            p->turn_delta = (unsigned short)(actor_heading_to_goal_point(p) - p->heading);
            if (p->turn_delta & 0x8000)
                p->turn_delta |= 0xffff0000;
            p->heading += p->turn_delta / p->turn_frames;
            p->turn_frames--;
        }
        if (!(p->models[0]->frame < 30.0f) && !p->hits) {
            actor_drain_gauge(p, 1);
            effect_drift_emitter_spawn(p, 1);
            effect_drift_emitter_spawn(p, 0);
            p->hits++;
        }
        if (--p->hold <= 0) {
            actor_set_animation_pair(p, p->player, 6, 57, p->player, 6, 57);
            actor_apply_uniform_model_scale(p, 2.0f);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->phase++;
        }
        break;
    default:
        if (anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}

void actor_pair_burst_variant_dispatch(Actor *p)
{
    switch (p->variant) {
    case 0:
        actor_pair_ring_burst_states(p);
        break;
    case 1:
        actor_pair_particle_burst_states(p);
        break;
    case 2:
        actor_pair_drift_burst_states(p);
        break;
    case 3:
        actor_pair_ring_burst_states(p);
        break;
    case 4:
        actor_pair_particle_burst_states(p);
        break;
    case 5:
        actor_pair_drift_burst_states(p);
        break;
    }
}

void actor_pair_anim49_begin(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 49, p->player, 6, 49);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 20);
    p->step++;
}

void actor_pair_anim49_wait(Actor *p)
{
    if (anim_channels_update_playback(p))
        p->phase++;
}

void actor_pair_anim49_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_pair_anim49_begin(p);
        break;
    case 1:
        actor_pair_anim49_wait(p);
        break;
    }
}
