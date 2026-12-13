/* @unit 0c03ec14-0c03ee04 @fill 00 */
#include "ps2_math.h"
#include "ps2_camera.h"
typedef struct {
    unsigned char active, mode;
    char pad2[2];
    Vec3 direction;
    char pad16[4];
    float height;
    char pad24[8];
    Vec3 base;
    float strength, fade, weight;
    char pad56[8];
    Vec3 intensity;
} CameraLight;
extern CameraSlot camera_slots[];
extern void vector3_subtract(Vec3 *, const Vec3 *, const Vec3 *);
extern float vector3_normalize_and_get_length(Vec3 *);
extern signed char debug_camera_selected;
extern int render_light_fade_timer;
extern float render_light_fade_factor;
#define MODE debug_camera_selected
extern CameraLight stage_light_profiles[];
#define LIGHTS stage_light_profiles
#define TIMER render_light_fade_timer
#define AMBIENT render_light_fade_factor

void camera_light_update_view_direction(CameraLight *light, int index)
{
    Vec3 eye, target;
    Vec3 *direction;
    light->strength = 1.0f;
    direction = &light->direction;
    eye = camera_slots[index].look[1];
    target = camera_slots[index].eye[1];
    vector3_subtract(direction, &eye, &target);
    vector3_normalize_and_get_length(&light->direction);
    direction->y += light->height;
    vector3_normalize_and_get_length(&light->direction);
}

void camera_light_update_intensities(void)
{
    int mode = MODE;
    int i;
    register CameraLight *light;
    CameraLight *other;
    register int count = 8;
    i = 0;
    light = LIGHTS;
    do {
        if (light->active) {
            switch (light->mode) {
            case 1:
                camera_light_update_view_direction(light, mode);
                break;
            case 0:
                break;
            }
        }
        light->weight = light->strength * light->fade;
        ++light;
        if (++i >= count)
            break;
    } while (1);
    {
        register CameraLight *pair;
        register int j;
        pair = LIGHTS;
        for (i = 0;;) {
            if (pair->active) {
                for (j = 0; j < count; j++) {
                    if (i == j)
                        continue;
                    other = &LIGHTS[j];
                    if (other->active && pair->weight > other->weight && pair->weight != 0.0f)
                        other->weight /= pair->weight;
                }
            }
            ++pair;
            if (++i >= count)
                break;
        }
    }
    {
        int remaining;
        light = LIGHTS;
        remaining = count;
        do {
            if (light->active) {
                light->intensity.x = light->base.x * light->weight;
                light->intensity.y = light->base.y * light->weight;
                light->intensity.z = light->base.z * light->weight;
            }
            light++;
        } while (--remaining != 0);
    }
    if (TIMER != 0) {
        register float ambient;
        TIMER--;
        ambient = AMBIENT;
        if (TIMER < 30) {
            float scale;
            light = LIGHTS;
            scale = (float)(30 - TIMER) / 30.0f;
            light->intensity.x = ambient + light->intensity.x * scale;
            if (light->intensity.x > 1.0f)
                light->intensity.x = 1.0f;
            if ((light->intensity.y = AMBIENT + light->intensity.y * scale) > 1.0f)
                light->intensity.y = 1.0f;
            if ((light->intensity.z = AMBIENT + light->intensity.z * scale) > 1.0f)
                light->intensity.z = 1.0f;
        } else {
            light->intensity.x = ambient;
            light->intensity.y = AMBIENT;
            light->intensity.z = AMBIENT;
        }
    }
}
