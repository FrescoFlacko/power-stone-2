/* @unit 0c0d2880-0c0d3004 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Recycled stage particles: a factory, random placement inside per-phase table
 * ranges, and the three motion/recycle phases. */
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, kind;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char phase, subphase;
    char pad16[8];
    short counter;
    char pad20[8];
    Vec3 position;
    char pad34[24];
    float drift;
    char pad50[88];
    signed char visible, mode;
    char padaa[2];
    short flags;
    char padae[18];
    int count;
    Model *models[16];
};
typedef struct {
    short count, resource;
    float step[3];
    float y[2];
} ParticleKind;
typedef struct {
    float x[3][2];
    float y[3][2];
    float z[3][2];
} ParticleRanges;
typedef struct {
    char pad0[21];
    signed char level;
    char pad16[1030];
    Obj *focus;
} Stage;

extern ParticleKind stage_particle_kinds[];
extern ParticleRanges stage_particle_ranges;
extern Vec3 stage_particle_scatter_zero_position;
extern Stage stage_control;
extern signed char stage_area;
extern int common_model_bank;
extern int rand(void);
extern float math_sin_angle16(int);
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Model *, int, int, int);

#define RANDOM ((float)(rand() % 128) / 128.0f)

void stage_particle_scatter_in_range(Obj *e, int kind, int flags)
{
    int i;
    float dx;
    float dz;
    float dy;
    float *range;
    ParticleKind *rec;
    Model *m;
    e->drift = 0.0f;
    e->position = stage_particle_scatter_zero_position;
    dx = stage_particle_ranges.x[kind][1] - stage_particle_ranges.x[kind][0];
    dz = stage_particle_ranges.z[kind][1] - stage_particle_ranges.z[kind][0];
    if (0U)
        e->drift = dz;
    if (kind == 1)
        range = stage_particle_ranges.y[kind];
    else {
        (void)(&rec);
        range = (rec = &stage_particle_kinds[e->kind])->y;
    }
    dy = range[1] - range[0];
    for (i = 0; i < e->count; i++) {
        m = e->models[i];
        if (kind == 1)
            m->position.y =
                ((((float)(rand() % 128)) / 128.0f) * dy) + stage_particle_ranges.y[kind][0];
        else
            m->position.y =
                ((((float)(rand() % 128)) / 128.0f) * dy) + stage_particle_kinds[e->kind].y[0];
        m->position.x =
            ((((float)(rand() % 128)) / 128.0f) * dx) + stage_particle_ranges.x[kind][0];
        m->position.z =
            ((((float)(rand() % 128)) / 128.0f) * dz) + stage_particle_ranges.z[kind][0];
    }
    if (2 == flags) {
        for (i = 0; i < e->count; i++) {
            m = e->models[i];
            m->flags |= 0x400;
            m->alpha = 1.0f;
        }
    }
}

void stage_particle_field_tick(Obj *e)
{
    int i;
    int mode;
    Obj **focus;
    float dx;
    float step;
    float dy;
    float dz;
    float drift;
    Model *m;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->counter = 0;
        if (0U)
            e->drift = -500.0f;
        stage_particle_scatter_in_range(e, 0, 0);
    case 1:
        mode = stage_area;
        switch (e->subphase) {
        case 0:
            if (mode) {
                e->subphase += 1;
                stage_particle_scatter_in_range(e, 1, 1);
                return;
            }
            e->counter++;
            e->position.y = 150.0f + (100.0f * math_sin_angle16(e->counter << 8));
            focus = &stage_control.focus;
            if ((*focus)->subphase == 1) {
                if (e->drift > (-20.0f))
                    e->drift -= 1.0f;
            } else if ((*focus)->subphase == 2) {
                if (e->drift < 20.0f)
                    e->drift += 1.0f;
            } else if (!(e->drift < 0.0f))
                e->drift -= 1.0f;
            else if (e->drift < 0.0f)
                e->drift += 1.0f;
            step = stage_particle_kinds[e->kind].step[0];
            dx = stage_particle_ranges.x[0][1] - stage_particle_ranges.x[0][0];
            dy = stage_particle_kinds[e->kind].y[1] - stage_particle_kinds[e->kind].y[0];
            for (i = 0; i < e->count; i++) {
                m = e->models[i];
                m->position.z += step;
                m->position.x += e->drift;
                if (stage_control.level >= 7)
                    m->position.y += 10.0f;
                if (m->position.z < stage_particle_ranges.z[0][0]) {
                    m->position.x =
                        ((((float)(rand() % 128)) / 128.0f) * dx) + stage_particle_ranges.x[0][0];
                    m->position.z = ((500.0f * (((float)(rand() % 128)) / 128.0f)) +
                                     stage_particle_ranges.z[0][1]) +
                                    (-500.0f);
                    m->position.y = ((((float)(rand() % 128)) / 128.0f) * dy) +
                                    stage_particle_kinds[e->kind].y[0];
                    if (stage_control.level >= 7)
                        m->position.y -= 600.0f;
                }
            }
            break;
        case 1:
            if (mode != 1) {
                ++e->subphase;
                stage_particle_scatter_in_range(e, 2, 2);
                return;
            }
            step = stage_particle_kinds[e->kind].step[1];
            dx = stage_particle_ranges.x[1][1] - stage_particle_ranges.x[1][0];
            dz = stage_particle_ranges.z[1][1] - stage_particle_ranges.z[1][0];
            i = 0;
            drift = step / 1.5f;
            for (; i < e->count; i++) {
                m = e->models[i];
                if (0U)
                    m->alpha = 0U;
                m->position.y += step;
                m->position.x -= drift;
                m->position.z -= drift;
                if (m->position.y > stage_particle_ranges.y[1][1]) {
                    m->position.x =
                        ((((float)(rand() % 128)) / 128.0f) * dx) + stage_particle_ranges.x[1][0];
                    m->position.z =
                        ((((float)(rand() % 128)) / 128.0f) * dz) + stage_particle_ranges.z[1][0];
                    m->position.y = (stage_particle_ranges.y[1][0] +
                                     (200.0f * (((float)(rand() % 128)) / 128.0f))) +
                                    (-200.0f);
                }
            }
            break;
        default:
            step = stage_particle_kinds[e->kind].step[2];
            dx = stage_particle_ranges.x[2][1] - stage_particle_ranges.x[2][0];
            for (i = 0; i < e->count; i++) {
                m = e->models[i];
                m->position.z += step;
                if (e->kind == 1) {
                    if (m->position.z < (-200.0f)) {
                        if (m->position.z < (-800.0f)) {
                            m->position.x = ((((float)(rand() % 128)) / 128.0f) * dx) +
                                            stage_particle_ranges.x[2][0];
                            m->position.z = ((500.0f * (((float)(rand() % 128)) / 128.0f)) +
                                             stage_particle_ranges.z[2][1]) +
                                            (-500.0f);
                            m->alpha = 1.0f;
                        } else {
                            m->alpha = (m->position.z + 800.0f) / 600.0f;
                            if (m->alpha < 0.0f)
                                m->alpha = 0.0f;
                        }
                    }
                } else if (m->position.z < stage_particle_ranges.z[2][0]) {
                    m->position.x =
                        ((((float)(rand() % 128)) / 128.0f) * dx) + stage_particle_ranges.x[2][0];
                    m->position.z = ((500.0f * (((float)(rand() % 128)) / 128.0f)) +
                                     stage_particle_ranges.z[2][1]) +
                                    (-500.0f);
                }
            }
            break;
        }
        return;
    }
}

void stage_particle_field_spawn(int kind)
{
    Obj *e;
    int i;
    Model *m;
    e = object_create_with_initializer(5, 0, stage_particle_kinds[kind].count);
    if (e == 0)
        return;
    e->id = -1;
    e->kind = kind;
    e->callback = stage_particle_field_tick;
    e->flags = 1;
    e->mode = 33;
    for (i = 0; i < e->count; i++) {
        m = e->models[i];
        model_bank_bind_single_part(m, 0, stage_particle_kinds[kind].resource, common_model_bank);
        if (kind == 1) {
            m->flags = 37;
            m->rotation.y = -16384;
        }
    }
    if (0U)
        e->count = 37;
    if (0U)
        e->kind = kind;
    if (0U)
        e->id = kind;
}
