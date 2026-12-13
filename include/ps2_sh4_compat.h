/*
 * ps2_sh4_compat.h - portable model of the SH-4 state the game's
 * inline-assembly and no-C-form helpers keep between calls.
 *
 * C89 / SHC 5.x safe: everything below is inside #ifdef TARGET_PC, so the
 * Dreamcast build (SHC, TARGET_PC undefined) sees an empty header. The
 * matching units include it only under #ifdef TARGET_PC as well.
 * Definitions live in pc/sh4_fallbacks.c, which only a TARGET_PC build
 * compiles (build.sh never sees it).
 *
 * XMTRX layout. The SH-4 back bank XF0..XF15 is the matrix FTRV uses:
 *
 *     | XF0 XF4 XF8  XF12 |
 *     | XF1 XF5 XF9  XF13 |     FTRV XMTRX,FVn:
 *     | XF2 XF6 XF10 XF14 |       out[i] = sum(j) XF[i + 4*j] * FVn[j]
 *     | XF3 XF7 XF11 XF15 |
 *
 * ps2_xmtrx[k] is XFk, so "vector k" (XF4k..XF4k+3, the pair XD4k/XD4k+2)
 * is column k of that matrix and row k of the float[4][4] the game loads
 * with FMOV.S @Rm+ (16 consecutive floats). A paired FMOV @Rm,DRn/XDn
 * moves FR(n) from the lower address and FR(n+1) from Rm+4 (memory order),
 * so paired and scalar transfers give the same ps2_xmtrx.
 *
 * FIPR, FTRV, FSRRA and FSCA are approximate on the SH-4; these versions
 * are IEEE single precision (FSCA via double sin/cos), within the
 * hardware's documented error.
 */
#ifndef PS2_SH4_COMPAT_H
#define PS2_SH4_COMPAT_H

#ifdef TARGET_PC

/* No #include here: this header stays free of system includes.
   pc/sh4_fallbacks.c brings <math.h>. */

/* XF0..XF15: the current matrix the FTRV-based helpers transform by. */
extern float ps2_xmtrx[16];

/* FTRV XMTRX,FVn: fv = XMTRX * fv (in place). */
void ps2_sh4_ftrv(float *fv);

/* FTRV with an arbitrary matrix in XMTRX layout: fv = m * fv (in place). */
void ps2_sh4_ftrv_by(const float *m, float *fv);

/* FIPR FVm,FVn: the 4-component inner product. */
float ps2_sh4_fipr(const float *a, const float *b);

/* FSQRT FRn: the correctly rounded square root. */
float ps2_sh4_fsqrt(float x);

/* FSRRA FRn: 1 / sqrt(x) (+inf for +0, as the hardware). */
float ps2_sh4_fsrra(float x);

/* FSCA FPUL,DRn: sine and cosine of a 16-bit binary angle
   (0x10000 = one turn; bits above 15 are ignored). */
void ps2_sh4_fsca(unsigned int angle, float *sine, float *cosine);

/* FRCHG: exchange the 16 front-bank registers in fr with XMTRX. */
void ps2_sh4_frchg(float *fr);

/* Whole-matrix and vector transfers (FMOV.S / paired FMOV). */
void ps2_sh4_xmtrx_load(const float *m);
void ps2_sh4_xmtrx_store(float *m);

/* vector k = XMTRX * v, for k = 0..3 at once with one source XMTRX:
   the FTRV-then-FMOV DRn,XDm sequences of the rotation helpers. */
void ps2_sh4_xmtrx_transform_vectors(int first, const float *v_first, int second,
                                     const float *v_second);

/* XMTRX vectors k = m * XMTRX vector k (FRCHG + four FTRV + FRCHG). */
void ps2_sh4_xmtrx_compose_left(const float *m);

/* XMTRX vectors k = XMTRX * m row k (four FTRV of m, then FRCHG). */
void ps2_sh4_xmtrx_compose_right(const float *m);

/* The current matrix stack's cursor (matrix_stacks.next): the slot a
   null matrix pointer selects in the load/store helpers. */
float *ps2_sh4_matrix_stack_cursor(void);

/* SHC intrinsics (<umachine.h>) used by src/game, as PC shims: CPU
   control registers are plain variables, cache/prefetch/trap are no-ops,
   st_ext/ld_ext move XMTRX. */
void _builtin_set_imask(int mask);
int _builtin_get_imask(void);
void _builtin_set_cr(int sr);
int _builtin_get_cr(void);
void _builtin_set_gbr(void *base);
void *_builtin_get_gbr(void);
void *_builtin_get_vbr(void);
void _builtin_set_fpscr(int fpscr);
int _builtin_get_fpscr(void);
int _builtin_tas(char *address);
void _builtin_trapa(int number);
void _builtin_prefetch(void *address);
float _builtin_fabsf(float x);
float _builtin_sqrtf(float x);
char *_builtin_strcpy(char *dst, const char *src);
int _builtin_strcmp(const char *left, const char *right);
void _builtin_st_ext(float (*m)[4]);
void _builtin_ld_ext(float (*m)[4]);

#endif /* TARGET_PC */

#endif /* PS2_SH4_COMPAT_H */
