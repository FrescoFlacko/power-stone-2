/* @unit 0c130364-0c13052c @fill 00 -extra=a=400 */
#include "ps2_effect_task.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart Model;
typedef EffectTaskObject Obj;


typedef struct {
    char pad0[140];
    int *attachment;
} Resource;
extern Resource *player_effect_model_banks[];
extern Vec3 effect_travelling_emitter_offset, effect_homing_shard_unit_scale,
    effect_travelling_emitter_left_offset, effect_travelling_emitter_right_offset;
extern Obj *object_create_with_initializer(int, int, int);
extern void effect_travelling_emitter_update(Obj *);
extern float math_sin_angle16(int), math_cos_angle16(int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, int, int, int,
                                      int);
extern void actor_select_player_animation(Obj *, int);
extern int model_bank_bind_single_part(Model *, int, int, Resource *);
extern void render_spawn_owner_attachment(signed char, void *, Obj *, int, int, int, Vec3 *,
                                          Vec3 *);
void effect_spawn_travelling_emitter(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 1)) == 0)
        return;
    e->id = owner->id;
    e->enabled = 1;
    e->phase = 0;
    e->subphase = 0;
    e->timer = 0;
    e->frame = 0;
    e->head.callback = effect_travelling_emitter_update;
    e->owner = owner;
    e->flags = 5;
    e->kind = 33;
    e->position = owner->position;
    e->position.x += effect_travelling_emitter_offset.x * math_sin_angle16(owner->rotation.y);
    e->position.y += effect_travelling_emitter_offset.y;
    e->position.z += effect_travelling_emitter_offset.z * math_cos_angle16(owner->rotation.y);
    e->rotation = owner->rotation;
    e->scale = effect_homing_shard_unit_scale;
    e->velocity.x = math_sin_angle16(e->rotation.y) * 37.0f;
    e->velocity.y = 0.0f;
    e->velocity.z = math_cos_angle16(e->rotation.y) * 37.0f;
    collision_body_config_set(e, 1, 20, 0, 256, ~(1 << e->id), 0, 240);
    actor_select_player_animation(e, 98);
    model_bank_bind_single_part(e->models[0], 0, 2, player_effect_model_banks[owner->id]);
    e->models[0]->active = 1;
    e->models[0]->flags = 11;
    e->models[0]->rotation.z = 16384;
    render_spawn_owner_attachment(
        e->id, &e->anchor064, e, *player_effect_model_banks[e->id]->attachment, 29, 111,
        &effect_travelling_emitter_left_offset, &effect_travelling_emitter_right_offset);
}
