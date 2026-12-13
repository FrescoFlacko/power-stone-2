/* @unit 0c053ccc-0c053efe @fill 00 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct {
    char pad0[0x19c];
    int f19c;
    int f1a0;
    char pad1a4[0x58];
    int pair[2];
    char pad204[0xf4];
} Slot2F8;


typedef struct {
    int pad0;
    int target_yaw;
    int pad8[2];
    int base_yaw;
    int max_delta;
} CameraAim;

typedef struct {
    char pad0[28];
    CameraAim aim;
    Vec3 pos;
} CameraScriptView;

typedef struct {
    char pad0[2];
    signed char sel[8];
    signed char phase;
    char padb[573];
    CameraTrackScript script_buf;
    CameraScriptView *script;
} Camera;


extern char camera_stage_bounds_request[];
extern Slot2F8 camera_slots[4];
extern int camera_extra_framing_point_count;
extern Vec3 camera_extra_framing_points[];
extern CameraTrackScript **camera_script_groups[];
extern GamePlayer player_table[4];

extern void camera_all_slots_apply_request(void *);
extern void camera_script_install(Camera *, CameraTrackScript *);
extern int math_atan2_angle16(float, float);
extern void camera_script_update_dispatch(Camera *);

void camera_stage_bounds_init(int a4, int a5, int a6, int a7, Vec3 *a8)
{
    int i;
    camera_all_slots_apply_request(camera_stage_bounds_request);
    for (i = 0; i < 4; i++) {
        int *p;
        camera_slots[i].f1a0 = a4;
        camera_slots[i].f19c = a5;
        camera_slots[i].pair[0] = camera_slots[i].pair[1] = a6;
    }
    camera_extra_framing_point_count = a7;
    for (i = 0; i < a7; i++) {
        camera_extra_framing_points[i] = *a8++;
    }
}

void camera_aim_script_load(Camera *camera)
{
    camera->phase++;
    camera->script_buf = *camera_script_groups[camera->sel[6]][camera->sel[7]];
    camera_script_install(camera, &camera->script_buf);
}

void camera_aim_yaw_clamp_tick(Camera *camera)
{
    CameraScriptView *script = camera->script;
    int i;
    int count = 0;
    Vec3 avg;
    Vec3 diff;
    int bearing;
    int delta;

    avg.x = 0.0f;
    avg.z = 0.0f;
    for (i = 0; i < 4; i++) {
        if (player_table[i].present && !player_table[i].out) {
            avg.x += player_table[i].position.x;
            avg.z += player_table[i].position.z;
            count++;
        }
    }
    avg.x /= (float)count;
    avg.z /= (float)count;
    diff.x = avg.x - script->pos.x;
    diff.z = avg.z - script->pos.z;
    if (diff.z == 0.0f) {
        diff.z = 0.000001f;
    }
    bearing = math_atan2_angle16(diff.x, diff.z) & 0xffff;
    {
        CameraAim *aim = &script->aim;
        int w;
        bearing = (unsigned short)(bearing - aim->base_yaw);
        if (bearing >= (w = aim->max_delta) && bearing <= (unsigned short)(0x8000 - w)) {
            aim = &script->aim;
            aim->target_yaw = (unsigned short)(aim->base_yaw + aim->max_delta);
        } else {
            int md = script->aim.max_delta;
            if (bearing <= (unsigned short)(-md) && bearing >= (unsigned short)(32768 + md)) {
                aim = &script->aim;
                aim->target_yaw = (unsigned short)(aim->base_yaw - aim->max_delta);
            } else {
                aim = &script->aim;
                aim->target_yaw = aim->base_yaw;
            }
        }
    }
    camera_script_update_dispatch(camera);
}

void camera_aim_bounds_dispatch(Camera *camera)
{
    switch (camera->phase) {
    case 0:
        camera_aim_script_load(camera);
    case 1:
        camera_aim_yaw_clamp_tick(camera);
        break;
    }
}
