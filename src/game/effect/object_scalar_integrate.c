/* @unit 0c149fc4-0c14a104 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vector3;
typedef struct {
    char pad0[20];
    float alpha;
    char pad1[12];
    float scale_y;
} ChildModel;
typedef struct {
    char pad0[20];
    signed char state;
    char pad1[7];
    short timer;
    char pad2[26];
    int angle;
    char pad3[4];
    Vector3 scale;
    Vector3 velocity;
    Vector3 acceleration;
    char pad4[68];
    signed char visible;
    char pad5[27];
    ChildModel *child;
} ScalarObject;
extern void object_destroy_and_unlink(ScalarObject *);
void effect_uniform_scale_integrate(ScalarObject *p)
{
    p->scale.x += p->velocity.x;
    p->scale.y = p->scale.z = p->scale.x;
    p->velocity.x += p->acceleration.x;
    p->velocity.y = p->velocity.z = p->velocity.x;
}

void effect_scale_burst_fade_tick(ScalarObject *p)
{
    switch (p->state) {
    case 0:
        p->state++;
        p->scale.z = 1;
        p->scale.y = 1;
        p->scale.x = 1;
        p->velocity.x = 0.467f;
        p->acceleration.x = -0.0156f;
        p->child->alpha = 1;
        p->visible = 0;
    case 1:
        if (--p->timer <= 0) {
            p->state++;
            p->visible = 1;
        }
        break;
    case 2:
        effect_uniform_scale_integrate(p);
        p->child->scale_y = p->scale.x;
        p->angle += 1820;
        if (!(p->velocity.x > 0)) {
            p->velocity.x = 0;
            p->acceleration.x = 0;
        }
        if (!(p->velocity.y > 0)) {
            p->velocity.y = 0;
            p->acceleration.y = 0;
        }
        if (!(p->velocity.z > 0)) {
            p->velocity.z = 0;
            p->acceleration.z = 0;
        }
        p->child->alpha += -0.025f;
        if (p->child->alpha < 0) {
            p->state++;
            p->child->alpha = 0;
        }
        break;
    default:
        object_destroy_and_unlink(p);
        break;
    }
}
