/* @unit 0c1606f4-0c16079c @fill 00 */
#include "ps2_math.h"
typedef struct Actor Actor;
typedef struct Part {
    unsigned char visible;
    char pad1[5];
    short flags;
    char pad8[96];
    void *target;
    float dx, dy, dz;
    char pad78[12];
    float rx, ry, rz;
} Part;
struct Actor {
    char pad0;
    signed char layer, variant, pad3;
    void (*tick)(Actor *);
    char pad8[8];
    Actor *parent;
    signed char phase;
    char pad15[7];
    short roll, yaw, pitch;
    short heading;
    char pad26[2];
    Vec3 position, rotation;
    float sx, sy, sz;
    char pad4c[24];
    Vec3 target_position;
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

extern int effect_model_bank;
extern void effect_spinning_scale_tick(Actor *);
extern int model_bank_bind_single_part(Part *, int, int, int);

void effect_spawn_spinning_scale(Actor *parent, int variant)
{
    Actor *child;
    if ((child = object_create_with_initializer(5, 0, 1)) != 0) {
        Part *part;
        child->layer = parent->layer;
        child->variant = variant;
        child->tick = effect_spinning_scale_tick;
        child->visible = 1;
        child->flags = 15;
        child->mode = 33;
        child->parent = parent;
        child->yaw = child->roll = 0;
        child->pitch = 15;
        part = child->parts[0];
        model_bank_bind_single_part(part, 0, 18, effect_model_bank);
        part->visible = 1;
        part->flags = 63;
        part->rx = part->ry = part->rz = 0.0f;
        part->dx = 0.0f;
        part->dy = 200.0f;
        part->dz = 0.0f;
        part->target = &parent->target_position;
    }
}
