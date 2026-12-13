/* @unit 0c143dd8-0c143ff0 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;

extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int), player_model_banks_b[][2];
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern Vec3 effect_attach_scale_burst_position;
extern Ang3 effect_attach_scale_burst_rotation;
void effect_attach_scale_burst_update(Obj *);
void effect_attach_scale_burst_create(Obj *owner)
{
    Obj *e;
    int count = model_bank_get_part_count(13, player_model_banks_b[owner->id][0]);
    int i, off;
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(e, 13, player_model_banks_b[owner->id][0]);
        for (i = 0, off = 0; i < count; i++, off += 4) {
            Model *m = *(Model **)((char *)e->models + off);
            m->scale.x = m->scale.y = m->scale.z = 0.0f;
            m->flags = 31;
        }
        e->head.callback = effect_attach_scale_burst_update;
        e->id = owner->id;
        e->flags = 15;
        e->kind = owner->kind;
        e->owner = owner;
        e->attachment = owner->models[4]->transform;
        e->position = effect_attach_scale_burst_position;
        e->rotation = effect_attach_scale_burst_rotation;
    }
}
void effect_attach_scale_burst_update(Obj *e)
{
    Vec3 *s;
    float *t;
    Model *model;
    float d;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
    case 1:
        switch (e->subphase) {
        case 0:
            e->enabled = 1;
            e->timer = 3;
            e->subphase++;
        case 1:
            s = &e->models[0]->scale;
            d = .3333333432674408f;
            s->x += d;
            s->y = s->z = s->x;
            if (--e->timer > 0)
                break;
            e->timer = 3;
            model = e->models[1];
            model->scale.x = model->scale.y = 1.0f;
            e->subphase++;
            break;
        case 2:
            s = &e->models[0]->scale;
            s->x -= .1428571492433548f;
            s->y = s->z = s->x;
            t = &e->models[1]->scale.z;
            d = .3333333432674408f;
            *t += d;
            if (!(*t > 0.0f))
                *t = 0.0f;
            if (--e->timer > 0)
                break;
            e->timer = 7;
            e->subphase++;
            break;
        default:
            s = &e->models[0]->scale;
            d = .1428571492433548f;
            s->x -= d;
            if (s->x < 0.0f)
                s->x = 0.0f;
            s->y = s->z = s->x;
            t = &e->models[1]->scale.z;
            *t -= .1428571492433548f;
            if (!(*t > 0.0f))
                *t = 0.0f;
            if (--e->timer > 0)
                break;
            object_destroy_and_unlink(e);
            break;
        }
        break;
    }
}
