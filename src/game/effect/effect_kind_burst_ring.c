/* @unit 0c15fb90-0c15fe00 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    char pad8[16];
    Vec3 color;
    char pad36[80];
    float depth;
    char pad120[8];
    int roll;
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase, b22;
    char pad23[5];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[0xa8 - 52];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[2];
};
extern int effect_model_bank;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_kind_burst_ring_tick(Obj *e)
{
    Part *a = e->parts[0];
    Part *b = e->parts[1];
    int active = 2;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 1;
    case 1:
        a->roll = (unsigned short)(a->roll + 0xf8e4);
        switch (e->subphase) {
        case 0:
            a->scale.x += 0.33333334f;
            a->scale.y += 0.33333334f;
            a->scale.z += 0.33333334f;
            if (!(a->scale.x < 1.0f))
                e->subphase++;
            break;
        case 1:
            a->scale.x -= 0.1f;
            a->scale.y -= 0.1f;
            a->scale.z -= 0.1f;
            if (!(a->scale.x > 0.0f)) {
                e->subphase++;
                a->flag = 0;
            }
            break;
        case 2:
            active--;
            break;
        }
        b->scale.x += 0.1f;
        b->scale.y += 0.1f;
        b->scale.z += 0.1f;
        switch (e->b22) {
        case 0:
            if (--e->timer == 0)
                e->b22++;
            break;
        case 1:
            b->color.x -= 0.125f;
            b->color.y -= 0.125f;
            b->color.z -= 0.125f;
            if (!(b->color.x > 0.0f)) {
                e->b22++;
                b->flag = 0;
            }
            break;
        case 2:
            active--;
            break;
        }
        if (!active)
            e->phase++;
        break;
    case 2:
        e->phase++;
        break;
    case 3:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spawn_kind_burst_ring(signed char kind, Vec3 *pos)
{
    Obj *o;
    Part *p;
    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        o->id = -1;
        o->callback = effect_kind_burst_ring_tick;
        o->visible = 1;
        o->fade = 33;
        o->s169 = 33;
        o->position = *pos;
        if (kind < 0 || kind > 7)
            kind = 0;
        o->variant = kind;
        p = o->parts[0];
        model_bank_bind_part_origin(p, kind * 2, 18, effect_model_bank);
        p->flag = 1;
        p->mask = 31;
        p->depth = 50.0f;
        p->scale.x = p->scale.y = p->scale.z = 0.125f;
        p = o->parts[1];
        model_bank_bind_part_origin(p, kind * 2 + 1, 18, effect_model_bank);
        p->flag = 1;
        p->mask = 543;
        p->depth = 51.0f;
        p->scale.x = p->scale.y = p->scale.z = 0.125f;
        p->color.x = p->color.y = p->color.z = 1.0f;
    }
}
