/* @unit 0c15bebc-0c15bff8 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vec;
typedef struct {
    char pad0[36];
    short angle;
} Owner;
typedef struct {
    char pad0[24];
    Vec velocity;
    char pad24[72];
    Vec position;
    char pad78[4];
    int angle;
    char pad80[4];
    float scale_x, scale_y, scale_z;
} Model;
typedef struct {
    char pad0[16];
    Owner *owner;
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[4];
    short initial_angle;
    char pad24[160];
    Model *models[3];
} Effect;
extern int rand(void);
extern void object_destroy_and_unlink(Effect *);

void effect_spin_and_scale_tick(Effect *effect)
{
    switch (effect->phase) {
    case 0:
        if (effect->owner->angle != effect->initial_angle) {
            ++effect->phase;
        } else {
            Model *model = effect->models[0];
            model->angle += (int)((float)(rand() % 30) * 65536.0f / 360.0f);
            model->scale_x += 0.25f;
            if (model->scale_x < 1.0f) {
                /* Keep the updated scale. */
            } else {
                model->scale_x = 0.1f;
            }
            model->scale_z = model->scale_y = model->scale_x;
        }
        break;
    case 1:
        object_destroy_and_unlink(effect);
        break;
    }
}

void effect_three_model_motion_tick(Effect *effect)
{
    switch (effect->phase) {
    case 0:
        if (--effect->timer == 0) {
            ++effect->phase;
            return;
        } else {
            const int rotation = 0x1800;
            const unsigned int bound = sizeof(effect->models);
            unsigned int offset = 0;

            do {
                Model *model = *(Model **)((char *)&effect->models + offset);
                model->position.x += model->velocity.x;
                model->position.y += model->velocity.y;
                model->position.z += model->velocity.z;
                model->angle += rotation;
            } while ((offset += sizeof(Model *)) < bound);
        }
        break;
    case 1:
        object_destroy_and_unlink(effect);
        break;
    }
}
