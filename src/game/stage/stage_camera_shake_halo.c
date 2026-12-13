/* @unit 0c0dc548-0c0dc784 @fill EE @poolalign 4 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_stage.h"
/* Camera-locked three-part halo: build the parts once, then follow the four-step camera shake table each frame. */
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[12];
    signed char phase;
    char pad15[7];
    short step;
    char pad1e[10];
    Vec3 position;
    Int3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[22];
    Model *parts[3];
};
extern StageControl stage_control;
extern int effect_model_bank;
extern signed char stage_area;
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
void stage_camera_shake_halo_tick(Object *e);

void stage_camera_shake_halo_spawn(void)
{
    Object *e;
    if ((e = object_create_with_initializer(5, 0, 3)) != 0) {
        e->id = -1;
        e->update = stage_camera_shake_halo_tick;
        e->flags = 31;
        e->mode = 1;
        e->position.x = e->position.y = e->position.z = 0.0f;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->rotation.x = e->rotation.z = e->rotation.y = 0;
    }
}

void stage_camera_shake_halo_tick(Object *e)
{
    if (stage_area > 1) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        model_bank_bind_single_part(e->parts[0], 0, 73, effect_model_bank);
        e->parts[0]->active = 1;
        e->parts[0]->flags = 31;
        model_bank_bind_single_part(e->parts[1], 0, 73, effect_model_bank);
        e->parts[1]->active = 1;
        e->parts[1]->flags = 31;
        e->parts[1]->rotation.z = -16384;
        model_bank_bind_single_part(e->parts[2], 0, 73, effect_model_bank);
        e->parts[2]->active = 1;
        e->parts[2]->flags = 31;
        e->parts[2]->rotation.x = 32768;
        e->visible = 1;
        e->parts[0]->scale.x = e->parts[0]->scale.y = e->parts[0]->scale.z = 1.0f;
        e->parts[1]->scale.x = e->parts[1]->scale.y = e->parts[1]->scale.z = 1.0f;
        e->parts[2]->scale.x = e->parts[2]->scale.y = e->parts[2]->scale.z = 1.0f;
        e->step = 0;
        e->phase++;
    }
    e->parts[0]->position = stage_control.point[e->step];
    e->parts[0]->position.y -= 0.0f;
    e->parts[0]->rotation.y += 182;
    e->parts[1]->position = stage_control.point[e->step];
    e->parts[1]->position.y -= 1000.0f;
    e->parts[1]->rotation.y += 182;
    e->parts[2]->position = stage_control.point[e->step];
    e->parts[2]->position.y -= 2000.0f;
    e->parts[2]->rotation.y += 182;
    e->step++;
    e->step = 3 & e->step;
}
