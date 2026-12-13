/* @unit 0c14a104-0c14a1bc @fill EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    signed char kind, player;
    char pad2[2];
    void (*callback)(struct Object *);
    char pad8[20];
    short timer, timer2;
    char pad32[8];
    Vec3 position;
    Int3 rotation;
    char pad64[104];
    signed char active, flags;
    char pad170[2];
    short flags2;
    char pad174[22];
    Model *model;
} Object;

extern int effect_model_bank;
Object *object_create_with_initializer(int, int, int);
void effect_scale_burst_fade_tick(Object *);
int model_bank_bind_single_part(Model *, int, int, int);

int effect_spawn_four_rotated_models(int a4, int a5)
{
    int i;
    Object *e;

    for (i = 0; i < 4; i++) {
        if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
            e->player = a4;
            e->callback = effect_scale_burst_fade_tick;
            e->flags2 = 31;
            e->flags = 1;
            e->position = *(Vec3 *)a5;
            e->rotation.x = -16384;
            e->rotation.z = 0;
            e->rotation.y = 0;
            model_bank_bind_single_part(e->model, 0, 11, effect_model_bank);
            e->model->active = 1;
            e->model->flags |= 0x1400;
            e->timer = i * 10;
        }
    }
}
