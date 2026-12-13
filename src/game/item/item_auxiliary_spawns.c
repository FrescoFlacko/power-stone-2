/* @unit 0c0cb1e4-0c0cb310 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"

typedef Vec3 Vector;
typedef struct Actor {
    char pad0;
    signed char group, kind;
    char pad3;
    void (*callback)(struct Actor *);
    char pad8[8];
    struct Actor *parent;
    char pad14[8];
    short timer, timer2;
    char pad20[8];
    Vector position;
    char pad34[12];
    float sx, sy, sz;
    char pad4c[92];
    signed char visible;
    unsigned char priority;
    char padaa[2];
    short flags;
    char padae[124];
    short angle;
    char pad12c[752];
    unsigned char animation;
    signed char state;
    char pad41e[4];
    signed char flag422;
} Actor;
typedef struct {
    char pad[14220];
    float scale;
    char rest[424];
} Player;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
Actor *object_create_with_initializer(int, int, int);
void actor_hit_refresh_strike_tick(Actor *);
void actor_hit_carried_lift_tick(Actor *);
int item_apply_model_and_clear_masks(Actor *, int);
void item_player_scaled_actor_spawn(Actor *parent, int kind)
{
    Actor *e;
    if ((e = object_create_with_initializer(9, 0, 0)) != 0) {
        e->callback = actor_hit_refresh_strike_tick;
        e->flags = 15;
        e->priority = 64;
        e->group = parent->group;
        e->animation = parent->animation;
        e->parent = parent;
        e->visible = 0;
        e->state = 1;
        e->flag422 = 0;
        e->kind = kind;
        e->sx = e->sy = e->sz = player_table[e->group].scale;
        item_apply_model_and_clear_masks(e, 31);
        e->angle = 0;
        e->timer = 0;
        e->timer2 = 0;
    }
}
void item_positioned_actor_spawn(Actor *parent, int kind)
{
    Actor *e;
    if ((e = object_create_with_initializer(9, 0, 0)) != 0) {
        e->callback = actor_hit_carried_lift_tick;
        e->flags = 15;
        e->priority = 64;
        e->group = parent->group;
        e->animation = parent->animation;
        e->parent = parent;
        e->position = parent->position;
        e->visible = 0;
        e->state = 1;
        e->flag422 = 0;
        e->kind = kind;
        e->sx = e->sy = e->sz = 1.0f;
        item_apply_model_and_clear_masks(e, 0);
        e->angle = 0;
        e->timer = 0;
        e->timer2 = 0;
    }
}
