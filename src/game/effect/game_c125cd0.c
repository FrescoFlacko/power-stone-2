/* @unit 0c125cd0-0c125e4c @fill 00 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct Model Model;
typedef struct Object Object;
struct Object {
    signed char flags, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[8];
    Object *owner;
    char pad20[20];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad88[80];
    signed char visible, drawmode;
    short pad170, attr;
    char pad174[18];
    int count;
    Model *models[1];
};
extern int player_effect_model_banks[];
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int rand(void);
extern void _modls(void);
extern float math_sin_angle16(int), math_cos_angle16(int);
extern void effect_owner_debris_tumble_tick(Object *);
void effect_spawn_owner_debris_tumble(Object *owner)
{
    Object *object;
    int i, angle;
    float t, s;
    if ((object = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    for (i = 0; i < object->count; i++) {
        model_bank_bind_single_part(object->models[i], 3, 13, player_effect_model_banks[owner->id]);
    }
    object->visible = 1;
    object->attr = 15;
    object->drawmode = owner->drawmode;
    object->update = effect_owner_debris_tumble_tick;
    object->owner = owner;
    object->rotation = owner->rotation;
    object->position = owner->position;
    object->position.y += 50.0f + 20.0f * (float)(rand() % 20);
    angle = (rand() % 16) * 4096;
    t = math_sin_angle16(angle);
    s = math_cos_angle16(angle);
    object->position.x += t * 150.0f;
    object->position.z += s * 150.0f;
    object->velocity.y = -2.0f;
    angle = (rand() % 16) * 1024;
    t = math_sin_angle16(angle);
    s = math_cos_angle16(angle);
    object->velocity.x = -(t * 2.0f);
    object->velocity.z = -(s * 2.0f);
}
