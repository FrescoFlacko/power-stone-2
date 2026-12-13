/* @unit 0c0e4dac-0c0e4f8c @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Burst of eight debris pieces scattered around an origin with random headings and speeds. */
typedef struct Object {
    signed char kind, player;
    char pad2[2];
    void (*update)(struct Object *);
    char pad8[32];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible, mode;
    char padaa[2];
    short flags;
} Object;
extern int effect_debris_piece_resources[];
extern int common_model_bank;
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void item_gravity_fall_despawn_tick(Object *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int rand(void);

void effect_spawn_debris_piece(Vec3 *origin, int wide)
{
    Object *e;
    int resource, angle;
    float speed;
    Vec3 *at = origin;
    int fan = wide;
    resource = effect_debris_piece_resources[rand() % 3];
    e = object_create_with_initializer(5, 0,
                                       model_bank_get_part_count(resource, common_model_bank));
    if (!e)
        return;
    model_bank_bind_object_parts(e, resource, common_model_bank);
    e->flags = 31;
    e->mode = 33;
    e->update = item_gravity_fall_despawn_tick;
    e->scale.x = e->scale.y = e->scale.z = 1.0f;
    e->acceleration.y = -0.5f;
    e->position = *at;
    e->position.x += rand() % 10 * 40 + -200.0f;
    e->position.z += rand() % 10 * 40 + -200.0f;
    e->position.y -= rand() % 10 * 10;
    if (fan) {
        angle = 0x7000 + (rand() % 31 << 8);
        goto launch;
    } else {
        angle = rand() % 63 << 10;
    }
launch:
    speed = rand() % 10 + 10.0f;
    e->velocity.y = 30.0f - speed;
    e->velocity.z = speed * math_cos_angle16(angle);
    e->velocity.x = speed * math_sin_angle16(angle);
}

void effect_spawn_debris_burst(Vec3 *origin, int wide)
{
    int i;
    for (i = 0; i < 8; i++)
        effect_spawn_debris_piece(origin, wide);
}
