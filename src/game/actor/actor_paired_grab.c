/* @unit 0c094ad4-0c095214 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Start the paired grab: both players' animations, release the partner's state and match the lower floor height. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char action, phase;
    signed char pad16;
    signed char variant;
    char pad18[28 - 24];
    short timer, step;
    char pad20[0x28 - 0x20];
    Vec3 position;
    Vec3 velocity;
    char pad40[0x118 - 0x40];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130[0x168 - 0x130];
    float floor;
    char pad16c[0x445 - 0x16c];
    signed char released, held[2];
    char pad448[0x3728 - 0x448];
    signed char state;
    char pad3729[0x374b - 0x3729];
    signed char coupled;
    char pad374c[0x3770 - 0x374c];
    struct Actor *partner;
    char pad3774[0x3830 - 0x3774];
    short throw_facing;
} Actor;
extern float stage_fall_out_y;
extern void actor_return_to_neutral(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_place_attached_in_front(Actor *, signed char, float);
extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern void player_voice_play(Actor *, int);
extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, Vec3 *, int, int);
extern void player_sfx_play_mapped(int, int);
typedef struct {
    char *transform;
    char pad4[0x3938 - 4];
} PlayerTransform;
extern PlayerTransform player_table_node8[], player_table_node12[], player_table_node15[];

void actor_paired_grab_begin(Actor *p)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 3 words */
    float limit;
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    actor_set_animation_pair(p, p->player, 5, 2, p->player, 5, 2);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_set_animation_pair(p->partner, -1, 5, 2, -1, 5, 2);
    p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
        p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
    p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
        p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
    p->partner->state = 0;
    if (p->floor > (limit = stage_fall_out_y) && p->partner->floor > limit) {
        float own_floor;
        p->position.y = (own_floor = p->floor) < p->partner->floor ? own_floor : p->partner->floor;
    }
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    actor_place_attached_in_front(p, 0, 150.0f);
    p->partner->throw_facing = p->partner->facing ^ 15;
    p->partner->coupled = 1;
    p->timer = 0;
    p->step = 14;
    p->phase++;
}

void actor_paired_grab_strike_tick(Actor *p)
{
    Vec3 position;
    p->position.y += -0.1f;
    if (p->timer) {
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        return;
    }
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    p->partner->throw_facing = p->partner->facing ^ 15;
    p->partner->coupled = 1;
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    if (!--p->step)
        p->partner->released = 1;
    switch ((int)p->models[0]->frame) {
    case 35:
        player_voice_play(p, 0);
        matrix_extract_origin_thunk(player_table_node8[p->player].transform + 40, &position);
        effect_particle_burst_at_transform(&position, &p->velocity, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 2);
        actor_hit_apply_partner_by_index(p, 48);
        break;
    case 47:
        player_voice_play(p, 0);
        matrix_extract_origin_thunk(player_table_node12[p->player].transform + 40, &position);
        effect_particle_burst_at_transform(&position, &p->velocity, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 2);
        actor_hit_apply_partner_by_index(p, 49);
        break;
    case 59:
        player_voice_play(p, 0);
        matrix_extract_origin_thunk(player_table_node8[p->player].transform + 40, &position);
        effect_particle_burst_at_transform(&position, &p->velocity, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 2);
        actor_hit_apply_partner_by_index(p, 48);
        break;
    case 71:
        player_voice_play(p, 0);
        matrix_extract_origin_thunk(player_table_node12[p->player].transform + 40, &position);
        effect_particle_burst_at_transform(&position, &p->velocity, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 2);
        actor_hit_apply_partner_by_index(p, 49);
        break;
    case 83:
        player_voice_play(p, 0);
        matrix_extract_origin_thunk(player_table_node8[p->player].transform + 40, &position);
        effect_particle_burst_at_transform(&position, &p->velocity, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 2);
        actor_hit_apply_partner_by_index(p, 48);
        break;
    case 95:
        player_voice_play(p, 0);
        matrix_extract_origin_thunk(player_table_node12[p->player].transform + 40, &position);
        effect_particle_burst_at_transform(&position, &p->velocity, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 2);
        actor_hit_apply_partner_by_index(p, 49);
        break;
    case 118:
        player_voice_play(p, 2);
        break;
    case 125:
        matrix_extract_origin_thunk(player_table_node8[p->player].transform + 40, &position);
        effect_particle_burst_at_transform(&position, &p->velocity, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 3);
        actor_hit_apply_partner_by_index(p, 50);
        actor_hit_launch_partner_by_index(p, 50);
        p->timer = 1;
        break;
    }
}

void actor_paired_grab_phase_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_paired_grab_begin(p);
        break;
    case 1:
        actor_paired_grab_strike_tick(p);
        break;
    }
    p->partner = 0;
}

void actor_paired_grab_variant_begin(Actor *p)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 3 words */
    float limit;
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    actor_set_animation_pair(p, p->player, 2, 13, p->player, 2, 13);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_set_animation_pair(p->partner, -1, 5, 36, -1, 5, 36);
    p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
        p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
    p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
        p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
    p->partner->state = 0;
    if (p->floor > (limit = stage_fall_out_y) && p->partner->floor > limit) {
        float own_floor;
        p->position.y = (own_floor = p->floor) < p->partner->floor ? own_floor : p->partner->floor;
    }
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    actor_place_attached_in_front(p, 0, 100.0f);
    p->partner->throw_facing = p->partner->facing ^ 15;
    p->partner->coupled = 1;
    p->timer = 0;
    p->step = 14;
    p->phase++;
}

void actor_paired_grab_variant_tick(Actor *p)
{
    Vec3 position;
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->timer) {
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
    } else {
        p->partner->coupled = 1;
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        if (!--p->step)
            p->partner->released = 1;
        if ((int)p->models[0]->frame == 34) {
            matrix_extract_origin_thunk(player_table_node15[p->player].transform + 40, &position);
            effect_particle_burst_at_transform(&position, &p->velocity, p->player, 1);
            player_sfx_play_mapped(p->partner->player, 3);
            actor_hit_apply_partner_by_index(p, 51);
            actor_hit_launch_partner_by_index(p, 53);
            p->timer = 1;
        }
    }
}

void actor_paired_grab_variant_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_paired_grab_variant_begin(p);
        break;
    case 1:
        actor_paired_grab_variant_tick(p);
        break;
    }
    p->partner = 0;
}

void actor_paired_grab_mode_dispatch(Actor *p)
{
    switch (p->state) {
    case 0:
        actor_paired_grab_phase_dispatch(p);
        break;
    case 1:
        actor_paired_grab_variant_dispatch(p);
        break;
    default:
        actor_paired_grab_phase_dispatch(p);
        break;
    }
}

void actor_paired_held_follow_tick(Actor *p)
{
    if (p->partner->action != 2) {
        actor_return_to_neutral(p);
        return;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    p->partner->partner = p;
}

void actor_paired_held_follow_dispatch(Actor *p)
{
    switch (p->state) {
    case 0:
    default:
        actor_paired_held_follow_tick(p);
        break;
    }
}

void actor_paired_grab_anim6_pose_states(Actor *p)
{
    switch (p->phase) {
    case 0:
        if (p->variant)
            actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
        else
            actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
        break;
    case 1:
        if (anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}
