/* @unit 0c181ba0-0c1828e0 @bss 0c86ce7c-0c86ce94 @fill 00 -align16 */
#include "ps2_math.h"
extern float line_render_subdivide_step;
extern float line_render_width;
extern unsigned int line_render_translucent_tsp[];
extern unsigned int line_render_opaque_header[];
extern unsigned int line_render_translucent_header[];
extern float line_render_matrix[];
extern float render_viewport_width;
#define render_viewport_width ((float *)&render_viewport_width) /* this unit's view */
extern float render_viewport_height;
#define render_viewport_height ((float *)&render_viewport_height) /* this unit's view */
extern unsigned int line_render_opaque_params[];
extern unsigned int render_clip_mode_bits;

typedef unsigned int u32;
typedef Vec3 ClipVertex;
typedef Vec4 HomogeneousPoint;
/* Same member list as matrix_screen_projection.c's MatrixSetup (one type for render_setup_first). */
typedef struct {
    unsigned int reserved[2];
    float (*matrix)[4][4];
} Transform;
extern Transform render_setup_first[1];
extern int render_setup_second[];
#define render_setup_second ((Transform *)render_setup_second) /* this unit's view */
extern u32 *render_list_counters;
extern ClipVertex line_render_clip_vertices[1];
extern float line_render_half_width;
extern float line_render_half_height;
extern float line_render_clip_left;
extern float line_render_clip_top;
extern float render_near_clip_z;
extern void matrix_push_and_load(void *);
extern void matrix_multiply_packed_into_current(void *);
extern void matrix_multiply_by_previous_entry(void);
extern void matrix_pop_and_reload(int);
extern void matrix_transform_point_homogeneous(const void *, void *);
extern void render_store_queue_flush(unsigned int);
extern float _builtin_sqrtf(float);
void render_set_line_subdivide_step(float f4);
void render_set_line_width(float f4);
void render_set_line_alpha_enable(int a4);
int render_draw_line_segment(const void *from, const void *to, unsigned int color, int flags);
int render_draw_polyline_groups(unsigned int *groups, int flags);
int render_clip_line_frustum(float *a, float *b);
unsigned int render_rasterize_screen_line(unsigned int dst, float *a, float *b,
                                          unsigned int *color);
unsigned int render_begin_line_pass(int a4);
void render_intersect_near_clip_plane(ClipVertex *a, ClipVertex *b, ClipVertex *out);
int render_compute_clip_outcode(const ClipVertex *v);
void render_intersect_x_clip_plane(ClipVertex *start, const ClipVertex *end, ClipVertex *out,
                                   float slope);
void render_intersect_y_clip_plane(ClipVertex *start, const ClipVertex *end, ClipVertex *out,
                                   float slope);
int render_clip_line_near_plane(float *a, float *b);
void render_set_line_blend_mode(unsigned int first, unsigned int second);
void render_submit_line_quad(unsigned int *dst, const ClipVertex *v, const unsigned int *color);
void render_emit_line_quad_capped(unsigned int *dst, float *a, float *b, unsigned int *color,
                                  float x, float y);
void render_emit_line_quad_end_cap(unsigned int *dst, float *a, float *b, unsigned int *color,
                                   float x, float y);
void render_emit_line_quad_middle(unsigned int *dst, float *a, float *b, unsigned int *color,
                                  float x, float y);
void render_emit_line_quad_start_cap(unsigned int *dst, float *a, float *b, unsigned int *color,
                                     float x, float y);
void render_emit_line_point_quad(unsigned int *dst, float *a, unsigned int *color, float x);

void render_draw_line_list0(const void *from, const void *to, unsigned int color)
{
    render_draw_line_segment(from, to, color, 0);
}

void render_draw_line_list0_second(const void *from, const void *to, unsigned int color)
{
    render_draw_line_segment(from, to, color, 2);
}

void render_draw_line_list1(const void *from, const void *to, unsigned int color)
{
    render_draw_line_segment(from, to, color, 1);
}

void render_draw_line_list1_second(const void *from, const void *to, unsigned int color)
{
    render_draw_line_segment(from, to, color, 3);
}

void render_draw_polyline(unsigned int *groups)
{
    render_draw_polyline_groups(groups, 0);
}

void render_draw_polyline_second(unsigned int *groups)
{
    render_draw_polyline_groups(groups, 2);
}

void render_draw_polyline_list1(unsigned int *groups)
{
    render_draw_polyline_groups(groups, 1);
}

void render_draw_polyline_list1_second(unsigned int *groups)
{
    render_draw_polyline_groups(groups, 3);
}

void render_set_line_subdivide_step(float f4)
{
    line_render_subdivide_step = f4;
}

void render_set_line_width(float f4)
{
    line_render_width = f4;
}

void render_set_line_blend_mode(unsigned int first, unsigned int second)
{
    unsigned int *modes;
    first &= 7;
    second &= 7;
    modes = line_render_translucent_tsp;
    *modes &= 0x1fffffff;
    *modes &= 0xe3ffffff;
    *modes |= first << 29;
    *modes |= second << 26;
}

void render_set_line_alpha_enable(int a4)
{
    if (a4 == 1) {
        line_render_opaque_header[0] &= 0xff3fffff;
        line_render_translucent_header[2] &= 0xff3fffff;
        return;
    } else {
        line_render_opaque_header[0] &= 0xff3fffff;
        line_render_translucent_header[2] &= 0xff3fffff;
        line_render_opaque_header[0] |= 0x800000;
        line_render_translucent_header[2] |= 0x800000;
    }
}

int render_draw_line_segment(const void *from, const void *to, unsigned int color, int flags)
{
    HomogeneousPoint a;
    HomogeneousPoint b;
    unsigned int dst;
    float inv;
    u32 *list;
    register u32 *link;
    unsigned int next;

    dst = render_begin_line_pass(flags);
    matrix_push_and_load(line_render_matrix);
    matrix_multiply_packed_into_current((float *)render_setup_first[0].matrix);
    if (flags & 2)
        matrix_multiply_packed_into_current((float *)render_setup_second[0].matrix);
    matrix_multiply_by_previous_entry();
    matrix_transform_point_homogeneous(from, (float *)&a);
    matrix_transform_point_homogeneous(to, (float *)&b);
    matrix_pop_and_reload(1);
    if (!render_clip_line_near_plane((float *)&a, (float *)&b))
        return 0;
    if (!render_clip_line_frustum((float *)&a, (float *)&b))
        return 0;
    inv = 1.0f / a.z;
    a.x = line_render_half_width + a.x * inv;
    a.y = line_render_half_height + a.y * inv;
    inv = 1.0f / b.z;
    b.x = line_render_half_width + b.x * inv;
    b.y = line_render_half_height + b.y * inv;
    next = render_rasterize_screen_line(dst, (float *)&a, (float *)&b, &color);
    list = render_list_counters;
    if (flags & 1)
        link = list + 2;
    else
        link = list;
    *link = (*link & 0xfc000000) | (next & 0x03ffffff);
    return 1;
}

int render_draw_polyline_groups(unsigned int *groups, int flags)
{
    HomogeneousPoint a;
    HomogeneousPoint b;
    u32 color;
    u32 dst = render_begin_line_pass(flags);
    u32 count;
    u32 i;
    u32 *list;
    u32 *link;
    float inv;
    matrix_push_and_load(line_render_matrix);
    matrix_multiply_packed_into_current((float *)render_setup_first[0].matrix);
    if (flags & 2)
        matrix_multiply_packed_into_current((float *)render_setup_second[0].matrix);
    matrix_multiply_by_previous_entry();
    while (*groups != 0) {
        count = *groups++;
        color = *groups++;
        i = 0;
        goto compare;
        do {
            matrix_transform_point_homogeneous((float *)groups, (float *)&a);
            matrix_transform_point_homogeneous((float *)(groups + 3), (float *)&b);
            if (render_clip_line_near_plane((float *)&a, (float *)&b) &&
                render_clip_line_frustum((float *)&a, (float *)&b)) {
                inv = 1.0f / a.z;
                a.x = line_render_half_width + a.x * inv;
                a.y = line_render_half_height + a.y * inv;
                inv = 1.0f / b.z;
                b.x = line_render_half_width + b.x * inv;
                b.y = line_render_half_height + b.y * inv;
                dst = render_rasterize_screen_line(dst, (float *)&a, (float *)&b, &color);
            }
            groups += 3;
            ++i;
        compare:;
        } while (i < count);
        groups += 3;
    }
    matrix_pop_and_reload(1);
    list = render_list_counters;
    if (flags & 1)
        link = list + 2;
    else
        link = list;
    *link = (*link & 0xfc000000) | (dst & 0x03ffffff);
    return 1;
}

unsigned int render_begin_line_pass(int flags)
{
    unsigned int *param;
    unsigned int dst;
    unsigned int *p;
    float half = 0.5f;

    line_render_half_width = render_viewport_width[0] * half;
    line_render_half_height = render_viewport_height[0] * half;
    line_render_clip_left = -1.0f - line_render_half_width;
    line_render_clip_top = -1.0f - line_render_half_height;
    line_render_matrix[0] = line_render_half_width;
    line_render_matrix[5] = -line_render_half_height;
    if (flags & 1) {
        param = line_render_translucent_header;
        flags = render_list_counters[2];
    } else {
        param = line_render_opaque_params;
        flags = render_list_counters[0];
    }
    *param &= 0xfffcffff;
    *param |= (render_clip_mode_bits << 16) | 0x8c0000;
    *(unsigned int *)0xff00003c = *(unsigned int *)0xff000038 = (unsigned int)flags >> 24;
    dst = ((unsigned int)flags & 0x03ffffff) | 0xe0000000;
    p = (unsigned int *)dst;
    do {
        *p = *param++;
        p++;
    } while ((unsigned int)p < dst + 32);
    render_store_queue_flush(dst);
    dst += 32;
    return dst;
}

void render_intersect_near_clip_plane(ClipVertex *a, ClipVertex *b, ClipVertex *out)
{
    float near = render_near_clip_z;
    float az = a->z;
    float t;
    t = (near - az) / (b->z - az);
    out->z = near;
    out->x = a->x + (b->x - a->x) * t;
    out->y = a->y + (b->y - a->y) * t;
}

int render_compute_clip_outcode(const ClipVertex *v)
{
    register float y, x, bottom, left;
    float right, z, top;
    register int mask = 0;
    y = v->y;
    z = v->z;
    right = line_render_half_width * z;
    x = v->x;
    bottom = line_render_half_height * z;
    left = line_render_clip_left * z;
    top = line_render_clip_top * z;
    if (x > right)
        mask = 2;
    else if (left > x)
        mask = 1;
    if (y > bottom)
        mask |= 8;
    else if (top > y)
        mask |= 4;
    return mask;
}

void render_intersect_x_clip_plane(ClipVertex *start, const ClipVertex *end, ClipVertex *out,
                                   float slope)
{
    ClipVertex vertex;
    register float x;
    register float y;
    float dx;
    register float z;
    float dy;
    float dz;
    x = start->x;
    y = start->y;
    z = start->z;
    dy = end->y;
    dx = end->x;
    dz = end->z;
    dz -= z;
    dx -= x;
    dy -= y;
    start = &vertex;
    if (dz == 0.0f) {
        start->z = z;
        start->x = slope * start->z;
        if (dx == 0.0f)
            start->y = out->y;
        else
            start->y = ((dy * (start->x - x)) / dx) + y;
    } else {
        start->z = dz;
        start->z = ((start->z * x) - (dx * z)) / ((slope * dz) - dx);
        start->x = slope * start->z;
        start->y = ((dy * (start->z - z)) / dz) + y;
    }
    out->x = start->x;
    out->y = start->y;
    out->z = start->z;
}

void render_intersect_y_clip_plane(ClipVertex *start, const ClipVertex *end, ClipVertex *out,
                                   float slope)
{
    ClipVertex vertex;
    register float x = start->x;
    float y = start->y;
    float dy;
    float z;
    float dx;
    float dz;

    z = start->z;
    dy = end->y - y;
    dx = end->x;
    dz = end->z;
    dz -= z;
    dx -= x;

    start = &vertex;
    if (dz == 0.0f) {
        start->z = z;
        start->y = slope * start->z;
        if (dy == 0.0f)
            start->x = out->x;
        else
            start->x = dx * (start->y - y) / dy + x;
    } else {
        start->z = dz;
        start->z = (start->z * y - z * dy) / (slope * dz - dy);
        start->y = slope * start->z;
        start->x = dx * (start->z - z) / dz + x;
    }
    out->x = start->x;
    out->y = start->y;
    out->z = start->z;
}

int render_clip_line_frustum(float *a, float *b)
{
    register int ca;
    register int cb;
    register int code;
    register float *out;
    for (;;) {
        ca = render_compute_clip_outcode((ClipVertex *)a);
        cb = render_compute_clip_outcode((ClipVertex *)b);
        if (ca & cb)
            return 0;
        if (!ca && !cb)
            break;
        code = cb;
        if (ca)
            code = ca;
        if (!ca)
            out = b;
        else
            out = a;
        if (code & 1)
            render_intersect_x_clip_plane((ClipVertex *)a, (ClipVertex *)b, (ClipVertex *)out,
                                          line_render_clip_left);
        else if (code & 2)
            render_intersect_x_clip_plane((ClipVertex *)a, (ClipVertex *)b, (ClipVertex *)out,
                                          line_render_half_width);
        else if (4 & code)
            render_intersect_y_clip_plane((ClipVertex *)a, (ClipVertex *)b, (ClipVertex *)out,
                                          line_render_clip_top);
        else if (code & 8)
            render_intersect_y_clip_plane((ClipVertex *)a, (ClipVertex *)b, (ClipVertex *)out,
                                          line_render_half_height);
        else if (code == ca)
            ;
    }
    return 1;
}

int render_clip_line_near_plane(float *a, float *b)
{
    float z = render_near_clip_z;
    if (z > a[2]) {
        if (z > ((ClipVertex *)b)->z)
            return 0;
        render_intersect_near_clip_plane((ClipVertex *)a, (ClipVertex *)b, (ClipVertex *)a);
    } else if (z > ((ClipVertex *)b)->z) {
        render_intersect_near_clip_plane((ClipVertex *)a, (ClipVertex *)b, (ClipVertex *)b);
    }
    return 1;
}

void render_submit_line_quad(unsigned int *dst, const ClipVertex *v, const unsigned int *color)
{
    const unsigned int *words = (const unsigned int *)v;
    unsigned int c = *color;
    int i;
    for (i = 0; i < 4; ++i) {
        if (i == 3)
            *dst++ = 0xf0000000;
        else
            *dst++ = 0xe0000000;
        *dst++ = *words++;
        *dst++ = *words++;
        *dst++ = *words++;
        *dst++ = c;
        *dst++ = 0;
        *dst++ = c;
        *dst = 0;
        render_store_queue_flush((unsigned int)dst);
        dst++;
    }
}

void render_emit_line_quad_capped(unsigned int *dst, float *a, float *b, unsigned int *color,
                                  float x, float y)
{
    unsigned int *packet_color = color;
    ClipVertex v[4];
    register ClipVertex *p = v;
    const ClipVertex *front = (const ClipVertex *)a;
    const ClipVertex *back = (const ClipVertex *)b;
    p->x = (front->x + y) + x;
    p->y = (front->y - x) + y;
    p->z = front->z;
    p++;
    p->x = (front->x - y) + x;
    p->y = (front->y + x) + y;
    p->z = front->z;
    p = v + 2;
    p->x = (back->x + y) - x;
    p->y = (back->y - x) - y;
    p->z = back->z;
    p = v + 3;
    p->x = (back->x - y) - x;
    p->y = (back->y + x) - y;
    p->z = back->z;
    render_submit_line_quad(dst, v, packet_color);
}

void render_emit_line_quad_end_cap(unsigned int *dst, float *a, float *b, unsigned int *color,
                                   float x, float y)
{
    unsigned int *packet_color = color;
    ClipVertex v[4];
    register ClipVertex *p = v;
    const ClipVertex *front = (const ClipVertex *)a;
    const ClipVertex *back = (const ClipVertex *)b;
    p->x = (front->x + y) + x;
    p->y = (front->y - x) + y;
    p->z = front->z;
    p++;
    p->x = (front->x - y) + x;
    p->y = (front->y + x) + y;
    p->z = front->z;
    p = v + 2;
    p->x = back->x + y;
    p->y = back->y - x;
    p->z = back->z;
    p = v + 3;
    p->x = back->x - y;
    p->y = back->y + x;
    p->z = back->z;
    render_submit_line_quad(dst, v, packet_color);
}

void render_emit_line_quad_middle(unsigned int *dst, float *a, float *b, unsigned int *color,
                                  float x, float y)
{
    unsigned int *packet_color = color;
    ClipVertex v[4];
    register ClipVertex *p = v;
    const ClipVertex *front = (const ClipVertex *)a;
    const ClipVertex *back = (const ClipVertex *)b;
    p->x = front->x + y;
    p->y = front->y - x;
    p->z = front->z;
    p++;
    p->x = front->x - y;
    p->y = front->y + x;
    p->z = front->z;
    p = v + 2;
    p->x = back->x + y;
    p->y = back->y - x;
    p->z = back->z;
    p = v + 3;
    p->x = back->x - y;
    p->y = back->y + x;
    p->z = back->z;
    render_submit_line_quad(dst, v, packet_color);
}

void render_emit_line_quad_start_cap(unsigned int *dst, float *a, float *b, unsigned int *color,
                                     float x, float y)
{
    unsigned int *packet_color = color;
    ClipVertex v[4];
    register ClipVertex *p = v;
    const ClipVertex *front = (const ClipVertex *)a;
    const ClipVertex *back = (const ClipVertex *)b;
    p->x = front->x + y;
    p->y = front->y - x;
    p->z = front->z;
    p++;
    p->x = front->x - y;
    p->y = front->y + x;
    p->z = front->z;
    p = v + 2;
    p->x = (back->x + y) - x;
    p->y = (back->y - x) - y;
    p->z = back->z;
    p = v + 3;
    p->x = (back->x - y) - x;
    p->y = (back->y + x) - y;
    p->z = back->z;
    render_submit_line_quad(dst, v, packet_color);
}

void render_emit_line_point_quad(unsigned int *dst, float *a, unsigned int *color, float x)
{
    unsigned int *packet_color = color;
    {
        ClipVertex v[4];
        ClipVertex *p = v;
        const ClipVertex *front = (const ClipVertex *)a;
        p->x = front->x - x;
        p->y = front->y - x;
        p->z = front->z;
        p++;
        p->x = front->x + x;
        p->y = front->y - x;
        p->z = front->z;
        p = v + 2;
        p->x = front->x - x;
        p->y = front->y + x;
        p->z = front->z;
        p = v + 3;
        p->x = front->x + x;
        p->y = front->y + x;
        p->z = front->z;
        render_submit_line_quad(dst, v, packet_color);
    }
}

unsigned int render_rasterize_screen_line(unsigned int dst, float *a, float *b, unsigned int *color)
{
    float one;
    float dx = ((ClipVertex *)a)->x - ((ClipVertex *)b)->x;
    float dy = ((ClipVertex *)a)->y - ((ClipVertex *)b)->y;
    float length = (dx * dx) + (dy * dy);
    float width = line_render_width * 0.5f;
    float factor;
    float nx;
    float nx0;
    float ny;
    int ix;
    int iy;
    int n;
    int i;
    if (length == 0.0f) {
        if (((ClipVertex *)a)->z > ((ClipVertex *)b)->z)
            goto second;
        render_emit_line_point_quad((unsigned int *)dst, a, color, width);
        goto zero_done;
    second:
        render_emit_line_point_quad((unsigned int *)dst, b, color, width);
    zero_done:
        dst += 128;
        return dst;
    } else {
        one = 1.0f;
        factor = (one / _builtin_sqrtf(length)) * width;
        nx0 = dx * factor;
        nx = nx0;
        ny = dy * factor;
    step_lbl:
        ix = (int)(dx * (one / line_render_subdivide_step));
        iy = (int)(dy * (one / line_render_subdivide_step));
        if (ix < 0)
            ix = -ix;
        if (iy < 0)
            iy = -iy;
        if (ix < iy)
            n = ix;
        else
            n = iy;
        ((ClipVertex *)a)->z = one / ((ClipVertex *)a)->z;
        ((ClipVertex *)b)->z = one / ((ClipVertex *)b)->z;
        if (n > 1) {
            static ClipVertex l_prev, l_curr;
            ClipVertex *delta, *d0, *d1;
            one /= (float)n;
            d0 = line_render_clip_vertices;
            d1 = d0;
            (delta = d1)->x = one * dx;
            delta->y = one * dy;
            delta->z = (((ClipVertex *)a)->z - ((ClipVertex *)b)->z) * one;
            l_prev.x = ((ClipVertex *)b)->x;
            l_curr.x = (l_prev.x) + delta->x;
            l_prev.y = ((ClipVertex *)b)->y;
            l_curr.y = (l_prev.y) + delta->y;
            l_prev.z = ((ClipVertex *)b)->z;
            l_curr.z = (l_prev.z) + delta->z;
            render_emit_line_quad_start_cap((unsigned int *)dst, (float *)&l_curr, (float *)&l_prev,
                                            color, nx, ny);
            dst += 128;
            for (i = 1; i < n - 1; ++i) {
                l_prev.x += delta->x;
                l_curr.x += delta->x;
                l_prev.y += delta->y;
                l_curr.y += delta->y;
                l_prev.z += delta->z;
                l_curr.z += delta->z;
                render_emit_line_quad_middle((unsigned int *)dst, (float *)&l_curr,
                                             (float *)&l_prev, color, nx, ny);
                dst += 128;
            }
            l_prev.x += delta->x;
            l_curr.x += delta->x;
            l_prev.y += delta->y;
            l_curr.y += delta->y;
            l_prev.z += delta->z;
            l_curr.z += delta->z;
            render_emit_line_quad_end_cap((unsigned int *)dst, (float *)&l_curr, (float *)&l_prev,
                                          color, nx, ny);
        } else {
            render_emit_line_quad_capped((unsigned int *)dst, a, b, color, nx, ny);
        }
        dst += 128;
    }
    return dst;
}
