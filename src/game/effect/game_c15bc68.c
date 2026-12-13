/* @unit 0c15bc68-0c15bd90 @fill 00 */
#include "ps2_math.h"
typedef struct Object {
    signed char flags, id;
    char pad2[18];
    signed char state;
    char pad21[7];
    short timer, angle;
    char pad32[8];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
} Object;
typedef struct {
    int angle;
    char pad[756];
} Entry;
extern Entry player_camera_headings[];
extern void _modls(void);
extern float math_sin_angle16(int);
extern int rand(void);
extern float math_cos_angle16(int);
extern void object_destroy_and_unlink(Object *);

void particle_effect_tick_rising_sway(Object *e)
{
    float s;
    if (e->scale.x < 1.0f) {
        e->scale.x += 0.04f;
        e->scale.z = e->scale.y = e->scale.x;
    }
    s = math_sin_angle16(e->angle) * 4.5f;
    e->angle += (int)((float)(rand() % 5 + 6) * 65536.0f / 360.0f);
    e->position.x += math_sin_angle16(player_camera_headings[e->id].angle + 0x4000) * s;
    e->position.z += math_cos_angle16(player_camera_headings[e->id].angle + 0x4000) * s;
    e->position.y += 2.5f;
    switch (e->state) {
    case 0:
        if (--e->timer <= 0)
            e->state++;
        break;
    case 1:
        object_destroy_and_unlink(e);
        break;
    }
}
