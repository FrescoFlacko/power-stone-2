/* @unit 0c0548e0-0c0549f8 @fill 00 */
#include "ps2_camera.h"

typedef struct {
    int pad0[7];
    int rot[3];
    int pad28[22];
} Template;

typedef struct {
    char pad0;
    signed char stage;
    char pad02[8];
    signed char initialized;
    char pad0b[0x23d];
    Template settings;
} StageView;


typedef struct {
    int heading;
    char pad04[0x3934];
} StagePlayer;

extern CameraSlot camera_slots[];
extern StagePlayer player_table_yaw[];
extern const Template stage_camera_heading_templates[];
extern const char stage_camera_set_stage_request[];

extern void camera_all_slots_apply_request(const char *resource);
extern void camera_script_install(StageView *view, Template *settings);
extern void camera_script_update_dispatch(StageView *view);

void stage_camera_slots_set_stage(int stage)
{
    int i;
    camera_all_slots_apply_request(stage_camera_set_stage_request);
    for (i = 0; i < 4; i++) {
        camera_slots[i].stage = stage;
    }
}

void stage_camera_heading_follow_tick(StageView *view)
{
    int heading;

    view->stage &= 3;
    heading = player_table_yaw[view->stage].heading;
    switch (view->initialized) {
    case 0:
        ++view->initialized;
        view->settings = stage_camera_heading_templates[view->stage];
        view->settings.rot[1] = heading - 0x1555;
        view->settings.rot[1] = heading;
        camera_script_install(view, &view->settings);
        break;
    default:
        heading += 0x1555;
        if (heading - view->settings.rot[1] > 0x8000)
            heading -= 0x10000;
        if (heading - view->settings.rot[1] < -0x8000)
            heading += 0x10000;
        view->settings.rot[1] += (heading - view->settings.rot[1]) / 300;
        view->settings.rot[1] &= 0xffff;
        camera_script_update_dispatch(view);
        break;
    }
}
