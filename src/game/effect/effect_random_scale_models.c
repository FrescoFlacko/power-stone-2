/* @unit 0c151310-0c151494 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    float step;
    signed char active, speed, pattern, period;
    char pad8[4];
} Anim;
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad24[96];
    Vec3 scale;
    char pad90[12];
    Anim anim;
} Model;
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
    Vec3 position, rotation, scale;
    char pad4c[32];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    Model *models[16];
};

extern Obj *object_create_with_initializer(int, int, int);
extern void effect_random_scale_models_tick(Obj *);
extern Vec3 effect_random_scale_models_position, effect_random_scale_models_rotation;
extern int effect_model_bank;
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int rand(void);
extern void *memset(void *, int, unsigned int);
void effect_spawn_random_scale_models(Obj *parent)
{
    Obj *e;
    signed char i;
    unsigned offset;
    if ((e = object_create_with_initializer(5, 1, 5)) == 0)
        return;
    e->id = -1;
    e->head.callback = effect_random_scale_models_tick;
    e->enabled = 1;
    e->flags = 15;
    e->kind = 1;
    e->position = effect_random_scale_models_position;
    e->rotation = effect_random_scale_models_rotation;
    i = 0;
    for (offset = 0; i < 5; i++, offset += 4) {
        Model *m = *((Model **)(((char *)e->models) + offset));
        Anim *anim = &m->anim;
        model_bank_bind_single_part(m, 0, 19, effect_model_bank);
        m->active = 1;
        m->flags = 49;
        m->scale.x = (m->scale.y = (m->scale.z = (((float)((rand() % 10) + 1)) / 10.0f) +
                                                 0.6000000238418579f));
        memset(anim, 0, 12);
        anim->step = m->scale.x / 8.0f;
        anim->active = 1;
        anim->speed = (rand() % 3) + 1;
        anim->pattern = rand() % 4;
        anim->period = (rand() % 8) + 1;
    }
    e->timer = 120;
    e->frame = 0;
    e->delay = 5;
    e->index = 0;
    e->owner = parent;
}
