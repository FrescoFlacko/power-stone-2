/* @unit 0c13fa88-0c13fc40 @fill 00 */
#include "ps2_math.h"
typedef struct {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[104];
    float x, y;
    char pad120[12];
    Vec3 scale;
} Model;
typedef struct Object {
    signed char pad0, kind, variant;
    char pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *parent;
    signed char state;
    char pad21[2];
    signed char phase;
    char pad24[4];
    short timer;
    char pad30[10];
    Vec3 pos;
    struct {
        unsigned int x, y, z;
    } angle;
    Vec3 scale, vel, acc;
    char pad100[68];
    signed char active, mode;
    char pad170[2];
    short flags;
    char pad174[6];
    Vec3 color;
    char pad192[4];
    Model *model;
    char pad200[13901];
    signed char action;
} Object;
extern int player_effect_model_banks[];
int model_bank_get_part_count(int, int);
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Object *, int, int);
void object_destroy_and_unlink(Object *);
void effect_tick_action26_spin_fade(Object *);
void effect_spawn_action26_spin_fade(Object *parent, int variant)
{
    signed char v = variant;
    Object *p;
    int count = model_bank_get_part_count(10, player_effect_model_banks[parent->kind]);
    if ((p = object_create_with_initializer(5, 0, count)) != 0) {
        p->kind = -1;
        p->variant = v;
        p->update = effect_tick_action26_spin_fade;
        p->parent = parent;
        model_bank_bind_object_parts(p, 10, player_effect_model_banks[parent->kind]);
        p->active = 1;
        p->flags = 543;
        p->mode = 33;
        p->angle = parent->angle;
        p->pos = parent->pos;
    }
}
void effect_tick_action26_spin_fade(Object *p)
{
    p->pos = p->parent->pos;
    p->angle.y += (unsigned int)p->vel.y;
    p->vel.y += p->acc.y;
    if (p->parent->action != 26) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->state) {
    case 0:
        p->color.x = 1.0f;
        p->color.y = 1.0f;
        p->color.z = 1.0f;
        p->scale.x = 1.0f;
        p->scale.y = 0.6f;
        p->scale.z = 1.0f;
        p->vel.y = 182.0f;
        p->acc.y = 18.0f;
        p->timer = 50;
        p->state++;
        break;
    case 1:
        if (--p->timer == 0) {
            p->timer = 50;
            p->state++;
        }
        break;
    case 2:
        p->color.x -= 0.02f;
        p->color.y -= 0.02f;
        p->color.z -= 0.02f;
        p->scale.x -= 0.02f;
        p->scale.y += 0.02f;
        p->scale.z -= 0.02f;
        if (--p->timer == 0)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
    }
}
