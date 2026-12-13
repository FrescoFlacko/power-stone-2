/* @unit 0c17ab60-0c17ac40 @fill 00 -align16 */
typedef float Matrix[4][4];
typedef struct {
    float r[4][4];
} M;
typedef struct {
    float row0[4], row1[4], row2[4], row3[4];
} M4;
extern Matrix *matrix_store_current(Matrix *);
extern void matrix_load_scalar_bank(Matrix *);
extern void matrix_load_packed_bank(Matrix *);
extern void matrix_copy_or_load(Matrix *, Matrix *);
extern void vector3_cross_product(float *, float *, float *);
extern struct {
    short depth, capacity;
    Matrix *base, *next;
} matrix_stacks[];

void matrix_set_upper3x3_cofactors(Matrix *matrix)
{
    M4 temp;
    void *original;
    M *source = (M *)matrix;
    if ((original = (void *)source) == 0) {
        source = (M *)matrix_store_current(0);
        matrix_store_current((Matrix *)&temp);
    } else {
        matrix_copy_or_load((Matrix *)&temp, (Matrix *)source);
    }
    vector3_cross_product(&source->r[1][0], &source->r[2][0], &temp.row0[0]);
    vector3_cross_product(&source->r[2][0], &source->r[0][0], &temp.row1[0]);
    vector3_cross_product(&source->r[0][0], &source->r[1][0], &temp.row2[0]);
    if (original == 0)
        matrix_load_scalar_bank((Matrix *)&temp);
    else
        matrix_copy_or_load((Matrix *)source, (Matrix *)&temp);
}

void matrix_stack_peek_or_load(Matrix *out)
{
    Matrix *source = matrix_stacks[0].next - 1;
    if (out == 0)
        matrix_load_packed_bank(source);
    else
        matrix_copy_or_load(out, source);
}
