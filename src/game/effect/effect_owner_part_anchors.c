/* @unit 0c12bac0-0c12bbc0 @fill 00 */
#include "ps2_math.h"
extern const int effect_part_anchor_pair_parts[];
typedef struct Part {
    unsigned char visible;
    char pad01[5];
    short flags;
    char pad08[0x28 - 8];
    Vec3 origin;
    char pad34[0x68 - 0x34];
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
extern int player_effect_model_banks[];
extern void object_destroy_and_unlink(Object *);
extern int model_bank_bind_object_parts(Object *, int, int);
void effect_tick_part_anchor_pair(Object *);

void effect_spawn_part_anchor_pair(Object *owner, unsigned char variant)
{
    Object *e;
    const int *part_index;
    register Part *first, *second;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(1, player_effect_model_banks[owner->player]))) != 0) {
        e->update = effect_tick_part_anchor_pair;
        e->player = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 1, player_effect_model_banks[owner->player]);
        e->visible = 1;
        e->flags = 15;
        e->mode = 33;
        first = e->parts[0];
        part_index = &(effect_part_anchor_pair_parts)[variant];
        first->anchor = &owner->parts[*part_index]->origin;
        second = e->parts[1];
        second->anchor = &owner->parts[*part_index]->origin;
    }
}

void effect_tick_part_anchor_pair(Object *e)
{
    Object *owner;
    switch (e->phase) {
    case 0:
        e->phase++;
    case 1:
        owner = e->owner;
        if (owner->state > 3 || owner->action != 26)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
