/* @unit 0c187e08-0c187e84 @fill 00 */
unsigned int strlen(const char *);
int runtime_memory_compare(const void *, const void *, unsigned int);
int strstr(const char *text, const char *pattern)
{
    unsigned int length, i;
    int limit;
    length = strlen(pattern);
    limit = strlen(text) - length + 1;
    if (limit > 0 && length > 0) {
        for (i = 0; i < (unsigned int)limit; i++) {
            if (runtime_memory_compare(text + i, pattern, length) == 0) return (int)(text + i);
        }
    }
    return 0;
}
