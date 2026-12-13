/* @unit 0c160c7c-0c160dac @fill 00 */
#include "ps2_math.h"
typedef struct Object {
    signed char pad0, kind;
    char pad2[2];
    void (*update)(struct Object *, int, int, int);
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 pos, angle, scale;
    char pad76[92];
    signed char active;
    char pad169[3];
    unsigned short flags;
    char pad174[2];
    Vec4 color;
    char pad192[4];
    int model;
} Object;
extern int effect_model_bank;
extern Vec4 effect_flash_scale_fade_white;
extern Vec3 effect_flash_scale_fade_scales[2];
extern Vec4 effect_flash_scale_fade_colors[2];
void object_destroy_and_unlink(Object *);
int interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
void interp_float4_linear(Vec4 *, Vec4 *, Vec4 *, int, int, int);
int model_bank_bind_single_part(int, int, int, int);
Object *object_create_with_initializer(int, int, int);

void effect_flash_scale_fade_tick(Object *p, int a5, int a6, int a7)
{
    switch (p->state) {
    case 0:
        p->state++;
        model_bank_bind_single_part(p->model, 1, 0x29, effect_model_bank);
        p->active = 1;
        p->flags = 0x21f;
        p->color = effect_flash_scale_fade_white;
        break;
    case 1:
        if (p->timer <= 8)
            interp_vec3_linear(&p->scale, effect_flash_scale_fade_scales + 1,
                               effect_flash_scale_fade_scales, p->timer, 8, 0);
        if (p->timer >= 8)
            interp_float4_linear(&p->color, effect_flash_scale_fade_colors + 1,
                                 effect_flash_scale_fade_colors, p->timer, 24, 8);
        if (++p->timer > 24)
            p->state++;
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}

void effect_spawn_flash_scale_fade(int a4, Vec3 *pos, Vec3 *angle)
{
    Object *p;
    if ((p = object_create_with_initializer(5, 0, 1)) != 0) {
        p->kind = -1;
        p->update = effect_flash_scale_fade_tick;
        p->pos = *pos;
        p->angle = *angle;
    }
}
