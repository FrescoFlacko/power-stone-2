/* @unit 0c05821c-0c05846c @fill 00 */
#include "ps2_math.h"

typedef Vec3 Vector;
typedef struct {
    float m[16];
} Matrix;

extern float math_signed_sqrt(float);
extern void matrix_transform_point_xyz(Vector *, Vector *);
extern void matrix_transform_direction(Vector *, Vector *);
extern void matrix_pop_and_reload(int);
extern void matrix_push_and_load(void *);
extern void matrix_store_translation(Vector *);

float matrix_column_length(Matrix *mat, int col);
int angle16_shortest_delta(int a, int b);

float vec2_cosine_similarity(register float x1, register float y1, float x2, float y2)
{
    float len = math_signed_sqrt(x1 * x1 + y1 * y1) * math_signed_sqrt(x2 * x2 + y2 * y2);
    if (len == 0.0f) {
        len = 1.0e-7f;
    }
    return (x1 * x2 + y1 * y2) / len;
}

void vec3_cross_product(Vector *out, Vector *a, Vector *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void vec3_transform_point_with_matrix(Vector *v, void *m)
{
    Vector temporary;
    matrix_push_and_load(m);
    temporary = *v;
    matrix_transform_direction(&temporary, v);
    matrix_pop_and_reload(1);
}

void vec3_transform_vector_with_matrix(Vector *v, void *m)
{
    Vector temporary;
    matrix_push_and_load(m);
    temporary = *v;
    matrix_transform_point_xyz(&temporary, v);
    matrix_pop_and_reload(1);
}

void matrix_extract_translation_vec3(void *m, Vector *v)
{
    matrix_push_and_load(m);
    matrix_store_translation(v);
    matrix_pop_and_reload(1);
}

float matrix_column_length(Matrix *mat, int col)
{
    int idx = col * 4;
    float r = math_signed_sqrt(mat->m[idx] * mat->m[idx] + mat->m[idx + 1] * mat->m[idx + 1] +
                               mat->m[idx + 2] * mat->m[idx + 2]);
    return r;
}

float matrix_column_x_length(Matrix *mat)
{
    float r = matrix_column_length(mat, 0);
    return r;
}

float matrix_column_y_length(Matrix *mat)
{
    float r = matrix_column_length(mat, 1);
    return r;
}

float matrix_column_z_length(Matrix *mat)
{
    float r = matrix_column_length(mat, 2);
    return r;
}

void matrix_extract_scale_vec3(Matrix *mat, float *out)
{
    *out = matrix_column_length(mat, 0);
    out++;
    *out = matrix_column_length(mat, 1);
    out++;
    *out = matrix_column_length(mat, 2);
}

void vec3_int_add(unsigned int *out, unsigned int *a, unsigned int *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}

void vec3_int_sub(unsigned int *out, unsigned int *a, unsigned int *b)
{
    out[0] = a[0] - b[0];
    out[1] = a[1] - b[1];
    out[2] = a[2] - b[2];
}

int angle16_shortest_delta(int a, int b)
{
    int d = (unsigned short)a - (unsigned short)b;
    if (d >= 0) {
        if (d & 0x8000)
            d -= 0x10000;
    } else {
        if (!(d & 0x8000))
            d += 0x10000;
    }
    return d;
}

void vec3_angle16_shortest_delta(int *out, int *a, int *b)
{
    out[0] = angle16_shortest_delta(a[0], b[0]);
    out[1] = angle16_shortest_delta(a[1], b[1]);
    out[2] = angle16_shortest_delta(a[2], b[2]);
}
