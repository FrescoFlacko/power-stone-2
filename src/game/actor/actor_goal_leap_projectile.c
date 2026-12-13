/* @unit 0c1224ec-0c122714 @fill 00 @poolalign 4 -extra=a=400 */
#include "ps2_actor_tables.h"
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
    char pad260[792];
    struct Profile {
        signed char phase, subphase;
        char rest[14];
    } profile;
};

extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int), player_effect_model_banks[];
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void actor_goal_leap_projectile_tick(Obj *);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, int, int, int,
                                      int);
extern void actor_select_player_animation(Obj *, int);
typedef ModelPart PlayerModel;
extern PlayerModelColumn player_table_node8[];
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern float math_sin_angle16(int), math_cos_angle16(int);
void actor_spawn_goal_leap_projectile(Obj *owner, signed char phase)
{
    Obj *e;
    Model *m;
    int i = model_bank_get_part_count(0, player_effect_model_banks[owner->id]);
    if (!i)
        return;
    if ((e = object_create_with_initializer(1, 0, 2)) == 0)
        return;
    model_bank_bind_single_part(e->models[0], 0, 0, player_effect_model_banks[owner->id]);
    model_bank_bind_single_part(e->models[1], 1, 0, player_effect_model_banks[owner->id]);
    e->id = owner->id;
    e->head.callback = actor_goal_leap_projectile_tick;
    e->position = owner->position;
    e->rotation = owner->rotation;
    e->scale.x = (e->scale.y = (e->scale.z = 1.0f));
    matrix_extract_origin_thunk(player_table_node8[owner->id].model->transform, &e->position);
    e->enabled = 1;
    e->flags = 15;
    e->kind = 33;
    i = 0;
    while (i < e->model_count) {
        e->models[i]->active = 1;
        e->models[i]->flags = 31;
        (m = e->models[i])->scale.z = 1.0f;
        m->scale.y = 1.0f;
        m->scale.x = 1.0f;
        i++;
    }
    {
        struct Profile *profile = &e->profile;
        profile->phase = 5;
        profile->subphase = 0;
    }
    e->owner = owner;
    e->timer = 180;
    collision_body_config_set(e, 1, 58, 0, 256, ~(1 << e->id), 0, 240);
    e->phase = phase;
    switch (phase) {
    case 0:
        goto normal;
    case 1:
        goto turn;
    turn:
        e->rotation.x = (unsigned short)(e->rotation.x + 8192);
    normal:
        e->frame = 1;
        e->delay = 0;
        actor_select_player_animation(e, 96);
        return;
    case 2:
        e->velocity.x = math_sin_angle16(e->rotation.y) * 30.0f;
        e->velocity.y = 0.0f;
        e->velocity.z = math_cos_angle16(e->rotation.y) * 30.0f;
        actor_select_player_animation(e, 96);
        return;
    case 3:
        goto turn_and_launch;
    turn_and_launch:
        e->rotation.x = (unsigned short)(e->rotation.x + 8192);
        e->velocity.x = math_sin_angle16(e->rotation.y) * 30.0f;
        e->velocity.z = math_cos_angle16(e->rotation.y) * 30.0f;
        e->velocity.y = -(math_sin_angle16(e->rotation.x) * 30.0f);
        actor_select_player_animation(e, 96);
        return;
    default:
        return;
    }
}
