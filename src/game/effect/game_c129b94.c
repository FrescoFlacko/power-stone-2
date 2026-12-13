/* @unit 0c129b94-0c129ec4 @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef Ang3 Angles;

typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state;
    char pad15[7];
    short timer, radius, spin;
    short selected;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    float accel;
    char pad5c[0xa8 - 0x5c];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float fade;
    Vec3 tint;
    char padc0[4];
    EffectModel *models[16];
    char pad104[0x12a - 0x104];
    short normal[3];
    char pad130;
    char hit;
    char pad132[0x404 - 0x132];
    int collision;
} Object;

typedef struct {
    Object *parts[16];
    char pad[0x3938 - 64];
} PlayerParts;
extern PlayerParts player_table_node0[];
extern int effect_spinning_part_projectile_nodes[], player_effect_model_banks[];
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void collision_body_config_set(Object *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Object *, int);
extern float math_sin_angle16(int), math_cos_angle16(int);
extern void effect_spawn_owner_spark(Object *, int);
extern void object_destroy_and_unlink(Object *);
void effect_tick_spinning_part_projectile(Object *);
/* manual: create an attached projectile variant with owner transforms and its launch event. */
void effect_spawn_spinning_part_projectile(Object *owner, signed char variant)
{
    Object *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(0, player_effect_model_banks[owner->id]))) == 0)
        return;
    e->update = effect_tick_spinning_part_projectile;
    e->id = owner->id;
    e->owner = owner;
    model_bank_bind_object_parts(e, 0, player_effect_model_banks[owner->id]);
    e->enabled = 1;
    e->flags = 31;
    e->kind = 33;
    e->rotation = owner->rotation;
    matrix_extract_origin_thunk(
        &player_table_node0[owner->id]
             .parts[effect_spinning_part_projectile_nodes[(unsigned char)variant]]
             ->position,
        &e->position);
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    collision_body_config_set(e, 1, 48, 0, 256, ~(1 << e->id), 0, 48);
    actor_select_player_animation(e, variant + 96);
}

/* manual: launch along the owner angles, spin until impact, then expand and fade. */
void effect_tick_spinning_part_projectile(Object *e)
{
    switch (e->state) {
    case 0:
        e->models[0]->active = 1;
        e->models[0]->flags = 15;
        e->velocity.x = math_sin_angle16(0x14000 - e->rotation.x) *
                        math_cos_angle16(0x14000 - e->rotation.y) * 50.0f;
        e->velocity.y = math_cos_angle16(0x14000 - e->rotation.x) * 50.0f;
        e->velocity.z = math_sin_angle16(0x14000 - e->rotation.x) *
                        math_sin_angle16(0x14000 - e->rotation.y) * 50.0f;
        effect_spawn_owner_spark(e, 0);
        e->timer = 60;
        ++e->state;
        /* fall through */
    case 1:
        e->models[0]->rotation.z += 3094;
        if (e->collision || --e->timer == 0) {
            e->position.x -= e->velocity.x;
            e->position.y += e->velocity.y;
            e->position.z -= e->velocity.z;
            e->normal[0] = 0;
            e->normal[1] = 0;
            e->normal[2] = 0;
            e->models[0]->flags = 527;
            e->models[0]->color.x = 1.0f;
            e->models[0]->color.y = 1.0f;
            e->models[0]->color.z = 1.0f;
            e->timer = 20;
            ++e->state;
        } else {
            e->position.x += e->velocity.x;
            e->position.y -= e->velocity.y;
            e->position.z += e->velocity.z;
        }
        break;
    case 2:
        e->models[0]->rotation.z += 3094;
        if (--e->timer == 0) {
            e->timer = 10;
            ++e->state;
        }
        break;
    case 3:
        e->models[0]->rotation.z += 3094;
        e->scale.x += 0.4f;
        e->scale.y += 0.4f;
        e->scale.z -= 0.1f;
        e->models[0]->color.x -= 0.1f;
        e->models[0]->color.y -= 0.1f;
        e->models[0]->color.z -= 0.1f;
        if (--e->timer == 0)
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}
