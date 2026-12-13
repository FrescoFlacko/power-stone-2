/* @unit 0c17c240-0c17c280 @fill 00 */
extern float vector3_length(const float *vector);

float vector3_resize_output(float *output, const float *vector, float length)
{
    float original_length = vector3_length(vector);
    float scale = length / original_length;

    output[0] = vector[0] * scale;
    output[1] = vector[1] * scale;
    output[2] = vector[2] * scale;
    return original_length;
}
