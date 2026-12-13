/* @unit 0c0549f8-0c05507c @fill 00 -extra=a=400 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
typedef struct {
    char pad[12];
    Vec3i live, first, second;
} VectorSnapshots;
typedef struct {
    int pad, live, first, second;
} IntegerSnapshots;
typedef struct {
    int pad;
    float live, first, second;
} FloatSnapshots;
typedef union {
    struct {
        char pad[24];
        union {
            struct {
                int live[6], first[6], second[6];
            } banks;
            struct {
                int live0;
                int middle[11];
                int second0;
            } lane_zero;
        } data;
    } snapshots;
    int words[24];
} WordSnapshots;


enum {
    FIRST_SNAPSHOT_WORD = 12,
    SECOND_SNAPSHOT_WORD = 18
};
typedef struct {
    signed char index;
    char pad01;
    signed char sel[8];
    signed char script_done;
    signed char script_age;
    char pad0c[0x1c - 0x0c];
    int script_value;
    char pad20[0xbc - 0x20];
    VectorSnapshots track_bc, track_ec, track_11c, track_14c;
    IntegerSnapshots track_17c;
    FloatSnapshots track_18c;
    WordSnapshots track_19c;
    char pad1fc[0x248 - 0x1fc];
    CameraTrackScript custom_script;
    CameraTrackScript *script;
    CameraTrackScript *script_base;
} CameraTracks;

extern CameraTrackScript **camera_script_groups[];
extern CameraRequest *camera_request_presets[];
extern void camera_script_update_dispatch(CameraTracks *camera);
extern int camera_apply_request(CameraTracks *camera, CameraRequest *preset);
extern void camera_slot_set_timer(int index, int mode);

#define COPY(type, field, dst, src)   \
    {                                 \
        type *track = &camera->field; \
        track->dst = track->src;      \
    }

#define COPY_WORD(dst, i)                                                         \
    {                                                                             \
        register WordSnapshots *track = &camera->track_19c;                       \
        track->snapshots.data.banks.dst[i] = track->snapshots.data.banks.live[i]; \
    }

#define RESTORE_WORD(i)                                                                 \
    {                                                                                   \
        register WordSnapshots *track = &camera->track_19c;                             \
        track->snapshots.data.banks.live[i] = track->words[SECOND_SNAPSHOT_WORD + (i)]; \
    }

/* Word offsets in the same three-bank layout, including the leading six words. */
#define COPY_FLAT_WORD(bank, i)                                           \
    {                                                                     \
        register WordSnapshots *track = &camera->track_19c;               \
        track->words[(bank) + (i)] = track->snapshots.data.banks.live[i]; \
    }

void camera_script_install(CameraTracks *camera, CameraTrackScript *script);
int camera_script_advance(CameraTracks *camera);
void camera_snapshot_script_step(CameraTracks *camera);
void camera_script_countdown(CameraTracks *camera);

void camera_script_select_start(CameraTracks *camera)
{
    camera->sel[3]++;
    camera->script_done = 0;
    camera->script_age = 0;
    switch (camera->sel[4]) {
    case -1:
        camera_script_install(camera, &camera->custom_script);
        return;
    case -2:
        camera_script_install(camera, camera->script);
        return;
    default:
        camera_script_install(camera, camera_script_groups[camera->sel[4]][camera->sel[5]]);
        return;
    }
}

void camera_script_mode_tick(CameraTracks *camera)
{
    camera_script_update_dispatch(camera);
    camera_script_countdown(camera);
}

void camera_script_install(CameraTracks *camera, CameraTrackScript *script)
{
    camera->script = script;
    camera->script_base = script;
    camera_snapshot_script_step(camera);
}

int camera_script_advance(CameraTracks *camera)
{
    int result = 0;

    if (camera->script->flags & 0x100) {
        COPY(VectorSnapshots, track_bc, second, live);
        COPY(VectorSnapshots, track_ec, second, live);
        COPY(IntegerSnapshots, track_17c, second, live);
        COPY(VectorSnapshots, track_11c, second, live);
        COPY(VectorSnapshots, track_14c, second, live);
        COPY_FLAT_WORD(SECOND_SNAPSHOT_WORD, 0);
        COPY_FLAT_WORD(SECOND_SNAPSHOT_WORD, 1);
        COPY_FLAT_WORD(SECOND_SNAPSHOT_WORD, 2);
        COPY_FLAT_WORD(SECOND_SNAPSHOT_WORD, 3);
        COPY_FLAT_WORD(SECOND_SNAPSHOT_WORD, 4);
        COPY_FLAT_WORD(SECOND_SNAPSHOT_WORD, 5);
        COPY(FloatSnapshots, track_18c, second, live);
    } else if (camera->script->flags & 0x200) {
        COPY(VectorSnapshots, track_bc, live, second);
        COPY(VectorSnapshots, track_ec, live, second);
        COPY(IntegerSnapshots, track_17c, live, second);
        COPY(VectorSnapshots, track_11c, live, second);
        COPY(VectorSnapshots, track_14c, live, second);
        RESTORE_WORD(0);
        RESTORE_WORD(1);
        RESTORE_WORD(2);
        RESTORE_WORD(3);
        RESTORE_WORD(4);
        RESTORE_WORD(5);
        COPY(FloatSnapshots, track_18c, live, second);
    }
    switch (camera->script->kind) {
    case -3:
        camera_apply_request(camera, camera_request_presets[camera->script->arg]);
        result = -3;
        break;
    case -1:
        switch (camera->script->arg) {
        case -1:
            camera_slot_set_timer(camera->index, -1);
            break;
        default:
            camera_snapshot_script_step(camera);
            break;
        }
        result = -1;
        break;
    case -2:
        camera->script = camera->script_base + camera->script->arg;
        camera_snapshot_script_step(camera);
        result = -2;
        break;
    default:
        camera->script++;
        camera_snapshot_script_step(camera);
        break;
    }
    return result;
}


void camera_snapshot_script_step(CameraTracks *camera)
{
    camera->script_value = camera->script->value;
    COPY(VectorSnapshots, track_bc, first, live);
    COPY(VectorSnapshots, track_ec, first, live);
    COPY(IntegerSnapshots, track_17c, first, live);
    COPY(VectorSnapshots, track_11c, first, live);
    COPY(VectorSnapshots, track_14c, first, live);
    COPY(FloatSnapshots, track_18c, first, live);
    COPY_WORD(first, 0);
    COPY_WORD(first, 1);
    COPY_WORD(first, 2);
    COPY_WORD(first, 3);
    COPY_FLAT_WORD(FIRST_SNAPSHOT_WORD, 4);
    {
        register WordSnapshots *track;
        (track = &camera->track_19c,
         track->snapshots.data.banks.first[5] = track->snapshots.data.banks.live[5]);
    }
}

void camera_snapshot_secondary_tracks(CameraTracks *camera)
{
    COPY(VectorSnapshots, track_bc, second, live);
    COPY(VectorSnapshots, track_ec, second, live);
    COPY(IntegerSnapshots, track_17c, second, live);
    COPY(VectorSnapshots, track_11c, second, live);
    COPY(VectorSnapshots, track_14c, second, live);
    {
        register WordSnapshots *track = &camera->track_19c;
        track->snapshots.data.lane_zero.second0 = track->snapshots.data.lane_zero.live0;
    }
    COPY_FLAT_WORD(SECOND_SNAPSHOT_WORD, 1);
    COPY_WORD(second, 2);
    COPY_FLAT_WORD(SECOND_SNAPSHOT_WORD, 3);
    COPY_WORD(second, 4);
    COPY_WORD(second, 5);
    {
        register FloatSnapshots *track;
        (track = &camera->track_18c, track->second = track->live);
    }
}

void camera_snapshot_restore_tracks(CameraTracks *camera)
{
    COPY(VectorSnapshots, track_bc, live, second);
    COPY(VectorSnapshots, track_ec, live, second);
    COPY(IntegerSnapshots, track_17c, live, second);
    COPY(VectorSnapshots, track_11c, live, second);
    COPY(VectorSnapshots, track_14c, live, second);
    RESTORE_WORD(0);
    RESTORE_WORD(1);
    RESTORE_WORD(2);
    RESTORE_WORD(3);
    RESTORE_WORD(4);
    RESTORE_WORD(5);
    {
        register FloatSnapshots *track;
        (track = &camera->track_18c, track->live = track->second);
    }
}

void camera_script_countdown(CameraTracks *camera)
{
    if (--camera->script_value <= 0)
        camera_script_advance(camera);
}

void camera_approach_angle16(int mode, int *target, int *current, int *start, int *frames,
                             int duration)
{
    int t, c, d, step;

    switch (mode & 15) {
    case 1:
        *current = *target;
        goto done;
    case 2:
        if (*target - *current > 0x8000)
            *target -= 0x10000;
        if (*target - *current < -0x8000)
            *target += 0x10000;
        if (!(((d = (t = *target) - (c = *current)) < 0 ? c - t : d) >
              ((step = d / (*frames + 1)) < 0 ? -step : step)))
            *current = *target;
        else
            *current += (*target - *current) / (*frames + 1);
        break;
    case 3:
        if (*target - *start > 0x8000)
            *target -= 0x10000;
        if (*target - *start < -0x8000)
            *target += 0x10000;
        if (!(((d = (t = *target) - (c = *current)) < 0 ? c - t : d) >
              ((step = (t - *start) / duration) < 0 ? -step : step)))
            *current = *target;
        else
            *current += (*target - *start) / duration;
        break;
    case 4:
        if (*target - *start > 0x8000)
            *target -= 0x10000;
        if (*target - *start < -0x8000)
            *target += 0x10000;
        if (!(((d = (t = *target) - (c = *current)) < 0 ? c - t : d) >
              ((step = (t - *start) / (*frames + 1)) < 0 ? -step : step)))
            *current = *target;
        else
            *current += (*target - *start) / (*frames + 1);
        break;
    case 5:
        *current += (step = (*target - *start) / duration) < 0 ? -step : step;
        break;
    case 6:
        *current += *target;
        break;
    default:
    done:;
    }
    *current = (unsigned short)*current;
}
