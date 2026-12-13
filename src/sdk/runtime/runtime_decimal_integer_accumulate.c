/* @unit 0c1a240c-0c1a24b8 @fill 00 */
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern int _lsfts(unsigned char *value, int size, short shift);
extern void _add(unsigned char *value, unsigned char *addend, int size);
extern int _lsft(unsigned char *value, int size);

void _calcint(unsigned char *value, int digit, int position)
{
    unsigned char temp[16];
    unsigned char *original = value;
    unsigned char *copy = temp;
    int size = ((position + 1) / 5 + 1) * 2;

    copy = &copy[8] - size;
    value = &value[8] - size;
    memcpy(copy, value, size);
    _lsfts(copy, size, 2);
    _add(value, copy, size);
    _lsft(value, size);
    if (digit) {
        unsigned short i;
        unsigned short carry;
        carry = 0, i = 7, value = original + 7;
        do {
            *value = (carry = *value + digit + carry);
            if (carry >= 256) {
                --i;
                digit = 0;
                carry = 1;
            } else {
                break;
            }
        } while ((--value, (int)i) >= 0);
    }
}
