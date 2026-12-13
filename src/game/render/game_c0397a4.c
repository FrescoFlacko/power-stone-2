/* @unit 0c0397a4-0c039824 */
#include "ps2_math.h"

int deform_filter_accept_all(void)
{
    return 0x0;
}

int deform_filter_reject_y_below(int a4, float f4, float f5)
{
    if (f5 > ((Vec3 *)a4)->y) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}

int deform_filter_reject_y_above(int a4, float f4, float f5)
{
    if (((Vec3 *)a4)->y > f5) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}

int deform_filter_reject_near_a(float f4, float f5)
{
    if (f5 > f4) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}

int deform_filter_reject_near_b(float f4, float f5)
{
    if (f5 > f4) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}

int deform_filter_reject_z_above(int a4, float f4, float f5)
{
    if (((Vec3 *)a4)->z > f5) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}

int deform_filter_reject_z_below(int a4, float f4, float f5)
{
    if (f5 > ((Vec3 *)a4)->z) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}

int deform_filter_reject_near_or_raised(int a4, float f4, float f5)
{
    if (f5 > f4 || ((Vec3 *)a4)->y > 1.0f)
        return -1;
    return 0;
}
