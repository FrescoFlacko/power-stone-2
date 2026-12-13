/* @unit 0c12e10c-0c12e584 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef Ang3 Angles;


typedef struct EffectDef {
    int kind, arg;
    short flags;
    char pad0a[2];
    Vec3 scale;
    Angles rotation;
    float alpha;
} EffectDef;

typedef struct Object {
    char field00;
    signed char id;
    char pad02[2];
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state, b21, b22, b23;
    char pad18[3];
    signed char b27;
    short timer, field1e, field20, subtype;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad58[0xa8 - 0x58];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc0 - 0xae];
    int part_count;
    EffectModel *models[4];
} Object;

extern int player_effect_model_banks[];
extern EffectDef effect_four_part_envelope_defs[];
extern int effect_four_part_envelope_part_count;

extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(EffectModel *, int, int, int);
extern void object_destroy_and_unlink(struct Object *);

void effect_tick_four_part_envelope(struct Object *e);

void effect_spawn_four_part_envelope(Object *parent)
{
    Object *created;
    int i;
    EffectDef *table;
    if ((created = object_create_with_initializer(5, 0, effect_four_part_envelope_part_count)) == 0)
        return;
    table = effect_four_part_envelope_defs;
    i = 0;
    while (i < created->part_count) {
        EffectModel *model;
        EffectDef *def;
        model = *(EffectModel **)((char *)created->models + i * 4);
        model_bank_bind_single_part(model, (def = &table[i], def->kind), table[i].arg,
                                    player_effect_model_banks[parent->id]);
        model->flags = def->flags;
        model->alpha = def->alpha;
        model->scale = def->scale;
        model->rotation = def->rotation;
        i++;
    }
    created->enabled = 1;
    created->flags = 31;
    created->kind = 33;
    created->id = parent->id;
    created->update = effect_tick_four_part_envelope;
    created->position = parent->position;
    created->rotation.x = (created->rotation.y = (created->rotation.z = 0));
    created->velocity.x = (created->velocity.y = (created->velocity.z = 0.0f));
    created->scale.x = (created->scale.y = (created->scale.z = 1.0f));
    created->owner = parent;
    created->b27 = 0;
    created->state = 0;
    created->b21 = 0;
    created->b22 = 0;
    created->b23 = 0;
    created->timer = 20;
    created->field1e = 18;
    created->field20 = 1;
    created->subtype = 10;
}

void effect_tick_four_part_envelope(Object *e)
{
    switch (e->b27) {
    case 0:
        switch (e->state) {
        case 0:
            e->models[0]->scale.x -= 0.05f;
            e->models[0]->scale.y += 0.1f;
            e->models[0]->scale.z -= 0.05f;
            if ((--e->timer) == 0) {
                e->models[0]->active = 0;
                ++e->state;
            }
            break;
        case 1:
            break;
        }
        switch (e->b21) {
        case 0:
            e->models[1]->scale.x += 0.02f;
            e->models[1]->scale.y += 0.02f;
            e->models[1]->scale.z += 0.02f;
            if (e->field1e-- == 0) {
                e->field1e = 2;
                ++e->b21;
            }
            break;
        case 1:
            e->models[1]->scale.x += 0.02f;
            e->models[1]->scale.y += 0.02f;
            e->models[1]->scale.z += 0.02f;
            if (!((e->models[1]->alpha = (float)e->field1e / 2.0f) > 0.0f)) {
                e->models[1]->alpha = 0.0f;
                e->models[1]->active = 0;
                ++e->b21;
            }
            e->field1e--;
            break;
        case 2:
            break;
        }
        switch (e->b22) {
        case 0:
            if ((--e->field20) == 0) {
                e->field20 = 18;
                ++e->b22;
            }
            break;
        case 1:
            e->models[2]->scale.x += 0.04f;
            e->models[2]->scale.y += 0.01f;
            e->models[2]->scale.z += 0.04f;
            e->models[2]->rotation.y += 4096;
            if (e->field20-- == 0) {
                e->field20 = 2;
                ++e->b22;
            }
            break;
        case 2:
            e->models[2]->scale.x += 0.04f;
            e->models[2]->scale.y += 0.01f;
            e->models[2]->scale.z += 0.04f;
            e->models[2]->rotation.y += 4096;
            if (!((e->models[2]->alpha = (float)e->field20 / 2.0f) > 0.0f)) {
                e->models[2]->alpha = 0.0f;
                e->models[2]->active = 0;
                ++e->b22;
            }
            e->field20--;
            break;
        case 3:
            break;
        }
        switch (e->b23) {
        case 0:
            if ((--e->subtype) == 0) {
                e->subtype = 18;
                ++e->b23;
            }
            break;
        case 1:
            e->models[3]->scale.x += 0.04f;
            e->models[3]->scale.y += 0.01f;
            e->models[3]->scale.z += 0.04f;
            e->models[3]->rotation.y += 4096;
            if (e->subtype-- == 0) {
                e->subtype = 2;
                ++e->b23;
            }
            break;
        case 2:
            e->models[3]->scale.x += 0.04f;
            e->models[3]->scale.y += 0.01f;
            e->models[3]->scale.z += 0.04f;
            e->models[3]->rotation.y += 4096;
            if (!((e->models[3]->alpha = (float)e->subtype / 2.0f) > 0.0f)) {
                e->models[3]->alpha = 0.0f;
                e->models[3]->active = 0;
                e->b27 = 10;
                ++e->b23;
            }
            e->subtype--;
            break;
        case 3:
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
