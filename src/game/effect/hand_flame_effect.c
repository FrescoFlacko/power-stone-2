/* @unit 0c126618-0c1267e0 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef Vec3i Int3;
typedef struct {
    char pad0[0x28];
    Vec3 position;
    char pad34[0x2d0 - 0x34];
} SubBone;
typedef struct Model {
    char pad0[0x68];
    Vec3 *anchor;
    Vec3 position;
    Int3 rotation;
    char pad84[0x90 - 0x84];
    Vec3 drift;
} Model;
typedef struct {
    int index, resource;
} PartSpec;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[8];
    Object *owner;
    signed char phase;
    char pad15[0x28 - 0x15];
    Vec3 position;
    Vec3 rotation;
    char pad40[0xa8 - 0x40];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[18];
    int count;
    Model *parts[2];
    char padcc[0x468 - 0xcc];
    SubBone bones[3][6];
    char pad[0x3715 - 0x468 - 3 * 0x10e0];
    signed char state;
    char pad3716[4];
    signed char set;
};
extern PartSpec hand_flame_part_specs[];
extern const void *player_effect_model_banks[];
extern GamePlayer player_table[];
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(void *, int, int, const void *);
extern void object_destroy_and_unlink(Object *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
void hand_flame_effect_update(Object *e);

void hand_flame_effect_spawn(Object *parent)
{
    Object *e;
    Model *part;
    int i;
    if ((e = object_create_with_initializer(5, 1, 2)) == 0)
        return;
    for (i = 0; i < e->count; i += 1) {
        part = e->parts[i];
        model_bank_bind_single_part(part, hand_flame_part_specs[i].index,
                                    hand_flame_part_specs[i].resource,
                                    player_effect_model_banks[parent->id]);
        if (0 == i)
            part->anchor = &parent->bones[parent->set][1].position;
        else {
            part->position.z = 140.0f;
            part->drift.x = 0.0f;
            part->drift.y = 27.0f;
            part->drift.z = 1.0f;
        }
    }
    e->visible = 1;
    e->flags = 15;
    e->mode = parent->mode;
    e->id = parent->id;
    e->update = hand_flame_effect_update;
    e->position = parent->position;
    e->rotation = parent->rotation;
    e->owner = parent;
}

void hand_flame_effect_update(Object *e)
{
    Model *part;
    if (e->owner->state != 20) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
    case 1:
        part = e->parts[1];
        vector3_add(&part->position, &part->position, &part->drift);
        part->rotation.x += 0x2000;
        part->drift.y -= 1.0f;
        if (!player_table[e->id].visible)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
