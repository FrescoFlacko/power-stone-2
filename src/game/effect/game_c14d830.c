/* @unit 0c14d830-0c14da24 @fill 00 */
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
    char pad15[6];
    signed char event;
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
    char pad104[0x12a - 0x104];
    short sub_timer;
    char pad12c[0x131 - 0x12c];
    char hit;
    char pad132[0x404 - 0x132];
    int collision;
} Object;

typedef struct Player {
    char pad0[0x3715];
    signed char action;
} Player;
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void actor_select_player_animation(Object *, int);
extern void object_destroy_and_unlink(Object *);

/* manual: orbit the owner, grow toward a radius, then shrink and retire. */
void effect_tick_eight_ring_orbit(Object *o)
{
    Object *owner = o->owner;
    if (((Player *)owner)->action != 26)
        o->state = 3;
    switch (o->state) {
    case 0:
        o->rotation.y += 1820;
        o->accel += (200.0f - o->accel) / (float)o->timer;
        o->position.x = owner->position.x + o->accel * math_sin_angle16(o->rotation.y);
        o->position.z = owner->position.z + o->accel * math_cos_angle16(o->rotation.y);
        o->position.y = owner->position.y + 100.0f;
        o->scale.x += (2.0f - o->scale.x) / (float)o->timer;
        o->scale.y = o->scale.x;
        if (--o->timer <= 0) {
            o->timer = 40;
            o->state++;
        }
        break;
    case 1:
        if (--owner->radius <= 0 && !o->event) {
            actor_select_player_animation(o, 98);
            o->radius = 20;
        }
        o->rotation.y += 1092;
        o->position.x = owner->position.x + o->accel * math_sin_angle16(o->rotation.y);
        o->position.z = owner->position.z + o->accel * math_cos_angle16(o->rotation.y);
        o->position.y = owner->position.y + 100.0f;
        if (--o->timer <= 0) {
            o->sub_timer = 0;
            o->timer = 10;
            o->state++;
        }
        break;
    case 2:
        o->rotation.y += 1820;
        o->position.x = owner->position.x + o->accel * math_sin_angle16(o->rotation.y);
        o->position.z = owner->position.z + o->accel * math_cos_angle16(o->rotation.y);
        o->position.y = owner->position.y + 100.0f;
        o->scale.x += (0.1f - o->scale.x) / (float)o->timer;
        o->scale.y = o->scale.x;
        if (--o->timer <= 0)
            o->state++;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}
