/* @unit 0c142168-0c1422d0 @fill 00 */
#include "ps2_math.h"
typedef struct Object {
    signed char pad0, kind, variant, pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char state, substate;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 pos;
    int ax, ay, az;
    Vec3 scale, velocity;
    char pad88[76];
    Vec3 *anchor;
    signed char active, mode;
    short pad170, flags;
    char pad174[6];
    Vec3 glow;
    char pad192[4];
    struct Object *models[16];
} Object;
extern int player_effect_model_banks[];
Object *object_create_with_initializer(int, int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(Object *, int, int);
void object_destroy_and_unlink(Object *);
extern int effect_anchor_spin_burst_hand_parts[];
void effect_tick_anchor_spin_burst(Object *);
void effect_spawn_anchor_spin_burst(Object *owner, int variant)
{
    Object *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(7, player_effect_model_banks[owner->kind]))) != 0) {
        model_bank_bind_object_parts(o, 7, player_effect_model_banks[owner->kind]);
        o->flags = 543;
        o->mode = owner->mode;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        o->glow.x = o->glow.y = o->glow.z = 1.0f;
        o->anchor = &owner->models[effect_anchor_spin_burst_hand_parts[variant]]->pos;
        o->update = effect_tick_anchor_spin_burst;
        o->kind = owner->kind;
        o->variant = (signed char)variant;
    }
}
void effect_tick_anchor_spin_burst(Object *p)
{
    switch (p->state) {
    case 0:
        ++p->state;
        p->substate = 0;
        p->active = 1;
    case 1:
        p->ay += 1820;
        switch (p->substate) {
        case 0:
            p->scale.x += 0.2f;
            p->scale.y = p->scale.z = p->scale.x;
            if (p->scale.x >= 1.0f)
                ++p->substate;
            break;
        case 1:
            p->scale.y = p->scale.z = p->scale.x += 0.1f;
            p->glow.x -= 0.2f;
            p->glow.y = p->glow.z = p->glow.x;
            if (!(p->glow.x > 0.0f))
                object_destroy_and_unlink(p);
            break;
        }
        break;
    }
}
