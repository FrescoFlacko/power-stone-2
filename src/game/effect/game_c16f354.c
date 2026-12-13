/* @unit 0c16f354-0c16f454 @fill 00 */
#include "ps2_math.h"
typedef struct Model {
    char pad[128];
    int rotation;
} Model;
typedef struct Object {
    char pad[20];
    signed char state;
    char pad2[7];
    short timer;
    char pad3[10];
    Vec3 position;
    char pad4[24];
    Vec3 velocity, accel;
    char pad5[96];
    Model *model;
    char pad6[98];
    short bounces;
} Object;
extern int rand(void);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int collision_body_rising(Object *);
extern void object_destroy_and_unlink(Object *);
void effect_item_strike_fragment_tick(Object *p)
{
    if (++p->timer > 90)
        p->state = 2;
    p->model->rotation += rand() % 16384;
    switch (p->state) {
    case 0:
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->accel);
        if (p->velocity.y < 0.0f && collision_body_rising(p)) {
            p->velocity.y /= -2.5f;
            p->bounces = 0;
            ++p->state;
        }
        break;
    case 1:
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->accel);
        if (p->velocity.y < 0.0f && collision_body_rising(p))
            ++p->state;
        break;
    case 2:
        object_destroy_and_unlink(p);
        break;
    }
}
