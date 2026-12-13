/* @unit 0c0cb310-0c0cb448 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
extern char item_player_attachment_body_config[];

typedef Vec3 Vector;
typedef Ang3s Angles;
typedef struct Player {
    char pad0;
    signed char group;
    char pad2[38];
    Vector position;
    char pad34[28];
    float vy;
    char pad54[14016];
    signed char active, state;
    char pad3716[35];
    signed char action;
    char pad373a[428];
    short attachment;
    char rest[80];
} Player;
typedef struct Actor {
    char pad0;
    signed char group;
    char pad2[2];
    void (*callback)(struct Actor *);
    char pad8[8];
    Player *parent;
    char pad14[8];
    short timer, timer2;
    char pad20[4];
    short id;
    char pad26[2];
    Vector position;
    char pad34[12];
    float sx, sy, sz;
    char pad4c[92];
    signed char visible;
    unsigned char priority;
    char padaa[2];
    short flags;
    char padae[124];
    Angles rotation;
    char pad130[76];
    float carry;
} Actor;
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
Actor *object_create_with_initializer(int, int, int);
void object_destroy_and_unlink(Actor *);
void collision_body_config_copy(Actor *, void *);
void item_player_attachment_tick(Actor *e)
{
    Player *player = &player_table[e->group];
    e->position.x = player->position.x;
    e->position.z = player->position.z;
    if (e->carry > 0) {
        player->position.y = e->position.y;
        player->vy = 0;
    }
    if (!e->carry)
        e->position.y = player->position.y;
    if (((player->active && (player->state == 32)) &&
         (((player->action == 27) || (player->action == 35)) || (player->action == 36))) &&
        (player->attachment == e->id))
        return;
    object_destroy_and_unlink(e);
}

void item_player_attachment_spawn(Player *parent)
{
    Actor *e;
    if ((e = object_create_with_initializer(2, 0, 0)) != 0) {
        e->callback = item_player_attachment_tick;
        e->flags = 15;
        e->priority = 64;
        e->group = parent->group;
        e->parent = parent;
        e->position = parent->position;
        e->visible = 0;
        e->sx = e->sz = 1.0f;
        e->sy = 0.1f;
        collision_body_config_copy(e, (void *)item_player_attachment_body_config);
        e->rotation.z = 240;
        e->rotation.x = 0;
        e->rotation.y = 0;
        e->timer = 0;
        e->timer2 = 0;
        parent->attachment = e->id;
    }
}
