/* @unit 0c058204-0c05821c */
#include "ps2_math.h"

int vec3_scale_components(int a4, float f4, float f5, float f6)
{
    ((Vec3 *)a4)->x = ((Vec3 *)a4)->x * f4;
    ((Vec3 *)a4)->y = ((Vec3 *)a4)->y * f5;
    ((Vec3 *)a4)->z = ((Vec3 *)a4)->z * f6;
    return 0x8;
}
