/* @unit 0c136208-0c1362e4 @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef ObjectPosition Node;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    char pad20[20];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[0xa8 - 76];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[8];
    Node *node;
};
extern int player_effect_model_banks[];
extern const Vec3 effect_owner_halo_offset;
#define BASE_OFFSET effect_owner_halo_offset
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void vec3_transform_vector_with_matrix(Vec3 *, Vec3 *);
extern void effect_tick_anchor_rgb_fade(Obj *);

void effect_spawn_owner_halo(Obj *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = owner->id;
        o->visible = 1;
        o->fade = 15;
        o->s169 = 33;
        o->callback = effect_tick_anchor_rgb_fade;
        o->rotation = owner->rotation;
        o->scale.x = o->scale.y = o->scale.z = 0.4f;
        o->owner = owner;
        model_bank_bind_part_origin(o->parts[0], 0, 1, player_effect_model_banks[o->id]);
        o->parts[0]->active = 1;
        o->parts[0]->flags = 63;
        o->parts[0]->scale = o->scale;
        o->position = BASE_OFFSET;
        vec3_transform_vector_with_matrix(&o->position, &o->owner->node->position);
    }
}
