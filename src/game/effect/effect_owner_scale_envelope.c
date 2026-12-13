/* @unit 0c12c1a8-0c12c388 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[92];
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[22];
    Model *parts[1];
    char pad200[0x3715 - 200];
    signed char mode;
};
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int rand(void);
void effect_owner_scale_envelope_tick(Obj *);

void effect_spawn_owner_scale_envelope(Obj *p, signed char variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(8, player_effect_model_banks[p->id]))) != 0) {
        o->callback = effect_owner_scale_envelope_tick;
        o->id = -1;
        o->variant = variant;
        o->owner = p;
        model_bank_bind_object_parts(o, 8, player_effect_model_banks[p->id]);
        o->visible = 1;
        o->fade = 31;
        o->s169 = 33;
        o->rotation = p->rotation;
        o->position = p->position;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
    }
}

void effect_owner_scale_envelope_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->timer = 10;
        e->phase++;
    case 1:
        e->parts[0]->rotation.y += 182;
        e->position = e->owner->position;
        e->scale.x = e->scale.y = e->scale.z += 0.1f;
        if (--e->timer == 0) {
            e->timer = 100;
            e->phase++;
        }
        break;
    case 2:
        e->parts[0]->rotation.y += 182;
        e->position = e->owner->position;
        e->scale.y = (float)(rand() % 20) / 20.0f + 1.0f;
        if (--e->timer == 0 || e->owner->mode != 26) {
            e->timer = 10;
            e->phase++;
        }
        break;
    case 3:
        e->parts[0]->rotation.y += 182;
        e->position = e->owner->position;
        e->scale.x = e->scale.y = e->scale.z -= 0.1f;
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
