/* @unit 0c13b7c0-0c13b818 @fill EE -extra=a=400 */
#include "ps2_math.h"
typedef Vec3i Vector;
typedef struct {
    char pad0;
    signed char id, subtype;
    char pad3;
    void (*callback)(int);
    char pad8[32];
    Vector position, velocity;
} Object;
extern Object *object_create_with_initializer(int, int, int);
extern void effect_tick_secondary_depth_sequence(int);
void effect_spawn_copy_id_vectors(signed char id, Vector *position, Vector *velocity, int subtype)
{
    Object *object;
    if ((object = object_create_with_initializer(1, 0, 2)) != 0) {
        object->id = id;
        object->callback = effect_tick_secondary_depth_sequence;
        object->subtype = subtype;
        object->position = *position;
        object->velocity = *velocity;
    }
}
