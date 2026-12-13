/* @unit 0c1425dc-0c142868 @fill 00 */
#include "ps2_effect.h"
#include "ps2_math.h"
#include "ps2_render.h"
/* Twin counter-rotating rings on the player: tint in, track the hand height, hold and fade out. */
typedef Vec3i Int3;
typedef struct {
    int index, resource;
} PartSpec;
typedef ModelPart Model;
typedef ModelPart SlotModel;
typedef struct {
    SlotModel *models[1];
    char pad4[0x3938 - 4];
} PlayerModels;
typedef struct Object Object;
struct Object {
    signed char active, id;
    char pad2[2];
    void (*update)(Object *);
    char pad8[8];
    Object *owner;
    signed char phase, sub;
    char pad16[2];
    signed char busy;
    char pad19[3];
    short timer, length;
    char pad20[8];
    Vec3 position;
    char pad34[0x40 - 0x34];
    Vec3 scale;
    char pad4c[0x64 - 0x4c];
    Vec3 anchor_position;
    char pad70[0xa4 - 0x70];
    Vec3 *anchor;
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[2];
    EffectColor tint;
    char padc0[4];
    Model *parts[2];
};
extern EffectColor effect_counter_ring_tints[];
extern PartSpec effect_counter_ring_part_specs[];
extern int player_effect_model_banks[];
extern PlayerModels player_table_node0[];
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
void effect_tick_counter_rotating_rings(Object *e);

void effect_spawn_counter_rotating_rings(Object *p, int length)
{
    Object *o;
    unsigned int i;
    int offset;
    PartSpec *d, *spec;
    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        i = 0;
        d = effect_counter_ring_part_specs;
        for (offset = 0; i < 2; i++, offset = offset + 4) {
            {
                Model *part = *(Model **)((char *)o->parts + offset);
                int resource = (spec = d++)->resource;
                model_bank_bind_single_part(part, spec->index, resource,
                                            player_effect_model_banks[p->id]);
            }
        }
        o->parts[1]->rotation.y = 0x8000;
        o->flags = 0x20f;
        o->mode = p->mode;
        o->tint.value[0] = 0.0f;
        o->tint.value[3] = 0.0f;
        o->tint.value[2] = 0.0f;
        o->tint.value[1] = 0.0f;
        o->update = effect_tick_counter_rotating_rings;
        o->id = p->id;
        o->anchor = &p->anchor_position;
        o->timer = 0;
        o->length = length - 38;
        o->owner = p;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
    }
}

void effect_tick_counter_rotating_rings(Object *e)
{
    float t;
    Vec3 pos;
    e->parts[0]->rotation.x += 5461;
    e->parts[1]->rotation.x -= 5461;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->sub = 0;
        e->visible = 1;
    case 1:
        if (!e->owner->busy) {
            object_destroy_and_unlink(e);
            break;
        }
        switch (e->sub) {
        case 0:
            e->timer++;
            if (e->timer >= 23) {
                e->timer = 0;
                e->sub++;
            }
            break;
        case 1:
            e->timer++;
            t = (float)e->timer / (float)e->length;
            e->tint.value[1] = effect_counter_ring_tints[e->id].value[1] * t;
            e->tint.value[2] = effect_counter_ring_tints[e->id].value[2] * t;
            e->tint.value[3] = effect_counter_ring_tints[e->id].value[3] * t;
            matrix_extract_origin_thunk(player_table_node0[e->id].models[0]->transform, &pos);
            e->position.y = pos.y - e->owner->position.y;
            if (e->timer >= e->length) {
                e->timer = 15;
                e->sub++;
            }
            break;
        case 2:
            if (--e->timer <= 0) {
                e->phase++;
                e->timer = e->length = 15;
            }
            break;
        }
        break;
    case 2:
        t = (float)e->timer / (float)e->length;
        e->tint.value[1] = effect_counter_ring_tints[e->id].value[1] * t;
        e->tint.value[2] = effect_counter_ring_tints[e->id].value[2] * t;
        e->tint.value[3] = effect_counter_ring_tints[e->id].value[3] * t;
        if (--e->timer <= 0)
            object_destroy_and_unlink(e);
        break;
    }
}
