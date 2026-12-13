/* @unit 0c0922cc-0c0925f8 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Hit reaction: turn and relaunch, bounce, fall and recover states, their dispatcher and the knockback start. */
typedef ModelBlend Node;
typedef struct Actor {
    signed char tag, player;
    char pad2[20];
    signed char step; /* 0x16 */
    char pad17[0x1c - 0x17];
    short timer; /* 0x1c */
    char pad1e[0x28 - 0x1e];
    Vec3 position; /* 0x28 */
    char pad34[0x38 - 0x34];
    int heading; /* 0x38 */
    char pad3c[0x4c - 0x3c];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad120[0x12e - 0x120];
    short angle; /* 0x12e */
    char pad130;
    signed char pending; /* 0x131 */
    char pad132[0x446 - 0x132];
    signed char flag_446, flag_447;
    char pad448[0x374b - 0x448];
    signed char turning; /* 0x374b */
    char pad374c[0x3830 - 0x374c];
    short target_angle; /* 0x3830 */
} Actor;
extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_turn_toward_goal_point(Actor *, int);
extern void actor_launch_ballistic_to_target(Actor *, float, float, float, float);
extern int actor_find_tagged_opponent_b(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_return_to_neutral(Actor *);
extern int actor_align_position_to_pole(Actor *, float);

void actor_hit_turn_relaunch(Actor *a)
{
    if (anim_channels_update_playback(a)) {
        actor_set_animation_pair(a, a->player, 2, 18, a->player, 2, 18);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        a->flag_446 = 1;
        a->flag_447 = 1;
        a->heading = (unsigned short)(a->heading + 0x8000);
        actor_turn_toward_goal_point(a, 0x4000);
        actor_launch_ballistic_to_target(a, 35.0f, -3.5f, 600.0f, 100.0f);
        a->pending = 0;
        a->step = 1;
    }
}

/* Bounce tick: integrate motion; on a pending contact bounce up with halved horizontal speed, else start falling when descending. */
void actor_hit_bounce_tick(Actor *a)
{
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (a->pending) {
        a->pending = 0;
        if (actor_find_tagged_opponent_b(a)) {
            actor_set_animation_pair(a, a->player, 2, 20, a->player, 2, 20);
            a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c =
                a->nodes[1]->blenda0 = 1.0f;
            a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 =
                a->nodes[1]->blend98 = 1.0f;
            a->velocity.x /= 2.0f;
            a->acceleration.x = 0.0f;
            a->velocity.y = 5.0f;
            a->acceleration.y = -0.5f;
            a->velocity.z /= 2.0f;
            a->acceleration.z = 0.0f;
            a->step = 2;
            return;
        }
    }
    if (a->velocity.y < 0.0f && actor_landing_check(a, 0, 0)) {
        actor_set_animation_pair(a, a->player, 2, 19, a->player, 2, 19);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        a->step = 3;
    }
}

void actor_hit_fall_tick(Actor *a)
{
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (a->velocity.y < 0.0f && actor_landing_check(a, 0, 0))
        actor_return_to_neutral(a);
}

void actor_hit_recover_wait(Actor *a)
{
    if (anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}

void actor_hit_state_dispatch(Actor *a)
{
    switch (a->step) {
    case 0:
        actor_hit_turn_relaunch(a);
        break;
    case 1:
        actor_hit_bounce_tick(a);
        break;
    case 2:
        actor_hit_fall_tick(a);
        break;
    case 3:
        actor_hit_recover_wait(a);
        break;
    }
}

void actor_hit_turn_start(Actor *a)
{
    a->target_angle = a->angle ^ 64;
    a->turning = 1;
    actor_set_animation_pair(a, a->player, 2, 10, a->player, 2, 10);
    actor_align_position_to_pole(a, 0.1f);
    a->timer = 10;
}
