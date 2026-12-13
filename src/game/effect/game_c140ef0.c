/* @unit 0c140ef0-0c141090 @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef Ang3 Angles;

typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state;
    char pad15[7];
    short timer, radius, spin;
    char pad22[6];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    float accel;
    char pad5c[0xa8 - 0x5c];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float fade;
    Vec3 tint;
    char padc0[4];
    EffectModel *models[16];
    char pad104[0x131 - 0x104];
    char hit;
    char pad132[0x404 - 0x132];
    int collision;
} Object;

extern int player_effect_model_banks[];
#define RESOURCE_TABLE player_effect_model_banks
extern void effect_tick_orbiting_halo_pillar(Object *);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern int model_bank_bind_single_part(EffectModel *, int, int, int);

/* manual: spawn a core with two linked, stretched flare models. */
void effect_spawn_orbiting_halo_pillar(Object *parent, char variant)
{
    Object *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(5, RESOURCE_TABLE[parent->id]) + 2)) == 0)
        return;
    o->update = effect_tick_orbiting_halo_pillar;
    o->id = parent->id;
    o->owner = parent;
    model_bank_bind_object_parts(o, 5, RESOURCE_TABLE[parent->id]);
    o->enabled = 1;
    o->flags = 31;
    o->kind = 33;
    o->position = parent->position;
    o->position.y += 100.0f;
    o->rotation = parent->rotation;
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    o->variant = variant;
    o->models[0]->active = 1;
    o->models[0]->flags = 15;
    model_bank_bind_single_part(o->models[1], 0, 15, RESOURCE_TABLE[parent->id]);
    o->models[1]->active = 1;
    o->models[1]->flags = 1055;
    o->models[1]->link = o->models[0]->matrix;
    o->models[1]->position.y += 220.0f;
    o->models[1]->scale.y = 0.7f;
    o->models[1]->alpha = 0.0f;
    model_bank_bind_single_part(o->models[2], 1, 15, RESOURCE_TABLE[parent->id]);
    o->models[2]->active = 1;
    o->models[2]->flags = 543;
    o->models[2]->link = o->models[0]->matrix;
    o->models[2]->position.y += 220.0f;
    o->models[2]->scale.y = 0.7f;
    o->models[2]->color.x = 0.0f;
    o->models[2]->color.y = 0.0f;
    o->models[2]->color.z = 0.0f;
}
