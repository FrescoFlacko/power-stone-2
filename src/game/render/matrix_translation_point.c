/* @unit 0c17c070-0c17c080 @fill 00 */
#ifdef TARGET_PC
#include "ps2_sh4_compat.h"
#endif
#ifndef TARGET_PC
#pragma inline_asm(set_matrix_translation)
static void set_matrix_translation(float x, float y, float z) {
    FLDI1 FR7
    FTRV XMTRX,FV4
    FSCHG
    FMOV DR4,XD12
    FMOV DR6,XD14
    FSCHG
}
#else
static void set_matrix_translation(float x, float y, float z)
{
    float v[4];

    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = 1.0f;
    ps2_sh4_ftrv(v);
    ps2_xmtrx[12] = v[0];
    ps2_xmtrx[13] = v[1];
    ps2_xmtrx[14] = v[2];
    ps2_xmtrx[15] = v[3];
}
#endif
void matrix_translate_to_point(float x, float y, float z) { set_matrix_translation(x, y, z); }
