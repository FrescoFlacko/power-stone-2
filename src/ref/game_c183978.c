/* Serial, command and C runtime wrappers. Unnamed data addresses retain their
 * original locations until the project's symbol map names them. */
/* The SDK's STDARG.H rounds the address following the last named argument.
 * Keep its definition here: the proof compiler's include path has no headers. */
typedef char *va_list;
#define va_start(ap, param) ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) : (char *)&(param) + sizeof(param)))
#define U8(a) (*(unsigned char *)(a))
#define U32(a) (*(unsigned int *)(a))
#define S32(a) (*(volatile int *)(a))
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
extern void access_debug_trace_noop(int, ...);
extern int net_channel_read_segments(void *);
extern void *memcpy(void *, const void *, unsigned int);
extern int tcp_disp_init(void);
extern int tcp_disp_api_call(int, void *, int);
extern void *serial_modem_open_dsp_database(void);
extern void serial_modem_close_dsp_database(void);
extern void *serial_modem_open_country_database(void);
extern void serial_modem_close_country_database(void);
extern int kmContinuePass(int);
extern void access_os_set_vptr_external(void *, unsigned int);
extern int channel_submit(int, void *, int, unsigned int);
extern void sync_restore_counter_value(void);
extern void sync_sleep_one_frame(void);
extern void sync_save_counter_value(void);
extern int _fmtout(int, unsigned int, void *, const char *, char *);
extern int _fmtin(int, unsigned int, void *, const char *, char *);

/* manual: snapshots the serial receive ring and requests a masked driver reset. */
extern void serial_tx_reset_service(void);

/* manual: emits the diagnostic location before submitting an I/O request. */
extern int tcp_disp_cmd_4118_handler(void *request);

/* manual: copies the default initialization word before calling the service initializer. */
extern int access_session_apply_address(void);


/* manual: the runtime compares sign-extended bytes, including bytes above 0x7f. */
int runtime_slow_strcmp1(const signed char *left, const signed char *right)
{
    int a, b;
    do {
        a = *left++;
        b = *right++;
        if (a != b) return a - b;
    } while (a != 0);
    return 0;
}




/* manual: clears the current render pass state when continuing pass zero. */
extern int net_channel_continue_pass(const short *pass);

typedef struct {
    short channel;
    short command;
    unsigned int value;
    unsigned int callback;
} ServiceRequest;

/* manual: submits a channel request and waits for its completion in blocking mode. */
extern int net_service_submit_and_wait(ServiceRequest *request, short *completion);
