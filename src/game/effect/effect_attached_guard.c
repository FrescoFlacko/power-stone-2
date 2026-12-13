/* @unit 0c132880-0c13299c @fill 00 @poolalign 4 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
extern Vec3 effect_attached_guard_scale, effect_attached_guard_position,
    effect_attached_guard_rotation;
extern int player_effect_model_banks[];

int model_bank_bind_single_part(void *, int, int, int);
void object_destroy_and_unlink(void *);
void *object_create_with_initializer(int, int, int);

typedef struct Parent {
    char pad[40];
    char member;
} Parent;
typedef struct Owner {
    char pad0;
    signed char id;
    char pad2[0xe2];
    Parent *part;
    char pad9[0x3753 - 0xe8];
    signed char phase;
    char padA[0x3818 - 0x3754];
    unsigned short state;
} Owner;
typedef ModelPart Sub;
typedef struct Guard {
    char pad0;
    signed char id;
    char pad2[2];
    void (*fn)(struct Guard *);
    char pad3[8];
    Owner *owner;
    unsigned char phase, subphase;
    char pad4[6];
    short timer, lifetime, saved_phase, saved_state;
    char pad5[4];
    Vec3 position, rotation, scale;
    char pad6[0xa4 - 0x4c];
    char *anchor;
    unsigned char enabled, kind;
    char pad7[2];
    unsigned short flags;
    char pad8[0xc4 - 0xae];
    Sub *sub;
} Guard;

void effect_attached_guard_tick(Guard *e)
{
    if (++e->timer >= e->lifetime)
        goto cleanup;
    {
        Owner *o = e->owner;
        if (e->saved_phase == o->phase) {
            if (e->saved_state == o->state)
                return;
        }
    }
cleanup:
    object_destroy_and_unlink(e);
}

void effect_spawn_attached_guard(Owner *owner, int lifetime)
{
    Guard *e;
    if ((e = object_create_with_initializer(0x5, 0x0, 0x1)) != 0) {
        model_bank_bind_single_part(e->sub, 0x0, 0x2, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->id = owner->id;
        e->flags = 0xF;
        e->kind = 0x21;
        e->phase = 0;
        e->subphase = 0;
        e->timer = 0;
        e->lifetime = lifetime;
        e->saved_phase = owner->phase;
        e->saved_state = owner->state;
        e->position = effect_attached_guard_position;
        e->rotation = effect_attached_guard_rotation;
        e->scale = effect_attached_guard_scale;
        e->owner = owner;
        e->anchor = &owner->part->member;
        e->fn = effect_attached_guard_tick;
        e->sub->active = 1;
        e->sub->flags = 1;
    }
}
