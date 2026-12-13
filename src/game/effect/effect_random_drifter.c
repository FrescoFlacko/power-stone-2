/* @unit 0c14b4b4-0c14b644 @fill 00 */
#include "ps2_math.h"
typedef struct Effect Effect;
struct Effect {
    signed char active, id;
    char pad2[2];
    void (*callback)(Effect *);
    char pad8[8];
    Effect *owner;
    signed char phase, state;
    char pad16[6];
    short lifetime, unused, frame, frame_timer;
    char pad24[4];
    Vec3 position;
    int rotation[3];
    Vec3 scale, velocity;
    char pad58[80];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    int model;
};
extern Effect *object_create_with_initializer(int, int, int);
extern void model_bank_bind_single_part(int, int, int, int),
    model_bank_bind_part_origin(int, int, int, int);
extern int player_model_banks_b[][2], rand(void);
extern float math_cos_angle16(int), math_sin_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *), object_destroy_and_unlink(Effect *);
void effect_tick_drifting_frames(Effect *);
void effect_spawn_random_drifter(Effect *owner, Vec3 *position)
{
    Effect *e;
    int angle;
    float speed;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        int model = e->model;
        model_bank_bind_single_part(model, 10, 10, player_model_banks_b[owner->id][0]);
        e->callback = effect_tick_drifting_frames;
        e->id = owner->id;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        e->owner = owner;
        e->position = *position;
        angle = (rand() % 64) << 10;
        speed = 20.0f;
        e->velocity.z = math_cos_angle16(angle) * speed;
        e->velocity.x = math_sin_angle16(angle) * speed;
        e->velocity.y = 0.0f;
        e->rotation[1] = angle;
    }
}
void effect_bind_player_animation_frame(int player, int model, int first, int frame)
{
    model_bank_bind_part_origin(model, first + frame, 10, player_model_banks_b[player][0]);
}
void effect_tick_drifting_frames(Effect *e)
{
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->state = 0;
        e->lifetime = 35;
        e->frame = 0;
        e->frame_timer = 3;
    case 1:
        if (--e->frame_timer <= 0) {
            e->frame_timer = 3;
            ++e->frame;
            if (e->frame > 3)
                e->frame = 0;
            effect_bind_player_animation_frame(e->id, e->model, 10, e->frame);
        }
        vector3_add_in_place(&e->position, &e->velocity);
        if (--e->lifetime <= 0)
            object_destroy_and_unlink(e);
        break;
    }
}
