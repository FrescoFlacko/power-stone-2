/* @unit 0c131644-0c131798 @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_render.h"
typedef ModelPart Part;
typedef ObjectPosition Node;
typedef struct Owner {
    signed char active, id;
    char pad2[0xe4 - 2];
    Node *node;
    char pade8[0x3753 - 0xe8];
    signed char b3753;
    char pad3754[0x3818 - 0x3754];
    unsigned short w3818;
} Owner;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, player;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Owner *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer, life, w32, w34;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[0xa4 - 76];
    Vec3 *follow;
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[2];
};
extern int player_effect_model_banks[];
extern Vec3 effect_owner_tag_start_position;
#define START_POSITION effect_owner_tag_start_position
extern Ang3 effect_owner_tag_start_rotation;
#define START_ROTATION effect_owner_tag_start_rotation
extern Vec3 effect_owner_tag_start_scale;
#define START_SCALE effect_owner_tag_start_scale
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);

void effect_owner_tag_expire(Obj *e)
{
    Owner *owner;
    if (++e->timer >= e->life) {
        object_destroy_and_unlink(e);
        return;
    }
    owner = e->owner;
    if (e->w32 != owner->b3753 || e->w34 != owner->w3818)
        object_destroy_and_unlink(e);
}

void effect_owner_tag_spawn(Owner *owner, int life)
{
    Obj *o;
    Part *part;
    int res;
    res = model_bank_get_part_count(4, player_effect_model_banks[owner->id]);
    if (res) {
        if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
            o->id = owner->id;
            o->callback = effect_owner_tag_expire;
            o->position = START_POSITION;
            o->rotation = START_ROTATION;
            o->scale = START_SCALE;
            o->visible = 1;
            o->fade = 13;
            o->s169 = 33;
            o->timer = 0;
            o->life = life;
            o->w32 = owner->b3753;
            o->w34 = owner->w3818;
            part = o->parts[0];
            model_bank_bind_single_part(part, 0, 4, player_effect_model_banks[owner->id]);
            part->active = 1;
            part->flags = 15;
            part->scale = START_SCALE;
            part->rotation.x = part->rotation.z = part->rotation.y = 0;
            part->position.x = part->position.y = part->position.z = 0.0f;
            o->owner = owner;
            o->follow = &owner->node->position;
        }
    }
}
