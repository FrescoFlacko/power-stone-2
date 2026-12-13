/* @unit 0c17d740-0c17d7a0 @fill 00 */
#include "ps2_types.h"
int matrix_store_paired_bank(int);
int matrix_load_packed_bank(int);
void matrix_multiply_packed_into_current(int);
void matrix_load_skewed_rows(int);
extern float render_projection_matrix[16], render_screen_matrix[4][4];
extern u8 matrix_saved_context[];
extern float render_light_column_matrix[16];
int render_projection_load_matrix(float f4, float f5, float f6, float f7, float f8, float f9,
                                  float f10, float f11)
{
    int matrix = (int)render_projection_matrix;
    ((int (*)(int, float, float, float, float, float, float, float,
              float))matrix_store_paired_bank)(matrix, f4, f5, f6, f7, f8, f9, f10, f11);
    matrix_load_skewed_rows((int)render_screen_matrix);
    matrix_multiply_packed_into_current(matrix);
    matrix_store_paired_bank((int)matrix_saved_context);
    matrix_store_paired_bank((int)render_light_column_matrix);
    return matrix_load_packed_bank(matrix);
}
