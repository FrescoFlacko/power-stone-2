/* @unit 0c12d3e4-0c12d4cc @fill 00 */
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

/* Spinning ring that widens and fades with its timer; phase 1 spins and widens twice as fast. */
void effect_spinning_ring_fade_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        switch (e->subphase) {
        case 0:
            e->rotation.y += 512;
            e->scale.x += 0.01f;
            e->scale.z += 0.01f;
            if (!((e->models[0]->blue = e->timer / 60.0f) > 0.0f)) {
                e->phase = 10;
            }
            e->timer--;
            e->models[0]->red = e->models[0]->green = e->models[0]->blue;
            break;
        }
        break;
    case 1:
        switch (e->subphase) {
        case 0:
            e->rotation.y += 1024;
            e->scale.x += 0.02f;
            e->scale.z += 0.02f;
            if (!((e->models[0]->blue = e->timer / 60.0f) > 0.0f)) {
                e->phase = 10;
            }
            e->timer--;
            e->models[0]->red = e->models[0]->green = e->models[0]->blue;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
