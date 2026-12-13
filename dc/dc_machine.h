/*
 * dc/dc_machine.h - the Hitachi SHC machine intrinsics (<umachine.h>, <machine.h>) for sh-elf-gcc.
 *
 * Force-included (-include dc/dc_machine.h) into every unit of the modern Dreamcast build
 * (make -f dc/Makefile; docs/dc-gcc-port.md). src/ is never edited: SHC knows the _builtin_*
 * names natively, gcc gets them from here. Units that declare one of these names themselves
 * get that declaration cut from their build/dc/src scratch copy by tools/dc_gcc_prepare.py
 * when it conflicts with the definition below (the mechanism tools/pc_prepare_sources.py uses for
 * include/ps2_protos.h in the TARGET_PC view).
 *
 * Two kinds of definitions:
 *   - control registers, traps, cache and scalar FPU instructions: static inline SH-4 asm,
 *     instruction for instruction what SHC emits for the builtin;
 *   - FIPR: inline asm too, with the vector elements in SHC's order (bit-exact sums);
 *   - FTRV and the XMTRX load/store (ld_ext/st_ext): SH4ZAM, out of line in
 *     dc/dc_sh4zam_glue.c (built with C11; SH4ZAM's headers are not C89-clean).
 *
 * The game keeps state in XMTRX (the back FPU bank) across calls between its retained asm
 * renderer and C. gcc never allocates XF0-XF15, so the real XMTRX is the matrix every
 * piece of code sees, exactly as in the retail build.
 *
 * C89-compatible: included before every unit, all of which are compiled -std=gnu89.
 */
#ifndef DC_MACHINE_H
#define DC_MACHINE_H

#if !defined(TARGET_DC_GCC)
#error "dc/dc_machine.h is the sh-elf-gcc port header; build with make -f dc/Makefile"
#endif

#define DC_INLINE static __inline__ __attribute__((always_inline, unused))

/* ---- status register: interrupt mask, CPU control ---- */

DC_INLINE int _builtin_get_cr(void)
{
    int sr;
    __asm__ __volatile__("stc sr,%0" : "=r"(sr));
    return sr;
}

DC_INLINE void _builtin_set_cr(int sr)
{
    __asm__ __volatile__("ldc %0,sr" : : "r"(sr) : "memory", "t");
}

DC_INLINE int _builtin_get_imask(void)
{
    return (_builtin_get_cr() >> 4) & 15;
}

DC_INLINE void _builtin_set_imask(int mask)
{
    _builtin_set_cr((_builtin_get_cr() & ~0xf0) | ((mask & 15) << 4));
}

/* ---- base registers ---- */

DC_INLINE void *_builtin_get_vbr(void)
{
    void *vbr;
    __asm__ __volatile__("stc vbr,%0" : "=r"(vbr));
    return vbr;
}

DC_INLINE void _builtin_set_vbr(void *base)
{
    __asm__ __volatile__("ldc %0,vbr" : : "r"(base) : "memory");
}

DC_INLINE void *_builtin_get_gbr(void)
{
    void *gbr;
    __asm__ __volatile__("stc gbr,%0" : "=r"(gbr));
    return gbr;
}

DC_INLINE void _builtin_set_gbr(void *base)
{
    __asm__ __volatile__("ldc %0,gbr" : : "r"(base) : "memory");
}

/* ---- FPU status/control ---- */

DC_INLINE int _builtin_get_fpscr(void)
{
    int fpscr;
    __asm__ __volatile__("sts fpscr,%0" : "=r"(fpscr));
    return fpscr;
}

DC_INLINE void _builtin_set_fpscr(int fpscr)
{
    __asm__ __volatile__("lds %0,fpscr" : : "r"(fpscr) : "memory");
}

/* ---- atomics, traps, cache, power ---- */

/* TAS.B @Rn: T = (*addr == 0), then *addr |= 0x80; SHC returns T. */
DC_INLINE int _builtin_tas(char *address)
{
    int t;
    __asm__ __volatile__("tas.b @%1\n\tmovt %0" : "=r"(t) : "r"(address) : "memory", "t");
    return t;
}

/* TRAPA #imm: SHC requires a constant; every call site in the game passes a literal. */
#define _builtin_trapa(number) __asm__ __volatile__("trapa %0" : : "i"(number) : "memory")

DC_INLINE void _builtin_prefetch(void *address)
{
    __asm__ __volatile__("pref @%0" : : "r"(address) : "memory");
}

DC_INLINE void _builtin_sleep(void)
{
    __asm__ __volatile__("sleep" : : : "memory");
}

DC_INLINE void _builtin_nop(void)
{
    __asm__ __volatile__("nop");
}

/* ---- scalar FPU: the exact instructions (no SH4ZAM approximations: results stay bit-identical) ---- */

DC_INLINE float _builtin_fabsf(float x)
{
    return __builtin_fabsf(x);              /* FABS */
}

DC_INLINE float _builtin_sqrtf(float x)
{
    float r;
    __asm__("fsqrt %0" : "=f"(r) : "0"(x));    /* FSQRT, correctly rounded */
    return r;
}

DC_INLINE float _builtin_fsrra(float x)
{
    float r;
    __asm__("fsrra %0" : "=f"(r) : "0"(x));    /* FSRRA, 1/sqrt approximation */
    return r;
}

/* ---- MAC unit (SHC's <umachine.h> sum-of-products helpers) ---- */

DC_INLINE int _builtin_macl(int *ptr1, int *ptr2, unsigned int count)
{
    int r = 0;
    while (count--)
        r += *ptr1++ * *ptr2++;
    return r;
}

DC_INLINE int _builtin_macw(short *ptr1, short *ptr2, unsigned int count)
{
    int r = 0;
    while (count--)
        r += *ptr1++ * *ptr2++;
    return r;
}

/* ---- string builtins: SHC inlines them, gcc's __builtin_ forms fold or call the game's own
   strcpy/strcmp (src/sdk/runtime). ---- */

DC_INLINE char *_builtin_strcpy(char *dst, const char *src)
{
    return __builtin_strcpy(dst, src);
}

DC_INLINE int _builtin_strcmp(const char *left, const char *right)
{
    return __builtin_strcmp(left, right);
}

/* ---- vector/matrix unit: SH4ZAM (dc/dc_sh4zam_glue.c) ---- */

/* FTRV XMTRX,FVn: out = XMTRX * in (shz_xmtrx_transform_vec4). */
void dc_shz_ftrv(const float *in, float *out);
/* XMTRX <- 16 floats / 16 floats <- XMTRX (shz_xmtrx_load/store_unaligned_4x4). */
void dc_shz_ld_ext(const float *matrix);
void dc_shz_st_ext(float *matrix);

/* FIPR FV4,FV8 with the vectors in element order, as SHC loads them (SH4ZAM's shz_dot8f either
   computes in C or permutes the elements, which can change the last bit of the hardware sum). */
DC_INLINE float _builtin_fipr(float *vec1, float *vec2)
{
    register float a0 __asm__("fr4") = vec1[0];
    register float a1 __asm__("fr5") = vec1[1];
    register float a2 __asm__("fr6") = vec1[2];
    register float a3 __asm__("fr7") = vec1[3];
    register float b0 __asm__("fr8") = vec2[0];
    register float b1 __asm__("fr9") = vec2[1];
    register float b2 __asm__("fr10") = vec2[2];
    register float b3 __asm__("fr11") = vec2[3];
    __asm__("fipr fv4,fv8" : "+f"(b3) : "f"(a0), "f"(a1), "f"(a2), "f"(a3), "f"(b0), "f"(b1), "f"(b2));
    return b3;
}

DC_INLINE void _builtin_ftrv(float *input, float *output)
{
    dc_shz_ftrv(input, output);
}

DC_INLINE void _builtin_ld_ext(float (*matrix)[4])
{
    dc_shz_ld_ext(&matrix[0][0]);
}

DC_INLINE void _builtin_st_ext(float (*matrix)[4])
{
    dc_shz_st_ext(&matrix[0][0]);
}

/* ---- variadic functions ----
   The units carry their own <stdarg.h> (typedef char *va_list; va_start(ap, last) as
   "&last + sizeof(last), 4-aligned"), which relies on SHC's frame layout. Under gcc the named
   parameter may live in any spill slot, so tools/dc_gcc_prepare.py points every va_start
   (macro or already-expanded statement) here. With -mrenesas gcc passes the anonymous
   arguments on the stack exactly as SHC does, __builtin_va_list is a plain pointer to the
   first of them, and the units' own va_arg macros keep walking it 4 bytes at a time. */
#define __dc_va_start(ap, last) \
    ((void)((ap) = ({ __builtin_va_list __dc_va; __builtin_va_start(__dc_va, last); (char *)__dc_va; })))

#endif /* DC_MACHINE_H */
