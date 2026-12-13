/* @unit 0c12b6dc-0c12bac0 @fill 00 -extra=a=400 */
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
    char pad15[2];
    signed char mode;
    char pad18[4];
    short timer, exit_request;
    char pad20[2];
    short subtype;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad58[0xa8 - 0x58];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    EffectModel *model, *model2;
    char padcc[0x12a - 0xcc];
    unsigned short field12a;
    char pad12c[0x380c - 0x12c];
    Vec3 aim;
} Object;

extern int rand(void);
extern void object_destroy_and_unlink(Object *);
extern void player_voice_play(Object *, int);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
/* manual: reconstruct aimed launch, randomized angles, collision travel, and two-model fade. */
void effect_tick_aimed_projectile(Object *e)
{
    Vec3 target;
    float dx;
    float dy;
    float dz;
    float speed;
    int angle;
    switch (e->state) {
    case 0:
        e->rotation.y += (int)((((float)((rand() % 10 + rand() % 10) - 10)) * 65536.0f) / 360.0f);
        e->timer = 1;
        ++e->state;
        /* fall through */
    case 1:
        if ((--e->timer) == 0) {
            e->timer = 1;
            ++e->state;
        }
        /* fall through */
    case 2:
        if (--e->timer == 0) {
            target = e->owner->aim;
            target.y += 200.0f;
            dx = target.x - e->position.x;
            dy = target.y - e->position.y;
            dz = target.z - e->position.z;
            if (dx == 0.0f)
                dx = 0.000001f;
            if (dy == 0.0f)
                dy = 0.000001f;
            if (dz == 0.0f)
                dz = 0.000001f;
            angle = math_atan_angle16(-math_signed_sqrt((dx * dx) + (dz * dz)) / dy);
            if (dy < 0.0f)
                angle += 0x8000;
            {
                int pitch =
                    (unsigned short)(angle +
                                     (int)(((float)((rand() % 10 + rand() % 10) + 75) * 65536.0f) /
                                           360.0f));
                e->rotation.x = -pitch;
            }
            angle = math_atan_angle16((-dz) / dx);
            if (dx < 0.0f)
                angle += 0x8000;
            {
                int yaw;
                angle += (int)(((float)((rand() % 10 + rand() % 10) + 75) * 65536.0f) / 360.0f);
                yaw = (unsigned short)angle;
                e->rotation.y = yaw;
            }
            e->rotation.z = (long)((float)(rand() % 360));
            speed = (float)((rand() % 20) + 60);
            e->velocity.x = speed * math_sin_angle16((-e->rotation.x) + 0x14000) *
                            math_cos_angle16((-e->rotation.y) + 0x14000);
            e->velocity.y = speed * math_cos_angle16((-e->rotation.x) + 0x14000);
            speed *= math_sin_angle16((-e->rotation.x) + 0x14000);
            speed *= math_sin_angle16((-e->rotation.y) + 0x14000);
            e->velocity.z = speed;
            e->timer = 20;
            ++e->state;
        }
        break;
    case 3:
        if ((--e->timer) == 0) {
            player_voice_play(e->owner, 36);
            e->timer = 60;
            e->state = 4;
        }
        break;
    case 4:
        if ((--e->timer) == 0)
            e->state = 7;
        if (*(int *)((char *)e + 0x404) != 0) {
            e->timer = 60;
            e->state = 5;
        }
        e->position.x += e->velocity.x;
        e->position.y -= e->velocity.y;
        e->position.z += e->velocity.z;
        break;
    case 5:
        if ((--e->timer) == 0) {
            e->field12a = 0;
            e->model->flags = 543;
            e->model2->flags = 543;
            e->model->alpha = e->model->color.x = e->model->color.y = e->model->color.z = 1.0f;
            e->model2->alpha = e->model2->color.x = e->model2->color.y = e->model2->color.z = 1.0f;
            e->timer = 20;
            e->state = 6;
        }
        break;
    case 6:
        e->model->alpha = e->model->color.x = e->model->color.y = (e->model->color.z -= 0.05f);
        e->model2->alpha = e->model2->color.x = e->model2->color.y = (e->model2->color.z -= 0.05f);
        if ((--e->timer) == 0)
            e->state = 7;
        break;
    case 7:
        object_destroy_and_unlink(e);
        break;
    }
}
