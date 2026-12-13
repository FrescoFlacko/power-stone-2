/* @unit 0c13f5dc-0c13f734 @fill 00 */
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
extern int player_effect_model_banks[], effect_attached_grow_pulse_nodes[];
typedef struct {
    Obj *models[16];
    char pad64[0x3938 - 64];
} PlayerSlot;
extern PlayerSlot player_table_node0[];
void effect_tick_attached_grow_pulse(Obj *);
void effect_spawn_attached_grow_pulse(Obj *owner, unsigned char variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(8, player_effect_model_banks[owner->id]))) != 0) {
        e->head.callback = effect_tick_attached_grow_pulse;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 8, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        matrix_extract_origin_thunk(&player_table_node0[owner->id]
                                         .models[effect_attached_grow_pulse_nodes[variant]]
                                         ->position,
                                    &e->position);
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->rotation = owner->rotation;
        e->position.y = owner->position.y;
        if (variant)
            e->rotation.y += 0x8000;
    }
}
void effect_tick_attached_grow_pulse(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->scale.x = 0.0f;
        e->scale.y = 0.0f;
        e->scale.z = 0.0f;
        e->timer = 10;
        e->phase++;
    case 1:
        e->scale.x = e->scale.y = e->scale.z += 0.1f;
        if (--e->timer == 0)
            e->phase++;
        break;
    case 2:
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
