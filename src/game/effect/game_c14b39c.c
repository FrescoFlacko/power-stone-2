/* @unit 0c14b39c-0c14b4b4 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    char pad0[20];
    signed char state, phase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[24];
    Vec3 velocity;
    char pad88[108];
    Model *model, *model2;
} Object;
float math_sin_angle16(int);
float math_cos_angle16(int);
void vector3_add_in_place(Vec3 *, Vec3 *);
void object_destroy_and_unlink(Object *);
void effect_tick_scatter_particle_wobble(Object *e)
{
    switch (e->state) {
    case 0:
        ++e->state;
        e->phase = 0;
        e->timer = 20;
    case 1:
        e->model->scale.x =
            -(math_sin_angle16((int)e->timer << 13) * 0.19499999284744263f) + 0.805f;
        e->model->scale.y = 1.225f + 0.225f * math_sin_angle16((int)e->timer << 13);
        e->model2->scale.x = 1.225f + 0.225f * math_cos_angle16((int)e->timer << 13);
        e->model2->scale.y =
            -(math_cos_angle16((int)e->timer << 13) * 0.19499999284744263f) + 0.805f;
        vector3_add_in_place(&e->position, &e->velocity);
        if (--e->timer <= 0)
            object_destroy_and_unlink(e);
        break;
    }
}
