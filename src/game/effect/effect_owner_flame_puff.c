/* @unit 0c13ce2c-0c13d04c @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef ObjectPosition Node;
typedef struct {
    Node *node;
    char pad4[0x3938 - 4];
} PlayerSlot;
typedef struct Owner {
    signed char active, id;
    char pad2[0xd4 - 2];
    Node *node_d4;
    char padd8[0x3715 - 0xd8];
    signed char action;
} Owner;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Owner *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer, action, frame_wait, frame;
    char pad36[4];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad100[0xa8 - 100];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[6];
    Vec3 color;
    char padc0[4];
    Part *parts[1];
};
extern int player_effect_model_banks[];
extern PlayerSlot player_table_node4[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, Vec3 *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
void effect_flame_puff_tick(Obj *e);

void effect_spawn_owner_flame_puff(Owner *owner)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->visible = 1;
        o->fade = 561;
        o->s169 = 33;
        o->color.x = o->color.y = o->color.z = 1.0f;
        o->id = owner->id;
        o->callback = effect_flame_puff_tick;
        o->owner = owner;
        o->action = owner->action;
        model_bank_bind_part_origin(o->parts[0], 0, 4, player_effect_model_banks[o->id]);
        o->parts[0]->active = 1;
        o->parts[0]->flags = 15;
        o->owner = owner;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        matrix_extract_origin_thunk(&player_table_node4[owner->id].node->position, &o->position);
        o->velocity.x = o->velocity.y = 0.0f;
        o->velocity.z = 10.0f;
        vec3_transform_point_with_matrix(&o->velocity, &owner->node_d4->position);
    }
}

void effect_flame_puff_animate(Obj *e)
{
    if (--e->frame_wait < 0) {
        e->frame_wait = 4;
        if (++e->frame > 5)
            e->frame = 0;
        model_bank_bind_part_origin(e->parts[0], e->frame, 4, player_effect_model_banks[e->id]);
    }
}

void effect_flame_puff_tick(Obj *e)
{
    Owner *owner = e->owner;
    if (owner->action != e->action) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 5;
    case 1:
        switch (e->subphase) {
        case 0:
            if ((e->scale.z += 0.05f) >= 1.0f) {
                e->subphase++;
                e->scale.z = 1.0f;
            }
            e->scale.x = e->scale.y = e->scale.z;
            break;
        default:
            e->color.x -= 0.1f;
            e->color.y = e->color.z = e->color.x;
            if (!(e->color.x > 0.0f)) {
                e->color.x = e->color.y = e->color.z = 0.0f;
                e->phase++;
            }
            break;
        }
        effect_flame_puff_animate(e);
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->acceleration);
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
