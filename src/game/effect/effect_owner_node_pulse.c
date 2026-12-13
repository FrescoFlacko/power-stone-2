/* @unit 0c1287a8-0c128954 @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ObjectPosition Node;
typedef ModelPart Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, player;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[0xa8 - 52];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[2];
};
extern int player_effect_model_banks[];
extern GamePlayer player_table[];
extern int effect_owner_node_pulse_hand_nodes[];
#define MODEL_SLOT effect_owner_node_pulse_hand_nodes[0]
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void player_voice_play(Obj *, int);
void effect_owner_node_pulse_tick(Obj *e);

void effect_spawn_owner_node_pulse(Obj *owner, int timer)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(10, player_effect_model_banks[owner->id]))) != 0) {
        o->callback = effect_owner_node_pulse_tick;
        o->id = -1;
        o->owner = owner;
        o->timer = timer;
        model_bank_bind_object_parts(o, 10, player_effect_model_banks[owner->id]);
        o->visible = 0;
        o->fade = 15;
        o->s169 = 33;
    }
}

void effect_owner_node_pulse_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->parts[0]->active = 1;
        e->parts[0]->flags = 63;
        e->parts[0]->scale.x = e->parts[0]->scale.y = e->parts[0]->scale.z = 0.0f;
        e->phase++;
    case 1:
        if (--e->timer == 0) {
            e->visible = 1;
            e->timer = 10;
            e->phase++;
        }
        break;
    case 2:
        matrix_extract_origin_thunk(
            &((Node *)player_table[e->owner->id].models[MODEL_SLOT])->position, &e->position);
        e->parts[0]->scale.x = e->parts[0]->scale.y = e->parts[0]->scale.z += 0.1f;
        if (--e->timer == 0) {
            player_voice_play(e->owner, 35);
            e->timer = 40;
            e->phase++;
        }
        break;
    case 3:
        matrix_extract_origin_thunk(
            &((Node *)player_table[e->owner->id].models[MODEL_SLOT])->position, &e->position);
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
