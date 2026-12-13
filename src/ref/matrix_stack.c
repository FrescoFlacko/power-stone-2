extern void _builtin_st_ext(float (*)[4]);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_prefetch(void *);

extern struct MatrixStack {
    short depth, capacity;
    float *base, *next;
} matrix_stacks;

/* manual: save XMTRX on the matrix stack, optionally installing a replacement.
   The original stores and loads with paired FMOV (FMOV.S for a replacement that is not 8-byte aligned);
   a pair moves FR(n) at the lower address, so both are plain 16-float copies. */
int matrix_push_and_load(float *replacement)
{
    float *next = matrix_stacks.next;
    int depth = matrix_stacks.depth;
    int capacity = matrix_stacks.capacity;
    _builtin_st_ext((float (*)[4])next);
    matrix_stacks.next = next + 16;
    matrix_stacks.depth = depth + 1;
    if (replacement) {
        _builtin_prefetch(replacement);
        _builtin_ld_ext((float (*)[4])replacement);
    }
    return capacity > depth;
}

/* manual: pop at least one matrix, clamp underflow, and restore XMTRX. */
int matrix_pop_and_reload(int count)
{
    float *source;
    int depth, capacity, remaining;
    if (count <= 0) count = 1;
    depth = matrix_stacks.depth;
    capacity = matrix_stacks.capacity;
    remaining = depth - count;
    if (depth < count) remaining = 0;
    source = matrix_stacks.base + remaining * 16;
    matrix_stacks.depth = remaining;
    if (remaining < capacity) matrix_stacks.next = source;
    _builtin_ld_ext((float (*)[4])source);
    return depth >= count;
}
