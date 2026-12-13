/* @unit 0c13e620-0c13e824 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ModelPart Part;
typedef struct {
    char pad0[0x3715];
    signed char action;
    char pad3716[0x3938 - 0x3716];
} Player;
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
    Vec3 velocity;
    Vec3 accel;
    char pad100[0xa8 - 100];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short flags;
    char pad174[6];
    Vec3 color;
    char padc0[4];
    Part *parts[1];
};
extern int player_effect_model_banks[];
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void effect_owner_squash_pulse_tick(Obj *);

void effect_spawn_owner_rising_glow(Obj *owner, signed char variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(4, player_effect_model_banks[owner->id]))) != 0) {
        o->id = owner->id;
        o->callback = effect_owner_squash_pulse_tick;
        o->position = owner->position;
        o->variant = variant;
        o->rotation = owner->rotation;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->visible = 0;
        o->flags = 31;
        o->s169 = 33;
        model_bank_bind_part_origin(o->parts[0], 0, 5, player_effect_model_banks[o->id]);
        o->parts[0]->active = 1;
        o->parts[0]->flags = 15;
        o->visible = 1;
        o->owner = owner;
    }
}

void effect_owner_rising_glow_tick(Obj *e)
{
    Player *pl = &player_table[e->id];
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->timer = 60;
        e->accel.y = e->variant ? 300.0f : 0.0f;
    case 1:
        switch (e->subphase) {
        case 0:
            if (--e->timer <= 0) {
                e->subphase++;
                e->flags |= 512;
                e->color.x = e->color.y = e->color.z = 1.0f;
            }
            break;
        default:
            e->color.x -= 0.05f;
            if (!(e->color.x > 0.0f)) {
                e->color.x = 0.0f;
                e->phase++;
            }
            e->color.y = e->color.z = e->color.x;
            break;
        }
        e->rotation.y += 1820;
        e->scale.x = e->scale.y = e->scale.z += 0.02f;
        e->position = e->owner->position;
        if (!e->variant)
            e->accel.y += 0.5f;
        else
            e->accel.y -= 0.5f;
        e->position.y += e->accel.y;
        if (pl->action != 26)
            e->phase = 99;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
