/* @unit 0c187ce8-0c187d24 @fill 00 */
typedef char *va_list;
#define va_start(ap, param) ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) : (char *)&(param) + sizeof(param)))
extern int _fmtin(int, unsigned int, void *, const char *, char *);

int runtime_sscanf(const char *source, const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    return _fmtin(1, 0, (void *)source, format, arguments);
}
