/* @unit 0c13e124-0c13e268 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef struct {
    Vec3 v[4];
} Offsets;
typedef struct {
    signed char kinds[4];
} Sub;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    char pad20[20];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[0xa8 - 76];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[4];
    char padd4[0x41c - 0xd4];
    Sub sub;
};
extern int effect_model_bank;
extern int rand(void);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void effect_tick_owner_ring(Obj *);
extern const Offsets effect_owner_ring_debris_offsets;

void effect_spawn_owner_ring_debris(Obj *owner)
{
    Vec3 offs[4];
    int n;
    int i;
    Obj *o;
    Sub *s;
    *(Offsets *)offs = effect_owner_ring_debris_offsets;
    n = 4;
    if ((o = object_create_with_initializer(5, 0, n)) != 0) {
        o->id = owner->id;
        o->position = owner->position;
        o->variant = owner->variant;
        o->callback = effect_tick_owner_ring;
        o->owner = owner;
        o->scale.x = o->scale.y = o->scale.z = 2.0f;
        o->visible = 1;
        o->fade = 49;
        o->s169 = 33;
        s = &o->sub;
        for (i = 0; i < n; i++) {
            s->kinds[i] = rand() % 3;
            model_bank_bind_part_origin(o->parts[i], s->kinds[i], 19, effect_model_bank);
            o->parts[i]->active = 1;
            o->parts[i]->flags = 15;
            vector3_add_in_place(&o->parts[i]->position, &offs[i]);
            o->parts[i]->position.y += (float)(rand() % 51 - 25);
        }
    }
}
