/* @unit 0c1a3150-0c1a3196 */
int _lsft(unsigned char *value, int size)
{
    int i;
    int carry = 0;
    for (i = size - 1; i >= 0; --i) {
        int next = value[i] & 128;
        value[i] <<= 1;
        if (carry)
            value[i] |= 1;
        carry = next;
    }
    if (carry)
        return 1;
    return 0;
}
