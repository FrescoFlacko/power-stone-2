/* @unit 0c128954-0c128b5c @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int), player_effect_model_banks[];
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, int, int, int,
                                      int);
extern void actor_select_player_animation(Obj *, int);
extern int effect_growing_flash_hand_nodes[2];
typedef struct {
    Model *models[16];
    char pad64[0x3938 - 64];
} PlayerSlot;
extern PlayerSlot player_table_node0[];
void effect_tick_growing_flash_fade(Obj *);
void effect_spawn_growing_flash_fade(Obj *owner)
{
    Obj *e;
    int count = model_bank_get_part_count(11, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(1, 0, count)) != 0) {
        e->head.callback = effect_tick_growing_flash_fade;
        e->id = owner->id;
        e->owner = owner;
        model_bank_bind_object_parts(e, 11, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        matrix_extract_origin_thunk(
            player_table_node0[owner->id].models[effect_growing_flash_hand_nodes[0]]->transform,
            &e->position);
        e->position.y = owner->position.y;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        collision_body_config_set(e, 1, 50, 0, 256, ~(1 << e->id), 0, 240);
        actor_select_player_animation(e, 102);
    }
}
void effect_tick_growing_flash_fade(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 543;
        e->models[0]->scale.x = e->models[0]->scale.y = e->models[0]->scale.z = 0.0f;
        e->models[0]->red = e->models[0]->green = e->models[0]->blue = 1.0f;
        e->timer = 1;
        e->phase++;
    case 1:
        if (--e->timer == 0) {
            e->timer = 20;
            e->phase++;
        }
        break;
    case 2:
        e->scale.x = e->scale.y = (e->scale.z += 0.05000000074505806f);
        m = e->models[0];
        m->scale.x = m->scale.y = (m->scale.z += 0.05000000074505806f);
        if (--e->timer == 0) {
            e->timer = 10;
            e->phase++;
        }
        break;
    case 3:
        e->scale.x = e->scale.y = (e->scale.z += 0.05000000074505806f);
        m = e->models[0];
        m->scale.x = m->scale.y = (m->scale.z += 0.05000000074505806f);
        m = e->models[0];
        m->red = m->green = (m->blue -= 0.10000000149011612f);
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
