/* @unit 0c125e4c-0c125edc @fill 00 */
#include "ps2_math.h"
/* Owner-state debris: drift and tumble while the owner stays in state 20, ending once it falls below the floor. */
typedef Vec3i Int3;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[14];
    Object *owner;
    signed char phase;
    char pad15[0x28 - 0x15];
    Vec3 position;
    Int3 rotation;
    char pad40[12];
    Vec3 velocity;
    char pad58[0x3715 - 0x58];
    signed char state;
};
extern void object_destroy_and_unlink(Object *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);

void effect_owner_debris_tumble_tick(Object *e)
{
    if (e->owner->state != 20) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
    case 1:
        vector3_add(&e->position, &e->position, &e->velocity);
        e->rotation.x += 0x38e;
        e->rotation.y += 0x71c;
        e->rotation.z += 0xaaa;
        if (!(e->position.y > 0.0f))
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
