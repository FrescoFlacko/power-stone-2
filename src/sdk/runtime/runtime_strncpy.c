/* @unit 0c187dd8-0c187e08 @fill 00 */
int strncpy(int destination, int source, int size)
{
    char *d = (char *)destination;
    char *s = (char *)source;
    unsigned int i;
    for (i = 0; i < (unsigned int)size && *s; ++i) *d++ = *s++;
    for (; i < (unsigned int)size; ++i) *d++ = 0;
    return destination;
}
