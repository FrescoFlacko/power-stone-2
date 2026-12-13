/* @unit 0c1a0c20-0c1a0c70 @fill 00 */
extern float _in_coss(float);
extern volatile int runtime_errno;
float runtime_cos(float value)
{
    float result = _in_coss(value);
    if ((*(unsigned int *)&result & 0x7f800000) == 0x7f800000) {
        if (*(unsigned int *)&result & 0x7fffff)
            runtime_errno = 1101;
        else
            runtime_errno = 1100;
    }
    return result;
}
