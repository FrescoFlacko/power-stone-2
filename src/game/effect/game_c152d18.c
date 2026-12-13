/* @unit 0c152d18-0c152e84 @fill 00 */
#include "ps2_math.h"
typedef Vec3i Int3;
typedef struct {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[108];
    float z;
} Model;
typedef struct Object {
    signed char kind, player;
    char pad2[2];
    void (*callback)(struct Object *);
    char pad8[20];
    short timer, timer2;
    char pad32[8];
    Vec3 position;
    Int3 rotation;
    Vec3 scale;
    char pad76[92];
    signed char active, flags;
    char pad170[2];
    short flags2;
    char pad174[22];
    Model *model;
} Object;
extern Int3 effect_scattered_frame_puff_rotation;
extern Vec3 effect_scattered_frame_puff_scale;
extern int effect_model_bank;
Object *object_create_with_initializer(int, int, int);
int rand(void);
int model_bank_bind_part_origin(Model *, int, int, int);
void effect_phase_frame_step(Object *);
void effect_spawn_scattered_frame_puff(Vec3 *position)
{
    Object *e;
    Model *p;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->player = -1;
        e->callback = effect_phase_frame_step;
        e->active = 1;
        e->flags2 = 41;
        e->flags = 1;
        e->position = *position;
        e->position.x += -25.0f + 10.0f * ((float)(rand() % 5) + 1.0f);
        e->position.y += 10.0f * ((float)(rand() % 4) + 1.0f);
        e->position.z += -25.0f + 10.0f * ((float)(rand() % 5) + 1.0f);
        e->rotation = effect_scattered_frame_puff_rotation;
        e->rotation.z = (unsigned short)((rand() % 4) * 16384);
        e->scale = effect_scattered_frame_puff_scale;
        e->timer = 4;
        e->timer2 = 0;
        p = e->model;
        model_bank_bind_part_origin(p, 0, 23, effect_model_bank);
        p->active = 1;
        p->flags = 15;
        p->z = 50.0f;
    }
}
