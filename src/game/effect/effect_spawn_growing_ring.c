/* @unit 0c13e268-0c13e518 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart PlayerModel;
typedef struct {
    PlayerModel *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
typedef struct Part {
    signed char flag;
    char pad1[5];
    short w6;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char state, sub;
    char pad22[6];
    short timer;
    char pad30[2];
    short frame_timer, frame;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, accel;
    char pad100[68];
    signed char s168, s169;
    char pad170[2];
    short w172;
    char pad174[6];
    Vec3 color;
    char pad192[4];
    Part *parts[1];
};
extern int player_effect_model_banks[];
extern PlayerModelSlot player_table_node4[];
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Part *, int, int, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_player_animation(Obj *, int);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
void effect_growing_ring_tick(Obj *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void object_destroy_and_unlink(Obj *);

void effect_spawn_growing_ring(Obj *p, signed char sound)
{
    Obj *o;
    if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
        o->id = p->id;
        o->callback = effect_growing_ring_tick;
        o->position = p->position;
        o->variant = sound;
        o->rotation = p->rotation;
        o->scale.x = o->scale.y = o->scale.z = 0.5f;
        o->s168 = 0;
        o->w172 = 561;
        o->s169 = 33;
        o->color.x = o->color.y = o->color.z = 1.0f;
        model_bank_bind_part_origin(o->parts[0], 0, 4, player_effect_model_banks[o->id]);
        o->parts[0]->flag = 1;
        o->parts[0]->w6 = 15;
        o->s168 = 1;
        if (sound) {
            collision_body_config_set(o, 1, 50, 2, 256, ~(1 << o->id), 0, 240);
            actor_select_player_animation(o, 99);
        }
        matrix_extract_origin_thunk(player_table_node4[o->id].model->transform, &o->position);
        o->owner = p;
    }
}

void effect_cycle_six_model_frames(Obj *e)
{
    if (--e->frame_timer < 0) {
        e->frame_timer = 4;
        if (++e->frame > 5)
            e->frame = 0;
        model_bank_bind_part_origin(e->parts[0], e->frame, 4, player_effect_model_banks[e->id]);
    }
}

void effect_growing_ring_tick(Obj *e)
{
    int angle;
    switch (e->state) {
    case 0:
        e->state++;
        e->sub = 0;
        e->timer = 16;
        angle = e->rotation.y;
        e->velocity.x = math_sin_angle16(angle) * 32.0f;
        e->velocity.z = math_cos_angle16(angle) * 32.0f;
        e->velocity.y = 0.0f;
        e->accel.x = e->velocity.x / -32.0f;
        e->accel.z = e->velocity.z / -32.0f;
        e->accel.y = 0.1f;
    case 1:
        switch (e->sub) {
        case 0:
            if (--e->timer <= 0)
                e->sub++;
            e->scale.z += 0.01f;
            if (e->scale.z >= 1.0f)
                e->scale.z = 1.0f;
            e->scale.x = e->scale.y = e->scale.z;
            break;
        default:
            e->color.x -= 0.1f;
            e->color.y = e->color.z = e->color.x;
            if (e->color.x <= 0.0f) {
                e->color.x = e->color.y = e->color.z = 0.0f;
                e->state++;
            }
            break;
        }
        effect_cycle_six_model_frames(e);
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->accel);
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
