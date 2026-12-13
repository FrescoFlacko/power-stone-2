/* @unit 0c056fc8-0c057384 @fill 00 */
#include "ps2_system.h"
typedef struct {
    int a, b, c, d, e, f, g, h, i, j, k, l;
} F12;
typedef PerfMeterColor Color4;
typedef PerfMeterVertex ProfileVertex;

typedef struct {
    unsigned int flags;
    unsigned char pad[28];
} VertexFlags;

typedef PerfMeterModel ProfileModel;

typedef PerfSample Sample;

extern ProfileModel perf_meter_model;
extern Sample perf_profile_samples[];
extern int perf_profile_sample_count;
extern int perf_profile_frame_time[];
extern int perf_profile_render_load[];
extern int perf_render_list_counts[];
extern signed char debug_perf_meter_hidden[];
extern const Color4 perf_meter_colors[];
extern const Color4 perf_meter_first_color;
extern void matrix_select_stack(int);
extern void matrix_load_extension_identity(void);
extern void render_color_scale_set_both(float, float, float);
extern void render_light_dispatch_projected(void *);

#define STRIP_X(m, left, right)                                                                 \
    ((ProfileVertex *)((char *)m + 112))->pos.x = ((ProfileVertex *)((char *)m + 176))->pos.x = \
        (left);                                                                                 \
    ((ProfileVertex *)((char *)m + 144))->pos.x = ((ProfileVertex *)((char *)m + 208))->pos.x = \
        (right)

#define DRAW_STRIP(m, bottom, top, tint)                                                          \
    ((ProfileVertex *)((char *)m + 112))->y = ((ProfileVertex *)((char *)m + 144))->y = (bottom); \
    ((ProfileVertex *)((char *)m + 176))->y = ((ProfileVertex *)((char *)m + 208))->y = (top);    \
    p = (int)m;                                                                                   \
    f = (VertexFlags *)((char *)m + 112);                                                         \
    do {                                                                                          \
        f->flags |= 1;                                                                            \
    } while (++f < (VertexFlags *)(p + 240));                                                     \
    m->color = (tint);                                                                            \
    render_light_dispatch_projected(m)
#define PRE
#define IN0 (void)f->pad[0];
#define IN1
#define POST (void)f->pad[1];
#define DRAW_STRIP1(m, bottom, top, tint)                                                         \
    ((ProfileVertex *)((char *)m + 112))->y = ((ProfileVertex *)((char *)m + 144))->y = (bottom); \
    ((ProfileVertex *)((char *)m + 176))->y = ((ProfileVertex *)((char *)m + 208))->y = (top);    \
    p = (int)m;                                                                                   \
    f = (VertexFlags *)((char *)m + 112);                                                         \
    PRE do                                                                                        \
    {                                                                                             \
        IN0 f->flags |= 1;                                                                        \
        IN1                                                                                       \
    }                                                                                             \
    while (++f < (VertexFlags *)(p + 240))                                                        \
        ;                                                                                         \
    POST m->color = (tint);                                                                       \
    render_light_dispatch_projected(m)

void debug_perf_meter_draw(void)
{
    ProfileModel *m, *mm;
    ProfileVertex *a, *a2, *b, *c, *d;
    VertexFlags *f, *fend, *fe;
    int s;
    Color4 *color;
    const Color4 *first_color;
    Sample *sample, *first_sample;
    const Sample *second_sample;
    int i;
    int p;
    int t, u;
    float previous = 0.375f;
    float value;

    if (debug_perf_meter_hidden[0])
        return;
    matrix_select_stack(1);
    matrix_load_extension_identity();
    render_color_scale_set_both(1.0f, 1.0f, 1.0f);
    m = &perf_meter_model;
    mm = m;
    STRIP_X(mm, -0.5f, -0.490625f);
    {
        ProfileModel *m2 = m;
        (void)m2->header[0];
    }
    {
        Sample *sp;
        i = 0;
        sp = perf_profile_samples;
        sample = sp;
        second_sample = sp;
        first_sample = sp;
    }
    {
        int zq1;
        zq1 += 1;
        zq1 -= 1;
        (void)((F12 *)zq1)->a;
        (void)((F12 *)zq1)->b;
        (void)((F12 *)zq1)->c;
        (void)((F12 *)zq1)->d;
        (void)((F12 *)zq1)->e;
        (void)((F12 *)zq1)->f;
        (void)((F12 *)zq1)->g;
        (void)((F12 *)zq1)->h;
        (void)((F12 *)zq1)->i;
        (void)((F12 *)zq1)->j;
    }
    p = (int)m;
    fend = (VertexFlags *)((int)m + 240);
    a = (ProfileVertex *)(s = p + 112);
    b = (ProfileVertex *)(p + 144);
    c = (ProfileVertex *)(p + 176);
    {
        int zq2;
        zq2 += 1;
        zq2 -= 1;
        (void)((F12 *)zq2)->a;
    }
    d = (ProfileVertex *)(p + 208);
    fe = fend;
    if (1) {
        int tmp = s;
        t = tmp;
        color = (Color4 *)(p + 68);
        first_color = &perf_meter_first_color;
        {
            int zq3;
            zq3 += 1;
            zq3 -= 1;
            (void)((F12 *)zq3)->a;
            (void)((F12 *)zq3)->b;
            (void)((F12 *)zq3)->c;
            (void)((F12 *)zq3)->d;
            (void)((F12 *)zq3)->e;
        }
        a2 = (ProfileVertex *)tmp;
        {
            int zq4;
            zq4 += 1;
            zq4 -= 1;
            (void)((F12 *)zq4)->a;
            (void)((F12 *)zq4)->b;
            (void)((F12 *)zq4)->c;
            (void)((F12 *)zq4)->d;
            (void)((F12 *)zq4)->e;
            (void)((F12 *)zq4)->f;
            (void)((F12 *)zq4)->g;
            (void)((F12 *)zq4)->h;
            (void)((F12 *)zq4)->i;
            (void)((F12 *)zq4)->j;
            (void)((F12 *)zq4)->k;
            (void)((F12 *)zq4)->l;
        }
        u = tmp;
        {
            int zq5;
            zq5 += 1;
            zq5 -= 1;
            (void)((F12 *)zq5)->a;
            (void)((F12 *)zq5)->b;
            (void)((F12 *)zq5)->c;
            (void)((F12 *)zq5)->d;
            (void)((F12 *)zq5)->e;
            (void)((F12 *)zq5)->f;
            (void)((F12 *)zq5)->g;
            (void)((F12 *)zq5)->h;
            (void)((F12 *)zq5)->i;
            (void)((F12 *)zq5)->j;
            (void)((F12 *)zq5)->k;
        }
        (void)((VertexFlags *)u)->flags;
    }
    for (; i < perf_profile_sample_count;
         i = i + 1, ++sample, second_sample = second_sample + 1, first_sample = first_sample + 1) {
        float first_y, second_y, first_top;
        (void)sample->first;
        (void)sample->mid;
        first_y = -((float)first_sample->first / 1000.0f / 16.67f * 0.75f) + 0.375f;
        if (first_y < -0.375f)
            first_y = -0.375f;
        a->y = b->y = first_y;
        c->y = d->y = previous;
        f = (VertexFlags *)t;
        do {
            f->flags |= 1;
        } while (++f < fe);
        first_top = first_y;
        {
            Color4 *dst = color;
            *dst = *first_color;
        }
        render_light_dispatch_projected(m);
        second_y = -((float)second_sample->mid / 1000.0f / 16.67f * 0.75f) + 0.375f;
        if (second_y < -0.375f)
            second_y = -0.375f;
        a2->y = b->y = second_y;
        c->y = d->y = first_top;
        previous = second_y;
        f = (VertexFlags *)u;
        do {
            f->flags |= 1;
        } while (++f < fe);
        *color = perf_meter_colors[sample->last];
        render_light_dispatch_projected(m);
        (void)sample->mid;
    }
    value = 0.375f - (float)perf_profile_frame_time[0] / 1000.0f / 16.67f * 0.75f;
    if (value < -0.375f)
        value = -0.375f;
    DRAW_STRIP1(m, value, previous, perf_meter_colors[1]);
    {
        int zq6;
        zq6 += 1;
        zq6 -= 1;
        (void)((F12 *)zq6)->a;
        (void)((F12 *)zq6)->b;
        (void)((F12 *)zq6)->c;
        (void)((F12 *)zq6)->d;
        (void)((F12 *)zq6)->e;
        (void)((F12 *)zq6)->f;
        (void)((F12 *)zq6)->g;
        (void)((F12 *)zq6)->h;
        (void)((F12 *)zq6)->i;
        (void)((F12 *)zq6)->j;
        (void)((F12 *)zq6)->k;
    }
    STRIP_X(m, -0.4875f, -0.478125f);
    {
        int zq7;
        zq7 += 1;
        zq7 -= 1;
        (void)((F12 *)zq7)->a;
        (void)((F12 *)zq7)->b;
    }
    {
        int zq8;
        zq8 += 1;
        zq8 -= 1;
        (void)((F12 *)zq8)->a;
        (void)((F12 *)zq8)->b;
        (void)((F12 *)zq8)->c;
        (void)((F12 *)zq8)->d;
        (void)((F12 *)zq8)->e;
        (void)((F12 *)zq8)->f;
        (void)((F12 *)zq8)->g;
        (void)((F12 *)zq8)->h;
        (void)((F12 *)zq8)->i;
        (void)((F12 *)zq8)->j;
        (void)((F12 *)zq8)->k;
        (void)((F12 *)zq8)->l;
    }
    value = 0.375f - (float)perf_profile_render_load[0] / 1000.0f / 16.67f * 0.75f;
    if (value < -0.375f)
        value = -0.375f;
    DRAW_STRIP(m, value, 0.375f, perf_meter_colors[4]);
    perf_profile_sample_count = 0;
    STRIP_X(m, -0.475f, -0.465625f);
    {
        int zq9;
        zq9 += 1;
        zq9 -= 1;
        (void)((F12 *)zq9)->a;
        (void)((F12 *)zq9)->b;
    }
    {
        int zq10;
        zq10 += 1;
        zq10 -= 1;
        (void)((F12 *)zq10)->a;
        (void)((F12 *)zq10)->b;
        (void)((F12 *)zq10)->c;
        (void)((F12 *)zq10)->d;
        (void)((F12 *)zq10)->e;
        (void)((F12 *)zq10)->f;
        (void)((F12 *)zq10)->g;
        (void)((F12 *)zq10)->h;
        (void)((F12 *)zq10)->i;
        (void)((F12 *)zq10)->j;
    }
    p = (int)m;
    fend = (VertexFlags *)((int)m + 240);
    {
        int fs3;
        ProfileVertex *yb3;
        int *qp;
        int *qend;
        {
            int zq11;
            zq11 += 1;
            zq11 -= 1;
            (void)((F12 *)zq11)->a;
            (void)((F12 *)zq11)->b;
            (void)((F12 *)zq11)->c;
            (void)((F12 *)zq11)->d;
            (void)((F12 *)zq11)->e;
            (void)((F12 *)zq11)->f;
        }
        value = 0.375f;
        previous = 0.375f;
        {
            int zq12;
            zq12 += 1;
            zq12 -= 1;
            (void)((F12 *)zq12)->a;
            (void)((F12 *)zq12)->b;
            (void)((F12 *)zq12)->c;
            (void)((F12 *)zq12)->d;
            (void)((F12 *)zq12)->e;
            (void)((F12 *)zq12)->f;
        }
        {
            int *b0 = perf_render_list_counts;
            qp = b0;
            qend = b0 + 5;
        }
        (void)((VertexFlags *)qend)->flags;
        yb3 = (ProfileVertex *)(fs3 = p + 112);
        (void)((VertexFlags *)fs3)->flags;
        do {
            value -= (float)*qp / 1572864.0f * 0.75f;
            if (value < -0.375f)
                value = -0.375f;
            yb3->y = ((ProfileVertex *)(p + 144))->y = value;
            ((ProfileVertex *)(p + 176))->y = ((ProfileVertex *)(p + 208))->y = previous;
            f = (VertexFlags *)fs3;
            do {
                f->flags |= 1;
            } while (++f < fend);
            *(Color4 *)(p + 68) = perf_meter_colors[2];
            render_light_dispatch_projected(m);
            previous = value;
            qp = qp + 1;
        } while (qp < qend);
    }
    {
        int zq13;
        zq13 += 1;
        zq13 -= 1;
        (void)((F12 *)zq13)->a;
        (void)((F12 *)zq13)->b;
        (void)((F12 *)zq13)->c;
        (void)((F12 *)zq13)->d;
        (void)((F12 *)zq13)->e;
        (void)((F12 *)zq13)->f;
        (void)((F12 *)zq13)->g;
        (void)((F12 *)zq13)->h;
        (void)((F12 *)zq13)->i;
        (void)((F12 *)zq13)->j;
    }
}
