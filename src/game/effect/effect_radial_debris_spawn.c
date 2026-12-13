/* @unit 0c0f4b68-0c0f4cec @fill EE -extra=a=400 */
#include "ps2_math.h"
typedef struct Effect Effect;
struct Effect {
    char pad0[1];
    signed char kind;
    char pad2[2];
    void (*update)(Effect *);
    char pad8[32];
    Vec3 position;
    int pitch, yaw;
    char pad60[16];
    Vec3 velocity;
    char pad88[81];
    unsigned char flags;
    char pad170[2];
    short age;
    char pad174[22];
    void *parts[1];
};
typedef struct {
    int reserved;
    void *models;
} DebrisAssets;
typedef struct {
    float speed, vertical;
} DebrisVelocity;
extern const DebrisVelocity effect_radial_debris_velocity;
extern int player_model_banks[][2];
extern void audio_send_indexed_command_pair(int, const Vec3 *);
extern void smoke_puff_spawn_oriented_ring(Vec3 *, float, float, float, float, float);
extern int rand(void);
extern int model_bank_get_part_count(int, void *);
extern int model_bank_bind_single_part(void *, int, int, void *);
extern Effect *object_create_with_initializer(int, int, int);
extern void effect_debris_update(Effect *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);

void effect_spawn_radial_debris(int type, const Vec3 *position)
{
    Vec3 origin;
    float speed;
    float vertical;
    struct {
        int value;
    } selector;
    struct {
        int value;
    } offset;
    void **models;
    int angle;
    int count;
    const Vec3 *scene_pos = position;
    int i;

    selector.value = type;
    audio_send_indexed_command_pair(41, position);
    origin = *scene_pos;
    origin.y -= 100.0f;
    smoke_puff_spawn_oriented_ring(&origin, 0.9f, 0.83f, 0.63f, 4.0f, 2.0f);
    {
        const DebrisVelocity *velocity = &effect_radial_debris_velocity;
        speed = velocity->speed;
        vertical = velocity->vertical;
    }
    angle = (int)((float)((rand() % 40) * 9) * 65536.0f / 360.0f);
    count = model_bank_get_part_count(
        8, *(models = (void **)((char *)player_model_banks +
                                (offset.value = selector.value * sizeof(DebrisAssets)) + 4)));
    i = 0;
    if (!(0 >= count)) {
        do {
            Effect *effect;
            if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
                model_bank_bind_single_part(effect->parts[0], i, 8, *models);
                effect->update = effect_debris_update;
                effect->kind = -1;
                effect->age = 15;
                effect->flags = 33;
                effect->position = *scene_pos;
                effect->velocity.z = speed * math_cos_angle16(angle);
                effect->velocity.x = speed * math_sin_angle16(angle);
                effect->velocity.y = vertical;
                effect->yaw = angle;
            }
            angle = angle + 8192;
        } while (++i < count);
    }
}
