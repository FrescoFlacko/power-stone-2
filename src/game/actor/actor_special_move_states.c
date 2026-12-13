/* @unit 0c0a12dc-0c0a27a0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_camera.h"
/* Actor special-move states: delayed launch, fall landing, heading chase, dash push,
   rebound landing, timed motion-sprite bursts, the mode dispatcher and the turning
   spin attack (each section keeps its own view of the actor record). */
extern char actor_target_search_table[];
#define actor_target_search_table ((char(*)[120])actor_target_search_table) /* this unit's view */
extern int anim_channels_update_playback(void *);
extern int actor_select_nearest_target(void *, void *);
extern int actor_heading_to_goal_point(void *);
extern void actor_launch_ballistic_to_target(void *, float, float, float, float);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_select_player_animation(void *, int);
extern int actor_landing_check(void *, int, int);
extern int actor_find_tagged_opponent_b(void *);
extern void actor_set_action(void *, int, int);
extern void vector3_add_in_place(void *, void *);
extern void actor_push_along_heading(void *, int, float);
extern void smoke_puff_spawn_colored_single(int, void *);
extern int actor_snap_floor_height_ahead(void *);
extern void actor_integrate_fall_height(void *);
extern void actor_return_to_neutral(void *);
extern void player_sfx_play_footstep_variant(int, int);
extern void anim_apply_root_motion_delta(void *);
extern void effect_spawn_timed_motion_sprite(void *, void *, int, int, float);
extern void matrix_extract_origin_thunk(float *, void *);
extern void actor_drain_gauge(void *, int);
extern void player_voice_play(void *, int);
extern unsigned int game_frame_counter;
extern int actor_stick_heading(void *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
#define Model Model_s1
#define Actor Actor_s1
/* Hold, then aim at the kind's target point, play animation 11 and launch a ballistic jump. */
typedef ModelBlend Model;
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
    char pad64[180];
    Model *models[2];
    char pad120[0x374b - 0x120];
    signed char hold;
} Actor;

void actor_delayed_launch_anim11(Actor *p)
{
    p->hold = 1;
    anim_channels_update_playback(p);
    if (--p->timer <= 0) {
        actor_select_nearest_target(p, *actor_target_search_table + p->kind * 120 + 48);
        p->heading = actor_heading_to_goal_point(p);
        actor_set_animation_pair(p, p->player, 2, 11, p->player, 2, 11);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_select_player_animation(p, 23);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
        p->timer = 5;
        p->phase++;
    }
}
#undef Model
#undef Actor
#define Vector Vector_s2
#define Model Model_s2
#define Pair Pair_s2
#define Actor Actor_s2
typedef Vec3 Vector;
typedef ModelBlend Model;
typedef struct Pair {
    Model *first, *second;
} Pair;
typedef struct Actor {
    signed char unused0, id;
    char pad02[19];
    signed char phase, state;
    char pad17[5];
    short timer, aux1, aux2;
    char pad22[6];
    Vector position;
    char pad34[4];
    int flags;
    char pad3c[16];
    Vector velocity, next_position;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char landing;
    char pad132[74];
    float force;
    char pad180[13771];
    signed char mark;
} Actor;
#define RESET_BLEND(actor, one)           \
    {                                     \
        {                                 \
            Pair *pair = &(actor)->pair;  \
            Model *second = pair->second; \
            Model *first = pair->first;   \
            second->d = (one);            \
            second->c = (one);            \
            first->d = (one);             \
            first->c = (one);             \
        }                                 \
        {                                 \
            Pair *pair = &(actor)->pair;  \
            Model *second = pair->second; \
            Model *first = pair->first;   \
            second->b = (one);            \
            first->b = (one);             \
            second->a = (one);            \
            first->a = (one);             \
        }                                 \
    }

void actor_fall_landing_anim7_tick(Actor *actor)
{
    if (--actor->timer > 0)
        actor->mark = 1;
    anim_channels_update_playback(actor);
    if (actor->force < 0.0f)
        actor->velocity.y /= 2.0f;
    if (!(actor->velocity.y > 0.0f) && actor_landing_check(actor, 0, 0)) {
        if (actor->landing && actor_find_tagged_opponent_b(actor)) {

            actor_set_animation_pair(actor, actor->id, 1, 7, actor->id, 1, 7);
            actor->models[0]->blend9c = actor->models[0]->blenda0 = actor->models[1]->blend9c =
                actor->models[1]->blenda0 = 1.0f;
            actor->models[0]->blend94 = actor->models[1]->blend94 = actor->models[0]->blend98 =
                actor->models[1]->blend98 = 1.0f;
            actor->state = 3;
            actor->timer = 2;
            actor->aux1 = 0;
            actor->aux2 = 0;
        } else {
            actor_set_action(actor, 6, 0);
            return;
        }
    }
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->next_position);
}
#undef Vector
#undef Model
#undef Pair
#undef Actor
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase, state;
    char pad23[5];
    short timer, frame, aux;
    char pad34[6];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[0x3731 - 288];
    signed char locked, mode, sub;
    char pad14132[0x375a - 0x3734];
    signed char special;
    char pad14171[0x3850 - 0x375b];
    int turn;
} Actor;

void actor_heading_chase_countdown_tick(Actor *p)
{
    int delta;
    short timer = p->timer;
    if (timer < 20 && timer) {
        delta = (unsigned short)(actor_heading_to_goal_point(p) - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        delta = delta / p->timer;
        p->heading = (unsigned short)(p->heading + delta);
    }
    if (p->timer)
        p->timer--;
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_timed_motion_burst_tick(Actor *p);

void actor_launch_landing_state_dispatch(Actor *p)
{
    switch (p->state) {
    case 0:
        actor_delayed_launch_anim11((Actor_s1 *)p);
        return;
    case 1:
        actor_fall_landing_anim7_tick((Actor_s2 *)p);
        return;
    case 2:
        actor_heading_chase_countdown_tick(p);
        return;
    case 3:
        actor_timed_motion_burst_tick(p);
        return;
    }
}
#define Model Model_s3
#define Actor Actor_s3
typedef ModelBlend Model;
typedef struct Actor {
    char tag;
    signed char player, kind;
    char pad3[18];
    signed char phase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    int rotation[3];
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[806];
    signed char flags[2];
    char pad1096[13055];
    signed char action;
} Actor;
void actor_dash_push_start(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->flags[0] = 1;
        p->flags[1] = 1;
        anim_channels_update_playback(p);
        actor_select_nearest_target(p, actor_target_search_table[p->kind]);
        p->rotation[1] = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 33, 30.0f);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->action = 4;
        p->phase++;
    }
}
void actor_dash_push_tick(Actor *p)
{
    if (!(game_frame_counter & 3))
        smoke_puff_spawn_colored_single(p->player, &p->position);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    if (p->timer) {
        p->timer--;
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
    }
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_dash_push_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_dash_push_start(p);
        break;
    case 1:
        actor_dash_push_tick(p);
        break;
    }
}
#undef Model
#undef Actor
#define Model Model_s4
#define Actor Actor_s4
#define PlayerModel PlayerModel_s4
#define PlayerModelSlot PlayerModelSlot_s4
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase, state;
    char pad23[5];
    short timer, frame, aux;
    char pad34[6];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[0x131 - 288];
    signed char landing;
    char pad306[0x17c - 306];
    float force;
    char pad384[0x3731 - 384];
    signed char locked;
    char pad14130[0x375a - 0x3732];
    signed char special;
} Actor;
typedef ModelPart PlayerModel;
typedef struct {
    PlayerModel *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
extern PlayerModelSlot player_table_node12[];
void actor_rebound_target_launch_tick(Actor *p)
{
    int target;
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 11, p->player, 2, 11);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        p->heading = (unsigned short)(p->heading + 0x8000);
        player_sfx_play_footstep_variant(p->player, 0);
        target = actor_select_nearest_target(p, actor_target_search_table[p->kind] + 24);
        if (target != 0 && p->player + 1 != target)
            p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
        p->phase++;
    }
}
void actor_land_turn_anim12_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        if (p->landing && actor_find_tagged_opponent_b(p)) {
            p->heading = actor_heading_to_goal_point(p);
            p->timer = 20;
            p->frame = 0;
            actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->phase++;
        } else {
            actor_set_action(p, 6, 0);
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_rebound_effect_countdown_tick(Actor *p)
{
    Vec3 position;
    if (p->timer) {
        p->timer--;
        matrix_extract_origin_thunk(player_table_node12[p->player].model->transform, &position);
        if (p->timer % 3 == 0) {
            effect_spawn_timed_motion_sprite(p, &position, 15, 0, p->frame * 0.02f + 0.05f);
            p->frame++;
        }
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}
void actor_rebound_anim12_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_rebound_target_launch_tick(p);
        return;
    case 1:
        actor_land_turn_anim12_tick(p);
        return;
    case 2:
        actor_rebound_effect_countdown_tick(p);
        return;
    }
}
void actor_anim_finish_or_advance(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}
#undef Model
#undef Actor
#undef PlayerModel
#undef PlayerModelSlot
typedef struct {
    int start, end, bone, period, kind;
    float base, step;
} Burst;
typedef struct {
    Burst burst[2];
} BurstPair;
extern BurstPair actor_motion_burst_windows[];
typedef ModelPart BoneModel;
typedef struct {
    BoneModel *bones[12];
    char pad48[0x3938 - 48];
} PlayerBones;
extern PlayerBones player_table_node0[];
typedef CameraHeading StickBase;
extern StickBase player_camera_headings[];
extern void (*actor_special_mode_sub_handlers[])(Actor *);
extern void actor_hop_flight_tick(Actor *), actor_hop_settle_tick(Actor *),
    actor_hop_state_tick(Actor *);
extern void actor_drop_approach_dispatch(Actor *), actor_air_combo_dispatch(Actor *);
extern void actor_turn_or_grab_dispatch(Actor *), actor_pitched_launch_dispatch(Actor *);
extern int actor_stick_held(Actor *);
extern void effect_spawn_staggered_model(Actor *, int);

void actor_timed_motion_burst_tick(Actor *p)
{
    Vec3 position;
    p->frame++;
    if (actor_motion_burst_windows[p->timer].burst[0].start) {
        if (actor_motion_burst_windows[p->timer].burst[0].start <= p->frame &&
            actor_motion_burst_windows[p->timer].burst[0].end >= p->frame) {
            matrix_extract_origin_thunk(
                player_table_node0[p->player]
                    .bones[actor_motion_burst_windows[p->timer].burst[0].bone]
                    ->transform,
                &position);
            if (p->frame % actor_motion_burst_windows[p->timer].burst[0].period == 0) {
                effect_spawn_timed_motion_sprite(
                    p, &position, actor_motion_burst_windows[p->timer].burst[0].kind, 2,
                    actor_motion_burst_windows[p->timer].burst[0].base +
                        p->aux * actor_motion_burst_windows[p->timer].burst[0].step);
                p->aux++;
            }
        }
    }
    if (actor_motion_burst_windows[p->timer].burst[1].start) {
        if (actor_motion_burst_windows[p->timer].burst[1].start <= p->frame &&
            actor_motion_burst_windows[p->timer].burst[1].end >= p->frame) {
            matrix_extract_origin_thunk(
                player_table_node0[p->player]
                    .bones[actor_motion_burst_windows[p->timer].burst[1].bone]
                    ->transform,
                &position);
            if (p->frame % actor_motion_burst_windows[p->timer].burst[1].period == 0) {
                effect_spawn_timed_motion_sprite(
                    p, &position, actor_motion_burst_windows[p->timer].burst[1].kind, 2,
                    actor_motion_burst_windows[p->timer].burst[1].base +
                        p->aux * actor_motion_burst_windows[p->timer].burst[1].step);
                p->aux++;
            }
        }
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_timed_motion_burst_entry(Actor *p)
{
    actor_timed_motion_burst_tick(p);
}

void actor_special_mode_state_dispatch(Actor *p)
{
    switch (p->mode) {
    case 0:
        actor_special_mode_sub_handlers[p->sub](p);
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
        actor_drop_approach_dispatch(p);
        break;
    case 6:
        actor_timed_motion_burst_entry(p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        break;
    case 7:
        actor_dash_push_dispatch((Actor_s3 *)p);
        break;
    case 8:
        actor_rebound_anim12_dispatch((Actor_s4 *)p);
        break;
    case 9:
        actor_air_combo_dispatch(p);
        break;
    case 12:
        actor_launch_landing_state_dispatch(p);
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

void actor_spin_attack_begin(Actor *p)
{
    p->phase++;
    actor_drain_gauge(p, 0);
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 9);
    p->frame = 0;
    if (p->locked == 0) {
        p->aux = 4;
        p->turn = actor_heading_to_goal_point(p);
    } else {
        p->aux = 0;
    }
}

void actor_spin_attack_windup_tick(Actor *p)
{
    int delta;
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (p->aux) {
        delta = (unsigned short)((short)p->turn - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        p->heading = (unsigned short)(p->heading + delta / p->aux);
        p->aux--;
    }
    if (p->frame < 120)
        p->frame++;
    if (p->frame > 9) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
        p->frame = 0;
    }
}

void actor_spin_attack_steer_tick(Actor *p)
{
    anim_channels_update_playback(p);
    p->frame++;
    if (p->frame == 10)
        player_voice_play(p, 32);
    if (p->frame >= 10) {
        if (p->frame % 5 == 0) {
            p->aux++;
            if (p->locked == 0) {
                p->heading = actor_heading_to_goal_point(p);
            } else if (actor_stick_held(p)) {
                p->turn = (unsigned short)(player_camera_headings[p->player].angle +
                                           actor_stick_heading(p) - p->heading);
                if (p->turn & 0x8000)
                    p->turn |= 0xffff0000;
                if (p->turn > 910 || p->turn < -910) {
                    if (p->turn > 0)
                        p->turn = 910;
                    else
                        p->turn = -910;
                    p->heading = (unsigned short)(p->heading + (short)p->turn);
                }
            }
            effect_spawn_staggered_model(p, p->aux);
        }
    }
    if (p->frame == 40) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 1, 15, p->player, 1, 15);
    }
}

void actor_spin_attack_finish_tick(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->special = 0;
        actor_return_to_neutral(p);
    }
}

void actor_spin_attack_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_spin_attack_begin(p);
        return;
    case 1:
        actor_spin_attack_windup_tick(p);
        return;
    case 2:
        actor_spin_attack_steer_tick(p);
        return;
    case 3:
        actor_spin_attack_finish_tick(p);
        return;
    }
}
#define Model Model_s20
#define Actor Actor_s20
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase, state;
    char pad23[5];
    short timer, frame, aux;
    char pad34[6];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[0x131 - 288];
    signed char landing;
    char pad306[0x17c - 306];
    float force;
    char pad384[0x3731 - 384];
    signed char locked;
    char pad14130[0x375a - 0x3732];
    signed char special;
} Actor;
void actor_start_anim20_fall(Actor *p)
{
    p->phase++;
    actor_drain_gauge(p, 0);
    actor_set_animation_pair(p, p->player, 1, 20, p->player, 1, 20);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 9);
    player_voice_play(p, 34);
    p->timer = 0;
}
void actor_anim20_launch_fall(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 0, 9, p->player, 0, 9);
        p->velocity.y = 0.0f;
        p->acceleration.y = -1.0f;
    }
}
void actor_anim20_land_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 0, 10, p->player, 0, 10);
    }
}
void actor_anim20_finish_tick(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->special = 0;
        actor_return_to_neutral(p);
    }
}
void actor_anim20_fall_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_start_anim20_fall(p);
        break;
    case 1:
        actor_anim20_launch_fall(p);
        break;
    case 2:
        actor_anim20_land_tick(p);
        break;
    case 3:
        actor_anim20_finish_tick(p);
        break;
    }
}
#undef Model
#undef Actor
#define Model Model_s18
#define Actor Actor_s18
/* Timed event state: stop and play animation 18, fire events at frames 19 and 32, release after 80. */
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
    char pad120[0x375a - 0x120];
    signed char busy;
} Actor;

void actor_event_stop_anim18(Actor *p)
{
    p->phase++;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->timer = 0;
}

void actor_event_timed_cues(Actor *p)
{
    p->timer++;
    if (p->timer == 19)
        player_voice_play(p, 11);
    if (p->timer == 32)
        actor_drain_gauge(p, 1);
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (p->timer > 80) {
        p->busy = 0;
        actor_return_to_neutral(p);
    }
}

void actor_event_anim18_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_event_stop_anim18(p);
        break;
    case 1:
        actor_event_timed_cues(p);
        break;
    }
}
#undef Model
#undef Actor
#define Model Model_s19
#define Actor Actor_s19
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase, state;
    char pad23[5];
    short timer, frame, aux;
    char pad34[6];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[0x131 - 288];
    signed char landing;
    char pad306[0x17c - 306];
    float force;
    char pad384[0x3731 - 384];
    signed char locked;
    char pad14130[0x375a - 0x3732];
    signed char special;
} Actor;
void actor_start_anim19_timed_fall(Actor *p)
{
    p->phase++;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 19, p->player, 1, 19);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->timer = 0;
}
void actor_anim19_frame_cues(Actor *p)
{
    anim_channels_update_playback(p);
    p->timer++;
    if (p->timer == 32)
        actor_drain_gauge(p, 1);
    if (p->timer == 19)
        player_voice_play(p, 11);
    if (p->timer == 72) {
        p->phase++;
        p->velocity.y = 0.0f;
        p->acceleration.y = -1.0f;
    }
}
void actor_anim19_land_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 0, 10, p->player, 0, 10);
    }
}
void actor_anim19_finish_tick(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->special = 0;
        actor_return_to_neutral(p);
    }
}
void actor_anim19_timed_fall_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_start_anim19_timed_fall(p);
        break;
    case 1:
        actor_anim19_frame_cues(p);
        break;
    case 2:
        actor_anim19_land_tick(p);
        break;
    case 3:
        actor_anim19_finish_tick(p);
        break;
    }
}
#undef Model
#undef Actor
#define Model Model_s19t
#define Actor Actor_s19t
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase, state;
    char pad23[5];
    short timer, frame, aux;
    char pad34[6];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[0x131 - 288];
    signed char landing;
    char pad306[0x17c - 306];
    float force;
    char pad384[0x3731 - 384];
    signed char locked;
    char pad14130[0x375a - 0x3732];
    signed char special;
} Actor;
void actor_start_anim19_turn_delay(Actor *p)
{
    p->phase++;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->velocity.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->acceleration.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 19, p->player, 1, 19);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 10);
    player_voice_play(p, 37);
    p->timer = 0;
}
void actor_anim19_turn_delay_tick(Actor *p)
{
    if (!p->locked)
        p->heading = actor_heading_to_goal_point(p);
    anim_channels_update_playback(p);
    p->timer++;
    if (p->timer == 18) {
        p->phase++;
        actor_drain_gauge(p, 2);
        p->timer = 0;
    }
}
#undef Model
#undef Actor
#define Actor Actor_sds
/* Drifting stun: clamp and integrate the drift, steer by the stick or let the drift decay, face the steering
   heading unless grabbed, and fall after 180 frames. */
typedef struct Actor {
    signed char active, player;
    char pad2[19];
    signed char phase;
    char pad16[6];
    short timer;
    char pad1e[0x28 - 0x1e];
    Vec3 position;
    int pitch, heading;
    char pad3c[0x4c - 0x3c];
    Vec3 velocity, acceleration;
    char pad64[0x42c - 0x64];
    unsigned short buttons;
    char pad42e[0x3731 - 0x42e];
    signed char grabbed;
} Actor;
#define DECAY(v)                          \
    if (1.0f > (0.0f > (v) ? -(v) : (v))) \
        (v) = 0.0f;                       \
    else if ((v) > 0.0f)                  \
        (v) -= d;                         \
    else if (0.0f > (v))                  \
    (v) += d

void actor_drift_stun_tick(Actor *p)
{
    int a;
    float d;
    if (p->velocity.x > 10.0f)
        p->velocity.x = 10.0f;
    if (-10.0f > p->velocity.x)
        p->velocity.x = -10.0f;
    if (p->velocity.y > 10.0f)
        p->velocity.y = 10.0f;
    if (-10.0f > p->velocity.y)
        p->velocity.y = -10.0f;
    if (p->velocity.z > 10.0f)
        p->velocity.z = 10.0f;
    if (-10.0f > p->velocity.z)
        p->velocity.z = -10.0f;
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->buttons & 0x3c00) {
        a = (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
        p->acceleration.x = math_sin_angle16(a) * 1.0f;
        p->acceleration.y = 0.0f;
        p->acceleration.z = math_cos_angle16(a) * 1.0f;
    } else {
        p->acceleration.x = 0.0f;
        p->acceleration.y = 0.0f;
        p->acceleration.z = 0.0f;
        d = 0.5f;
        DECAY(p->velocity.x);
        DECAY(p->velocity.y);
        DECAY(p->velocity.z);
    }
    if (p->grabbed == 0)
        p->heading = actor_heading_to_goal_point(p);
    p->timer++;
    if (p->timer == 180) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 0, 9, p->player, 0, 9);
        p->velocity.y = 0.0f;
        p->acceleration.y = -1.0f;
    }
}
#undef Actor
#define Model Model_sn
#define Actor Actor_sn
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase, state;
    char pad23[5];
    short timer, frame, aux;
    char pad34[6];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[0x375a - 288];
    signed char special;
} Actor;
void actor_drift_stun_land_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 0, 10, p->player, 0, 10);
    }
}
void actor_drift_stun_finish_tick(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->special = 0;
        actor_return_to_neutral(p);
    }
}
void actor_drift_stun_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_start_anim19_turn_delay((Actor_s19t *)p);
        break;
    case 1:
        actor_anim19_turn_delay_tick((Actor_s19t *)p);
        break;
    case 2:
        actor_drift_stun_tick((Actor_sds *)p);
        break;
    case 3:
        actor_drift_stun_land_tick(p);
        break;
    default:
        actor_drift_stun_finish_tick(p);
        break;
    }
}
#undef Model
#undef Actor
void actor_special_state_dispatch(Actor *p)
{
    switch (p->special) {
    case 0:
        actor_spin_attack_dispatch(p);
        break;
    case 1:
        actor_event_anim18_dispatch((Actor_s18 *)p);
        break;
    case 2:
        actor_drift_stun_dispatch((Actor_sn *)p);
        break;
    case 3:
        actor_anim20_fall_dispatch((Actor_s20 *)p);
        break;
    case 4:
        actor_anim19_timed_fall_dispatch((Actor_s19 *)p);
        break;
    case 5:
        actor_drift_stun_dispatch((Actor_sn *)p);
        break;
    }
}
