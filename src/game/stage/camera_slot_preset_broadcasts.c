/* @unit 0c056ba4-0c056e44 @fill 00 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
#include "ps2_object.h"

typedef ObjectHead Actor;


typedef struct {
    char pad0[0x20];
    void *ptr20;
    char pad24[0x34 - 0x24];
    Vec3 target;
    Vec3 eye;
    char pad4c[0x80 - 0x4c];
} CamParam;

typedef struct {
    char pad0[0xc8];
    Vec3 eye;
    char pad_d4[0xf8 - 0xd4];
    Vec3 target;
    char pad_104[0x248 - 0x104];
    CamParam cam;
    void *param_ptr;
    char pad_2cc[0x2f8 - 0x2cc];
} CameraSlot;

extern CameraRequest camera_parameter_block_header;
extern void *camera_parameter_block_arg5;
extern void *camera_parameter_block_arg6;
extern CameraRequest camera_actor_reference_preset;
extern CamParam camera_actor_reference_params;
extern CameraRequest camera_actor_preset_a;
extern CamParam camera_actor_preset_a_params;
extern CameraRequest camera_actor_preset_b;
extern CamParam camera_actor_preset_b_params;
extern CameraSlot camera_slots[4];

extern void camera_all_slots_apply_request(CameraRequest *);

void camera_broadcast_parameter_block(CamParam *param, void *a5, void *a6)
{
    int i;
    if (a5 != 0) {
        camera_parameter_block_arg5 = a5;
    }
    if (a6 != 0) {
        camera_parameter_block_arg6 = a6;
    }
    camera_all_slots_apply_request(&camera_parameter_block_header);
    for (i = 0; i < 4; i++) {
        camera_slots[i].cam = *param;
    }
}

void camera_broadcast_local_preset(CameraRequest *hdr, CamParam *param)
{
    int i;
    CameraRequest local;
    local = *hdr;
    local.b6 = -1;
    camera_all_slots_apply_request(&local);
    for (i = 0; i < 4; i++) {
        camera_slots[i].cam = *param;
    }
}

void camera_broadcast_preset_reference(CameraRequest *hdr, CamParam *param)
{
    int i;
    CameraRequest local;
    local = *hdr;
    local.b6 = -2;
    camera_all_slots_apply_request(&local);
    for (i = 0; i < 4; i++) {
        camera_slots[i].param_ptr = param;
    }
}

void camera_apply_actor_reference_preset(Actor *a4)
{
    camera_actor_reference_preset.eye = &a4->position;
    camera_broadcast_preset_reference(&camera_actor_reference_preset,
                                      &camera_actor_reference_params);
}

void camera_apply_actor_preset_a(Actor *a4)
{
    camera_actor_preset_a.eye = &a4->position;
    camera_broadcast_local_preset(&camera_actor_preset_a, &camera_actor_preset_a_params);
}

void camera_apply_actor_preset_b(Actor *a4)
{
    camera_actor_preset_b.eye = &a4->position;
    camera_broadcast_local_preset(&camera_actor_preset_b, &camera_actor_preset_b_params);
}

extern CameraRequest camera_broadcast_preset_headers[3];
extern CamParam camera_broadcast_presets[3];
extern float vector3_length(Vec3 *);
extern void vector3_normalize_in_place(Vec3 *);

void camera_broadcast_target_preset(Vec3 *pos, void *a5)
{
    CamParam local;
    int addr = (int)&local;
    CamParam *p;
    local = camera_broadcast_presets[0];
    p = (CamParam *)addr;
    p->target = *pos;
    p->ptr20 = a5;
    camera_broadcast_local_preset(&camera_broadcast_preset_headers[0], p);
}

void camera_broadcast_pullback_preset(void)
{
    Vec3 delta;
    CamParam local;
    int addr = (int)&local;
    CamParam *p;
    register CameraSlot *slot;
    local = camera_broadcast_presets[1];
    p = (CamParam *)addr;
    slot = camera_slots;
    ((CamParam *)addr)->eye = slot->eye;
    p->target = slot->target;
    delta.x = p->eye.x - p->target.x;
    delta.y = p->eye.y - p->target.y;
    delta.z = p->eye.z - p->target.z;
    if (vector3_length(&delta) != 0.0f) {
        vector3_normalize_in_place(&delta);
        p->eye.x += 2000.0f * delta.x;
        p->eye.y += 2000.0f * delta.y;
        p->eye.z += 2000.0f * delta.z;
        camera_broadcast_local_preset(&camera_broadcast_preset_headers[1], p);
    }
}

void camera_broadcast_current_view_preset(void)
{
    CamParam local;
    int addr = (int)&local;
    register CamParam *p;
    register CameraSlot *slot;
    local = camera_broadcast_presets[2];
    p = (CamParam *)addr;
    slot = camera_slots;
    ((CamParam *)addr)->eye = slot->eye;
    p->target = slot->target;
    camera_broadcast_local_preset((CameraRequest *)&camera_broadcast_preset_headers[2], p);
}
