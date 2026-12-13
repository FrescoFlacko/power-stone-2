/* @unit 0c056e44-0c056e78 @fill EE */
#include "ps2_stage_camera.h"
extern CameraRequest *camera_request_presets[];
extern int camera_all_slots_apply_request(CameraRequest *);

int camera_apply_command_variant(int index, int variant)
{
    CameraRequest command;
    command = *camera_request_presets[index];
    command.b7 += variant;
    return camera_all_slots_apply_request(&command);
}
