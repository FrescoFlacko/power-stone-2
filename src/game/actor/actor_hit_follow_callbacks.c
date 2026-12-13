/* @unit 0c0cafc0-0c0cb1e4 @fill 00 */
#include "ps2_item.h"
#include "ps2_math.h"
#include "ps2_actor.h"
/* Actor-linked hit callbacks: follow the thrower while its grab animation (994/995 or 997/998) plays; refresh
   the strike impact every 20 frames while its owner item is live; and a carried lift that raises the actor
   onto ledges within 4 units. */
typedef struct Hit {
    signed char active, owner;
    char pad2[14];
    ItemObject *item;
    signed char phase;
    char pad15[7];
    short timer, refreshed;
    char pad20[8];
    Vec3 position;
    Ang3 rotation;
    char pad40[0x4c - 0x40];
    Vec3 velocity;
    char pad58[0x12a - 0x58];
    short mask;
    char pad12c[0x168 - 0x12c];
    float ground;
} Hit;
typedef struct Actor {
    signed char active, player;
    char pad2[0x16 - 2];
    signed char sub;
    char pad17[0x28 - 0x17];
    Vec3 position;
    Ang3 rotation;
    char pad40[0x4c - 0x40];
    Vec3 velocity;
    char pad58[0x3714 - 0x58];
    signed char in_play, mode;
    char pad3716[0x3818 - 0x3716];
    unsigned short anim;
    char pad381a[0x3938 - 0x381a];
} Actor;
extern GamePlayer player_table[];
#define player_table ((Actor *)player_table) /* this unit's view */
extern void object_destroy_and_unlink(Hit *);
extern void actor_select_common_animation(Hit *, unsigned char);
extern int collision_body_rising(Actor *);
extern float _builtin_fabsf(float);

void actor_hit_follow_grab_tick(Hit *e)
{
    Actor *p = &player_table[e->owner];
    e->position = p->position;
    e->rotation = p->rotation;
    if (p->sub == 0) {
        if (p->mode != 8 || (p->anim != 994 && p->anim != 995))
            object_destroy_and_unlink(e);
    } else {
        if (p->mode != 8 || (p->anim != 997 && p->anim != 998))
            object_destroy_and_unlink(e);
    }
}

void actor_hit_refresh_strike_tick(Hit *e)
{
    Actor *p = &player_table[e->owner];
    e->position = p->position;
    e->velocity = p->velocity;
    e->rotation = p->rotation;
    if (p->mode == 0)
        e->mask = 0;
    else
        e->mask = ~(1 << e->owner);
    if (--e->timer <= 0) {
        e->timer = 20;
        if (e->refreshed == 0) {
            if (p->mode != 7)
                actor_select_common_animation(e, 14);
            else {
                if (collision_body_rising(p))
                    actor_select_common_animation(e, 4);
                else
                    actor_select_common_animation(e, 5);
                ++e->refreshed;
            }
        }
        if (p->mode != 7)
            e->refreshed = 0;
    }
    if (e->item->item_mode != 5)
        object_destroy_and_unlink(e);
}

void actor_hit_carried_lift_tick(Hit *e)
{
    Actor *p = &player_table[e->owner];
    e->position.x = p->position.x;
    e->position.z = p->position.z;
    switch (e->phase) {
    case 0:
        e->position.y = e->velocity.y = p->position.y;
        e->phase++;
        break;
    case 1:
        if (e->velocity.y + 1.0f < e->ground) {
            if (4.0f > _builtin_fabsf(e->ground - e->velocity.y))
                p->position.y += _builtin_fabsf(e->ground - e->velocity.y);
        }
        e->velocity.y = e->ground;
        break;
    }
    if (p->in_play && p->mode == 41)
        return;
    object_destroy_and_unlink(e);
}
