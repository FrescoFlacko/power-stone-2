/* @unit 0c126194-0c126358 @fill 00 -extra=a=400 */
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
void effect_tick_staged_scale_bloom(Obj *);
void effect_spawn_staged_scale_bloom(Obj *owner)
{
    register Obj *e;
    long count = model_bank_get_part_count(10, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(1, 0, count)) != 0) {
        model_bank_bind_object_parts(e, 10, player_effect_model_banks[owner->id]);
        e->id = owner->id;
        e->flags = 565;
        e->kind = 33;
        e->head.callback = effect_tick_staged_scale_bloom;
        e->scale.x = (e->scale.y = (e->scale.z = 0.20000000298023224f));
        e->red = (e->green = (e->blue = 1.0f));
        e->index = 0;
        e->position = owner->position;
        e->rotation.y = 32768;
    }
}

void effect_tick_staged_scale_bloom(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
    case 1:
        e->scale.z += 0.10000000149011612f;
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->timer = 6;
        case 1:
            e->scale.x += 0.10000000149011612f;
            e->timer--;
            if (!e->timer) {
                e->subphase++;
                e->timer = 6;
            }
            break;
        case 2:
            e->scale.x -= 0.10000000149011612f;
            e->scale.y += 0.10000000149011612f;
            e->timer--;
            if (!e->timer)
                e->subphase++;
            break;
        case 3:
            e->red -= 0.05000000074505806f;
            if (e->red < 0.0f)
                e->red = 0.0f;
            e->green = (e->blue = e->red);
            e->scale.x -= 0.10000000149011612f;
            if (e->scale.x < 0.20000000298023224f)
                e->scale.x = 0.20000000298023224f;
            e->scale.y -= 0.10000000149011612f;
            if (e->scale.y < 0.20000000298023224f) {
                e->scale.y = 0.20000000298023224f;
                e->phase++;
            }
            break;
        }
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}
