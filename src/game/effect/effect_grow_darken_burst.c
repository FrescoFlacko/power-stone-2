/* @unit 0c132698-0c132724 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model *models[16];
};
extern void object_destroy_and_unlink(Obj *);

/* Burst that grows its model and darkens its colour for 8 frames, then removes itself. */
void effect_grow_darken_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        if (++e->timer > 8) {
            e->phase++;
        }
        e->models[0]->scale.x += 0.2f;
        e->models[0]->scale.y += 0.2f;
        e->models[0]->scale.z += 0.2f;
        e->models[0]->red -= 0.1f;
        e->models[0]->green -= 0.1f;
        e->models[0]->blue -= 0.1f;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
