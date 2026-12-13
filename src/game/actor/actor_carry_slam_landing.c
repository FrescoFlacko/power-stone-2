/* @unit 0c09e190-0c09eb10 @fill 00 -extra=a=400 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Lift throw: launch and carry the partner, shake it on landing, release it, and the phase dispatcher. */
typedef ModelBlend Model;
typedef ModelPart SlotModel;
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char phase;
    char pad15;
    signed char events;
    char pad17[24 - 0x17];
    signed char mode;
    char pad19[27 - 25];
    signed char cue;
    short timer, count, stage;
    char pad22[0x28 - 0x22];
    Vec3 position;
    int angles[3];
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130[0x135 - 0x130];
    signed char voice;
    char pad136[0x445 - 0x136];
    signed char held[3];
    char pad448[0x3728 - 0x448];
    signed char state;
    char pad3729[0x374a - 0x3729];
    signed char shaking, coupled;
    char pad374c[0x3770 - 0x374c];
    struct Actor *partner;
    char pad3774[0x37a4 - 0x3774];
    float fall_speed;
    char pad37a8[0x382e - 0x37a8];
    short hold, throw_facing;
} Actor;
extern PlayerModelColumn player_table_node8[];
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_place_attached_in_front(Actor *, signed char, float);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void actor_model_envelope_spawn(Actor *, int);
extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int actor_landing_check(Actor *, int, int);
extern void player_sfx_play_mapped(int, int);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void smoke_puff_spawn_double_scaled_ring(int, Vec3 *, float, float);
extern void player_env_cue_play_bank0(int, int);
extern void player_voice_play(Actor *, int);
extern void vib_actor_start_pattern(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern void actor_return_to_neutral(Actor *);
extern int rand(void);
extern void actor_sync_lower_height(Actor *, Actor *);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void actor_integrate_fall_height(Actor *);
extern void player_sfx_play(int, int);
extern int collision_region_find_by_kind(Actor *, int);
extern void actor_set_action(Actor *, int, int);

void actor_throw_start_hold_partner(Actor *p)
{
    Actor *q;
    Vec3 pos;
    actor_set_animation_pair(p, p->player, 5, 2, p->player, 5, 2);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_set_animation_pair(p->partner, -1, 5, 7, -1, 5, 7);
    p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
        p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
    p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
        p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    p->partner->held[2] = 1;
    actor_sync_lower_height(p, p->partner);
    actor_place_attached_in_front(p, 0, 150.0f);
    q = p->partner;
    q->throw_facing = q->facing ^ 15;
    p->partner->coupled = 1;
    matrix_extract_origin_thunk(player_table_node8[p->player].model->transform, &pos);
    effect_particle_burst_at_transform(&pos, p->angles, p->player, 1);
    p->events++;
}

void actor_throw_hold_release_tick(Actor *p)
{
    p->partner->coupled = 1;
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (p->models[0]->frame < 65.0f)
        return;
    actor_spawn_heavy_landing_effect(p);
    player_sfx_play_mapped(p->partner->player, 6);
    player_voice_play(p->partner, 5);
    camera_all_slots_start_shake(2, 20, 256, 30, 0);
    actor_hit_apply_partner_by_index(p, 48);
    actor_hit_launch_partner_by_index(p, 48);
    p->events++;
}

void actor_throw_recover_tick(Actor *p)
{
    actor_integrate_fall_height(p);
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_throw_hold_dispatch(Actor *p)
{
    if (p->events < 2 && p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->events) {
    case 0:
        actor_throw_start_hold_partner(p);
        break;
    case 1:
        actor_throw_hold_release_tick(p);
        break;
    case 2:
        actor_throw_recover_tick(p);
        break;
    }
}

void actor_lift_throw_launch_partner(Actor *p)
{
    Vec3 pos;
    actor_place_attached_in_front(p, 0, 0.0f);
    actor_set_animation_pair(p, p->player, 1, 30, p->player, 1, 30);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_set_animation_pair(p->partner, -1, 5, 41, -1, 5, 41);
    p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
        p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
    p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
        p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    p->partner->held[2] = 1;
    matrix_extract_origin_thunk(player_table_node8[p->player].model->transform, &pos);
    effect_particle_burst_at_transform(&pos, p->angles, p->player, 1);
    actor_model_envelope_spawn(p, 8);
    p->throw_facing = p->facing ^ 15;
    p->partner->throw_facing = p->partner->facing ^ 15;
    p->partner->coupled = 1;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.y = 60.0f;
    p->acceleration.y = 0.0f;
    p->timer = 32;
    p->count = 1;
    p->stage = 2;
    p->events++;
    p->partner->state = 5;
    p->partner->mode = 0;
}

void actor_lift_carry_partner_tick(Actor *p)
{
    p->coupled = 2;
    p->partner->coupled = 2;
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    p->partner->position = p->position;
    if (p->timer == 22)
        p->acceleration.y = -6.0f;
    if (p->timer == 12) {
        p->acceleration.y = 0.0f;
        p->velocity.y = 0.0f;
    }
    if (p->timer == 18)
        p->cue = 3;
    if (--p->timer <= 0) {
        actor_set_animation_pair(p, p->player, 1, 31, p->player, 1, 31);
        actor_set_animation_pair(p->partner, -1, 5, 42, -1, 5, 42);
        anim_channels_update_playback(p);
        anim_channels_update_playback(p->partner);
        anim_apply_root_motion_delta(p->partner);
        p->partner->mode++;
        p->velocity.z = 0.0f;
        p->velocity.x = 0.0f;
        p->acceleration.z = 0.0f;
        p->acceleration.x = 0.0f;
        p->velocity.y = -20.0f;
        p->acceleration.y = -1.0f;
        actor_model_envelope_spawn(p, 0);
        p->partner->position = p->position;
        p->timer = 1;
        p->hold = 0;
        p->events++;
    }
}

void actor_carry_shake_land_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    p->partner->position = p->position;
    p->coupled = 2;
    p->partner->coupled = 2;
    p->shaking = 1;
    if (--p->timer == 0) {
        p->timer = rand() % 2 + 1;
        actor_model_envelope_spawn(p, 1);
    }
    if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
        player_sfx_play_mapped(p->partner->player, 3);
        actor_hit_apply_partner_by_index(p, 51);
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        actor_model_envelope_spawn(p, 2);
        actor_model_envelope_spawn(p, 3);
        actor_model_envelope_spawn(p, 7);
        smoke_puff_spawn_double_scaled_ring(p->player, &p->position, 1.0f, 200.0f);
        player_env_cue_play_bank0(p->player, p->voice);
        player_voice_play(p, 2);
        player_voice_play(p, 36);
        vib_actor_start_pattern(p, 36);
        p->events++;
        p->partner->mode++;
        p->timer = 1;
        p->count = 39;
    }
}

void actor_lift_throw_release_tick(Actor *p)
{
    if (p->count == 0) {
        p->coupled = 0;
        if (p->partner)
            p->partner->coupled = 0;
    } else {
        p->coupled = 2;
        p->shaking = 1;
        if (p->partner)
            p->partner->coupled = 2;
        p->count--;
    }
    if (p->timer && p->models[0]->frame >= 39.0f) {
        actor_hit_launch_partner_by_index(p, 51);
        p->timer = 0;
    }
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_lift_throw_dispatch(Actor *p)
{
    if ((p->events < 3 || p->timer == 1) && p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->events) {
    case 0:
        actor_lift_throw_launch_partner(p);
        break;
    case 1:
        actor_lift_carry_partner_tick(p);
        break;
    case 2:
        actor_carry_shake_land_tick(p);
        break;
    case 3:
        actor_lift_throw_release_tick(p);
        break;
    }
}

void actor_throw_attacker_dispatch(Actor *p)
{
    switch (p->state) {
    case 0:
        actor_throw_hold_dispatch(p);
        break;
    case 5:
        actor_lift_throw_dispatch(p);
        break;
    default:
        actor_throw_hold_dispatch(p);
        break;
    }
    p->partner = 0;
}

void actor_throw_victim_hold_tick(Actor *p)
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
}

void actor_lift_throw_victim_tick(Actor *p)
{
    switch (p->mode) {
    case 0:
        anim_channels_update_playback(p);
        break;
    case 1:
        return;
    case 2:
        player_sfx_play(p->player, 1);
        player_voice_play(p, 5);
        p->mode++;
    case 3:
        if (collision_region_find_by_kind(p, 2))
            p->fall_speed = 0.0f;
        else
            actor_integrate_fall_height(p);
        if (anim_channels_update_playback(p)) {
            actor_set_animation_pair(p, -1, 4, 42, -1, 4, 42);
            anim_channels_update_playback(p);
            p->mode++;
            return;
        }
        anim_apply_root_motion_delta(p);
        return;
    case 4:
        if (collision_region_find_by_kind(p, 2))
            p->fall_speed = 0.0f;
        else
            actor_integrate_fall_height(p);
        if (anim_channels_update_playback(p)) {
            actor_set_action(p, 14, 0);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
        } else {
            anim_apply_root_motion_delta(p);
        }
        return;
    default:
        return;
    }

    anim_apply_root_motion_delta(p);
}

void actor_throw_victim_dispatch(Actor *p)
{
    if (p->partner == 0 || p->partner->phase != 2) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->state) {
    case 0:
        actor_throw_victim_hold_tick(p);
        break;
    case 5:
        actor_lift_throw_victim_tick(p);
        break;
    default:
        actor_throw_victim_hold_tick(p);
        break;
    }
    p->partner->partner = p;
}
