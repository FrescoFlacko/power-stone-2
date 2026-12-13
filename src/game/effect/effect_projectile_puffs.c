/* @unit 0c163144-0c163358 @fill 00 */
extern const int effect_puff_zero_angles[];
typedef struct Effect Effect;
typedef struct {
    short asset, pad, mode, flags, animation, extra;
    float speed, gravity;
} EffectDef;
extern char effect_puff_projectile_defs[];
#define effect_puff_projectile_defs \
    ((EffectDef *)effect_puff_projectile_defs) /* this unit's view */
extern Effect *effect_launch_configured_projectile(int, const void *, const int *,
                                                   const EffectDef *);
extern void audio_play_positioned_effect(int, void *);
extern void object_destroy_and_unlink(Effect *);

struct Effect {
    char pad_0[4];
    void (*update)(struct Effect *);
    char pad_8[12];
    signed char phase;
    signed char growth_phase;
    char pad_16[1];
    signed char silent;
    char pad_18[4];
    short timer;
    char pad_1e[26];
    int heading;
    char pad_3c[4];
    float scale_x;
    float scale_y;
    float scale_z;
    char pad_4c[12];
    float target_scale;
    float scale_step;
    float intensity;
    char pad_64[68];
    signed char visible;
    char pad_a9[3];
    unsigned short flags;
    char pad_ae[2];
    float alpha;
    char pad_b4[118];
    short field_12a;
    short field_12c;
    short field_12e;
    char pad_130;
};

void effect_expand_projectile_puff(Effect *fields)
{
    short zero = 0;
    int sound;
    switch (fields->phase) {
    case 0:
        ++fields->phase;
        fields->visible = 1;
        fields->scale_step = fields->target_scale / 5.0f;
        fields->scale_x = fields->scale_y = fields->scale_z = 0.0f;
        if (fields->silent == 0) {
            if (!(fields->intensity > 0.3f))
                sound = 205;
            else if (!(fields->intensity > 0.8f))
                sound = 208;
            else
                sound = 209;
            audio_play_positioned_effect(sound, (char *)fields + 40);
        }
        fields->timer = 8;
        fields->field_12e = zero;
        fields->field_12c = zero;
        /* fall through */
    case 1:
        fields->heading += 108;
        fields->scale_x += fields->scale_step;
        fields->scale_y += fields->scale_step;
        fields->scale_z += fields->scale_step;
        if (fields->timer != 0) {
            fields->timer--;
            if (fields->timer == 0)
                fields->field_12a = zero;
        }
        switch (fields->growth_phase) {
        case 0: {
            if (!(fields->scale_x < fields->target_scale))
                fields->scale_step *= 0.1f;
            ++fields->growth_phase;
            break;
        }
        case 1:
            if (!((fields->alpha -= 0.0625f) > 0.0f))
                object_destroy_and_unlink(fields);
            break;
        }
        break;
    }
}

void effect_spawn_audible_puff(int player, const void *position, int kind, float size)
{
    Effect *effect;
    effect = effect_launch_configured_projectile(player, position, effect_puff_zero_angles,
                                                 &effect_puff_projectile_defs[kind]);
    if (effect != 0) {
        effect->update = effect_expand_projectile_puff;
        effect->flags = 0x41f;
        effect->alpha = 1.0f;
        effect->intensity = size;
        effect->target_scale = size * (1.0f + 1.0f) / 3.0f;
        effect->silent = 0;
    }
}

void effect_spawn_silent_puff(int player, const void *position, int kind, float size)
{
    Effect *effect;
    effect = effect_launch_configured_projectile(player, position, effect_puff_zero_angles,
                                                 &effect_puff_projectile_defs[kind]);
    if (effect != 0) {
        effect->update = effect_expand_projectile_puff;
        effect->flags = 0x41f;
        effect->alpha = 1.0f;
        effect->intensity = size;
        effect->target_scale = size * (1.0f + 1.0f) / 3.0f;
        effect->silent = 1;
    }
}
