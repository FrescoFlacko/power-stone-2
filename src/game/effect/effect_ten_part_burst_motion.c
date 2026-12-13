/* @unit 0c1313d4-0c131556 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Ang3 Angles;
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
    Angles rotation;
    Vec3 scale;
    char pad4c[32];
    Vec3 model_position;
    Angles model_rotation;
    Vec3 model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float fade;
    char padb4[16];
    Obj *models[16];
};

extern int rand(void);
extern void object_destroy_and_unlink(Obj *);
void effect_ten_part_burst_tick(Obj *e)
{
    unsigned i;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 0;
        for (i = 0; i < 10; i++) {
            e->models[i]->model_position.x = (float)(rand() % 50) + (-25.0f);
            e->models[i]->model_position.y = (float)(rand() % 50) + (-25.0f);
            e->models[i]->model_position.z = (float)(rand() % 50) + (-25.0f);
        }
        break;
    case 1:
        e->rotation.y += (i = 0, 910);
        for (;;) {
            Obj *m = *(Obj **)((char *)&e->models[0] + i);
            m->model_position.x *= 1.100000023841858f;
            m->model_position.y -= 0.5f;
            m->model_position.z *= 1.100000023841858f;
            m->model_rotation.x += 2731;
            m->model_rotation.y += 5461;
            i += 4;
            if (i >= 40)
                break;
        }
        e->timer++;
        if (e->timer >= 30) {
            e->fade -= 0.03333333507180214f;
            if (!(e->fade > 0.0f))
                e->fade = 0.0f;
        }
        if (++e->timer >= 60)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
