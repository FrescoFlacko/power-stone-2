/* @unit 0c16f210-0c16f354 @fill 00 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct Model {
    signed char visible;
    char pad1[5];
    short attr;
    char pad8[16];
    Vec3 position;
    char pad36[96];
    Vec3 scale;
} Model;
typedef struct Object Object;
struct Object {
    signed char flags, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[20];
    short timer;
    char pad30[10];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad88[80];
    signed char visible, drawmode;
    short pad170, attr;
    char pad174[6];
    Vec3 color;
    char pad192[4];
    Model *model;
    char pad200[14020];
    float size;
};
extern int effect_model_bank;
extern void actor_part_shrink_blink_tick(Object *);
extern void *model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void actor_select_default_animation(Object *, int);
extern int item_apply_model_and_clear_masks(Object *, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

void actor_part_shrink_blink_spawn(Object *parent, Vec3 *position)
{
    Object *e;
    Model *d;
    {
        void *resource = model_bank_get_part_count(13, effect_model_bank);
        if (resource == 0)
            return;
    }
    if ((e = object_create_with_initializer(1, 0, 1)) == 0)
        return;
    model_bank_bind_object_parts(e, 13, effect_model_bank);
    e->id = parent->id;
    e->update = actor_part_shrink_blink_tick;
    e->position = *position;
    e->scale.x = parent->size * 2.0f;
    e->scale.y = e->scale.z = parent->size;
    e->visible = 1;
    e->attr = 543;
    e->drawmode = 33;
    e->color.y = 0.3f;
    e->color.x = 0.3f;
    e->color.z = 0.9f;
    e->model->visible = 1;
    e->model->attr = 527;
    d = e->model;
    d->scale.x = d->scale.y = d->scale.z = 1.0f;
    d = e->model;
    d->position.y = 0.3f;
    d->position.x = 0.3f;
    e->model->position.z = 0.9f;
    actor_select_default_animation(e, 166);
    item_apply_model_and_clear_masks(e, 72);
    e->rotation.y = parent->rotation.y;
    e->velocity.x = math_sin_angle16(e->rotation.y) * 40.0f;
    e->velocity.z = math_cos_angle16(e->rotation.y) * 40.0f;
    e->timer = 50;
}
