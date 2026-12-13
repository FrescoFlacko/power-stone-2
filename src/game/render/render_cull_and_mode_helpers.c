/* @unit 0c17e820-0c17eac0 @fill 00:0009 -align16 */
#include "ps2_math.h"
typedef struct {
    int header[2];
    Vec3 position;
    float radius;
} CullObject;

typedef struct {
    unsigned int key;
    unsigned int value;
    int pad[17];
    int extra;
} RenderNode;

extern void (*render_mode_callback)(void);
extern void render_mode1_entry(void);
extern void render_mode2_entry(void);
extern unsigned int *render_list_counters;
extern int render_list_counter_snapshot[4];
extern float render_setup_scale;
extern unsigned char matrix_saved_context[];
extern float render_shared_scratch[];
extern float render_viewport_width;
extern float render_viewport_height;
extern float render_viewport_origin_x;
extern float render_viewport_origin_y;
extern float render_clip_scale_x;
extern int matrix_push_and_load(int);
extern int matrix_pop_and_reload(int);
extern void matrix_compose_packed_columns(void *);
extern void matrix_transform_point_xyz(const Vec3 *src, Vec3 *dst);

void render_viewport_pool_noop(void)
{
}

void render_select_mode_callback(int mode)
{
    if (mode == 0)
        render_mode_callback = 0;
    else if (mode == 1)
        render_mode_callback = render_mode1_entry;
    else if (mode == 2)
        render_mode_callback = render_mode2_entry;
}

void render_stats_capture_baseline(void)
{
    render_list_counter_snapshot[0] = render_list_counters[0];
    render_list_counter_snapshot[1] = render_list_counters[1];
    render_list_counter_snapshot[2] = render_list_counters[2];
    render_list_counter_snapshot[3] = render_list_counters[3];
}

void render_stats_read_deltas(int *a, int *b, int *c, int *d)
{
    *a = render_list_counters[0] - render_list_counter_snapshot[0];
    *b = render_list_counters[1] - render_list_counter_snapshot[1];
    *c = render_list_counters[2] - render_list_counter_snapshot[2];
    *d = render_list_counters[3] - render_list_counter_snapshot[3];
}

int render_sphere_visible_sheared(CullObject *obj)
{
    Vec3 v;
    float r = *(float *)((char *)obj + 20) * render_setup_scale;
    float ky, kz;

    matrix_push_and_load(0);
    matrix_compose_packed_columns(matrix_saved_context);
    matrix_transform_point_xyz(&obj->position, &v);
    matrix_pop_and_reload(1);
    if (render_shared_scratch[9] > v.x + r)
        return 0;
    v.y -= render_viewport_origin_x * v.x;
    ky = render_clip_scale_x * r;
    if (!(v.y > -ky))
        return 0;
    v.z -= render_viewport_origin_y * v.x;
    kz = render_clip_scale_x * r;
    if (!(v.z > -kz))
        return 0;
    if (!(render_viewport_width * v.x + ky > v.y))
        return 0;
    if (!(render_viewport_height * v.x + kz > v.z))
        return 0;
    return 1;
}

int render_sphere_visible_depth_range(CullObject *obj)
{
    Vec3 v;
    float r = *(float *)((char *)obj + 20) * render_setup_scale;
    float ky, kz;

    matrix_push_and_load(0);
    matrix_compose_packed_columns(matrix_saved_context);
    matrix_transform_point_xyz(&obj->position, &v);
    matrix_pop_and_reload(1);
    if (render_shared_scratch[9] > v.x + r)
        return 0;
    if (v.x - r > render_shared_scratch[10])
        return 0;
    kz = ky = render_clip_scale_x * r;
    if (!(-ky < v.y))
        return 0;
    if (!(-kz < v.z))
        return 0;
    if (!(render_viewport_width * v.x + ky > v.y))
        return 0;
    if (!(render_viewport_height * v.x + kz > v.z))
        return 0;
    return 1;
}

unsigned int render_record_last_node_value(unsigned int *p)
{
    RenderNode *prev;
    unsigned int key;

    if ((int)p[0] < 0 || p[6] == 0)
        return 0;

    p += 6;
    for (;;) {
        prev = (RenderNode *)p;
        p += 20;
        p = (unsigned int *)((char *)p + prev->extra);
        key = *p;
        if (key == 0)
            break;
    }
    return p[1];
}
