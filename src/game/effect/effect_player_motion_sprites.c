/* @unit 0c135b00-0c135f7c @fill 00 -extra=a=400 */
#include "ps2_effect_tables.h"
#include "ps2_math.h"
typedef Vec3 EffectVector;

typedef struct {
    signed char enabled;
    char pad_01[5];
    short flags;
    char pad_08[16];
    EffectVector blend;
    char pad_24[0x84 - 0x24];
    EffectVector scale;
} EffectPart;

typedef struct {
    char type;
    signed char player, variant;
    char pad_03;
    void (*tick)(char *);
    char pad_08[12];
    signed char phase, subphase;
    char pad_16[6];
    short duration, timer, countdown, frame;
    char pad_24[4];
    EffectVector position, rotation, scale;
    EffectVector velocity, acceleration;
    char pad_64[0xa8 - 0x64];
    char visible, color;
    char pad_aa[2];
    short flags;
    char pad_ae[0xc4 - 0xae];
    EffectPart *part;
} PlayerEffect;

extern void effect_tick_shrinking_motion_sprite(char *);

int model_bank_bind_part_origin(int, int, int, int);
PlayerEffect *object_create_with_initializer(int, int, int);
extern int player_effect_model_banks[];

void effect_spawn_timed_motion_sprite(PlayerEffect *parent, EffectVector *position, int duration,
                                      int variant, float scale)
{
    PlayerEffect *object;
    if ((object = object_create_with_initializer(5, 0, 1)) != 0) {
        object->player = parent->player;
        object->tick = effect_tick_shrinking_motion_sprite;
        object->variant = variant;
        object->rotation = parent->rotation;
        object->position = *position;
        object->scale.x = object->scale.y = object->scale.z = scale;
        object->visible = 1;
        object->flags = 15;
        object->color = 33;
        model_bank_bind_part_origin((int)object->part, 0, 2,
                                    player_effect_model_banks[object->player]);
        object->part->enabled = 1;
        object->part->flags = 0x23f;
        object->part->scale = object->scale;
        object->part->blend.x = 1.0f;
        object->part->blend.y = 1.0f;
        object->part->blend.z = 1.0f;
        object->duration = duration;
    }
}

void effect_tick_eight_frame_sprite(int address)
{
    PlayerEffect *object = (PlayerEffect *)address;
    if (--object->countdown < 0) {
        object->countdown = 4;
        if (++object->frame > 7)
            object->frame = 0;
        model_bank_bind_part_origin((int)object->part, object->frame, 2,
                                    player_effect_model_banks[object->player]);
    }
}

#define B(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
extern void vector3_add_in_place(void *out, const void *delta);
void effect_tick_shrinking_motion_sprite(char *address)
{
    PlayerEffect *object = (PlayerEffect *)address;
    extern void object_destroy_and_unlink(char *);

    switch (object->phase) {
    case 0:
        object->phase++;
        object->timer = 0;
        switch (object->variant) {
        case 0:
        case 1:
        default:
            object->velocity.y = 2.0f;
            break;
        }
    case 1:
        switch (object->subphase) {
        case 0:
            switch (object->variant) {
            case 0:
            case 1:
            default:
                if (--object->duration <= 0)
                    object->subphase++;
                break;
            }
            break;
        case 1:
            object->part->blend.x -= 0.20000000298023224f;
            object->part->blend.y -= 0.20000000298023224f;
            object->part->blend.z -= 0.20000000298023224f;
            if (object->part->blend.x < 0.0f) {
                object->part->blend.x = 0.0f;
                object->part->blend.y = 0.0f;
                object->part->blend.z = 0.0f;
                object->phase++;
            }
            break;
        }
        effect_tick_eight_frame_sprite((int)object);
        vector3_add_in_place(&object->position, &object->velocity);
        vector3_add_in_place(&object->velocity, &object->acceleration);
        break;
    default:
        object_destroy_and_unlink((char *)object);
        break;
    }
}
#undef B
#undef S
#undef H
#undef F
#undef P

void effect_tick_sixteen_frame_sprite(int address)
{
    PlayerEffect *object = (PlayerEffect *)address;
    if (--object->countdown < 0) {
        object->countdown = 4;
        if (++object->frame > 15)
            object->frame = 0;
        model_bank_bind_part_origin((int)object->part, object->frame, 2,
                                    player_effect_model_banks[object->player]);
    }
}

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
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void effect_tick_rising_rgb_fade(Object *e)
{
    extern void object_destroy_and_unlink(char *);
    void effect_tick_sixteen_frame_sprite(int);

    switch (e->state) {
    case 0:
        ++e->state;
        e->phase = 0;
        e->timer = 0;
        e->velocity.x = math_sin_angle16(e->rotation.y) * (float)(e->variant * 2);
        e->velocity.z = math_cos_angle16(e->rotation.y) * (float)(e->variant * 2);
        e->velocity.y = 0.0f;
        e->scale.z = 0.01f;
    case 1:
        ++e->timer;
        if (e->scale.z < 0.05f + 0.03f * (float)e->variant)
            e->scale.z += 0.01f;
        e->scale.x = e->scale.y = e->scale.z;
        e->models[0]->scale.x = e->scale.x;
        e->models[0]->scale.y = e->scale.y;
        e->models[0]->scale.z = e->scale.z;
        e->position.x += e->velocity.x;
        e->position.y += e->velocity.y;
        e->position.z += e->velocity.z;
        if (e->timer >= 20) {
            ++e->state;
            e->timer = 10;
            e->velocity.x = math_sin_angle16(e->rotation.y) * 2.0f;
            e->velocity.z = math_cos_angle16(e->rotation.y) * 2.0f;
            e->velocity.y = 2.0f;
        }
        goto animate;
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
        goto animate;
    default:
        break;
    }
    goto destroy;

animate:
    effect_tick_sixteen_frame_sprite((int)e);
    return;

destroy:
    object_destroy_and_unlink((char *)e);
}
