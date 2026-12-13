/* @unit 0c187d98-0c187dd8 @fill 00 */
int strncmp(const char *left, const char *right, unsigned int count)
{
    const char *cursor = right;
    unsigned int i;
    if (count == 0) return 0;
    for (i = 0; i < count; ++i) {
        if (*left++ != *cursor++ || !left[-1]) break;
    }
    return (unsigned char)left[-1] - (unsigned char)cursor[-1];
}
