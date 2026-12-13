/* @unit 0c132570-0c132698 @fill 00 -extra=a=400 */
#include "ps2_render.h"
typedef struct {
    int w[3];
} Triple;
typedef ModelPart Part;
typedef struct {
    char pad[0x3715];
    signed char state;
} SourceActor;
typedef struct Effect Effect;
struct Effect {
    char pad0;
    signed char player;
    char pad2[2];
    void (*update)(Effect *);
    char pad8[8];
    Effect *owner;
    signed char state, substate;
    char pad22[6];
    short ticks, frame;
    char pad32[8];
    float position[3];
    int rotation[3];
    Triple scale;
    char pad76[88];
    void *attachment;
    char active, style;
    char pad170[2];
    short timer;
    char pad174[22];
    Part *models[16];
};

extern void object_destroy_and_unlink(Effect *object);
extern int model_bank_get_part_count(int kind, int count);
extern Effect *object_create_with_initializer(int kind, int mode, int count);
extern int model_bank_bind_object_parts(int object, int kind, int count);
extern int player_effect_model_banks[];
extern const Triple effect_owner_attached_aura_scale;

void effect_update_owner_attached_aura(Effect *object)
{
    switch (object->state) {
    case 0:
        if (++object->ticks < 108 && ((SourceActor *)object->owner)->state == 24)
            break;
        {
            ++object->state;
            return;
        }
        break;
    default:
        object_destroy_and_unlink(object);
    }
}

void effect_spawn_owner_attached_aura(int source)
{
    Effect *parent = (Effect *)source;
    Effect *object;
    if ((object = object_create_with_initializer(
             5, 0, model_bank_get_part_count(11, player_effect_model_banks[parent->player]))) !=
        0) {
        model_bank_bind_object_parts((int)object, 11, player_effect_model_banks[parent->player]);
        object->active = 1;
        object->player = parent->player;
        object->timer = 15;
        object->style = 33;
        object->state = 0;
        object->substate = 0;
        object->ticks = 0;
        object->frame = 0;
        object->position[0] = -2.0f;
        object->position[1] = -12.0f;
        object->position[2] = 22.0f;
        object->rotation[0] = 3095;
        object->rotation[1] = 0xf99b;
        object->rotation[2] = 5461;
        object->scale = effect_owner_attached_aura_scale;
        object->owner = parent;
        object->attachment = parent->models[8]->transform;
        object->update = effect_update_owner_attached_aura;
        object->models[0]->active = 1;
        object->models[0]->flags = 1;
    }
}
