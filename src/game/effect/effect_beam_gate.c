/* @unit 0c0e1b20-0c0e1fa4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
/* Beam gate: aim the beam model at the target anchor, grow it in, sweep it down, fade both halves out,
   then rain a line of pulsing flares before retiring; and the beam spawner. */
typedef struct Model {
    char pad0[6];
    short flags;
    char pad8[0x14 - 8];
    struct {
        int tint;
        float fade, fade_y, fade_z;
    } glow;
    char pad24[0x6c - 0x24];
    Vec3 offset;
    int pitch, yaw;
    char pad80[0x84 - 0x80];
    Vec3 scale;
} Model;
typedef struct Obj {
    signed char active, owner_id, variant;
    char pad3[4 - 3];
    void (*update)(struct Obj *);
    char pad8[0x14 - 8];
    signed char phase, step;
    char pad16[0x1c - 0x16];
    short timer, angle, flare;
    char pad22[0x28 - 0x22];
    Vec3 position;
    char pad34[0x40 - 0x34];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char hidden, layer;
    char padaa[2];
    short kind;
    char padae[0xc4 - 0xae];
    Model *models[2];
    char padcc[0x12a - 0xcc];
    short glow;
    char pad12c[0x136 - 0x12c];
    signed char glow_step;
} Obj;
extern signed char stage_area;
extern Vec3 effect_beam_gate_anchor;
extern Vec3 effect_beam_gate_beam_offset;
extern Vec3 effect_beam_gate_zero_position;
extern int effect_beam_gate_model_ids[2];
extern int effect_beam_gate_model_flags[2];
extern int common_model_bank;
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_length(Vec3 *);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern void object_destroy_and_unlink(Obj *);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void effect_spawn_model_stream_follower(Obj *);
extern void stage_spawn_pulsing_flare(Vec3 *);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void actor_select_stage_animation(Obj *, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
void effect_beam_gate_tick(Obj *p);

void effect_beam_gate_aim_model(Model *m)
{
    Vec3 d;
    float h;
    vector3_subtract(&d, &effect_beam_gate_anchor, &m->offset);
    h = vector3_length(&d);
    m->scale.z = h / 100.0f;
    m->yaw = math_atan2_angle16(d.x, d.z) + 0x8000;
    h = math_signed_sqrt(d.x * d.x + d.z * d.z);
    if (h == 0.0f)
        h = 0.0001f;
    m->pitch = math_atan_angle16(d.y / h);
}

void effect_beam_gate_tick(Obj *p)
{
    Model *m;
    int i, n, off;
    Vec3 pos;
    float zero;
    float far_height;
    void (*play_sound)(int, Vec3 *);
    if (stage_area != 2) {
        object_destroy_and_unlink(p);
        return;
    }
    zero = 0.0f;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->step = 0;
        p->hidden = 1;
        p->position = effect_beam_gate_zero_position;
        {
            const Vec3 *beam_offset = &effect_beam_gate_beam_offset;
            unsigned model_bytes;
            off = 0;
            model_bytes = sizeof(p->models);
            goto init_test;
        init_model:
            m = *(Model **)((char *)&p->models[0] + off);
            m->offset = *beam_offset;
            m->scale.x = m->scale.y = m->scale.z = 1.0f;
            m->glow.fade = m->glow.fade_y = m->glow.fade_z = zero;
            off += 4;
        init_test:
            if ((unsigned)off < model_bytes)
                goto init_model;
        }
        p->angle = 0;
        effect_spawn_model_stream_follower(p);
    case 1:
        m = p->models[0];
        play_sound = audio_send_indexed_command_pair;
        far_height = -19900.0f;
        switch (p->step) {
        case 0:
            p->step++;
            effect_beam_gate_aim_model(m);
            play_sound(74, &p->position);
            break;
        case 1:
            m->glow.fade += 0.125f;
            if (!(m->glow.fade < 1.0f)) {
                m->glow.fade = 1.0f;
                p->glow = 15;
                p->glow_step = 0;
                p->step++;
                p->timer = 30;
            }
            m->glow.fade_y = m->glow.fade_z = m->glow.fade;
            p->models[1]->glow = p->models[0]->glow;
            break;
        case 2:
            m->offset.x -= 66.666664f;
            m->offset.y = far_height;
            if (m->offset.x > -700.0f)
                m->offset.y = -20000.0f;
            effect_beam_gate_aim_model(m);
            if (--p->timer < 0) {
                p->glow = 0;
                p->step++;
            }
            break;
        case 3:
            effect_beam_gate_aim_model(m);
            i = 1;
            for (off = 4; i >= 0; i--, off -= 4) {
                m = *(Model **)((char *)p->models + off);
                m->glow.fade -= 1.0f;
                if (m->glow.fade < zero) {
                    float clamped = zero;
                    m->glow.fade = clamped;
                }
                m->glow.fade_y = m->glow.fade_z = m->glow.fade;
            }
            if (!(m->glow.fade > zero)) {
                p->step++;
                p->timer = 2;
                p->flare = 12;
                p->hidden = 0;
            }
            break;
        case 4:
            if (--p->timer >= 0)
                break;
            p->timer = 2;
            n = (p->flare & 1) + 1;
            for (i = 0; i < n; i++) {
                pos.x = 166.66667f * (float)p->flare - 1000.0f;
                pos.y = far_height;
                if (pos.x < 800.0f && pos.x > -800.0f)
                    pos.y = -20000.0f;
                pos.z = 150.0f;
                if (0U) {
                    p->scale.x = 150.0f;
                    p->scale.x = 150.0f;
                    m->scale.x = 166.66667f;
                }
                stage_spawn_pulsing_flare(&pos);
            }
            if (!(p->flare & 3))
                play_sound(83, &p->position);
            if (--p->flare < 0) {
                play_sound(75, &p->position);
                play_sound(83, &p->position);
                object_destroy_and_unlink(p);
                return;
            }
            break;
        }
        p->models[1]->offset = m->offset;
        p->models[1]->offset.y += 30.0f;
        break;
    }
}

void effect_beam_gate_spawn(void)
{
    Obj *o;
    Model *m;
    int i;
    if ((o = object_create_with_initializer(1, 0, 2)) != 0) {
        const int *model_context;
        const int *model_flags;
        model_context = &common_model_bank, model_flags = effect_beam_gate_model_flags;
        if (0U)
            model_flags = 0;
        for (i = 0; i < 2; i++) {
            m = o->models[i];
            model_bank_bind_single_part(m, 0, effect_beam_gate_model_ids[i], *model_context);
            m->flags = model_flags[i];
        }
        o->models[1]->yaw = -0x4000;
        o->update = effect_beam_gate_tick;
        o->owner_id = -1;
        o->kind = 15;
        o->layer = 0x21;
        actor_select_stage_animation(o, 8);
        o->scale.y = 1.0f;
        o->scale.x = 1.0f;
        o->scale.z = 1.0f;
        if (0U)
            m->scale.x = 1.0f;
        collision_body_config_set(o, 2, 16, 1, 256, 0, 0, 0);
    }
}
