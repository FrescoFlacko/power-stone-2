/* @unit 0c1a3678-0c1a36ac @fill 00 */
int runtime_umemcmp(int left, int source, unsigned int count)
{
    unsigned int i;
    const signed char *right = (const signed char *)source;
    if (count == 0) return 0;
    for (i=0; i<count; ++i) {
        if (*(const signed char *)left++ != *right++) break;
    }
    return ((const unsigned char *)left)[-1] - (unsigned char)right[-1];
}
