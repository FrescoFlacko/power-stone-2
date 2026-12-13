/* @unit 0c053efe-0c0548e0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef Ang3 Angles;

/* Script block and phase follow the matched stage-aim sibling. */
typedef struct {
    int header[8];
    int yaw;
    int before_offset[4];
    Vec3 offset;
    int tail[16];
} CameraScript;

typedef struct {
    signed char mode;
    char pad01[9];
    signed char phase, countdown, scene, side, player;
    char pad0f[569];
    union {
        CameraScript block;
        struct {
            char header[12];
            int track;
            char next[8];
            float distance;
            int rot[3];
            char pad28[12];
            Vec3 offset;
        } settings;
    } script;
} Camera;

typedef struct {
    signed char active;
    char pad01[3];
    Vec3 point;
    Vec3 target;
    char pad1c[4];
    float distance;
    char pad24[4];
    int heading;
} StageCameraPreset;


/* CanonActor kind, rotation and active_3714, with the canonical actor stride. */

extern const StageCameraPreset stage_camera_view_presets[][3];
extern const StageCameraPreset stage_camera_presets[][2];
extern GameState game_state;
extern signed char current_stage, stage_area, stage_showcase_camera_scene[];
extern GamePlayer player_table[];
extern void *stage_anchor_objects[];
extern const struct {
    void (*entries[12])(int);
} stage_camera_entry_handlers;
extern const CameraScript stage_camera_preset_pan_script[], stage_showcase_camera_scripts[];
extern const CameraScript stage_camera_two_phase_scripts[], stage_camera_mode_pan_scripts[];
extern const int stage_showcase_camera_pitches[], stage_showcase_camera_yaw_offsets[];
extern const float stage_showcase_camera_distances[];
extern const Vec3 stage_camera_showcase_offsets[];
extern CameraScript stage_active_player_camera_scripts[];
extern char stage_active_player_camera_reference[];

extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void camera_script_install(Camera *, CameraScript *);
extern void camera_script_update_dispatch(Camera *);
extern void camera_apply_actor_reference_preset(void *);
extern void camera_broadcast_preset_reference(void *, CameraScript *);
extern int math_atan2_angle16(float, float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int rand(void);

void stage_camera_actor_reference_tick(Camera *camera)
{
    switch (camera->phase) {
    case 0:
        camera->phase++;
        camera_apply_actor_reference_preset(stage_anchor_objects[0]);
        return;
    default:
        return;
    }
}

void stage_camera_stage_entry_dispatch(Camera *camera)
{
    switch (camera->phase) {
    case 0:
        camera->phase++;
        stage_camera_entry_handlers.entries[current_stage](10);
        return;
    default:
        return;
    }
}

void stage_camera_preset_pan_tick(Camera *camera)
{
    GameState *selection = &game_state;
    const StageCameraPreset *preset =
        &stage_camera_view_presets[selection->stage][selection->position_set];
    int heading, target;
    if (preset->active) {
        Vec3 delta;
        delta.x = preset->target.x - preset->point.x;
        delta.z = preset->target.z - preset->point.z;
        if (delta.z == 0.0f)
            delta.z = 0.000001f;
        heading = math_atan2_angle16(delta.x, delta.z);
    } else {
        heading = preset->heading;
    }
    switch (camera->phase) {
    case 0:
        camera->phase++;
        camera->script.block = stage_camera_preset_pan_script[0];
        camera->script.settings.rot[1] = heading - 5461;
        camera->script.settings.distance = preset->distance * 7.0f;
        camera_script_install(camera, &camera->script.block);
        break;
    }
    target = heading + 5461;
    if (target - camera->script.settings.rot[1] > 32768)
        target -= 65536;
    if (target - camera->script.settings.rot[1] < -32768)
        target += 65536;
    camera->script.settings.rot[1] += (target - camera->script.settings.rot[1]) / 300;
    camera->script.settings.rot[1] &= 0xffff;
    camera_script_update_dispatch(camera);
}

void stage_camera_player_showcase_tick(Camera *camera)
{
    const StageCameraPreset *preset = &stage_camera_view_presets[current_stage][stage_area];
    int heading, i, player_index, angle;
    const GamePlayer *player;
    Vec3 delta;
    Vec3 offset;

    if (preset->active) {
        Vec3 *delta_ptr = &delta;
        delta_ptr->x = preset->target.x - preset->point.x;
        delta_ptr->z = preset->target.z - preset->point.z;
        if (delta_ptr->z == 0.0f)
            delta_ptr->z = 0.000001f;
        heading = math_atan2_angle16(delta_ptr->x, delta_ptr->z);
    } else {
        heading = preset->heading;
    }
    switch (camera->phase) {
    case 0:
        camera->phase += 2;
        camera->countdown = 30;
        camera->scene = stage_showcase_camera_scene[0];
        for (i = 0; i < 4; ++i) {
            if (player_table[i].present) {
                player_index = i;
                break;
            }
        }
        camera->player = player_index;
        camera->script.block = stage_showcase_camera_scripts[0];
        camera->script.settings.rot[0] = stage_showcase_camera_pitches[rand() % 4];
        camera->script.settings.rot[1] =
            (unsigned short)(heading + stage_showcase_camera_yaw_offsets[rand() % 5]);
        camera->side = rand() % 2;
        camera->script.settings.distance = stage_showcase_camera_distances[camera->side];
        player = &player_table[camera->player];
        angle = player->heading;
        offset = stage_camera_showcase_offsets[player->kind];
        camera->script.settings.offset.y = offset.y;
        camera->script.settings.offset.x =
            math_cos_angle16(angle) * offset.x + math_sin_angle16(angle) * offset.z;
        camera->script.settings.offset.z =
            -(math_sin_angle16(angle) * offset.x) + math_cos_angle16(angle) * offset.z;
        camera->script.settings.track = camera->player + 5;
        camera_script_install(camera, &camera->script.block);
        camera_all_slots_start_shake(99, 20, 256, 15, 0);
        camera->scene = stage_showcase_camera_scene[0];
        camera_script_update_dispatch(camera);
        break;
    case 1:
        if (camera->countdown != 0) {
            if (--camera->countdown <= 0)
                camera_all_slots_start_shake(1, 20, 16384, 30, 0);
            camera_script_update_dispatch(camera);
        }
        if (camera->scene == stage_showcase_camera_scene[0])
            return;
        camera->scene = stage_showcase_camera_scene[0];
        camera->phase++;
        i = camera->player;
        do {
            if (++i > 3)
                i = 0;
        } while (!player_table[i].present);
        camera->player = i;
        camera->script.block = stage_showcase_camera_scripts[0];
        camera->script.settings.rot[0] = stage_showcase_camera_pitches[rand() % 4];
        camera->script.settings.rot[1] =
            (unsigned short)(heading + stage_showcase_camera_yaw_offsets[rand() % 5]);
        camera->side = rand() % 2;
        camera->script.settings.distance = stage_showcase_camera_distances[camera->side];
        player = &player_table[camera->player];
        angle = player->heading;
        offset = stage_camera_showcase_offsets[player->kind];
        camera->script.settings.offset.y = offset.y;
        camera->script.settings.offset.x =
            math_cos_angle16(angle) * offset.x + math_sin_angle16(angle) * offset.z;
        camera->script.settings.offset.z =
            -(math_sin_angle16(angle) * offset.x) + math_cos_angle16(angle) * offset.z;
        camera->script.settings.track = camera->player + 5;
        camera_script_install(camera, &camera->script.block);
        camera_all_slots_start_shake(99, 20, 256, 15, 0);
        camera_script_update_dispatch(camera);
        break;
    case 2:
        camera->phase--;
        camera->countdown = 30;
        camera->script.block = stage_showcase_camera_scripts[1];
        camera->script.settings.rot[0] = stage_showcase_camera_pitches[rand() % 4];
        camera->script.settings.rot[1] =
            (unsigned short)(heading + stage_showcase_camera_yaw_offsets[rand() % 5]);
        camera->script.settings.distance =
            stage_showcase_camera_distances[camera->side == 0 ? 1 : 0];
        player = &player_table[camera->player];
        angle = player->heading;
        offset = stage_camera_showcase_offsets[player->kind];
        camera->script.settings.offset.y = offset.y;
        camera->script.settings.offset.x =
            math_cos_angle16(angle) * offset.x + math_sin_angle16(angle) * offset.z;
        camera->script.settings.offset.z =
            -(math_sin_angle16(angle) * offset.x) + math_cos_angle16(angle) * offset.z;
        camera->script.settings.track = camera->player + 5;
        camera_script_install(camera, &camera->script.block);
        camera_script_update_dispatch(camera);
        break;
    default:
        break;
    }
}

void stage_camera_broadcast_active_player_preset(void)
{
    GameState *selection = &game_state;
    const StageCameraPreset *preset =
        &stage_camera_view_presets[selection->stage][selection->position_set];
    CameraScript *scripts;
    int heading, i, player_index;
    Vec3 rotated, offset;
    Vec3 *from, *to;
    if (preset->active) {
        Vec3 delta;
        delta.x = preset->target.x - preset->point.x;
        delta.z = preset->target.z - preset->point.z;
        if (delta.z == 0.0f)
            delta.z = 0.000001f;
        heading = math_atan2_angle16(delta.x, delta.z);
    } else {
        heading = preset->heading;
    }
    for (i = 0; i < 4; ++i) {
        if (player_table[i].present) {
            player_index = i;
            break;
        }
    }
    stage_active_player_camera_scripts[1].yaw = heading;
    scripts = stage_active_player_camera_scripts;
    scripts[0].yaw = heading;
    from = &offset;
    to = &rotated;
    *to = *from = stage_camera_showcase_offsets[player_table[player_index].kind];
    to->x = math_cos_angle16(heading) * from->x + math_sin_angle16(heading) * from->z;
    to->z = -(math_sin_angle16(heading) * from->x) + math_cos_angle16(heading) * from->z;
    scripts[0].offset = stage_active_player_camera_scripts[1].offset = *to;
    camera_broadcast_preset_reference(stage_active_player_camera_reference, scripts);
}

void stage_camera_two_phase_preset_tick(Camera *camera)
{
    GameState *selection = &game_state;
    const StageCameraPreset *preset =
        &stage_camera_view_presets[selection->stage][selection->position_set];
    int heading;
    if (preset->active) {
        Vec3 delta;
        delta.x = preset->target.x - preset->point.x;
        delta.z = preset->target.z - preset->point.z;
        if (delta.z == 0.0f)
            delta.z = 0.000001f;
        heading = math_atan2_angle16(delta.x, delta.z);
    } else {
        heading = preset->heading;
    }
    switch (camera->phase) {
    case 0:
        camera->phase++;
        camera->script.block = stage_camera_two_phase_scripts[0];
        break;
    case 1:
        camera->phase++;
        camera->script.block = stage_camera_two_phase_scripts[1];
        break;
    default:
        goto update;
    }
    camera->script.settings.rot[1] = heading;
    camera_script_install(camera, &camera->script.block);
update:
    camera_script_update_dispatch(camera);
}

void stage_camera_mode_preset_pan_tick(Camera *camera)
{
    const StageCameraPreset *preset = &stage_camera_presets[current_stage][camera->mode];
    float distance = preset->distance;
    int heading = preset->heading;
    int target;
    switch (camera->phase) {
    case 0:
        camera->phase++;
        camera->script.block = stage_camera_mode_pan_scripts[camera->mode];
        camera->script.settings.rot[1] = heading - 5461;
        camera->script.settings.rot[1] = heading;
        camera->script.settings.distance = distance;
        camera_script_install(camera, &camera->script.block);
        break;
    }
    target = heading + 5461;
    if (target - camera->script.settings.rot[1] > 32768)
        target -= 65536;
    if (target - camera->script.settings.rot[1] < -32768)
        target += 65536;
    camera->script.settings.rot[1] += (target - camera->script.settings.rot[1]) / 300;
    camera->script.settings.rot[1] &= 0xffff;
    camera_script_update_dispatch(camera);
}
