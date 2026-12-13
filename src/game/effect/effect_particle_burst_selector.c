/* @unit 0c14f04c-0c14f2ec @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern float effect_particle_burst_scales[];
#define W(p, o) (*(int *)((p) + (o)))

extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_single_part(int, int, int, int);
extern void object_destroy_and_unlink(int);

extern void effect_spawn_tilted_burst(signed char, Vec3 *, Vec3 *, int);
extern void effect_spawn_scaled_tilted_burst(signed char, Vec3 *, Vec3 *, int, float);
extern int rand(void);
extern int effect_model_bank;

typedef struct BurstEffect BurstEffect;
extern BurstEffect *object_create_with_initializer(int, int, int);
typedef struct {
    signed char enabled;
} EffectModel;
struct BurstEffect {
    signed char kind, player, variant;
    char padding3;
    void (*callback)(BurstEffect *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short frame, limit;
    char reserved32[8];
    Vec3 position, rotation;
    float scale_x, scale_y, scale_z;
    char reserved76[92];
    signed char visible;
    unsigned char priority;
    char reserved170[2];
    short flags;
    char reserved174[22];
    EffectModel *model;
};

void effect_particle_burst_tick(BurstEffect *effect)
{
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->visible = 1;
        effect->model->enabled = 1;
        effect->frame = 0;
        effect->limit = model_bank_get_part_count(3, effect_model_bank);
    case 1:
        model_bank_bind_single_part((int)effect->model, effect->frame, 3, effect_model_bank);
        ++effect->frame;
        if (effect->frame >= effect->limit)
            ++effect->phase;
        break;
    default:
        object_destroy_and_unlink((int)effect);
        break;
    }
}

void effect_particle_burst_spawn(int kind, Vec3 *position)
{
    BurstEffect *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part((int)effect->model, 0, 3, effect_model_bank);
        effect->player = -1;
        effect->callback = effect_particle_burst_tick;
        effect->variant = kind;
        effect->flags = 56;
        effect->priority = 33;
        effect->position = *position;
        W((int)effect, 60) = (rand() % 64) * 1024;
        effect->scale_x = effect->scale_y = effect->scale_z = (effect_particle_burst_scales)[kind];
    }
}

void effect_particle_burst_at_actor(BurstEffect *effect, int kind)
{
    int type = (signed char)kind;
    if (type >= 14)
        return;
    {
        switch (type) {
        case 0:
        case 5:
        case 6:
            effect_particle_burst_spawn(0, &effect->position);
            break;
        case 1:
        case 7:
            effect_particle_burst_spawn(1, &effect->position);
            break;
        case 2:
        case 8:
            effect_particle_burst_spawn(2, &effect->position);
            break;
        case 3:
        case 4:
            effect_particle_burst_spawn(3, &effect->position);
            effect_particle_burst_spawn(3, &effect->position);
            break;
        case 9:
            effect_spawn_tilted_burst(effect->player, &effect->position, &effect->rotation, 0);
            break;
        case 10:
            effect_spawn_tilted_burst(effect->player, &effect->position, &effect->rotation, 1);
            break;
        case 11:
            effect_spawn_tilted_burst(effect->player, &effect->position, &effect->rotation, 2);
            break;
        case 12:
            effect_spawn_scaled_tilted_burst(effect->player, &effect->position, &effect->rotation,
                                             2, 1.0f + 1.0f);
            return;
        case 13:
            effect_spawn_tilted_burst(effect->player, &effect->position, &effect->rotation, 3);
            break;
        }
    }
}

void effect_particle_burst_at_transform(register Vec3 *position, Vec3 *rotation, signed char actor,
                                        int kind)
{
    int type = (signed char)kind;
    if (type >= 14)
        return;
    {
        switch (type) {
        case 0:
        case 5:
        case 6:
            effect_particle_burst_spawn(0, position);
            break;
        case 1:
        case 7:
            effect_particle_burst_spawn(1, position);
            break;
        case 2:
        case 8:
            effect_particle_burst_spawn(2, position);
            break;
        case 3:
        case 4:
            effect_particle_burst_spawn(3, position);
            break;
        case 9:
            effect_spawn_tilted_burst(actor, position, rotation, 0);
            break;
        case 10:
            effect_spawn_tilted_burst(actor, position, rotation, 1);
            break;
        case 11:
            effect_spawn_tilted_burst(actor, position, rotation, 2);
            break;
        case 12:
            effect_spawn_scaled_tilted_burst(actor, position, rotation, 2, 1.0f + 1.0f);
            return;
        case 13:
            effect_spawn_tilted_burst(actor, position, rotation, 3);
            break;
        }
    }
}
