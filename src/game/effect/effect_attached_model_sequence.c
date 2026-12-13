/* @unit 0c13f734-0c13f908 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern int player_effect_model_banks[], effect_attached_model_sequence_nodes[];
typedef struct {
    Obj *models[16];
    char pad64[0x3938 - 64];
} PlayerSlot;
extern PlayerSlot player_table_node0[];
void effect_tick_attached_model_sequence(Obj *);
void effect_spawn_attached_model_sequence(Obj *owner, unsigned char variant)
{
    Obj *e;
    int count = model_bank_get_part_count(6, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->id = -1;
        e->variant = variant;
        e->head.callback = effect_tick_attached_model_sequence;
        e->owner = owner;
        model_bank_bind_object_parts(e, 6, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 527;
        e->kind = 33;
        matrix_extract_origin_thunk(&player_table_node0[owner->id]
                                         .models[effect_attached_model_sequence_nodes[variant]]
                                         ->position,
                                    &e->position);
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->rotation = owner->rotation;
        e->position.y = owner->position.y;
    }
}
void effect_tick_attached_model_sequence(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->red = 0.0f;
        e->green = 0.0f;
        e->blue = 0.0f;
        e->models[0]->active = 1;
        e->models[1]->active = 0;
        e->models[2]->active = 0;
        e->timer = 6;
        e->phase++;
    case 1:
        e->red += 0.1666666716337204f;
        e->green += 0.1666666716337204f;
        e->blue += 0.1666666716337204f;
        if (--e->timer == 0) {
            e->models[0]->active = 0;
            e->models[1]->active = 1;
            e->models[2]->active = 0;
            e->timer = 6;
            e->phase++;
        }
        break;
    case 2:
        if (--e->timer == 0) {
            e->models[0]->active = 0;
            e->models[1]->active = 0;
            e->models[2]->active = 1;
            e->timer = 6;
            e->phase++;
        }
        break;
    case 3:
        e->red -= 0.1666666716337204f;
        e->green -= 0.1666666716337204f;
        e->blue -= 0.1666666716337204f;
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
