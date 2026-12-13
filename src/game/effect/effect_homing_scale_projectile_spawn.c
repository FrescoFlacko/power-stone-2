/* @unit 0c1277c4-0c127954 @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;

extern Obj *object_create_with_initializer(int, int, int);
extern int player_effect_model_banks[];
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void effect_tick_homing_scale_projectile(Obj *);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void actor_select_player_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
typedef struct {
    Obj *object;
    char pad[0x3938 - 4];
} AnchorSlot;
extern AnchorSlot player_table_node8[];
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
void effect_spawn_homing_scale_projectile(Obj *owner)
{
    int i;
    Obj *e;
    int count = model_bank_get_part_count(1, player_effect_model_banks[owner->id]);
    if ((e = object_create_with_initializer(1, 0, count)) == 0)
        return;
    model_bank_bind_object_parts(e, 1, player_effect_model_banks[owner->id]);
    for (i = 0; i < e->model_count; i++) {
        e->models[i]->flags = 63;
        e->models[i]->scale.x = (e->models[i]->scale.y = (e->models[i]->scale.z = 1.0f));
    }
    e->id = owner->id;
    e->variant = owner->variant;
    e->flags = 31;
    e->kind = 33;
    e->owner = owner;
    e->head.callback = effect_tick_homing_scale_projectile;
    e->rotation.x = 0;
    e->rotation.y = owner->rotation.y;
    e->rotation.z = 0;
    matrix_extract_origin_thunk(&player_table_node8[owner->id].object->position, &e->position);
    e->velocity.x += 8.0f * math_cos_angle16(81920 - e->rotation.y);
    e->velocity.z += 8.0f * math_sin_angle16(81920 - e->rotation.y);
    e->velocity.y = 0.0f;
    e->scale.x = (e->scale.y = (e->scale.z = 1.0f));
    actor_select_player_animation(e, 100);
    e->scale.x = (e->scale.y = (e->scale.z = 1.0f));
    collision_body_config_set(e, 1, 65, 0, 256, ~(1 << e->id), 0, -16);
}
