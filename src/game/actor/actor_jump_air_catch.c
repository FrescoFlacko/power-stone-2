/* @unit 0c0925f8-0c092858 @fill EE */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Node;
typedef struct {
    Node *first, *second;
} Models;
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    signed char type; /* 0x02 */
    char pad_3[18];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[4];
    Vec3 position; /* 0x28 */
    char pad_34[4];
    int heading; /* 0x38 */
    char pad_3c[16];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x131 - 0x120];
    signed char pending; /* 0x131 */
    char pad_132[0x17c - 0x132];
    float field_17c; /* 0x17c */
    char pad_180[0x446 - 0x180];
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x371a - 0x448];
    signed char airborne; /* 0x371a */
    char pad_371b[0x3728 - 0x371b];
    signed char field_3728; /* 0x3728 */
    char pad_3729;
    signed char field_372a; /* 0x372a */
    char pad_372b[0x3746 - 0x372b];
    signed char field_3746; /* 0x3746 */
    char pad_3747[0x374b - 0x3747];
    signed char active; /* 0x374b */
    char pad_374c[0x375a - 0x374c];
    signed char mode_375a; /* 0x375a */
    char pad_375b[0x380c - 0x375b];
    Vec3 goal; /* 0x380c */
};
extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern int actor_find_tagged_opponent_b(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern int actor_landing_check(Actor *, int, int);
extern int actor_check_tagged_opponent_grab(Actor *);
extern void actor_set_action(Actor *, int, int);
extern void actor_return_to_neutral(Actor *);
extern char actor_target_search_table[];
extern int actor_select_nearest_target(Actor *, void *);
extern int actor_heading_to_goal_point(Actor *);
extern void actor_launch_ballistic_to_target(Actor *, float, float, float, float);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

void actor_tick_phase_setup(Actor *actor)
{
    Models *models;
    actor->active = 1;
    anim_channels_update_playback(actor);
    if (--actor->timer <= 0) {
        if (actor_select_nearest_target(
                actor, (char *)((unsigned int)actor_target_search_table + actor->type * 120) + 48))
            actor->heading = actor_heading_to_goal_point(actor);
        actor_launch_ballistic_to_target(actor, 35.0f, -3.5f, 600.0f, 1.0f);
        actor_set_animation_pair(actor, actor->player, 2, 11, actor->player, 2, 11);
        models = (Models *)actor->nodes;
        {
            register Node *first = models->first;
            first->blend9c = first->blenda0 = models->second->blend9c = models->second->blenda0 =
                1.0f;
        }
        models = (Models *)actor->nodes;
        {
            Node *first = models->first;
            first->blend94 = models->second->blend94 = first->blend98 = models->second->blend98 =
                1.0f;
        }
        actor->pending = 0;
        actor->timer = 5;
        actor->phase++;
    }
}

void actor_jump_air_catch_tick(Actor *a)
{
    if (--a->timer > 0)
        a->active = 1;
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if (a->field_17c < 0.0f)
        a->velocity.y /= 2.0f;
    if (a->pending) {
        a->pending = 0;
        if (actor_find_tagged_opponent_b(a)) {
            int n;

            if ((n = actor_check_tagged_opponent_grab(a)) != 0) {
                a->field_372a = n - 1;
                a->field_3728 = 1;
                actor_set_action(a, 33, 0);
                return;
            }
        }
    }
    if (a->velocity.y < 0.0f && actor_landing_check(a, 0, 0)) {
        actor_set_animation_pair(a, a->player, 2, 12, a->player, 2, 12);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        a->phase++;
    }
}

void actor_jump_land_finish(Actor *a)
{
    if (anim_channels_update_playback(a)) {
        actor_return_to_neutral(a);
        return;
    }
    anim_apply_root_motion_delta(a);
}

void actor_jump_air_catch_dispatch(Actor *a)
{
    switch (a->phase) {
    case 0:
        actor_tick_phase_setup(a);
        break;
    case 1:
        actor_jump_air_catch_tick(a);
        break;
    case 2:
        actor_jump_land_finish(a);
        break;
    }
}
