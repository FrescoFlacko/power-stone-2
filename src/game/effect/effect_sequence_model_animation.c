/* @unit 0c14ea40-0c14f04c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"

typedef Ang3 Angle;
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    void *definition;
    char padc[8];
    float alpha;
    char pad18[0x6c - 0x18];
    Vec3 position;
    Angle rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad9c[4];
    int spin;
} Model;
typedef struct {
    float shift;
    signed char slot, timer;
} State;
typedef struct {
    char pad0[0x14];
    signed char phase;
    char pad15[7];
    short timer, fade_timer;
    char pad20[0xc4 - 0x20];
    Model *models[16];
    char pad104[0x41c - 0x104];
    State state;
} Effect;
extern int mesh_stream_begin_edit(void *, void *);
extern int mesh_stream_next_record(void);
extern int mesh_stream_read_uv_pair(float *, float *);
extern int mesh_stream_write_uv_pair(float *, float *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Effect *);
extern Vec3 effect_sequence_zero_position;
extern Angle effect_sequence_zero_rotation;
extern signed char effect_sequence_wobble_steps[];
extern ScreenRenderState screen_render_state;
extern int common_model_bank;
void effect_sequence_scroll_model(Effect *e)
{
    float x, y;
    State *state = &e->state;
    mesh_stream_begin_edit(e->models[5]->definition, e->models[0]->definition);
    state->shift -= 0.06666667f;
    while (mesh_stream_next_record() == 0) {
        mesh_stream_read_uv_pair(&x, &y);
        x += state->shift;
        mesh_stream_write_uv_pair(&x, &y);
    }
}
void effect_sequence_spawn_trail_part(Effect *e)
{
    State *state = &e->state;
    if (--state->timer == 0) {
        Model *m = e->models[state->slot + 6];
        if (m->active)
            state->timer = 1;
        else {
            Model *source;
            state->timer = 2;
            state->slot = (state->slot + 1) % 2;
            source = e->models[3];
            m->active = 1;
            m->position = source->position;
            m->rotation = source->rotation;
            m->flags |= 0x400;
            m->alpha = 1.0f;
        }
    }
}
void effect_sequence_fade_trail_parts(Effect *e)
{
    register unsigned int offset;
    for (offset = 24;;) {
        Model *m = *(Model **)((char *)&e->models[0] + offset);
        if (m->active) {
            m->alpha -= 0.1f;
            if (!(m->alpha > 0.0f))
                m->active = 0;
        }
        if ((offset += 4) >= 32u)
            break;
    }
}
void effect_sequence_phase_tick(Effect *e)
{
    Model *n, *m;
    float v;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 20;
        n = e->models[0];
        n->active = 1;
        n->flags |= 0xc00;
        n->velocity.x = -19.5f;
        n->velocity.z = 19.55f;
        n->velocity.y = 0.0f;
        n->alpha = 1.0f;
        break;
    case 1:
        n = e->models[0];
        vector3_add(&n->position, &n->position, &n->velocity);
        if (--e->timer == 0) {
            e->phase++;
            e->timer = 10;
            n->spin = -1638;
        }
        effect_sequence_scroll_model(e);
        break;
    case 2:
        n = e->models[0];
        n->rotation.y += n->spin;
        n->position.x += math_sin_angle16(n->rotation.y - 16384) * 10.0f;
        n->position.z += math_cos_angle16(n->rotation.y - 16384) * 10.0f;
        if (!(500.0f > n->position.z))
            n->position.z = 500.0f;
        if (--e->timer == 0) {
            e->phase++;
            e->timer = 30;
            n->velocity.x = -(n->position.x / 30.0f);
            n->velocity.z = -(n->position.z / 30.0f);
            n->velocity.y = 0.0f;
            n->spin = -1911;
        }
        effect_sequence_scroll_model(e);
        break;
    case 3:
        n = e->models[0];
        vector3_add(&n->position, &n->position, &n->velocity);
        n->rotation.y += n->spin;
        if (--e->timer == 0) {
            e->phase++;
            e->timer = 20;
            n->position = effect_sequence_zero_position;
            n->position.z = 0.0f;
            n->rotation = effect_sequence_zero_rotation;
            e->models[2]->active = 1;
            e->models[2]->flags |= 0x400;
            e->models[2]->alpha = 0.0f;
        }
        effect_sequence_scroll_model(e);
        break;
    case 4:
        e->models[0]->alpha -= 0.05f;
        e->models[2]->alpha += 0.05f;
        if (--e->timer == 0) {
            e->phase++;
            e->models[0]->active = 0;
            e->models[2]->alpha = 1.0f;
            n = e->models[3];
            n->active = 1;
            n->velocity.y = -20.0f;
            e->timer = 10;
        }
        break;
    case 5:
        n = e->models[3];
        n->position.y += n->velocity.y;
        if (--e->timer == 0) {
            e->phase++;
            n->position.y = 0.0f;
            e->timer = 0;
        }
        break;
    case 6:
        v = effect_sequence_wobble_steps[e->timer];
        e->models[2]->position.y -= v;
        e->models[3]->position.y += v * 2.0f;
        e->timer++;
        if (!v) {
            e->phase++;
            e->models[2]->position.y = 0.0f;
            n = e->models[3];
            n->position.y = 0.0f;
            n->velocity.z = -49.9f;
            e->timer = 10;
        }
        break;
    case 7:
        if (--e->timer == 0) {
            e->phase++;
            e->timer = 10;
        }
        break;
    case 8:
        n = e->models[3];
        n->position.z += n->velocity.z;
        effect_sequence_spawn_trail_part(e);
        effect_sequence_fade_trail_parts(e);
        if (--e->timer == 0) {
            e->phase++;
            n->position.z = 0.1f;
            m = e->models[1];
            m->active = 1;
            m->scale.z = 1.0f;
            m->velocity.z = -0.016666668f;
            m->flags |= 0x410;
            m->alpha = 0.0f;
            m->position.z = 41.0f;
            m = e->models[4];
            m->active = 1;
            m->flags |= 0x400;
            m->alpha = 1.0f;
            e->fade_timer = 40;
            e->models[3]->active = 0;
        }
        break;
    case 9:
        effect_sequence_fade_trail_parts(e);
        if (screen_render_state.color[0] != 0xffffffffu) {
            screen_render_state.color[0] += 0x11111111u;
            screen_render_state.color[1] += 0x11111111u;
            screen_render_state.color[2] += 0x11111111u;
            if (screen_render_state.color[0] == 0xffffffffu) {
                e->models[3]->active = 1;
                model_bank_bind_part_origin(e->models[3], 0, 6, common_model_bank);
                e->models[2]->active = 0;
            }
        }
        n = e->models[1];
        if (n->alpha != 1.0f) {
            if (!(1.0f > (n->alpha += 0.0625f)))
                n->alpha = 1.0f;
        }
        if (e->fade_timer != 0)
            e->fade_timer--;
        else {
            m = e->models[4];
            if (m->alpha > 0.0f) {
                if (!((m->alpha -= 0.0625f) > 0.0f))
                    m->alpha = 0.0f;
            }
        }
        n = e->models[1];
        n->scale.z += n->velocity.z;
        if (!(n->scale.z > 0.0f)) {
            e->phase++;
            n->active = 0;
        }
        break;
    case 10:
        break;
    case 11:
        object_destroy_and_unlink(e);
        break;
    }
}
