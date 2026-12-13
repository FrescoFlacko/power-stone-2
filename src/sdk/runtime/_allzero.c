/* @unit 0c1a2ab0-0c1a2ad0 @fill 00 */
/* manual: Scan a signed length, stopping at the first nonzero byte. */
int _allzero(const unsigned char *value, int size)
{
    int i;
    for (i = 0; i < size; ++i)
        if (value[i]) return 0;
    return 1;
}
