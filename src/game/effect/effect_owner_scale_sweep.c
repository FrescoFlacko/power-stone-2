/* @unit 0c129260-0c1293a8 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id;
    char pad2[2];
    void (*update)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[116];
    signed char enabled, kind;
    char pad170[2];
    short flags;
    char pad174[22];
    Model *models[16];
};
typedef struct {
    Model *models[16];
    char pad64[0x3938 - 64];
} PlayerModels;
extern PlayerModels player_table_node0[];
extern int effect_owner_scale_sweep_hand_nodes[2];
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
void effect_tick_owner_scale_sweep(Obj *);
void effect_spawn_owner_scale_sweep(Obj *owner)
{
    Obj *e;
    int count = model_bank_get_part_count(13, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->update = effect_tick_owner_scale_sweep;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_object_parts(e, 13, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        matrix_extract_origin_thunk(
            player_table_node0[owner->id].models[effect_owner_scale_sweep_hand_nodes[0]]->transform,
            &e->position);
        e->position = owner->position;
        e->position.y = owner->position.y + 50.0f;
    }
}
void effect_tick_owner_scale_sweep(Obj *e)
{
    Model *m;
    switch (e->phase) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        m = e->models[0];
        m->scale.x = m->scale.y = m->scale.z = 1.0f;
        e->timer = 30;
        e->phase++;
    case 1:
        e->models[0]->scale.x -= 0.03333333507180214f;
        e->models[0]->scale.y += 0.03333333507180214f;
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
