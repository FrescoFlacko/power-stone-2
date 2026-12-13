/* @unit 0c130d50-0c130e70 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    char pad0[20];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[26];
    int angle;
    char pad60[140];
    Model *model2;
} Object;
int rand(void);
void object_destroy_and_unlink(Object *);
void effect_tick_spin_column_burst(Object *p)
{
    Model *child;
    p->angle += (int)((float)(int)((float)(rand() % 30) * 65536.0f / 360.0f) * 65536.0f / 360.0f);
    p->model2->rotation.y += 3640;
    switch (p->state) {
    case 0:
        if (--p->timer <= 0) {
            p->timer = 10;
            ++p->state;
            break;
        }
        child = p->model2;
        if (child->scale.x < 3.5f)
            child->scale.x += 0.75f;
        child->scale.z = child->scale.x;
        child->scale.y *= 1.1f;
        if (child->scale.y > 4.0f)
            child->scale.y = 4.0f;
        break;
    case 1:
        p->model2->scale.x *= 0.1f;
        if (--p->timer < 0)
            ++p->state;
        break;
    case 2:
        object_destroy_and_unlink(p);
        break;
    }
}
