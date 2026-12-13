/* @unit 0c14a4c0-0c14a7c0 @fill 00 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[16];
    Vec3 scale;
    char pad36[4];
    float transform[16];
    float *anchor;
    char pad108[20];
    int rotation;
    Vec3 position;
} Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, index;
    char pad2[2];
    void (*update)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad22[5];
    signed char alive;
    short timer;
    char pad30[4];
    short delay;
    char pad36[4];
    Vec3 position;
    char pad52[112];
    float *anchor;
    signed char enabled, kind;
    char pad170[2];
    short flags;
    char pad174[22];
    Model *models[16];
};
typedef struct {
    signed char model, part;
    char pad2[2];
    Vec3 position;
    float scale;
} Entry;
typedef struct {
    void *resource;
    int tag;
} Resource;
extern Entry effect_anchored_model_trio_rows[];
extern Vec3 effect_anchored_model_trio_positions[], effect_anchored_model_trio_target;
extern Resource player_model_banks_b[];
extern Obj *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void model_bank_bind_single_part(Model *, int, int, void *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
void effect_anchored_model_trio_tick(Obj *e);

void effect_anchored_model_trio_spawn(Obj *owner, int delay)
{
    Obj *o;
    Model *m;
    if ((o = object_create_with_initializer(5, 0, 3)) != 0) {
        int i;
        for (i = 0; i < 3u; i++) {
            Entry *entry;
            m = *(Model **)((char *)o->models + +(i * sizeof(Model *)));
            entry = &effect_anchored_model_trio_rows[i];
            model_bank_bind_single_part(m, entry->model, entry->part,
                                        player_model_banks_b[owner->index].resource);
            m->position.x = m->position.y = m->position.z = 0.0f;
            m->scale.x = m->scale.y = m->scale.z = 1.0f;
            m->flags = 543;
        }
        o->update = effect_anchored_model_trio_tick;
        o->index = owner->index;
        o->flags = 15;
        o->kind = 33;
        o->owner = owner;
        o->anchor = owner->models[8]->transform;
        o->position = effect_anchored_model_trio_positions[0];
        o->delay = delay - 13;
    }
}

void effect_anchored_model_trio_tick(Obj *e)
{
    int i, j;
    Model *m;
    Entry *row;
    Vec3 v;
    switch (e->phase) {
        float s;
    case 0:
        e->phase++;
        e->subphase = 0;
    case 1:
        if (!e->owner->alive) {
            object_destroy_and_unlink(e);
            return;
        }
        switch (e->subphase) {
        case 0:
            e->enabled = 0;
            e->timer = 9;
            e->subphase++;
        case 1:
            if (--e->timer > 0)
                return;
            e->enabled = 1;
            e->timer = 4;
            e->subphase++;
            return;
        case 2:
            for (i = 0; i < 3u; i++) {
                m = *(Model **)((char *)e->models + +(i * sizeof(Model *)));
                row = &effect_anchored_model_trio_rows[i];
                v = row->position;
                vec3_scale_components(&v, 0.25f, 0.25f, 0.25f);
                vector3_add(&m->position, &m->position, &v);
            }
            e->models[0]->rotation += 1092;
            e->models[1]->rotation -= 1092;
            if (--e->timer <= 0) {
                e->timer = 10;
                e->subphase++;
            }
            break;
        default:
            if (e->delay && --e->delay <= 0)
                e->position = effect_anchored_model_trio_positions[1];
            for (j = 0; j < 3u; j++) {
                m = *(Model **)((char *)e->models + +(j * sizeof(Model *)));
                row = &effect_anchored_model_trio_rows[j];
                vector3_subtract(&v, &effect_anchored_model_trio_target, &row->position);
                s = row->scale;
                vec3_scale_components(&v, s, s, s);
                vector3_add(&m->position, &m->position, &v);
                m->scale.x -= s;
                if (m->scale.x < 0.0f)
                    m->scale.x = 0.0f;
                m->scale.y = m->scale.z = m->scale.x;
            }
            e->models[0]->rotation += 1092;
            e->models[1]->rotation -= 1092;
            if (--e->timer <= 0)
                object_destroy_and_unlink(e);
        }
    }
}
