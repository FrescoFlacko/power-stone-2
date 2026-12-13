/* @unit 0c123cfc-0c123f20 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Pulse and scale a six-part effect until its timer or owner action ends it. */
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id, kind;
    char pad3[13];
    Object *owner;
    signed char mode;
    char pad15[7];
    short timer, count;
    char pad20[0x38 - 0x20];
    unsigned int heading;
    char pad3c[4];
    Vec3 scale;
    char pad4c[0xc4 - 0x4c];
    Model *parts[6];
    char paddc[0x3715 - 0xdc];
    signed char state;
};
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(Object *);

void effect_owner_pulse_envelope_tick(Object *e)
{
    float t, x, y;
    float base;
    int growth_limit;
    /* Dispatch-scoped initialization preserves the original shared constants. */
    switch (growth_limit = 30, base = 0.8f, e->mode) {
    case 0: {
        e->timer += 55;
        t = (math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f;
        e->scale.x = e->scale.z = t * 0.2f + base;
        e->scale.y = t * base + base;
        e->heading = (unsigned short)(e->heading + 17185);
        if (e->owner->state != 26)
            e->mode = 5;
        break;
    }
    case 1: {
        unsigned grow;
        unsigned shrink;
        for (shrink = 0, grow = 0; grow < 6 * sizeof(Model *);
             shrink = shrink + sizeof(Model *), grow = grow + sizeof(Model *)) {
            if (e->timer < growth_limit)
                (*(Model **)((char *)&e->parts + grow))->scale.y += 1.0f / 30.0f;
            else if (e->timer > 100)
                (*(Model **)((char *)&e->parts + shrink))->scale.y -= 0.05f;
        }
        if (e->timer++ > 120 || e->owner->state != 26)
            e->mode = 5;
        break;
    }
    case 2: {
        e->timer += 55;
        t = (math_sin_angle16((int)((float)e->timer * 65536.0f / 360.0f)) + 1.0f) / 2.0f;
        x = t * 0.2f, y = t * base;
        if (e->count > growth_limit) {
            e->scale.x = e->scale.z = x + 1.0f;
            y += 1.0f;
        } else {
            y += base;
            e->scale.x = e->scale.z = x + 0.5f;
        }
        e->scale.y = y;
        e->heading = (unsigned short)(e->heading + 17185);
        if (--e->count == 0 || e->owner->state != 5)
            e->mode = 5;
        break;
    }
    case 3:
        e->scale.x += 0.1f;
        e->scale.z += 0.1f;
        e->scale.y += 0.1f;
        if (--e->timer <= 0 || e->owner->state != 26)
            e->mode = 5;
        break;
    case 5:
        object_destroy_and_unlink(e);
        break;
    }
}
