/* @unit 0c13f908-0c13fa88 @fill 00 */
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
    Vec3 pos, angle;
    char pad64[104];
    signed char active, mode;
    char pad170[2];
    short flags;
    char pad174[22];
    Model *model;
    char pad200[13901];
    signed char action;
} Object;
extern int player_effect_model_banks[];
int model_bank_get_part_count(int, int);
Object *object_create_with_initializer(int, int, int);
int model_bank_bind_object_parts(Object *, int, int);
void object_destroy_and_unlink(Object *);
void effect_tick_action26_beam_stretch(Object *);
void effect_spawn_action26_beam_stretch(Object *parent, int variant)
{
    signed char v = variant;
    Object *p;
    int count = model_bank_get_part_count(4, player_effect_model_banks[parent->kind]);
    if ((p = object_create_with_initializer(5, 0, count)) != 0) {
        p->kind = -1;
        p->variant = v;
        p->update = effect_tick_action26_beam_stretch;
        p->parent = parent;
        model_bank_bind_object_parts(p, 4, player_effect_model_banks[parent->kind]);
        p->active = 1;
        p->flags = 15;
        p->mode = 33;
        p->angle = parent->angle;
        p->pos = parent->pos;
    }
}
void effect_tick_action26_beam_stretch(Object *p)
{
    Object *q;
    p->angle = p->parent->angle;
    p->pos = p->parent->pos;
    q = p->parent;
    if (q->action != 26 || q->phase != 2) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->state) {
    case 0:
        p->model->flags = 31;
        p->model->x += 100.0f;
        p->model->y += 150.0f;
        p->model->scale.x = 1.0f;
        p->model->scale.y = 1.0f;
        p->model->scale.z = 0.1f;
        p->timer = 30;
        p->state++;
    case 1:
        p->model->scale.z += 0.1f;
        if (--p->timer == 0)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
