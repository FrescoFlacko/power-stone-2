/* @unit 0c14de18-0c14e040 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;

typedef struct {
    signed char active, id;
    char pad2[166];
    signed char enabled, kind;
    char pad170[2];
    unsigned short flags;
    char pad174[2];
    float alpha;
    char pad180[14100 - 180];
    signed char exists, action;
    char pad14102[6];
    signed char extra;
    char pad14109[14565 - 14109];
    signed char linked;
} Owner;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Owner *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
void effect_owner_linked_swing_tick(Obj *e)
{
    Owner *owner = e->owner;
    Model *m;
    unsigned angle, threshold;
    if (!owner->exists || !owner->extra) {
        object_destroy_and_unlink(e);
        return;
    }
    e->owner->linked = 1;
    if (e->owner->flags & 1024) {
        e->flags |= 1024;
        e->alpha = e->owner->alpha * .8999999761581421f;
    } else {
        e->flags &= 0xfbff;
        e->alpha = .8999999761581421f;
    }
    e->enabled = e->owner->enabled;
    if (e->owner->action == 5 || e->owner->action == 1)
        e->timer = e->timer + 2184;
    else if (e->owner->action == 26)
        e->timer = e->timer + 3094;
    else
        e->timer = e->timer + 728;
    angle = (unsigned short)e->timer;
    e->frame = 16384;
    threshold = (unsigned short)e->frame;

    if (angle < threshold) {
        m = e->models[1];
        m->rotation.y = (int)(math_sin_angle16(angle * 2) * 786432.0f / 360.0f);
        m = e->models[4];
        m->rotation.y = -(int)(math_sin_angle16(angle * 2) * 786432.0f / 360.0f);
    } else {
        m = e->models[1];
        m->rotation.y = (int)(math_sin_angle16((int)((float)(angle - threshold) / 1.5f) + 32768) *
                              2949120.0f / 360.0f);
        m = e->models[4];
        m->rotation.y = -(int)(math_sin_angle16((int)((float)(angle - threshold) / 1.5f) + 32768) *
                               2949120.0f / 360.0f);
    }
    e->frame = -32768;
    threshold = (unsigned short)e->frame;
    if (angle < threshold) {
        m = e->models[2];
        m->rotation.y = (int)(math_sin_angle16(angle) * 1638400.0f / 360.0f);
        m = e->models[5];
        m->rotation.y = -(int)(math_sin_angle16(angle) * 1638400.0f / 360.0f);
    } else {
        m = e->models[2];
        m->rotation.y = (int)(math_sin_angle16(angle) * 3276800.0f / 360.0f);
        m = e->models[5];
        m->rotation.y = -(int)(math_sin_angle16(angle) * 3276800.0f / 360.0f);
    }
}
