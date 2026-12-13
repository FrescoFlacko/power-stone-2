/* @unit 0c1297bc-0c129b94 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef Ang3 Angles;


typedef struct {
    signed char timer[10];
} PartTimers;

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
    short timer;
    short field1e;
    short exit_flag;
    short subtype;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad58[0xa8 - 0x58];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    EffectModel *models[10];
    char padec[0x41c - 0xec];
    PartTimers parts;
} Object;

#define RESOURCE_TABLE player_effect_model_banks
extern int player_effect_model_banks[];
typedef struct {
    char pad0[0x17];
    signed char mode;
    char pad18[0x3715 - 0x18];
    signed char action;
} Player;

extern int rand(void);
extern void object_destroy_and_unlink(Object *);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(EffectModel *, int, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

void effect_orbit_spark_ring_update(Object *e);

void effect_orbit_spark_ring_spawn(Object *owner, char variant)
{
    Object *o;
    unsigned int off;

    if (!(o = object_create_with_initializer(5, 0, 10)))
        return;
    o->update = effect_orbit_spark_ring_update;
    o->id = -1;
    o->owner = owner;
    o->enabled = 1;
    o->flags = 15;
    o->kind = 33;
    o->position.x = owner->position.x;
    o->position.y = owner->position.y;
    o->position.z = owner->position.z;
    o->velocity.x = o->velocity.y = o->velocity.z = 0.0f;
    o->rotation.x = o->rotation.y = o->rotation.z = 0;
    o->subtype = (unsigned char)variant;
    off = 0;
    do {
        EffectModel *m = *(EffectModel **)((char *)o->models + off);
        model_bank_bind_single_part(m, 0, 2, RESOURCE_TABLE[owner->id]);
        m->active = 1;
        m->flags = 31;
    } while (off = off + 4, off < 40);
}

void effect_orbit_spark_ring_update(Object *e)
{
    PartTimers *pt = &e->parts;
    int i;

    switch (e->state) {
    case 0:
        for (i = 0; i < 10; i = i + 1) {
            EffectModel *m = e->models[i];
            m->rotation.x = (int)((float)(rand() % 360) * 655360.0f / 360.0f);
            m->rotation.y = (int)((float)(rand() % 360) * 655360.0f / 360.0f);
            m->rotation.z = 0;
            m->scale.x = 0.3f;
            m->scale.y = 0.3f;
            m->scale.z = 0.3f;
            pt->timer[i] = (signed char)e->subtype * 10 + i + 20;
        }
        e->timer = e->subtype * 10 + 50;
        e->exit_flag = 0;
        e->state++;
    case 1:
        i = 0;
        e->position.x = e->owner->position.x;
        e->position.y = e->owner->position.y;
        e->position.z = e->owner->position.z;
        if (((Player *)e->owner->owner)->action != 26)
            e->exit_flag = 1;
        if (e->owner->owner->mode > 2)
            e->exit_flag = 1;
        if (--e->timer == 0 && e->exit_flag) {
            e->state++;
            return;
        }
        if (e->timer == 0)
            e->timer = 30;
        {
            signed char *xp;
            signed char *yp;
            signed char *zp;
            float distance;

            zp = pt->timer;
            yp = pt->timer;
            xp = pt->timer;
            for (distance = 1000.0f; i < 10; i++) {
                EffectModel *m = e->models[i];
                if (--pt->timer[i] == 0) {
                    m->rotation.x = (int)((float)(rand() % 360) * 655360.0f / 360.0f);
                    m->rotation.y = (int)((float)(rand() % 360) * 655360.0f / 360.0f);
                    pt->timer[i] = 30;
                }
                m->scale.z = (float)pt->timer[i] / 60.0f;
                m->position.x = -(((float)*xp / 60.0f + e->owner->scale.x) *
                                  math_sin_angle16(0x14000 - m->rotation.x) *
                                  math_cos_angle16(0x14000 - m->rotation.y) * 1000.0f);
                m->position.y = distance * ((float)*yp / 60.0f + e->owner->scale.y) *
                                math_cos_angle16(0x14000 - m->rotation.x);
                m->position.z = -(((float)*zp / 60.0f + e->owner->scale.z) *
                                  math_sin_angle16(0x14000 - m->rotation.x) *
                                  math_sin_angle16(0x14000 - m->rotation.y) * 1000.0f);
                zp = zp + 1;
                yp++;
                xp++;
            }
        }
        break;
    case 2:
    case 3:
        object_destroy_and_unlink(e);
        return;
    }
}
