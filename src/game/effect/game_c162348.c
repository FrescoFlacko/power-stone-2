/* @unit 0c162348-0c162488 @fill 00 */
#include "ps2_math.h"
typedef struct {
    signed char kind, player;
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
    char pad4[756];
} Player;
extern Player player_camera_headings[];
float math_sin_angle16(int);
int rand(void);
float math_cos_angle16(int);
void object_destroy_and_unlink(Object *);
void effect_owner_position_sway_tick(Object *e)
{
    float radius;
    e->scale.x = 4.0f + 0.5f * math_sin_angle16((e->timer % 20) * 1820);
    e->scale.z = e->scale.y = e->scale.x;
    radius = math_sin_angle16(e->angle) * 4.5f;
    e->angle += (int)((float)(rand() % 5 + 4) * 65536.0f / 360.0f);
    e->position.x += radius * math_sin_angle16(player_camera_headings[e->player].angle + 0x4000);
    e->position.z += radius * math_cos_angle16(player_camera_headings[e->player].angle + 0x4000);
    e->position.y += 2.5f;
    switch (e->state) {
    case 0:
        if (--e->timer <= 0)
            ++e->state;
        break;
    case 1:
        object_destroy_and_unlink(e);
        break;
    }
}
