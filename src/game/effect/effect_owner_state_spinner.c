/* @unit 0c131258-0c1313d4 @fill 00 -extra=a=400 */
#include "ps2_actor.h"
#include "ps2_math.h"
typedef Ang3 Angles;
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
    Angles rotation;
    Vec3 scale;
    char pad4c[32];
    Vec3 model_position;
    Angles model_rotation;
    Vec3 model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    Obj *models[16];
};

extern Obj *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int model_bank_bind_single_part(Obj *, int, int, int);
extern int player_effect_model_banks[];
extern Vec3 effect_owner_state_spinner_scale;
typedef struct {
    char pad0[0x3715];
    signed char state;
} OwnerState;
typedef struct {
    Obj *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
extern PlayerModelSlot player_table_node21[];
extern PlayerMotionColumn player_table_aura_action[];
#define PLAYER_MODEL(e) (player_table_node21[(e)->id].model)
#define PLAYER_ACTION(e) (player_table_aura_action[(e)->id].motion)
void effect_tick_owner_state_spinner(Obj *e)
{
    switch (e->phase) {
    case 0:
        if (((OwnerState *)e->owner)->state != 7 || PLAYER_MODEL(e)->model_scale.z > 16.0f ||
            PLAYER_ACTION(e) != 283) {
            e->phase++;
            object_destroy_and_unlink(e);
            break;
        }
        e->position = e->owner->position;
        e->rotation.x = e->owner->rotation.x + 3640;
        e->rotation.y = e->owner->rotation.y;
        e->models[0]->model_rotation.y += 2730;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
void effect_spawn_owner_state_spinner(Obj *owner)
{
    Obj *e, *m;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = owner->id;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->timer = 0;
        e->owner = owner;
        e->position.x = e->position.z = e->position.y = 0.0f;
        e->rotation.x = owner->rotation.x + 3640;
        e->rotation.z = owner->rotation.z;
        e->rotation.y = owner->rotation.y;
        e->scale.x = e->scale.z = 1.0f;
        e->head.callback = effect_tick_owner_state_spinner;
        m = e->models[0];
        model_bank_bind_single_part(m, 1, 4, player_effect_model_banks[owner->id]);
        m->active = 1;
        m->head.model.flags = 15;
        m->model_scale = effect_owner_state_spinner_scale;
        m->model_rotation.x = 0;
        m->model_rotation.z = 0;
        m->model_rotation.y = -16384;
        m->model_position.y = 100.0f;
    }
}
