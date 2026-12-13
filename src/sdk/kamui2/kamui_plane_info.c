/* @unit 0c2e1860-0c2e18e0 @fill 00 @poolalign 32 */
extern int kamui_is_native_buffer_desc(int);
typedef struct {
    int a, b, c, d, e, f, g, h, i, j, k, l;
} Plane;
int kamui_get_native_buffer_status(int state, int out)
{
    int result = 0xeeee;
    if (kamui_is_native_buffer_desc(state)) {
        Plane *p = (Plane *)(state + 24);
        if (out) {
            ((int *)out)[0] = p->a;
            ((int *)out)[1] = p->b;
            ((int *)out)[2] = p->f;
            ((int *)out)[3] = p->g;
            ((int *)out)[4] = p->k;
            ((int *)out)[5] = p->l;
            result = 0;
        }
    }
    return result;
}
