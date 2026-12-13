/* @unit 0c12ae74-0c12b034 @fill 00 -extra=a=400 */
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
    char pad16[5];
    signed char odd;
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, acceleration;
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
    char pad260[34];
    signed char event_mode;
    char pad295[7];
    short collision_height;
};


extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_player_animation(Obj *, int);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void effect_tick_lofted_projectile(Obj *);
extern int player_effect_model_banks[];
extern float effect_lofted_radial_pair_radii[], effect_lofted_radial_pair_angles[];
typedef struct {
    Obj *object;
    char pad[0x3938 - 4];
} Anchor;
extern Anchor player_table_node0[];
void effect_spawn_lofted_radial_pair(Obj *owner, unsigned char variant)
{
    Obj *e;
    int count = model_bank_get_part_count(6, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(1, 0, count)) == 0)
        return;
    e->head.callback = effect_tick_lofted_projectile;
    e->id = owner->id;
    e->owner = owner;
    model_bank_bind_object_parts(e, 6, player_effect_model_banks[owner->id]);
    e->enabled = 1;
    e->flags = 31;
    e->kind = 33;
    e->rotation = owner->rotation;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    matrix_extract_origin_thunk(&player_table_node0[owner->id].object->position, &e->position);
    e->position.x +=
        effect_lofted_radial_pair_radii[variant] *
        math_cos_angle16((int)(effect_lofted_radial_pair_angles[variant] * 65536.0f / 360.0f) +
                         16384);
    e->position.z +=
        effect_lofted_radial_pair_radii[variant] *
        math_sin_angle16((int)(effect_lofted_radial_pair_angles[variant] * 65536.0f / 360.0f) +
                         16384);
    e->index = variant;
    e->models[0]->active = 1;
    e->models[0]->flags = 15;
    e->models[1]->active = 1;
    e->models[1]->flags = 15;
    collision_body_config_set(e, 1, 48, 0, 256, ~(1 << e->id), 0, 240);
    actor_select_player_animation(e, 102);
    e->event_mode = 2;
}
