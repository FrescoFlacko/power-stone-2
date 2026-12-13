/* @unit 0c129534-0c1296c4 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


extern Obj *object_create_with_initializer(int, int, int);
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
void effect_tick_scale_color_envelope(Obj *);
void effect_spawn_elevated_scale_color(Obj *owner)
{
    Obj *e;
    int count = model_bank_get_part_count(16, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->head.callback = effect_tick_scale_color_envelope;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 16, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->position = owner->position;
        e->position.y += 200.0f;
    }
}
void effect_tick_scale_color_envelope(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        m = e->models[0];
        m->scale.x = m->scale.y = m->scale.z = 0.0f;
        e->timer = 20;
        e->phase++;
    case 1:
        m = e->models[0];
        m->scale.x = m->scale.y = (m->scale.z += 0.019999999552965164f);
        if (--e->timer == 0) {
            e->models[0]->flags = 543;
            m = e->models[0];
            m->alpha = m->red = m->green = m->blue = 1.0f;
            e->timer = 20;
            e->phase++;
        }
        break;
    case 2:
        m = e->models[0];
        m->scale.x = m->scale.y = (m->scale.z += 0.019999999552965164f);
        m = e->models[0];
        m->alpha = m->red = m->green = (m->blue -= 0.05000000074505806f);
        if (--e->timer == 0)
            e->phase++;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
