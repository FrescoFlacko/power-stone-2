/*
 * dc/dc_runtime.c - the compiler runtime the sh-elf-gcc objects need, with SHC's semantics.
 *
 * Integer division. gcc calls __sdivsi3_i4i / __udivsi3_i4i (-m4-single-only) or __sdivsi3_i4 /
 * __udivsi3_i4 (-m4-single, the four -fpu=mixed runtime units) with the dividend in R4 and the divisor
 * in R5, and expects the quotient in R0. The retail game's own Hitachi runtime is still in the image
 * (asm _divls / _divlu, at their original addresses), and its result for a zero divisor is what the
 * game was tested with: quotient 0 and errno = 1102 (src: _divls at 0c1874b0). libgcc's table-driven
 * routines return garbage there, and a host (TARGET_PC) build of this C hit `rand() % n` with n == 0 in
 * the selection screens. So these helpers forward to _divls/_divlu (dividend R1, divisor R0, quotient R0; they
 * clobber R1 and T only) and save every other register they touch, which satisfies any clobber
 * list gcc assumes for its division patterns. `%` gets the matching x % 0 == 0 from the source
 * rewrite `a % ((b) ?: 1)` (tools/dc_gcc_prepare.py).
 *
 * Linked before libgcc, so libgcc's members of the same names are never pulled in.
 */

__asm__(
    "\t.section .text.dc_runtime.divsi3,\"ax\",@progbits\n"
    "\t.balign 4\n"
    "\t.global ___sdivsi3_i4i\n"
    "\t.global ___sdivsi3_i4\n"
    "\t.global ___sdivsi3\n"
    "\t.type ___sdivsi3_i4i,@function\n"
    "___sdivsi3_i4i:\n"
    "___sdivsi3_i4:\n"
    "___sdivsi3:\n"
    "\tmov.l r1,@-r15\n"
    "\tmov.l r2,@-r15\n"
    "\tsts.l pr,@-r15\n"
    "\tmov.l 1f,r2\n"
    "\tmov r4,r1\n"
    "\tjsr @r2\n"
    "\tmov r5,r0\n"
    "\tlds.l @r15+,pr\n"
    "\tmov.l @r15+,r2\n"
    "\trts\n"
    "\tmov.l @r15+,r1\n"
    "\t.balign 4\n"
    "1:\t.long __divls\n"
    "\t.size ___sdivsi3_i4i,.-___sdivsi3_i4i\n"
    "\n"
    "\t.global ___udivsi3_i4i\n"
    "\t.global ___udivsi3_i4\n"
    "\t.global ___udivsi3\n"
    "\t.type ___udivsi3_i4i,@function\n"
    "___udivsi3_i4i:\n"
    "___udivsi3_i4:\n"
    "___udivsi3:\n"
    "\tmov.l r1,@-r15\n"
    "\tmov.l r2,@-r15\n"
    "\tsts.l pr,@-r15\n"
    "\tmov.l 1f,r2\n"
    "\tmov r4,r1\n"
    "\tjsr @r2\n"
    "\tmov r5,r0\n"
    "\tlds.l @r15+,pr\n"
    "\tmov.l @r15+,r2\n"
    "\trts\n"
    "\tmov.l @r15+,r1\n"
    "\t.balign 4\n"
    "1:\t.long __divlu\n"
    "\t.size ___udivsi3_i4i,.-___udivsi3_i4i\n"
    "\t.previous\n");
