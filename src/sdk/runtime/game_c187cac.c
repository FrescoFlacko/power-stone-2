/* @unit 0c187cac-0c187ce8 @fill 00 */
typedef char *va_list;
#define va_start(ap, param) ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) : (char *)&(param) + sizeof(param)))
extern int _fmtout(int, unsigned int, void *, const char *, char *);

int runtime_sprintf(char *destination, const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    return _fmtout(1, 0, destination, format, arguments);
}
