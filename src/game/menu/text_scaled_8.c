/* @unit 0c05b288-0c05b2b0 @fill 00 */
extern int matrix_place_scaled_xy(int, int, float, float, float, float);

int text_place_scaled_eight(int text, float x, float y, float scale_x, float scale_y)
{
    return matrix_place_scaled_xy(text, -1, x, y, scale_x * 8.0f, scale_y * 8.0f);
}
