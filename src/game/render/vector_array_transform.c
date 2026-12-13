/* @unit 0c17a890-0c17a8cc @fill 00 -align16 */
#include "ps2_math.h"
extern void matrix_transform_point_xyz(const Vec3 *, Vec3 *);

void vector3_transform_array(const Vec3 *src, Vec3 *dst, int count)
{
    struct {
        const Vec3 *src;
        Vec3 *dst;
        int count;
    } args;
    (void)&args;
    args.src = src;
    args.dst = dst;
    args.count = count;
    goto test;
again:
    matrix_transform_point_xyz(args.src++, args.dst++);
test:
    if (--args.count >= 0)
        goto again;
}
