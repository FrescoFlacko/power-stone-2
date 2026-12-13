/* @unit 0c140130-0c1402c4 @fill 00 -extra=a=400 */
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
void update_owner_expanding_flash_burst(Obj *);
void spawn_owner_expanding_flash_burst(Obj *owner)
{
    Obj *e;
    int count = model_bank_get_part_count(3, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->head.callback = update_owner_expanding_flash_burst;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 3, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->rotation = owner->rotation;
        e->position = owner->position;
    }
}
void update_owner_expanding_flash_burst(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        e->models[0]->scale.x = 0.0f;
        e->models[0]->scale.y = 0.0f;
        e->models[0]->scale.z = 0.0f;
        e->timer = 10;
        e->phase++;
    case 1:
        e->models[0]->scale.x = e->models[0]->scale.y =
            (e->models[0]->scale.z += 0.05000000074505806f);
        if (--e->timer == 0) {
            e->models[0]->flags = 543;
            e->models[0]->red = 1.0f;
            e->models[0]->green = 1.0f;
            e->models[0]->blue = 1.0f;
            e->timer = 10;
            e->phase++;
        }
        break;
    case 2:
        e->models[0]->scale.x = e->models[0]->scale.y =
            (e->models[0]->scale.z += 0.05000000074505806f);
        e->models[0]->red = e->models[0]->green = (e->models[0]->blue -= 0.10000000149011612f);
        if (--e->timer == 0)
            e->phase++;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
