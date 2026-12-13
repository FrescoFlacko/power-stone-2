/* @unit 0c0e5874-0c0e590c @fill 00 */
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
    char pad15[15];
    short heading;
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
    Part *parts[1];
};
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Actor *, int, int);
extern Actor *object_create_with_initializer(int, int, int);

extern int common_model_bank;
extern signed char stage_parent_scale_fade_models[];
extern void stage_parent_scale_fade_tick(Actor *);

void stage_spawn_parent_scale_fade(Actor *parent)
{
    Actor *child;
    int count = model_bank_get_part_count(stage_parent_scale_fade_models[parent->variant - 1],
                                          common_model_bank);
    child = object_create_with_initializer(5, 0, count);
    if (child) {
        model_bank_bind_object_parts(child, stage_parent_scale_fade_models[parent->variant - 1],
                                     common_model_bank);
        child->flags = 31;
        child->mode = 33;
        child->parent = parent;
        child->position = parent->position;
        child->position.y = 0.0f;
        child->tick = stage_parent_scale_fade_tick;
        child->sx = child->sz = 1.0f;
        child->sy = 0.0f;
    }
}
