/* @unit 0c14dc44-0c14de18 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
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
    Obj *owner;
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
    char pad260[120];
    float overlay_alpha;
    char pad384[668];
    struct {
        Vec3 target;
        float distance;
    } state;
};


typedef struct {
    signed char active, id;
    char pad2[167];
    signed char kind;
    char pad170[11248 - 170];
    Model body0, body1, body2;
} Owner;
extern int aux_model_bank;
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void effect_sync_selected_part(Obj *);
extern int model_bank_bind_single_part(Model *, int, int, int);
void effect_spawn_three_part_attachment(Owner *owner)
{
    Obj *e;
    Model *m;
    int count = model_bank_get_part_count(25, aux_model_bank);
    if ((e = object_create_with_initializer(2, 0, count + 1)) == 0)
        return;
    e->id = owner->id;
    e->head.callback = effect_sync_selected_part;
    e->enabled = 1;
    e->flags = 15;
    e->kind = owner->kind;
    e->rotation.x = e->rotation.y = e->rotation.z = 0;
    e->position.x = e->position.y = e->position.z = 0.0f;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->owner = (Obj *)owner;
    e->overlay_alpha = 1.0f;
    m = e->models[0];
    model_bank_bind_single_part(m, 0, 25, aux_model_bank);
    m->active = 1;
    m->flags = 1055;
    m->position.x = 0.0f;
    m->position.y = -8.0f;
    m->position.z = -47.0f;
    m->rotation.x = 49152;
    m->rotation.y = m->rotation.z = 0;
    m->scale.x = m->scale.y = m->scale.z = 0.5f;
    m->alpha = 1.0f;
    m->anchor = &owner->body0;
    m = e->models[1];
    model_bank_bind_single_part(m, 0, 25, aux_model_bank);
    m->active = 1;
    m->flags = 1055;
    m->position.x = 0.0f;
    m->position.y = -8.0f;
    m->position.z = 42.0f;
    m->rotation.x = 49152;
    m->rotation.y = 32768;
    m->rotation.z = 0;
    m->scale.x = m->scale.y = m->scale.z = 0.5f;
    m->alpha = 1.0f;
    m->anchor = &owner->body1;
    m = e->models[2];
    model_bank_bind_single_part(m, 1, 25, aux_model_bank);
    m->active = 1;
    m->flags = 1055;
    m->position.x = 0.0f;
    m->position.y = -8.0f;
    m->position.z = 42.0f;
    m->rotation.x = 49152;
    m->rotation.y = 32768;
    m->rotation.z = 0;
    m->scale.x = m->scale.y = m->scale.z = 0.5f;
    m->alpha = 1.0f;
    m->anchor = &owner->body2;
}
