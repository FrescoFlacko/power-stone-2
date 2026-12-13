/* @unit 0c15e078-0c15e208 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef Ang3 Angles;
typedef struct Model {
    signed char active;
    char pad1[5];
    short kind;
    char pad8[16];
    Vec3 scale;
    char pad36[4];
    Vec3 position;
    char pad52[56];
    Vec3 motion, rotation, scale2;
} Model;
typedef struct {
    Model *models[8];
} ModelList;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[20];
    short timer;
    char pad30[10];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad88[76];
    int count;
    signed char active, type;
    char pad170[2];
    short kind;
    char pad174[22];
    ModelList ml;
    char pad228[13877];
    signed char palette;
    char pad14106[114];
    float owner_scale;
    char pad14224[424];
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int effect_model_bank;
extern GamePlayer player_table[];
#define player_table ((Effect *)player_table) /* this unit's view */
extern signed char effect_rising_model_ring_nodes[];
extern void effect_rising_model_ring_tick(Effect *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern int rand(void);

void effect_rising_model_ring_spawn(signed char player_index)
{
    Effect *effect;
    Model *model;
    signed char i;
    Vec3 position;
    if ((effect = object_create_with_initializer(5, 0, 8)) == 0)
        return;
    effect->player = player_index;
    effect->update = effect_rising_model_ring_tick;
    effect->active = 1;
    effect->kind = 15;
    effect->type = 33;
    effect->count = 0;
    effect->rotation.x = effect->rotation.y = effect->rotation.z = 0;
    effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
    effect->timer = 60;
    for (i = 0; i < 8; i++) {
        model = effect->ml.models[i];
        model_bank_bind_single_part(model, 0, 33, effect_model_bank);
        matrix_extract_origin_thunk(
            &player_table[player_index].ml.models[effect_rising_model_ring_nodes[i]]->position,
            &position);
        position.x += (float)(rand() % 30) - 15.0f;
        position.y += (float)(rand() % 30) - 15.0f;
        position.z += (float)(rand() % 30) - 15.0f;
        model->motion = position;
        model->active = 1;
        model->kind = 33;
        model->scale2.x = model->scale2.y = model->scale2.z = 1.0f;
    }
}
