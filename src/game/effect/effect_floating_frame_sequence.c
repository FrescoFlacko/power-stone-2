/* @unit 0c0db6a0-0c0db880 @fill 00 -extra=a=400 */
#include "ps2_stage_props.h"
#include "ps2_math.h"
#include "ps2_actor.h"
/* Spawn a resource object that floats above its owner and steps a shared eight-frame sequence. */
typedef struct Model {
    char pad[8];
    int handle;
} Model;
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
extern GamePlayer player_table[];
extern int stage_backdrop_uv_timers[];
extern int stage_backdrop_uv_frames[];
extern UvScrollStep effect_floating_sequence_uv_shifts[];
extern int common_model_bank;
extern signed char stage_area;
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
extern void mesh_shift_uv_with_wrap(int, UvScrollStep *);
void effect_floating_sequence_tick(Object *e);

void effect_spawn_floating_sequence(Object *owner, int variant)
{
    Object *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(148, common_model_bank))) != 0) {
        e->player = -1;
        e->update = effect_floating_sequence_tick;
        e->owner = owner;
        e->variant = variant;
        model_bank_bind_object_parts(e, 148, common_model_bank);
        e->flags = 63;
        e->mode = 33;
        e->pitch = e->spin = e->heading = 0;
        e->scale.x = e->scale.z = e->scale.y = 1.0f;
    }
}

void effect_floating_sequence_tick(Object *e)
{
    Model *m;
    if (stage_area != 2) {
        object_destroy_and_unlink(e);
        return;
    }
    e->position = player_table[e->owner->player].position;
    e->position.y += 100.0f;
    switch (e->phase) {
    case 0:
        e->active = 1;
        e->timer = 2;
        e->step = 0;
        e->phase++;
        break;
    case 1:
        m = e->model;
        if (--stage_backdrop_uv_timers[2] == 0) {
            stage_backdrop_uv_timers[2] = 4;
            switch (stage_backdrop_uv_frames[2]) {
            case 0:
                stage_backdrop_uv_frames[2] = 1;
                mesh_shift_uv_with_wrap(m->handle, &effect_floating_sequence_uv_shifts[0]);
                break;
            case 1:
                stage_backdrop_uv_frames[2] = 2;
                mesh_shift_uv_with_wrap(m->handle, &effect_floating_sequence_uv_shifts[1]);
                break;
            case 2:
                stage_backdrop_uv_frames[2] = 3;
                mesh_shift_uv_with_wrap(m->handle, &effect_floating_sequence_uv_shifts[2]);
                break;
            case 3:
                stage_backdrop_uv_frames[2] = 4;
                mesh_shift_uv_with_wrap(m->handle, &effect_floating_sequence_uv_shifts[3]);
                break;
            case 4:
                stage_backdrop_uv_frames[2] = 5;
                mesh_shift_uv_with_wrap(m->handle, &effect_floating_sequence_uv_shifts[4]);
                break;
            case 5:
                stage_backdrop_uv_frames[2] = 6;
                mesh_shift_uv_with_wrap(m->handle, &effect_floating_sequence_uv_shifts[5]);
                break;
            case 6:
                stage_backdrop_uv_frames[2] = 7;
                mesh_shift_uv_with_wrap(m->handle, &effect_floating_sequence_uv_shifts[6]);
                break;
            case 7:
                stage_backdrop_uv_frames[2] = 0;
                mesh_shift_uv_with_wrap(m->handle, &effect_floating_sequence_uv_shifts[7]);
                e->phase++;
                return;
            }
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
