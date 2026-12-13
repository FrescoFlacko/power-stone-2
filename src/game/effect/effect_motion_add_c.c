/* @unit 0c15173c-0c151904 @fill 00 */
#include "ps2_math.h"
/* A growing, fading effect: spawn, integrate scale motion, and run its two phases. */
typedef struct {
    signed char flag;
    char pad01[5];
    short timer;
    char pad08[12];
    float alpha;
} EffectModel;
typedef struct Effect {
    signed char tag, player;
    char pad02[2];
    void (*update)(struct Effect *);
    char pad08[12];
    signed char state;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 pos;
    int rot_x, rot_y, rot_z;
    float x, y, z, vx, vy, vz, ax, ay, az;
    char pad64[0xa8 - 0x64];
    signed char visible;
    signed char draw_mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    EffectModel *model;
} Effect;

extern int effect_model_bank;
Effect *object_create_with_initializer(int, int, int);
int model_bank_bind_single_part(EffectModel *, int, int, int);
void object_destroy_and_unlink(Effect *);
void effect_growing_burst_tick(Effect *);

void effect_spawn_growing_burst(Vec3 *pos, int angle)
{
    Effect *e;

    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->player = -1;
        e->update = effect_growing_burst_tick;
        e->visible = 1;
        e->flags = 31;
        e->draw_mode = 1;
        e->pos = *pos;
        e->rot_x = e->rot_z = 0;
        e->rot_y = angle;
        model_bank_bind_single_part(e->model, 0, 11, effect_model_bank);
        e->model->flag = 1;
        e->model->timer = 15;
    }
}

void effect_motion_integrate(Effect *p)
{
    p->x += p->vx;
    p->y += p->vy;
    p->z += p->vz;
    p->vx += p->ax;
    p->vy += p->ay;
    p->vz += p->az;
}

void effect_growing_burst_tick(Effect *e)
{
    float zero = 0.0f;

    switch (e->state) {
    case 0:
        e->state++;
        e->timer = 15;
        e->x = e->y = e->z = 1.0f;
        e->vx = e->vy = 0.3f;
        e->vz = zero;
        e->ax = e->ay = -0.02f;
        e->az = zero;
        e->model->alpha = 1.0f;
    case 1:
        effect_motion_integrate(e);
        if (!(e->vx > 0.0f)) {
            e->vx = zero;
            e->ax = zero;
        }
        if (!(e->vy > 0.0f)) {
            e->vy = zero;
            e->ay = zero;
        }
        if (!(e->vz > 0.0f)) {
            e->vz = zero;
            e->az = zero;
        }
        e->model->alpha += -0.06666667f;
        if (--e->timer == 0) {
            e->state++;
            e->model->alpha = zero;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
