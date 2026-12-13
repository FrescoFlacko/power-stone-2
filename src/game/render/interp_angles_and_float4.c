/* @unit 0c058968-0c058adc */
#include "ps2_math.h"
typedef Ang3 Angles;
typedef Vec4 Float4;

void interp_angles_shortest_arc(Angles *out, const Angles *target, const Angles *start, int time,
                                int end, int begin)
{
    Angles
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 12 words */
    Angles delta;
    Angles to;
    Angles from;
    to = *target;
    from = *start;
    delta.x = to.x - from.x;
    delta.y = to.y - from.y;
    delta.z = to.z - from.z;
    if ((to.x - from.x) > 32768)
        delta.x -= 65536;
    if ((to.x - from.x) < (-32768))
        delta.x += 65536;
    from.x = delta.x;
    if ((to.y - from.y) > 32768)
        delta.y -= 65536;
    if ((to.y - from.y) < (-32768))
        delta.y += 65536;
    from.y = delta.y;
    if ((to.z - from.z) > 32768)
        delta.z -= 65536;
    if ((to.z - from.z) < (-32768))
        delta.z += 65536;
    from.z = delta.z;
    out->x = start->x + ((from.x * (time - begin)) / (end - begin));
    out->y = ((from.y * (time - begin)) / (end - begin)) + start->y;
    out->z = ((from.z * (time - begin)) / (end - begin)) + start->z;
}

void interp_float4_linear(Float4 *out, const Float4 *target, const Float4 *start, int time, int end,
                          int begin)
{
    out->x =
        start->x + (((target->x - start->x) * ((float)(time - begin))) / ((float)(end - begin)));
    out->y =
        start->y + (((target->y - start->y) * ((float)(time - begin))) / ((float)(end - begin)));
    out->z =
        start->z + (((target->z - start->z) * ((float)(time - begin))) / ((float)(end - begin)));
    out->w =
        start->w + (((target->w - start->w) * ((float)(time - begin))) / ((float)(end - begin)));
}
