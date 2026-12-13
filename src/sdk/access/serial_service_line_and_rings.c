/* @unit 0c183234-0c183978 @fill 00 */
typedef struct {
    unsigned char bit7 : 1, bit6 : 1, bit5 : 1, bit4 : 1, bit3 : 1, bit2 : 1, bit1 : 1, bit0 : 1;
} Bits8;
typedef struct LineConfig {
    unsigned char enable;      /* control 0 bit 0 */
    unsigned char loop;        /* control 0 bit 1 */
    unsigned char rate;        /* control 1 bits 0-1 */
    unsigned char depth;       /* control 1 bits 3-5 */
    unsigned char sync;        /* control 1 bit 2 */
    unsigned char hold;        /* control 1 bit 6 */
    signed char level;
    unsigned char status4, status5, status6, status7;
    unsigned char done;
} LineConfig;
typedef struct {
    int (*open)(void *);
    void (*close)(int *);
    void (*service)(void *);
} ServiceOps;
typedef struct { unsigned char ctl0, ctl1; short level; } LineControl;
typedef struct { unsigned char st0, st1; } LineStatus;
typedef union {
    unsigned int word;
    struct { unsigned int : 2; unsigned int bit29 : 1; unsigned int : 29; } bits;
} LinkWord;
typedef struct {
    unsigned int argument;
    unsigned int reserved[4];
    const void *version;
    void *context;
} OpenBlock;

extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
extern void *serial_build_modem_optional_api(void);
extern ServiceOps *modem_dte_get_api(void);
extern unsigned char serial_service_enabled;
extern ServiceOps *serial_service_ops;
extern LineConfig serial_line_config;
extern OpenBlock serial_service_open_block;
extern const char serial_ddal_callbacks[];
extern Bits8 serial_service_pending, serial_service_ready;
typedef union {
    int word;
    struct { unsigned char pad[3]; Bits8 pending; } bytes;
} RequestWord;
extern RequestWord serial_service_request;
extern unsigned int channel_tx_size, channel_tx_free;
extern int channel_rx_free;
extern unsigned int channel_rx_size;
extern unsigned char *channel_tx_mark, *channel_tx_base, *channel_tx_write;
extern unsigned char *channel_rx_mark, *channel_rx_base, *channel_rx_read;
extern LineControl serial_g2_line;
extern LineStatus serial_g2_status;
extern LinkWord serial_g2_event_mask;

void serial_line_read_status_flags(LineConfig *f);
void serial_apply_line_status(LineConfig settings);

void serial_line_disable(void)
{
    serial_line_read_status_flags(&serial_line_config);
    serial_line_config.enable = 0;
    serial_apply_line_status(serial_line_config);
}

void serial_line_enable(void)
{
    serial_line_read_status_flags(&serial_line_config);
    serial_line_config.enable = 1;
    serial_apply_line_status(serial_line_config);
}

int serial_read_available_count(void)
{
    return channel_tx_size - channel_tx_free;
}

int serial_read_free_count(void)
{
    return channel_tx_free;
}

int serial_write_used_count(void)
{
    return channel_rx_size - channel_rx_free;
}

int serial_write_free_count(void)
{
    return channel_rx_free;
}

void serial_set_ring_buffers(unsigned char *rx_base, unsigned char *tx_base, unsigned int rx_size, unsigned int tx_size)
{
    short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    channel_rx_base = rx_base;
    channel_rx_size = rx_size;
    channel_tx_base = tx_base;
    channel_tx_size = tx_size;
    serial_service_enabled = 0;
    _builtin_set_imask(mask);
}

int serial_service_open(unsigned int argument)
{
    short mask;
    int result;
    if ((signed char)serial_service_enabled != 1) {
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    channel_tx_mark = channel_tx_write = channel_tx_base;
    channel_tx_free = channel_tx_size;
    channel_rx_read = channel_rx_mark = channel_rx_base;
    channel_rx_free = channel_rx_size;
    serial_service_request.word = 0;
    serial_g2_event_mask.word = 0;
    serial_g2_line.ctl0 = 0;
    serial_g2_line.ctl1 = 0;
    serial_g2_line.level = 0;
    serial_g2_status.st0 = 0;
    serial_g2_status.st1 = 0;
    serial_service_open_block.argument = 0;
    serial_service_open_block.reserved[0] = 0;
    serial_service_open_block.reserved[1] = 0;
    serial_service_open_block.reserved[2] = 0;
    serial_service_open_block.reserved[3] = 0;
    serial_line_config.enable = 1;
    serial_line_config.loop = 2;
    serial_line_config.rate = 3;
    serial_line_config.depth = 0;
    serial_line_config.level = 51;
    serial_line_config.status4 = 0;
    serial_line_config.status5 = 0;
    serial_line_config.status6 = 0;
    serial_line_config.status7 = 0;
    serial_line_config.done = 0;
    serial_service_open_block.version = serial_ddal_callbacks;
    serial_service_open_block.argument = argument;
    serial_service_open_block.context = serial_build_modem_optional_api();
    serial_service_ops = modem_dte_get_api();
    if (serial_service_ops->open(&serial_service_open_block) != 0) {
        serial_service_enabled = 0;
        result = -1;
    } else {
        serial_service_request.bytes.pending.bit0 = 1;
        serial_service_ops->service(&serial_service_request);
        serial_service_request.word = 0;
        serial_service_enabled = 1;
        serial_apply_line_status(serial_line_config);
        result = 1;
    }
    _builtin_set_imask(mask);
    } else {
        result = -1;
    }
    return result;
}

int serial_read_pending_bytes(int port, unsigned char *dst, int count)
{
    int left = count;
    short mask;
    if (serial_service_enabled) {
        mask = _builtin_get_imask();
        _builtin_set_imask(15);
        while (channel_tx_size - channel_tx_free > 0U && left > 0) {
            *dst++ = *channel_tx_mark++;
            ++channel_tx_free;
            --left;
            if (channel_tx_mark >= channel_tx_size + channel_tx_base)
                channel_tx_mark = channel_tx_base;
        }
        if (serial_service_ready.bit6 == 1) {
            serial_service_pending.bit6 = 1;
            serial_service_ops->service(&serial_service_request);
            serial_service_request.word = 0;
        restore:
            _builtin_set_imask(mask);
        } else {
            for (;;) {}
        }
    } else {
        return 0;
    }
    return count - left;
}

int serial_write_pending_bytes(int port, unsigned char *src, int count)
{
    register int left = count;
    short mask;
    if (serial_service_enabled) {
        mask = _builtin_get_imask();
        _builtin_set_imask(15);
        while (channel_rx_free > 0 && left > 0) {
            *channel_rx_mark++ = *src++;
            --channel_rx_free;
            if (channel_rx_mark >= channel_rx_base + channel_rx_size)
                channel_rx_mark = channel_rx_base;
            --left;
        }
        if (serial_service_ready.bit7 == 1) {
            serial_service_pending.bit7 = 1;
            serial_service_ops->service(&serial_service_request);
            serial_service_request.word = 0;
        restore:
            _builtin_set_imask(mask);
        } else {
            for (;;) {}
        }
    } else {
        return 0;
    }
    return count - left;
}


void serial_apply_line_status(LineConfig settings)
{
    short mask;
    LineControl *p;
    if (serial_service_enabled) {
        mask = _builtin_get_imask();
        _builtin_set_imask(15);
        p = &serial_g2_line;
        p->ctl0 = (p->ctl0 & 254) | settings.enable;
        p->ctl0 = (p->ctl0 & 253) | settings.loop;
        p->ctl1 = (p->ctl1 & 252) | settings.rate;
        p->ctl1 = (p->ctl1 & 251) | settings.sync;
        p->ctl1 = (p->ctl1 & 199) | settings.depth;
        p->ctl1 = (p->ctl1 & 191) | settings.hold;
        p->level = settings.level;
        if (serial_service_ready.bit5 == 1) {
            serial_service_pending.bit5 = 1;
            serial_service_ops->service(&serial_service_request);
            serial_service_request.word = 0;
        restore:
            _builtin_set_imask(mask);
        } else {
            for (;;) {}
        }
    }
}

void serial_line_apply_config(LineConfig c)
{
    short mask;
    LineConfig *p;
    if (!serial_service_enabled) return;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    p = &c;
    serial_g2_line.ctl0 = (serial_g2_line.ctl0 & 0xfe) | p->enable;
    serial_g2_line.ctl0 = (serial_g2_line.ctl0 & 0xfd) | p->loop;
    serial_g2_line.ctl1 = (serial_g2_line.ctl1 & 0xfc) | p->rate;
    serial_g2_line.ctl1 = (serial_g2_line.ctl1 & 0xfb) | p->sync;
    serial_g2_line.ctl1 = (serial_g2_line.ctl1 & 0xc7) | p->depth;
    serial_g2_line.ctl1 = (serial_g2_line.ctl1 & 0xbf) | p->hold;
    serial_g2_line.level = p->level;
    if (serial_g2_event_mask.bits.bit29 == 1) {
        serial_service_pending.bit5 = 1;
        serial_service_ops->service(&serial_service_request);
        serial_service_request.word = 0;
    restore:
        _builtin_set_imask(mask);
    } else {
        for (;;) {
        }
    }
}

void serial_line_read_config_status(int port, LineConfig *c)
{
    c->enable = serial_g2_line.ctl0 & 1;
    c->loop = serial_g2_line.ctl0 & 2;
    c->rate = serial_g2_line.ctl1 & 3;
    c->depth = serial_g2_line.ctl1 & 0x38;
    c->sync = serial_g2_line.ctl1 & 4;
    c->hold = serial_g2_line.ctl1 & 0x40;
    c->level = serial_g2_line.level;
    c->status7 = (serial_g2_status.st0 & 0x80) >> 7;
    c->status6 = (serial_g2_status.st0 & 0x40) >> 6;
    c->status5 = (serial_g2_status.st0 & 0x20) >> 5;
    c->status4 = (serial_g2_status.st0 & 0x10) >> 4;
    c->done = serial_g2_status.st1 & 1;
}

void serial_line_read_status_flags(LineConfig *f)
{
    f->enable = serial_g2_line.ctl0 & 1;
    f->loop = serial_g2_line.ctl0 & 2;
    f->rate = serial_g2_line.ctl1 & 3;
    f->depth = serial_g2_line.ctl1 & 0x38;
    f->sync = serial_g2_line.ctl1 & 4;
    f->hold = serial_g2_line.ctl1 & 0x40;
    f->level = *(unsigned char *)&serial_g2_line.level;
    f->status7 = (serial_g2_status.st0 & 0x80) >> 7;
    f->status6 = (serial_g2_status.st0 & 0x40) >> 6;
    f->status5 = (serial_g2_status.st0 & 0x20) >> 5;
    f->status4 = (serial_g2_status.st0 & 0x10) >> 4;
    f->done = serial_g2_status.st1 & 1;
}

void serial_line_rx_reset_service(void)
{
    short mask;
    if (serial_service_enabled) {
        mask = _builtin_get_imask();
        _builtin_set_imask(15);
        channel_rx_read = channel_rx_mark = channel_rx_base;
        channel_rx_free = channel_rx_size;
        if (serial_service_ready.bit2 == 1) {
            serial_service_pending.bit2 = 1;
            serial_service_ops->service(&serial_service_request);
            serial_service_request.word = 0;
        restore:
            _builtin_set_imask(mask);
        } else {
            for (;;) {}
        }
    }
}
