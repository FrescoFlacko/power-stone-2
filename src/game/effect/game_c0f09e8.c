/* @unit 0c0f09e8-0c0f0ad8 @fill 00 */
#include "ps2_math.h"
typedef struct Model {
    char pad0[6];
    short flags;
    char pad8[16];
    Vec3 base_scale;
    char pad36[96];
    Vec3 scale;
} Model;
typedef struct Object {
    char pad0[20];
    signed char state, substate;
    char pad22[8];
    short timer;
    char pad32[8];
    Vec3 position;
    char pad52[116];
    signed char active;
    char pad169[27];
    Model *models[1];
} Object;
extern void object_destroy_and_unlink(Object *);
void effect_pillar_stretch_burst_tick(Object *p)
{
    Model *c = p->models[0];
    switch (p->state) {
    case 0:
        p->state++;
        p->active = 1;
        p->position.y = 8000.0f;
        c->flags = 543;
        c->base_scale.x = 1.0f;
        c->base_scale.y = 1.0f;
        c->base_scale.z = 1.0f;
    case 1:
        switch (p->substate) {
        case 0:
            p->substate++;
            p->timer = 20;
        case 1:
            if (--p->timer <= 0) {
                p->substate++;
                p->timer = 10;
            }
            c->scale.y += 0.5f;
            c->scale.z += 0.1f;
            c->scale.x = c->scale.z;
            break;
        case 2:
            if (--p->timer <= 0)
                p->state++;
            c->scale.y -= 1.0f;
            c->scale.z += 0.2f;
            c->scale.x = c->scale.z;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
