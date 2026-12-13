/* @unit 0c0dade0-0c0daf94 @fill 00 -extra=a=400 */
#include "ps2_stage_props.h"
#include "ps2_math.h"
/* Spawn an owner-positioned resource object whose update steps through eight model frames. */
typedef struct Model {
    char pad[8];
    int handle;
} Model;
extern UvScrollStep effect_owner_sequence_uv_shifts[];
typedef struct Object {
    signed char kind, player, variant;
    char pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char phase;
    char pad15[7];
    short timer, step;
    char pad20[8];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char active, mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *model;
} Object;
extern int common_model_bank;
extern signed char stage_area;
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
extern void mesh_shift_uv_with_wrap(int, UvScrollStep *);
void effect_owner_sequence_tick(Object *e);

void effect_spawn_owner_sequence(Object *owner, int variant)
{
    Object *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(149, common_model_bank))) != 0) {
        e->player = -1;
        e->update = effect_owner_sequence_tick;
        e->owner = owner;
        e->variant = variant;
        model_bank_bind_object_parts(e, 149, common_model_bank);
        e->flags = 63;
        e->mode = 33;
        e->position = owner->position;
        e->pitch = e->spin = e->heading = 0;
        e->scale.x = e->scale.z = e->scale.y = 2.0f;
    }
}

void effect_owner_sequence_tick(Object *e)
{
    Model *m;
    if (stage_area != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->active = 1;
        e->timer = 2;
        e->step = 0;
        e->phase++;
        break;
    case 1:
        m = e->model;
        if (--e->timer)
            break;
        e->timer = 4;
        switch (e->step) {
        case 0:
            e->step = 1;
            mesh_shift_uv_with_wrap(m->handle, &effect_owner_sequence_uv_shifts[0]);
            break;
        case 1:
            e->step = 2;
            mesh_shift_uv_with_wrap(m->handle, &effect_owner_sequence_uv_shifts[1]);
            break;
        case 2:
            e->step = 3;
            mesh_shift_uv_with_wrap(m->handle, &effect_owner_sequence_uv_shifts[2]);
            break;
        case 3:
            e->step = 4;
            mesh_shift_uv_with_wrap(m->handle, &effect_owner_sequence_uv_shifts[3]);
            break;
        case 4:
            e->step = 5;
            mesh_shift_uv_with_wrap(m->handle, &effect_owner_sequence_uv_shifts[4]);
            break;
        case 5:
            e->step = 6;
            mesh_shift_uv_with_wrap(m->handle, &effect_owner_sequence_uv_shifts[5]);
            break;
        case 6:
            e->step = 7;
            mesh_shift_uv_with_wrap(m->handle, &effect_owner_sequence_uv_shifts[6]);
            break;
        case 7:
            e->phase++;
            mesh_shift_uv_with_wrap(m->handle, &effect_owner_sequence_uv_shifts[7]);
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
