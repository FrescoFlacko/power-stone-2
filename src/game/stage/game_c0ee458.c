/* @unit 0c0ee458-0c0ee580 @fill 00 */
#include "ps2_stage.h"
typedef struct Object Object;
typedef struct Mark {
    unsigned char timer;
} Mark;
struct Object {
    char pad0[16];
    Object *parent;
    signed char state, phase;
    char pad16[5];
    signed char index;
    char pad1c[0x38 - 0x1c];
    int angle;
    char pad3c[0x64 - 0x3c];
    char resource_data[0xa4 - 0x64];
    char *resource;
    signed char active;
    char pada9[3];
    short flags;
    char padae[6];
    float x, y, z;
    char padc0[0x128 - 0xc0];
    short a128, a12a, a12c;
    char pad12e[3];
    signed char flag131, flag132;
    char pad133[0x41c - 0x133];
    Mark mark;
};
extern StageControl stage_control;
extern void object_destroy_and_unlink(Object *);
extern void stage_spawn_quad_part_actor(void);
/* manual: typed notification flag and embedded countdown record. */
int stage_part_hit_flash_start(Object *o)
{
    Mark *m = &o->mark;
    if (o->flag132) {
        m->timer = 5;
        o->flag132 = 0;
        return 1;
    }
    return 0;
}
/* manual: typed countdown, flag word and vector members. */
void stage_part_hit_flash_tick(Object *o)
{
    Mark *m = &o->mark;
    if (m->timer) {
        m->timer--;
        o->flags |= 512;
        o->x = 1.0f;
        o->y = 0.0f;
        o->z = 0.0f;
    } else
        o->flags = 15;
}
/* manual: typed parent notification and original boolean return. */
int stage_part_forward_hit_to_parent(Object *o)
{
    if (o->flag132) {
        o->parent->flag132 = 1;
        o->flag131 = o->flag132 = 0;
        return 1;
    }
    return 0;
}
/* manual: typed world resource table, original switch fallthrough and sibling calls. */
void stage_quad_part_linked_tick(Object *o)
{
    if (stage_control.subphase >= 14) {
        object_destroy_and_unlink(o);
        return;
    }
    switch (o->state) {
    case 0:
        o->state++;
        o->active = 1;
        if (o->index >= 0) {
            o->resource = ((Object *)stage_control.controllers[o->index])->resource_data;
            o->parent = (Object *)stage_control.controllers[o->index];
        }
        o->angle = 0x2aaa;
        o->a128 = 64;
        o->a12c = -1;
        stage_spawn_quad_part_actor();
    case 1:
        o->phase = o->parent->phase;
        stage_part_forward_hit_to_parent(o);
        stage_part_hit_flash_start(o);
        stage_part_hit_flash_tick(o);
        break;
    }
}
