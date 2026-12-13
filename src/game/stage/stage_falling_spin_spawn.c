/* @unit 0c0e294c-0c0e2a8c @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct Effect {
    char pad0;
    signed char lifetime;
    char pad2[2];
    void (*tick)(struct Effect *);
    char pad8[32];
    Vec3 position;
    char pad34[4];
    int angle;
    char pad3c[4];
    Vec3 scale, velocity;
    char pad58[81];
    unsigned char material;
    char padaa[2];
    short render_mode;
} Effect;
typedef struct {
    int model;
    float scale, height;
} Fragment;
extern const Fragment stage_falling_spin_fragments[6];
#define fragments stage_falling_spin_fragments

extern void stage_falling_spin_tick(Effect *);
extern int common_model_bank;
extern int rand(void);
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Effect *, int, int);
extern float math_cos_angle16(int), math_sin_angle16(int);

void stage_falling_spin_spawn(const Vec3 *position)
{
    const Fragment *p = fragments;
    int i, angle;
    Effect *effect;
    rand();
    angle = -(int)(((float)(rand() % 30) * 65536.0f) / 360.0f);
    for (i = 0; i < 6; i++) {
        if ((effect = object_create_with_initializer(
                 5, 0, model_bank_get_part_count(p[i].model, common_model_bank))) != 0) {
            model_bank_bind_object_parts(effect, p[i].model, common_model_bank);
            effect->tick = stage_falling_spin_tick;
            effect->lifetime = -1;
            effect->render_mode = 31;
            effect->material = 33;
            effect->scale.x = effect->scale.y = effect->scale.z = p[i].scale;
            effect->position = *position;
            effect->position.y += p[i].height;
            effect->velocity.x = math_cos_angle16(angle) * 6.0f;
            effect->velocity.z = math_sin_angle16(angle) * 6.0f;
            effect->velocity.y = 16.0f;
            effect->angle = angle;
            angle += 1820;
        }
    }
    if (0U)
        effect->lifetime = -1;
}
