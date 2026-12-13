/* @unit 0c1539c0-0c154e00 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    GamePlayer *owner;
    signed char phase, subphase;
    char pad16[6];
    unsigned short timer;
    short frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
};
typedef struct {
    short pressed;
    char pad2[38];
} PadState;

extern GamePlayer player_table[];
extern PadState result_pad_states[];
extern int effect_model_bank, banner_model_bank;
extern signed char boss_battle_kind;
extern Obj *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern void model_bank_bind_single_part(Model *, int, int, int);
extern void model_bank_bind_part_origin(Model *, int, int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
void player_hud_marker_tick(Obj *e);

void player_hud_marker_spawn(void)
{
    int i;
    Obj *o;
    for (i = 0; i < 4; i++) {
        if (player_table[i].present) {
            if ((o = object_create_with_initializer(5, 0, 9)) != 0) {
                o->id = -1;
                o->callback = player_hud_marker_tick;
                o->owner = &player_table[i];
                o->variant = i;
                o->flags = 31;
                o->kind = 1;
                o->scale.x = o->scale.y = o->scale.z = 1.0f;
                o->rotation.x = o->rotation.z = o->rotation.y = 0;
            }
        }
    }
}

#define WAVE(base, peak) ((base) + (math_sin_angle16(e->delay) + 1.0f) * ((peak) - (base)) / 2.0f)
#define PULSE(m)                             \
    switch (player_table[e->variant].team) { \
    case 0:                                  \
        m->red = WAVE(1.0f, 1.0f);           \
        m->green = WAVE(0.8f, 0.1f);         \
        m->blue = WAVE(0.8f, 0.1f);          \
        break;                               \
    case 1:                                  \
        m->red = WAVE(1.0f, 1.0f);           \
        m->green = WAVE(1.0f, 0.9f);         \
        m->blue = WAVE(0.7f, 0.0f);          \
        break;                               \
    case 2:                                  \
        m->red = WAVE(0.7f, 0.0f);           \
        m->green = WAVE(0.8f, 0.4f);         \
        m->blue = WAVE(1.0f, 1.0f);          \
        break;                               \
    case 3:                                  \
        m->red = WAVE(0.7f, 0.0f);           \
        m->green = WAVE(1.0f, 0.7f);         \
        m->blue = WAVE(0.8f, 0.25f);         \
        break;                               \
    }

void player_hud_marker_tick(register Obj *e)
{
    float radius;
    Model *m;
    switch (e->phase) {
    case 0:
        m = e->models[0];
        model_bank_bind_single_part(m, 0, 89, effect_model_bank);
        m->active = 0;
        m->flags = 63;
        m->anchor = e->models[7]->transform;
        m->scale.x = m->scale.y = m->scale.z = 0.5f;
        m->position.x -= 100.0f;
        m->position.y += 200.0f;
        m = e->models[1];
        model_bank_bind_single_part(m, 0, 89, effect_model_bank);
        m->active = 0;
        m->flags = 63;
        m->anchor = e->models[7]->transform;
        m->scale.x = m->scale.y = m->scale.z = 0.5f;
        m->position.x += 100.0f;
        m->position.y += 200.0f;
        m = e->models[2];
        model_bank_bind_single_part(m, 5, 89, effect_model_bank);
        m->active = 0;
        m->flags = 63;
        m->anchor = e->models[7]->transform;
        m->scale.x = m->scale.y = m->scale.z = 0.5f;
        m->position.x -= 100.0f;
        m->position.y += 200.0f;
        m = e->models[3];
        model_bank_bind_single_part(m, 4, 89, effect_model_bank);
        m->active = 0;
        m->flags = 63;
        m->anchor = e->models[7]->transform;
        m->scale.x = m->scale.y = m->scale.z = 0.5f;
        m->position.x += 100.0f;
        m->position.y += 200.0f;
        m = e->models[4];
        model_bank_bind_single_part(m, player_table[e->variant].stone[0], 14, effect_model_bank);
        m->active = 0;
        m->flags = 31;
        m->scale.x = m->scale.y = m->scale.z = 0.7f;
        m->position.y -= 50.0f;
        m = e->models[5];
        model_bank_bind_single_part(m, player_table[e->variant].stone[1], 14, effect_model_bank);
        m->active = 0;
        m->flags = 31;
        m->scale.x = m->scale.y = m->scale.z = 0.7f;
        m->position.y -= 50.0f;
        m = e->models[6];
        model_bank_bind_single_part(m, 0, 73, effect_model_bank);
        m->active = 1;
        m->flags = 543;
        m->scale.x = m->scale.y = m->scale.z = 0.5f;
        switch (player_table[e->variant].team) {
        case 0:
            m->red = 1.0f;
            m->green = 0.1f;
            m->blue = 0.1f;
            break;
        case 1:
            m->red = 1.0f;
            m->green = 0.9f;
            m->blue = 0.0f;
            break;
        case 2:
            m->red = 0.0f;
            m->green = 0.4f;
            m->blue = 1.0f;
            break;
        case 3:
            m->red = 0.0f;
            m->green = 0.7f;
            m->blue = 0.25f;
            break;
        }
        m = e->models[7];
        model_bank_bind_single_part(m, e->variant, 72, effect_model_bank);
        m->active = 1;
        m->flags = 575;
        m->scale.x = m->scale.y = m->scale.z = 0.3f;
        m->position.y += 30.0f;
        switch (player_table[e->variant].team) {
        case 0:
            m->red = 1.0f;
            m->green = 0.8f;
            m->blue = 0.8f;
            break;
        case 1:
            m->red = 1.0f;
            m->green = 1.0f;
            m->blue = 0.7f;
            break;
        case 2:
            m->red = 0.7f;
            m->green = 0.8f;
            m->blue = 1.0f;
            break;
        case 3:
            m->red = 0.7f;
            m->green = 1.0f;
            m->blue = 0.8f;
            break;
        }
        m = e->models[8];
        model_bank_bind_single_part(m, 5, 72, effect_model_bank);
        m->active = 1;
        m->flags = 63;
        m->scale.x = m->scale.y = m->scale.z = 0.3f;
        m->position.y += 30.0f;
        e->enabled = 1;
        e->timer = 0;
        e->frame = 0;
        e->delay = 0;
        e->origin.x = 0.0f;
        ++e->phase;
    case 1:
        if (player_table[e->variant].health) {
            e->frame = -16384;
            e->models[6]->scale.x = e->models[6]->scale.z =
                player_table[e->variant].health * 0.5f / 1000.0f;
            e->models[6]->scale.y = (math_sin_angle16(e->frame) + 1.0f) *
                                        (math_sin_angle16(e->frame) + 1.0f) * 0.25f / 4.0f +
                                    0.5f;
            if (player_table[e->variant].busy) {
                if (boss_battle_kind) {
                    m = e->models[7];
                    model_bank_bind_single_part(m, 16, 72, effect_model_bank);
                    m->active = 1;
                    m->flags = 575;
                    m->position.y += 30.0f;
                    m->scale.x = 0.3f;
                    m->scale.y = 0.3f;
                    PULSE(m)
                } else {
                    m = e->models[7];
                    model_bank_bind_single_part(m, 17, 72, effect_model_bank);
                    m->active = 1;
                    m->flags = 575;
                    m->position.y += 30.0f;
                    m->scale.x = 0.3f;
                    m->scale.y = 0.3f;
                    switch (player_table[e->variant].team) {
                    case 0:
                        m->red = WAVE(1.0f, 1.0f);
                        m->green = WAVE(0.8f, 0.1f);
                        m->blue = WAVE(0.8f, 0.1f);
                        break;
                    case 1:
                        m->red = WAVE(1.0f, 1.0f);
                        m->green = WAVE(1.0f, 0.9f);
                        m->blue = WAVE(0.7f, 0.0f);
                        break;
                    case 2:
                        m->red = WAVE(0.7f, 0.0f);
                        m->green = WAVE(0.8f, 0.4f);
                        m->blue = WAVE(1.0f, 1.0f);
                        break;
                    case 3:
                        m->red = WAVE(0.7f, 0.0f);
                        m->green = WAVE(1.0f, 0.7f);
                        m->blue = WAVE(0.8f, 0.25f);
                        break;
                    default:
                        break;
                    }
                }
                m = e->models[8];
                m->active = 0;
            } else {
                m = e->models[7];
                model_bank_bind_single_part(m, e->variant, 72, effect_model_bank);
                m->active = 1;
                m->flags = 575;
                m->position.y += 30.0f;
                m->scale.x = 0.3f;
                m->scale.y = 0.3f;
                PULSE(m)
                m = e->models[8];
                m->active = 1;
            }
        } else {
            e->frame += 1638;
            e->models[6]->scale.x = e->models[6]->scale.y = e->models[6]->scale.z =
                (math_sin_angle16(e->frame) + 1.0f) * (math_sin_angle16(e->frame) + 1.0f) * 0.25f /
                    4.0f +
                0.5f;
            if (e->owner->countdown / 120 < 10 && e->owner->countdown % 120 < 60) {
                m = e->models[7];
                model_bank_bind_single_part(m, 0, e->owner->countdown / 120 + 26,
                                            banner_model_bank);
                m->active = 1;
                m->flags = 575;
                m->position.y += 45.0f;
                m->scale.x = 8.0f;
                m->scale.y = 8.0f;
                switch (e->owner->countdown / 120) {
                case 0:
                case 1:
                    m->red = 1.0f;
                    m->green = 0.0f;
                    m->blue = 0.0f;
                    break;
                case 2:
                case 3:
                    m->red = 1.0f;
                    m->green = 0.5f;
                    m->blue = 0.0f;
                    break;
                case 4:
                case 5:
                    m->red = 1.0f;
                    m->green = 1.0f;
                    m->blue = 0.0f;
                    break;
                case 6:
                case 7:
                    m->red = 0.0f;
                    m->green = 1.0f;
                    m->blue = 0.0f;
                    break;
                case 8:
                case 9:
                    m->red = 0.0f;
                    m->green = 0.0f;
                    m->blue = 1.0f;
                }
            } else {
                if (result_pad_states[e->owner->player].pressed) {
                    e->origin.x += 0.05f;
                    if (e->origin.x > 0.75f)
                        e->origin.x = 0.75f;
                } else {
                    e->origin.x -= 0.005f;
                    if (e->origin.x < 0.5f)
                        e->origin.x = 0.5f;
                }
                m = e->models[7];
                model_bank_bind_single_part(m, 4, 72, effect_model_bank);
                m->active = 1;
                m->flags = 575;
                m->position.y += (e->origin.x + 0.5f) * 40.0f;
                m->scale.x = e->origin.x;
                m->scale.y = e->origin.x;
                PULSE(m)
            }
            m = e->models[8];
            m->active = 0;
        }
        switch (e->owner->b3759) {
        case 1:
            m = e->models[0];
            model_bank_bind_single_part(m, e->timer / 3 % 3, 89, effect_model_bank);
            m->active = 1;
            m->flags = 63;
            m->anchor = e->models[7]->transform;
            m->scale.x = m->scale.y = m->scale.z = 0.5f;
            m->position.x -= 100.0f;
            m->position.y += 200.0f;
            m = e->models[1];
            model_bank_bind_single_part(m, e->timer / 3 % 3, 89, effect_model_bank);
            m->active = 1;
            m->flags = 63;
            m->anchor = e->models[7]->transform;
            m->scale.x = m->scale.y = m->scale.z = 0.5f;
            m->position.x += 100.0f;
            m->position.y += 200.0f;
            m = e->models[2];
            model_bank_bind_single_part(m, 5, 89, effect_model_bank);
            m->active = 1;
            m->flags = 63;
            m->anchor = e->models[7]->transform;
            m->scale.x = m->scale.y = m->scale.z = 0.5f;
            m->position.x -= 100.0f;
            m->position.y += 200.0f;
            if (e->timer / 8 % 2)
                m->rotation.z = 3640;
            else
                m->rotation.z = -3640;
            m = e->models[3];
            model_bank_bind_single_part(m, e->timer / 8 % 2 + 3, 89, effect_model_bank);
            m->active = 1;
            m->flags = 63;
            m->anchor = e->models[7]->transform;
            m->scale.x = m->scale.y = m->scale.z = 0.5f;
            m->position.x += 100.0f;
            m->position.y += 200.0f;
            break;
        case 2:
            m = e->models[0];
            m->active = 0;
            m = e->models[1];
            model_bank_bind_single_part(m, e->timer / 3 % 3, 89, effect_model_bank);
            m->active = 1;
            m->flags = 63;
            m->anchor = e->models[7]->transform;
            m->scale.x = m->scale.y = m->scale.z = 0.5f;
            m->position.x += 0.0f;
            m->position.y += 200.0f;
            m = e->models[2];
            m->active = 0;
            m = e->models[3];
            model_bank_bind_single_part(m, e->timer / 8 % 2 + 3, 89, effect_model_bank);
            m->active = 1;
            m->flags = 63;
            m->anchor = e->models[7]->transform;
            m->scale.x = m->scale.y = m->scale.z = 0.5f;
            m->position.x += 0.0f;
            m->position.y += 200.0f;
            break;
        default:
            m = e->models[0];
            m->active = 0;
            m = e->models[1];
            m->active = 0;
            m = e->models[2];
            m->active = 0;
            m = e->models[3];
            m->active = 0;
            break;
        }
        radius = 30.0f;
        if (player_table[e->variant].stones == 2) {
            m = e->models[4];
            model_bank_bind_part_origin(m, player_table[e->variant].stone[0], 14,
                                        effect_model_bank);
            m->active = 1;
            m->position.x = radius * math_sin_angle16(e->delay);
            m->position.z = radius * math_cos_angle16(e->delay);
            m = e->models[5];
            model_bank_bind_part_origin(m, player_table[e->variant].stone[1], 14,
                                        effect_model_bank);
            m->position.x = -(math_sin_angle16(e->delay) * 30.0f);
            m->position.z = -(math_cos_angle16(e->delay) * 30.0f);
            m->active = 1;
        } else if (player_table[e->variant].stones == 1) {
            m = e->models[4];
            model_bank_bind_part_origin(m, player_table[e->variant].stone[0], 14,
                                        effect_model_bank);
            m->active = 1;
            m->position.x = radius * math_sin_angle16(e->delay);
            m->position.z = radius * math_cos_angle16(e->delay);
            m = e->models[5];
            m->active = 0;
        } else {
            m = e->models[4];
            m->active = 0;
            m = e->models[5];
            m->active = 0;
        }
        e->models[6]->rotation.y += 182;
        ++e->timer;
        e->delay -= 1092;
        e->enabled = e->owner->visible;
        e->position = e->owner->position;
        e->position.y += (float)e->owner->player + 250.0f;
        if (!e->owner->countdown)
            ++e->phase;
        if (!player_table[e->variant].present)
            ++e->phase;
        if (player_table[e->variant].kind != 12 && player_table[e->variant].kind != 13)
            break;
    default: {
        Obj *o = e;
        object_destroy_and_unlink(o);
    } break;
    }
}
