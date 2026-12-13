/* @unit 0c0b141c-0c0b1c5c @fill 00 -extra=a=400 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char phase, step;
    char pad16[28 - 22];
    short timer, count;
    char pad20[0x28 - 0x20];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad64[0x118 - 0x64];
    ModelBlend *models[2];
    char pad120[0x446 - 0x120];
    signed char held[2];
    char pad448[0x3728 - 0x448];
    signed char state;
    char pad3729[0x3770 - 0x3729];
    struct Actor *partner;
} Actor;
typedef ModelPart PlayerPart;
typedef struct {
    PlayerPart *parts[16];
    char pad64[14648 - 64];
} PlayerParts;
extern PlayerParts player_table_node0[];
extern PlayerModelColumn player_table_node12[];
extern char actor_grab_barrage_range_query_b[], actor_grab_barrage_range_query_a[];
extern int actor_grab_barrage_hand_parts[], actor_grab_barrage_partner_parts[];
extern int actor_predicate_always_true();
extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern void actor_return_to_neutral(Actor *);
extern void actor_set_action(Actor *, int, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_place_attached_in_front(Actor *, signed char, float);
extern void actor_reset_command_index(Actor *);
extern void actor_sync_lower_height(Actor *, Actor *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, Ang3 *, signed char, signed char);
extern void actor_run_timed_commands(Actor *, int);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern void player_sfx_play(int, int);
extern void player_sfx_play_mapped(int, int);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int actor_landing_check(Actor *, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

int actor_grab_barrage_range_choice(Actor *p)
{
    if (actor_predicate_always_true(p, actor_grab_barrage_range_query_b))
        return 1;
    if (actor_predicate_always_true(p, actor_grab_barrage_range_query_a))
        return 0;
    return 99;
}

void actor_grab_barrage_start(Actor *p)
{
    Vec3 v;
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    actor_set_animation_pair(p, p->player, 2, 16, p->player, 2, 16);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_set_animation_pair(p->partner, -1, 5, 50, -1, 5, 50);
    p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
        p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
    p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
        p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
    actor_reset_command_index(p);
    p->partner->state = 0;
    actor_sync_lower_height(p, p->partner);
    matrix_extract_origin_thunk(player_table_node12[p->player].model->transform, &v);
    effect_particle_burst_at_transform(&v, &p->rotation, p->player, 1);
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    actor_place_attached_in_front(p, 0, 150.0f);
    p->timer = 0;
    p->count = 0;
    p->step++;
}

void actor_grab_barrage_hits_tick(Actor *p)
{
    Vec3 v;
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    actor_run_timed_commands(p, 6);
    p->timer++;
    if (p->timer >= 32) {
        if ((p->timer & 3) == 0) {
            matrix_extract_origin_thunk(player_table_node0[p->player]
                                            .parts[actor_grab_barrage_hand_parts[p->count & 1]]
                                            ->transform,
                                        &v);
            smoke_puff_spawn_rgb_single(&v, 1.0f, 1.0f, 1.0f, 0.5f);
            player_sfx_play(p->player, 64);
        } else if ((p->timer & 3) == 2) {
            actor_hit_apply_partner_by_index(p, 48);
            matrix_extract_origin_thunk(player_table_node0[p->partner->player]
                                            .parts[actor_grab_barrage_partner_parts[p->count & 3]]
                                            ->transform,
                                        &v);
            effect_particle_burst_at_transform(&v, &p->rotation, p->partner->player, 0);
            player_sfx_play_mapped(p->partner->player, 2);
            p->count++;
        }
    }
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
        p->velocity.z = -(math_cos_angle16(p->rotation.y) * 5.0f);
        p->velocity.x = -(math_sin_angle16(p->rotation.y) * 5.0f);
        p->accel.x = p->accel.z = 0.0f;
        p->velocity.y = 30.0f;
        p->accel.y = -2.0f;
        actor_hit_launch_partner_by_index(p, 48);
        p->step++;
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_grab_barrage_leap_tick(Actor *p)
{
    int r;
    anim_channels_update_playback(p);
    r = actor_landing_check(p, 0, 0);
    if (!(p->velocity.y > 0.0f) && r) {
        if (r == 2) {
            actor_set_action(p, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
            p->velocity.x = p->velocity.z = p->velocity.y = p->accel.x = p->accel.z = p->accel.y =
                0.0f;
            p->step++;
        }
        return;
    }
    anim_apply_root_motion_delta(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->accel);
}

void actor_grab_barrage_finish_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_grab_barrage_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_grab_barrage_start(p);
        break;
    case 1:
        actor_grab_barrage_hits_tick(p);
        break;
    case 2:
        actor_grab_barrage_leap_tick(p);
        break;
    case 3:
        actor_grab_barrage_finish_tick(p);
        break;
    }
    p->partner = 0;
}

void actor_grab_toss_leap_states(Actor *p)
{
    if (p->step < 2 && !p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->step) {
    case 0:
        actor_set_animation_pair(p, p->player, 2, 12, p->player, 2, 12);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_set_animation_pair(p->partner, -1, 5, 48, -1, 5, 48);
        p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
            p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
        p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
            p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
        p->partner->held[0] = 1;
        p->partner->held[1] = 1;
        actor_place_attached_in_front(p, 0, 100.0f);
        actor_sync_lower_height(p, p->partner);
        p->step++;
    case 1:
        anim_channels_update_playback(p);
        if (p->models[0]->frame < 50.0f) {
            anim_apply_root_motion_delta(p);
            break;
        }
        actor_set_animation_pair(p, p->player, 0, 8, p->player, 0, 8);
        p->velocity.z = -(math_cos_angle16(p->rotation.y) * 5.0f);
        p->velocity.x = -(math_sin_angle16(p->rotation.y) * 5.0f);
        p->accel.x = p->accel.z = 0.0f;
        p->velocity.y = 30.0f;
        p->accel.y = -2.0f;
        actor_hit_apply_partner_by_index(p, 51);
        actor_hit_launch_partner_by_index(p, 52);
        p->step++;
        break;
    case 2:
        anim_channels_update_playback(p);
        if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
            p->velocity.x = p->velocity.z = p->velocity.y = p->accel.x = p->accel.z = p->accel.y =
                0.0f;
            p->step++;
            return;
        }
        anim_apply_root_motion_delta(p);
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->accel);
        break;
    case 3:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        break;
    }
}

void actor_grab_barrage_select(Actor *p)
{
    switch (p->state) {
    case 0:
    case 1:
    case 2:
        actor_grab_barrage_dispatch(p);
        break;
    case 3:
        actor_grab_toss_leap_states(p);
        break;
    default:
        actor_grab_barrage_dispatch(p);
        break;
    }
    p->partner = 0;
}

void actor_grabbed_follow_partner_tick(Actor *p)
{
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p->partner);
}

void actor_grabbed_release_on_anim_end(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_action(p, 14, 0);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_grabbed_by_partner_dispatch(Actor *p)
{
    if (!p->partner || p->partner->phase != 2) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->state) {
    case 0:
        actor_grabbed_follow_partner_tick(p);
        break;
    case 1:
        actor_grabbed_release_on_anim_end(p);
        break;
    default:
        actor_grabbed_follow_partner_tick(p);
        break;
    }
    p->partner->partner = p;
}
