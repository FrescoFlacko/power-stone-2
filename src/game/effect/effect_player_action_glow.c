/* @unit 0c151f48-0c152140 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_actor.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, unsigned, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int effect_model_bank;
extern void matrix_extract_origin_thunk(float *, Vec3 *);
typedef struct {
    Model *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
extern PlayerModelSlot player_table_node4[];
extern PlayerActionColumn player_table_action[];
void effect_tick_player_action_glow(Obj *);
void effect_spawn_player_action_glow(signed char player)
{
    Obj *e;
    Model *m;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = player;
        e->head.callback = effect_tick_player_action_glow;
        e->enabled = 1;
        e->flags = 33;
        e->kind = 1;
        e->rotation.x = e->rotation.y = e->rotation.z = 0;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        model_bank_bind_single_part(e->models[0], 0, 16, effect_model_bank);
        m = e->models[0];
        m->active = 1;
        m->flags = 1041;
        m->alpha = 0.0f;
        m->scale.x = m->scale.y = m->scale.z = 3.0f;
        m->position.z = 50.0f;
    }
}
void effect_tick_player_action_glow(Obj *e)
{
    matrix_extract_origin_thunk(player_table_node4[e->id].model->transform, &e->position);
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 0;
        e->frame = 120;
        e->delay = 4;
        e->index = 0;
    case 1:
        if (--e->delay == 0) {
            e->delay = 4;
            e->index ^= 1;
            model_bank_bind_single_part(e->models[0], e->index, 16, effect_model_bank);
        }
        switch (e->subphase) {
        case 0:
            if ((float)++e->timer >= 8.0f)
                e->subphase++;
            e->models[0]->alpha = (float)e->timer / 8.0f;
            break;
        case 1:
            e->models[0]->alpha = 1.0f;
            if (player_table_action[e->id].action != 17) {
                e->subphase++;
                e->timer = 16;
            }
            break;
        case 2:
            if (--e->timer == 0)
                e->phase++;
            e->models[0]->alpha = (float)e->timer / 16.0f;
            break;
        }
        break;
    case 2:
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}
