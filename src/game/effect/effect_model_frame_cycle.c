/* @unit 0c161578-0c16166c @fill 00 */
#include "ps2_math.h"
typedef struct Part {
    unsigned char visible;
    char pad01[5];
    short flags;
    char pad08[0x68 - 8];
    Vec3 *anchor;
    Vec3 position;
} Part;
typedef struct Object Object;
struct Object {
    signed char kind, player, variant, slot;
    void (*update)(Object *);
    char pad08[8];
    Object *owner;
    signed char phase;
    char pad15[2];
    signed char state;
    char pad18[4];
    short timer, frame;
    char pad20[4];
    short angle;
    char pad26[2];
    Vec3 position;
    int pitch, heading, roll;
    Vec3 scale, velocity, acceleration;
    char pad64[0xa8 - 0x64];
    unsigned char visible, mode;
    char padaa[2];
    unsigned short flags;
    char padae[0xc4 - 0xae];
    Part *parts[214];
    short owner_angle;
    char pad41e[0x3715 - 0x41e];
    signed char action;
};
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int effect_model_bank;
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Object *);

void effect_tick_model_frame_cycle(Object *e)
{
    if (--e->timer <= 0) {
        e->timer = 4;
        if (++e->frame > 7) {
            object_destroy_and_unlink(e);
            return;
        }
    }
    model_bank_bind_single_part(e->parts[0], e->frame, 9, effect_model_bank);
}

void effect_spawn_model_frame_cycle(Object *owner, Vec3 *position, float scale, int variant)
{
    Object *e;
    Part *part;
    model_bank_get_part_count(9, effect_model_bank);
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->player = owner->player;
        e->variant = variant;
        e->update = effect_tick_model_frame_cycle;
        e->visible = 1;
        e->flags = 63;
        e->mode = 33;
        e->owner = owner;
        e->position = *position;
        e->scale.x = e->scale.y = e->scale.z = scale;
        e->timer = 4;
        e->frame = 0;
        part = e->parts[0];
        model_bank_bind_single_part(part, 0, 9, effect_model_bank);
        part->visible = 1;
        part->flags = 15;
    }
}
