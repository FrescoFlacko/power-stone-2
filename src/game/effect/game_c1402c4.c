/* @unit 0c1402c4-0c140464 @fill 00 */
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
extern void effect_update_expanding_ring(Object *);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(EffectModel *, int, int, int);

/* manual: initialize the sixteen-model ring with each model's animation bank. */
void effect_spawn_expanding_ring(Object *parent, int unused)
{
    Object *o;
    if ((o = object_create_with_initializer(5, 0, 16)) == 0)
        return;
    o->update = effect_update_expanding_ring;
    o->id = -1;
    o->owner = parent;
    o->enabled = 1;
    o->flags = 15;
    o->kind = 33;
    o->rotation = parent->rotation;
    o->position = parent->position;
    {
        EffectModel *m = o->models[0];
        model_bank_bind_single_part(m, 0, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[1];
        model_bank_bind_single_part(m, 1, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[2];
        model_bank_bind_single_part(m, 2, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[3];
        model_bank_bind_single_part(m, 2, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[4];
        model_bank_bind_single_part(m, 2, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[5];
        model_bank_bind_single_part(m, 2, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[6];
        model_bank_bind_single_part(m, 3, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[7];
        model_bank_bind_single_part(m, 3, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[8];
        model_bank_bind_single_part(m, 3, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[9];
        model_bank_bind_single_part(m, 4, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[10];
        model_bank_bind_single_part(m, 4, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[11];
        model_bank_bind_single_part(m, 4, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[12];
        model_bank_bind_single_part(m, 4, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[13];
        model_bank_bind_single_part(m, 4, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[14];
        model_bank_bind_single_part(m, 4, 16, RESOURCE_TABLE[parent->id]);
    }
    {
        EffectModel *m = o->models[15];
        model_bank_bind_single_part(m, 4, 16, RESOURCE_TABLE[parent->id]);
    }
}
