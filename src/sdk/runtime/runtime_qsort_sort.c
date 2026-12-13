/* @unit 0c187b60-0c187cac -macsave=1 */
typedef struct {
    char *base;
    unsigned int size;
    int (*compar)(void *, void *);
} QsortCtx;

void _qsort(unsigned int lo, unsigned int hi, QsortCtx *ctx);

void qsort(void *base, unsigned int nmemb, unsigned int size, int (*compar)(void *, void *))
{
    QsortCtx ctx;
    ctx.base = base;
    ctx.size = size;
    ctx.compar = compar;
    _qsort(1, nmemb, &ctx);
}

#define E(n) (ctx->base + ((n) - 1) * ctx->size)

void _qsort(unsigned int lo, unsigned int hi, QsortCtx *ctx)
{
    unsigned int i, j, m, k;
    char *p;
    char t;

    for (;;) {
        i = lo;
        j = hi;
        p = E(m = (hi - lo) / 2 + lo);
        while (i >= 1 && i <= j) {
            while (ctx->compar(E(i), p) < 0)
                i++;
            while (ctx->compar(p, E(j)) < 0)
                j--;
            if (i <= j) {
                for (k = 0; k < ctx->size; k++) {
                    t = (ctx->size, E(i)[k]);
                    *(char *)((i - 1) * ctx->size + (unsigned int)ctx->base + k) = *(char *)((unsigned int)ctx->base + (j - 1) * ctx->size + k);
                    *(char *)((unsigned int)ctx->base + (j - 1) * ctx->size + k) = t;
                }
                if (i == m)
                    p = E(j);
                else if (j == m)
                    p = E(i);
                if (0U) p[1] = 0;
                i++;
                j = j - 1;
            }
        }
        if (0U) j = m;
        if (j - lo < hi - i) {
            if (lo < j)
                _qsort(lo, j, ctx);
            if (i >= hi)
                return;
            lo = i;
        } else {
            if (i < hi)
                _qsort(i, hi, ctx);
            if (lo >= j)
                return;
            hi = j;
        }
    }
}
