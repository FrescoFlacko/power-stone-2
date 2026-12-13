/* @unit 0c15d61c-0c15da24 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct {
    signed char visible;
    char pad1[5];
    short mask;
    char pad8[32];
    Vec3 position;
} Model;
typedef struct Effect Effect;
struct Effect {
    char pad0;
    signed char player;
    signed char mode;
    char pad3;
    void (*callback)(Effect *);
    char pad8[8];
    void *parent;
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 angle;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[64];
    Vec3 *anchor;
    signed char visible;
    signed char priority;
    char pad170[2];
    short mask;
    char pad174[6];
    float r, g, b;
    char pad192[4];
    Model *model;
};
extern GamePlayer player_table[];
extern int effect_model_bank;
extern unsigned int game_frame_counter;
extern int effect_bone_shard_bones[9];
extern int rand(void);
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(Effect *);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void matrix_extract_translation_vec3(Vec3 *, Vec3 *);
extern int collision_body_rising(GamePlayer *);
extern void motion_vector_state_countdown(Effect *);
void effect_bone_shard_spawn(Effect *parent, int bone, int mode);
void effect_bone_shard_emitter_tick(Effect *effect);
void effect_bone_shard_emitter_create(Effect *owner);

void effect_bone_shard_spawn(Effect *parent, int bone, int mode)
{
    Effect *effect;
    Model *model;
    int angle;
    model_bank_get_part_count(45, effect_model_bank);
    if ((effect = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    effect->callback = motion_vector_state_countdown;
    effect->player = parent->player;
    effect->parent = parent;
    effect->mode = mode;
    model = effect->model;
    model_bank_bind_single_part(model, 1, 45, effect_model_bank);
    effect->visible = 1;
    effect->mask = 31;
    effect->priority = 33;
    effect->model->visible = 1;
    effect->model->mask = 15;
    effect->angle.x = (int)((float)(rand() % 100) * 65536.0f / 360.0f);
    effect->angle.y = (int)((float)(rand() % 100) * 65536.0f / 360.0f);
    effect->angle.z = (int)((float)(rand() % 100) * 65536.0f / 360.0f);
    effect->scale.x = effect->scale.y = effect->scale.z =
        parent->scale.x * (0.7f + (float)(rand() % 10) * 0.07f);
    matrix_extract_translation_vec3(&((Model *)player_table[effect->player].models[bone])->position,
                                    &effect->position);
    switch (effect->mode) {
    case 0:
        angle = (int)((float)(rand() % 360) * 65536.0f / 360.0f);
        effect->velocity.x = math_sin_angle16(angle) * 2.0f;
        effect->velocity.y = 12.0f + (float)(rand() % 10) * 0.3f;
        effect->velocity.z = math_sin_angle16(angle) * 2.0f;
        effect->accel.x = 0.0f;
        effect->accel.y = -0.5f;
        effect->accel.z = 0.0f;
        effect->timer = rand() % 20 + 30;
        break;
    case 1:
        rand();
        effect->velocity.x = 0.0f;
        effect->velocity.y = 0.0f;
        effect->velocity.z = 0.0f;
        effect->accel.x = 0.0f;
        effect->accel.y = -0.5f;
        effect->accel.z = 0.0f;
        effect->timer = rand() % 20 + 10;
        break;
    }
}

#define BONE_COUNT (sizeof(effect_bone_shard_bones) / sizeof(effect_bone_shard_bones[0]))
void effect_bone_shard_emitter_tick(Effect *effect)
{
    int i;
    switch (effect->state) {
    case 0:
        if (!collision_body_rising(effect->parent))
            if (!(game_frame_counter & 20))
                effect_bone_shard_spawn(effect, effect_bone_shard_bones[rand() % BONE_COUNT], 1);
        if (!((GamePlayer *)effect->parent)->flash_3743) {
            effect->mask |= 0x200;
            effect->r = effect->g = effect->b = 1.0f;
            effect->state++;
        }
        break;
    case 1:
        effect->r *= 0.08f;
        if (effect->r < 0.1f) {
            for (i = 0; i < BONE_COUNT; i++)
                effect_bone_shard_spawn(effect, effect_bone_shard_bones[i], 0);
            object_destroy_and_unlink(effect);
            break;
        }
        effect->g = effect->b = effect->r;
        break;
    }
}

void effect_bone_shard_emitter_create(Effect *owner)
{
    Effect *effect;
    Model *model;
    model_bank_get_part_count(45, effect_model_bank);
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->callback = effect_bone_shard_emitter_tick;
        effect->player = owner->player;
        effect->parent = owner;
        model = effect->model;
        model_bank_bind_single_part(model, 0, 45, effect_model_bank);
        effect->visible = 1;
        effect->mask = 31;
        effect->priority = 33;
        effect->model->visible = 1;
        effect->model->mask = 15;
        effect->anchor = &((Model *)player_table[effect->player].models[2])->position;
        effect->position.x = effect->position.z = 0.0f;
        effect->position.y = -(player_table[effect->player].owner_scale * 100.0f);
        effect->angle = owner->angle;
        effect->scale = owner->scale;
    }
}
