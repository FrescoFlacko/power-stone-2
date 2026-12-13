/* @unit 0c14ca80-0c14ce5e @fill 00 */
#include "ps2_math.h"
typedef struct Model {
    char pad0[40];
    Vec3 position;
    char pad34[76];
    int angle;
} Model;
typedef struct {
    char pad0[27];
    signed char target;
} Gesture;
typedef struct Effect Effect;
struct Effect {
    signed char active, player, kind;
    char pad3;
    void (*update)(Effect *);
    char pad8[8];
    Effect *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position, rotation, scale, velocity, acceleration;
    char pad64[68];
    signed char enabled, flags;
    short padAA, attributes;
    char padAE[2];
    float alpha;
    char padB4[16];
    Model *models[3];
    char padD0[844];
    int angle;
    char pad420[0x38f8 - 0x420];
    Gesture gesture;
};

typedef struct {
    Vec3 position;
    char rest[14648 - 12];
} PlayerPosition;
extern PlayerPosition player_table_positions[];
extern int player_model_banks_b[][2];
#define players player_table_positions
#define resources player_model_banks_b
extern Vec3 effect_wandering_model_start;
extern Effect *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Effect *), vector3_add_in_place(Vec3 *, Vec3 *),
    vec3_transform_vector_with_matrix(Vec3 *, Vec3 *);
extern void actor_track_target_yaw_pitch(Effect *, Vec3 *, int, float);
extern int rand(void), model_bank_get_part_count(int, int);
extern void model_bank_bind_object_parts(Effect *, int, int),
    collision_body_config_set(Effect *, int, int, int, int, int, int, int),
    actor_select_player_animation(Effect *, int);
extern float math_sin_angle16(int);
void effect_wandering_model_angles(Effect *e)
{
    int angle;
    int *phase = &e->angle;
    *phase += 8192;
    angle = (int)(math_sin_angle16(*phase) * 45.0f);
    e->models[1]->angle = (int)((float)angle * 65536.0f / 360.0f);
    e->models[2]->angle = -(int)((float)angle * 65536.0f / 360.0f);
}
void effect_wandering_model_tick(Effect *e)
{
    Vec3 target;
    Gesture *gesture = &e->owner->gesture;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 300;
        e->frame = 10;
        e->delay = 0;
        e->index = gesture->target;
    case 1:
        switch (e->subphase) {
        case 0:
            switch (rand() % 3) {
            case 0:
                e->acceleration.x = rand() % 2 ? -0.1f : 0.1f;
                break;
            case 1:
                e->acceleration.y = rand() % 2 ? -0.05f : 0.05f;
                break;
            default:
                e->velocity.z = 30.0f;
                break;
            }
            vector3_add_in_place(&e->position, &e->velocity);
            vector3_add_in_place(&e->velocity, &e->acceleration);
            if (--e->frame <= 0) {
                e->subphase++;
                e->frame = 120;
                e->velocity.z = 0;
            }
            break;
        case 1:
            switch (rand() % 3) {
            case 0:
                e->acceleration.x = rand() % 2 ? -0.1f : 0.1f;
                break;
            case 1:
                e->acceleration.y = rand() % 2 ? -0.05f : 0.08f;
                break;
            }
            vector3_add_in_place(&e->position, &e->velocity);
            vector3_add_in_place(&e->velocity, &e->acceleration);
            if (--e->frame <= 0) {
                e->subphase++;
                e->frame = 60;
            }
            break;
        case 2:
            target = players[e->index].position;
            target.y += 100;
            actor_track_target_yaw_pitch(e, &target, 728, 15.0f);
            if (--e->frame <= 0) {
                e->subphase++;
                e->frame = 30;
            }
        default:
            vector3_add_in_place(&e->position, &e->velocity);
            vector3_add_in_place(&e->velocity, &e->acceleration);
            break;
        }
        effect_wandering_model_angles(e);
        if (--e->timer <= 0)
            e->phase = 99;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_wandering_model(Effect *parent, int kind)
{
    Effect *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(1, resources[parent->player][0]))) != 0) {
        e->player = parent->player;
        model_bank_bind_object_parts(e, 1, resources[parent->player][0]);
        e->position = effect_wandering_model_start;
        vec3_transform_vector_with_matrix(&e->position,
                                          &((Model **)((char *)parent + 0xc4))[4]->position);
        e->rotation = parent->rotation;
        e->kind = kind;
        e->update = effect_wandering_model_tick;
        e->enabled = 1;
        e->attributes = 15;
        e->flags = parent->flags;
        e->owner = parent;
        e->scale.x = (e->scale.y = (e->scale.z = 1.0f));
        collision_body_config_set(e, 1, 32, 2, 256, ~(1 << e->player), 0, 240);
        actor_select_player_animation(e, 96);
    }
}
