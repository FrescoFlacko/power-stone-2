/* @unit 0c1238f8-0c123cfc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* Player-linked effect spawner: a model group trailing the player's limb slot (kinds 0/2), six winged
   sprites hanging off the player's hand models (kind 1), and a small ring above the player (kind 3). */
typedef Ang3 Turn;
typedef ObjectPosition Model;
typedef ModelPart Part;
typedef struct Limb {
    char pad0[0x28];
    Vec3 position;
    char pad34[0x10e0 - 0x34];
} Limb;
typedef struct Player {
    char pad0[0xc4];
    Model *models[12];
    char padf4[0x468 - 0xf4];
    Limb limbs[3];
    char pad3708[0x371a - 0x3708];
    signed char form;
    char pad371b[0x3938 - 0x371b];
} Player;
typedef struct Effect {
    signed char active, player;
    char pad2[2];
    void (*update)();
    char pad8[0x10 - 8];
    struct Effect *parent;
    signed char kind;
    char pad15[0x1c - 0x15];
    short timer, period;
    char pad20[0x28 - 0x20];
    Vec3 position;
    Turn turn;
    Vec3 scale;
    char pad4c[0xa4 - 0x4c];
    Vec3 *anchor;
    signed char hidden, layer;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Part *parts[12];
} Effect;
extern int player_effect_model_banks[];
extern GamePlayer player_table[];
#define player_table ((Player *)player_table) /* this unit's view */
extern Vec3 effect_owner_pulse_envelope_part_offsets[6];
extern int model_bank_get_part_count(int, int);
extern Effect *object_create_with_initializer(int, int, int);
extern void model_bank_bind_object_parts(Effect *, int, int);
extern void model_bank_bind_single_part(Part *, int, int, int);
void effect_owner_pulse_envelope_tick();

void effect_owner_pulse_envelope_spawn(Effect *parent, signed char kind)
{
    int count, n;
    Effect *e;
    Part *p;
    Player *pl;
    float empty = 0.0f;
    float normal = 1.0f;
    switch (kind) {
    case 0:
    case 2:
        count = model_bank_get_part_count(2, player_effect_model_banks[parent->player]);
        if ((e = object_create_with_initializer(5, 0, count)) == 0)
            return;
        model_bank_bind_object_parts(e, 2, player_effect_model_banks[parent->player]);
        e->player = parent->player;
        e->hidden = 1;
        e->layer = 33;
        e->flags = 31;
        e->update = effect_owner_pulse_envelope_tick;
        e->parent = parent;
        e->kind = kind;
        e->position.x = e->position.z = empty;
        e->position.y = -22.0f;
        e->turn = parent->turn;
        e->scale.x = e->scale.y = e->scale.z = normal;
        for (n = 0; n < count; n++) {
            e->parts[n]->active = 1;
            e->parts[n]->flags = 31;
            p = e->parts[n];
            p->scale.x = p->scale.y = p->scale.z = normal;
        }
        pl = &player_table[e->player];
        e->anchor = &pl->limbs[pl->form].position;
        e->timer = 0;
        e->period = 40;
        break;
    case 1:
        if ((e = object_create_with_initializer(5, 0, 6)) == 0)
            return;
        e->player = parent->player;
        e->hidden = 1;
        e->layer = 33;
        e->flags = 31;
        e->update = effect_owner_pulse_envelope_tick;
        e->parent = parent;
        e->kind = kind;
        e->position.x = e->position.z = e->position.y = empty;
        e->turn = parent->turn;
        e->scale.x = e->scale.y = e->scale.z = normal;
        for (n = 0; n < 6; n++) {
            e->parts[n]->active = 1;
            e->parts[n]->flags = 31;
            p = e->parts[n];
            p->scale.x = p->scale.z = normal;
            e->parts[n]->scale.y = empty;
            e->parts[n]->position.x = effect_owner_pulse_envelope_part_offsets[n].x;
            e->parts[n]->position.y = effect_owner_pulse_envelope_part_offsets[n].y;
            e->parts[n]->position.z = effect_owner_pulse_envelope_part_offsets[n].z;
            model_bank_bind_single_part(e->parts[n], 0, 1,
                                        player_effect_model_banks[parent->player]);
            if (n < 3) {
                e->parts[n]->rotation.z = 24576;
                e->parts[n]->rotation.x = 3640;
                e->parts[n]->anchor = &player_table[e->player].models[11]->position;
            } else {
                e->parts[n]->rotation.z = -24576;
                e->parts[n]->rotation.x = 3640;
                e->parts[n]->anchor = &player_table[e->player].models[7]->position;
            }
        }
        e->timer = 0;
        return;
    case 3:
        count = model_bank_get_part_count(4, player_effect_model_banks[parent->player]);
        if ((e = object_create_with_initializer(5, 0, count)) == 0)
            return;
        model_bank_bind_object_parts(e, 4, player_effect_model_banks[parent->player]);
        e->player = parent->player;
        e->hidden = 1;
        e->layer = 33;
        e->flags = 31;
        e->update = effect_owner_pulse_envelope_tick;
        e->parent = parent;
        e->kind = kind;
        e->scale.x = e->scale.y = e->scale.z = 0.1f;
        e->anchor = &player_table[e->player].models[7]->position;
        e->position.x = e->position.z = empty;
        e->position.y = -60.0f;
        e->turn.x = 16384;
        for (n = 0; n < count; n++) {
            e->parts[n]->active = 1;
            e->parts[n]->flags = 31;
            p = e->parts[n];
            p->scale.x = p->scale.y = p->scale.z = normal;
        }
        e->timer = 10;
        break;
    }
}
