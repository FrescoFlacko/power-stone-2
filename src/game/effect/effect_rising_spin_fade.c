/* @unit 0c128b5c-0c128da4 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int), player_effect_model_banks[];
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int effect_rising_spin_hand_nodes[2];
typedef struct {
    Model *models[16];
    char pad64[0x3938 - 64];
} PlayerSlot;
extern PlayerSlot player_table_node0[];
extern void matrix_extract_origin_thunk(float *, Vec3 *);
void effect_tick_rising_spin_fade(Obj *);
void effect_spawn_rising_spin_fade(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(12, player_effect_model_banks[owner->id]))) != 0) {
        e->head.callback = effect_tick_rising_spin_fade;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 12, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        matrix_extract_origin_thunk(
            player_table_node0[owner->id].models[effect_rising_spin_hand_nodes[0]]->transform,
            &e->position);
        e->position.y = owner->position.y;
    }
}
void effect_tick_rising_spin_fade(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        m = e->models[0];
        m->scale.x = m->scale.y = m->scale.z = 0.0f;
        e->timer = 1;
        e->phase++;
    case 1:
        e->models[0]->rotation.y += 1274;
        if (--e->timer == 0) {
            m = e->models[0];
            m->scale.x = m->scale.z = .05000000074505806f;
            e->timer = 30;
            e->phase++;
        }
        break;
    case 2:
        e->models[0]->rotation.y += 1274;
        e->models[0]->scale.y += .03333333507180214f;
        if (--e->timer == 0) {
            e->timer = 20;
            e->models[0]->flags = 543;
            e->models[0]->red = 1.0f;
            e->models[0]->green = 1.0f;
            e->models[0]->blue = 1.0f;
            e->phase++;
        }
        break;
    case 3:
        e->models[0]->rotation.y += 1274;
        m = e->models[0];
        m->scale.x = (m->scale.z += .05000000074505806f);
        e->models[0]->red -= .02500000037252903f;
        e->models[0]->green -= .02500000037252903f;
        e->models[0]->blue -= .02500000037252903f;
        if (--e->timer == 0) {
            e->timer = 20;
            e->phase++;
        }
        break;
    case 4:
        e->models[0]->rotation.y += 1274;
        e->models[0]->red -= .02500000037252903f;
        e->models[0]->green -= .02500000037252903f;
        e->models[0]->blue -= .02500000037252903f;
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
