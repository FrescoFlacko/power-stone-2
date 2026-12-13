/* @unit 0c2c306c-0c2c3100 @fill 00 */
typedef char *va_list;
#define va_start(ap, param) ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) : (char *)&(param) + sizeof(param)))

typedef void (*AdxErrorCallback)(void *, const char *);
extern AdxErrorCallback adxerr_func;
extern void *adxerr_obj;
extern char adxerr_msg[256];
extern void *memset(void *, int, unsigned int);
extern int vsprintf(char *, const char *, va_list);

void ADXERR_Finish(void)
{
    register unsigned int zero = 0;
    memset(adxerr_msg, zero, sizeof(adxerr_msg));
    adxerr_func = (AdxErrorCallback)zero;
    adxerr_obj = (void *)zero;
}

void adx_error_init_callback_state(void)
{
    register unsigned int zero = 0;
    memset(adxerr_msg, zero, sizeof(adxerr_msg));
    adxerr_func = (AdxErrorCallback)zero;
    adxerr_obj = (void *)zero;
}

void adx_error_set_callback(void (*callback)(void *, const char *), void *arg)
{
    adxerr_func = callback;
    adxerr_obj = arg;
}

void ADXERR_CallErrFunc(const char *format, ...)
{
    va_list arguments;
    AdxErrorCallback callback;

    va_start(arguments, format);
    vsprintf(adxerr_msg, format, arguments);
    callback = adxerr_func;
    if (callback)
        callback(adxerr_obj, adxerr_msg);
}
