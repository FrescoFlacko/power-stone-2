/* @unit 0c14ada0-0c14af80 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct Owner {
    signed char active, id;
    char pad2[14101 - 2];
    signed char action;
} Owner;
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
extern int model_bank_bind_single_part(Model *, int, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int player_model_banks_b[][2];
extern Vec3 effect_spinning_attachment_zero_scale;
void effect_update_spinning_attachment(Obj *);
void effect_spawn_spinning_attachment(Owner *owner, int side, int timer, void *tag, Vec3 *position)
{
    Obj *e;
    Model *m;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        m = e->models[0];
        model_bank_bind_single_part(m, 0, 10, player_model_banks_b[owner->id][0]);
        m->scale = effect_spinning_attachment_zero_scale;
        m->red = m->green = m->blue = 1.0f;
        e->head.callback = effect_update_spinning_attachment;
        e->id = owner->id;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->owner = owner;
        e->attachment = tag;
        e->position = *position;
        e->variant = side;
        e->timer = timer;
        if (side < 0) {
            e->scale.y = 1.0f;
            e->scale.x = e->scale.z = 1.5f;
        } else {
            e->scale.x = e->scale.y = e->scale.z = 1.0f;
            if (side == 0) {
                e->position.y -= 110.5999984741211f;
                e->rotation.z = -16384;
            } else if (side == 1) {
                e->position.y -= 110.5999984741211f;
                e->rotation.z = 16384;
            }
        }
    }
}
void effect_set_spinning_attachment_frame(int player, Model *m, int animation, int frame)
{
    model_bank_bind_part_origin(m, animation + frame, 10, player_model_banks_b[player][0]);
}
void effect_update_spinning_attachment(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->delay = 0;
        e->index = 3;
    case 1:
        if (e->variant < 0 ? 1 : e->owner->action == 7) {
            if (--e->index <= 0) {
                e->index = 3;
                e->delay++;
                if (e->delay > 3)
                    e->delay = 0;
                effect_set_spinning_attachment_frame(e->id, e->models[0], 0, e->delay);
            }
            e->models[0]->rotation.y += 3094;
            if (--e->timer > 0)
                break;
        }
        object_destroy_and_unlink(e);
        break;
    }
}
