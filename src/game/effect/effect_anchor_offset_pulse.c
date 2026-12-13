/* @unit 0c13f398-0c13f5dc @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int), player_effect_model_banks[];
extern int effect_anchor_offset_pulse_nodes[];
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int), math_cos_angle16(int);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
typedef struct {
    Model *models[16];
    char pad64[0x3938 - 64];
} PlayerSlot;
extern PlayerSlot player_table_node0[];
void effect_tick_anchor_offset_pulse(Obj *);
void effect_spawn_anchor_offset_pulse(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(1, player_effect_model_banks[owner->id]))) != 0) {
        e->head.callback = effect_tick_anchor_offset_pulse;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 1, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->rotation = owner->rotation;
        matrix_extract_origin_thunk(
            player_table_node0[owner->id].models[effect_anchor_offset_pulse_nodes[0]]->transform,
            &e->position);
        {
            float (*cosine)(int) = math_sin_angle16;
            e->position.x +=
                100.0f * (cosine(81920 - e->rotation.x) * math_cos_angle16(81920 - e->rotation.y));
            e->position.y -= math_cos_angle16(81920 - e->rotation.x) * 100.0f;
            e->position.z +=
                100.0f * (cosine(81920 - e->rotation.x) * cosine(81920 - e->rotation.y));
        }
    }
}
void effect_tick_anchor_offset_pulse(Obj *e)
{
    Model *m;
    short timer = 10;
    switch (e->phase) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        e->models[0]->scale.x = 0.0f;
        e->models[0]->scale.y = 0.0f;
        e->models[0]->scale.z = 0.0f;
        e->timer = timer;
        e->phase++;
    case 1:
        m = e->models[0];
        m->scale.x = m->scale.y = (m->scale.z += .05000000074505806f);
        if (--e->timer == 0) {
            e->models[0]->flags = 543;
            e->models[0]->red = 1.0f;
            e->models[0]->green = 1.0f;
            e->models[0]->blue = 1.0f;
            e->timer = timer;
            e->phase++;
        }
        break;
    case 2:
        m = e->models[0];
        m->scale.x = m->scale.y = (m->scale.z += .05000000074505806f);
        m = e->models[0];
        m->red = m->green = (m->blue -= .10000000149011612f);
        if (--e->timer == 0)
            e->phase++;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
