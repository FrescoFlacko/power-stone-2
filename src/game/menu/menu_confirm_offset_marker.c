/* @unit 0c1186d4-0c118810 @fill 00 */
#include "ps2_math.h"
typedef struct {
    char pad0[108];
    Vec3 position;
    char pad78[24];
    Vec3 initial_position;
} Model;
typedef struct Object Object;
struct Object {
    char pad0;
    signed char kind, variant;
    char pad3;
    void (*tick)(Object *);
    char pad8[12];
    signed char phase;
    char pad15[147];
    unsigned char active, alpha;
    char padaa[2];
    unsigned short flags;
    char padae[22];
    Model *model;
};
extern int common_model_bank;
extern Object *object_create_with_initializer(int, int, int);
extern void ui_object_apply_perspective_scale(Object *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void vector3_add(Vec3 *, const Vec3 *, const Vec3 *);
extern void menu_confirm_flash_tick(Object *);
extern void object_destroy_and_unlink(Object *);
extern const Vec3 menu_confirm_marker_rotations[];
#define ROTATIONS (menu_confirm_marker_rotations)

Object *menu_confirm_flash_spawn_variant(int choice)
{
    Object *o;
    if ((o = object_create_with_initializer(8, 1, 1)) != 0) {
        o->kind = -1;
        o->tick = menu_confirm_flash_tick;
        o->variant = choice;
        return o;
    }
    return 0;
}

void menu_confirm_offset_marker_tick(Object *o)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 26 words */
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->active = 1;
        o->flags = 31;
        o->alpha = 33;
        ui_object_apply_perspective_scale(o);
        model_bank_bind_single_part(o->model, 11, 13, common_model_bank);
        o->model->initial_position = o->model->position;
        /* fall through */
    case 1: {
        Model *model = o->model;
        const Vec3 *rotations = ROTATIONS;
        vector3_add(&model->position, &model->initial_position,
                    o->variant == 1 ? rotations + 1 : rotations);
        break;
    }
    case 80:
        object_destroy_and_unlink(o);
        break;
    case 99:
        o->phase = 80;
        break;
    }
}

Object *menu_confirm_offset_marker_spawn(void)
{
    Object *o;
    if ((o = object_create_with_initializer(8, 1, 1)) != 0) {
        o->kind = -1;
        o->tick = menu_confirm_offset_marker_tick;
        return o;
    }
    return 0;
}
