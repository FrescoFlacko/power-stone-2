/* @unit 0c09eb10-0c0a105c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
#include "ps2_camera.h"
/* Actor move starters and states: animation-pair starters, spin dash, attacker-dependent landing, drop/aim/launch
   actions, recoil, and the move dispatcher that starts the action selected by the move byte. Sections keep the
   typedefs of the units they merged (per-section #define names). */
typedef struct ActorSlot {
    char bytes[0x3938];
} ActorSlot;
extern GamePlayer player_table[];
#define player_table ((ActorSlot *)player_table) /* this unit's view */
extern char actor_target_search_table[];
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern unsigned char anim_channels_update_playback(void *);
extern void actor_return_to_neutral(void *);
extern int actor_landing_check(void *, int, int);
extern void actor_set_action(void *, int, int);
extern void anim_apply_root_motion_delta(void *);
extern void actor_integrate_fall_height(void *);
extern void player_sfx_play_footstep_variant(int, int);
extern int actor_heading_to_goal_point(void *);
extern void vector3_add_in_place(void *, const void *);
extern int actor_select_nearest_target(void *, char *);
extern void actor_apply_uniform_model_scale(void *, float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void smoke_puff_spawn_colored_single(int, void *);
extern int actor_find_tagged_opponent_b(void *);
extern void actor_turn_toward_goal_point(void *, int);
extern int actor_snap_floor_height_ahead(void *);
extern int collision_body_rising(void *);
extern void actor_spawn_landing_surface_effect(void *);
extern void actor_launch_ballistic_to_target(void *, float, float, float, float);
extern int actor_align_position_to_pole(void *, float);
extern int actor_check_tagged_opponent_grab(void *);
extern void effect_spawn_owner_state_spinner(void *);
extern void actor_hop_kind_anim_start(void *);
extern void effect_owner_tag_spawn(void *, int);
extern void actor_hop_turn_begin(void *);
extern void actor_kind_leap_anim_start(void *);
extern void actor_item_grab_or_turn_begin(void *);
extern void actor_face_target_anim28_begin(void *);
extern void (*const actor_move_group_one_start_handlers[])(void *);

#define Actor S1_Actor
#define Model S1_Model
typedef struct {
    signed char kind, player;
    char reserved[32];
    short timer;
} Actor;


void actor_anim0_group_one_start(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 0, actor->player, 1, 0);
}

void actor_anim1_group_one_start(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 1, actor->player, 1, 1);
}

void actor_anim2_start_and_clear_timer(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 2, actor->player, 1, 2);
    actor->timer = 0;
}

void actor_anim3_group_one_start(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 3, actor->player, 1, 3);
}

void actor_anim7_group_one_start(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 7, actor->player, 1, 7);
}

void actor_animation_fall_landing_tick(Actor *actor)
{
    int landing;

    if (anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    if ((landing = actor_landing_check(actor, 0, 0)) && landing != 1) {
        actor_set_action(actor, 6, 0);
        return;
    }
    anim_apply_root_motion_delta(actor);
    actor_integrate_fall_height(actor);
}

void actor_anim3_group_two_start(Actor *actor)
{
    actor_set_animation_pair(actor, -1, 2, 3, -1, 2, 3);
    player_sfx_play_footstep_variant(actor->player, 1);
}
#undef Actor
#undef Model


#define Actor S2_Actor
#define Model S2_Model
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer, w30, w32, w34;
    char pad36[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad100[180];
    Model *models[2];
    char pad288[17];
    signed char hit;
    char pad306[0x446 - 306];
    signed char turn_flag, move_flag;
    char pad448[0x372c - 0x448];
    signed char b372c;
};

void actor_spin_dash_begin_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 14, p->player, 2, 14);
        actor_apply_uniform_model_scale(p, 1.28f);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120);
        p->heading = actor_heading_to_goal_point(p);
        p->velocity.x = math_sin_angle16(p->heading) * 13.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 13.0f;
        p->acceleration.z = 0.0f;
        p->acceleration.x = 0.0f;
        p->acceleration.y = 0.0f;
        p->velocity.y = 0.0f;
        p->w34 = 0;
        p->subphase++;
    }
}

void actor_spin_dash_tick(Actor *p)
{
    int hit;
    if ((hit = actor_landing_check(p, 0, 0)) != 0 && hit != 1) {
        actor_set_action(p, 6, 0);
        return;
    }
    switch ((int)p->models[0]->frame) {
    case 4:
    case 15:
    case 25:
    case 36:
    case 46:
    case 57:
        smoke_puff_spawn_colored_single(p->player, &p->position);
        if (p->hit && actor_find_tagged_opponent_b(p))
            actor_turn_toward_goal_point(p, 0xe38);
        break;
    }
    actor_snap_floor_height_ahead(p);
    if (p->models[0]->frame < 59.0f)
        vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p)) {
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_return_to_neutral(p);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        return;
    }
    actor_integrate_fall_height(p);
}

void actor_spin_dash_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_spin_dash_begin_tick(p);
        break;
    case 1:
        actor_spin_dash_tick(p);
        break;
    }
}

void actor_spin_dash_enter(Actor *p)
{
    actor_set_animation_pair(p, -1, 2, 3, -1, 2, 3);
    player_sfx_play_footstep_variant(p->player, 1);
    anim_channels_update_playback(p);
}
#undef Actor
#undef Model


#define Actor S3_Actor
#define Model S3_Model
/* Turn-and-launch, attacker-dependent landing, recovery and their phase dispatcher. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[18];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char hit;
} Actor;

void actor_reverse_launch_anim12(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 24);
        p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 600.0f, 1.0f);
        p->phase++;
    }
}

void actor_land_by_attacker_slot(Actor *p)
{
    int landing, attacker;
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && (landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        if (p->hit && (attacker = actor_find_tagged_opponent_b(p)) != 0) {
            if (collision_body_rising(&player_table[attacker - 1])) {
                actor_set_animation_pair(p, p->player, 2, 15, p->player, 2, 15);
                p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                    p->models[1]->blenda0 = 1.0f;
                p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                    p->models[1]->blend98 = 1.0f;
                p->phase++;
                return;
            }
        }
        actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_spawn_landing_surface_effect(p);
        p->phase++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_recover_after_anim(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_attacker_landing_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_reverse_launch_anim12(p);
        break;
    case 1:
        actor_land_by_attacker_slot(p);
        break;
    case 2:
        actor_recover_after_anim(p);
        break;
    }
}
#undef Actor
#undef Model


#define Actor S4_Actor
#define Model S4_Model
/* Drop/aim/launch/descent actions: the drop onto a target (start with a small hop, drift toward the target while above
   it, fall hard), hold-aim setup with animation 31, the delayed ballistic launch, the descent landing by attacker,
   the landing wait and its phase dispatcher, the animation-27 recoil setup and the spinner recoil slide. */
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
    char pad120[10];
    short angles[3];
    char pad130[1];
    signed char hit;
    char pad132[0x3728 - 0x132];
    signed char field_3728;
    char pad3729;
    signed char field_372a;
    char pad372b[0x3732 - 0x372b];
    signed char move, kind_3733;
    char pad3734[0x374b - 0x3734];
    signed char hold;
    char pad374c[0x3760 - 0x374c];
    struct Actor *target;
    char pad3764[0x3780 - 0x3764];
    float range;
    char pad3784[0x37a0 - 0x3784];
    float gravity;
    char pad37a4[0x3830 - 0x37a4];
    short shade;
} Actor;
void actor_drift_over_target(Actor *p);

void actor_drop_onto_target_start(Actor *p)
{
    actor_set_animation_pair(p, p->player, 2, 16, p->player, 2, 16);
    p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.y = 20.0f;
    p->acceleration.y = -2.8f;
}

void actor_drift_over_target(Actor *p)
{
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
}

void actor_drop_onto_target_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    actor_drift_over_target(p);
    if (anim_channels_update_playback(p)) {
        p->velocity.y = -35.0f;
        p->acceleration.y = -2.0f;
        p->phase++;
    }
}

void actor_drop_onto_target_fall_tick(Actor *p)
{
    int n;
    anim_channels_update_playback(p);
    actor_drift_over_target(p);
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->hit = 0;
        if ((n = actor_check_tagged_opponent_grab(p)) != 0) {
            p->field_372a = n - 1;
            p->field_3728 = 0;
            actor_set_action(p, 33, 0);
            return;
        }
    }
    if ((n = actor_landing_check(p, 0, 0)) != 0) {
        if (n != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
        p->models[0]->blend9c =
            (p->models[0]->blenda0 = (p->models[1]->blend9c = (p->models[1]->blenda0 = 1.0f)));
        p->models[0]->blend94 =
            (p->models[1]->blend94 = (p->models[0]->blend98 = (p->models[1]->blend98 = 1.0f)));
        actor_spawn_landing_surface_effect(p);
        p->phase++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_drop_onto_target_finish(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_drop_onto_target_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_drop_onto_target_tick(p);
        break;
    case 1:
        actor_drop_onto_target_fall_tick(p);
        break;
    case 2:
        actor_drop_onto_target_finish(p);
        break;
    }
}

void actor_aim_setup_anim31(Actor *p)
{
    p->shade = p->angles[2] ^ 0x800;
    p->hold = 1;
    actor_set_animation_pair(p, -1, 2, 31, -1, 2, 31);
    p->timer = 10;
    actor_align_position_to_pole(p, 0.1f);
}

void actor_delayed_launch_anim12(Actor *p)
{
    p->hold = 1;
    anim_channels_update_playback(p);
    if (--p->timer <= 0) {
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120);
        p->heading = actor_heading_to_goal_point(p);
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 600.0f, 1.0f);
        p->timer = 5;
        p->phase++;
    }
}

void actor_descend_land_by_attacker(Actor *p)
{
    int landing, attacker;
    if (--p->timer > 0)
        p->hold = 1;
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && (landing = actor_landing_check(p, 0, 0)) != 0) {
        if (landing != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        if (p->hit && (attacker = actor_find_tagged_opponent_b(p)) != 0) {
            if (collision_body_rising(&player_table[attacker - 1])) {
                actor_set_animation_pair(p, p->player, 2, 15, p->player, 2, 15);
                p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                    p->models[1]->blenda0 = 1.0f;
                p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                    p->models[1]->blend98 = 1.0f;
                p->phase++;
                return;
            }
        }
        actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_spawn_landing_surface_effect(p);
        p->phase++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_aim31_launch_finish(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_aim31_launch_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_delayed_launch_anim12(p);
        return;
    case 1:
        actor_descend_land_by_attacker(p);
        return;
    case 2:
        actor_aim31_launch_finish(p);
        return;
    }
}

void actor_recoil_anim27_setup(Actor *p)
{
    actor_set_animation_pair(p, p->player, 1, 27, p->player, 1, 27);
    p->timer = 0;
}

void actor_spinner_recoil_tick(Actor *p)
{
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        actor_set_action(p, 6, 0);
        return;
    }
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
    if (p->models[0]->frame >= 5.0f && !p->timer) {
        effect_spawn_owner_state_spinner(p);
        p->velocity.x = -(math_sin_angle16(p->heading) * 5.5f);
        p->velocity.z = -(math_cos_angle16(p->heading) * 5.5f);
        p->acceleration.x = -p->velocity.x / 20.0f;
        p->acceleration.z = -p->velocity.z / 20.0f;
        p->velocity.y = 12.0f;
        p->acceleration.y = p->gravity;
        p->timer++;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_move_action_start(Actor *p)
{
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_move_group_one_start_handlers[p->kind_3733](p);
        break;
    case 2:
        actor_recoil_anim27_setup(p);
        break;
    case 3:
        actor_hop_kind_anim_start(p);
        effect_owner_tag_spawn(p, 26);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_drop_onto_target_start(p);
        break;
    case 6:
        actor_anim7_group_one_start((void *)p);
        break;
    case 7:
        actor_anim3_group_two_start((void *)p);
        break;
    case 8:
        actor_spin_dash_enter((void *)p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_aim_setup_anim31(p);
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

#undef Actor
#undef Model

extern void actor_hop_settle_tick(void *);
extern void actor_hop_state_tick(void *);
extern void actor_air_combo_dispatch(void *);
extern void actor_turn_or_grab_dispatch(void *);
extern void actor_pitched_launch_dispatch(void *);
extern void actor_drain_gauge(void *, int);
extern void effect_spawn_attached_guard(void *, int);
extern void effect_spawn_twin_part_pulse(void *, int, int);
extern void effect_spawn_travelling_emitter(void *);
extern void player_voice_play(void *, int);
extern void effect_spawn_owner_attached_aura(void *);
extern int actor_predicate_always_true(void *, void *);
extern void actor_place_attached_in_front(void *, int, float);
extern void actor_hit_apply_partner_by_index(void *, int);
extern void player_sfx_play_mapped(int, int);
extern void matrix_extract_origin_thunk(void *, void *);
extern void effect_particle_burst_at_transform(void *, void *, int, int);
extern void actor_pose_doll_spawn(void *);
extern void actor_spawn_attached_model(void *);
extern void player_sfx_play(int, int);

#define Actor S5_Actor
#define Model S5_Model
/* Move-state dispatcher and the two guard/pulse special moves selected by the actor form. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char state, phase, subphase, step;
    char pad18[4];
    short timer, count, turn_frames, boost;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130[0x168 - 0x130];
    float height;
    char pad16c[0x430 - 0x16c];
    unsigned short input;
    char pad432[0x19c8 - 0x432];
    signed char guard_live;
    char pad19c9[0x371c - 0x19c9];
    signed char grounded_pose;
    char pad371d[0x3728 - 0x371d];
    signed char pair_kind;
    char pad3729[0x372c - 0x3729];
    signed char flag_372c;
    char pad372d[0x3731 - 0x372d];
    signed char aim_lock, move;
    char pad3733[0x374b - 0x3733];
    signed char held;
    char pad374c[0x375a - 0x374c];
    signed char form;
    char pad375b[0x3770 - 0x375b];
    struct Actor *partner;
    char pad3774[0x37a4 - 0x3774];
    float spin_rate;
    char pad37a8[0x37b8 - 0x37a8];
    float power;
    char pad37bc[0x3818 - 0x37bc];
    unsigned short anim_id;
    char pad381a[0x3830 - 0x381a];
    short partner_facing;
    char pad3832[0x3850 - 0x3832];
    int target_heading;
} Actor;
#define RESET_BLEND(p)                                                            \
    (p)->models[0]->blend9c = (p)->models[0]->blenda0 = (p)->models[1]->blend9c = \
        (p)->models[1]->blenda0 = 1.0f;                                           \
    (p)->models[0]->blend94 = (p)->models[1]->blend94 = (p)->models[0]->blend98 = \
        (p)->models[1]->blend98 = 1.0f


void actor_move_state_dispatch(Actor *p)
{
    switch (p->move) {
    case 0:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        if (p->anim_id == 258 && p->models[0]->frame >= 21.0f && !p->boost) {
            actor_apply_uniform_model_scale(p, 0.5f);
            p->boost++;
        }
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        return;
    case 2:
        actor_spinner_recoil_tick((void *)p);
        return;
    case 3:
        actor_hop_settle_tick(p);
        break;
    case 4:
        actor_hop_state_tick(p);
        break;
    case 5:
        actor_drop_onto_target_dispatch((void *)p);
        return;
    case 6:
        actor_animation_fall_landing_tick((void *)p);
        return;
    case 7:
        actor_spin_dash_dispatch((void *)p);
        return;
    case 8:
        actor_attacker_landing_dispatch((void *)p);
        return;
    case 9:
        actor_air_combo_dispatch(p);
        return;
    case 12:
        actor_aim31_launch_dispatch((void *)p);
        return;
    case 13:
        actor_turn_or_grab_dispatch(p);
        break;
    case 14:
        actor_pitched_launch_dispatch(p);
        return;
    }
}

void actor_guard_pulse_begin(Actor *p)
{
    if (!p->form) {
        actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
    } else {
        actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
    }
    RESET_BLEND(p);
    p->subphase++;
    p->step = 0;
    p->timer = 0;
    actor_drain_gauge(p, 0);
    if (p->aim_lock == 0) {
        p->turn_frames = 4;
        p->target_heading = actor_heading_to_goal_point(p);
    } else {
        p->turn_frames = 0;
    }
}

void actor_guard_pulse_tick(Actor *p)
{
    int d;
    int limit;

    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    if (p->turn_frames) {
        d = (unsigned short)(*(short *)&p->target_heading - p->heading);
        if (d & 0x8000)
            d |= 0xffff0000;
        if (p->turn_frames > 0)
            p->heading = (unsigned short)(p->heading + d / p->turn_frames);
        p->turn_frames--;
    }
    p->timer++;
    if (p->models[0]->frame > 30.0f) {
        if (p->power > 0.0f) {
            if (p->input & 0x200) {
                p->subphase++;
                return;
            }
        }
    }
    switch (p->step) {
    case 0:
        if (p->timer >= 3) {
            p->step++;
            p->timer = 0;
            p->guard_live = 0;
            effect_spawn_attached_guard(p, !p->form ? 11 : 15);
        }
        break;
    case 1:
        limit = !p->form ? 10 : 14;
        if (p->timer >= limit) {
            p->step++;
            p->timer = 0;
            p->count = 0;
            effect_spawn_twin_part_pulse(p, p->count, 0);
        }
        break;
    case 2:
        if (p->timer >= 5) {
            p->timer = 0;
            p->count++;
            effect_spawn_twin_part_pulse(p, p->count, 0);
            if (p->count >= 2) {
                p->guard_live = 1;
                p->step++;
                p->timer = 0;
            }
        }
        break;
    }
}

void actor_guard_pulse_turn_begin(Actor *p)
{
    p->heading = actor_heading_to_goal_point(p);
    if (!p->form) {
        actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
    } else {
        actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
    }
    RESET_BLEND(p);
    p->subphase++;
    p->step = 0;
    p->timer = 0;
    actor_drain_gauge(p, 0);
}

void actor_guard_pulse_turn_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    p->timer++;
    switch (p->step) {
    case 0:
        if (p->timer >= 3) {
            p->step++;
            p->timer = 0;
            p->guard_live = 0;
            effect_spawn_attached_guard(p, !p->form ? 11 : 15);
        }
        break;
    case 1:
        if (p->timer >= 10) {
            p->step++;
            p->timer = 0;
            p->count = 0;
            p->heading = actor_heading_to_goal_point(p);
            effect_spawn_twin_part_pulse(p, p->count, 0);
        }
        break;
    case 2:
        if (p->timer >= 5) {
            p->timer = 0;
            p->count++;
            p->heading = actor_heading_to_goal_point(p);
            effect_spawn_twin_part_pulse(p, p->count, 1);
            if (p->count >= 2) {
                p->guard_live = 1;
                p->step++;
                p->timer = 0;
            }
        }
        break;
    }
}

void actor_guard_pulse_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_guard_pulse_begin(p);
        break;
    case 1:
        actor_guard_pulse_tick(p);
        break;
    case 2:
        actor_guard_pulse_turn_begin(p);
        break;
    case 3:
        actor_guard_pulse_turn_tick(p);
        break;
    }
}

void actor_guard_dash_begin(Actor *p)
{
    if (p->form == 1) {
        actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
    } else {
        actor_set_animation_pair(p, p->player, 1, 19, p->player, 1, 19);
        p->count = 68;
    }
    RESET_BLEND(p);
    p->subphase++;
    p->step = 0;
    p->timer = 0;
    p->heading = actor_heading_to_goal_point(p);
}

void actor_guard_dash_tick(Actor *p)
{
    int val;
    p->timer++;
    switch (p->step) {
    case 0:
        if (p->timer >= 3) {
            p->step++;
            p->guard_live = 0;
            if (p->form == 1)
                val = 29;
            else
                val = 28;
            effect_spawn_attached_guard(p, val);
        }
        break;
    case 1:
        if (p->form == 1)
            val = 28;
        else
            val = 27;
        if (p->timer == val) {
            effect_spawn_travelling_emitter(p);
            actor_drain_gauge(p, 1);
        }
        break;
    }
    if (p->form == 1) {
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
    } else if (anim_channels_update_playback(p) || --p->count <= 0) {
        p->acceleration.z = 0.0f;
        p->acceleration.x = 0.0f;
        p->velocity.z = 0.0f;
        p->velocity.x = 0.0f;
        p->velocity.y = 0.0f;
        p->acceleration.y = -2.0f;
        p->subphase++;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_guard_dash_fall_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_set_action(p, 6, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_guard_dash_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_guard_dash_begin(p);
        break;
    case 1:
        actor_guard_dash_tick(p);
        break;
    case 2:
        actor_guard_dash_fall_tick(p);
        break;
    }
}
#undef Actor
#undef Model

#define Actor S6_Actor
#define Model S6_Model
#define Camera S6_Camera
typedef ModelBlend Model;
typedef struct {
    char pad[0x2ec];
    short heading;
    char pad2ee[760 - 0x2ee];
} Camera;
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
    char pad64[180];
    Model *models[2];
    char pad120[0x430 - 0x120];
    unsigned short input;
    char pad432[0x3759 - 0x432];
    signed char guard;
} Actor;
extern CameraSlot camera_slots[];
#define camera_slots ((Camera *)camera_slots) /* this unit's view */
extern void effect_spawn_aimed_burst_projectile(Actor *, int, int *);
extern int actor_stick_held(Actor *);
extern int actor_stick_heading(Actor *);

extern void effect_spawn_spin_variant(Actor *, Vec3 *, int);


void actor_stagger_launch_setup(Actor *a);
void actor_rise_burst_finish(Actor *p);
void actor_hit_stagger_steer_tick(Actor *p);
void actor_hit_stagger_fall_tick(Actor *p);
void actor_stagger_state_dispatch(Actor *p);

void actor_stagger_launch_setup(Actor *a)
{
    if (collision_body_rising(a)) {
        actor_set_animation_pair(a, a->player, 1, 23, a->player, 1, 23);
        a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
            a->models[1]->blenda0 = 1.0f;
        a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
            a->models[1]->blend98 = 1.0f;
        actor_apply_uniform_model_scale(a, 1.2f);
        a->velocity.y = 18.0f;
        a->subphase++;
    } else {
        actor_set_animation_pair(a, a->player, 1, 23, a->player, 1, 23);
        a->models[0]->blend9c = a->models[0]->blenda0 = a->models[1]->blend9c =
            a->models[1]->blenda0 = 1.0f;
        a->models[0]->blend94 = a->models[1]->blend94 = a->models[0]->blend98 =
            a->models[1]->blend98 = 1.0f;
        actor_apply_uniform_model_scale(a, 1.2f);
        a->velocity.y = 3.6f;
        a->subphase++;
    }
    player_voice_play(a, 11);
    a->timer = 0;
    a->w30 = 0;
    a->w32 = 0;
    a->heading = actor_heading_to_goal_point(a);
}

void actor_rise_burst_finish(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        effect_spawn_spin_variant(p, &p->position, 0);
        effect_spawn_spin_variant(p, &p->position, 1);
        effect_spawn_spin_variant(p, &p->position, 2);
        player_voice_play(p, 34);
        actor_set_animation_pair(p, p->player, 1, 24, p->player, 1, 24);
        actor_apply_uniform_model_scale(p, 1.2f);
        p->subphase++;
    } else {
        p->position.y += p->velocity.y;
    }
}

void actor_hit_stagger_steer_tick(Actor *p)
{
    int d;
    if (!p->timer && !p->w30 && !(p->models[0]->frame < 21.0f)) {
        effect_spawn_aimed_burst_projectile(p, p->timer, &p->pitch);
        player_voice_play(p, 35);
        actor_drain_gauge(p, 2);
        p->w30++;
    }
    if (p->timer && !p->w30 && !(p->models[0]->frame < 4.0f)) {
        effect_spawn_aimed_burst_projectile(p, p->timer, &p->pitch);
        player_voice_play(p, 35);
        p->w30++;
    }
    if ((p->input & 0x200) || (p->input & 0x80))
        p->w32++;
    p->guard = 2;
    if (anim_channels_update_playback(p)) {
        if (++p->timer >= 8 && (p->timer >= 16 || !p->w32)) {
            actor_set_animation_pair(p, -1, 4, 60, -1, 4, 60);
            p->velocity.x = -(math_sin_angle16(p->heading) * 3.8f);
            p->velocity.z = -(math_cos_angle16(p->heading) * 3.8f);
            p->acceleration.x = p->acceleration.z = 0.0f;
            p->velocity.y = 25.0f;
            p->acceleration.y = -1.5f;
            p->subphase++;
            return;
        }
        if (p->timer % 2)
            actor_set_animation_pair(p, p->player, 1, 25, p->player, 1, 25);
        else
            actor_set_animation_pair(p, p->player, 1, 26, p->player, 1, 26);
        p->w30 = 0;
        p->w32 = 0;
    }
    if (actor_stick_held(p)) {
        d = (unsigned short)(camera_slots[p->player].heading + actor_stick_heading(p));
        d = (unsigned short)(d - p->heading);
        if (d & 0x8000)
            d |= 0xffff0000;
        if (d <= -546)
            p->heading -= 546;
        else if (d >= 546)
            p->heading += 546;
        else
            p->heading += d / 2;
    }
}

void actor_hit_stagger_fall_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_set_action(p, 6, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_stagger_state_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_stagger_launch_setup(p);
        break;
    case 1:
        actor_rise_burst_finish(p);
        break;
    case 2:
        actor_hit_stagger_steer_tick(p);
        break;
    case 3:
        actor_hit_stagger_fall_tick(p);
        break;
    }
}

#undef Actor
#undef Model
#undef Camera

#define Actor S5_Actor
#define Model S5_Model
/* Form-selected special moves (guard pulse, guard dash, stagger), the aura charge, and the paired throw holds:
   partner animations, landing clamp, partner hit effects and the release/fall phases. */
extern char actor_throw_hold_query_b[];
extern char actor_throw_hold_query_a[];
extern float stage_fall_out_y;
typedef struct PlayerSlot {
    char *transform;
    char pad04[0x3934];
} PlayerSlot;
extern PlayerSlot player_table_node14[];

void actor_form_special_dispatch(Actor *p)
{
    switch (p->form) {
    case 0:
        actor_guard_pulse_dispatch(p);
        break;
    case 1:
        actor_guard_dash_dispatch(p);
        break;
    case 2:
        actor_stagger_state_dispatch((void *)p);
        break;
    case 3:
        actor_guard_pulse_dispatch(p);
        break;
    case 4:
        actor_guard_dash_dispatch(p);
        break;
    case 5:
        actor_stagger_state_dispatch((void *)p);
        break;
    }
}

void actor_aura_charge_begin(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
    RESET_BLEND(p);
    effect_spawn_owner_attached_aura(p);
    p->subphase++;
}

void actor_aura_charge_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        p->phase++;
}

void actor_aura_charge_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_aura_charge_begin(p);
        break;
    case 1:
        actor_aura_charge_tick(p);
        break;
    }
}

#define HIT_FX(p, pos)                                                                   \
    player_sfx_play_mapped((p)->partner->player, 6);                                     \
    matrix_extract_origin_thunk(player_table_node14[(p)->player].transform + 40, (pos)); \
    effect_particle_burst_at_transform((pos), &(p)->pitch, (p)->player, 1)

#define CLAMP_LOWER(a)                                                                     \
    {                                                                                      \
        float lim_ = stage_fall_out_y;                                                     \
        if ((a)->height > lim_ && (a)->partner->height > lim_) {                           \
            (a)->position.y =                                                              \
                ((a)->height < (a)->partner->height) ? (a)->height : (a)->partner->height; \
        }                                                                                  \
    }

int actor_throw_hold_select(Actor *p)
{
    if (actor_predicate_always_true(p, actor_throw_hold_query_b)) {
        return 1;
    }
    if (actor_predicate_always_true(p, actor_throw_hold_query_a)) {
        return 0;
    }
    return 99;
}

void actor_throw_hold_a_begin(Actor *p)
{
    actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
    RESET_BLEND(p);
    actor_set_animation_pair(p->partner, -1, 4, 94, -1, 4, 94);
    RESET_BLEND(p->partner);
    p->partner->pair_kind = 0;
    CLAMP_LOWER(p);
    actor_place_attached_in_front(p, 0, 0.0f);
    p->partner->partner_facing = p->partner->facing ^ 15;
    p->partner->held = 1;
    p->phase++;
}

void actor_throw_hold_a_tick(Actor *p)
{
    Vec3 pos;
    switch ((int)p->models[0]->frame) {
    case 29:
        actor_hit_apply_partner_by_index(p, 17);
        HIT_FX(p, &pos);
        break;
    case 59:
        actor_hit_apply_partner_by_index(p, 23);
        HIT_FX(p, &pos);
        break;
    }
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 18, p->player, 2, 18);
        p->phase++;
        p->spin_rate = 0.0f;
        p->partner->phase++;
        return;
    }
    anim_apply_root_motion_delta(p);
    p->partner->held = 1;
}

void actor_throw_hold_a_fall_tick(Actor *p)
{
    if (actor_landing_check(p, 0, 0) == 2) {
        actor_set_action(p, 6, 0);
        return;
    }
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    actor_integrate_fall_height(p);
}

void actor_throw_hold_a_dispatch(Actor *p)
{
    if (p->phase < 2 && p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_throw_hold_a_begin(p);
        break;
    case 1:
        actor_throw_hold_a_tick(p);
        break;
    case 2:
        actor_throw_hold_a_fall_tick(p);
        break;
    }
    p->partner = 0;
}

void actor_throw_hold_b_begin(Actor *p)
{
    actor_set_animation_pair(p, p->player, 5, 2, p->player, 5, 2);
    RESET_BLEND(p);
    actor_set_animation_pair(p->partner, -1, 5, 8, -1, 5, 8);
    RESET_BLEND(p->partner);
    p->partner->pair_kind = 1;
    CLAMP_LOWER(p);
    actor_place_attached_in_front(p, 0, 150.0f);
    p->partner->partner_facing = p->partner->facing ^ 15;
    p->partner->held = 1;
    p->phase++;
}

void actor_throw_hold_b_tick(Actor *p)
{
    Vec3 pos;
    switch ((int)p->models[0]->frame) {
    case 42:
        actor_hit_apply_partner_by_index(p, 48);
        HIT_FX(p, &pos);
        break;
    case 70:
        actor_hit_apply_partner_by_index(p, 49);
        HIT_FX(p, &pos);
        break;
    case 99:
        actor_hit_apply_partner_by_index(p, 50);
        HIT_FX(p, &pos);
        break;
    case 110:
        p->phase++;
        p->partner->phase++;
        break;
    }
    if (anim_channels_update_playback(p)) {
        p->velocity.y = 0.0f;
        p->acceleration.y = -2.0f;
        p->phase++;
        p->partner->phase++;
        return;
    }
    anim_apply_root_motion_delta(p);
    p->partner->held = 1;
}

void actor_throw_hold_b_fall_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    if (p->velocity.y <= 0.0f && actor_landing_check(p, 0, 0)) {
        p->velocity.y = 0.0f;
    }
    p->position.y += p->velocity.y;
    p->velocity.y += p->acceleration.y;
}

void actor_throw_hold_b_dispatch(Actor *p)
{
    if (p->phase < 2 && p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_throw_hold_b_begin(p);
        break;
    case 1:
        actor_throw_hold_b_tick(p);
        break;
    case 2:
        actor_throw_hold_b_fall_tick(p);
        break;
    }
    p->partner = 0;
}

void actor_throw_hold_pair_dispatch(Actor *p)
{
    switch (p->pair_kind) {
    case 0:
    default:
        actor_throw_hold_a_dispatch(p);
        break;
    case 1:
        actor_throw_hold_b_dispatch(p);
        break;
    }
}

void actor_thrown_a_tick(Actor *p)
{
    switch (p->phase) {
    case 0:
        if (p->partner->state == 2) {
            if (anim_channels_update_playback(p)) {
                p->flag_372c = 0;
                actor_set_action(p, 14, p->flag_372c);
                return;
            }
            anim_apply_root_motion_delta(p);
            p->partner->partner = p;
        } else {
            actor_return_to_neutral(p);
        }
        break;
    case 1:
        if (anim_channels_update_playback(p)) {
            p->flag_372c = 0;
            actor_set_action(p, 14, p->flag_372c);
        }
        break;
    }
}

void actor_thrown_b_tick(Actor *p)
{
    switch (p->phase) {
    case 0:
        if (p->partner->state == 2) {
            if (anim_channels_update_playback(p)) {
                p->flag_372c = 0;
                actor_set_action(p, 14, p->flag_372c);
                return;
            }
            anim_apply_root_motion_delta(p);
            p->partner->partner = p;
        } else {
            actor_return_to_neutral(p);
        }
        break;
    case 1:
        if (anim_channels_update_playback(p)) {
            p->flag_372c = 0;
            actor_set_action(p, 14, p->flag_372c);
        }
        break;
    }
}

void actor_thrown_dispatch(Actor *p)
{
    switch (p->pair_kind) {
    case 0:
    default:
        actor_thrown_a_tick(p);
        break;
    case 1:
        actor_thrown_b_tick(p);
        break;
    }
}

void actor_pose_doll_begin(Actor *p)
{
    if (p->step != 0) {
        actor_pose_doll_spawn(p);
        actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
        p->timer = 50;
    } else {
        actor_spawn_attached_model(p);
        actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
    }
    RESET_BLEND(p);
    p->subphase++;
}

void actor_pose_doll_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
    }
    if (p->step != 0) {
        if (--p->timer == 0) {
            player_voice_play(p, 36);
        }
    }
}

void actor_pose_doll_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_pose_doll_begin(p);
        break;
    case 1:
        actor_pose_doll_tick(p);
        break;
    }
}

void actor_taunt_states(Actor *p)
{
    switch (p->phase) {
    case 0:
        switch (p->step) {
        case 0:
            if (!p->grounded_pose) {
                actor_set_animation_pair(p, p->player, 6, 2, p->player, 6, 2);
            } else {
                actor_set_animation_pair(p, p->player, 6, 8, p->player, 6, 8);
            }
            break;
        case 1:
            actor_set_animation_pair(p, p->player, 6, 3, p->player, 6, 3);
            p->timer = 0;
            break;
        case 2:
        case 3:
            actor_set_animation_pair(p, p->player, 6, 4, p->player, 6, 4);
            break;
        }
        RESET_BLEND(p);
        anim_channels_update_playback(p);
        p->phase++;
        break;
    case 1:
        anim_channels_update_playback(p);
        if (p->step != 1)
            break;
        if ((int)p->models[0]->frame == 142) {
            player_sfx_play(p->player, 14);
        }
        break;
    }
}
#undef HIT_FX
#undef CLAMP_LOWER
#undef RESET_BLEND
#undef Actor
#undef Model
