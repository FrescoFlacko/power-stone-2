/* @unit 0c13cc84-0c13ce2c @fill EE */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef struct {
    Model *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
typedef struct Player {
    signed char active, id;
    char pad2[38];
    Vec3 position;
    Ang3 rotation;
    char pad64[105];
    signed char s169;
    char pad170[0x3715 - 170];
    signed char mode;
} Player;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Player *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    short mode;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[68];
    signed char visible, s169;
    char pad170[2];
    short fade;
    char pad174[22];
    void *parts[8];
};
extern int player_model_banks[][2];
extern PlayerModelSlot player_table_node8[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(void *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
void effect_player_drop_bounce_tick(Obj *);

void effect_spawn_player_drop_bounce(Player *p)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        void *model = o->parts[0];
        model_bank_bind_part_origin(model, 0, 1, player_model_banks[p->id][0]);
        o->visible = 1;
        o->fade = 0x400f;
        o->s169 = p->s169;
        o->id = p->id;
        o->callback = effect_player_drop_bounce_tick;
        o->owner = p;
        o->mode = p->mode;
        o->rotation.y = p->rotation.y;
        matrix_extract_origin_thunk(player_table_node8[p->id].model->transform, &o->position);
    }
}

void effect_player_drop_bounce_tick(Obj *e)
{
    Player *owner = e->owner;
    if (owner->mode != e->mode) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 60;
        matrix_extract_origin_thunk(player_table_node8[owner->id].model->transform, &e->position);
        e->velocity.y = -20.0f;
        e->accel.y = -2.0f;
    case 1:
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->accel);
        switch (e->subphase) {
        case 0:
            if (!(e->position.y > owner->position.y)) {
                e->subphase++;
                e->position.y = owner->position.y;
                e->velocity.y = 15.0f;
                e->accel.y = -1.0f;
                e->velocity.x = math_sin_angle16(e->rotation.y) * 15.0f;
                e->velocity.z = math_cos_angle16(e->rotation.y) * 15.0f;
            }
            break;
        case 1:
            e->rotation.y += 5461;
            break;
        }
        if (--e->timer <= 0)
            object_destroy_and_unlink(e);
        break;
    }
}
