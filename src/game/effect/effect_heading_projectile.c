/* @unit 0c1689ec-0c168b14 @fill 00 @poolalign 4 */
#include "ps2_math.h"
typedef struct Effect {
    char pad[20];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    int rotation[3];
    Vec3 scale, velocity;
    char pad88[80];
    signed char visible, kind;
    short pad170, flags;
    char pad174[22];
    void *model;
    char pad200[105];
    signed char hit;
    char pad306[722];
    int contact;
} Effect;
extern Vec3 effect_heading_projectile_zero_scale, effect_heading_projectile_unit_scale;
extern int effect_model_bank;
extern float math_sin_angle16(int), math_cos_angle16(int);
extern void model_bank_bind_single_part(void *, int, int, int),
    smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float),
    interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int), vector3_add(Vec3 *, Vec3 *, Vec3 *),
    object_destroy_and_unlink(Effect *);
void effect_heading_projectile_tick(Effect *p)
{
    switch (p->state) {
    case 0:
        p->state++;
        p->visible = 1;
        p->flags = 31;
        p->kind = 33;
        p->scale = effect_heading_projectile_zero_scale;
        p->velocity.x = math_sin_angle16(p->rotation[1]) * 10.0f;
        p->velocity.y = 0.0f;
        p->velocity.z = math_cos_angle16(p->rotation[1]) * 10.0f;
        model_bank_bind_single_part(p->model, 0, 49, effect_model_bank);
    case 1:
        if (p->hit || p->contact) {
            smoke_puff_spawn_rgb_single(&p->position, 1.0f, 1.0f, 1.0f, 1.0f);
            goto done;
        }
        interp_vec3_linear(&p->scale, &effect_heading_projectile_unit_scale,
                           &effect_heading_projectile_zero_scale, p->timer, 60, 0);
        vector3_add(&p->position, &p->position, &p->velocity);
        if (++p->timer > 60) {
        done:
            p->state = 2;
            return;
        }
        break;
    case 2:
        object_destroy_and_unlink(p);
        break;
    }
}
