/* @unit 0c0dc244-0c0dc2d0 @fill 00 */
#include "ps2_math.h"
typedef Ang3 Rotation;
typedef struct Effect {
    char pad;
    signed char group;
    char pad2[2];
    void (*update)(void);
    char pad8[0x28 - 8];
    Vec3 position;
    Rotation angle;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    unsigned char visible;
    char pada9[3];
    unsigned short flags;
    char padae[0x12a - 0xae];
    short x, y, z;
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern void object_default_transform_noop(void);
extern void collision_body_config_set(int, int, int, int, int, int, int, int);

void object_create_default_transform(void)
{
    Effect *e;
    if ((e = object_create_with_initializer(2, 0, 0)) == 0)
        return;
    e->update = object_default_transform_noop;
    e->group = -1;
    e->flags = 15;
    e->visible = 0;
    e->position.x = e->position.y = e->position.z = 0.0f;
    e->angle.x = e->angle.y = e->angle.z = 0;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    collision_body_config_set((int)e, 2, 14, 1, 16, 0, 0, 0);
    e->z = -1;
    e->y = 0;
    e->x = 0;
}
