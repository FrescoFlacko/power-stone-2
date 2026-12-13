/* @unit 0c164fa8-0c165188 @fill 00 */
#include "ps2_math.h"
extern Vec3 effect_tilt_zero_vector;
extern void effect_tick_spinning_tilt_emitter(int);
extern void actor_select_default_animation(int, int);
extern void collision_body_config_set(int, int, int, int, int, int, int, int);
extern void vector3_subtract(int, int, int);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);
extern void matrix_load_extension_identity(void);
extern void matrix_rotate_xz_by_angle(int);
extern void matrix_rotate_x_axis(int);
extern void matrix_transform_point_xyz(int, int);
extern float vector3_length(int);

typedef struct Projectile Projectile;
extern Projectile *object_create_with_initializer(int, int, int);
struct Projectile {
    char tag;
    signed char source;
    char pad02[2];
    void (*update)(int);
    char pad08[22];
    short timer;
    char pad20[8];
    Vec3 position;
    int pitch, yaw;
    char pad3c[16];
    Vec3 velocity;
};

void effect_spawn_aimed_tilt_shot(int idx, Vec3 *to, Vec3 *from)
{
    Projectile *projectile;
    int angle;
    float len;
    Vec3 delta, velocity;

    if ((projectile = object_create_with_initializer(5, 0, 2)) == 0)
        return;
    projectile->source = idx;
    projectile->update = effect_tick_spinning_tilt_emitter;
    actor_select_default_animation((int)projectile, 116);
    collision_body_config_set((int)projectile, 3, 9, 0, 256, ~(1 << idx), 0, 240);
    projectile->position = *from;
    vector3_subtract((int)&delta, (int)to, (int)from);
    if (delta.z == 0.0f)
        delta.z = 1e-6f;
    angle = math_atan2_angle16(delta.x, delta.z) & 0xffff;
    if (angle - projectile->yaw > 0x8000)
        angle -= 0x10000;
    if (angle - projectile->yaw < -0x8000)
        angle += 0x10000;
    projectile->yaw += angle - projectile->yaw;
    projectile->yaw &= 0xffff;
    len = math_signed_sqrt(delta.x * delta.x + delta.z * delta.z);
    if (len == 0.0f)
        len = 1e-6f;
    angle = math_atan2_angle16(-delta.y, len) & 0xffff;
    if (angle - projectile->pitch > 0x8000)
        angle -= 0x10000;
    if (angle - projectile->pitch < -0x8000)
        angle += 0x10000;
    projectile->pitch += angle - projectile->pitch;
    projectile->pitch &= 0xffff;
    matrix_load_extension_identity();
    velocity = effect_tilt_zero_vector;
    velocity.z = 5.0f;
    matrix_rotate_xz_by_angle(projectile->yaw);
    matrix_rotate_x_axis(projectile->pitch);
    matrix_transform_point_xyz((int)&velocity, (int)&projectile->velocity);
    projectile->pitch += 0x4000;
    projectile->pitch &= 0xffff;
    len = vector3_length((int)&delta);
    len /= 5.0f;
    projectile->timer = (int)len;
}

void effect_spawn_byte_indexed_tilt_shot(signed char index, Vec3 *to, Vec3 *from)
{
    effect_spawn_aimed_tilt_shot(index, to, from);
}
