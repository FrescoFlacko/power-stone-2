/* @unit 0c0e90a0-0c0e91a0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Actor {
    char pad0;
    signed char group, kind;
    char pad3;
    void (*callback)(struct Actor *);
    char pad8[12];
    signed char phase, sub;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[12];
    float sx, sy, sz;
    char pad76[92];
    signed char visible;
    char pad169[3];
    short flags;
} Actor;
int object_list_insert_end(int, int);
void object_destroy_and_unlink(Actor *);
void collision_body_config_set(Actor *, signed char, signed char, signed char, short, short, short,
                               short);
void stage_entrance_riser_tick(Actor *);

void stage_entrance_riser_tick(Actor *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->sub = 0;
        p->visible = 0;
        p->position.x = 0.0f;
        p->position.z = -650.0f;
        p->position.y = -700.0f;
        p->flags = 1;
    case 1:
        switch (p->sub) {
        case 0:
            p->position.y += 20.0f;
            if (!(p->position.y < 0.0f)) {
                p->position.y = 0.0f;
                p->timer = 5;
                p->sub++;
            }
            break;
        default:
            if (--p->timer <= 0)
                object_destroy_and_unlink(p);
            break;
        }
        break;
    default:
        break;
    }
}

Actor *stage_entrance_riser_spawn(void)
{
    Actor *e = (Actor *)object_list_insert_end(2, 0);
    if (e) {
        e->flags = 15;
        e->callback = stage_entrance_riser_tick;
        e->kind = 0;
        e->group = -1;
        e->sx = e->sy = e->sz = 1.0f;
        collision_body_config_set(e, 2, 21, 1, 16, 0, 0, 15);
    }
    return e;
}
