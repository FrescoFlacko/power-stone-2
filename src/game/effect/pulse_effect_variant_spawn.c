/* @unit 0c15e208-0c15eb24 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"

typedef Vec3 Vec3_3;

extern const Vec3_3 pulse_effect_color_positions[];
extern int rand(void);
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(char *);
extern void vector3_add_in_place(char *, char *);

void pulse_effect_set_variant_timer(char *object, int timer, int variant);
int pulse_effect_advance_variant_timer(char *object, int timer, int variant, int limit);

void pulse_effect_set_variant_timer(char *object, int timer, int variant)
{
    signed char *state = (signed char *)object + 0x41c;
    state[0] = timer;
    state[1] = variant;
}

typedef struct {
    signed char ticks, variant;
} EffectTimer;

int pulse_effect_advance_variant_timer(char *object, int timer, int variant, int limit)
{
    EffectTimer *state = (EffectTimer *)(object + 0x41c);
    if (--state->ticks <= 0) {
        state->ticks = timer;
        if (++state->variant > (signed char)limit)
            state->variant = variant;
        return 1;
    }
    return 0;
}

typedef ModelPart PulseNode;

typedef struct {
    char pad[0x64];
    float basis[12];
    char pad94[0x41d - 0x94];
    signed char phase;
} PulseOwner;

typedef union {
    int angle;
    float speed;
    EffectTimer cadence;
} PulseState;

typedef struct PulseEffect {
    char pad0[2];
    signed char variant;
    char pad3;
    void (*tick)(struct PulseEffect *);
    char pad8[8];
    PulseOwner *owner;
    signed char phase, subphase;
    char pad16[6];
    short interval, timer;
    short pose_timer;
    char pad22[6];
    Vec3_3 position;
    char pad34[8];
    int angle;
    float scale_x, scale_y, scale_z;
    Vec3_3 velocity, acceleration;
    char pad64[0xa8 - 0x64];
    signed char visible;
    unsigned char style;
    char pad_aa[2];
    short flags;
    char pad_ae[6];
    float red, green, blue;
    char pad_c0[4];
    PulseNode *node;
    char pad_c8[0x41c - 0xc8];
    PulseState pulse;
} PulseEffect;

void pulse_effect_tick_color_cycle(PulseEffect *effect, int color)
{
    PulseOwner *owner = effect->owner;
    PulseNode **node_slot = &effect->node;
    PulseState *state = &effect->pulse;
    PulseNode *node = *node_slot;
    float value;
    switch (effect->phase) {
    case 0:
        effect->phase++;
        effect->timer = 0;
        effect->visible = 1;
        effect->flags |= 0x200;
        effect->red = effect->green = effect->blue = 0.0f;
        effect->position = pulse_effect_color_positions[color];
        /* fall through */
    case 1:
        if (owner->phase != 7 && owner->phase != 5)
            effect->phase = 99;
        node->rotation.y = node->rotation.y + 910;
        switch (effect->subphase) {
        case 0:
            if (--effect->timer <= 0) {
                ++effect->subphase;
                effect->timer = 36;
                state->angle = 0;
            }
            break;
        case 1:
            if (--effect->timer <= 0) {
                effect->subphase = 0;
                effect->timer = rand() % 20 + 10;
            } else {
                state->angle += 910;
                value = math_sin_angle16(state->angle);
                if (!(value > 0.0f))
                    value = 0.0f;
                if (!(1.0f > value))
                    value = 1.0f;
                effect->red = effect->green = effect->blue = value;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)effect);
    }
}

void pulse_effect_tick_scale_fade(PulseEffect *effect)
{
    PulseState *state = &effect->pulse;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->interval = 30;
        state->speed = 0.1f + (float)(rand() % 6) * 0.1f;
        /* fall through */
    case 1:
        switch (effect->subphase) {
        case 0:
            effect->scale_z += state->speed / 8.0f;
            effect->blue += 0.125f;
            if (!(1.0f > effect->blue)) {
                effect->blue = 1.0f;
                ++effect->subphase;
                effect->timer = 20;
            }
            break;
        case 1:
            if (--effect->timer <= 0)
                ++effect->subphase;
            break;
        case 2:
            effect->scale_z -= state->speed / 32.0f;
            effect->blue -= 0.03125f;
            if (!(effect->blue > 0.0f)) {
                effect->blue = 0.0f;
                ++effect->phase;
            }
            break;
        }
        effect->red = effect->green = effect->blue;
        effect->scale_x = effect->scale_y = effect->scale_z;
        effect->angle += 910;
        vector3_add_in_place((char *)&effect->position, (char *)&effect->velocity);
        vector3_add_in_place((char *)&effect->velocity, (char *)&effect->acceleration);
        break;
    default:
        object_destroy_and_unlink((char *)effect);
    }
}


extern PulseEffect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(PulseNode *, int, int, int);
extern int effect_model_bank;
extern void vec3_transform_vector_with_matrix(Vec3_3 *, const float *);

void pulse_effect_spawn_fading_part(PulseOwner *owner, int variant)
{
    PulseEffect *effect;
    if ((effect = object_create_with_initializer(5, 0, 1)) != 0) {
        effect->visible = 1;
        effect->flags = 0x239;
        effect->style = 33;
        effect->tick = pulse_effect_tick_scale_fade;
        effect->variant = variant;
        model_bank_bind_part_origin(effect->node, rand() % 4, 85, effect_model_bank);
        effect->node->active = 1;
        effect->node->flags = 15;
        effect->owner = owner;
        effect->position.x = effect->position.z = 0.0f;
        if (variant)
            effect->position.y = (float)(rand() % 40);
        else
            effect->position.y = (float)(rand() % 50) + 10.0f;
        vec3_transform_vector_with_matrix(&effect->position, effect->owner->basis);
        effect->velocity.y = -1.0f;
    }
}

extern const char pulse_effect_pose_keys[];
typedef Vec3_3 Vec3_6;

void pulse_effect_emit_fading_parts(PulseEffect *effect, int variant)
{
    PulseOwner *owner = effect->owner;
    int period = 20;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->interval = period;
        /* fall through */
    case 1:
        if (--effect->interval <= 0) {
            effect->interval = period;
            pulse_effect_spawn_fading_part((PulseOwner *)effect, variant);
        }
        {
            int phase = owner->phase;
            if (phase != 7 && phase != 5)
                effect->phase = 99;
        }
        break;
    default:
        object_destroy_and_unlink((char *)effect);
        break;
    }
}

typedef struct {
    Vec3_3 position, scale;
    char pad18[20];
    float mid_scale;
    char pad30[4];
    float end_y;
    char pad38[12];
    float end_scale;
    char pad48[24];
} PulsePose;

void pulse_effect_interpolate_pose(PulseEffect *effect, int index)
{
    EffectTimer *cadence = &effect->pulse.cadence;
    PulseNode *node = effect->node;
    PulseOwner *owner = effect->owner;
    const char *base = pulse_effect_pose_keys;
    unsigned int offset = ((unsigned int)index * 3u) << 5;
    const PulsePose *row;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        index = effect->visible = 1;
        effect->interval = 1200;
        effect->pose_timer = 20;
        node->active = index;
        node->flags = 31;
        index = (int)offset;
        index += (int)base;
        node->position = ((const PulsePose *)index)->position;
        node->scale = ((const PulsePose *)index)->scale;
        pulse_effect_set_variant_timer((char *)effect, 2, 0);
        break;
    case 1:
        if (--effect->pose_timer <= 0) {
            effect->pose_timer = 20;
            index = (int)((int)offset + (int)base);
            node->position = ((const PulsePose *)index)->position;
            node->scale = ((const PulsePose *)index)->scale;
        } else {
            {
                unsigned int addr = offset;
                addr += (unsigned int)base;
                row = (const PulsePose *)addr;
            }
            node->position.y += (row->end_y - row->position.y) / 20.0f;
            index = (int)base;
            if (effect->pose_timer > 10) {
                node->scale.z += (row = (const PulsePose *)((int)offset + index),
                                  (row->mid_scale - row->scale.z) / 10.0f);
            } else {
                node->scale.z += (row = (const PulsePose *)((int)offset + index),
                                  (row->end_scale - row->mid_scale) / 10.0f);
            }
            node->scale.x = node->scale.z;
        }
        {
            int phase;
            if ((phase = owner->phase) != 7 && phase != 5)
                effect->phase = 99;
        }
        node->rotation.y += 910;
        if (pulse_effect_advance_variant_timer((char *)effect, 2, 0, 2))
            model_bank_bind_part_origin(node, cadence->variant, 58, effect_model_bank);
        effect->visible ^= 1;
        break;
    default:
        object_destroy_and_unlink((char *)effect);
    }
}

void pulse_effect_tick_rgb_pulse(effect) PulseEffect *effect;
{
    PulseOwner *owner = effect->owner;
    PulseState *state = &effect->pulse;
    float value;
    switch (effect->phase) {
    case 0:
        effect->phase++;
        effect->timer = 0;
        effect->visible = 1;
        effect->flags |= 0x200;
        effect->red = effect->green = effect->blue = 0.0f;
        /* fall through */
    case 1: {
        int phase;
        if ((phase = owner->phase) != 7 && phase != 5)
            effect->phase = 99;
    }
        switch (effect->subphase) {
        case 0:
            if (--effect->timer <= 0) {
                ++effect->subphase;
                effect->timer = 36;
                state->angle = 0;
            }
            break;
        case 1:
            if (--effect->timer <= 0) {
                effect->subphase = 0;
                effect->timer = rand() % 20 + 10;
            } else {
                state->angle += 910;
                value = math_sin_angle16(state->angle);
                if (!(value > 0.0f))
                    value = 0.0f;
                if (!(1.0f > value))
                    value = 1.0f;
                effect->red = effect->green = effect->blue = value;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)effect);
    }
}

void pulse_effect_variant_tick(PulseEffect *effect)
{
    switch (effect->variant) {
    case 0:
        pulse_effect_tick_color_cycle(effect, 0);
        break;
    case 1:
        pulse_effect_emit_fading_parts(effect, 0);
        break;
    case 2:
        pulse_effect_interpolate_pose(effect, 0);
        break;
    case 3:
        pulse_effect_tick_color_cycle(effect, 1);
        break;
    case 4:
        pulse_effect_emit_fading_parts(effect, 1);
        break;
    case 5:
        pulse_effect_interpolate_pose(effect, 1);
        break;
    case 6:
        pulse_effect_tick_rgb_pulse(effect, 0);
        break;
    }
}

typedef struct SpawnModel {
    signed char active;
    char pad1[5];
    short kind;
    char pad8[32];
    Vec3_3 position;
} SpawnModel;

typedef struct SpawnEffect {
    signed char pad0, player, subtype, pad3;
    void (*update)(PulseEffect *);
    char pad8[8];
    struct SpawnEffect *owner;
    char pad20[20];
    Vec3_3 position;
    char pad52[112];
    Vec3_3 *anchor;
    char pad168;
    signed char type;
    char pad170[2];
    short kind;
    char pad174[22];
    SpawnModel *part[2];
} SpawnEffect;

extern int model_bank_bind_object_parts(SpawnEffect *, int, int);
void pulse_effect_spawn_owner_variant(SpawnEffect *owner, int kind)
{
    SpawnEffect *obj;
    SpawnModel *part;
    switch (kind) {
    case 0:
        if ((obj = (SpawnEffect *)object_create_with_initializer(5, 0, 1)) == 0)
            return;
        obj->player = -1;
        obj->update = pulse_effect_variant_tick;
        obj->kind = 15;
        obj->type = 33;
        obj->subtype = kind;
        obj->owner = owner;
        obj->anchor = &owner->part[0]->position;
        part = obj->part[0];
        model_bank_bind_part_origin((PulseNode *)part, 0, 86, effect_model_bank);
        part->active = 1;
        part->kind = 15;
        return;
    case 3:
        if ((obj = (SpawnEffect *)object_create_with_initializer(5, 0, 2)) != 0) {
            obj->player = -1;
            obj->update = pulse_effect_variant_tick;
            obj->kind = 15;
            obj->type = 33;
            obj->subtype = kind;
            obj->owner = owner;
            obj->anchor = &owner->part[0]->position;
            model_bank_bind_object_parts(obj, 86, effect_model_bank);
        }
        return;
    case 1:
    case 4:
        if ((obj = (SpawnEffect *)object_create_with_initializer(5, 0, 0)) == 0)
            return;
        obj->player = -1;
        obj->update = pulse_effect_variant_tick;
        obj->kind = 15;
        obj->type = 33;
        obj->subtype = kind;
        obj->owner = owner;
        obj->anchor = &owner->part[0]->position;
        obj->position.y = 100.0f;
        return;
    case 2:
    case 5:
        if ((obj = (SpawnEffect *)object_create_with_initializer(5, 0, 1)) == 0)
            return;
        obj->player = -1;
        obj->update = pulse_effect_variant_tick;
        obj->kind = 15;
        obj->type = 33;
        obj->subtype = kind;
        obj->owner = owner;
        obj->anchor = &owner->part[0]->position;
        part = obj->part[0];
        model_bank_bind_part_origin((PulseNode *)part, 0, 58, effect_model_bank);
        return;
    case 6:
        if ((obj = (SpawnEffect *)object_create_with_initializer(5, 0, 1)) != 0) {
            obj->player = -1;
            obj->update = pulse_effect_variant_tick;
            obj->kind = 15;
            obj->type = 33;
            obj->subtype = kind;
            obj->owner = owner;
            obj->anchor = &owner->part[0]->position;
            part = obj->part[0];
            model_bank_bind_part_origin((PulseNode *)part, 0, 87, effect_model_bank);
        }
        return;
    }
}
