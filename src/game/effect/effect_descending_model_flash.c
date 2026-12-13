/* @unit 0c16c8e8-0c16cd3c @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    char pad0[6];
    unsigned short flags;
    char pad8[16];
    Vec3 tint;
    float intensity;
    char pad28[80];
    int pitch;
} Part;
typedef struct FlashEffect FlashEffect;
struct FlashEffect {
    char pad0;
    signed char player_id;
    signed char variant;
    char pad3;
    void (*update)(FlashEffect *);
    char pad8[12];
    signed char phase, fade;
    char pad16;
    signed char sound_variant;
    char pad18[4];
    short timer, frame_timer, frame;
    char pad22[6];
    Vec3 position;
    struct {
        int x, y, z;
    } rotation;
    Vec3 scale, velocity;
    union {
        Vec3 acceleration;
        struct {
            float growth, vertical_acceleration, intensity;
        } flash;
    } motion;
    char pad64[68];
    signed char visible;
    signed char layer;
    char padaa[2];
    unsigned short flags;
    char padae[2];
    float alpha;
    char padb4[16];
    Part *parts[16];
    char pad104[38];
    short contact, contact_flags, hit_flags;
};
extern int model_bank_get_part_count(int, int);
extern FlashEffect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(FlashEffect *, int, int);
extern void effect_tick_expanding_flash(FlashEffect *);
extern int rand(void);
extern int effect_model_bank;

typedef struct {
    float velocity, acceleration;
} Launch;
extern const Launch effect_descending_model_launches[];
extern float stage_floor_height;
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void object_destroy_and_unlink(FlashEffect *);
extern void audio_play_default_positioned_effect(int, Vec3 *);
extern void audio_play_positioned_effect(int, Vec3 *);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
void effect_spawn_model_flash(Vec3 *, float);

void effect_tick_descending_model(FlashEffect *p)
{
    Part *part;
    switch (p->phase) {
    case 0:
        p->timer = p->variant * 2 + rand() % 8;
        part = p->parts[0];
        part->pitch = -5461;
        part = p->parts[1];
        part->tint.x = 0.0f;
        part->tint.y = 0.0f;
        part->tint.z = 0.0f;
        p->phase++;
        break;
    case 1:
        if (--p->timer != 0)
            return;
        {
            int idx = rand() % 4;
            p->velocity.y = effect_descending_model_launches[idx].velocity;
            p->velocity.z = -p->velocity.y / (1.0f + 1.0f);
            p->motion.flash.vertical_acceleration =
                effect_descending_model_launches[idx].acceleration;
        }
        p->timer = 100;
        p->frame_timer = 3;
        p->frame = 1;
        p->phase++;
        audio_play_default_positioned_effect(101, &p->position);
        p->visible = 1;
        break;
    case 2:
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->motion.acceleration);
        part = p->parts[1];
        part->tint.x += 0.01f;
        part->tint.y += 0.01f;
        part->tint.z += 0.01f;
        if (--p->frame_timer == 0) {
            p->frame_timer = 3;
            switch (p->frame) {
            case 1:
                p->frame = 2;
                break;
            case 2:
                p->frame = 3;
                break;
            case 3:
                p->frame = 4;
                break;
            case 4:
                p->frame = 1;
                break;
            }
            part = p->parts[2];
            model_bank_bind_single_part(part, p->frame, 84, effect_model_bank);
        }
        if (!(p->position.y > stage_floor_height + 500.0f)) {
            p->phase++;
            p->velocity.y = -2.0f;
            p->velocity.z = 1.0f;
            p->timer = 120;
            p->frame_timer = 0;
            p->frame = 0;
            effect_spawn_model_flash(&p->position, 1.2f);
        }
        break;
    default:
        object_destroy_and_unlink(p);
        return;
    }
}

void effect_tick_expanding_flash(FlashEffect *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->visible = 1;
        p->motion.flash.vertical_acceleration = p->motion.acceleration.x / 5.0f;
        p->scale.x = p->scale.y = p->scale.z = 0.0f;
        if (!p->sound_variant) {
            int sound;
            if (!(p->motion.flash.intensity > 0.3f))
                sound = 205;
            else if (!(p->motion.flash.intensity > 0.8f))
                sound = 208;
            else
                sound = 209;
            audio_play_positioned_effect(sound, &p->position);
        }
        p->timer = 8;
        p->hit_flags = 0;
        p->contact_flags = 0;
        /* fall through */
    case 1:
        p->rotation.y += 108;
        p->scale.x += p->motion.flash.vertical_acceleration;
        p->scale.y += p->motion.flash.vertical_acceleration;
        p->scale.z += p->motion.flash.vertical_acceleration;
        if (p->timer) {
            p->timer--;
            if (!p->timer)
                p->contact = 0;
        }
        switch (p->fade) {
        case 0:
            if (!(p->scale.x < p->motion.acceleration.x))
                p->motion.flash.vertical_acceleration *= 0.1f;
            p->fade++;
            break;
        case 1:
            if (!((p->alpha -= 0.0625f) > 0.0f)) {
                object_destroy_and_unlink(p);
                return;
            }
            break;
        }
        break;
    }
}

void effect_spawn_model_flash(Vec3 *position, float intensity)
{
    int count = model_bank_get_part_count(32, effect_model_bank);
    FlashEffect *effect;
    if ((effect = object_create_with_initializer(6, 0, count)) != 0) {
        int i;
        unsigned short flag;
        model_bank_bind_object_parts(effect, 32, effect_model_bank);
        effect->player_id = -1;
        effect->layer = 33;
        effect->position = *position;
        effect->update = effect_tick_expanding_flash;
        effect->flags = 0x41f;
        effect->alpha = 1.0f;
        effect->motion.flash.intensity = intensity;
        effect->motion.flash.growth = intensity * (1.0f + 1.0f) / 3.0f;
        flag = 0x1000;
        for (i = 0; i < count; ++i) {
            effect->parts[i]->flags |= flag;
            effect->parts[i]->intensity = intensity;
        }
        effect->sound_variant = rand() % 2;
    }
}
