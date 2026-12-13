/* @unit 0c0de728-0c0de874 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    char pad0[24];
    Vec3 scale;
    char pad24[96];
    Vec3 angle;
} Part;
typedef struct Effect {
    char pad0[20];
    signed char state, phase;
    char pad16[6];
    short timer, frame;
    char pad20[8];
    Vec3 position;
    char pad34[24];
    Vec3 velocity, acceleration;
    char pad64[68];
    signed char visible;
    char pada9[27];
    Part *part;
} Effect;

extern int effect_model_bank;
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void vector3_add(Vec3 *, const Vec3 *, const Vec3 *);
extern void object_destroy_and_unlink(Effect *);

void effect_debris_spin_and_pulse(Effect *effect)
{
    Part *part = effect->part;
    switch (effect->state) {
    case 0:
        effect->state++;
        effect->visible = 1;
        effect->timer = 0;
        effect->frame = 0;
    case 1:
        if (!(effect->timer & 3)) {
            effect->frame++;
            if (effect->frame > 7)
                effect->frame = 7;
            model_bank_bind_single_part(part, effect->frame, 9, effect_model_bank);
        }
        {
            float step = 0.14f;
            part->angle.x += step;
        }
        part->angle.y = part->angle.z = part->angle.x;
        switch (effect->phase) {
        case 0: {
            float step = 0.08f;
            part->scale.x += step;
            part->scale.y = part->scale.z = part->scale.x;
        }
            if (++effect->timer >= 10) {
                effect->phase++;
                effect->timer = 0;
            }
            break;
        case 1:
            if (++effect->timer >= 10) {
                effect->phase++;
                effect->timer = 0;
            }
            break;
        default: {
            float step = 0.05f;
            part->scale.x -= step;
            part->scale.y = part->scale.z = part->scale.x;
        }
            if (++effect->timer >= 10) {
                effect->state++;
                effect->timer = 0;
            }
            break;
        }
        vector3_add(&effect->velocity, &effect->velocity, &effect->acceleration);
        vector3_add(&effect->position, &effect->position, &effect->velocity);
        break;
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}
