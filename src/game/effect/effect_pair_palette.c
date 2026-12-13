/* @unit 0c15d194-0c15d31c @fill 00 -extra=a=400 */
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
    Model *models[8];
    char pad228[13877];
    signed char palette;
    char pad14106[114];
    float owner_scale;
    char pad14224[424];
} Effect;
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int effect_model_bank, aux_model_bank;
extern GamePlayer player_table[];
#define player_table ((Effect *)player_table) /* this unit's view */
extern struct ModelSelection {
    int model;
} effect_pair_palette_models[];
extern Vec3 effect_pair_palette_vectors[];
extern int model_bank_get_part_count(int, int);
extern void effect_pair_follow_jitter_tick(Effect *);
void effect_pair_spawn_with_palette(Effect *owner, int kind)
{
    register Effect *e;
    Model *p;
    register Model *palette_model;
    struct ModelSelection *selection;
    {
        int status =
            model_bank_get_part_count(effect_pair_palette_models[kind].model, aux_model_bank);
        if (status < 0)
            return;
    }
    if ((e = object_create_with_initializer(5, 0, 2)) == 0)
        return;
    e->player = owner->player;
    e->subtype = kind;
    e->update = effect_pair_follow_jitter_tick;
    e->active = 1;
    e->kind = 15;
    e->type = 33;
    e->position = owner->position;
    e->scale.x = e->scale.y = e->scale.z = owner->owner_scale;
    e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
    e->timer = 0;
    p = e->models[0];
    model_bank_bind_single_part(p, 1, (selection = &effect_pair_palette_models[kind])->model,
                                aux_model_bank);
    p->active = 1;
    p->kind = 15;
    p->scale2.x = p->scale2.y = p->scale2.z = 1.0f;
    palette_model = e->models[1];
    model_bank_bind_single_part(palette_model, 2, selection->model, aux_model_bank);
    palette_model->active = 1;
    palette_model->kind = 527;
    palette_model->scale2.x = palette_model->scale2.y = palette_model->scale2.z = 1.0f;
    {
        const Vec3 *palette_vectors = effect_pair_palette_vectors;
        register Effect *players = player_table;
        palette_model->scale.x =
            palette_vectors[((Effect *)((char *)players + (short)e->player * (short)sizeof(Effect)))
                                ->palette]
                .x;
        palette_model->scale.y =
            palette_vectors[((Effect *)((char *)players + (short)e->player * (short)sizeof(Effect)))
                                ->palette]
                .y;
        palette_model->scale.z =
            palette_vectors[((Effect *)((char *)players + (short)e->player * (short)sizeof(Effect)))
                                ->palette]
                .z;
    }
}
