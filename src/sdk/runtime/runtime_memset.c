/* @unit 0c187b48-0c187b60 @fill 00 */
int memset(int destination, int value, int size)
{
    unsigned int i;
    char *p = (char *)destination;
    for (i = 0; i < (unsigned int)size; ++i) *p++ = value;
    return destination;
}
