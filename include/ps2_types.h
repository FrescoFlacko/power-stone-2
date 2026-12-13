/*
 * ps2_types.h - fixed-width scalar typedefs and matching-build markers.
 *
 * C89 / Hitachi SHC 5.x safe: no <stdint.h>, no // comments, no inline.
 * SH-4 data model (SHC -cpu=sh4 -endian=little):
 *   char 8 bits (plain char is SIGNED), short 16, int 32, long 32,
 *   pointer 32, float 32 (IEEE single), double 64.
 *
 * Every typedef below is a pure alias: including this header never changes
 * a single byte of SHC output. Spelling a field `u8` or `unsigned char` is
 * the same type to SHC, so signedness choices made while matching (e.g.
 * `signed char` versus `unsigned char`, which picks `exts.b` versus
 * `extu.b`) must be carried over exactly when adopting these names.
 */
#ifndef PS2_TYPES_H
#define PS2_TYPES_H

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

#ifndef NULL
#define NULL ((void *)0)
#endif

/*
 * Matching-build markers (documentation only, zero codegen effect).
 *
 * MATCHING defaults to 1: the tree is built to reproduce 1ST_READ.BIN byte
 * for byte with SHC Release08 / 5.0. A future portable build may pass
 * -DMATCHING=0 to drop compiler-steering statements.
 *
 * MATCHING_HACK(stmt) expands to `stmt` in a matching build and to nothing
 * otherwise. Only wrap statements that are pure codegen steering (zero-code
 * reads, `if (0)` blocks, dummy temporaries): the audit lists which ones
 * are safe to remove. Wrapping a statement in this macro does not change
 * what SHC sees when MATCHING is 1, so it is byte-neutral.
 */
#ifndef MATCHING
#define MATCHING 1
#endif

#if MATCHING
#define MATCHING_HACK(stmt) stmt
#else
#define MATCHING_HACK(stmt)
#endif

#endif /* PS2_TYPES_H */
