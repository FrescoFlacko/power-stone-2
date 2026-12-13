/* @unit 0c14e5b4-0c14e730 @fill 00 -extra=a=400 */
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
    float growth;
    char pad50[28];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    Obj *models[16];
};

extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void effect_owner_growth_tick(Obj *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void collision_body_config_set(Obj *, int, int, int, int, unsigned int, int, int);
extern void actor_select_player_animation(Obj *, int);
extern char player_table_node8[];
#define PLAYER_ANCHOR(p) (*(Obj **)(player_table_node8 + (short)(p)->id * (short)0x3938))
void effect_owner_growth_spawn(Obj *owner, signed char variant)
{
    Obj *e, *m;
    int count = model_bank_get_part_count(9, player_effect_model_banks[owner->id]);
    if (count == 0)
        return;
    if ((e = object_create_with_initializer(1, 0, count)) == 0)
        return;
    model_bank_bind_object_parts(e, 9, player_effect_model_banks[owner->id]);
    e->id = owner->id;
    e->head.callback = effect_owner_growth_tick;
    e->rotation = owner->rotation;
    if (variant)
        e->rotation.x = 7168;
    e->scale.x = e->scale.y = e->scale.z = 0.0f;
    matrix_extract_origin_thunk(&PLAYER_ANCHOR(owner)->position, &e->position);
    e->enabled = 1;
    e->flags = 31;
    e->kind = 33;
    e->models[0]->active = 1;
    e->models[0]->head.model.flags = 31;
    m = e->models[0];
    m->model_scale.x = m->model_scale.y = m->model_scale.z = 1.0f;
    e->models[1]->active = 0;
    e->models[1]->head.model.flags = 31;
    e->models[1]->model_scale.x = 0.0f;
    e->models[1]->model_scale.y = 0.0f;
    e->models[1]->model_scale.z = 1.0f;
    e->models[1]->model_position.z = 450.0f;
    e->owner = owner;
    e->growth = 0.0f;
    e->timer = 180;
    collision_body_config_set(e, 1, 59, 0, 256, ~(1 << e->id), 0, 0);
    actor_select_player_animation(e, 101);
}
