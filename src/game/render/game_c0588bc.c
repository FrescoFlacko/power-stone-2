/* @unit 0c0588bc-0c058968 @fill 00 */
#include "ps2_math.h"
typedef Vec3i Int3;
int interp_vec3_linear(Vec3 *d, Vec3 *b, Vec3 *a, int t, int end, int start)
{
    d->x = a->x + (b->x - a->x) * (float)(t - start) / (float)(end - start);
    d->y = a->y + (b->y - a->y) * (float)(t - start) / (float)(end - start);
    d->z = a->z + (b->z - a->z) * (float)(t - start) / (float)(end - start);
    return 8;
}
int interp_int3_linear(Int3 *d, Int3 *b, Int3 *a, int t, int end, int start)
{
    d->x = a->x + (b->x - a->x) * (t - start) / (end - start);
    d->y = (b->y - a->y) * (t - start) / (end - start) + a->y;
    return d->z = (b->z - a->z) * (t - start) / (end - start) + a->z;
}
