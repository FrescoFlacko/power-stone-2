/* @unit 0c193cd2-0c193cee */
/* manual: copy bytes with a signed halfword loop index and return the advanced destination. */
void *net_copy_bytes_return_end(unsigned char *out, unsigned char *in, int count)
{
    int index;
    int length;
    unsigned char *cursor = in;

    if ((index = 0), (length = (unsigned short)count) > 0) {
        do {
            *out++ = *cursor++;
            ++index;
        } while ((short)index < length);
    }
    return out;
}
