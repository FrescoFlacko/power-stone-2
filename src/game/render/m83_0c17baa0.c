/* @unit 0c17baa0-0c17bae0 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vector;
int vector3_normalize_and_get_length(int);
int matrix_apply_axis_angle(int, int);
int matrix_rotate_about_vector(Vector *vector, int argument)
{
    volatile struct {
        int argument;
        Vector copy;
    } local;
    local.argument = argument;
    local.copy.x = vector->x;
    local.copy.y = vector->y;
    local.copy.z = vector->z;
    vector3_normalize_and_get_length((int)&local.copy);
    return matrix_apply_axis_angle((int)&local.copy, local.argument);
}
