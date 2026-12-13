/* @unit 0c12d070-0c12d268 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef Ang3s Contact;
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
    char pad260[38];
    Contact contact;
    char pad304[748];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern Obj *object_create_with_initializer(int, int, int);
extern int player_effect_model_banks[];
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
void effect_update_growing_model(Obj *);
void effect_spawn_growing_model(Obj *owner, signed char phase)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = owner->id;
        e->head.callback = effect_update_growing_model;
        e->position = owner->position;
        e->velocity.x = e->velocity.y = e->velocity.z = 0.0f;
        e->scale.x = e->scale.y = e->scale.z = 1.0f;
        e->enabled = 1;
        e->flags = 33;
        e->kind = 33;
        e->phase = phase;
        e->subphase = 0;
        switch (phase) {
        case 0:
            model_bank_bind_part_origin(e->models[0], 0, 1, player_effect_model_banks[e->id]);
            e->models[0]->active = 0;
            e->models[0]->flags = 543;
            e->models[0]->red = 1.0f;
            e->models[0]->green = 1.0f;
            e->models[0]->blue = 1.0f;
            e->models[0]->scale.x = 0.0f;
            e->models[0]->scale.y = 0.0f;
            e->models[0]->scale.z = 0.0f;
            e->models[0]->position.y += 150.0f;
            e->models[0]->position.z += 200.0f;
            e->owner = owner;
            e->timer = 4;
            break;
        }
    }
}
void effect_update_growing_model(Obj *e)
{
    Contact *contact = &e->contact;
    contact->x = contact->y = contact->z = 0;
    switch (e->phase) {
    case 0:
        switch (e->subphase) {
        case 0:
            if (--e->timer == 0) {
                e->models[0]->active = 1;
                e->timer = 30;
                e->subphase++;
            }
            break;
        case 1:
            e->models[0]->scale.x += 0.07000000029802322f;
            e->models[0]->scale.y += 0.07000000029802322f;
            e->models[0]->scale.z += 0.07000000029802322f;
            if (--e->timer == 0) {
                e->timer = 10;
                e->subphase++;
            }
            break;
        case 2: {
            Model *m;
            if (!(0.0f < (e->models[0]->blue = (float)e->timer / 10.0f)))
                e->phase = 10;
            e->timer--;
            m = e->models[0], m->red = m->green = m->blue;
            break;
        }
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
