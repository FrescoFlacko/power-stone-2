/* @unit 0c152140-0c1524d4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Effect objects: state bytes, frame counters, and model animation data. */

extern char *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(char *);
extern int model_bank_bind_single_part(char *, int, int, int);

void effect_random_scale_models_tick(char *);

typedef ModelPart PairedPart;

typedef struct PairEffect PairEffect;
extern void effect_paired_model_fade_tick(PairEffect *);
struct PairEffect {
    signed char active, player, type, pad3;
    void (*update)(PairEffect *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[116];
    signed char visible, priority;
    short pad170, flags;
    char pad174[22];
    PairedPart *parts[4];
};
extern int effect_model_bank;

void effect_paired_model_spawn(PairEffect *parent, int type)
{
    PairEffect *effect;
    const int enabled = 1;
    const int disabled = 0;
    /* SHC preserves this variant test before the common allocation. */
    if ((signed char)type) {
    }
    if ((effect = (PairEffect *)object_create_with_initializer(5, 0, 4)) == 0)
        return;
    effect->player = -1;
    effect->update = effect_paired_model_fade_tick;
    effect->visible = enabled;
    effect->flags = enabled;
    effect->priority = 33;
    effect->timer = disabled;
    effect->type = ((signed char)type);
    effect->phase = disabled;
    effect->position = parent->position;
    {
        PairedPart *model = effect->parts[0];
        model_bank_bind_single_part((char *)model, disabled, 36, effect_model_bank);
        model->active = enabled;
        model->flags = 561;
        model->red = 1.0f;
        model->green = 1.0f;
        model->blue = 1.0f;
    }
    {
        PairedPart *model = effect->parts[1];
        model_bank_bind_single_part((char *)model, disabled, 36, effect_model_bank);
        model->active = disabled;
        model->flags = 561;
        model->red = 1.0f;
        model->green = 1.0f;
        model->blue = 1.0f;
    }
    if ((signed char)type)
        return;
    {
        PairedPart *model = effect->parts[2];
        model_bank_bind_single_part((char *)model, enabled, 36, effect_model_bank);
        model->active = enabled;
        model->flags = 532;
        model->red = 1.0f;
        model->green = 1.0f;
        model->blue = 1.0f;
    }
    {
        PairedPart *model = effect->parts[3];
        model_bank_bind_single_part((char *)model, enabled, 36, effect_model_bank);
        model->active = disabled;
        model->flags = 532;
        model->red = 1.0f;
        model->green = 1.0f;
        model->blue = 1.0f;
    }
}


#define FADE_MODEL(p)             \
    do {                          \
        (p)->red -= 0.1f;         \
        (p)->green -= 0.1f;       \
        (p)->blue -= 0.1f;        \
        if (!((p)->red > 0.0f))   \
            (p)->red = 0.0f;      \
        if (!((p)->green > 0.0f)) \
            (p)->green = 0.0f;    \
        if (!((p)->blue > 0.0f))  \
            (p)->blue = 0.0f;     \
    } while (0)

void effect_paired_model_fade_tick(PairEffect *effect)
{
    int i;
    int count;
    if (effect->type != 0)
        count = 2;
    else
        count = 4;
    switch (effect->phase) {
    case 0:
        i = 0;
        if (count > 0) {
            do {
                PairedPart *model = effect->parts[i];
                switch (i) {
                case 0:
                    model->scale.x += 2.0f;
                    model->scale.y += 2.0f;
                    if (effect->timer > 10) {
                        FADE_MODEL(model);
                    }
                    if (effect->timer > 20)
                        model->active = 0;
                    break;
                case 1:
                    if (effect->timer > 10) {
                        model->active = 1;
                        model->scale.x += 2.0f;
                        model->scale.y += 2.0f;
                        if (effect->timer > 20) {
                            FADE_MODEL(model);
                        }
                    }
                    break;
                case 2:
                    model->rotation.y -= 3641;
                    model->scale.x += 0.2f;
                    model->scale.y -= 0.05f;
                    model->scale.z += 0.2f;
                    if (effect->timer > 10) {
                        FADE_MODEL(model);
                    }
                    if (!(model->scale.y > 0.0f))
                        model->active = 0;
                    break;
                case 3:
                    if (effect->timer > 10) {
                        model->active = 1;
                        model->rotation.y -= 3641;
                        model->scale.x += 0.2f;
                        model->scale.y -= 0.05f;
                        model->scale.z += 0.2f;
                        if (effect->timer > 20) {
                            FADE_MODEL(model);
                        }
                        if (!(model->scale.y > 0.0f))
                            model->active = 0;
                    }
                    break;
                }
            } while (++i < count);
        }
        if (++effect->timer >= 30)
            ++effect->phase;
        break;
    default:
        object_destroy_and_unlink((char *)effect);
        return;
    }
}
