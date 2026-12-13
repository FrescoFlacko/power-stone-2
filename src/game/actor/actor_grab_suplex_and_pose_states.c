/* @unit 0c0aa974-0c0ab058 @fill 00 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend GrabPart;
typedef struct GrabActor {
    signed char tag, player, kind, variant;
    char pad4[16];
    signed char state, phase, step, motion;
    char pad24[4];
    short timer, delay;
    char pad32[8];
    Vec3 position;
    int rot[3];
    char pad64[0x118 - 64];
    GrabPart *parts[2];
    char pad120[0x135 - 0x120];
    signed char sfx_id;
    char pad136[0x168 - 0x136];
    float ground;
    char pad16c[0x445 - 0x16c];
    signed char release[3];
    char pad448[0x1650 - 0x448];
    int field_1650;
    char pad1654[0x371a - 0x1654];
    signed char flag_371a;
    char pad371b[0x3728 - 0x371b];
    signed char carrying;
    char pad3729[0x3770 - 0x3729];
    struct GrabActor *partner;
} GrabActor;
typedef ModelPart PlayerModel;

#define GRAB_RESET(actor)                                                                      \
    do {                                                                                       \
        (actor)->parts[0]->blend9c = (actor)->parts[0]->blenda0 = (actor)->parts[1]->blend9c = \
            (actor)->parts[1]->blenda0 = 1.0f;                                                 \
        (actor)->parts[0]->blend94 = (actor)->parts[1]->blend94 = (actor)->parts[0]->blend98 = \
            (actor)->parts[1]->blend98 = 1.0f;                                                 \
    } while (0)

extern PlayerModelColumn player_table_node12[];
extern float stage_fall_out_y;
extern char actor_grab_suplex_range_query_b[];
extern char actor_grab_suplex_range_query_a[];

extern void actor_set_animation_pair(GrabActor *, int, int, int, int, int, int);
extern unsigned char anim_channels_update_playback(GrabActor *);
extern void anim_apply_root_motion_delta(GrabActor *);
extern void actor_return_to_neutral(GrabActor *);
extern int actor_predicate_always_true(GrabActor *, const void *);
extern void player_voice_play(GrabActor *, int);
extern void actor_place_attached_in_front(GrabActor *, int, float);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void player_sfx_play_mapped(int, int);
extern void player_env_cue_play_bank0(int, int);
extern void actor_spawn_heavy_landing_effect(GrabActor *);
extern void actor_hit_apply_partner_by_index(GrabActor *, int);
extern void actor_hit_launch_partner_by_index(GrabActor *, int);
extern void effect_spawn_owner_flame_puff(GrabActor *, int);
extern void effect_spawn_player_drop_bounce(GrabActor *, int);

void actor_anim6_pose6_start(GrabActor *actor)
{
    actor_set_animation_pair(actor, actor->player, 6, 6, actor->player, 6, 6);
    GRAB_RESET(actor);
    actor->step++;
}

void actor_anim6_pose6_wait(GrabActor *actor)
{
    if (anim_channels_update_playback(actor))
        actor->phase++;
}

void actor_anim6_pose6_state(GrabActor *actor)
{
    switch (actor->step) {
    case 0:
        actor_anim6_pose6_start(actor);
        break;
    case 1:
        actor_anim6_pose6_wait(actor);
        break;
    }
}

int actor_grab_suplex_range_choice(GrabActor *actor)
{
    if (actor_predicate_always_true(actor, actor_grab_suplex_range_query_b))
        return 1;
    if (actor_predicate_always_true(actor, actor_grab_suplex_range_query_a))
        return 0;
    return 99;
}

void actor_grab_suplex_start(GrabActor *actor)
{
    float limit;
    if (!actor->partner) {
        actor_return_to_neutral(actor);
        return;
    }
    actor_set_animation_pair(actor, actor->player, 5, 2, actor->player, 5, 2);
    GRAB_RESET(actor);
    actor_set_animation_pair(actor->partner, -1, 5, 49, -1, 5, 49);
    GRAB_RESET(actor->partner);
    actor->partner->carrying = 0;
    if (actor->ground > (limit = stage_fall_out_y) && actor->partner->ground > limit) {
        actor->position.y = actor->ground < actor->partner->ground ? actor->ground - 1.0f
                                                                   : actor->partner->ground - 1.0f;
    }
    actor->partner->release[1] = 1;
    actor->partner->release[2] = 1;
    actor_place_attached_in_front(actor, 0, 150.0f);
    actor->timer = 0;
    actor->delay = 14;
    actor->phase++;
}

void actor_grab_suplex_tick(GrabActor *actor)
{
    Vec3 v;
    if (actor->timer) {
        if (!anim_channels_update_playback(actor)) {
            anim_apply_root_motion_delta(actor);
            return;
        }
        actor_return_to_neutral(actor);
        return;
    }
    if (!actor->partner) {
        actor_return_to_neutral(actor);
        return;
    }
    if (anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    anim_apply_root_motion_delta(actor);
    if (--actor->delay == 0)
        actor->partner->release[0] = 1;
    switch ((int)actor->parts[0]->frame) {
    case 30:
        player_voice_play(actor, 1);
        actor_hit_apply_partner_by_index(actor, 48);
        matrix_extract_origin_thunk(player_table_node12[actor->player].model->transform, &v);
        effect_particle_burst_at_transform(&v, actor->rot, actor->player, 1);
        player_sfx_play_mapped(actor->partner->player, 2);
        break;
    case 40:
        player_env_cue_play_bank0(actor->partner->player, actor->partner->sfx_id);
        break;
    case 80:
    case 81:
        actor->position.y -= 2.0f;
        break;
    case 82:
        player_voice_play(actor, 2);
        matrix_extract_origin_thunk(player_table_node12[actor->player].model->transform, &v);
        effect_particle_burst_at_transform(&v, actor->rot, actor->player, 1);
        player_sfx_play_mapped(actor->partner->player, 3);
        actor_spawn_heavy_landing_effect(actor);
        actor->timer = 1;
        actor_hit_apply_partner_by_index(actor, 49);
        actor_hit_launch_partner_by_index(actor, 49);
        break;
    }
}

void actor_grab_suplex_dispatch(GrabActor *actor)
{
    switch (actor->phase) {
    case 0:
        actor_grab_suplex_start(actor);
        break;
    case 1:
        actor_grab_suplex_tick(actor);
        break;
    }
    actor->partner = 0;
}

void actor_grab_suplex_state_entry(GrabActor *actor)
{
    switch (actor->carrying) {
    case 0:
    default:
        actor_grab_suplex_dispatch(actor);
        break;
    }
}

void actor_grab_suplex_partner_hold(GrabActor *actor)
{
    if (actor->partner->state != 2) {
        actor_return_to_neutral(actor);
        return;
    }
    anim_channels_update_playback(actor);
    anim_apply_root_motion_delta(actor);
    actor->partner->partner = actor;
}

void actor_grab_suplex_partner_entry(GrabActor *actor)
{
    switch (actor->carrying) {
    case 0:
    default:
        actor_grab_suplex_partner_hold(actor);
        break;
    }
}

void actor_anim6_motion_exit_state(GrabActor *actor)
{
    switch (actor->phase) {
    case 0:
        if (actor->motion)
            actor_set_animation_pair(actor, actor->player, 6, 0, actor->player, 6, 0);
        else
            actor_set_animation_pair(actor, actor->player, 6, 1, actor->player, 6, 1);
        GRAB_RESET(actor);
        actor->phase++;
    case 1:
        if (anim_channels_update_playback(actor))
            actor_return_to_neutral(actor);
        break;
    }
}

void actor_anim6_taunt_fx_state(GrabActor *actor)
{
    switch (actor->phase) {
    case 0:
        switch (actor->motion) {
        case 0:
            if (actor->flag_371a)
                actor_set_animation_pair(actor, actor->player, 6, 12, actor->player, 6, 12);
            else
                actor_set_animation_pair(actor, actor->player, 6, 2, actor->player, 6, 2);
            break;
        case 1:
            if (actor->flag_371a) {
                actor_set_animation_pair(actor, actor->player, 6, 13, actor->player, 6, 13);
                actor->field_1650 = 0x1555;
                actor->timer = 0;
            } else {
                actor_set_animation_pair(actor, actor->player, 6, 3, actor->player, 6, 3);
            }
            break;
        case 2:
            actor_set_animation_pair(actor, actor->player, 6, 4, actor->player, 6, 4);
            break;
        case 3:
            actor_set_animation_pair(actor, actor->player, 6, 5, actor->player, 6, 5);
            break;
        }
        GRAB_RESET(actor);
        actor->phase++;
    case 1:
        switch (actor->motion) {
        case 1:
            if (actor->flag_371a && actor->parts[0]->frame >= 32.0f && --actor->timer <= 0) {
                actor->timer = 2;
                effect_spawn_owner_flame_puff(actor, 0);
            }
            break;
        case 3:
            if (actor->parts[0]->frame == 77.0f)
                effect_spawn_player_drop_bounce(actor, 0);
            break;
        default:
            break;
        }
        anim_channels_update_playback(actor);
        break;
    }
}
