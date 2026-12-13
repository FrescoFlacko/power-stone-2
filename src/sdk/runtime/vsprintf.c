/* @unit 0c187e84-0c187eb0 @fill 00 */
extern int _fmtout(int mode, int handle, char *output, const char *format, void *args);

/* manual: Forward the buffer, format, and argument cursor to the formatting engine. */
int vsprintf(char *output, const char *format, void *args)
{
    return _fmtout(1, 0, output, format, args);
}
