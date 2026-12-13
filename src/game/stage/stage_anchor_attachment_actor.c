/* @unit 0c0f0934-0c0f09e8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct Actor Actor;
typedef LightPart Part;
struct Actor {
    char pad0;
    signed char layer, variant, pad3;
    void (*tick)(Actor *);
    char pad8[8];
    Actor *parent;
    signed char phase;
    char pad15[6];
    signed char anchor;
    char pad1c[8];
    short heading;
    char pad26[2];
    Vec3 position, rotation;
    float sx, sy, sz;
    char pad4c[24];
    Vec3 target;
    char pad70[52];
    void *attachment;
    unsigned char visible, mode;
    char padaa[2];
    unsigned short flags;
    char padae[18];
    int count;
    Part *parts[1];
};
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Actor *, int, int);
extern Actor *object_create_with_initializer(int, int, int);

extern int common_model_bank;
extern Actor *stage_anchor_objects[];
extern void object_destroy_and_unlink(Actor *);

void stage_tick_anchor_attachment(Actor *actor)
{
    switch (actor->phase) {
    case 0:
        actor->phase++;
        actor->visible = 1;
        if (actor->anchor >= 0) {
            actor->attachment = &stage_anchor_objects[actor->anchor]->target;
        }
        break;
    case 1:
        return;
    default:
        object_destroy_and_unlink(actor);
        break;
    }
}

/* The entry ignores r4. The variant is passed in r5. */
Actor *stage_spawn_anchor_attachment(Actor *parent, int variant)
{
    Actor *actor;
    int count = model_bank_get_part_count(21, common_model_bank);
    if ((actor = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(actor, 21, common_model_bank);
        actor->tick = stage_tick_anchor_attachment;
        actor->layer = -1;
        actor->flags = 15;
        actor->mode = 33;
        actor->variant = variant;
    }
    return actor;
}
