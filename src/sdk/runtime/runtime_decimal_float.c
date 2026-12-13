/* @unit 0c1a042c-0c1a04b8 @fill 00 */
typedef unsigned int u32;
extern void *memset(void *,int,unsigned int);
extern void _calcint(void *,int,int);
extern float _calcfpow(void *,int,int);
/* manual: Trim trailing decimal zeroes, accumulate significant digits, and apply scale and sign. */
float runtime_decimal_digits_to_float(int sign,signed char *digits,int exponent,signed char mode)
{
    u32 number[2];
    int last,i;
    float value;
    memset(number,0,8);
    exponent-=16;
    last=16;
    while (digits[last]=='0') { last--; exponent++; }
    for (i=0;i<=last;i++) _calcint(number,digits[i]-'0',i);
    value = _calcfpow(number,exponent,mode);
    value *= (float)sign;
    return value;
}
