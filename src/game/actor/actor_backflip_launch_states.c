/* @unit 0c09209c-0c0922cc @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer, w30;
    char pad32[8];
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
};
extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern int actor_heading_to_goal_point(Actor *);
extern void actor_turn_toward_goal_point(Actor *, int);
extern void actor_launch_ballistic_to_target(Actor *, float, float, float, float);
extern void anim_apply_root_motion_delta(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int actor_landing_check(Actor *, int, int);
extern int actor_find_tagged_opponent_b(Actor *);
extern void actor_return_to_neutral(Actor *);
extern void player_sfx_play_footstep_variant(int, int);

void actor_backflip_launch_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 16, p->player, 2, 16);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->turn_flag = 1;
        p->move_flag = 1;
        p->position.y += 200.0f;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_turn_toward_goal_point(p, 0x4000);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 600.0f, 1.0f);
        p->hit = 0;
        p->phase++;
    }
    anim_apply_root_motion_delta(p);
}

void actor_backflip_air_tick(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0)) {
        if (p->hit && actor_find_tagged_opponent_b(p)) {
            actor_set_animation_pair(p, p->player, 2, 25, p->player, 2, 25);
            p->heading = actor_heading_to_goal_point(p);
        } else {
            actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
            p->heading = (unsigned short)(p->heading + 0x8000);
        }
        p->phase++;
    }
}

void actor_backflip_land_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        p->velocity.y = p->acceleration.y = 0.0f;
        actor_return_to_neutral(p);
    }
}

void actor_backflip_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_backflip_launch_tick(p);
        break;
    case 1:
        actor_backflip_air_tick(p);
        break;
    case 2:
        actor_backflip_land_tick(p);
        break;
    }
}

void actor_backflip_begin(Actor *p)
{
    actor_set_animation_pair(p, -1, 2, 3, -1, 2, 3);
    anim_channels_update_playback(p);
    player_sfx_play_footstep_variant(p->player, 1);
}
