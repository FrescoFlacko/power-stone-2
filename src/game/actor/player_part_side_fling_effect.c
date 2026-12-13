/* @unit 0c142430-0c1425dc @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
extern const int player_part_side_fling_models[];
typedef ModelPart Model;
typedef struct {
    Model *models[0x3938 / 4];
} PlayerModelSlot;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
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
    Model *parts[1];
};
extern int player_effect_model_banks[];
extern PlayerModelSlot player_table_node0[];
#define player_part_side_fling_models (player_part_side_fling_models)
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);
void player_part_side_fling_tick(Obj *);

void player_part_side_fling_spawn(Obj *p, int side)
{
    register Obj *o;
    int angle;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(9, player_effect_model_banks[p->id]))) != 0) {
        model_bank_bind_object_parts(o, 9, player_effect_model_banks[p->id]);
        o->fade = 15;
        o->s169 = p->s169;
        o->callback = player_part_side_fling_tick;
        o->id = p->id;
        o->variant = side;
        matrix_extract_origin_thunk(
            player_table_node0[p->id].models[(player_part_side_fling_models)[side]]->transform,
            &o->position);
        o->rotation.y = p->rotation.y;
        if (o->variant != 0)
            angle = o->rotation.y + 16384;
        else
            angle = o->rotation.y - 16384;
        angle += ((rand() % 5) - 2) * 1820;
        o->velocity.z = math_cos_angle16(angle) * 5.0f;
        o->velocity.x = math_sin_angle16(angle) * 5.0f;
        o->velocity.y = 10.0f;
        o->accel.y = -1.0f;
        o->accel.x = (o->accel.z = 0.0f);
        o->timer = 30;
    }
}

void player_part_side_fling_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->visible = 1;
    case 1:
        (*(e->parts + 0))->rotation.x -= 546;
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->accel);
        if ((--e->timer) <= 0)
            object_destroy_and_unlink(e);
        break;
    }
}
