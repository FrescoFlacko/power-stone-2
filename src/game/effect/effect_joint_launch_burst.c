/* @unit 0c129ec4-0c12a264 @fill 00 -extra=a=400 */
#include "ps2_math.h"
extern int effect_joint_launch_burst_nodes[];
typedef Ang3 Angles;

typedef struct EffectModel {
    signed char active;
    char pad01[5];
    short flags;
    char pad08[12];
    float alpha;
    Vec3 color;
    char pad24[4];
    float transform[16];
    void *anchor;
    Vec3 position;
    Angles rotation;
    Vec3 scale;
} EffectModel;

typedef struct Object {
    char field00;
    signed char id;
    char pad02[2];
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state;
    char pad15[7];
    short timer, step;
    char pad20[8];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad58[0xa8 - 0x58];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    EffectModel *model;
    char padc8[0x12a - 0xc8];
    short aim_x, aim_y, aim_z;
    char pad130[0x404 - 0x130];
    int gate;
} Object;

extern int player_effect_model_banks[];
#define RESOURCE_TABLE player_effect_model_banks
typedef struct {
    EffectModel *models[16];
    char pad40[0x3938 - 0x40];
} PlayerSlot;
extern PlayerSlot player_table_node0[];

extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void collision_body_config_set(Object *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Object *, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_spawn_owner_spark(Object *, int);
extern void effect_spawn_scale_color_pulse(Object *, int);
extern void object_destroy_and_unlink(Object *);

void effect_tick_joint_launch_burst(Object *e);

void effect_spawn_joint_launch_burst(Object *owner, signed char variant)
{
    Object *created;

    if ((created = object_create_with_initializer(
             1, 0, model_bank_get_part_count(1, RESOURCE_TABLE[owner->id]))) == 0)
        return;
    created->update = effect_tick_joint_launch_burst;
    created->id = owner->id;
    created->owner = owner;
    model_bank_bind_object_parts(created, 0, RESOURCE_TABLE[owner->id]);
    created->enabled = 1;
    created->flags = 31;
    created->kind = 33;
    created->rotation = owner->rotation;
    matrix_extract_origin_thunk(
        player_table_node0[owner->id]
            .models[(effect_joint_launch_burst_nodes)[(unsigned char)variant]]
            ->transform,
        &created->position);
    created->scale.x = created->scale.y = created->scale.z = 1.5f;
    collision_body_config_set(created, 1, 48, 0, 256, ~(1 << created->id), 0, 48);
    actor_select_player_animation(created, variant + 96);
}

void effect_tick_joint_launch_burst(Object *e)
{
    EffectModel *model;

    switch (e->state) {
    case 0:
        e->model->active = 1;
        e->model->flags = 15;
        e->velocity.x = math_sin_angle16(0x14000 - e->rotation.x) *
                        math_cos_angle16(0x14000 - e->rotation.y) * 50.0f;
        e->velocity.y = math_cos_angle16(0x14000 - e->rotation.x) * 50.0f;
        e->velocity.z = math_sin_angle16(0x14000 - e->rotation.x) *
                        math_sin_angle16(0x14000 - e->rotation.y) * 50.0f;
        effect_spawn_owner_spark(e, 1);
        e->timer = 60;
        e->step = 0;
        ++e->state;
    case 1:
        e->model->rotation.z += 3094;
        if (e->gate || --e->timer == 0) {
            e->position.x -= e->velocity.x;
            e->position.y += e->velocity.y;
            e->position.z -= e->velocity.z;
            e->aim_x = 0;
            e->aim_y = 0;
            e->aim_z = 0;
            e->model->flags = 0x20f;
            e->model->color.x = 1.0f;
            e->model->color.y = 1.0f;
            e->model->color.z = 1.0f;
            e->timer = 20;
            ++e->state;
            return;
        }
        e->position.x += e->velocity.x;
        e->position.y -= e->velocity.y;
        e->position.z += e->velocity.z;
        if (++e->step % 3 == 0)
            effect_spawn_scale_color_pulse(e, 0);
        break;
    case 2:
        e->model->rotation.z += 3094;
        if (++e->step % 3 == 0)
            effect_spawn_scale_color_pulse(e, 0);
        if (--e->timer == 0) {
            e->timer = 10;
            ++e->state;
        }
        break;
    case 3:
        e->model->rotation.z += 3094;
        e->scale.x += 0.4f;
        e->scale.y += 0.4f;
        e->scale.z -= 0.15f;
        e->model->color.x -= 0.1f;
        e->model->color.y -= 0.1f;
        e->model->color.z -= 0.1f;
        if (--e->timer == 0)
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
        return;
    }
}
