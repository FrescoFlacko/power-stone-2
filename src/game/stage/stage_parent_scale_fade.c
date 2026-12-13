/* @unit 0c0e5754-0c0e5874 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef Vec3 Vector;
typedef LightPart Part;
typedef struct Actor {
    char pad0[16];
    struct Actor *parent;
    signed char phase, subphase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vector position, rotation;
    float sx, sy, sz;
    char pad4c[92];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[18];
    int count;
    Part *parts[1];
} Actor;
void actor_build_axis_flags(short *, Vector *);
void object_destroy_and_unlink(Actor *);
void stage_parent_scale_fade_tick(Actor *e)
{
    int i;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->visible = 1;
        e->timer = 0;
        {
            void (*build_flags)(short *, Vector *) = actor_build_axis_flags;
            build_flags(&e->flags, &e->rotation);
            for (i = 0; i < e->count; i++) {
                Part *p = e->parts[i];
                build_flags(&p->flags, &p->direction);
            }
        }
    case 1:
        e->position.x = e->parent->position.x;
        e->position.z = e->parent->position.z;
        switch (e->subphase) {
        case 0:
            e->sy += 0.05f;
            if (!(1.0f > e->sy)) {
                e->subphase++;
                e->sy = 1.0f;
                e->flags &= 0xffef;
            }
            break;
        case 1:
            if (e->parent->subphase == 3 || e->parent->subphase == 8) {
                e->subphase++;
                e->flags = 31;
            }
            break;
        case 2:
            e->sy -= 0.05f;
            if (!(e->sy > 0))
                object_destroy_and_unlink(e);
            break;
        }
    }
}
