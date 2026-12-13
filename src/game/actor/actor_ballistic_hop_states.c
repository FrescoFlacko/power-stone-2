/* @unit 0c0a6f14-0c0a74b0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Ballistic hop actions: the hop launch toward the nearest target, its flight and landing (animation 11),
   the recovery waits, the launch variant (animations 23/24 with the landing effects), and the dispatcher
   on the state byte +22 (launch set: +21). */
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
    char pad306[3];
    signed char b135;
    char pad310[0x17c - 310];
    float lift;
    char pad380[0x446 - 0x180];
    signed char turn_flag, move_flag;
    char pad448[0x371c - 0x448];
    signed char launch;
    char pad371d[0x374b - 0x371d];
    signed char busy;
};
extern char actor_target_search_table[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void player_env_cue_play_bank0(int, int);
extern void player_env_cue_play_bank1(int, int);
extern void actor_launch_ballistic_to_target(Actor *, float, float, float, float);
extern int actor_select_nearest_target(Actor *, char *);
extern int actor_find_tagged_opponent_b(Actor *);
extern int actor_heading_to_goal_point(Actor *);
extern void actor_spawn_landing_surface_effect(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern void actor_return_to_neutral(Actor *);
extern void actor_set_mirrored_anim_pair(Actor *, int, int, int);
extern void smoke_puff_spawn_at_position(int, Vec3 *, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

#define RESET_BLENDS(p)                                                           \
    (p)->models[0]->blend9c = (p)->models[0]->blenda0 = (p)->models[1]->blend9c = \
        (p)->models[1]->blenda0 = 1.0f;                                           \
    (p)->models[0]->blend94 = (p)->models[1]->blend94 = (p)->models[0]->blend98 = \
        (p)->models[1]->blend98 = 1.0f

void actor_ballistic_hop_windup_tick(Actor *p)
{
    p->busy = 1;
    anim_channels_update_playback(p);
    if (--p->timer <= 0) {
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 48);
        p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
        actor_set_mirrored_anim_pair(p, p->player, 2, 10);
        RESET_BLENDS(p);
        p->timer = 5;
        p->phase++;
    }
}

void actor_ballistic_hop_flight_tick(Actor *p)
{
    if (--p->timer > 0)
        p->busy = 1;
    anim_channels_update_playback(p);
    if (p->lift < 0.0f)
        p->velocity.y /= 2.0f;
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        if (p->hit && actor_find_tagged_opponent_b(p)) {
            actor_set_action(p, 6, 0);
            return;
        }
        if (p->kind != 2)
            p->heading = (unsigned short)(p->heading + 0x8000);
        actor_set_mirrored_anim_pair(p, p->player, 2, 11);
        RESET_BLENDS(p);
        actor_spawn_landing_surface_effect(p);
        p->phase++;
        p->timer = 35;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_ballistic_hop_land_tick(Actor *p)
{
    int frame = (int)p->models[0]->frame;
    switch (frame) {
    case 20:
        player_env_cue_play_bank1(p->player, p->b135);
        break;
    }
    if (anim_channels_update_playback(p)) {
        p->phase = 4;
        actor_set_mirrored_anim_pair(p, p->player, 0, 10);
        RESET_BLENDS(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_ballistic_hop_recover_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_ballistic_hop_settle_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_ballistic_launch_start_tick(Actor *p)
{
    p->busy = 1;
    if (anim_channels_update_playback(p)) {
        actor_set_mirrored_anim_pair(p, p->player, 2, 23);
        RESET_BLENDS(p);
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 48);
        p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
        p->subphase++;
    }
}

void actor_ballistic_launch_land_tick(Actor *p)
{
    int target;
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        if (p->hit && (target = actor_find_tagged_opponent_b(p)) != 0) {
            actor_set_mirrored_anim_pair(p, p->player, 2, 24);
            RESET_BLENDS(p);
        } else {
            smoke_puff_spawn_at_position(p->player, &p->position, 1);
            if (target == 2) {
                actor_set_action(p, 6, 0);
                return;
            }
            player_env_cue_play_bank0(p->player, p->b135);
            actor_set_mirrored_anim_pair(p, p->player, 2, 24);
            RESET_BLENDS(p);
        }
        p->subphase++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_ballistic_launch_recover_tick(Actor *p)
{
    int frame = (int)p->models[0]->frame;
    switch (frame) {
    case 1:
        player_env_cue_play_bank0(p->player, p->b135);
        break;
    case 25:
        player_env_cue_play_bank1(p->player, p->b135);
        break;
    }
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_ballistic_hop_dispatch(Actor *p)
{
    if (p->launch) {
        switch (p->subphase) {
        case 0:
            actor_ballistic_launch_start_tick(p);
            break;
        case 1:
            actor_ballistic_launch_land_tick(p);
            break;
        case 2:
            actor_ballistic_launch_recover_tick(p);
            break;
        }
    } else {
        switch (p->phase) {
        case 0:
            actor_ballistic_hop_windup_tick(p);
            break;
        case 1:
            actor_ballistic_hop_flight_tick(p);
            break;
        case 2:
            actor_ballistic_hop_land_tick(p);
            break;
        case 3:
            actor_ballistic_hop_settle_tick(p);
            break;
        case 4:
            actor_ballistic_hop_recover_tick(p);
            break;
        }
    }
}
