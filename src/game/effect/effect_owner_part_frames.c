/* @unit 0c16e8f0-0c16e9cc @fill 00 */
#include "ps2_math.h"
extern char effect_owner_part_zero_position[];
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
extern int aux_model_bank;
extern void effect_orbit_tether_update(Object *);
extern int model_bank_bind_single_part(Part *, int, int, int);

void effect_owner_part_frames_spawn(Object *owner)
{
    Object *e;
    int i, offset, frame, parts;
    int *bank = &aux_model_bank;
    short *angle;
    parts = (frame = model_bank_get_part_count(68, *bank)) - 1;
    if ((e = object_create_with_initializer(1, 0, parts)) != 0) {
        const int zero = 0;
        i = zero;
        offset = zero;
        frame--;
        if (parts > 0)
            do {
                model_bank_bind_single_part(*(Part **)((char *)e->parts + offset), frame, 68,
                                            *bank);
                (*(Part **)((char *)e->parts + offset))->position =
                    ((const Vec3 *)effect_owner_part_zero_position)[0];
                i++;
                offset += 4;
                frame--;
            } while (i < parts);
        e->flags = 31;
        e->mode = 33;
        e->update = effect_orbit_tether_update;
        e->player = owner->player;
        e->owner = owner;
        angle = &e->owner_angle;
        *angle = owner->angle;
        e->position = owner->position;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
    }
}
