/* @unit 0c0b8c84-0c0b931c @fill 00 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Paired grab-and-throw states: the range choice, the grab start (both fighters into the hold pose), the
   hold/throw launch, the throw flight with its landing effects, the phase dispatcher on +21 and the
   partner-link and two-stage pose states. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char mode;
    signed char phase;
    char pad22;
    signed char step;
    char pad24[4];
    short wait, timer;
    char pad32[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity;
    char pad88[0x118 - 88];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130[0x168 - 0x130];
    float floor;
    char pad16c[0x445 - 0x16c];
    signed char release;
    signed char held[2];
    char pad448[0x3728 - 0x448];
    signed char state;
    char pad3729[0x374b - 0x3729];
    signed char coupled;
    char pad374c[0x3770 - 0x374c];
    struct Actor *partner;
    char pad3774[0x3830 - 0x3774];
    short throw_facing;
} Actor;
typedef ModelPart PlayerModel;
extern PlayerModelColumn player_table_node12[];
extern float stage_fall_out_y;
extern char actor_grab_throw_range_query_a[];
extern char actor_grab_throw_range_query_b[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern int actor_predicate_always_true();
extern void actor_return_to_neutral(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_place_attached_in_front(Actor *, signed char, float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void player_voice_play(Actor *, int);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void player_sfx_play_mapped(int, int);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);

#define RESET_BLENDS(p)                                                           \
    (p)->models[0]->blend9c = (p)->models[0]->blenda0 = (p)->models[1]->blend9c = \
        (p)->models[1]->blenda0 = 1.0f;                                           \
    (p)->models[0]->blend94 = (p)->models[1]->blend94 = (p)->models[0]->blend98 = \
        (p)->models[1]->blend98 = 1.0f

int actor_grab_throw_range_choice(Actor *p)
{
    if (actor_predicate_always_true(p, actor_grab_throw_range_query_b))
        return 1;
    if (actor_predicate_always_true(p, actor_grab_throw_range_query_a))
        return 0;
    return 99;
}

void actor_grab_throw_start(Actor *p)
{
    Actor *q;
    float limit;
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    actor_set_animation_pair(p, p->player, 2, 28, p->player, 2, 28);
    {
        Model **m = p->models;
        m[0]->blend9c = m[0]->blenda0 = m[1]->blend9c = m[1]->blenda0 = 1.0f;
    }
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_set_animation_pair(p->partner, -1, 3, 222, -1, 3, 222);
    RESET_BLENDS(p->partner);
    p->partner->state = 0;
    limit = stage_fall_out_y;
    if (p->floor > limit && p->partner->floor > limit) {
        p->position.y = p->floor < p->partner->floor ? p->floor : p->partner->floor;
    }
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    actor_place_attached_in_front(p, 0, 100.0f);
    q = p->partner;
    q->throw_facing = q->facing ^ 15;
    p->partner->coupled = 1;
    p->wait = 0;
    p->timer = 14;
    p->phase++;
}

void actor_grab_throw_hold_launch(Actor *p)
{
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->wait) {
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        return;
    }
    p->partner->throw_facing = p->partner->facing ^ 15;
    p->partner->coupled = 1;
    if (anim_channels_update_playback(p)) {
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 10.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 10.0f;
        actor_set_animation_pair(p, p->player, 2, 29, p->player, 2, 29);
        RESET_BLENDS(p);
        actor_set_animation_pair(p->partner, -1, 3, 223, -1, 3, 223);
        RESET_BLENDS(p->partner);
        p->phase++;
    } else {
        actor_place_attached_in_front(p, 0, 0.0f);
        anim_apply_root_motion_delta(p);
        if (--p->timer == 0)
            p->partner->release = 1;
    }
}

void actor_grab_throw_flight(Actor *p)
{
    Actor *q;
    Vec3 v;
    p->position.x += p->velocity.x;
    p->position.z += p->velocity.z;
    if (p->partner) {
        if (p->wait) {
            if (anim_channels_update_playback(p))
                goto done;
            anim_apply_root_motion_delta(p);
            return;
        } else {
            q = p->partner;
            q->throw_facing = q->facing ^ 15;
            p->partner->coupled = 1;
            if (anim_channels_update_playback(p)) {
                player_voice_play(p, 2);
                matrix_extract_origin_thunk(player_table_node12[p->player].model->transform, &v);
                effect_particle_burst_at_transform(&v, &p->pitch, p->player, 1);
                player_sfx_play_mapped(p->partner->player, 3);
                actor_hit_apply_partner_by_index(p, 49);
                actor_hit_launch_partner_by_index(p, 49);
                p->wait = 1;
            } else
                goto hold;
        }
    }
done:
    actor_return_to_neutral(p);
    return;
hold:
    anim_apply_root_motion_delta(p);
    actor_place_attached_in_front(p, 0, 0.0f);
}

void actor_grab_throw_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_grab_throw_start(p);
        break;
    case 1:
        actor_grab_throw_hold_launch(p);
        break;
    case 2:
        actor_grab_throw_flight(p);
        break;
    }
    p->partner = 0;
}

void actor_grab_throw_state_entry(Actor *p)
{
    switch (p->state) {
    case 0:
        actor_grab_throw_dispatch(p);
        break;
    default:
        actor_grab_throw_dispatch(p);
        break;
    }
}

void actor_partner_link_hold(Actor *p)
{
    if (p->partner->mode != 2) {
        actor_return_to_neutral(p);
        return;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    p->partner->partner = p;
}

void actor_partner_link_state_entry(Actor *p)
{
    switch (p->state) {
    case 0:
    default:
        actor_partner_link_hold(p);
    }
}

void actor_anim49_pose_states(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_set_animation_pair(p, p->player, 6, 49, p->player, 6, 49);
        RESET_BLENDS(p);
        player_voice_play(p, 19);
        p->phase++;
        break;
    case 1:
        if (anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}

void actor_step_pose_anim6_states(Actor *p)
{
    switch (p->phase) {
    case 0:
        switch (p->step) {
        case 0:
        case 1:
            actor_set_animation_pair(p, p->player, 6, 50, p->player, 6, 50);
            player_voice_play(p, 18);
            break;
        case 2:
            actor_set_animation_pair(p, p->player, 6, 4, p->player, 6, 4);
            break;
        case 3:
            actor_set_animation_pair(p, p->player, 6, 54, p->player, 6, 54);
            break;
        }
        RESET_BLENDS(p);
        p->phase++;
        break;
    case 1:
        anim_channels_update_playback(p);
        break;
    }
}
