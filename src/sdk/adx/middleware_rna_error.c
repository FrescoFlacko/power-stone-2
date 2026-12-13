/* @unit 0c2dc190-0c2dc204 @fill 00 */
typedef void (*MW_RNA_ERR_FUNC)(void *obj, char *message);
typedef char *va_list;
extern int vsprintf(char *s, const char *format, va_list arg);
typedef unsigned long size_t;
extern void *memset(void *s, int c, size_t n);
extern MW_RNA_ERR_FUNC rna_error_callback;
extern void *rna_error_context;
extern char rna_error_buffer[256];
void mwRnaErrEntryFunc(void (*func)(void *, char *), void *obj);
void middleware_mw_rna_err_call_func(const char *format, ...);

void mwRnaErrEntryFunc(void (*func)(void *, char *), void *obj)
{
    if (func == ((void *)0)) {
        rna_error_callback = ((void *)0);
        rna_error_context = ((void *)0);
    } else {
        rna_error_callback = func;
        rna_error_context = obj;
    }
    memset(rna_error_buffer, 0, sizeof(rna_error_buffer));
}

void middleware_mw_rna_err_call_func(const char *format, ...)
{
    va_list args;
    ((void)((args) = ((int)(((char *)&(format)) + (sizeof(format))) % 4U ? ((char *)&(format)) + (sizeof(format)) + (4U - ((sizeof(format)) % 4U)) : ((char *)&(format)) + (sizeof(format)))));
    vsprintf(rna_error_buffer, format, args);
    ;
    if (rna_error_callback != ((void *)0)) {
        rna_error_callback(rna_error_context, rna_error_buffer);
    }
}
