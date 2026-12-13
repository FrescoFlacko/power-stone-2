/* @unit 0c130e70-0c131258 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Spawns one of five spin/scale effect variants around an owner (spin, grow-shrink, orbit, expansion, part pair). */
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    char pad20[8];
    short timer, counter;
    char pad32[8];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char visible;
    unsigned char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Part *parts[8];
};
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void effect_tick_oscillating_spin(Obj *);
extern void effect_tick_spin_grow_and_shrink(Obj *);
extern void effect_tick_orbit_and_shrink(Obj *);
extern void effect_tick_uniform_expansion(Obj *);
extern void effect_tick_spin_column_burst(Obj *);

void effect_spawn_spin_variant(Obj *owner, Vec3 *position, int type)
{
    Obj *e;
    Part *p;
    int n, i, off;
    switch (type) {
    case 0:
        n = model_bank_get_part_count(5, player_effect_model_banks[owner->id]);
        if ((e = object_create_with_initializer(5, 0, n)) == 0)
            return;
        model_bank_bind_object_parts(e, 5, player_effect_model_banks[owner->id]);
        for (i = 0, off = 0; i < n; i++, off = off + 4) {
            p = *(Part **)((char *)e->parts + off);
            p->active = 1;
            p->flags = 15;
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
        }
        e->id = owner->id;
        e->variant = type;
        e->callback = effect_tick_oscillating_spin;
        e->visible = 1;
        e->mask = 63;
        e->priority = 33;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        e->position = *position;
        e->position.y += 150.0f;
        e->timer = 30;
        e->counter = 0;
        break;
    case 1:
        n = model_bank_get_part_count(6, player_effect_model_banks[owner->id]);
        if ((e = object_create_with_initializer(5, 0, n)) == 0)
            return;
        model_bank_bind_object_parts(e, 6, player_effect_model_banks[owner->id]);
        for (i = 0, off = 0; i < n; i++, off = off + 4) {
            p = *(Part **)((char *)e->parts + off);
            p->active = 1;
            p->flags = 15;
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
        }
        e->id = owner->id;
        e->variant = type;
        e->callback = effect_tick_spin_grow_and_shrink;
        e->visible = 1;
        e->mask = 63;
        e->priority = 33;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        e->position = *position;
        e->position.y += 100.0f;
        e->owner = owner;
        e->timer = 300;
        break;
    case 2:
        n = model_bank_get_part_count(7, player_effect_model_banks[owner->id]);
        if ((e = object_create_with_initializer(5, 0, n)) == 0)
            return;
        model_bank_bind_object_parts(e, 7, player_effect_model_banks[owner->id]);
        for (i = 0, off = 0; i < n; i++, off = off + 4) {
            p = *(Part **)((char *)e->parts + off);
            p->active = 1;
            p->flags = 15;
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
        }
        e->id = owner->id;
        e->variant = type;
        e->callback = effect_tick_orbit_and_shrink;
        e->visible = 1;
        e->mask = 15;
        e->priority = 33;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        e->position = *position;
        e->position.y += 100.0f;
        e->owner = owner;
        e->timer = 300;
        break;
    case 3:
        n = model_bank_get_part_count(9, player_effect_model_banks[owner->id]);
        if ((e = object_create_with_initializer(5, 0, n)) == 0)
            return;
        model_bank_bind_object_parts(e, 9, player_effect_model_banks[owner->id]);
        for (i = 0, off = 0; i < n; i++, off = off + 4) {
            p = *(Part **)((char *)e->parts + off);
            p->active = 1;
            p->flags = 15;
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
        }
        e->id = owner->id;
        e->variant = type;
        e->callback = effect_tick_uniform_expansion;
        e->visible = 1;
        e->mask = 31;
        e->priority = 33;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        e->position = *position;
        e->owner = owner;
        e->timer = 10;
        goto done;
    case 4:
        n = model_bank_get_part_count(1, player_effect_model_banks[owner->id]);
        if ((e = object_create_with_initializer(5, 0, n)) == 0)
            return;
        model_bank_bind_object_parts(e, 1, player_effect_model_banks[owner->id]);
        p = e->parts[0];
        p->active = 1;
        p->flags = 15;
        p->scale.x = p->scale.y = p->scale.z = 3.0f;
        p = e->parts[1];
        p->active = 1;
        p->flags = 31;
        p->scale.x = p->scale.z = 0.1f;
        p->scale.y = 1.0f;
        e->id = owner->id;
        e->variant = type;
        e->callback = effect_tick_spin_column_burst;
        e->visible = 1;
        e->mask = 15;
        e->priority = 33;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        e->position = *position;
        e->position.y += 100.0f;
        e->owner = owner;
        e->timer = 25;
        return;
    default:
    done:;
    }
}
