/* @unit 0c11309e-0c113198 @fill 00 */
#include "ps2_object.h"

/* The backdrop's model part (models[0]) as the mesh helpers see it: the mesh at +0x08. */
typedef struct Part {
    char header[8];
    void *model;
} Part;

extern ObjectHead *object_create_with_initializer(int, int, int);
extern void equipment_unlock_prompt_tick(ObjectHead *);
extern void ui_object_apply_perspective_scale(ObjectHead *);
extern void object_destroy_and_unlink(ObjectHead *);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void mesh_shift_uv_with_wrap(void *, const void *);
extern int common_model_bank;
extern const char equipment_prompt_backdrop_uv_shift[];

ObjectHead *equipment_spawn_unlock_prompt(void)
{
    ObjectHead *object;
    if ((object = object_create_with_initializer(8, 0, 6)) != 0) {
        object->player = -1;
        object->update = equipment_unlock_prompt_tick;
        return object;
    }
    return 0;
}

void equipment_tick_prompt_backdrop(ObjectHead *object)
{
    switch (object->phase) {
    case 0:
        object->phase++;
        object->visible = 1;
        object->flags = 31;
        object->mode = 33;
        object->position.z = 1000.0f;
        ui_object_apply_perspective_scale(object);
        model_bank_bind_single_part((Part *)object->models[0], 0, 51, common_model_bank);
        /* fall through */
    case 1:
        mesh_shift_uv_with_wrap(((Part *)object->models[0])->model,
                                equipment_prompt_backdrop_uv_shift);
        break;
    case 10:
        object_destroy_and_unlink(object);
        break;
    case 99:
        object->phase = 10;
        break;
    }
}

ObjectHead *equipment_spawn_prompt_backdrop(void)
{
    ObjectHead *object;
    if ((object = object_create_with_initializer(8, 0, 1)) != 0) {
        object->player = -1;
        object->update = equipment_tick_prompt_backdrop;
        return object;
    }
    return 0;
}
