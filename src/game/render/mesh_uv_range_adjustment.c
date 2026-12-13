/* @unit 0c0cff96-0c0d00e4 @fill 00 -extra=a=400 */
typedef struct {
    float min[2], max[2], offset[2];
} TextureRange;

extern int mesh_stream_begin_edit(void *, void *);
extern int mesh_stream_next_record(void);
extern void mesh_stream_read_uv_pair(float *, float *), mesh_stream_write_uv_pair(float *, float *);
typedef void (*PointReader)(float *, float *);

void mesh_shift_uv_with_wrap(void *mesh, TextureRange *range)
{
    float point[2];
    float delta[2];
    float *step;
    float *delta_base;
    char *coordinates;
    int i;
    int wrap;

    wrap = 1;
    *(delta_base = delta) = range->max[0] - range->min[0];
    delta[1] = range->max[1] - range->min[1];
    mesh_stream_begin_edit(mesh, mesh);
    while (!mesh_stream_next_record()) {
        mesh_stream_read_uv_pair(&point[0], &point[1]);
        for (i = 0, step = range->offset; step < range->offset + 2; i += sizeof(float), step++) {
            if (*step != 0.0f) {
                float value;
                float *coordinate = (float *)(i + (char *)point);
                *coordinate += *(float *)((char *)range->offset + i);
                value = *coordinate;
                if (!(*(float *)((char *)range->min + i) > value) &&
                    !(value > *(float *)((char *)range->max + i)))
                    wrap = 0;
            }
        }
        mesh_stream_write_uv_pair(&point[0], &point[1]);
    }

    if (wrap) {
        float *shift = delta_base;
        for (step = range->offset; step < range->offset + 2;) {
            if (!(*step < 0.0f))
                *shift = -*shift;
            shift = shift + 1;
            step += 1;
        }
        mesh_stream_begin_edit(mesh, mesh);
        coordinates = (char *)point;
        while (!mesh_stream_next_record()) {
            mesh_stream_read_uv_pair(&point[0], &point[1]);
            for (i = 0, step = range->offset; step < range->offset + 2;
                 i = i + sizeof(float), step++) {
                if (*step != 0.0f)
                    *(float *)&coordinates[i] += *(float *)((char *)delta + i);
            }
            mesh_stream_write_uv_pair(&point[0], &point[1]);
        }
    }
    /* This non-emitting reference preserves the iterator reader allocation. */
    if (0U)
        *(PointReader *)(void *)&delta_base = mesh_stream_read_uv_pair;
}
