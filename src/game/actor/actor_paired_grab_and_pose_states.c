/* @unit 0c0a27a0-0c0a2e68 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"

typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char stage, phase, step, b17;
    char pad18[28 - 24];
    short timer, delay, count;
    char pad22[0x28 - 0x22];
    Vec3 position;
    char pad34[0x118 - 0x34];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130[0x168 - 0x130];
    float floor;
    char pad16c[0x445 - 0x16c];
    signed char f_445;
    signed char held[2];
    char pad448[0x371a - 0x448];
    signed char f_371a;
    char pad371b[0x3728 - 0x371b];
    signed char state;
    char pad3729[0x374b - 0x3729];
    signed char coupled;
    char pad374c[0x3770 - 0x374c];
    struct Actor *partner;
    char pad3774[0x3830 - 0x3774];
    short throw_facing;
} Actor;

typedef struct {
    char pad[40];
    char pos[12];
} AnchorMat;

typedef struct {
    AnchorMat *anchor;
    char pad[0x3938 - 4];
} PlayerAnchor;

extern float stage_fall_out_y;
extern char actor_grab_range_query_a[];
extern char actor_grab_range_query_b[];
extern PlayerAnchor player_table_node12[];
extern unsigned char anim_channels_update_playback(Actor *);
extern int actor_predicate_always_true();
extern void actor_return_to_neutral(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_place_attached_in_front(Actor *, signed char, float);
extern void anim_apply_root_motion_delta(Actor *);
extern void player_sfx_play_mapped(int, int);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern void actor_integrate_fall_height(Actor *);
extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern void effect_spawn_timed_motion_sprite(Actor *, Vec3 *, int, int, float);
extern void player_apply_hit_status(Actor *, int);
extern void effect_spawn_anchor_variants(Actor *, int);
extern void effect_spawn_owner_wave_model(Actor *, int);
extern void effect_spawn_owner_halo(Actor *);
extern void effect_spawn_player_overhead_model_pair(Actor *);

void actor_grab_reset_anim6(Actor *p);
void actor_grab_wait_anim_end(Actor *p);
void actor_grab_followup_dispatch(Actor *p);
int actor_grab_range_choice(Actor *p);
void actor_paired_grab_start(Actor *p);
void actor_paired_grab_tick(Actor *p);
void actor_paired_grab_dispatch(Actor *p);
void actor_paired_grab_state_entry(Actor *p);
void actor_paired_grab_partner_hold(Actor *p);
void actor_paired_grab_partner_entry(Actor *p);
void actor_grab_halo_wave_state(Actor *p);
void actor_grab_pose_variant_state(Actor *p);


void actor_grab_reset_anim6(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->step++;
}

void actor_grab_wait_anim_end(Actor *p)
{
    if (anim_channels_update_playback(p))
        p->phase++;
}

void actor_grab_followup_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_grab_reset_anim6(p);
        break;
    case 1:
        actor_grab_wait_anim_end(p);
        break;
    }
}

int actor_grab_range_choice(Actor *p)
{
    if (actor_predicate_always_true(p, actor_grab_range_query_b))
        return 1;
    if (actor_predicate_always_true(p, actor_grab_range_query_a))
        return 0;
    return 99;
}

void actor_paired_grab_start(Actor *p)
{
    Actor *q;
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
    actor_set_animation_pair(p->partner, -1, 5, 9, -1, 5, 9);
    p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
        p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
    p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
        p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    p->partner->state = 0;
    limit = stage_fall_out_y;
    if (p->floor > limit && p->partner->floor > limit) {
        p->position.y = p->floor < p->partner->floor ? p->floor + -1.0f : p->partner->floor + -1.0f;
    }
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    actor_place_attached_in_front(p, 1, 100.0f);
    p->timer = 0;
    p->delay = 14;
    p->count = 0;
    p->phase++;
    q = p->partner;
    q->throw_facing = q->facing ^ 15;
    p->partner->coupled = 1;
}


void actor_paired_grab_tick(Actor *p)
{
    Vec3 position;
    p->timer++;
    if (!p->count) {
        if (p->partner) {
            p->partner->coupled = 1;
            if (anim_channels_update_playback(p->partner)) {
                p->count = 1;
                player_sfx_play_mapped(p->partner->player, 3);
                actor_hit_apply_partner_by_index(p, 49);
                actor_hit_launch_partner_by_index(p, 49);
            } else {
                anim_apply_root_motion_delta(p->partner);
            }
        } else {
            actor_return_to_neutral(p);
            return;
        }
    }
    if (anim_channels_update_playback(p)) {
        actor_integrate_fall_height(p);
        actor_return_to_neutral(p);
        return;
    } else {
        anim_apply_root_motion_delta(p);
    }
    if (p->partner) {
        if (--p->delay == 0)
            p->partner->f_445 = 1;
    }
    if (p->timer < 40) {
        if ((p->timer % 2) == 0) {
            matrix_extract_origin_thunk(player_table_node12[p->player].anchor->pos, &position);
            effect_spawn_timed_motion_sprite(p, &position, 15, 0, 0.05f);
        }
    }
    switch (p->timer) {
    case 11:
        if (!p->count && p->partner) {
            player_sfx_play_mapped(p->partner->player, 0);
            player_apply_hit_status(p->partner, 64);
            actor_hit_apply_partner_by_index(p, 48);
        }
        break;
    case 41:
        effect_spawn_anchor_variants(p, 0);
        break;
    }
}

void actor_paired_grab_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_paired_grab_start(p);
        break;
    case 1:
        actor_paired_grab_tick(p);
        break;
    }
    p->partner = 0;
}

void actor_paired_grab_state_entry(Actor *p)
{
    switch (p->state) {
    case 0:
    default:
        actor_paired_grab_dispatch(p);
        break;
    }
}

void actor_paired_grab_partner_hold(Actor *p)
{
    if (p->partner->stage != 2) {
        actor_return_to_neutral(p);
        return;
    }
    p->partner->partner = p;
}

void actor_paired_grab_partner_entry(Actor *p)
{
    switch (p->state) {
    case 0:
    default:
        actor_paired_grab_partner_hold(p);
        break;
    }
}

void actor_grab_halo_wave_state(Actor *p)
{
    switch (p->phase) {
    case 0:
        if (p->b17) {
            actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
            effect_spawn_owner_wave_model(p, 2);
        } else {
            actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
            effect_spawn_owner_halo(p);
        }
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
    case 1:
        if (anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}

void actor_grab_pose_variant_state(Actor *p)
{
    switch (p->phase) {
    case 0:
        switch (p->b17) {
        case 0:
            if (p->f_371a) {
                actor_set_animation_pair(p, p->player, 6, 9, p->player, 6, 9);
                effect_spawn_player_overhead_model_pair(p);
            } else {
                actor_set_animation_pair(p, p->player, 6, 2, p->player, 6, 2);
                effect_spawn_owner_wave_model(p, 3);
            }
            break;
        case 1:
            if (p->f_371a) {
                actor_set_animation_pair(p, p->player, 6, 9, p->player, 6, 9);
                effect_spawn_player_overhead_model_pair(p);
            } else {
                actor_set_animation_pair(p, p->player, 6, 3, p->player, 6, 3);
                effect_spawn_owner_wave_model(p, 4);
            }
            break;
        case 2:
            actor_set_animation_pair(p, p->player, 6, 4, p->player, 6, 4);
            break;
        case 3:
            actor_set_animation_pair(p, p->player, 6, 4, p->player, 6, 4);
            break;
        }
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
    case 1:
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        switch (p->b17) {
        case 0:
        case 1:
            if (!p->f_371a) {
                p->coupled = 1;
                p->throw_facing = 0;
            }
            break;
        }
        break;
    }
}
