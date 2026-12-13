/* @unit 0c183978-0c183a80 */
/* Serial transmit reset service and serial service close. */
typedef struct {
    unsigned char bit7 : 1, bit6 : 1, bit5 : 1, bit4 : 1, bit3 : 1, bit2 : 1, bit1 : 1, bit0 : 1;
} Bits8;
typedef struct {
    void (*open)(int *);
    void (*close)(int *);
    void (*service)(int *);
} ServiceOps;
int _builtin_get_imask(void);
void _builtin_set_imask(int);
extern void serial_service_close_hook(void);
extern unsigned char *channel_tx_base;
extern unsigned char *channel_tx_write;
extern unsigned char *channel_tx_mark;
extern unsigned int channel_tx_size;
extern unsigned int channel_tx_free;
extern signed char serial_service_enabled;
extern int serial_service_request;
extern Bits8 serial_service_pending;
extern Bits8 serial_service_ready;
extern ServiceOps *serial_service_ops;

void serial_tx_reset_service(void)
{
    short mask;
    if (0U) serial_service_request = 0;
    if (!serial_service_enabled)
        return;
    {
        mask = _builtin_get_imask();
        _builtin_set_imask(15);
        channel_tx_mark = channel_tx_write = channel_tx_base;
        channel_tx_free = channel_tx_size;
        if (serial_service_ready.bit1 == 1) {
            serial_service_pending.bit1 = 1;
            serial_service_ops->service(&serial_service_request);
            serial_service_request = 0;
        restore:
            _builtin_set_imask(mask);
        } else {
            for (;;) {}
        }
    }
}

void serial_service_close(void)
{
    short mask;
    int one[1];
    if (serial_service_enabled) {
        mask = _builtin_get_imask();
        _builtin_set_imask(15);
        one[0] = 1;
        serial_service_ops->close(one);
        serial_service_close_hook();
        serial_service_enabled = 0;
        _builtin_set_imask(mask);
    }
}

void serial_service_stub(void)
{
}
