/* @unit 0c1a3aa4-0c1a3aee */
int _rsft(unsigned char *value, int size)
{
    int i;
    int carry = 0;
    for (i = 0; i < size; ++i) {
        int next = value[i] & 1;
        value[i] >>= 1;
        if (carry)
            value[i] |= 128;
        carry = next;
    }
    return carry;
}
