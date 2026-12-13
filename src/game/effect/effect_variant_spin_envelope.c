/* @unit 0c12c388-0c12c534 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int player_effect_model_banks[];
void effect_tick_variant_spin_envelope(Obj *);
void effect_spawn_variant_spin_envelope(Obj *owner)
{
    int count = model_bank_get_part_count(4, player_effect_model_banks[owner->variant]);
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->head.callback = effect_tick_variant_spin_envelope;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 4, player_effect_model_banks[owner->variant]);
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->position = owner->position;
        e->rotation = owner->rotation;
        e->scale.x = e->scale.y = e->scale.z = 0.6000000238418579f;
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
    }
}
void effect_tick_variant_spin_envelope(Obj *e)
{
    Model *m = e->models[0];
    switch (e->phase) {
    case 0:
        m->scale.x = 0.009999999776482582f;
        m->scale.y = 0.0f;
        m->scale.z = 0.009999999776482582f;
        e->timer = 20;
        e->phase++;
        break;
    case 1:
        m->scale.y += 0.10000000149011612f;
        if (--e->timer == 0) {
            e->timer = 10;
            e->phase++;
        }
        break;
    case 2:
        m->scale.x += 0.10000000149011612f;
        m->scale.y -= 0.15000000596046448f;
        m->scale.z += 0.10000000149011612f;
        m->rotation.y += 182;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 3:
        m->rotation.y += 182;
        if (e->owner->phase > 3) {
            e->timer = 10;
            e->phase++;
        }
        break;
    case 4:
        m->rotation.y += 182;
        m->scale.y -= 0.05000000074505806f;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 5:
    case 6:
        object_destroy_and_unlink(e);
        break;
    }
}
