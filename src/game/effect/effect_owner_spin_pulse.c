/* @unit 0c124c04-0c124f0c @fill EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Rgba Color;
typedef ModelPartMotion Model;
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
    Obj *owner;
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


extern int player_effect_model_banks[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern float math_sin_angle16(int);
void effect_owner_spin_pulse_tick(Obj *e)
{
    Obj *owner = e->owner;
    Model *m;
    if (*((signed char *)owner + 14101) != 26 ||
        *(unsigned short *)((char *)owner + 14360) != 275) {
        if (e->phase < 3)
            e->phase = 3;
    }
    ++e->frame;
    switch (e->phase) {
    case 0:
        e->rotation = owner->rotation;
        e->position = owner->position;
        m = e->models[0];
        m->rotation.z += 2730;
        m->scale.z =
            1.0f + .3f * math_sin_angle16((int)((float)(e->frame * 5) * 65536.0f / 360.0f));
        m = e->models[1];
        m->rotation.z += -2730;
        m->scale.z =
            1.0f + .3f * math_sin_angle16((int)((float)(e->frame * 5 + 30) * 65536.0f / 360.0f));
        m = e->models[2];
        m->rotation.z += 3640;
        if (m->scale.z < 1.5f)
            m->scale.z *= 1.03f;
        break;
    case 3:
        e->flags |= 512;
        e->blue = 1;
        e->green = 1;
        e->red = 1;
        e->timer = 8;
        ++e->phase;
    case 4:
        e->red *= .8f;
        e->green = e->blue = e->red;
        if (--e->timer <= 0)
            object_destroy_and_unlink(e);
        break;
    }
}
void effect_owner_spin_pulse_spawn(Obj *owner, signed char kind)
{
    Obj *e;
    Model *m;
    int i;
    switch (kind) {
    case 0:
        if ((e = object_create_with_initializer(5, 0, 3)) == 0)
            return;
        e->id = owner->id;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->head.callback = effect_owner_spin_pulse_tick;
        e->owner = owner;
        e->phase = kind;
        m = e->models[0];
        model_bank_bind_single_part(m, 0, 9, player_effect_model_banks[owner->id]);
        m = e->models[1];
        model_bank_bind_single_part(m, 1, 9, player_effect_model_banks[owner->id]);
        m = e->models[2];
        model_bank_bind_single_part(m, 2, 9, player_effect_model_banks[owner->id]);
        e->rotation = owner->rotation;
        e->position = owner->position;
        e->scale.z = 1;
        e->scale.y = 1;
        e->scale.x = 1;
        e->timer = 0;
        for (i = 0; i < 3; ++i) {
            e->models[i]->active = 1;
            e->models[i]->flags = 31;
            switch (i) {
            case 0:
            case 1:
                m = e->models[i];
                m->scale.z = 1;
                m->scale.y = 1;
                m->scale.x = 1;
                break;
            case 2:
                m = e->models[i];
                m->scale.z = .8f;
                m->scale.y = .8f;
                m->scale.x = .8f;
                break;
            }
        }
        break;
    }
}
