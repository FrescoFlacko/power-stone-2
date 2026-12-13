/* @unit 0c12e04c-0c12e10c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    char pad0[0x3715];
    signed char mode;
} OwnerActor;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    OwnerActor *owner;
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

/* Spinning flash on its owner while the owner stays in mode 26: brighten to white, then shrink away. */
void effect_owner_spin_flash_tick(Obj *e)
{
    Model *m = e->models[0];
    if (e->owner->mode != 26) {
        e->phase = -1;
    }
    switch (e->phase) {
    case 0:
        m->red = e->frame / 5.0f;
        if (!(1.0f > m->red)) {
            m->red = 1.0f;
        }
        m->green = m->blue = m->red;
        e->frame++;
        m->rotation.x += 4096;
        m->rotation.y += 4096;
        m->rotation.z += 4096;
        if (m->scale.x > 0.0f) {
            m->scale.x -= 1.0f / 30.0f;
            m->scale.y -= 1.0f / 30.0f;
            m->scale.z -= 1.0f / 30.0f;
        } else {
            m->scale.x = m->scale.y = m->scale.z = 0.0f;
            e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
