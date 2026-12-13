/* @unit 0c0e2888-0c0e294c @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
typedef Vec3 Vector;
typedef Ang3 Angles;
typedef ObjectHead Actor;
void object_destroy_and_unlink(Actor *);
void vector3_add(Vector *, Vector *, Vector *);
extern signed char stage_area;
void stage_falling_spin_tick(Actor *p)
{
    if (stage_area != 1) {
        object_destroy_and_unlink(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->phase++;
        p->subphase = 0;
        p->visible = 1;
        p->timer = 20;
    case 1:
        p->velocity.y += -1.0f;
        vector3_add(&p->position, &p->position, &p->velocity);
        switch (p->subphase) {
        case 0:
            p->timer--;
            if (p->timer <= 0) {
                p->subphase++;
                p->timer = 40;
            }
            break;
        case 1:
            p->rotation.x += 728;
            p->rotation.y += 546;
            p->rotation.z += 910;
            p->timer--;
            if (p->timer <= 0)
                object_destroy_and_unlink(p);
            break;
        }
        break;
    }
}
