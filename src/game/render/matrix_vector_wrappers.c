/* @unit 0c17c080-0c17c0c0 @fill nop -align16 */
int matrix_translate_to_point(float, float, float);
int matrix_translate_by_negated_vector(const float *a4);
int matrix_translate_by_vector(const float *a4);
int matrix_translate_by_negated_vector(const float *a4)
{
    return matrix_translate_to_point((-(a4[0])), (-(a4[1])), (-(a4[2])));
}

int matrix_translate_by_vector(const float *a4)
{
    return matrix_translate_to_point((a4[0]), (a4[1]), (a4[2]));
}
