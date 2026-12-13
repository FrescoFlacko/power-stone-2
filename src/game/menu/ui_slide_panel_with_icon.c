/* @unit 0c108028-0c1082b8 @fill 00 */
#include "ps2_math.h"
typedef struct {
    char pad0[108];
    Vec3 position;
    char pad120[24];
    float speed;
} Model;
typedef struct Object Object;
struct Object {
    signed char type, owner;
    char pad2[2];
    void (*tick)(Object *);
    char pad8[8];
    Object *linked;
    signed char phase;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    int angle[3];
    Vec3 scale, projected;
    char pad88[80];
    signed char visible, layer;
    char pad170[2];
    short priority;
    char pad174[22];
    Model *model;
};

extern void object_destroy_and_unlink(Object *);
extern void item_preview_model_configure(Object *, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern Object *object_create_with_initializer(int, int, int);
extern void ui_object_apply_perspective_scale(Object *);
extern int common_model_bank, item_list_cursor, item_list_ids[];

void ui_slide_panel_icon_tick(Object *object)
{
    float divisor, scale;
    Vec3 unused_frame
        [3]; /* @unused-frame 36 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 20 words */

    object->angle[1] += 256;
    switch (object->phase) {
    case 0:
        object->position = object->projected;
        divisor = object->position.z + 5.0f;
        divisor = 640.0f / divisor;
        scale = 1.0f / divisor;
        object->scale.x = scale;
        object->scale.y = scale;
        object->scale.z = scale;
        item_preview_model_configure(object, item_list_ids[item_list_cursor]);
        object->position.x = object->position.x / divisor;
        object->position.y = object->position.y / divisor;
        object->position.z = -object->position.z + -5.0f;
        if (object->linked->phase == 80)
            object->phase = 99;
        break;
    case 99:
        object_destroy_and_unlink(object);
        break;
    }
}

void ui_slide_panel_tick(Object *object)
{
    Object *linked;
    Model *model;

    switch (object->phase) {
    case 0:
        object->phase++;
        object->visible = 1;
        object->priority = 31;
        object->layer = 33;
        model_bank_bind_single_part(object->model, 4, 13, common_model_bank);
        object->position.z += 200.0f;
        ui_object_apply_perspective_scale(object);
        if ((linked = object_create_with_initializer(8, 0, 20)) != 0) {
            linked->owner = -1;
            linked->tick = ui_slide_panel_icon_tick;
            linked->projected = object->model->position;
            linked->linked = object;
            object->linked = linked;
        }
        model = object->model;
        model->position.x += 300.0f;
        model->speed = -18.75f;
        /* fall through */
    case 1:
        model = object->model;
        model->position.x += model->speed;
        object->linked->projected = model->position;
        if (++object->timer >= 16) {
            object->phase++;
            object->timer = 0;
        }
        break;
    case 2:
        break;
    case 10:
        object->phase++;
        model = object->model;
        model->speed = 18.75f;
        /* fall through */
    case 11:
        model = object->model;
        model->position.x += model->speed;
        object->linked->projected = model->position;
        if (++object->timer >= 16)
            object->phase = 80;
        break;
    case 80:
        object_destroy_and_unlink(object);
        break;
    case 99:
        object->phase = 10;
        break;
    }
}

Object *ui_slide_panel_spawn(void)
{
    Object *object;
    if ((object = object_create_with_initializer(8, 1, 1)) != 0) {
        object->owner = -1;
        object->tick = ui_slide_panel_tick;
        return object;
    }
    return 0;
}
