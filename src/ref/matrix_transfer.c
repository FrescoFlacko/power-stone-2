extern void _builtin_st_ext(float (*)[4]);
extern void _builtin_ld_ext(float (*)[4]);
extern struct MatrixStack {
    short depth, capacity;
    float *base, *next;
} matrix_stacks;

/* manual: load the packed matrix at the supplied pointer or the current stack cursor. */
extern void matrix_load_packed_bank(float *source);

/* manual: replace the whole extension matrix with the identity. */
extern void matrix_load_extension_identity(void);

/* manual: store XMTRX in scalar order without changing the extension registers. */
int matrix_store_current(float *destination)
{
    float matrix[4][4];
    int i;
    if (!destination) destination = matrix_stacks.next;
    _builtin_st_ext(matrix);
    for (i = 15; i >= 0; --i) destination[i] = ((float *)matrix)[i];
    return (int)destination;
}
