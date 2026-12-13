/* @unit 0c13ad68-0c13adbc @fill 00 -extra=a=400 */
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
extern void effect_tick_depth_ring_sequence(int);
void effect_spawn_id_callback_vectors(signed char id, Vector *position, Vector *velocity)
{
    Object *object;

    if ((object = object_create_with_initializer(1, 0, 2)) != 0) {
        object->id = id;
        object->callback = effect_tick_depth_ring_sequence;
        object->position = *position;
        object->velocity = *velocity;
    }
}
