/* @unit 0c157790-0c157938 @fill 00 */
#include "ps2_math.h"

typedef struct {
    char visible;
    char pad01[5];
    short style;
    char pad08[12];
    Vec4 base;
    char pad24[72];
    Vec3 position;
    char pad78[8];
    int heading;
    Vec3 scale;
} Part;

typedef struct {
    char pad00[20];
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[34];
    Vec3 scale;
    char pad4c[0x5c];
    char visible, layer;
    char padaa[2];
    short flags;
    char padae[0x16];
    Part *parts[1];
} Effect;

typedef struct {
    Vec3 effect[2], part[2];
} Scales;

#define PRESETS (effect_aligned_scale_grow_presets)
extern const Vec4 effect_aligned_scale_grow_zero_color, effect_aligned_scale_grow_white_color;
extern int effect_model_bank;

extern void object_destroy_and_unlink(Effect *);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern int math_atan2_angle16(float, float);
extern void interp_vec3_linear(Vec3 *, const Vec3 *, const Vec3 *, int, int, int);
extern void interp_float4_linear(Vec4 *, const Vec4 *, const Vec4 *, int, int, int);

extern const Scales effect_aligned_scale_grow_presets[];

void effect_aligned_scale_grow_tick(Effect *effect)
{
    const Scales *scales = PRESETS;
    Vec3 position;

    switch (effect->phase) {
    case 0:
        effect->phase++;
        position = effect->parts[0]->position;
        model_bank_bind_single_part(effect->parts[0], 2, 20, effect_model_bank);
        effect->parts[0]->position = position;
        effect->visible = 1;
        effect->flags = 63;
        effect->layer = 33;
        effect->scale = scales->effect[0];
        effect->parts[0]->visible = 1;
        effect->parts[0]->style = 543;
        effect->parts[0]->scale = scales->part[0];
        effect->parts[0]->base = effect_aligned_scale_grow_zero_color;
        effect->parts[0]->heading =
            (math_atan2_angle16(effect->parts[0]->position.y, effect->parts[0]->position.x) -
             16384) &
            65535;
        break;
    case 1: {
        const Vec3 *start = scales->effect;
        int end = 20;
        if (effect->timer <= end)
            interp_vec3_linear(&effect->scale, start + 1, start, effect->timer, 20, 0);
        if (effect->timer <= end)
            interp_vec3_linear(&effect->parts[0]->scale, &scales->part[1], &scales->effect[2],
                               effect->timer, 20, 0);
        if (effect->timer <= 4)
            interp_float4_linear(&effect->parts[0]->base, &effect_aligned_scale_grow_white_color,
                                 &effect_aligned_scale_grow_zero_color, effect->timer, 4, 0);
        if (++effect->timer > end)
            effect->phase++;
        break;
    }
    default:
        object_destroy_and_unlink(effect);
        break;
    }
}
