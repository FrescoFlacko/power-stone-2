/* @unit 0c1a39f0-0c1a3a0c @fill 00 -cpu=sh3 */
/* Reload the native value for each big-endian byte, preserving buffer aliasing. */
void _mvito4b(unsigned char *out, const unsigned int *in)
{
    unsigned char *end = out + 4;
    int shift = 24;
    unsigned char *p = out;
    do {
        *p = *in >> shift;
        ++p;
        shift -= 8;
    } while (p < end);
}
