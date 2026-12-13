/*
 * pc/sh4_fallbacks.c - portable C for the SH-4-only code the game calls
 * (TARGET_PC builds only; build.sh and the SHC matching build never see
 * this file, which is why it lives outside src/).
 *
 *   1. The XMTRX model declared in include/ps2_sh4_compat.h.
 *   2. Game math/matrix helpers that are retained "no-C-form" assembly in
 *      the Dreamcast build (FRCHG/FSCHG/FTRV/paired FMOV, GBR stores):
 *      the matrix stack, matrix products, LU decomposition, the vector3
 *      helpers and the palette shadow store.
 *   3. Shims for the SHC <umachine.h> intrinsics used by src/game.
 *
 * Each function names the original it replaces.
 */
#include "ps2_sh4_compat.h"

/* The C library functions used here, declared rather than included, so the
   file stays plain C that a struct-layout parser can read like a game unit
   (Dreamcast struct layout for matrix_stacks). */
extern double sqrt(double);
extern double fabs(double);
extern double sin(double);
extern double cos(double);
extern void *memcpy(void *, const void *, unsigned long);
extern void *memmove(void *, const void *, unsigned long);
extern char *strcpy(char *, const char *);
extern int strcmp(const char *, const char *);

/* ------------------------------------------------------------------ */
/* 1. XMTRX model                                                      */
/* ------------------------------------------------------------------ */

float ps2_xmtrx[16] = {
    1.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 1.0f, 0.0f, 0.0f,
    0.0f, 0.0f, 1.0f, 0.0f,
    0.0f, 0.0f, 0.0f, 1.0f
};

void ps2_sh4_ftrv_by(const float *m, float *fv)
{
    float in[4];
    int i;

    for (i = 0; i < 4; i++)
        in[i] = fv[i];
    for (i = 0; i < 4; i++)
        fv[i] = m[i] * in[0] + m[i + 4] * in[1] + m[i + 8] * in[2] + m[i + 12] * in[3];
}

void ps2_sh4_ftrv(float *fv)
{
    ps2_sh4_ftrv_by(ps2_xmtrx, fv);
}

float ps2_sh4_fipr(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

float ps2_sh4_fsqrt(float x)
{
    return (float)sqrt(x);
}

float ps2_sh4_fsrra(float x)
{
    return 1.0f / (float)sqrt(x);
}

void ps2_sh4_fsca(unsigned int angle, float *sine, float *cosine)
{
    double radians = (double)(angle & 0xFFFFu) * (6.283185307179586476925 / 65536.0);

    *sine = (float)sin(radians);
    *cosine = (float)cos(radians);
}

void ps2_sh4_frchg(float *fr)
{
    float swap;
    int i;

    for (i = 0; i < 16; i++) {
        swap = fr[i];
        fr[i] = ps2_xmtrx[i];
        ps2_xmtrx[i] = swap;
    }
}

void ps2_sh4_xmtrx_load(const float *m)
{
    memmove(ps2_xmtrx, m, sizeof(ps2_xmtrx));
}

void ps2_sh4_xmtrx_store(float *m)
{
    memmove(m, ps2_xmtrx, sizeof(ps2_xmtrx));
}

void ps2_sh4_xmtrx_transform_vectors(int first, const float *v_first,
                                     int second, const float *v_second)
{
    float a[4], b[4];

    memcpy(a, v_first, sizeof(a));
    memcpy(b, v_second, sizeof(b));
    ps2_sh4_ftrv(a);                /* both FTRVs see the old XMTRX */
    ps2_sh4_ftrv(b);
    memcpy(&ps2_xmtrx[4 * first], a, sizeof(a));
    memcpy(&ps2_xmtrx[4 * second], b, sizeof(b));
}

void ps2_sh4_xmtrx_compose_left(const float *m)
{
    float left[16];
    int k;

    memcpy(left, m, sizeof(left));  /* m may be the stack slot XMTRX came from */
    for (k = 0; k < 4; k++)
        ps2_sh4_ftrv_by(left, &ps2_xmtrx[4 * k]);
}

void ps2_sh4_xmtrx_compose_right(const float *m)
{
    float product[16];
    int k;

    memcpy(product, m, sizeof(product));
    for (k = 0; k < 4; k++)
        ps2_sh4_ftrv(&product[4 * k]);
    memcpy(ps2_xmtrx, product, sizeof(product));
}

/* ------------------------------------------------------------------ */
/* 2. Game helpers retained as no-C-form assembly                      */
/* ------------------------------------------------------------------ */

/* matrix_stacks (0x0C868774): [0] is the active stack, [1..3] the saved
   descriptors matrix_select_stack swaps in and out. The byte at
   0x0C868770 (symbols.txt name matrix_stacks_initialized) is the index of
   the active one. */
typedef struct {
    short depth, capacity;
    float *base, *next;
} Ps2MatrixStack;

extern Ps2MatrixStack matrix_stacks[4];
extern signed char matrix_stacks_initialized;

float *ps2_sh4_matrix_stack_cursor(void)
{
    return matrix_stacks[0].next;
}

/* 0c17aa40: store XMTRX (16 scalars) at out, or at the stack cursor. */
float *matrix_store_current(float *out)
{
    if (out == 0)
        out = matrix_stacks[0].next;
    ps2_sh4_xmtrx_store(out);
    return out;
}

/* 0c17b1a0 (src/game/render/matrix_look_at_basis.c): declared here for
   matrix_select_stack's tail jump. */
void matrix_load_scalar_bank(const void *source);

/* 0c17b560 (src/game/render/matrix_packed_current_product.c). */
void matrix_multiply_packed_into_current(const float *matrix);

/* 0c17b4b0: save XMTRX to the active stack, park its descriptor, make
   stack `index` active and reload its saved matrix. */
void matrix_select_stack(int index)
{
    matrix_store_current(0);
    matrix_stacks[matrix_stacks_initialized] = matrix_stacks[0];
    matrix_stacks_initialized = (signed char)index;
    matrix_stacks[0] = matrix_stacks[matrix_stacks_initialized];
    matrix_load_scalar_bank(matrix_stacks[0].next);
}

/* 0c17b500: XMTRX = XMTRX * m (each row of m transformed by XMTRX). */
void matrix_multiply_current(const float *m)
{
    ps2_sh4_xmtrx_compose_right(m);
}

/* 0c17b620: multiply XMTRX by the matrix last pushed on the stack. */
void matrix_multiply_by_previous_entry(void)
{
    matrix_multiply_packed_into_current(matrix_stacks[0].next - 16);
}

/* 0c17b860 / 0c17b8c0 share this: drop `count` levels (at least one,
   clamped at the bottom) and return whether that many were there. */
static float *matrix_stack_drop(int count, int *had)
{
    Ps2MatrixStack *stack = &matrix_stacks[0];
    int depth = stack->depth;
    int remaining;
    float *slot;

    if (count <= 0)
        count = 1;
    remaining = depth - count;
    if (depth < count)
        remaining = 0;
    *had = depth >= count;
    slot = stack->base + remaining * 16;
    stack->depth = (short)remaining;
    if (remaining < stack->capacity)
        stack->next = slot;
    return slot;
}

/* 0c17b860 */
int matrix_stack_pop_levels(int count)
{
    int had;

    matrix_stack_drop(count, &had);
    return had;
}

/* 0c17b8c0: pop and reload XMTRX from the new top slot. */
int matrix_pop_and_reload(int count)
{
    int had;

    ps2_sh4_xmtrx_load(matrix_stack_drop(count, &had));
    return had;
}

/* 0c188262 (asm): draw a mesh (r4) with the shared scratch block (r5) at
   alpha FR4; 0c188260 model_mesh_draw_opaque is `fldi1 fr4` falling into
   it. Declared here with its register arguments. */
void model_mesh_draw_alpha(void *mesh, void *scratch, float alpha);
extern unsigned char render_shared_scratch[];   /* 0x0C8A6C68 */

/* 0c17ebe0 / 0c17ec50: a mesh whose first word is 0 or 1 is drawn (opaque,
   or at alpha `alpha`), any other kind skipped; then the matrix the
   caller pushed is popped and XMTRX reloaded (matrix_pop_and_reload(1)),
   in every case. */
void model_mesh_draw_and_pop(void *mesh)
{
    int kind = *(int *)mesh;

    if (kind == 0 || kind == 1)
        model_mesh_draw_alpha(mesh, render_shared_scratch, 1.0f);
    matrix_pop_and_reload(1);
}

void model_mesh_draw_alpha_and_pop(void *mesh, float alpha)
{
    int kind = *(int *)mesh;

    if (kind == 0 || kind == 1)
        model_mesh_draw_alpha(mesh, render_shared_scratch, alpha);
    matrix_pop_and_reload(1);
}

/* 0c17b910: push XMTRX (the cursor always advances, even when full),
   then load the replacement when one is given. The original takes the
   paired-FMOV path for an 8-byte aligned replacement and FMOV.S
   otherwise; both load the same 16 floats. */
int matrix_push_and_load(const float *replacement)
{
    Ps2MatrixStack *stack = &matrix_stacks[0];
    int depth = stack->depth;
    int fits = stack->capacity > depth;

    ps2_sh4_xmtrx_store(stack->next);
    stack->next += 16;
    stack->depth = (short)(depth + 1);
    if (replacement)
        ps2_sh4_xmtrx_load(replacement);
    return fits;
}

/* 0c17b240: Crout LU decomposition with implicit (row-scaled) partial
   pivoting of a 4x4 matrix, in place (Numerical Recipes ludcmp order).
   m == 0 decomposes the current matrix: it is stored at the stack cursor
   and XMTRX is reloaded from the result. idx receives the row
   permutation. Returns the determinant's sign times the pivot product,
   or 0 for a singular matrix. */
float matrix_lu_decompose_pivoted(float *m, signed char *idx)
{
    float scale[4];
    float *orig = m;
    float d, big, t, pivot, factor;
    int i, j, k, imax, row;

    if (m == 0)
        m = matrix_store_current(0);
    d = 0.0f;
    for (i = 0; i < 4; i++) {
        idx[i] = (signed char)i;
        big = 0.0f;
        for (j = 0; j < 4; j++) {
            t = (float)fabs(m[i * 4 + j]);
            if (t > big)
                big = t;
        }
        if (big == 0.0f)
            return d;
        scale[i] = 1.0f / big;
    }
    d = 1.0f;
    for (j = 0; j < 4; j++) {
        big = -1.0f;
        imax = j;
        for (i = j; i < 4; i++) {
            row = idx[i];
            t = (float)fabs(m[row * 4 + j]) * scale[row];
            if (t > big) {
                imax = i;
                big = t;
            }
        }
        if (imax != j) {
            signed char swap = idx[imax];
            idx[imax] = idx[j];
            idx[j] = swap;
            d = -d;
        }
        row = idx[j];
        pivot = m[row * 4 + j];
        d *= pivot;
        if (pivot == 0.0f)
            return d;
        for (i = j + 1; i < 4; i++) {
            float *r = &m[idx[i] * 4];
            factor = r[j] / pivot;
            r[j] = factor;
            for (k = j + 1; k < 4; k++)
                r[k] -= factor * m[row * 4 + k];
        }
    }
    if (orig == 0)
        matrix_load_scalar_bank(m);
    return d;
}

/* 0c17c110: a += b. */
void vector3_add_in_place(float *a, const float *b)
{
    float x = a[0] + b[0], y = a[1] + b[1], z = a[2] + b[2];

    a[0] = x;
    a[1] = y;
    a[2] = z;
}

/* 0c17c130: out = a + b (all six inputs are read before the stores). */
void vector3_add(float *out, const float *a, const float *b)
{
    float x = a[0] + b[0], y = a[1] + b[1], z = a[2] + b[2];

    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* 0c17c2d0: a -= b. */
void vector3_subtract_in_place(float *a, const float *b)
{
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];

    a[0] = x;
    a[1] = y;
    a[2] = z;
}

/* 0c17c2f0: out = a - b. */
void vector3_subtract(float *out, const float *a, const float *b)
{
    float x = a[0] - b[0], y = a[1] - b[1], z = a[2] - b[2];

    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* 0c17c1c0: out = a x b (out may alias either input). */
void vector3_cross_product(const float *a, const float *b, float *out)
{
    float x = a[1] * b[2] - a[2] * b[1];
    float y = a[2] * b[0] - a[0] * b[2];
    float z = a[0] * b[1] - a[1] * b[0];

    out[0] = x;
    out[1] = y;
    out[2] = z;
}

/* render_view_state (0x0C8B85C0) is what the display init puts in GBR:
   +0 palette dirty byte, +1 palette mode, +0x80 the RAM palette shadow
   (0x0C8B8640, the block render_upload_pending_palette sends). */
extern unsigned char render_view_state[];

/* 0c17a7b0: copy `count` palette entries (at least one, as DT loops)
   into the shadow from entry `start`: 32-bit entries in mode 3, else
   16-bit entries in the low half of each 4-byte slot. The mode and dirty
   bytes are GBR-relative, the shadow an absolute address. */
void render_palette_store_entries(int start, const void *data, int count)
{
    unsigned char *gbr = (unsigned char *)_builtin_get_gbr();
    unsigned char *slot = render_view_state + 0x80 + start * 4;
    const unsigned char *src = (const unsigned char *)data;
    unsigned int n = (unsigned int)count;
    int size = (signed char)gbr[1] == 3 ? 4 : 2;

    do {
        memcpy(slot, src, size);
        src += size;
        slot += 4;
    } while (--n != 0);
    gbr[0] = 1;
}

/* Dreamcast cache maintenance and store-queue flushes have nothing to do
   on a PC: 0c02d0cc, 0c02d0e8, 0c02d104, 0c18820a. */
void cpu_cache_invalidate_range(void *address, int size)
{
    (void)address;
    (void)size;
}

void cpu_cache_purge_range(void *address, int size)
{
    (void)address;
    (void)size;
}

void cpu_icache_invalidate_all(void)
{
}

/* The SH-4 store-queue flush: the platform layer that links this file
   supplies it and takes the 32-byte line just written in the store-queue
   window (0xe0000000-0xe3ffffff); a no-op is enough without a TA model. */
void pc_kamui_sq_flush(const void *sq_address);

/* 0c18820a: `rts; pref @r4`. */
void render_store_queue_flush(void *address)
{
    pc_kamui_sq_flush(address);
}

/* ------------------------------------------------------------------ */
/* 3. SHC intrinsics                                                   */
/* ------------------------------------------------------------------ */

static int sh4_sr = 0x700000F0;     /* MD=1, RB=1, BL=1, IMASK=15 at reset */
static void *sh4_gbr;
static int sh4_fpscr = 0x00040001;  /* DN=1, RM=nearest (single precision) */

void _builtin_set_imask(int mask)
{
    sh4_sr = (sh4_sr & ~0xF0) | ((mask & 15) << 4);
}

int _builtin_get_imask(void)
{
    return (sh4_sr >> 4) & 15;
}

void _builtin_set_cr(int sr)
{
    sh4_sr = sr;
}

int _builtin_get_cr(void)
{
    return sh4_sr;
}

void _builtin_set_gbr(void *base)
{
    sh4_gbr = base;
}

void *_builtin_get_gbr(void)
{
    return sh4_gbr;
}

/* VBR: the game installs interrupt handlers at VBR + (event code >> 3) pointers
   (sys_interrupt_set_vbr_handler); a real table keeps those stores harmless and
   lets a PC vblank emulation find them. */
void *ps2_sh4_vbr_table[0x1000];

void *_builtin_get_vbr(void)
{
    return ps2_sh4_vbr_table;
}

void _builtin_set_fpscr(int fpscr)
{
    sh4_fpscr = fpscr;
}

int _builtin_get_fpscr(void)
{
    return sh4_fpscr;
}

/* TAS.B: T = (byte == 0), then set bit 7 of the byte. */
int _builtin_tas(char *address)
{
    int was_clear = *address == 0;

    *address = (char)(*address | 0x80);
    return was_clear;
}

void _builtin_trapa(int number)
{
    (void)number;
}

void _builtin_prefetch(void *address)
{
    if ((unsigned long)address - 0xe0000000UL < 0x04000000UL)
        pc_kamui_sq_flush(address);
}

float _builtin_fabsf(float x)
{
    return (float)fabs(x);
}

float _builtin_sqrtf(float x)
{
    return (float)sqrt(x);
}

char *_builtin_strcpy(char *dst, const char *src)
{
    return strcpy(dst, src);
}

int _builtin_strcmp(const char *left, const char *right)
{
    return strcmp(left, right);
}

void _builtin_st_ext(float (*m)[4])
{
    ps2_sh4_xmtrx_store(&m[0][0]);
}

void _builtin_ld_ext(float (*m)[4])
{
    ps2_sh4_xmtrx_load(&m[0][0]);
}
