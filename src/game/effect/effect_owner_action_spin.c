/* @unit 0c128f64-0c129108 @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    float value[16];
} Matrix;
typedef struct Owner {
    signed char active, id;
    char pad2[38];
    Vec3 position;
    char pad52[14049];
    signed char action;
} Owner;
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    float alpha, red, green, blue;
    char pad24[4];
    Matrix transform;
    void *anchor;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
} Model;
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
    char padae[18];
    int model_count;
    Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(Matrix *, Vec3 *);
extern int player_effect_model_banks[];
extern int effect_owner_action_spin_hand_nodes[2];
typedef struct {
    Model *models[16];
    char pad64[0x3938 - 64];
} PlayerSlot;
extern PlayerSlot player_table_node0[];
void effect_tick_owner_action_spin(Obj *);
void effect_spawn_owner_action_spin(Owner *owner)
{
    Obj *e;
    model_bank_get_part_count(14, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->head.callback = effect_tick_owner_action_spin;
        e->id = -1;
        e->owner = owner;
        model_bank_bind_single_part(e->models[0], 1, 14, player_effect_model_banks[owner->id]);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        matrix_extract_origin_thunk(&player_table_node0[owner->id]
                                         .models[effect_owner_action_spin_hand_nodes[0]]
                                         ->transform,
                                    &e->position);
        e->position.y = owner->position.y;
    }
}
void effect_tick_owner_action_spin(Obj *e)
{
    Model *m;
    if (e->owner->action != 26) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 543;
        e->models[0]->scale.x = e->models[0]->scale.y = e->models[0]->scale.z = 0.0f;
        e->models[0]->red = e->models[0]->green = e->models[0]->blue = 1.0f;
        e->timer = 1;
        e->phase++;
    case 1:
        if (--e->timer == 0) {
            e->timer = 10;
            e->phase++;
        }
        break;
    case 2:
        e->models[0]->rotation.y += 1274;
        m = e->models[0];
        m->scale.x = m->scale.y = (m->scale.z += 0.10000000149011612f);
        if (--e->timer == 0) {
            e->timer = 200;
            e->phase++;
        }
        break;
    case 3:
        e->models[0]->rotation.y += 1274;
        if (--e->timer == 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
