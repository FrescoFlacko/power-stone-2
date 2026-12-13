/* @unit 0c05846c-0c0588bc @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    int x, y, rotation, matrix;
} MatrixEntry;
typedef struct {
    char p[40];
    Vec3 origin;
    int xrotation, yrotation;
    char p1[16];
    Vec3 position;
} Actor;
extern Vec3 actor_elevated_offset_base;
void debug_text_set_cursor(int, int);
void debug_text_draw_string(int);
void debug_text_set_color(int);
void matrix_load_extension_identity(void);
void matrix_rotate_xz_by_angle(int);
void matrix_rotate_x_axis(int);
void matrix_transform_point_xyz(Vec3 *, Vec3 *);
void matrix_extract_translation_vec3(int, int);
int math_atan2_angle16(float, float);
float math_signed_sqrt(float);
void matrix_place_scaled_xy(int matrix, float x, float y);
void matrix_extract_origin_thunk(int a, int b);
void heading_clamp_signed_bounds(int sign, int *heading, int upper, int lower);
void matrix_place_rotated_xy(int matrix, int x, int y, int rotation);
void matrix_place_entry_batch(MatrixEntry *entry, int count);
void actor_transform_elevated_offset(Actor *actor, float height);
void actor_track_target_yaw_pitch(Actor *object, Vec3 *target, int limit, float speed);
int actor_compute_target_pitch(Actor *object, Vec3 *target);
void actor_step_yaw_toward_target(Actor *object, Vec3 *target, float height, int limit);
void float_remap_int_range(float *out, int end, int start, float high, float low, float value);
void heading_step_toward_angle(int *out, int angle, int center, int limit);

void matrix_place_scaled_xy(int matrix, float x, float y)
{
    debug_text_set_cursor((int)x / 8, (int)y / 8);
    debug_text_draw_string(matrix);
}
void matrix_extract_origin_thunk(int a, int b)
{
    matrix_extract_translation_vec3(a, b);
}
void heading_clamp_signed_bounds(int sign, int *heading, int upper, int lower)
{
    int angle = (unsigned short)*heading;
    if (sign >= 0) {
        if (angle > upper && angle < 32768)
            angle = upper;
        else if (angle < lower && angle > 32768)
            angle = lower;
    } else {
        if (angle < lower && angle > 32768)
            angle = lower;
        else if (angle > upper && angle < 32768)
            angle = upper;
    }
    *heading = angle;
}
void matrix_place_rotated_xy(int matrix, int x, int y, int rotation)
{
    debug_text_set_cursor(x, y);
    debug_text_set_color(rotation);
    debug_text_draw_string(matrix);
}
void matrix_place_entry_batch(MatrixEntry *entry, int count)
{
    int i;
    for (i = 0; i < count; ++i, ++entry)
        matrix_place_rotated_xy(entry->matrix, entry->x, entry->y, entry->rotation);
}
void actor_transform_elevated_offset(Actor *actor, float height)
{
    Vec3 offset;
    offset = actor_elevated_offset_base;
    offset.z = height;
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(actor->yrotation);
    matrix_rotate_x_axis(actor->xrotation);
    matrix_transform_point_xyz(&offset, &actor->position);
}
void actor_track_target_yaw_pitch(Actor *object, Vec3 *target, int limit, float speed)
{
    Vec3 delta;
    float horizontal, z;
    int angle, diff, mask;
    delta.x = target->x - object->origin.x;
    delta.y = target->y - object->origin.y;
    delta.z = target->z - object->origin.z;
    if (delta.z == 0.0f)
        delta.z = 0.000001f;
    mask = 65535;
    angle = math_atan2_angle16(delta.x, delta.z) & mask;
    if (angle - object->yrotation > 32768)
        angle -= 65536;
    if (angle - object->yrotation < -32768)
        angle += 65536;
    diff = angle - object->yrotation;
    if (diff < limit || diff > -limit)
        object->yrotation += (angle - object->yrotation) / 10;
    else
        object->yrotation += angle - object->yrotation >= 0 ? limit : -limit;
    object->yrotation &= mask;
    horizontal = math_signed_sqrt(delta.x * delta.x + (z = delta.z, z * z));
    if (horizontal == 0.0f)
        horizontal = 0.000001f;
    angle = math_atan2_angle16(-delta.y, horizontal) & mask;
    if (angle - object->xrotation > 32768)
        angle -= 65536;
    if (angle - object->xrotation < -32768)
        angle += 65536;
    diff = angle - object->yrotation;
    if (diff < limit || diff > -limit)
        object->xrotation += (angle - object->xrotation) / 10;
    else
        object->xrotation += angle - object->xrotation >= 0 ? limit : -limit;
    object->xrotation &= mask;
    actor_transform_elevated_offset(object, speed);
}
int actor_compute_target_pitch(Actor *object, Vec3 *target)
{
    Vec3 delta;
    float horizontal;
    int angle;

    delta.x = target->x - object->origin.x;
    delta.y = target->y - object->origin.y;
    delta.z = target->z - object->origin.z;
    horizontal = math_signed_sqrt(delta.x * delta.x + delta.z * delta.z);
    if (horizontal == 0.0f)
        horizontal = 0.000001f;
    angle = math_atan2_angle16(-delta.y, horizontal) & 65535;
    return angle;
}
void actor_step_yaw_toward_target(Actor *object, Vec3 *target, float height, int limit)
{
    Vec3 delta;
    int angle;

    delta.x = target->x - object->origin.x;
    delta.y = target->y - object->origin.y;
    if ((delta.z = target->z - object->origin.z) == 0.0f)
        delta.z = 0.000001f;
    angle = math_atan2_angle16(delta.x, delta.z) & 65535;
    if (angle - object->yrotation > 32768)
        angle -= 65536;
    if (angle - object->yrotation < -32768)
        angle += 65536;
    object->yrotation += angle - object->yrotation >= 0 ? limit : -limit;
    object->yrotation &= 65535;
    actor_transform_elevated_offset(object, height);
}
void float_remap_int_range(float *out, int end, int start, float high, float low, float value)
{
    high -= low;
    value -= (float)start;
    value *= high;
    value /= (float)end - (float)start;
    value += low;
    *out = value;
}
void heading_step_toward_angle(int *out, int angle, int center, int limit)
{
    int diff, step;
    angle = (unsigned short)angle;
    center = (unsigned short)center;
    limit &= 32767;
    if (angle - center > 32768)
        angle -= 65536;
    if (angle - center < -32768)
        angle += 65536;
    if ((diff = angle - center) < limit && diff > -limit)
        center = angle;
    else
        center += angle - center >= 0 ? limit : -limit;
    {
        int wrapped = (unsigned short)center;
        *out = wrapped;
    }
}
