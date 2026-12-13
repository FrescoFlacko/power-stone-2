/* @unit 0c14b9c0-0c14bb54 @fill 00 */
#include "ps2_math.h"
typedef struct Effect Effect;
typedef struct Actor Actor;
struct Actor {
    char pad0[1];
    signed char player;
    char pad2[194];
    Effect *parts[32];
    char pad324[13776];
    unsigned char active;
    signed char animation;
};
struct Effect {
    char pad0[1];
    signed char player;
    signed char part;
    char pad3[1];
    void (*update)(Effect *);
    char pad8[8];
    Actor *owner;
    signed char state;
    char pad21[19];
    Vec3 position;
    int pitch, yaw;
    char pad60[4];
    Vec3 scale;
    char pad76[88];
    unsigned int frame;
    char pad168[1];
    unsigned char flags;
    char pad170[2];
    short lifetime;
    char pad174[122];
    unsigned short player_mask;
    char pad298[4];
    unsigned short visibility;
    char pad304[724];
    unsigned int hidden;
};

extern void *object_create_with_initializer(int, int, int);
extern void collision_body_config_copy(Effect *, const void *);
extern void matrix_extract_translation_vec3(const Vec3 *, Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, const Vec3 *);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);
extern void effect_part_attached_facing_tick(Effect *);
extern const char effect_part_facing_collision_config_part8[];
extern const char effect_part_facing_collision_config[];

void effect_part_attached_facing_spawn(Actor *owner, int part)
{
    Effect *effect;
    if ((effect = object_create_with_initializer(2, 0, 0)) != 0) {
        effect->update = effect_part_attached_facing_tick;
        effect->player = owner->player;
        effect->lifetime = 15;
        effect->flags = 0;
        effect->owner = owner;
        effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        effect->part = part;
        if (part == 8) {
            collision_body_config_copy(effect, effect_part_facing_collision_config_part8);
        } else {
            collision_body_config_copy(effect, effect_part_facing_collision_config);
        }
        effect->player_mask = 1 << effect->player;
        effect->visibility = 0;
    }
}

void effect_part_attached_facing_tick(Effect *effect)
{
    const Vec3 *position;
    Vec3 facing;
    int zero = 0;
    switch (effect->state) {
    case 0:
        if (effect->owner->active == 0)
            break;
        ++effect->state;
        effect->frame = zero;
        /* fall through */
    case 1:
        position = &effect->owner->parts[effect->part]->position;
        matrix_extract_translation_vec3(position, &effect->position);
        facing.x = facing.y = 0.0f;
        facing.z = 1.0f;
        vec3_transform_point_with_matrix(&facing, position);
        effect->yaw = math_atan2_angle16(facing.x, facing.z);
        effect->pitch = math_atan2_angle16(
            -facing.y, math_signed_sqrt(facing.x * facing.x + facing.z * facing.z));
        if (effect->owner->animation != 23) {
            effect->visibility = ~(1 << effect->player);
            effect->scale.x = effect->scale.y = effect->scale.z = 1.0f;
        } else {
            effect->visibility = zero;
            effect->hidden = zero;
            effect->scale.x = effect->scale.y = effect->scale.z = 0.0f;
        }
        break;
    }
}
