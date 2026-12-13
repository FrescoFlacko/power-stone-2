/* @unit 0c1a2a44-0c1a2a68 @fill 00 */
extern const float app_sin_coefficients[];

/* Horner evaluation of the sine polynomial in the squared argument. */
float runtime_app_sins(float x)
{
    const float *coefficient = app_sin_coefficients;
    float polynomial;
    float square = x * x;
    register int count;
    polynomial = *coefficient++;
    count = 6;
    do {
        polynomial = square * polynomial + *coefficient++;
        if (--count <= 0) {
            square = polynomial;
            break;
        }
    } while (1);
    return x * square;
}
