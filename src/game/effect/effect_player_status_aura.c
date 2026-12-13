/* @unit 0c152f08-0c153178 @fill EE -extra=a=400 */
#include "ps2_math.h"
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad24[4];
    float transform[16];
    float *anchor;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    struct Animation {
        signed char timer, frame, selector, repeats;
    } animation;
} Model;
typedef struct {
    signed char active, id;
    char pad2[166];
    signed char enabled;
    char pad169[14147 - 169];
    unsigned char subtype;
    char pad14148[14378 - 14148];
    short valid;
} Owner;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Owner *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};

extern Obj *object_create_with_initializer(int, int, int);
extern int rand(void), effect_model_bank;
extern signed char effect_status_aura_selector[];
extern void model_bank_bind_part_origin(Model *, int, int, int), object_destroy_and_unlink(Obj *),
    matrix_extract_origin_thunk(float *, Vec3 *);
typedef struct {
    Model *models[16];
    char pad64[0x3938 - 64];
} PlayerSlot;
extern PlayerSlot player_table_node0[];
void effect_tick_status_aura(Obj *);
void effect_spawn_status_aura(Owner *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 1, 1)) != 0) {
        e->id = -1;
        e->head.callback = effect_tick_status_aura;
        e->enabled = 1;
        e->flags = 33;
        e->kind = 1;
        e->rotation.x = e->rotation.y = e->rotation.z = 0;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->owner = owner;
        model_bank_bind_part_origin(e->models[0], 0, 29, effect_model_bank);
        e->models[0]->active = 1;
        e->models[0]->flags = 15;
        e->models[0]->rotation.z = (rand() % 16) * 4096;
    }
}
void effect_tick_status_aura(register Obj *e)
{
    Owner *owner = e->owner;
    Model *m;
    struct Animation *a;
    int active, old;
    if (!owner->valid || owner->subtype != 96 || !owner->enabled)
        e->phase = 2;
    switch (e->phase) {
    case 0:
        e->phase++;
        m = e->models[0];
        m->position.z = 50.0f;
        a = &m->animation;
        a->frame = 0;
        a->timer = 2;
        a->selector = effect_status_aura_selector[0];
        a->repeats = 13;
        m->scale.x = m->scale.y = m->scale.z = 2.0f;
    case 1:
        active = 0;
        if (e->models[0]->active) {
            active++;
            m = e->models[0];
            a = &m->animation;
            matrix_extract_origin_thunk(
                player_table_node0[e->owner->id].models[a->selector]->transform, &e->position);
            if (--a->timer == 0) {
                a->timer = 2;
                if (++a->frame < 4)
                    model_bank_bind_part_origin(m, a->frame, 29, effect_model_bank);
                else if (--a->repeats != 0) {
                    a->frame = 0;
                    model_bank_bind_part_origin(m, a->frame, 29, effect_model_bank);
                    old = m->rotation.z;
                    m->rotation.z = (rand() % 16) * 4096;
                    if (m->rotation.z == old)
                        m->rotation.z = (m->rotation.z + 16384) & 0xf000;
                } else
                    m->active = 0;
            }
        }
        if (active == 0)
            e->phase++;
        break;
    case 2:
        object_destroy_and_unlink(e);
        break;
    }
}
