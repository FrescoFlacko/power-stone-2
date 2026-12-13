/* @unit 0c17c0c0-0c17c0e4 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif

/* Write the identity directly to the extension bank in register pairs. */
#ifndef TARGET_PC
#pragma inline_asm(load_extension_identity)
static void load_extension_identity(void)
{
    FSCHG
    FLDI0 FR0
    FLDI0 FR1
    FLDI0 FR2
    FLDI1 FR3
    FMOV DR0,XD2
    FMOV DR0,XD6
    FMOV DR0,XD8
    FMOV DR0,XD12
    FLDI1 FR0
    FMOV DR0,XD0
    FMOV DR0,XD10
    FMOV DR2,XD4
    FMOV DR2,XD14
    FSCHG
    NOP
}
#else
static void load_extension_identity(void)
{
    int i;

    for (i = 0; i < 16; i++)
        ps2_xmtrx[i] = i % 5 == 0 ? 1.0f : 0.0f;
}
#endif

void matrix_load_extension_identity(void)
{
    load_extension_identity();
}
