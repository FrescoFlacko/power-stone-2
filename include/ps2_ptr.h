/*
 * ps2_ptr.h - an integer type that holds a pointer, for the few places the
 * game does arithmetic on an address (aligning a buffer, say).
 *
 * C89 / SHC 5.x safe, types only. SHC: long is 32 bits, like a pointer, so
 * the Dreamcast build compiles exactly what int arithmetic gave. A
 * TARGET_PC build gets a pointer-sized type, so a 64-bit host does not cut
 * an address to 32 bits: the compiler's own __UINTPTR_TYPE__ (GCC, Clang),
 * else __int64 on 64-bit Windows (where long stays 32 bits), else long.
 *
 * No #include here: this header stays free of system includes, so
 * <stdint.h> is out.
 */
#ifndef PS2_PTR_H
#define PS2_PTR_H

#ifdef TARGET_PC
#if defined(__UINTPTR_TYPE__) && defined(__INTPTR_TYPE__)
typedef __UINTPTR_TYPE__ ps2_uptr;
typedef __INTPTR_TYPE__ ps2_iptr;
#elif defined(_WIN64)
typedef unsigned __int64 ps2_uptr;
typedef __int64 ps2_iptr;
#else
typedef unsigned long ps2_uptr;
typedef long ps2_iptr;
#endif
#else
typedef unsigned long ps2_uptr;
typedef long ps2_iptr;
#endif

#endif /* PS2_PTR_H */
