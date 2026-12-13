/* @unit 0c0cacac-0c0cafc0 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* Actor-linked hit object: follow the linked actor and remove the hit once that actor leaves the matching
   throw, strike or animation state (modes 0-5); modes 4/5 switch to their late impact entry at frame 8. */
typedef ModelBlend Model;
typedef struct Hit {
    signed char active, owner, mode;
    char pad3[0x1c - 3];
    short link, count;
    char pad20[8];
    Vec3 position;
    Ang3 rotation;
    char pad40[0x4c - 0x40];
    Vec3 velocity;
    char pad58[0x128 - 0x58];
    short masks[2];
} Hit;
typedef struct Actor {
    signed char active, player;
    char pad2[0x1c - 2];
    short timer, hit_frames;
    char pad20[8];
    Vec3 position;
    Ang3 rotation;
    char pad40[0x4c - 0x40];
    Vec3 velocity;
    char pad58[0x118 - 0x58];
    Model *models[2];
    char pad120[0x3715 - 0x120];
    signed char mode;
    char pad3716[0x3732 - 0x3716];
    signed char move;
    char pad3733[0x3739 - 0x3733];
    signed char throw_kind;
    char pad373a[0x3740 - 0x373a];
    signed char team_bit;
    char pad3741[0x3818 - 0x3741];
    unsigned short anim_frame;
    char pad381a[0x3938 - 0x381a];
} Actor;
extern GamePlayer player_table[];
#define player_table ((Actor *)player_table) /* this unit's view */
extern void object_destroy_and_unlink(Hit *);
extern void actor_select_common_animation(Hit *, unsigned char);

void hit_tick_actor_linked(Hit *e)
{
    Actor *p;
    switch (e->mode) {
    case 0:
        p = &player_table[e->link];
        e->position = p->position;
        e->velocity = p->velocity;
        e->rotation = p->rotation;
        if (p->mode == 32 && p->throw_kind == 16 && p->timer == 0) {
            if (p->team_bit != 255) {
                e->masks[1] &= ~(1 << p->team_bit);
            }
            return;
        }
        break;
    case 1:
        p = &player_table[e->owner];
        e->position = p->position;
        e->velocity = p->velocity;
        e->rotation = p->rotation;
        if (p->mode == 7 && p->move == 10)
            return;
        break;
    case 2:
        p = &player_table[e->owner];
        e->position = p->position;
        e->velocity = p->velocity;
        e->rotation = p->rotation;
        if (p->mode == 7 && p->move == 11 && e->link == p->anim_frame) {
            if (--e->count > 0)
                return;
        }
        break;
    case 3:
        p = &player_table[e->owner];
        e->position = p->position;
        e->velocity = p->velocity;
        e->rotation = p->rotation;
        if (p->mode == 7 && p->move == 11 && e->link == p->anim_frame)
            return;
        break;
    case 4:
        p = &player_table[e->owner];
        e->position = p->position;
        e->velocity = p->velocity;
        e->rotation = p->rotation;
        if (++p->hit_frames == 8)
            actor_select_common_animation(e, 10);
        if (p->mode == 7 && p->move == 15 && e->link == p->anim_frame &&
            p->models[0]->frame < 22.0f)
            return;
        break;
    case 5:
        p = &player_table[e->owner];
        e->position = p->position;
        e->velocity = p->velocity;
        e->rotation = p->rotation;
        if (++p->hit_frames == 8)
            actor_select_common_animation(e, 12);
        if (p->mode == 7 && p->move == 15 && e->link == p->anim_frame &&
            p->models[0]->frame < 23.0f)
            return;
        else
            break;
    default:
        return;
    }
    object_destroy_and_unlink(e);
}
