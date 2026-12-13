/* @unit 0c0e2700-0c0e2888 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelPart EffectPart;
typedef struct Effect Effect;
struct Effect {
    char pad0[1];
    signed char kind;
    char pad2[2];
    void (*update)(Effect *);
    char pad8[22];
    short timeout, variant;
    char pad34[6];
    Vec3 position;
    int pitch, yaw;
    char pad60[20];
    float speed;
    char pad84[85];
    unsigned char flags;
    char pad170[2];
    short age;
    char pad174[22];
    EffectPart *parts[8];
};
typedef struct {
    int model;
    float scale;
} PartDefinition;
typedef struct {
    PartDefinition *parts;
    int sound;
} EffectDefinition;
typedef struct {
    float speed, reserved;
} EffectSpeed;
extern EffectDefinition effect_configured_burst_definitions[];
#define DEFINITIONS effect_configured_burst_definitions
extern EffectSpeed effect_configured_burst_speeds[];
#define SPEEDS effect_configured_burst_speeds
extern int common_model_bank;
#define common_model_bank ((void *)common_model_bank) /* this unit's view */
extern void audio_send_indexed_command_pair(int, const Vec3 *);
extern void smoke_puff_spawn_oriented_ring(Vec3 *, float, float, float, float, float);
extern int rand(void);
extern Effect *object_create_with_initializer(int, int, int);
extern void stage_shatter_parts_tick(Effect *);
extern int model_bank_bind_single_part(EffectPart *, int, int, void *);

void effects_spawn_configured_burst(const Vec3 *position, int kind, int timeout, int variant)
{
    PartDefinition *parts = DEFINITIONS[kind].parts;
    Vec3 origin;
    float speed;
    int angle;
    Effect *effect;
    unsigned int offset;
    int flags;
    PartDefinition *part;
    if (DEFINITIONS[kind].sound >= 0) {
        audio_send_indexed_command_pair(DEFINITIONS[kind].sound, position);
    }
    origin = *position;
    origin.y -= 100.0f;
    smoke_puff_spawn_oriented_ring(&origin, 0.9f, 0.83f, 0.63f, 4.0f, 2.0f);
    speed = SPEEDS[variant].speed;
    angle = (int)((float)((rand() % 40) * 9) * 65536.0f / 360.0f);
    if ((effect = object_create_with_initializer(5, 0, 8)) != 0) {
        effect->update = stage_shatter_parts_tick;
        effect->kind = -1;
        effect->age = 15;
        effect->flags = 33;
        effect->position = *position;
        effect->yaw = angle;
        effect->speed = speed;
        effect->timeout = (short)timeout;
        effect->variant = variant;
        part = parts;
        flags = 31;
        for (offset = 0; offset < sizeof(effect->parts); offset += sizeof(*effect->parts), ++part) {
            EffectPart *child = *(EffectPart **)((char *)&effect->parts[0] + offset);
            model_bank_bind_single_part(child, 0, part->model, common_model_bank);
            child->flags = flags;
            child->scale.x = child->scale.y = child->scale.z = part->scale;
        }
    }
}
