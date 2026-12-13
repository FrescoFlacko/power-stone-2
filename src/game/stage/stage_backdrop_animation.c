/* @unit 0c0d92f8-0c0d9540 @fill 00 -extra=a=400 */
#include "ps2_stage_props.h"
/* Spawn a two-variant background object whose model cycles a sixteen-frame shared sequence. */
typedef struct Model {
    char pad[8];
    int handle;
} Model;
typedef struct Object {
    signed char kind, player, variant;
    char pad3;
    void (*update)(struct Object *);
    char pad8[12];
    signed char phase;
    char pad15[0xa8 - 0x15];
    signed char visible;
    char pada9[0xc4 - 0xa9];
    Model *model;
    char padc8[8];
    Model *model2;
} Object;
extern int common_model_bank;
extern signed char stage_area;
extern int stage_backdrop_uv_timers[];
extern int stage_backdrop_uv_frames[];
extern UvScrollStep stage_backdrop_uv_shifts[];
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void object_destroy_and_unlink(Object *);
extern void mesh_shift_uv_with_wrap(int, UvScrollStep *);
void stage_backdrop_frames_tick(Object *e);

void stage_backdrop_model_spawn(int variant, int unused, int fallback_count)
{
    Object *e;
    int count = fallback_count;
    switch (variant) {
    case 0:
        count = model_bank_get_part_count(33, common_model_bank);
        break;
    case 1:
        count = model_bank_get_part_count(34, common_model_bank);
        break;
    }
    if ((e = object_create_with_initializer(8, 0, count)) != 0) {
        e->update = stage_backdrop_frames_tick;
        e->player = -1;
        e->variant = variant;
        switch (variant) {
        case 0:
            model_bank_bind_object_parts(e, 33, common_model_bank);
            break;
        case 1:
            model_bank_bind_object_parts(e, 34, common_model_bank);
            break;
        }
    }
}

void stage_backdrop_frames_tick(Object *e)
{
    Model *m;
    if (stage_area == 2) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->visible = 0;
        e->phase++;
        break;
    case 1:
        switch (e->variant) {
        case 0:
            m = e->model2;
            break;
        case 1:
            m = e->model;
            break;
        }
        if (--stage_backdrop_uv_timers[e->variant])
            break;
        stage_backdrop_uv_timers[e->variant] = 1;
        switch (stage_backdrop_uv_frames[e->variant]) {
        case 0:
            stage_backdrop_uv_frames[e->variant] = 1;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[0]);
            break;
        case 1:
            stage_backdrop_uv_frames[e->variant] = 2;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[1]);
            break;
        case 2:
            stage_backdrop_uv_frames[e->variant] = 3;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[2]);
            break;
        case 3:
            stage_backdrop_uv_frames[e->variant] = 4;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[3]);
            break;
        case 4:
            stage_backdrop_uv_frames[e->variant] = 5;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[4]);
            break;
        case 5:
            stage_backdrop_uv_frames[e->variant] = 6;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[5]);
            break;
        case 6:
            stage_backdrop_uv_frames[e->variant] = 7;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[6]);
            break;
        case 7:
            stage_backdrop_uv_frames[e->variant] = 8;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[7]);
            break;
        case 8:
            stage_backdrop_uv_frames[e->variant] = 9;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[8]);
            break;
        case 9:
            stage_backdrop_uv_frames[e->variant] = 10;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[9]);
            break;
        case 10:
            stage_backdrop_uv_frames[e->variant] = 11;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[10]);
            break;
        case 11:
            stage_backdrop_uv_frames[e->variant] = 12;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[11]);
            break;
        case 12:
            stage_backdrop_uv_frames[e->variant] = 13;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[12]);
            break;
        case 13:
            stage_backdrop_uv_frames[e->variant] = 14;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[13]);
            break;
        case 14:
            stage_backdrop_uv_frames[e->variant] = 15;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[14]);
            break;
        case 15:
            stage_backdrop_uv_frames[e->variant] = 0;
            mesh_shift_uv_with_wrap(m->handle, &stage_backdrop_uv_shifts[15]);
            break;
        }
        break;
    }
}
