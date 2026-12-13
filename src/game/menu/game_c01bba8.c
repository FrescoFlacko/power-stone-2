/* @unit 0c01bba8-0c01bd78 @fill 00 */
#include "ps2_math.h"
typedef struct {
    char p0[2];
    signed char kind;
    char p3[17];
    signed char state;
    char p21[7];
    short timer;
    char p30[10];
    float x, y, z;
    char p52[12];
    float sx, sy, sz, dx, dy;
    char p84[88];
    unsigned short flags;
} Object;
typedef Vec2 Pair;
extern const Vec2 rank_result_logo_velocities[];
float math_cos_angle16(int);
float math_sin_angle16(int);
void menu_sprite_release(Object *);
void rank_result_banner_pop_tick(Object *p)
{
    switch (p->state) {
    case 0:
        p->state++;
        p->timer = 16;
        p->flags |= 16;
        p->sx = p->sy = 0.0f;
        p->sz = 1.0f;
        p->dx = rank_result_logo_velocities[p->kind].x;
        p->dy = rank_result_logo_velocities[p->kind].y;
        p->x = -10.0f + p->dx * p->sx;
        p->y = -0.0f + p->dy * p->sy;
        p->z = 5.0f;
    case 1:
        p->timer--;
        p->sx = math_cos_angle16(p->timer * 1024) * 2.0f;
        p->sy = math_cos_angle16(p->timer * 1024) * 2.0f;
        p->x = -10.0f + p->dx * p->sx;
        p->y = -0.0f + p->dy * p->sy;
        if (p->timer)
            break;
        p->state++;
        p->sy = 2.0f;
        p->sx = 2.0f;
        p->x = -10.0f + p->dx * p->sx;
        p->y = -0.0f + p->dy * p->sy;
        p->timer = 96;
    case 2:
        p->timer--;
        p->sx = 2.0f + 0.1f * math_sin_angle16(p->timer * 1024);
        p->sy = 2.0f + 0.1f * math_sin_angle16(p->timer * 1024);
        p->x = -10.0f + p->dx * p->sx;
        p->y = -0.0f + p->dy * p->sy;
        if (p->timer)
            break;
        p->state++;
    case 3:
        menu_sprite_release(p);
        break;
    }
}
