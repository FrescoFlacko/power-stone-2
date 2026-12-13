/* @unit 0c163514-0c163670 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    char pad0[24];
    Vec3 scale;
    char pad36[96];
    float angle;
    Vec3 scale2;
} Model;
typedef struct Effect {
    char pad0[20];
    signed char state, phase;
    char pad22[6];
    short timer, frame;
    char pad32[8];
    Vec3 position;
    char pad52[12];
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    signed char active;
    char pad169[27];
    Model *model;
} Effect;
extern int effect_model_bank;
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Effect *);
void effect_tick_growing_pulse(Effect *p)
{
    Model *m = p->model;
    switch (p->state) {
    case 0:
        ++p->state;
        p->active = 1;
        p->frame = 0;
    case 1:
        if (!(p->timer & 3)) {
            ++p->frame;
            if (p->frame > 7)
                p->frame = 7;
            model_bank_bind_single_part(m, p->frame, 9, effect_model_bank);
        }
        p->scale.y = p->scale.z = (p->scale.x += 0.02f);
        {
            float spin = 0.09f;
            m->angle += spin;
        }
        m->scale2.x = m->scale2.y = p->scale.x;
        switch (p->phase) {
        case 0: {
            float delta = 0.08f;
            m->scale.x += delta;
            m->scale.y = m->scale.z = m->scale.x;
        }
            if (++p->timer >= 10) {
                ++p->phase;
                p->timer = 0;
            }
            break;
        case 1:
            if (++p->timer >= 10) {
                ++p->phase;
                p->timer = 0;
            }
            break;
        default: {
            float delta = 0.05f;
            m->scale.x -= delta;
            m->scale.y = m->scale.z = m->scale.x;
        }
            if (++p->timer >= 10) {
                ++p->state;
                p->timer = 0;
            }
            break;
        }
        vector3_add(&p->velocity, &p->velocity, &p->acceleration);
        vector3_add(&p->position, &p->position, &p->velocity);
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
