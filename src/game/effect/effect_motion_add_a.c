/* @unit 0c150a58-0c150c68 @fill 00 */
#include "ps2_math.h"
typedef struct {
    signed char active;
} Node;
typedef struct Motion Motion;
struct Motion {
    char pad0;
    signed char owner;
    char pad2[2];
    void (*callback)(Motion *);
    char pad8[12];
    signed char state;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    int spin_x, spin_y, spin_z;
    float x, y, z, vx, vy, vz, ax, ay, az;
    char pad64[0xa8 - 0x64];
    signed char visible;
    signed char layer;
    char padaa[2];
    unsigned short flags;
    char padae[2];
    float alpha;
    char padb4[0xc4 - 0xb4];
    Node *node;
};
extern void object_destroy_and_unlink(Motion *);
extern Motion *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Node *, int, int, int);

void effect_scale_motion_integrate(Motion *p)
{
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
    p->vx += p->ax;
    p->vy += p->ay;
    p->vz += p->az;
}

void effect_pop_shrink_fade_tick(Motion *p)
{
    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 1;
        p->node->active = 1;
        p->timer = 30;
        p->z = 1.0f;
        p->y = 1.0f;
        p->x = 1.0f;
        p->vx = p->vy = p->vz = 0.5f;
        p->az = 0.0f;
        p->ay = 0.0f;
        p->ax = 0.0f;
    case 1:
        effect_scale_motion_integrate(p);
        if (--p->timer == 28) {
            p->state++;
            p->vx = 0.15f;
            p->vy = 0.0f;
            p->vz = 0.15f;
            p->ax = -0.02f;
            p->ay = -0.004f;
            p->az = -0.02f;
            p->flags |= 0x400;
            p->alpha = 1.0f;
        }
        break;
    case 2:
        effect_scale_motion_integrate(p);
        if (!(p->vx > 0.0f)) {
            p->vx = 0.0f;
            p->ax = 0.0f;
        }
        if (!(p->vz > 0.0f)) {
            p->vz = 0.0f;
            p->az = 0.0f;
        }
        if (!(p->y > 0.0f)) {
            p->y = 0.0f;
            p->vy = 0.0f;
            p->ay = 0.0f;
        }
        p->alpha += -0.0357142873f;
        if (--p->timer == 0) {
            p->state++;
            p->alpha = 0.0f;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}

extern int effect_model_bank;

void effect_spawn_pop_shrink(Vec3 *position, int spin)
{
    Motion *p;
    if ((p = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_part_origin(p->node, 0, 12, effect_model_bank);
        p->owner = -1;
        p->callback = effect_pop_shrink_fade_tick;
        p->flags = 31;
        p->layer = 33;
        p->position = *position;
        p->spin_x = p->spin_z = 0;
        p->spin_y = spin;
    }
}
