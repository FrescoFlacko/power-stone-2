/* @unit 0c15eda8-0c15ef70 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct Model {
    signed char active;
    char pad1[5];
    short kind;
    char pad8[32];
    Vec3 position;
    char pad52[52];
    Vec3 *anchor;
    Vec3 motion;
    Angles rotation;
} Model;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[8];
    struct Effect *owner;
    char pad20[148];
    signed char active, type;
    char pad170[2];
    short kind;
    char pad174[2];
    float alpha;
    char pad180[16];
    Model *part[6];
} Effect;
extern Effect *object_create_with_initializer(int, int, int);
extern void effect_tick_linked_arms(Effect *);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int aux_model_bank;
Effect *effect_spawn_linked_arms(Effect *owner, int kind)
{
    Effect *obj;
    Model *part;
    int model;
    if ((obj = object_create_with_initializer(5, 0, 6)) != 0) {
        obj->player = owner->player;
        obj->update = effect_tick_linked_arms;
        obj->owner = owner;
        obj->subtype = kind;
        obj->active = 1;
        obj->kind = 1039;
        obj->type = 1;
        obj->alpha = 1.0f;
        model = kind == 74 ? 73 : 119;
        part = obj->part[0];
        model_bank_bind_single_part(part, 0, model, aux_model_bank);
        part->active = 1;
        part->kind = 15;
        part->rotation.y = -5461;
        part->motion.x = 0.0f;
        part->motion.y = 35.0f;
        part->motion.z = -8.0f;
        part->rotation.x = 0;
        part->rotation.y = 7680;
        part->rotation.z = 0;
        part->anchor = &owner->part[0]->position;
        part = obj->part[1];
        model_bank_bind_single_part(part, 1, model, aux_model_bank);
        part->active = 1;
        part->kind = 15;
        part->anchor = &obj->part[0]->position;
        part = obj->part[2];
        model_bank_bind_single_part(part, 2, model, aux_model_bank);
        part->active = 1;
        part->kind = 15;
        part->anchor = &obj->part[1]->position;
        part = obj->part[3];
        model_bank_bind_single_part(part, 0, model, aux_model_bank);
        part->active = 1;
        part->kind = 15;
        part->rotation.y = 5461;
        part->motion.x = 0.0f;
        part->motion.y = 35.0f;
        part->motion.z = -8.0f;
        part->rotation.x = 0;
        part->rotation.y = 25088;
        part->rotation.z = 0;
        part->anchor = &owner->part[0]->position;
        part = obj->part[4];
        model_bank_bind_single_part(part, 1, model, aux_model_bank);
        part->active = 1;
        part->kind = 15;
        part->anchor = &obj->part[3]->position;
        part = obj->part[5];
        model_bank_bind_single_part(part, 2, model, aux_model_bank);
        part->active = 1;
        part->kind = 15;
        part->anchor = &obj->part[4]->position;
        return obj;
    }
    return 0;
}
