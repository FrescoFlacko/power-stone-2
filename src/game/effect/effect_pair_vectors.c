/* @unit 0c15d31c-0c15d494 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    unsigned char pad1[5];
    short kind;
    unsigned char pad8[100];
    Vec3 motion, position;
} Model;
typedef struct Effect Effect;
struct Effect {
    unsigned char pad0;
    signed char player, subtype, pad3;
    void (*update)(Effect *);
    unsigned char pad8[12];
    signed char state;
    unsigned char pad21[7];
    short timer, frame;
    unsigned char pad32[8];
    Vec3 position;
    unsigned char pad52[12];
    Vec3 scale;
    unsigned char pad76[92];
    signed char active;
    signed char type;
    unsigned char pad170[2];
    short kind;
    unsigned char pad174[22];
    Model *models[2];
};
extern Effect *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern int effect_model_bank;
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern int effect_paired_flash_model_ids[2];
extern Vec3 effect_paired_flash_motions[2];
void effect_pair_flash_tick(Effect *p)
{
    switch (p->state) {
    case 0:
        ++p->state;
        p->active = 1;
        p->frame = 5;
    case 1:
        if (p->timer >= 0 && --p->timer <= 0)
            ++p->state;
        if (--p->frame <= 0) {
            p->frame = 5;
            p->models[1]->active ^= 1;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
void effect_pair_vectors_spawn(signed char kind, Vec3 *position, Vec3 *a, Vec3 *b, int timer)
{
    Effect *effect;
    int i;
    if ((effect = object_create_with_initializer(5, 0, 2)) != 0) {
        effect->player = -1;
        effect->update = effect_pair_flash_tick;
        effect->kind = 15;
        effect->type = 33;
        effect->position = *position;
        effect->subtype = kind;
        for (i = 0; i < 2; i++) {
            model_bank_bind_part_origin(effect->models[i], i,
                                        effect_paired_flash_model_ids[effect->subtype],
                                        effect_model_bank);
            effect->models[i]->active = 1;
            effect->models[i]->kind = 15;
            effect->models[i]->motion = effect_paired_flash_motions[i];
        }
        effect->models[0]->position = *a;
        effect->models[1]->position = *b;
        effect->timer = timer;
    }
}
