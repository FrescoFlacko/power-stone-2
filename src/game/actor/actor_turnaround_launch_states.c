/* @unit 0c0a7b08-0c0a80b8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Turn-around launch actions: the idle notify, the turn and ballistic launch toward the nearest target
   (animation 12), its landing (animation 13), the launch variant (animations 23/24 with the landing
   effects), the dispatcher on the state byte +21, and the form block cooldown. */
typedef ModelBlend Model;
typedef struct Block {
    char pad0[6];
    short fade;
    char pad8[0x78 - 8];
    int glow;
    char pad7c[0x90 - 0x7c];
} Block;
typedef struct {
    int active, count;
} Cooldown;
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
    char pad310[0x446 - 310];
    signed char turn_flag, move_flag;
    char pad448[0x468 - 0x448];
    Block blocks[2][30];
    char pad2628[0x371a - 0x2628];
    signed char form;
    char pad371b;
    signed char launch;
    char pad371d[0x38f8 - 0x371d];
    Cooldown cooldown;
};
extern char actor_target_search_table[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void player_voice_play(Actor *, int);
extern void player_sfx_play_footstep_variant(int, int);
extern void player_env_cue_play_bank0(int, int);
extern void player_env_cue_play_bank1(int, int);
extern void actor_launch_ballistic_to_target(Actor *, float, float, float, float);
extern int actor_select_nearest_target(Actor *, char *);
extern int actor_find_tagged_opponent_b(Actor *);
extern int actor_heading_to_goal_point(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern void actor_return_to_neutral(Actor *);
extern void actor_set_mirrored_anim_pair(Actor *, int, int, int);
extern void smoke_puff_spawn_at_position(int, Vec3 *, int);
extern void smoke_puff_spawn_player_ring(int, Vec3 *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

#define RESET_BLENDS(p)                                                           \
    (p)->models[0]->blend9c = (p)->models[0]->blenda0 = (p)->models[1]->blend9c = \
        (p)->models[1]->blenda0 = 1.0f;                                           \
    (p)->models[0]->blend94 = (p)->models[1]->blend94 = (p)->models[0]->blend98 = \
        (p)->models[1]->blend98 = 1.0f

void actor_turnaround_idle_notify(Actor *p)
{
    actor_set_mirrored_anim_pair(p, -1, 2, 3);
    player_sfx_play_footstep_variant(p->player, 1);
    anim_channels_update_playback(p);
}

void actor_turnaround_launch_start_tick(Actor *p)
{
    int target;
    if (anim_channels_update_playback(p)) {
        p->subphase++;
        actor_set_mirrored_anim_pair(p, p->player, 2, 12);
        RESET_BLENDS(p);
        anim_channels_update_playback(p);
        p->heading = (unsigned short)(p->heading + 0x8000);
        target = actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 24);
        if (target && p->player + 1 != target)
            p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
    }
}

void actor_turnaround_launch_land_tick(Actor *p)
{
    int target;
    int frame = (int)p->models[0]->frame;
    switch (frame) {
    case 34:
        player_env_cue_play_bank0(p->player, p->b135);
        break;
    }
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        if ((p->hit && (target = actor_find_tagged_opponent_b(p)) != 0) || target == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        p->subphase++;
        player_env_cue_play_bank0(p->player, p->b135);
        smoke_puff_spawn_player_ring(p->player, &p->position);
        actor_set_mirrored_anim_pair(p, p->player, 2, 13);
        RESET_BLENDS(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_turnaround_launch_recover_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_turnaround_strike_start_tick(Actor *p)
{
    int target;
    if (anim_channels_update_playback(p)) {
        p->subphase++;
        actor_set_mirrored_anim_pair(p, p->player, 2, 23);
        RESET_BLENDS(p);
        anim_channels_update_playback(p);
        p->heading = (unsigned short)(p->heading + 0x8000);
        target = actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 24);
        if (target && p->player + 1 != target)
            p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
    }
}

void actor_turnaround_strike_land_tick(Actor *p)
{
    int target;
    int frame = (int)p->models[0]->frame;
    switch (frame) {
    case 13:
        player_voice_play(p, 1);
        break;
    case 25:
        player_env_cue_play_bank1(p->player, p->b135);
        break;
    }
    anim_channels_update_playback(p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        if (p->hit && (target = actor_find_tagged_opponent_b(p)) != 0) {
            p->subphase++;
            actor_set_mirrored_anim_pair(p, p->player, 2, 24);
            RESET_BLENDS(p);
            return;
        }
        if (target == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        p->subphase++;
        player_env_cue_play_bank0(p->player, p->b135);
        smoke_puff_spawn_at_position(p->player, &p->position, 1);
        actor_set_mirrored_anim_pair(p, p->player, 2, 24);
        RESET_BLENDS(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_turnaround_strike_recover_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_turnaround_launch_dispatch(Actor *p)
{
    if (p->launch) {
        switch (p->subphase) {
        case 0:
            actor_turnaround_strike_start_tick(p);
            break;
        case 1:
            actor_turnaround_strike_land_tick(p);
            break;
        case 2:
            actor_turnaround_strike_recover_tick(p);
            break;
        }
    } else {
        switch (p->subphase) {
        case 0:
            actor_turnaround_launch_start_tick(p);
            break;
        case 1:
            actor_turnaround_launch_land_tick(p);
            break;
        case 2:
            actor_turnaround_launch_recover_tick(p);
            break;
        }
    }
}

void actor_form_block_cooldown_tick(Actor *p)
{
    Cooldown *c = &p->cooldown;
    if (c->active >= 1) {
        if (--c->count < 0) {
            c->count = 45;
            c->active = 0;
        }
    }
    if (p->form) {
        p->blocks[p->form][0].fade = 15;
        p->blocks[p->form][0].glow += 0x300;
    }
}
