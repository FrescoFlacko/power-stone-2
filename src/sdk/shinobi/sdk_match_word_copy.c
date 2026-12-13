/* @unit 0c2db270-0c2db280 @fill 00 */
void vmsfs_memcpyl(unsigned int *destination, const unsigned int *source, unsigned int bytes)
{
    bytes >>= 2;
    for (;;) {
        *destination = *source;
        ++source;
        ++destination;
        if (--bytes == 0) break;
    }
}
