/* @unit 0c092858-0c0938dc @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3 Vec;
typedef struct Actor Actor;
struct Actor {
    signed char flags, player;
    char pad2[26];
    short timer;
    char pad30[10];
    Vec position;
    int pitch, heading;
    char pad60[0x12e - 0x3c];
    short buttons;
    char pad304[0x371a - 0x130];
    signed char airborne;
    char pad14107[0x374b - 0x371b];
    signed char active;
    char pad14156[0x3768 - 0x374c];
    Actor *target;
    char pad14188[0x3830 - 0x376c];
    short mapped_buttons;
};
extern void actor_item_grab_begin(Actor *);
extern int item_check_player_interaction(Actor *, int, Actor *);
extern int vec_heading_toward(Vec *, Vec *);
extern void player_sfx_play(int, int);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);

void actor_setup_target_snap(Actor *actor)
{
    if (actor->airborne) {
        actor_item_grab_begin(actor);
    } else {
        if (actor->target) {
            if (item_check_player_interaction(actor->target, 3, actor)) {
                actor->heading = vec_heading_toward(&actor->position, &actor->target->position);
                actor->position.x = actor->target->position.x;
                actor->position.z = actor->target->position.z;
            }
        }
        player_sfx_play(actor->player, 14);
        actor->mapped_buttons = actor->buttons ^ 64;
        actor->active = 1;
        actor_set_animation_pair(actor, -1, 2, 30, -1, 2, 30);
        actor->timer = 20;
    }
}

/* Skid reaction: turn toward the target and launch, skid on contact, slide back, recover, and the state dispatcher. */
typedef ModelBlend Node;
typedef struct SkidActor SkidActor;
struct SkidActor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[19];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    char pad_20[8];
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
    char pad_132[0x446 - 0x132];
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x371a - 0x448];
    signed char airborne; /* 0x371a */
    char pad_371b[0x374b - 0x371b];
    signed char active; /* 0x374b */
};
extern int actor_heading_to_goal_point(SkidActor *);
extern unsigned char anim_channels_update_playback(void *);

extern void actor_push_along_heading(SkidActor *, int, float);
extern int actor_align_position_to_pole(SkidActor *, float);
extern int actor_find_tagged_opponent_b(void *);
extern void actor_return_to_neutral(void *);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern void anim_apply_root_motion_delta(SkidActor *);
extern void actor_item_grab_dispatch(SkidActor *);

void actor_turn_toward_target_launch_tick(SkidActor *p)
{
    long step;
    p->active = 1;
    if (p->timer) {
        step = ((unsigned short)(actor_heading_to_goal_point(p) - p->heading)) / p->timer;
        p->heading = (unsigned short)(p->heading + step);
        p->timer--;
    }
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
        p->nodes[0]->blend9c =
            (p->nodes[0]->blenda0 = (p->nodes[1]->blend9c = (p->nodes[1]->blenda0 = 1.0f)));
        p->nodes[0]->blend94 =
            (p->nodes[1]->blend94 = (p->nodes[0]->blend98 = (p->nodes[1]->blend98 = 1.0f)));
        p->flag_446 = 1;
        p->flag_447 = 1;
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 30, 30.0f);
        p->velocity.y = 0.0f;
        p->acceleration.x = p->acceleration.y = p->acceleration.z = 0.0f;
        p->pending = 0;
        p->phase++;
    }
    actor_align_position_to_pole(p, 0.0f);
}

void actor_skid_contact_tick(SkidActor *a)
{
    if (a->pending && actor_find_tagged_opponent_b(a)) {
        a->pending = 0;
        actor_set_animation_pair(a, a->player, 2, 8, a->player, 2, 8);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        actor_push_along_heading(a, 30, 10.0f);
        a->phase++;
    }
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    a->velocity.x -= a->velocity.x / 30.0f;
    a->velocity.z -= a->velocity.z / 30.0f;
    if (anim_channels_update_playback(a)) {
        a->flag_446 = 1;
        a->flag_447 = 1;
        actor_return_to_neutral(a);
    }
}

void actor_skid_hop_back_tick(SkidActor *a)
{
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    a->velocity.x -= a->velocity.x / 20.0f;
    a->velocity.z -= a->velocity.z / 20.0f;
    if (anim_channels_update_playback(a)) {
        actor_set_animation_pair(a, a->player, 2, 9, a->player, 2, 9);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        actor_push_along_heading(a, 30, -10.0f);
        a->velocity.y = 15.0f;
        a->acceleration.y = -1.0f;
        a->phase++;
        return;
    }
    anim_apply_root_motion_delta(a);
}

void actor_skid_recover_tick(SkidActor *a)
{
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}

void actor_skid_state_dispatch(SkidActor *a)
{
    if (a->airborne) {
        actor_item_grab_dispatch(a);
        return;
    }
    switch (a->phase) {
    case 0:
        actor_turn_toward_target_launch_tick(a);
        break;
    case 1:
        actor_skid_contact_tick(a);
        break;
    case 2:
        actor_skid_hop_back_tick(a);
        break;
    case 3:
        actor_skid_recover_tick(a);
        break;
    }
}


typedef ModelBlend Model;
typedef struct HopActor {
    signed char tag, player, kind;
    char pad3[18];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad24[4];
    Vec3 position; /* 0x28 */
    int pitch, heading, spin; /* 0x34 */
    char pad40[12];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad64[0x118 - 0x64];
    Model *models[2]; /* 0x118 */
    char pad120[0x131 - 0x120];
    signed char hit; /* 0x131 */
    char pad132[0x17c - 0x132];
    float field_17c; /* 0x17c */
    char pad180[0x446 - 0x180];
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad448[0x371a - 0x448];
    signed char airborne; /* 0x371a */
    char pad371b[0x3728 - 0x371b];
    signed char field_3728; /* 0x3728 */
    char pad3729;
    signed char field_372a; /* 0x372a */
    char pad372b[0x3732 - 0x372b];
    signed char move, kind_3733;
    char pad3734[0x3746 - 0x3734];
    signed char field_3746; /* 0x3746 */
    char pad3747[0x374b - 0x3747];
    signed char active; /* 0x374b */
    char pad374c[0x375a - 0x374c];
    signed char mode_375a; /* 0x375a */
    char pad375b[0x3760 - 0x375b];
    struct HopActor *target; /* 0x3760 */
    char pad3764[0x3780 - 0x3764];
    float range; /* 0x3780 */
    char pad3784[0x380c - 0x3784];
    Vec3 goal; /* 0x380c */
} HopActor;

extern int collision_body_rising(HopActor *);

extern int actor_landing_check(HopActor *, int, int);
extern void player_voice_play(HopActor *, int);
extern void player_env_cue_play_bank1(int, int);


extern float math_cos_angle16(int);
extern float math_sin_angle16(int);


void actor_hop_launch_start(HopActor *a)
{
    actor_set_animation_pair(a, a->player, 2, 3, a->player, 2, 3);
    a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c = a->models[1]->blenda0 =
        1.0f;
    a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 = a->models[1]->blend98 =
        1.0f;
    player_voice_play(a, 0);
    a->velocity.x = a->velocity.z = a->acceleration.x = a->acceleration.z = 0.0f;
    a->velocity.y = 20.0f;
    a->acceleration.y = -1.5f;
}

void actor_hop_rise_tick(HopActor *a)
{
    if (anim_channels_update_playback(a)) {
        actor_set_animation_pair(a, a->player, 2, 4, a->player, 2, 4);
        a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
            a->models[1]->blenda0 = 1.0f;
        a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
            a->models[1]->blend98 = 1.0f;
        a->hit = 0;
        a->timer = 23;
        a->phase++;
    }
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}


void actor_track_bounce_anim5(HopActor *p)
{
    if (p->timer > 0) {
        p->timer--;
        anim_channels_update_playback(p);
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 19, p->player, 2, 19);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        player_env_cue_play_bank1(p->player, 1);
        p->phase = 8;
        return;
    }
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->velocity.y = 4.0f;
        p->acceleration.y = -1.0f;
        p->hit = 0;
        p->phase++;
    }
}


void actor_track_land_anim19(HopActor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 19, p->player, 2, 19);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        player_env_cue_play_bank1(p->player, 1);
        p->phase = 8;
        return;
    }
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->velocity.y = 20.0f;
        p->acceleration.y = -1.5f;
        p->phase++;
    }
}


void actor_hop_anim3_transition(HopActor *a)
{
    if (anim_channels_update_playback(a)) {
        actor_set_animation_pair(a, a->player, 2, 3, a->player, 2, 3);
        a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
            a->models[1]->blenda0 = 1.0f;
        a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
            a->models[1]->blend98 = 1.0f;
        a->phase++;
    }
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}

void actor_hop_anim4_transition(HopActor *a)
{
    if (anim_channels_update_playback(a)) {
        actor_set_animation_pair(a, a->player, 2, 4, a->player, 2, 4);
        a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
            a->models[1]->blenda0 = 1.0f;
        a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
            a->models[1]->blend98 = 1.0f;
        a->hit = 0;
        a->timer = 23;
        a->phase++;
    }
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}


void actor_track_bounce_anim23(HopActor *p)
{
    if (p->timer > 0) {
        p->timer--;
        anim_channels_update_playback(p);
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 19, p->player, 2, 19);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        player_env_cue_play_bank1(p->player, 1);
        p->phase = 8;
        return;
    }
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        actor_set_animation_pair(p, p->player, 2, 23, p->player, 2, 23);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->velocity.y = 4.0f;
        p->acceleration.y = -1.0f;
        p->hit = 0;
        p->phase++;
    }
}


void actor_track_contact_rebound_tick(HopActor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 19, p->player, 2, 19);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        player_env_cue_play_bank1(p->player, 1);
        p->phase = 8;
        return;
    }
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
    if (p->hit) {
        p->hit = 0;
        if (!actor_find_tagged_opponent_b(p))
            return;
        actor_set_animation_pair(p, p->player, 2, 6, p->player, 2, 6);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->velocity.x = math_cos_angle16(0x14000u - p->heading) * 6.0f;
        p->velocity.z = math_sin_angle16(0x14000u - p->heading) * 6.0f;
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->velocity.y = 20.0f;
        p->acceleration.y = -1.5f;
        p->phase++;
    }
}


void actor_hop_fall_to_landing_tick(HopActor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0)) {
        player_env_cue_play_bank1(p->player, 1);
        actor_return_to_neutral(p);
    }
}

void actor_hop_finish_on_anim_end(HopActor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
    }
}

void actor_hop_phase_dispatch(HopActor *p)
{
    switch (p->phase) {
    case 0:
        actor_hop_rise_tick(p);
        break;
    case 1:
        actor_track_bounce_anim5(p);
        break;
    case 2:
        actor_track_land_anim19(p);
        break;
    case 3:
        actor_hop_anim3_transition(p);
        break;
    case 4:
        actor_hop_anim4_transition(p);
        break;
    case 5:
        actor_track_bounce_anim23(p);
        break;
    case 6:
        actor_track_contact_rebound_tick(p);
        break;
    case 7:
        actor_hop_fall_to_landing_tick(p);
        break;
    case 8:
        actor_hop_finish_on_anim_end(p);
        break;
    }
}


extern void actor_hop_anim_start(HopActor *);
extern void actor_hop_kind_anim_start(HopActor *);
extern void actor_hop_turn_begin(HopActor *);
extern void actor_hop_lunge_start(HopActor *);
extern void actor_hop_anim15_footstep_start(HopActor *);
extern void actor_backflip_begin(HopActor *);
extern void actor_kind_leap_anim_start(HopActor *);
extern void actor_hit_turn_start(HopActor *);
extern void actor_face_target_anim28_begin(HopActor *);
extern void (*const actor_hop_default_anim_handlers[])(HopActor *);

void actor_dispatch_hop_action(HopActor *p)
{
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_hop_default_anim_handlers[p->kind_3733](p);
        break;
    case 2:
        actor_hop_anim_start(p);
        break;
    case 3:
        actor_hop_kind_anim_start(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_hop_launch_start(p);
        break;
    case 6:
        actor_hop_lunge_start(p);
        break;
    case 7:
        actor_hop_anim15_footstep_start(p);
        break;
    case 8:
        actor_backflip_begin(p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_hit_turn_start(p);
        break;
    case 13:
        actor_setup_target_snap((void *)p);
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

extern void actor_hop_flight_tick(HopActor *);
extern void actor_hop_settle_tick(HopActor *);
extern void actor_hop_state_tick(HopActor *);
extern void actor_hop_lunge_tick(HopActor *);
extern void actor_backflip_dispatch(HopActor *);
extern void actor_hit_state_dispatch(HopActor *);
extern void actor_air_combo_dispatch(HopActor *);
extern void actor_jump_air_catch_dispatch(HopActor *);
extern int actor_snap_floor_height_ahead(HopActor *);
extern void actor_integrate_fall_height(HopActor *);
extern void actor_set_action(HopActor *, int, int);
extern void actor_pitched_launch_dispatch(HopActor *);

void actor_tick_active_hop_action(HopActor *p)
{
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta((void *)p);
        goto advance_after_move;
    case 2:
        actor_hop_flight_tick(p);
        break;
    case 3:
        actor_hop_settle_tick(p);
        goto advance_after_settle;
    advance_after_move:
        goto ground;
    case 4:
        actor_hop_state_tick(p);
        return;
    case 5:
        actor_hop_phase_dispatch(p);
        return;
    case 6: {
        actor_hop_lunge_tick(p);
        goto advance_after_move;
    }
    advance_after_settle:
        goto ground;
    case 7:
        actor_backflip_dispatch(p);
        break;
    case 8:
        actor_hit_state_dispatch(p);
        break;
    case 9:
        actor_air_combo_dispatch(p);
        break;
    case 12:
        actor_jump_air_catch_dispatch(p);
        break;
    case 13:
        actor_skid_state_dispatch((void *)p);
    ground:
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        if (actor_landing_check(p, 0, 0) == 2)
            actor_set_action(p, 6, 0);
        break;
    case 14:
        actor_pitched_launch_dispatch(p);
        return;
    }
}
