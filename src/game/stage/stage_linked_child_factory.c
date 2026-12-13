/* @unit 0c0d4010-0c0d409c @fill 00 */
#include "ps2_math.h"
typedef struct Actor Actor;
typedef struct {
    short owner_id;
} Link;
typedef struct Part {
    char pad0[6];
    short flags;
    char pad8[0x28 - 8];
    Vec3 position;
} Part;
struct Actor {
    char pad0;
    signed char layer, variant, pad3;
    void (*tick)(Actor *);
    char pad8[8];
    Actor *parent;
    signed char phase;
    char pad15[15];
    short id;
    char pad26[2];
    Vec3 position, rotation;
    float sx, sy, sz;
    char pad4c[88];
    void *attachment;
    unsigned char visible, mode;
    char padaa[2];
    unsigned short flags;
    char padae[18];
    int count;
    Part *parts[16];
    char pad104[0x41c - 0x104];
    Link link;
};
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Actor *, int, int);
extern Actor *object_create_with_initializer(int, int, int);

extern int aux_model_bank;
extern void stage_tick_linked_child_spawner(Actor *);

void stage_spawn_linked_child(Actor *parent)
{
    Actor *child;
    int count = model_bank_get_part_count(11, aux_model_bank);
    if ((child = object_create_with_initializer(5, 0, count)) != 0) {
        Link *link;
        Link *dest;
        model_bank_bind_object_parts(child, 11, aux_model_bank);
        child->tick = stage_tick_linked_child_spawner;
        child->layer = -1;
        child->flags = 15;
        child->mode = 33;
        child->parent = parent;
        child->attachment = &parent->parts[0]->position;
        link = (child->position.y = -70.0f, &child->link);
        dest = link;
        dest->owner_id = parent->id;
    }
}
