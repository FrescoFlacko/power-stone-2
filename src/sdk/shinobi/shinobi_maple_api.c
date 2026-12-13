/* @unit 0c2d962c-0c2d9fd4 @fill 00 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef Sint32 Bool;
typedef struct {
    Uint8 lmon;
    Uint8 lmold;
    Uint8 lmcon;
    Uint8 lmremv;
    Uint32 playcount;
} KDS_PORT;
typedef struct {
    Uint32 function;
    Uint8 fd[3][4];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} KDS_DEVICEINFO;
extern const Sint32 mpdrv_frame_timeout;
struct maple_device {
    Uint8 on;
    Uint8 old;
    Uint8 connect;
    Uint8 remove;
    Uint8 command;
    Uint8 old_command;
    Uint8 queued;
    Uint8 sent;
    Uint8 response;
    Uint8 dst_ap;
    Uint8 src_ap;
    Uint8 datasize;
    Uint8 changed;
    Uint8 recognized;
    Uint8 unk_0e[2];
    void *recvdata;
    Sint32 errcode;
    Sint32 queued_seq;
    Sint32 sent_seq;
    Sint32 done_seq;
    Uint32 retries;
    Uint8 unk_28[4];
};
struct mp_context {
    Uint32 tag_port;
    KDS_PORT port[4];
    Uint32 tag_dev;
    struct maple_device device[24];
    Uint32 tag_info;
    KDS_DEVICEINFO info[24];
    Uint32 tag_enbl;
    char enable[24];
    Uint32 tag_stat;
    Sint32 gunmode;
    Sint32 active_gunmode;
    Uint8 unk_fb4[8];
    Sint32 autoflash;
    Sint32 received;
    Uint32 sendbuf;
    Uint32 recvbuf;
    Uint32 *last_cmd;
    Uint8 unk_fd0[8];
    Sint32 last_cmd_words;
    Sint32 send_size;
    Sint32 next_seq;
    Uint32 tag_radr;
    Uint32 *recv_data[2][24];
    Uint8 *send_frame[2];
    void *last_send;
    Sint32 recv_side;
    Sint32 send_side;
    Uint32 tag_tout;
    Sint32 timeout;
    Sint32 swapmode;
    Sint32 debugmode;
    Sint32 nopcount;
    Sint32 speed;
    Uint32 tag_drqc;
    Uint32 dreqcount;
    Uint32 rootplay;
    Sint32 optimize;
    Sint32 nops;
    Bool recv_pending;
    Uint32 unk_10ec;
    Uint32 tag_func;
    volatile Sint32 *reg;
    Uint32 tag_end;
};
extern char *mpdrv_command_lock;
extern struct mp_context mpdrv_work_area;
extern struct mp_context *mpdrv_work;
extern const Sint32 mpdrv_port_table[4];
extern const Sint32 mpdrv_version_major;
extern const Sint32 mpdrv_version_minor;
extern void mpdrv_init_globals(void);
extern Sint32 mpdrv_insertnop(Sint32 count);
extern Sint32 mpdrv_set_end_ns(void);
extern Sint32 mpdrv_check_port(Sint32 port);
extern Sint32 mpdrv_make_devicedata(Sint32 device, Sint32 port);
extern void *maple_dma_physical_address(void *addr);
extern Sint32 mpdrv_set_dreq_ns(Sint32 device);
extern Sint32 mpdrv_set_allstatreq_ns(Sint32 device);
extern Sint32 mpdrv_set_dreset_ns(Sint32 device);
extern Sint32 mpdrv_set_dkill_ns(Sint32 device);
extern Sint32 mpdrv_set_getcond_ns(Sint32 device, Sint32 func);
extern Uint32 syTmrGetCount(void);
extern Uint32 syTmrDiffCount(Uint32 count1, Uint32 count2);
typedef char *va_list;
extern int vsprintf(char *s, const char *format, va_list arg);
extern void (*mpdrv_debug_print_callback)(const char *text);
extern const char mpdrv_semaphore_error_message[];
extern char mpdrv_debug_print_buffer[256];
typedef const struct maple_device * sa2_c_maple_device_p1;
long mpdrv_init(void *sendbuf, long send_bytes, void *recvbuf);
long mpdrv_init_ex(long *devmap, void **recvbuf, void *sendbuf, long num);
long shinobi_frame_make(void);
long mpdrv_frame_send(void);
long mpdrv_frame_recv_pre(void);
long mpdrv_frame_recv_post(void);
long mpdrv_frame_recv_main(void);
long mpdrv_exit(void);
void mpdrv_dpf(const char *format, ...);
sa2_c_maple_device_p1 mpdrv_get_device(long device);
const KDS_DEVICEINFO *mpdrv_get_deviceinfo(long device);
const KDS_PORT *mpdrv_get_portstatus(long port);
long mpdrv_stat(long device, long seqno);
long mpdrv_ischanged(long device);
void mpdrv_recognize(long device);
void mpdrv_timeout(long value);
long mpdrv_get_timeout(void);
void mpdrv_swapmode(long value);
long mpdrv_get_swapmode(void);
void mpdrv_nopcount(long value);
long mpdrv_get_nopcount(void);
void mpdrv_speed(long value);
long mpdrv_get_speed(void);
void mpdrv_get_version(long *major, long *minor);
void mpdrv_debugmode(long value);
long mpdrv_get_debugmode(void);
void mpdrv_dreqcount(long value);
long mpdrv_get_dreqcount(void);
void mpdrv_optimize(long value);
long maple_driver_get_nop_optimization(void);
void *maple_driver_read_work_10b0(void);
void maple_driver_set_mode_seven(long value);
long maple_driver_get_mode_seven(void);
void maple_driver_set_mode_eight(long value);
long maple_driver_get_scan_port_mask(void);
void shinobi_mpdrv_autoflash(long value);
long shinobi_mpdrv_get_autoflash(void);

long mpdrv_init(void *sendbuf, long send_bytes, void *recvbuf)
{
    Sint32 port;
    mpdrv_work = &mpdrv_work_area;
    mpdrv_work->sendbuf = (Uint32)sendbuf;
    mpdrv_work->recvbuf = (Uint32)recvbuf;
    if (mpdrv_work->sendbuf & (32 - 1)) {
        mpdrv_work->sendbuf += 32;
        mpdrv_work->sendbuf &= ~(32 - 1);
    }
    if (mpdrv_work->recvbuf & (32 - 1)) {
        mpdrv_work->recvbuf += 32;
        mpdrv_work->recvbuf &= ~(32 - 1);
    }
    mpdrv_work->sendbuf |= 0xa0000000;
    mpdrv_work->recvbuf |= 0xa0000000;
    mpdrv_init_globals();
    for (port = 0; port < 4; port++) {
        if (mpdrv_work->enable[mpdrv_port_table[port]]) {
            mpdrv_set_dreq_ns(mpdrv_port_table[port]);
        }
    }
    mpdrv_set_end_ns();
    mpdrv_work->received = 1;
    mpdrv_work->reg[35] = 0x6155404f;
    mpdrv_work->reg[4] = 0;
    mpdrv_work->reg[32] = mpdrv_work->timeout | mpdrv_work->speed;
    mpdrv_work->reg[5] = 1;
    return 0;
}

long mpdrv_init_ex(long *devmap, void **recvbuf, void *sendbuf, long num)
{
    Sint32 i;
    Sint32 device;
    Uint32 area;
    mpdrv_work = &mpdrv_work_area;
    mpdrv_work->sendbuf = (Uint32)sendbuf;
    mpdrv_work->recvbuf = (Uint32)recvbuf;
    if (mpdrv_work->sendbuf & (32 - 1)) {
        mpdrv_work->sendbuf += 32;
        mpdrv_work->sendbuf &= ~(32 - 1);
    }
    if (mpdrv_work->recvbuf & (32 - 1)) {
        mpdrv_work->recvbuf += 32;
        mpdrv_work->recvbuf &= ~(32 - 1);
    }
    mpdrv_work->sendbuf |= 0xa0000000;
    mpdrv_work->recvbuf |= 0xa0000000;
    mpdrv_init_globals();
    for (i = 0; i < 24; i++) {
        mpdrv_work->recv_data[0][i] = ((void *)0);
        mpdrv_work->recv_data[1][i] = ((void *)0);
    }
    for (i = 0; i < num; i++) {
        area = (Uint32)recvbuf[i];
        if (area & (32 - 1)) {
            area += 32;
            area &= ~(32 - 1);
        }
        area |= 0xa0000000;
        device = devmap[i];
        mpdrv_work->recv_data[0][device] = (Uint32 *)area;
        mpdrv_work->recv_data[1][device] = (Uint32 *)(area + 0x400);
    }
    mpdrv_work->send_frame[0] = (Uint8 *)mpdrv_work->sendbuf;
    mpdrv_work->send_frame[1] = (Uint8 *)(mpdrv_work->sendbuf + (num * 0x400));
    mpdrv_work->last_cmd = (Uint32 *)mpdrv_work->send_frame[0];
    for (i = 0; i < 24; i++) {
        mpdrv_work->enable[i] = 0;
    }
    for (i = 0; i < num; i++) {
        device = devmap[i];
        switch (device) {
        case 0:
        case 6:
        case 12:
        case 18:
            mpdrv_work->enable[device] = 'r';
            break;
        default:
            mpdrv_work->enable[device] = 'e';
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (mpdrv_work->enable[mpdrv_port_table[i]]) {
            mpdrv_set_dreq_ns(mpdrv_port_table[i]);
        }
    }
    mpdrv_set_end_ns();
    mpdrv_work->received = 1;
    mpdrv_work->reg[35] = 0x6155404f;
    mpdrv_work->reg[4] = 0;
    mpdrv_work->reg[32] = mpdrv_work->timeout | mpdrv_work->speed;
    mpdrv_work->reg[5] = 1;
    return 0;
}

long shinobi_frame_make(void)
{
    Sint32 device;
    Sint32 func;
    struct maple_device *dev = mpdrv_work->device;
    KDS_DEVICEINFO *info = mpdrv_work->info;
    if (mpdrv_work->nops > 0) {
        mpdrv_insertnop(mpdrv_work->nops);
    }
    for (device = 0; device < 24; device++, dev++, info++) {
        if (!mpdrv_work->enable[device]) {
            continue;
        }
        if (dev->queued) {
            continue;
        }
        switch (dev->command) {
        case 1:
            mpdrv_set_dreq_ns(device);
            break;
        case 2:
            mpdrv_set_allstatreq_ns(device);
            break;
        case 3:
            mpdrv_set_dreset_ns(device);
            break;
        case 4:
            mpdrv_set_dkill_ns(device);
            break;
        case 9:
            func = info->function;
            if (func & 0x00000001) {
                func = 0x00000001;
            }
            mpdrv_set_getcond_ns(device, func);
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 0:
        case 0xff:
            break;
        default:
            break;
        }
    }
    mpdrv_set_end_ns();
    return 0;
}

long mpdrv_frame_send(void)
{
    Sint32 device;
    struct maple_device *dev;
    if (mpdrv_work->received != 1) {
        return (-3);
    }
    if (mpdrv_work->reg[6] & 1) {
        return (-1);
    }
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(mpdrv_semaphore_error_message);
        return (-2);
    }
    if (mpdrv_work->active_gunmode != mpdrv_work->gunmode) {
        mpdrv_work->active_gunmode = mpdrv_work->gunmode;
        if (mpdrv_work->gunmode) {
            mpdrv_work->timeout = ((Uint32)((mpdrv_frame_timeout * 1000) / 20) << 16);
            mpdrv_work->reg[5] = 0;
            mpdrv_work->reg[32] = mpdrv_work->timeout | mpdrv_work->speed;
            mpdrv_work->reg[5] = 1;
        } else {
            mpdrv_work->timeout = ((Uint32)(50000) << 16);
            mpdrv_work->reg[5] = 0;
            mpdrv_work->reg[32] = mpdrv_work->timeout | mpdrv_work->speed;
            mpdrv_work->reg[5] = 1;
        }
    }
    shinobi_frame_make();
    mpdrv_work->last_send = mpdrv_work->send_frame[mpdrv_work->send_side];
    mpdrv_work->reg[1] =
        (Sint32)maple_dma_physical_address(mpdrv_work->send_frame[mpdrv_work->send_side]);
    mpdrv_work->reg[6] = 1;
    mpdrv_work->last_cmd_words = 0;
    mpdrv_work->send_side ^= 1;
    mpdrv_work->last_cmd = (Uint32 *)mpdrv_work->send_frame[mpdrv_work->send_side];
    mpdrv_work->recv_side ^= 1;
    mpdrv_work->send_size = 0;
    dev = mpdrv_work->device;
    for (device = 0; device < 24; device++, dev++) {
        if (mpdrv_work->enable[device]) {
            dev->sent = dev->queued;
            dev->queued = 0;
            dev->sent_seq = dev->queued_seq;
            dev->queued_seq = 0;
        }
    }
    mpdrv_work->received = 0;
    *mpdrv_command_lock = 0;
    return 0;
}

long mpdrv_frame_recv_pre(void)
{
    if (mpdrv_work->received) {
        return (-3);
    }
    if (mpdrv_work->reg[6] & 1) {
        return (-1);
    }
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(mpdrv_semaphore_error_message);
        return (-2);
    }
    return 0;
}

long mpdrv_frame_recv_post(void)
{
    mpdrv_work->received = 1;
    *mpdrv_command_lock = 0;
    return 0;
}

long mpdrv_frame_recv_main(void)
{
    Sint32 port;
    Sint32 socket;
    for (port = 0; port < 4; port++) {
        if (!mpdrv_work->enable[mpdrv_port_table[port]]) {
            continue;
        }
        mpdrv_check_port(port);
        for (socket = 0; socket < (24 / 4); socket++) {
            if (mpdrv_work->enable[(port * (24 / 4)) + socket]) {
                mpdrv_make_devicedata((port * (24 / 4)) + socket,
                                      port);
            }
        }
    }
    return 0;
}

long mpdrv_exit(void)
{
    Uint32 start = syTmrGetCount();
    while (mpdrv_work->reg[6] & 1) {
        if ((Sint32)syTmrDiffCount(start, syTmrGetCount()) > 100000) {
            break;
        }
    }
    mpdrv_work->reg[6] = 0;
    mpdrv_work->reg[5] = 0;
    mpdrv_work->reg[4] = 0;
    mpdrv_work->reg[35] = 0x6155404f;
    mpdrv_work->reg[32] = ((Uint32)(50000) << 16);
    mpdrv_work->reg[1] = 0x0cff0000;
    start = syTmrGetCount();
    while (mpdrv_work->reg[6] & 1) {
        if ((Sint32)syTmrDiffCount(start, syTmrGetCount()) > 17000) {
            break;
        }
    }
    return 0;
}

void mpdrv_dpf(const char *format, ...)
{
    va_list args;
    if (mpdrv_work->debugmode) {
        ((void)((args) = ((int)(((char *)&(format)) + (sizeof(format))) % 4U ? ((char *)&(format)) + (sizeof(format)) + (4U - ((sizeof(format)) % 4U)) : ((char *)&(format)) + (sizeof(format)))));
        vsprintf(mpdrv_debug_print_buffer, format, args);
        if (mpdrv_debug_print_callback != ((void *)0)) {
            mpdrv_debug_print_callback(mpdrv_debug_print_buffer);
        }
    }
}

sa2_c_maple_device_p1 mpdrv_get_device(long device)
{
    return &mpdrv_work->device[device];
}

const KDS_DEVICEINFO *mpdrv_get_deviceinfo(long device)
{
    return &mpdrv_work->info[device];
}

const KDS_PORT *mpdrv_get_portstatus(long port)
{
    return &mpdrv_work->port[port];
}

long mpdrv_stat(long device, long seqno)
{
    const struct maple_device *dev = mpdrv_get_device(device);
    if (dev->done_seq == seqno) {
        return 1;
    }
    return 0;
}

long mpdrv_ischanged(long device)
{
    const struct maple_device *dev = mpdrv_get_device(device);
    return dev->changed;
}

void mpdrv_recognize(long device)
{
    struct maple_device *dev = (struct maple_device *)mpdrv_get_device(device);
    dev->recognized = 1;
}

void mpdrv_timeout(long value)
{
    mpdrv_work->timeout = ((Uint32)(value) << 16);
}

long mpdrv_get_timeout(void)
{
    return (Uint16)(mpdrv_work->timeout >> 16);
}

void mpdrv_swapmode(long value)
{
    mpdrv_work->swapmode = value & 1;
}

long mpdrv_get_swapmode(void)
{
    return mpdrv_work->swapmode;
}

void mpdrv_nopcount(long value)
{
    mpdrv_work->nopcount = value;
}

long mpdrv_get_nopcount(void)
{
    return mpdrv_work->nopcount;
}

void mpdrv_speed(long value)
{
    mpdrv_work->speed = value;
}

long mpdrv_get_speed(void)
{
    return mpdrv_work->speed;
}

void mpdrv_get_version(long *major, long *minor)
{
    if (major != ((void *)0)) {
        *major = mpdrv_version_major;
    }
    if (minor != ((void *)0)) {
        *minor = mpdrv_version_minor;
    }
}

void mpdrv_debugmode(long value)
{
    mpdrv_work->debugmode = value;
}

long mpdrv_get_debugmode(void)
{
    return mpdrv_work->debugmode;
}

void mpdrv_dreqcount(long value)
{
    mpdrv_work->dreqcount = value;
}

long mpdrv_get_dreqcount(void)
{
    return mpdrv_work->dreqcount;
}

void mpdrv_optimize(long value)
{
    mpdrv_work->optimize = value;
    mpdrv_work->nops = value;
}

long maple_driver_get_nop_optimization(void)
{
    return mpdrv_work->nops;
}

void *maple_driver_read_work_10b0(void)
{
    return mpdrv_work->last_send;
}

void maple_driver_set_mode_seven(long value)
{
    mpdrv_work->rootplay = value;
}

long maple_driver_get_mode_seven(void)
{
    return mpdrv_work->rootplay;
}

void maple_driver_set_mode_eight(long value)
{
    mpdrv_work->gunmode = value;
}

long maple_driver_get_scan_port_mask(void)
{
    return mpdrv_work->active_gunmode;
}

void shinobi_mpdrv_autoflash(long value)
{
    mpdrv_work->autoflash = value;
}

long shinobi_mpdrv_get_autoflash(void)
{
    return mpdrv_work->autoflash;
}
