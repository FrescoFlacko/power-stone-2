/* @unit 0c16c730-0c16c8e8 @fill 00 -extra=a=400 */
#include "ps2_effect_tables.h"
#include "ps2_math.h"
typedef struct Model {
    char pad0[6];
    short kind;
    char pad8[32];
    Vec3 position;
    char pad52[52];
    Vec3 *anchor;
} Model;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[32];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char active, type;
    char pad170[2];
    short kind;
    char pad174[22];
    Model *model[3];
} Effect;
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void effect_tick_descending_model(Effect *);
extern void actor_select_default_animation(Effect *, int);
extern void collision_body_config_set(Effect *, int, int, int, int, int, int, int);
extern int effect_model_bank, aux_model_bank;
extern signed char current_stage;
extern float stage_floor_height;
extern const VecXZ stage_descending_model_spots[], stage_descending_model_stage_offsets[];
extern int rand(void);
void stage_spawn_descending_models(void)
{
    int i;
    const VecXZ *spot;
    Effect *p;
    i = 0;
    do {
        model_bank_get_part_count(74, aux_model_bank);
        if ((p = object_create_with_initializer(6, 0, 3)) != 0) {
            p->update = effect_tick_descending_model;
            p->player = -1;
            p->subtype = i;
            p->active = 0;
            p->kind = 31;
            p->type = 33;
            model_bank_bind_single_part(p->model[0], 0, 74, aux_model_bank);
            p->model[0]->kind = 15;
            model_bank_bind_single_part(p->model[1], 0, 84, effect_model_bank);
            p->model[1]->kind = 527;
            p->model[1]->anchor = &p->model[0]->position;
            model_bank_bind_single_part(p->model[2], 1, 84, effect_model_bank);
            p->model[2]->kind = 15;
            {
                Model **models = p->model;
                models[2]->anchor = &models[0]->position;
            }
            p->scale.x = (p->scale.y = (p->scale.z = 2.0f));
            p->position.y = stage_floor_height + 4000.0f;
            p->position.x = (stage_descending_model_stage_offsets[current_stage].x +
                             (spot = &stage_descending_model_spots[i])->x) +
                            (float)(rand() % 201) - 100.0f;
            p->position.z = (stage_descending_model_stage_offsets[current_stage].z + spot->z) +
                            (float)(rand() % 201) - 100.0f;
        }
    } while (++i < 32);
}
