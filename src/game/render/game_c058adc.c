/* @unit 0c058adc-0c058b68 */
int matrix_push_and_load(int);
void matrix_copy_or_load(int, int);
void matrix_transform_point_xyz(int, int);
int matrix_pop_and_reload(int);
void matrix_load_extension_identity(void);
void matrix_rotate_xy_by_angle(int);
void matrix_rotate_xz_by_angle(int);
void matrix_rotate_x_axis(int);
int vec3_transform_point_by_matrix(int a4, int a5, int a6)
{
    matrix_push_and_load(a6);
    matrix_copy_or_load(0, a6);
    matrix_transform_point_xyz(a5, a4);
    return matrix_pop_and_reload(1);
}
int vec3_rotate_by_euler_angles(int a4, int *a5, int a6)
{
    float matrix[16];
    matrix_push_and_load((int)matrix);
    matrix_load_extension_identity();
    matrix_rotate_xy_by_angle(a5[2]);
    matrix_rotate_xz_by_angle(a5[1]);
    matrix_rotate_x_axis(a5[0]);
    matrix_transform_point_xyz(a6, a4);
    return matrix_pop_and_reload(1);
}
