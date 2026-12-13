/* @unit 0c1359c4-0c135b00 @fill 00 -extra=a=400 */
#include "ps2_effect_tables.h"
#include "ps2_math.h"
#include "ps2_actor.h"
typedef Ang3 Angles;
typedef struct {
    signed char active;
    char pad01[5];
    short flags;
    char pad08[12];
    EffectTint tint;
    char pad24[0x6c - 0x24];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
} Model;
typedef struct Object {
    char active;
    signed char id, variant;
    char pad03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state, phase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad58[0xa8 - 0x58];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[16];
    char pad104[0x168 - 0x104];
    float height;
} Object;

extern GamePlayer player_table[];
extern int player_effect_model_banks[];
#define PLAYER(id) ((Object *)(player_table + (id)*0x3938))
#define ACTION(p) (*(signed char *)((char *)(p) + 0x3715))
#define RESOURCES player_effect_model_banks
#define TABLE(a, type) ((type *)(a))

extern void object_destroy_and_unlink(Object *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_tick_sixteen_frame_sprite(Object *);
extern void effect_tick_anchor_animation(Object *);
extern void vec3_transform_vector_with_matrix(Vec3 *, void *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void *effect_action26_pillar_column_create(int, Vec3 *, Vec3 *, Object *);
extern void *effect_action26_pillar_ring_create(int, Vec3 *, Object *);
extern Object *effect_action26_pillar_anchor_create(int, Vec3 *, Object *);
extern void player_voice_play(Object *, int);
extern int rand(void);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(EffectTint *, EffectTint *, EffectTint *, int, int, int);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);

/* manual: wait fifteen ticks, launch at twice the heading vector, then fade the model's RGB. */
void effect_launch_rgb_fade_tick(Object *e)
{
    switch (e->state) {
    case 0:
        ++e->state;
        e->timer = 15;
    case 1:
        if (--e->timer == 0) {
            ++e->state;
            e->timer = 15;
            e->velocity.x = math_sin_angle16(e->rotation.y) * 2.0f;
            e->velocity.z = math_cos_angle16(e->rotation.y) * 2.0f;
            e->velocity.y = 2.0f;
        }
        break;
    case 2:
        if (--e->timer == 0)
            ++e->state;
        e->models[0]->tint.color.x -= 0.1f;
        e->models[0]->tint.color.y -= 0.1f;
        e->models[0]->tint.color.z -= 0.1f;
        if (e->models[0]->tint.color.x < 0.0f)
            e->models[0]->tint.color.x = 0.0f;
        if (e->models[0]->tint.color.y < 0.0f)
            e->models[0]->tint.color.y = 0.0f;
        if (e->models[0]->tint.color.z < 0.0f)
            e->models[0]->tint.color.z = 0.0f;
        e->position.x += e->velocity.x;
        e->position.y += e->velocity.y;
        e->position.z += e->velocity.z;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

/* manual: expand a travelling effect, switch to rising/fading motion, and advance its sprite. */
void effect_tick_rising_rgb_fade(Object *e);

/* manual: hold, fade RGB together, transform an attachment offset, and expire when its owner exits action 19. */
void effect_tick_anchor_rgb_fade(Object *e);

/* manual: constrain a trailing model vertically and run the timed pair of spawn effects during action 26. */
void effect_action26_pillar_anchor_tick(Object *e);

/* manual: periodically spawn an effect on a quantized random heading, then wait for the last child to finish. */
void effect_action26_pillar_storm_tick(Object *e);


/* manual: aim the three models at a player target, alternate their scales, and advance each model's rotation. */
void effect_aim_three_models_update(Object *e);

/* manual: follow action 26, interpolate model scale and tint within two timer windows, then expire. */
void effect_action26_pulse_update(Object *e);
