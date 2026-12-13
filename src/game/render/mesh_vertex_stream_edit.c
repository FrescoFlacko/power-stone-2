/* @unit 0c03783c-0c0379f4 @fill 00 */
#include "ps2_math.h"

typedef struct {
    int header[6];
    int records[1];
} MeshStream;

extern int *mesh_stream_read_cursor;
extern int *mesh_stream_read_bookmark;
extern int *mesh_stream_write_cursor;
extern int *mesh_stream_write_bookmark;
extern int mesh_stream_record_active;
extern int mesh_stream_record_count;
extern int mesh_stream_record_limit;

int mesh_stream_begin_edit(MeshStream *source, MeshStream *dest)
{
    mesh_stream_read_cursor = source->records;
    mesh_stream_write_cursor = dest->records;
    mesh_stream_read_bookmark = mesh_stream_read_cursor;
    mesh_stream_write_bookmark = mesh_stream_write_cursor;
    mesh_stream_record_active = 0;
    return 0;
}

int mesh_stream_next_record(void)
{
    register int **src = &mesh_stream_read_cursor;
    register int **dest_bookmark = &mesh_stream_write_bookmark;
    register int **source_bookmark = &mesh_stream_read_bookmark;
    int *active = &mesh_stream_record_active;
    register int **dst = &mesh_stream_write_cursor;
    int one = 1;
    int *limit = &mesh_stream_record_limit;
    register int *count = &mesh_stream_record_count;

    *src = *source_bookmark;
    *dst = *dest_bookmark;
    while (1) {
        {
            int *record_active = active;

            if (*record_active == 0) {
                if (**src == 0)
                    return -1;
                if (**src < 0) {
                    *src += 20;
                    *dst += 20;
                }
                if (*(*src)++ & 16) {
                    *limit = **src;
                    *src += 1;
                } else {
                    *limit = **src * 3;
                    *src += 1;
                }
                *dst += 2;
                *record_active = one;
                *count = 0;
            }
        }
        if (**src & one) {
            *source_bookmark = *src;
            *dest_bookmark = *dst;
            *source_bookmark += 8;
            *dest_bookmark = *dest_bookmark + 8;
            (*count)++;
            if (*count < *limit)
                return 0;
            *active = 0;
            return 0;
        } else {
            *src += 2;
            *dst += 2;
            *source_bookmark = *src;
            *dest_bookmark = *dst;
            (*count)++;
            if (*count >= *limit)
                *active = 0;
        }
    }
}

int mesh_stream_read_first_vector(Vec3 *out)
{
    *out = *(Vec3 *)mesh_stream_read_cursor;
    return 0;
}

int mesh_stream_read_second_vector(Vec3 *out)
{
    *out = *(Vec3 *)(mesh_stream_read_cursor + 3);
    return 0;
}

int mesh_stream_read_uv_pair(float *u, float *v)
{
    *u = *(float *)(mesh_stream_read_cursor + 6);
    *v = *(float *)(mesh_stream_read_cursor + 7);
    return 0;
}

int mesh_stream_write_first_vector(Vec3 *in)
{
    *(Vec3 *)mesh_stream_write_cursor = *in;
    *mesh_stream_write_cursor |= 1;
    return 0;
}

int mesh_stream_write_second_vector(Vec3 *in)
{
    *(Vec3 *)(mesh_stream_write_cursor + 3) = *in;
    return 0;
}

int mesh_stream_write_uv_pair(float *u, float *v)
{
    *(float *)(mesh_stream_write_cursor + 6) = *u;
    *(float *)(mesh_stream_write_cursor + 7) = *v;
    mesh_stream_write_cursor[7] |= 1;
    return 0;
}
