/* @unit 0c05507c-0c056ba4 @fill 00 -extra=a=400 */
#include "ps2_camera.h"
void camera_interpolate_angle16(int mode, int *target, int *current, int *start, int *frames,
                                int duration)
{
    int t, c, d, step;

    switch (mode & 15) {
    case 1:
    default:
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
        goto done;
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
        goto done;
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
    }
done:
    *current = (unsigned short)*current;
}

void camera_interpolate_scalar_float(int mode, float *target, float *current, float *start,
                                     int *frames, int duration)
{
    float t, c, d, step;

    switch (mode & 15) {
    case 1:
        *current = *target;
        break;
    case 2:
        if (!(((d = (t = *target) - (c = *current)) < 0.0f ? c - t : d) >
              ((step = d / (float)(*frames + 1)) < 0.0f ? -step : step)))
            *current = *target;
        else
            *current += (*target - *current) / (float)(*frames + 1);
        break;
    case 3:
        if (!(((d = (t = *target) - (c = *current)) < 0.0f ? c - t : d) >
              ((step = (t - *start) / (float)duration) < 0.0f ? -step : step)))
            *current = *target;
        else
            *current += (*target - *start) / (float)duration;
        break;
    case 4:
        if (!(((d = (t = *target) - (c = *current)) < 0.0f ? c - t : d) >
              ((step = (t - *start) / (float)(*frames + 1)) < 0.0f ? -step : step)))
            *current = *target;
        else
            *current += (*target - *start) / (float)(*frames + 1);
    }
}

#define CAMERA_ABS(v) ((v) < 0.0f ? -(v) : (v))
/* Preserve the SH-4 signed count after its wrapping increment. */
#define CAMERA_FRAME_DIVISOR(n) ((float)(int)((unsigned int)(n) + 1U))

/* Snap a component when the next step would reach or pass the target.
 * The greater-than test also makes an unordered comparison snap. */
void camera_interpolate_vec3(int mode, Vec3 *target, Vec3 *current, Vec3 *start, Vec3i *frames,
                             int duration)
{
    switch (mode & 15) {
    case 1:
        *current = *target;
        break;
    case 2: /* Recompute the step from the current position. */
        if (!(CAMERA_ABS(target->x - current->x) >
              CAMERA_ABS((target->x - current->x) / CAMERA_FRAME_DIVISOR(frames->x))))
            current->x = target->x;
        else
            current->x += (target->x - current->x) / CAMERA_FRAME_DIVISOR(frames->x);
        if (!(CAMERA_ABS(target->y - current->y) >
              CAMERA_ABS((target->y - current->y) / CAMERA_FRAME_DIVISOR(frames->y))))
            current->y = target->y;
        else
            current->y += (target->y - current->y) / CAMERA_FRAME_DIVISOR(frames->y);
        if (!(CAMERA_ABS(target->z - current->z) >
              CAMERA_ABS((target->z - current->z) / CAMERA_FRAME_DIVISOR(frames->z))))
            current->z = target->z;
        else
            current->z += (target->z - current->z) / CAMERA_FRAME_DIVISOR(frames->z);
        break;
    case 3: /* Use a fixed step based on the starting position and duration. */
        if (!(CAMERA_ABS(target->x - current->x) >
              CAMERA_ABS((target->x - start->x) / (float)duration)))
            current->x = target->x;
        else
            current->x += (target->x - start->x) / (float)duration;
        if (!(CAMERA_ABS(target->y - current->y) >
              CAMERA_ABS((target->y - start->y) / (float)duration)))
            current->y = target->y;
        else
            current->y += (target->y - start->y) / (float)duration;
        if (!(CAMERA_ABS(target->z - current->z) >
              CAMERA_ABS((target->z - start->z) / (float)duration)))
            current->z = target->z;
        else
            current->z += (target->z - start->z) / (float)duration;
        break;
    case 4: /* Use the starting position with a separate countdown for each axis. */
        if (!(CAMERA_ABS(target->x - current->x) >
              CAMERA_ABS((target->x - start->x) / CAMERA_FRAME_DIVISOR(frames->x))))
            current->x = target->x;
        else
            current->x += (target->x - start->x) / CAMERA_FRAME_DIVISOR(frames->x);
        if (!(CAMERA_ABS(target->y - current->y) >
              CAMERA_ABS((target->y - start->y) / CAMERA_FRAME_DIVISOR(frames->y))))
            current->y = target->y;
        else
            current->y += (target->y - start->y) / CAMERA_FRAME_DIVISOR(frames->y);
        if (!(CAMERA_ABS(target->z - current->z) >
              CAMERA_ABS((target->z - start->z) / CAMERA_FRAME_DIVISOR(frames->z))))
            current->z = target->z;
        else
            current->z += (target->z - start->z) / CAMERA_FRAME_DIVISOR(frames->z);
        break;
    }
}

/* Snap a component when the next step would reach or pass the target.
 * The greater-than test also makes an unordered comparison snap. */
void camera_interpolate_or_copy_vec3(int mode, Vec3 *target, Vec3 *current, Vec3 *start,
                                     Vec3i *frames, int duration)
{
    switch (mode & 15) {
    case 1:
    default:
        *current = *target;
        break;
    case 2: /* Recompute the step from the current position. */
        if (!(CAMERA_ABS(target->x - current->x) >
              CAMERA_ABS((target->x - current->x) / CAMERA_FRAME_DIVISOR(frames->x))))
            current->x = target->x;
        else
            current->x += (target->x - current->x) / CAMERA_FRAME_DIVISOR(frames->x);
        if (!(CAMERA_ABS(target->y - current->y) >
              CAMERA_ABS((target->y - current->y) / CAMERA_FRAME_DIVISOR(frames->y))))
            current->y = target->y;
        else
            current->y += (target->y - current->y) / CAMERA_FRAME_DIVISOR(frames->y);
        if (!(CAMERA_ABS(target->z - current->z) >
              CAMERA_ABS((target->z - current->z) / CAMERA_FRAME_DIVISOR(frames->z))))
            current->z = target->z;
        else
            current->z += (target->z - current->z) / CAMERA_FRAME_DIVISOR(frames->z);
        break;
    case 3: /* Use a fixed step based on the starting position and duration. */
        if (!(CAMERA_ABS(target->x - current->x) >
              CAMERA_ABS((target->x - start->x) / (float)duration)))
            current->x = target->x;
        else
            current->x += (target->x - start->x) / (float)duration;
        if (!(CAMERA_ABS(target->y - current->y) >
              CAMERA_ABS((target->y - start->y) / (float)duration)))
            current->y = target->y;
        else
            current->y += (target->y - start->y) / (float)duration;
        if (!(CAMERA_ABS(target->z - current->z) >
              CAMERA_ABS((target->z - start->z) / (float)duration)))
            current->z = target->z;
        else
            current->z += (target->z - start->z) / (float)duration;
        break;
    case 4: /* Use the starting position with a separate countdown for each axis. */
        if (!(CAMERA_ABS(target->x - current->x) >
              CAMERA_ABS((target->x - start->x) / CAMERA_FRAME_DIVISOR(frames->x))))
            current->x = target->x;
        else
            current->x += (target->x - start->x) / CAMERA_FRAME_DIVISOR(frames->x);
        if (!(CAMERA_ABS(target->y - current->y) >
              CAMERA_ABS((target->y - start->y) / CAMERA_FRAME_DIVISOR(frames->y))))
            current->y = target->y;
        else
            current->y += (target->y - start->y) / CAMERA_FRAME_DIVISOR(frames->y);
        if (!(CAMERA_ABS(target->z - current->z) >
              CAMERA_ABS((target->z - start->z) / CAMERA_FRAME_DIVISOR(frames->z))))
            current->z = target->z;
        else
            current->z += (target->z - start->z) / CAMERA_FRAME_DIVISOR(frames->z);
        break;
    }
}
void camera_mode_none_update()
{
}

void matrix_rotate_x_axis(int);
void matrix_load_extension_identity(void);
void matrix_translate_by_vector(Vec3 *);
void matrix_rotate_xz_by_angle(int);
void matrix_transform_point_xyz(Vec3 *, Vec3 *);

void camera_orbit_eye_from_center(CameraSlot *cam, Vec3 *center)
{
    Vec3 offset;
    matrix_load_extension_identity();
    matrix_translate_by_vector(center);
    matrix_rotate_xz_by_angle(cam->angles[1][1]);
    matrix_rotate_x_axis((-cam->angles[1][0]) + 0x10000u);
    offset.x = offset.y = 0.0f;
    offset.z = cam->distance[1];
    matrix_transform_point_xyz(&offset, &cam->eye[0]);
}
void camera_orbit_look_from_center(CameraSlot *cam, Vec3 *center)
{
    Vec3 offset;
    matrix_load_extension_identity();
    matrix_translate_by_vector(center);
    matrix_rotate_xz_by_angle(cam->angles[1][1]);
    matrix_rotate_x_axis((-cam->angles[1][0]) + 0x10000u);
    offset.x = offset.y = 0.0f;
    offset.z = cam->distance[1];
    matrix_transform_point_xyz(&offset, &cam->look[0]);
}
typedef struct {
    char pad0[2];
    signed char form;
    char pad3[0x25];
    Vec3 pos;
    char pad34[0x90];
    char *model;
    char padc8[0x364c];
    signed char active;
    char pad3715[0x223];
} CameraPlayer;
extern CameraPlayer player_table[4];
extern float stage_floor_height;
extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern void camera_solve_frustum_bounds(void *, int, Vec3 *);

void camera_frame_players(void *camera)
{
    Vec3 points[10];
    int player = 0;
    int count = 0;
    for (player = 0; player < 4; player++) {
        CameraPlayer *eligible = &player_table[player];
        if (eligible->active) {
            if (eligible->pos.y > stage_floor_height + -400.0f) {
                if (player_table[player].form == 12 || player_table[player].form == 13) {
                    matrix_extract_origin_thunk(player_table[player].model + 40, &points[count]);
                    points[count++].y -= 100.0f;
                    matrix_extract_origin_thunk(player_table[player].model + 40, &points[count]);
                    points[count++].y += 100.0f;
                } else {
                    points[count].x = player_table[player].pos.x;
                    points[count].y = player_table[player].pos.y + -50.0f;
                    points[count].z = player_table[player].pos.z;
                    count++;
                    points[count].x = player_table[player].pos.x;
                    points[count].y = player_table[player].pos.y + 250.0f;
                    points[count].z = player_table[player].pos.z;
                    count++;
                }
            }
        }
    }
    camera_solve_frustum_bounds(camera, count, points);
}
void camera_frame_players_and_point(void *camera, Vec3 *point)
{
    Vec3 points[10];
    int player = 0;
    int count = 0;
    for (player = 0; player < 4; player++) {
        CameraPlayer *eligible = &player_table[player];
        if (eligible->active) {
            if (eligible->pos.y > stage_floor_height + -400.0f) {
                if (player_table[player].form == 12 || player_table[player].form == 13) {
                    matrix_extract_origin_thunk(player_table[player].model + 40, &points[count]);
                    points[count++].y -= 100.0f;
                    matrix_extract_origin_thunk(player_table[player].model + 40, &points[count]);
                    points[count++].y += 100.0f;
                } else {
                    points[count].x = player_table[player].pos.x;
                    points[count].y = player_table[player].pos.y + -50.0f;
                    points[count].z = player_table[player].pos.z;
                    count++;
                    points[count].x = player_table[player].pos.x;
                    points[count].y = player_table[player].pos.y + 250.0f;
                    points[count].z = player_table[player].pos.z;
                    count++;
                }
            }
        }
    }
    points[count++] = *point;
    camera_solve_frustum_bounds(camera, count, points);
}


extern void camera_approach_angle16(int mode, int *target, int *current, int *start, int *frames,
                                    int duration);
extern void matrix_extract_origin_thunk(void *, Vec3 *);

void camera_track_script_update(CameraSlot *cam)
{
    CameraScript *s = cam->script;
    Vec3 origin;
    int count;
    int n;
    int i;

    cam->eye_offset[0] = s->eye_offset;
    cam->look_offset[0] = s->look_offset;
    cam->distance[0] = s->distance;
    cam->angles[0][0] = s->angles[0];
    cam->angles[0][1] = s->angles[1];
    cam->angles[0][2] = s->angles[2];
    cam->angles[0][3] = s->angles[3];
    cam->angles[0][4] = s->angles[4];
    cam->angles[0][5] = s->angles[5];
    cam->roll[0] = s->angles[2];
    camera_interpolate_scalar_float((s->flags & 0x0f000000) >> 24, &cam->distance[0],
                                    &cam->distance[1], &cam->distance[2], &s->distance_frames,
                                    s->duration);
    camera_approach_angle16((s->flags & 0xf0000000) >> 28, &cam->angles[0][0], &cam->angles[1][0],
                            &cam->angles[2][0], &s->angle_frames[0], s->duration);
    camera_approach_angle16((s->flags & 0xf0000000) >> 28, &cam->angles[0][1], &cam->angles[1][1],
                            &cam->angles[2][1], &s->angle_frames[1], s->duration);
    camera_approach_angle16((s->flags & 0xf0000000) >> 12, &cam->angles[0][2], &cam->angles[1][2],
                            &cam->angles[2][2], &s->angle_frames[2], s->duration);
    camera_approach_angle16((s->flags & 0xf0000000) >> 28, &cam->angles[0][3], &cam->angles[1][3],
                            &cam->angles[2][3], &s->angle_frames[3], s->duration);
    camera_approach_angle16((s->flags & 0xf0000000) >> 28, &cam->angles[0][4], &cam->angles[1][4],
                            &cam->angles[2][4], &s->angle_frames[4], s->duration);
    camera_approach_angle16((s->flags & 0xf0000000) >> 28, &cam->angles[0][5], &cam->angles[1][5],
                            &cam->angles[2][5], &s->angle_frames[5], s->duration);
    camera_interpolate_or_copy_vec3((s->flags & 0xf00) >> 8, &cam->eye_offset[0],
                                    &cam->eye_offset[1], &cam->eye_offset[2], &s->eye_frames,
                                    s->duration);

    switch (s->anchors & 15) {
    case 0:
    default:
        cam->eye[0] = cam->eye_offset[1];
        break;
    case 1:
        cam->eye[0].x = cam->anchor_a->x + cam->eye_offset[1].x;
        cam->eye[0].y = cam->anchor_a->y + cam->eye_offset[1].y;
        cam->eye[0].z = cam->anchor_a->z + cam->eye_offset[1].z;
        break;
    case 2:
        cam->eye[0].x = cam->anchor_b->x + cam->eye_offset[1].x;
        cam->eye[0].y = cam->anchor_b->y + cam->eye_offset[1].y;
        cam->eye[0].z = cam->anchor_b->z + cam->eye_offset[1].z;
        break;
    case 3:
        cam->eye[0].x = (cam->anchor_a->x + cam->anchor_b->x) / 2.0f + cam->eye_offset[1].x;
        cam->eye[0].x = (cam->anchor_a->y + cam->anchor_b->y) / 2.0f + cam->eye_offset[1].y;
        cam->eye[0].z = (cam->anchor_a->z + cam->anchor_b->z) / 2.0f + cam->eye_offset[1].z;
        break;
    case 4:
        cam->eye[0].x = cam->eye[1].x;
        cam->eye[0].y = cam->eye[1].y;
        cam->eye[0].z = cam->eye[1].z;
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 15:
    case 14:
        count = 0;
        cam->eye[0].x = cam->eye[0].y = cam->eye[0].z = 0.0f;
        switch (s->anchors & 15) {
        case 5:
            if (player_table[0].active) {
                cam->eye[0].x += player_table[0].pos.x;
                cam->eye[0].y += player_table[0].pos.y;
                cam->eye[0].z += player_table[0].pos.z;
                count++;
            }
            break;
        case 6:
            if (player_table[1].active) {
                cam->eye[0].x += player_table[1].pos.x;
                cam->eye[0].y += player_table[1].pos.y;
                cam->eye[0].z += player_table[1].pos.z;
                count++;
            }
            break;
        case 7:
            if (player_table[2].active) {
                cam->eye[0].x += player_table[2].pos.x;
                cam->eye[0].y += player_table[2].pos.y;
                cam->eye[0].z += player_table[2].pos.z;
                count++;
            }
            break;
        case 8:
            if (player_table[3].active) {
                cam->eye[0].x += player_table[3].pos.x;
                cam->eye[0].y += player_table[3].pos.y;
                cam->eye[0].z += player_table[3].pos.z;
                count++;
            }
            break;
        case 9:
            if (player_table[0].active) {
                cam->eye[0].x += player_table[0].pos.x;
                cam->eye[0].y += player_table[0].pos.y;
                cam->eye[0].z += player_table[0].pos.z;
                count++;
            }
            if (player_table[1].active) {
                cam->eye[0].x += player_table[1].pos.x;
                cam->eye[0].y += player_table[1].pos.y;
                cam->eye[0].z += player_table[1].pos.z;
                count++;
            }
            break;
        case 10:
            if (player_table[2].active) {
                cam->eye[0].x += player_table[2].pos.x;
                cam->eye[0].y += player_table[2].pos.y;
                cam->eye[0].z += player_table[2].pos.z;
                count++;
            }
            if (player_table[3].active) {
                cam->eye[0].x += player_table[3].pos.x;
                cam->eye[0].y += player_table[3].pos.y;
                cam->eye[0].z += player_table[3].pos.z;
                count++;
            }
            break;
        case 15:
            for (i = 0; i < 4; i++) {
                if (player_table[i].active) {
                    cam->eye[0].x += player_table[i].pos.x;
                    cam->eye[0].y += player_table[i].pos.y;
                    cam->eye[0].z += player_table[i].pos.z;
                    count++;
                }
            }
            break;
        case 14:
            for (i = 0; i < 4; i++) {
                if (player_table[i].active) {
                    matrix_extract_origin_thunk(player_table[i].model + 40, &origin);
                    cam->eye[0].x += origin.x;
                    cam->eye[0].y += origin.y;
                    cam->eye[0].z += origin.z;
                    count++;
                }
            }
            break;
        }
        if (count) {
            cam->eye[0].x /= (float)count;
            cam->eye[0].y /= (float)count;
            cam->eye[0].z /= (float)count;
        }
        cam->eye[0].x += cam->eye_offset[1].x;
        cam->eye[0].y += cam->eye_offset[1].y;
        cam->eye[0].z += cam->eye_offset[1].z;
        break;
    }

    switch (s->anchors & 0xf0) {
    case 0:
    default:
        cam->look[0] = s->look_offset;
        break;
    case 0x10:
        cam->look[0].x = cam->anchor_a->x + s->look_offset.x;
        cam->look[0].y = cam->anchor_a->y + s->look_offset.y;
        cam->look[0].z = cam->anchor_a->z + s->look_offset.z;
        break;
    case 0x20:
        cam->look[0].x = cam->anchor_b->x + s->look_offset.x;
        cam->look[0].y = cam->anchor_b->y + s->look_offset.y;
        cam->look[0].z = cam->anchor_b->z + s->look_offset.z;
        break;
    case 0x30:
        cam->look[0].x = (cam->anchor_a->x + cam->anchor_b->x) / 2.0f + s->look_offset.x;
        cam->look[0].x = (cam->anchor_a->y + cam->anchor_b->y) / 2.0f + s->look_offset.y;
        cam->look[0].z = (cam->anchor_a->z + cam->anchor_b->z) / 2.0f + s->look_offset.z;
        break;
    case 0x40:
        cam->look[0].x = cam->look[1].x;
        cam->look[0].y = cam->look[1].y;
        cam->look[0].z = cam->look[1].z;
        break;
    case 0x50:
    case 0x60:
    case 0x70:
    case 0x80:
    case 0x90:
    case 0xa0:
    case 0xf0:
        n = 0;
        cam->look[0].x = cam->look[0].y = cam->look[0].z = 0.0f;
        switch (s->anchors & 0xf0000) {
        case 0x50:
            if (player_table[0].active) {
                cam->look[0].x += player_table[0].pos.x;
                cam->look[0].y += player_table[0].pos.y;
                cam->look[0].z += player_table[0].pos.z;
                n++;
            }
            break;
        case 0x60:
            if (player_table[1].active) {
                cam->look[0].x += player_table[1].pos.x;
                cam->look[0].y += player_table[1].pos.y;
                cam->look[0].z += player_table[1].pos.z;
                n++;
            }
            break;
        case 0x70:
            if (player_table[2].active) {
                cam->look[0].x += player_table[2].pos.x;
                cam->look[0].y += player_table[2].pos.y;
                cam->look[0].z += player_table[2].pos.z;
                n++;
            }
            break;
        case 0x80:
            if (player_table[3].active) {
                cam->look[0].x += player_table[3].pos.x;
                cam->look[0].y += player_table[3].pos.y;
                cam->look[0].z += player_table[3].pos.z;
                n++;
            }
            break;
        case 0x90:
            if (player_table[0].active) {
                cam->look[0].x += player_table[0].pos.x;
                cam->look[0].y += player_table[0].pos.y;
                cam->look[0].z += player_table[0].pos.z;
                n++;
            }
            if (player_table[1].active) {
                cam->look[0].x += player_table[1].pos.x;
                cam->look[0].y += player_table[1].pos.y;
                cam->look[0].z += player_table[1].pos.z;
                n++;
            }
            break;
        case 0xa0:
            if (player_table[2].active) {
                cam->look[0].x += player_table[2].pos.x;
                cam->look[0].y += player_table[2].pos.y;
                cam->look[0].z += player_table[2].pos.z;
                n++;
            }
            if (player_table[3].active) {
                cam->look[0].x += player_table[3].pos.x;
                cam->look[0].y += player_table[3].pos.y;
                cam->look[0].z += player_table[3].pos.z;
                n++;
            }
            break;
        case 0xf0:
            for (i = 0; i < 4; i++) {
                if (player_table[i].active) {
                    cam->look[0].x += player_table[i].pos.x;
                    cam->look[0].y += player_table[i].pos.y;
                    cam->look[0].z += player_table[i].pos.z;
                    n++;
                }
            }
            break;
        }
        if (n) {
            cam->look[0].x /= (float)n;
            cam->look[0].y /= (float)n;
            cam->look[0].z /= (float)n;
        }
        cam->look[0].x += s->look_offset.x;
        cam->look[0].y += s->look_offset.y;
        cam->look[0].z += s->look_offset.z;
        break;
    }

    switch (s->flags & 15) {
    case 0:
        camera_mode_none_update(cam);
        camera_interpolate_vec3((s->flags & 0xf00000) >> 20, &cam->eye[0], &cam->eye[1],
                                &cam->eye[2], &s->eye_frames, s->duration);
        camera_interpolate_vec3((s->flags & 0xf0000) >> 16, &cam->look[0], &cam->look[1],
                                &cam->look[2], &s->look_frames, s->duration);
        break;
    case 1:
        camera_interpolate_vec3((s->flags & 0xf0000) >> 16, &cam->look[0], &cam->look[1],
                                &cam->look[2], &s->look_frames, s->duration);
        camera_orbit_eye_from_center(cam, &cam->look[1]);
        camera_interpolate_vec3((s->flags & 0xf00000) >> 20, &cam->eye[0], &cam->eye[1],
                                &cam->eye[2], &s->eye_frames, s->duration);
        break;
    case 2:
        camera_interpolate_vec3((s->flags & 0xf00000) >> 20, &cam->eye[0], &cam->eye[1],
                                &cam->eye[2], &s->eye_frames, s->duration);
        camera_orbit_look_from_center(cam, &cam->eye[1]);
        camera_interpolate_vec3((s->flags & 0xf0000) >> 16, &cam->look[0], &cam->look[1],
                                &cam->look[2], &s->look_frames, s->duration);
        break;
    case 3:
        camera_frame_players(cam);
        camera_interpolate_vec3((s->flags & 0xf00000) >> 20, &cam->eye[0], &cam->eye[1],
                                &cam->eye[2], &s->eye_frames, s->duration);
        camera_interpolate_vec3((s->flags & 0xf0000) >> 16, &cam->look[0], &cam->look[1],
                                &cam->look[2], &s->look_frames, s->duration);
        break;
    case 4:
        camera_orbit_eye_from_center(cam, &cam->look[0]);
        camera_interpolate_vec3((s->flags & 0xf00000) >> 20, &cam->eye[0], &cam->eye[1],
                                &cam->eye[2], &s->eye_frames, s->duration);
        camera_interpolate_vec3((s->flags & 0xf0000) >> 16, &cam->look[0], &cam->look[1],
                                &cam->look[2], &s->look_frames, s->duration);
        break;
    case 5:
        camera_orbit_look_from_center(cam, &cam->eye[0]);
        camera_interpolate_vec3((s->flags & 0xf00000) >> 20, &cam->eye[0], &cam->eye[1],
                                &cam->eye[2], &s->eye_frames, s->duration);
        camera_interpolate_vec3((s->flags & 0xf0000) >> 16, &cam->look[0], &cam->look[1],
                                &cam->look[2], &s->look_frames, s->duration);
        break;
    case 6:
        camera_frame_players_and_point(cam, &cam->eye[0]);
        camera_interpolate_vec3((s->flags & 0xf00000) >> 20, &cam->eye[0], &cam->eye[1],
                                &cam->eye[2], &s->eye_frames, s->duration);
        camera_interpolate_vec3((s->flags & 0xf0000) >> 16, &cam->look[0], &cam->look[1],
                                &cam->look[2], &s->look_frames, s->duration);
        break;
    }
    camera_interpolate_angle16((s->flags & 0xf000) >> 12, &s->angles[2], &cam->roll[1],
                               &cam->roll[2], &s->angle_frames[2], s->duration);
}

void camera_script_idle_hook(void)
{
}

void camera_script_update_dispatch(CameraSlot *cam)
{
    CameraScript *s = cam->script;

    switch (s->flags & 0xf0) {
    case 0x10:
        camera_track_script_update(cam);
        break;
    case 0:
        camera_script_idle_hook();
        break;
    }
}
