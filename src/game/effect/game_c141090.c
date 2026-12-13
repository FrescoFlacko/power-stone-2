/* @unit 0c141090-0c141358 @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef Ang3 Angles;


typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state;
    char pad15[7];
    short timer, radius, spin;
    char pad22[6];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    float accel;
    char pad5c[0xa8 - 0x5c];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float fade;
    Vec3 tint;
    char padc0[4];
    EffectModel *models[16];
    char pad104[0x131 - 0x104];
    char hit;
    char pad132[0x404 - 0x132];
    int collision;
    char pad408[0x3715 - 0x408];
    signed char action;
} Object;

#define OWNER_ACTION(o) ((o)->action)
extern void object_destroy_and_unlink(Object *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

#define HALO_ORBIT(e)                                                                      \
    do {                                                                                   \
        (e)->position.x = (e)->owner->position.x +                                         \
                          (float)(e)->radius * math_cos_angle16(0x8000 - (e)->rotation.y); \
        (e)->position.y = (e)->owner->position.y + 100.0f;                                 \
        (e)->position.z = (e)->owner->position.z +                                         \
                          (float)(e)->radius * math_sin_angle16(0x8000 - (e)->rotation.y); \
        (e)->rotation.x = 0;                                                               \
        (e)->rotation.y += (e)->spin;                                                      \
        (e)->rotation.z = 0;                                                               \
        ++(e)->spin;                                                                       \
        if ((e)->spin > 1024)                                                              \
            (e)->spin = 1024;                                                              \
    } while (0)


/* manual: orbit the owner during action 26, widen and spin up, then fade the halo in and out. */
void effect_tick_orbiting_halo_pillar(Object *e)
{
    if (OWNER_ACTION(e->owner) != 26) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->state) {
    case 0:
        e->rotation.y = e->variant * 10922;
        e->timer = 100;
        e->radius = 40;
        e->spin = 512;
        ++e->state;
        /* fall through */
    case 1:
        HALO_ORBIT(e);
        if (e->radius < 240)
            e->radius += 5;
        if (--e->timer == 0) {
            e->timer = 110;
            ++e->state;
        }
        break;
    case 2:
        HALO_ORBIT(e);
        if (1.0f > e->models[1]->alpha) {
            e->models[1]->alpha = e->models[2]->color.x = e->models[2]->color.y =
                e->models[2]->color.z += (1.0f / 30.0f);
        }
        if (--e->timer == 0) {
            e->models[0]->flags = 1055;
            e->models[0]->alpha = 1.0f;
            e->timer = 30;
            ++e->state;
        }
        break;
    case 3:
        HALO_ORBIT(e);
        if (e->models[0]->alpha > 0.0f) {
            e->models[0]->alpha = e->models[1]->alpha = e->models[2]->color.x =
                e->models[2]->color.y = e->models[2]->color.z -= (1.0f / 30.0f);
        }
        if (--e->timer == 0)
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
