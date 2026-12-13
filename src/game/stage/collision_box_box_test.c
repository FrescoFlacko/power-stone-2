/* @unit 0c065e80-0c066108 @fill 00 */
#include "ps2_math.h"
float interval_overlap_signed_depth(float, float, float, float);
float math_signed_sqrt(float);
typedef Vec3 RoundCentre;
typedef struct {
    RoundCentre centre;
    float radius;
} SphereVolume;
typedef struct {
    RoundCentre centre;
    float radius, half_height;
} CylinderVolume;
typedef struct {
    Vec3 center;
    float x, y, z;
} Bounds;

int collision_sphere_cylinder_overlap(void *first, void *second)
{
    SphereVolume *a = (SphereVolume *)((char *)first + 8);
    CylinderVolume *b = (CylinderVolume *)((char *)second + 8);
    float radial = a->radius + b->radius -
                   math_signed_sqrt((a->centre.x - b->centre.x) * (a->centre.x - b->centre.x) +
                                    (a->centre.z - b->centre.z) * (a->centre.z - b->centre.z));
    float vertical =
        interval_overlap_signed_depth(a->centre.y + a->radius, a->centre.y - a->radius,
                                      b->centre.y + b->half_height, b->centre.y - b->half_height);
    if (!(radial < 0.0f || vertical < 0.0f))
        return 1;
    return 0;
}

int collision_sphere_box_overlap(void *first, void *second)
{
    Bounds *a = (Bounds *)((char *)first + 8), *b = (Bounds *)((char *)second + 8);
    Vec3 overlap;
    overlap.x = (b->x + a->x) - ((b->center.x - a->center.x) < 0.0f ? -b->center.x + a->center.x
                                                                    : (b->center.x - a->center.x));
    overlap.z = (b->z + a->x) - ((b->center.z - a->center.z) < 0.0f ? -b->center.z + a->center.z
                                                                    : (b->center.z - a->center.z));
    overlap.y = (b->y + a->x) - ((b->center.y - a->center.y) < 0.0f ? -b->center.y + a->center.y
                                                                    : (b->center.y - a->center.y));
    if (!(overlap.x < 0.0f || overlap.z < 0.0f || overlap.y < 0.0f))
        return 1;
    return 0;
}

int collision_box_sphere_overlap(void *first, void *second)
{
    Bounds *a = (Bounds *)((char *)first + 8), *b = (Bounds *)((char *)second + 8);
    Vec3 overlap;
    overlap.x = (a->x + b->x) - ((a->center.x - b->center.x) < 0.0f ? -a->center.x + b->center.x
                                                                    : a->center.x - b->center.x);
    overlap.z = (a->z + b->x) - ((a->center.z - b->center.z) < 0.0f ? -a->center.z + b->center.z
                                                                    : a->center.z - b->center.z);
    overlap.y = (a->y + b->x) - ((a->center.y - b->center.y) < 0.0f ? -a->center.y + b->center.y
                                                                    : a->center.y - b->center.y);
    if (!(overlap.x < 0.0f || overlap.z < 0.0f || overlap.y < 0.0f))
        return 1;
    return 0;
}

int collision_box_box_overlap(void *first, void *second)
{
    Bounds *a = (Bounds *)((char *)first + 8), *b = (Bounds *)((char *)second + 8);
    Vec3 overlap;
    overlap.x = (a->x + b->x) - ((a->center.x - b->center.x) < 0.0f ? -a->center.x + b->center.x
                                                                    : a->center.x - b->center.x);
    overlap.y = (a->y + b->y) - ((a->center.y - b->center.y) < 0.0f ? -a->center.y + b->center.y
                                                                    : a->center.y - b->center.y);
    overlap.z = (a->z + b->z) - ((a->center.z - b->center.z) < 0.0f ? -a->center.z + b->center.z
                                                                    : a->center.z - b->center.z);
    return !(overlap.x < 0.0f || overlap.z < 0.0f || overlap.y < 0.0f);
}
