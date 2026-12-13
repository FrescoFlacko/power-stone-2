/* @unit 0c158ca0-0c158dc8 @fill 00 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct Object Object;
struct Object {
    signed char flags, id, kind, pad3;
    void (*update)(Object *);
    char pad8[32];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    char pad76[93];
    signed char drawmode;
    short pad170, attr;
};
extern int effect_model_bank;
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern void effect_waypoint_burst_tick(Object *);
void effect_spawn_waypoint_burst(int kind, Vec3 *position, Vec3 *target)
{
    Object *object;
    int group;
    Vec3 delta;
    float horizontal, length, squared, fullSquared, vertical, sine, cosine, pitchCos;
    group = model_bank_get_part_count(21, effect_model_bank);
    if ((object = object_create_with_initializer(5, 0, group)) == 0)
        return;
    model_bank_bind_object_parts(object, 21, effect_model_bank);
    object->attr = 31;
    object->drawmode = 33;
    object->id = -1;
    object->kind = kind;
    object->update = effect_waypoint_burst_tick;
    object->position = *position;
    object->position.y += 200.0f;
    object->scale.x = 0.7f;
    object->scale.y = 0.7f;
    object->scale.z = 0.7f;
    vector3_subtract(&delta, target, position);
    delta.y += 100.0f;
    squared = delta.x * delta.x + delta.z * delta.z;
    fullSquared = squared + delta.y * delta.y;
    horizontal = math_signed_sqrt(squared);
    length = math_signed_sqrt(fullSquared);
    sine = delta.x / horizontal;
    cosine = delta.z / horizontal;
    vertical = -(delta.y / length * 1.0f);
    pitchCos = horizontal / length;
    object->rotation.y = math_atan2_angle16(sine, cosine);
    object->rotation.x = math_atan2_angle16(vertical, pitchCos);
}
