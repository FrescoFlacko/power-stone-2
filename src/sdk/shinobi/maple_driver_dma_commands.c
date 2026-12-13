/* @unit 0c2d9fd4-0c2db268 @data 0c3007bc-0c3007e8 @fill 00 */
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef int Int;
typedef float Float;
typedef long Bool;
typedef struct {
    unsigned char lmon;
    unsigned char lmold;
    unsigned char lmcon;
    unsigned char lmremv;
    Uint32 playcount;
} KDS_PORT;
typedef struct {
    unsigned char on;
    unsigned char old;
    unsigned char connect;
    unsigned char remove;
    unsigned char response;
    unsigned char dst_ap;
    unsigned char src_ap;
    unsigned char datasize;
    void *recvdata;
    long errcode;
    Uint32 reserved[2];
} KDS_DEVICE;
typedef struct {
    Uint32 function;
    unsigned char fd[3][4];
    unsigned char is_root;
    unsigned char area_code;
    unsigned char connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} KDS_DEVICEINFO;
typedef struct {
    Uint16 partition;
    Uint16 blocksize;
    Uint16 writecount;
    unsigned char direction;
    unsigned char normally;
} KDS_LCDINFO;
typedef struct {
    Uint16 partition;
    Uint16 blocksize;
    Uint16 writecount;
    Uint16 readcount;
    Uint16 removable;
    Uint16 reserved;
} KDS_STORAGEINFO;
typedef struct {
    unsigned char write_timer;
    unsigned char read_timer;
    unsigned char button;
    unsigned char alarm;
} KDS_TIMERINFO;
typedef struct {
    Uint32 button;
} KDS_CONTROLLERINFO;
typedef struct {
    Uint32 function;
} KDS_SIPINFO;
typedef struct {
    Uint32 button;
} KDS_GUNINFO;
typedef struct {
    Uint32 vn;
    Uint32 se;
} KDS_VIBRATIONINFO;
const KDS_DEVICEINFO *kdGetDeviceInfo(long device);
const KDS_DEVICE *kdGetDevice(long device);
long kdGetStatus(long device, long seqno);
long kdIsChanged(long device);
void kdRecognizeChanged(long device);
long kdSetGetMediaInfo(long device, long func, long pt);
long kdSetBlockRead(long device, long func, long pt, long phase,
                      long block);
long kdSetBlockWrite(long device, long func, long pt, long phase,
                       long block, const void *src, long size);
long kdSetGetLastError(long device, long func, long pt, long phase,
                         long block);
long kdSetUniCommand(long device, long func, char command,
                       const void *data, long words);
void kdSetHandler(Uint32 no, void (*handler)(void));
long kdDevGetControllerInfo(KDS_CONTROLLERINFO *sinfo,
                              const KDS_DEVICEINFO *info);
long kdDevGetLCDInfo(KDS_LCDINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetStorageInfo(KDS_STORAGEINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetTimerInfo(KDS_TIMERINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetSIPInfo(KDS_SIPINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetGunInfo(KDS_GUNINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetVibrationInfo(KDS_VIBRATIONINFO *sinfo,
                             const KDS_DEVICEINFO *info);
const unsigned char *kdDevGetFD(const KDS_DEVICEINFO *dev, Uint32 func);
typedef void (*KD_CALLBACK)(long device, long seqno, KDS_DEVICE *dev,
                            KDS_DEVICEINFO *info);
long kdSetBlockReadEx(long device, long func, long pt, long phase,
                        long block, KD_CALLBACK cbfunc);
long kdSetBlockWriteEx(long device, long func, long pt, long phase,
                         long block, const void *src, long size,
                         KD_CALLBACK cbfunc);
typedef struct {
    Uint32 send_count;
    Uint32 recv_count;
    Uint32 vbin_count;
    Uint32 dmaend_count;
    Uint32 cannot_send_count;
    Uint32 blocked_count;
    Uint32 total_vover_count;
    Uint32 error_count[4];
    Uint16 send_line[2];
    Uint16 recv_line[2];
    Uint16 vover_count[2];
} KDS_SYSTEMINFO;
long kdInitSystem(void *recvbuf, void *sendbuf);
long kdInitSystemEx(long *devmap, void **recvbuf, void *sendbuf,
                      long num);
void kdExitSystem(void);
const KDS_SYSTEMINFO *kdGetSystemInfo(void);
long kdSendFrame(void);
extern const long kdgGunModeTimeout;
long kdRecvFrame(void);
long kdSetDriverMode(long type, long mode);
long kdGetDriverMode(long type);
const KDS_PORT *kdGetPortStatus(long port);
void kdGetVersion(long *major, long *minor);
long kdSetDeviceRequest(long device);
long kdSetAllStatusRequest(long device);
long kdSetDeviceReset(long device);
long kdSetDeviceKill(long device);
long kdSetGetCondition(long device, long func);
long kdSetARControl(long device, const void *buf);
long kdSetFT4Control(long device, const void *buf);
long kdSetSetCondition(long device, long func, const void *buf,
                         long size);
long kdSetTransmitAgain(long device);
long kdSetResetPattern(long port);
long kdSetCallback(long device, KD_CALLBACK func, long seqno);
long kdSetGetCondition2(long device, long func, const void *data,
                          long words);
long kdSetGetCondition2Ex(long device, long func, const void *data,
                            long words, KD_CALLBACK cbfunc);
long kdSetCameraCommand(long device, const void *data);
long kdSetCameraCommandEx(long device, const void *data,
                            KD_CALLBACK cbfunc);
long kdSetUniCommandEx(long device, long func, char command,
                         const void *data, long words, KD_CALLBACK cbfunc);
long kdSetUniCommand2(long device, char command, const void *data,
                        long words, const void *extra, long extra_words);
long kdSetUniCommand2Ex(long device, char command, const void *data,
                          long words, const void *extra, long extra_words,
                          KD_CALLBACK cbfunc);
long kdSetDeviceRequestEx(long device, KD_CALLBACK cbfunc);
long kdSetAllStatusRequestEx(long device, KD_CALLBACK cbfunc);
long kdSetDeviceResetEx(long device, KD_CALLBACK cbfunc);
long kdSetDeviceKillEx(long device, KD_CALLBACK cbfunc);
long kdSetGetConditionEx(long device, long func, KD_CALLBACK cbfunc);
long kdSetGetMediaInfoEx(long device, long func, long pt,
                           KD_CALLBACK cbfunc);
long kdSetGetLastErrorEx(long device, long func, long pt, long phase,
                           long block, KD_CALLBACK cbfunc);
long kdSetARControlEx(long device, const void *buf, KD_CALLBACK cbfunc);
long kdSetFT4ControlEx(long device, const void *buf, KD_CALLBACK cbfunc);
long kdSetSetConditionEx(long device, long func, const void *buf,
                           long size, KD_CALLBACK cbfunc);
void kdSetGunCallback(long (*func)(void));
void kdSetGunTrigger(Uint32 port);
void kdGetGunPosition(long *x, long *y);
long kdGetGunLatchedPort(void);
struct maple_device {
    unsigned char on;
    unsigned char old;
    unsigned char connect;
    unsigned char remove;
    unsigned char command;
    unsigned char old_command;
    unsigned char queued;
    unsigned char sent;
    unsigned char response;
    unsigned char dst_ap;
    unsigned char src_ap;
    unsigned char datasize;
    unsigned char changed;
    unsigned char recognized;
    unsigned char unk_0e[2];
    void *recvdata;
    long errcode;
    long queued_seq;
    long sent_seq;
    long done_seq;
    Uint32 retries;
    unsigned char unk_28[4];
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
    long gunmode;
    long active_gunmode;
    unsigned char unk_fb4[8];
    long autoflash;
    long received;
    Uint32 sendbuf;
    Uint32 recvbuf;
    Uint32 *last_cmd;
    unsigned char unk_fd0[8];
    long last_cmd_words;
    long send_size;
    long next_seq;
    Uint32 tag_radr;
    Uint32 *recv_data[2][24];
    unsigned char *send_frame[2];
    void *last_send;
    long recv_side;
    long send_side;
    Uint32 tag_tout;
    long timeout;
    long swapmode;
    long debugmode;
    long nopcount;
    long speed;
    Uint32 tag_drqc;
    Uint32 dreqcount;
    Uint32 rootplay;
    long optimize;
    long nops;
    Bool recv_pending;
    Uint32 unk_10ec;
    Uint32 tag_func;
    volatile long *reg;
    Uint32 tag_end;
};
extern char *mpdrv_command_lock;
extern struct mp_context _mp_Context;
extern struct mp_context *mpdrv_work;
extern const unsigned char maple_device_addresses[24];
extern const long mpdrv_port_table[4];
extern const long _mp_MajorVersion;
extern const long _mp_MinorVersion;
long mpdrv_init(void *sendbuf, long send_bytes, void *recvbuf,
                  long recv_bytes);
long mpdrv_init_ex(long *devmap, void **recvbuf, void *sendbuf, long num);
long mpdrv_exit(void);
long mpdrv_frame_send(void);
long mpdrv_frame_recv_pre(void);
long mpdrv_frame_recv_main(void);
long mpdrv_frame_recv_post(void);
void mpdrv_timeout(long value);
void mpdrv_nopcount(long value);
void mpdrv_speed(long value);
void mpdrv_debugmode(long value);
void mpdrv_dreqcount(long value);
void mpdrv_optimize(long value);
void mpdrv_rootplay(long value);
void mpdrv_gunmode(long value);
void mpdrv_autoflash(long value);
long mpdrv_get_timeout(void);
long mpdrv_get_swapmode(void);
long mpdrv_get_nopcount(void);
long mpdrv_get_speed(void);
long mpdrv_get_debugmode(void);
long mpdrv_get_dreqcount(void);
long mpdrv_get_optimize(void);
long mpdrv_get_rootplay(void);
long mpdrv_get_gunmode(void);
long mpdrv_get_autoflash(void);
const KDS_DEVICEINFO *mpdrv_get_deviceinfo(long device);
const KDS_PORT *mpdrv_get_portstatus(long port);
long mpdrv_stat(long device, long seqno);
long mpdrv_ischanged(long device);
void mpdrv_recognize(long device);
void mpdrv_get_version(long *major, long *minor);
void mpdrv_init_globals(void);
long mpdrv_insertnop(long count);
long mpdrv_set_end_ns(void);
long mpdrv_check_port(long port);
long mpdrv_make_devicedata(long device, long port);
void *maple_dma_physical_address(void *addr);
void mpdrv_dpf(const char *format, ...);
long mpdrv_swaplong(Uint32 *words, long count);
void mpdrv_swapmode(long value);
long mpdrv_setcmd(long device, unsigned char command, const void *data,
                    long count, const void *extra, long extra_count);
long mpdrv_setcmd_force(long device, unsigned char command, const void *data,
                          long count, const void *extra, long extra_count);
long mpdrv_set_dreq(long device);
long mpdrv_set_allstatreq(long device);
long mpdrv_set_dreset(long device);
long mpdrv_set_dkill(long device);
long mpdrv_set_getcond(long device, long func);
long mpdrv_set_getminfo(long device, long func, long pt);
long mpdrv_set_bread(long device, long func, long pt, long phase,
                       long block);
long mpdrv_set_bwrite(long device, long func, long pt, long phase,
                        long block, const void *src, long size);
long mpdrv_set_getlerr(long device, long func, long pt, long phase,
                         long block);
long mpdrv_set_arctrl(long device, const void *buf);
long mpdrv_set_ft4ctrl(long device, const void *buf);
long mpdrv_set_setcond(long device, long func, const void *buf,
                         long size);
long mpdrv_set_transagain(long device);
long mpdrv_set_dreq_ns(long device);
long mpdrv_set_allstatreq_ns(long device);
long mpdrv_set_dreset_ns(long device);
long mpdrv_set_dkill_ns(long device);
long mpdrv_set_getcond_ns(long device, long func);
long mpdrv_set_getminfo_ns(long device, long func, long pt);
long mpdrv_set_bread_ns(long device, long func, long pt, long phase,
                          long block);
long mpdrv_set_bwrite_ns(long device, long func, long pt, long phase,
                           long block, const void *src, long size);
long mpdrv_set_getlerr_ns(long device, long func, long pt, long phase,
                            long block);
long mpdrv_set_arctrl_ns(long device, const void *buf);
long mpdrv_set_ft4ctrl_ns(long device, const void *buf);
long mpdrv_set_setcond_ns(long device, long func, const void *buf,
                            long size);
long mpdrv_set_hreset(long port);
long mpdrv_set_getcond2(long device, long func, const void *data,
                          long words);
long mpdrv_set_getcond2_ns(long device, long func, const void *data,
                             long words);
long mpdrv_set_cameracommand(long device, const void *data);
long mpdrv_set_cameracommand_ns(long device, const void *data);
long mpdrv_set_unicommand(long device, long func, unsigned char command,
                            const void *data, long words);
long mpdrv_set_unicommand_ns(long device, long func, unsigned char command,
                               const void *data, long words);
long mpdrv_set_unicommand2(long device, unsigned char command, const void *data,
                             long words, const void *extra,
                             long extra_words);
long mpdrv_set_unicommand2_ns(long device, unsigned char command, const void *data,
                                long words, const void *extra,
                                long extra_words);
extern unsigned char maple_expansion_direction[];

long mpdrv_hreset(long port);
long mpdrv_sdckbenable(long port);
long mpdrv_sdckbdisable(long port);
long mpdrv_set_transagain_ns(long device);
long mpdrv_set_hreset_ns(long port);
long mpdrv_set_end(void);
long mpdrv_memset_l(void *record, long value, long count);
void *maple_dma_logical_address(void *addr);
long maple_update_root(long port, KDS_DEVICEINFO *info,
                                struct maple_device *dev, Uint32 *response);
long maple_update_expansion(unsigned char socket_bit, KDS_PORT *state,
                                     KDS_DEVICEINFO *info,
                                     struct maple_device *dev,
                                     Uint32 *response);
long maple_read_device_info(KDS_DEVICEINFO *info, struct maple_device *dev,
                              Uint32 *response);
long maple_clear_device_info(KDS_DEVICEINFO *info);
void maple_bind_registers(void);
void mpdrv_init_globals(void)
{
    long i;
    mpdrv_work->recv_side = 0;
    mpdrv_work->send_side = 0;
    for (i = 0; i < 24; i++) {
        mpdrv_work->recv_data[0][i] =
            (Uint32 *)(mpdrv_work->recvbuf + (i * 0x400));
        mpdrv_work->recv_data[1][i] = (Uint32 *)(mpdrv_work->recvbuf + ((i + 24) *
                                                          0x400));
    }
    mpdrv_work->send_frame[0] = (unsigned char *)mpdrv_work->sendbuf;
    mpdrv_work->send_frame[1] = (unsigned char *)(mpdrv_work->sendbuf + 0x3000);
    mpdrv_work->last_cmd = (Uint32 *)mpdrv_work->send_frame[0];
    mpdrv_memset_l(mpdrv_work->port, 0, (sizeof(mpdrv_work->port) / 4));
    mpdrv_memset_l(mpdrv_work->device, 0, (sizeof(mpdrv_work->device) / 4));
    for (i = 0; i < 24; i++) {
        maple_clear_device_info(&mpdrv_work->info[i]);
    }
    for (i = 0; i < 24; i++) {
        mpdrv_work->enable[i] = 0;
    }
    {
        char port_bits[4] = {1, 2, 4, 8};
        char ports;
        long port;
        long socket;
        if (((*(volatile long *)0xa05f689c) & 0xff) <= 1) {
            ports = ((1 << (3)) - 1);
        } else {
            ports = ((1 << (4)) - 1);
        }
        for (port = 0; port < 4; port++) {
            if (port_bits[port] & ports) {
                mpdrv_work->enable[port * (24 / 4)] = 'R';
                for (socket = 0; socket < (24 / 4) - 1; socket++) {
                    mpdrv_work->enable[(port * (24 / 4)) + 1 + socket] =
                        'E';
                }
            }
        }
    }
    mpdrv_work->timeout = (long)((Uint32)(50000) << 16);
    mpdrv_work->send_size = 0;
    mpdrv_work->last_cmd_words = 0;
    mpdrv_work->next_seq = 1;
    mpdrv_work->debugmode = 0;
    mpdrv_work->unk_10ec = 0;
    mpdrv_work->recv_pending = 0;
    mpdrv_work->nopcount = 5;
    mpdrv_work->speed = 0;
    mpdrv_work->dreqcount = 10;
    mpdrv_work->rootplay = 5;
    mpdrv_work->optimize = 0;
    mpdrv_work->nops = 0;
    mpdrv_work->gunmode = 0;
    mpdrv_work->active_gunmode = 0;
    mpdrv_work->autoflash = 0;
    mpdrv_work->tag_port = 0x54524f50;
    mpdrv_work->tag_dev = 0x20564544;
    mpdrv_work->tag_info = 0x4f464e49;
    mpdrv_work->tag_enbl = 0x4c424e45;
    mpdrv_work->tag_stat = 0x54415453;
    mpdrv_work->tag_radr = 0x52444152;
    mpdrv_work->tag_tout = 0x54554f54;
    mpdrv_work->tag_drqc = 0x43515244;
    mpdrv_work->tag_func = 0x434e5546;
    mpdrv_work->tag_end = 0x20444e45;
    mpdrv_swapmode(0);
    maple_bind_registers();
}
static const char maple_semaphore_error[] = "***FATAL ERROR:Cannot get semaphore!\n";

long mpdrv_insertnop(long count)
{
    long i;
    Uint32 *word;
    mpdrv_work->last_cmd += mpdrv_work->last_cmd_words;
    word = mpdrv_work->last_cmd;
    for (i = 0; i < count; i++) {
        *word++ = (7 << 8);
    }
    mpdrv_work->last_cmd_words = count;
    mpdrv_work->send_size += count * 4;
    return 0;
}
long mpdrv_setcmd(long device, unsigned char command, const void *data,
                    long count, const void *extra, long extra_count)
{
    long i;
    long total;
    long length;
    long device_port;
    long last_port;
    Uint32 words;
    unsigned char address;
    unsigned char origin;
    Uint32 *word;
    const long *from;
    const char *bytes;
    struct mp_context *context;
    if (mpdrv_work->device[device].queued) {
        return -1;
    }
    mpdrv_work->device[device].queued = command;
    total = count + extra_count;
    words = total + (Uint32)3;
    length = words;
    address = maple_device_addresses[device];
    origin = address & 0xc0;
    device_port = origin >> 6 & 3;
    context = mpdrv_work;
    if (mpdrv_work->nopcount > 0 && context->last_cmd_words > 0) {
        last_port =
            (Sint16)(*context->last_cmd >> 16) & 3;
        if (device_port == last_port) {
            mpdrv_insertnop(context->nopcount);
        }
    }
    mpdrv_work->last_cmd += mpdrv_work->last_cmd_words;
    word = mpdrv_work->last_cmd;
    *word++ = ((device_port) << 16) | (unsigned char)total;
    *word++ = (Uint32)maple_dma_physical_address(mpdrv_work->recv_data[mpdrv_work->recv_side][device]);
    from = data;
    if (mpdrv_work->swapmode == 1) {
        *word++ = ((((command) << 24) & 0xff000000) | (((address) << 16) & 0xff0000) | (((origin) << 8) & 0xff00) | ((total) & 0xff));
        for (i = 0; i < count; i++) {
            *word++ = *from++;
        }
    } else {
        *word++ = ((((total) << 24) & 0xff000000) | (((origin) << 16) & 0xff0000) | (((address) << 8) & 0xff00) | ((command) & 0xff));
        for (i = 0; i < count; i++) {
            *word = ((((*from) << 24) & 0xff000000) | (((*from) << 8) & 0xff0000) | (((*from) >> 8) & 0xff00) | (((*from) >> 24) & 0xff));
            word++;
            from++;
        }
    }
    if (mpdrv_work->swapmode == 1) {
        bytes = extra;
        for (i = 0; i < extra_count; i++) {
            *word++ = ((((bytes[0]) << 24) & 0xff000000) | (((bytes[1]) << 16) & 0xff0000) | (((bytes[2]) << 8) & 0xff00) | ((bytes[3]) & 0xff));
            bytes += 4;
        }
    } else {
        from = extra;
        for (i = 0; i < extra_count; i++) {
            *word++ = *from++;
        }
    }
    mpdrv_work->last_cmd_words = length;
    mpdrv_work->send_size += length * 4;
    mpdrv_work->device[device].queued_seq = mpdrv_work->next_seq++;
    mpdrv_work->next_seq &= 0x7fffffff;
    if (mpdrv_work->next_seq == 0) {
        mpdrv_work->next_seq = 1;
    }
    return mpdrv_work->device[device].queued_seq;
}
long mpdrv_setcmd_force(long device, unsigned char command, const void *data,
                          long count, const void *extra, long extra_count)
{
    long i;
    long total;
    long length;
    long device_port;
    long last_port;
    Uint32 words;
    unsigned char address;
    unsigned char origin;
    Uint32 *word;
    const long *from;
    const char *bytes;
    total = count + extra_count;
    words = total + (Uint32)3;
    length = words;
    address = maple_device_addresses[device];
    origin = address & 0xc0;
    device_port = origin >> 6 & 3;
    if (mpdrv_work->nopcount > 0 && mpdrv_work->last_cmd_words > 0) {
        last_port = (Sint16)(*mpdrv_work->last_cmd >> 16) & 3;
        if (device_port == last_port) {
            mpdrv_insertnop(mpdrv_work->nopcount);
        }
    }
    mpdrv_work->last_cmd += mpdrv_work->last_cmd_words;
    word = mpdrv_work->last_cmd;
    *word++ = ((device_port) << 16) | (unsigned char)total;
    *word++ = (Uint32)maple_dma_physical_address(mpdrv_work->recv_data[mpdrv_work->recv_side][device]);
    from = data;
    if (mpdrv_work->swapmode == 1) {
        *word++ = ((((command) << 24) & 0xff000000) | (((address) << 16) & 0xff0000) | (((origin) << 8) & 0xff00) | ((total) & 0xff));
        for (i = 0; i < count; i++) {
            *word++ = *from++;
        }
    } else {
        *word++ = ((((total) << 24) & 0xff000000) | (((origin) << 16) & 0xff0000) | (((address) << 8) & 0xff00) | ((command) & 0xff));
        for (i = 0; i < count; i++) {
            *word = ((((*from) << 24) & 0xff000000) | (((*from) << 8) & 0xff0000) | (((*from) >> 8) & 0xff00) | (((*from) >> 24) & 0xff));
            word++;
            from++;
        }
    }
    if (mpdrv_work->swapmode == 1) {
        bytes = extra;
        for (i = 0; i < extra_count; i++) {
            *word++ = ((((bytes[0]) << 24) & 0xff000000) | (((bytes[1]) << 16) & 0xff0000) | (((bytes[2]) << 8) & 0xff00) | ((bytes[3]) & 0xff));
            bytes += 4;
        }
    } else {
        from = extra;
        for (i = 0; i < extra_count; i++) {
            *word++ = *from++;
        }
    }
    mpdrv_work->last_cmd_words = length;
    mpdrv_work->send_size += length * 4;
    return 0;
}
long mpdrv_hreset(long port)
{
    Uint32 *word;
    mpdrv_work->last_cmd += mpdrv_work->last_cmd_words;
    word = mpdrv_work->last_cmd;
    *word = ((port) << 16) | (3 << 8);
    mpdrv_work->last_cmd_words = 1;
    mpdrv_work->send_size += 4;
    return 0;
}
long mpdrv_sdckbenable(long port)
{
    Uint32 *word;
    mpdrv_work->last_cmd += mpdrv_work->last_cmd_words;
    word = mpdrv_work->last_cmd;
    *word = ((port) << 16) | (2 << 8);
    mpdrv_work->last_cmd_words = 1;
    mpdrv_work->send_size += 4;
    return 0;
}
long mpdrv_sdckbdisable(long port)
{
    Uint32 *word;
    mpdrv_work->last_cmd += mpdrv_work->last_cmd_words;
    word = mpdrv_work->last_cmd;
    *word = ((port) << 16) | (4 << 8);
    mpdrv_work->last_cmd_words = 1;
    mpdrv_work->send_size += 4;
    return 0;
}
long mpdrv_check_port(long port)
{
    KDS_PORT *state = &mpdrv_work->port[port];
    Uint32 *response;
    Uint32 head;
    long result;
    unsigned char lmon;
    unsigned char *bytes;
    response = mpdrv_work->recv_data[1 - mpdrv_work->recv_side][mpdrv_port_table[port]];
    head = *response;
    switch (head) {
    case 0xffffffff:
    case 0xffffff00:
        state->playcount++;
        if (state->playcount > mpdrv_work->rootplay) {
            lmon = 0;
            result = -1;
        } else {
            return 0;
        }
        break;
    default:
        if (mpdrv_work->swapmode == 1) {
            bytes = (unsigned char *)&head + 1;
        } else {
            bytes = (unsigned char *)&head + 2;
        }
        lmon = *bytes;
        state->playcount = 0;
        result = 0;
        break;
    }
    state->lmold = state->lmon;
    state->lmon = lmon;
    state->lmcon = (state->lmold ^ state->lmon) & state->lmon;
    state->lmremv = ~state->lmon & (state->lmold ^ state->lmon);
    return result;
}
long mpdrv_make_devicedata(long device, long port)
{
    KDS_PORT *state = &mpdrv_work->port[port];
    struct maple_device *dev = &mpdrv_work->device[device];
    KDS_DEVICEINFO *info = &mpdrv_work->info[device];
    Uint32 *response = mpdrv_work->recv_data[1 - mpdrv_work->recv_side][device];
    unsigned char socket_bit;
    long result;
    dev->old = dev->on;
    dev->old_command = dev->command;
    if (dev->sent_seq) {
        dev->done_seq = dev->sent_seq;
        dev->sent_seq = 0;
    }
    socket_bit = maple_device_addresses[device] & 0x1f;
    if (socket_bit) {
        result = maple_update_expansion(socket_bit, state, info, dev, response);
    } else {
        result = maple_update_root(port, info, dev, response);
    }
    if (dev->sent != 0) {
        dev->recvdata = mpdrv_work->recv_data[1 - mpdrv_work->recv_side][device];
    }
    if (dev->recognized) {
        dev->changed = 0;
        dev->recognized = 0;
    }
    dev->changed |= dev->connect;
    dev->changed |= dev->remove;
    return result;
}
long maple_decide_presence(dev)
struct maple_device *dev;
{
    if (dev->sent == 1) {
        if (dev->response == 0x05) {
            dev->on = 1;
        } else {
            dev->on = 0;
        }
    } else {
        switch (dev->response) {
        case 0xff:
        case 0:
            dev->on = 0;
            break;
        default:
            dev->on = 1;
            break;
        }
    }
    return 0;
}
long maple_read_response(struct maple_device *dev, Uint32 *response)
{
    Uint32 head = *response++;
    unsigned char *bytes;
    if (mpdrv_work->swapmode == 1) {
        bytes = (unsigned char *)&head;
        dev->datasize = *bytes++;
        dev->src_ap = *bytes++;
        dev->dst_ap = *bytes++;
        dev->response = *bytes;
    } else {
        bytes = (unsigned char *)&head;
        dev->response = *bytes++;
        dev->dst_ap = *bytes++;
        dev->src_ap = *bytes++;
        dev->datasize = *bytes;
    }
    if (dev->response == 0xff) {
        dev->errcode = -1;
    } else if (dev->response < 0xe0) {
        dev->errcode = 0;
    } else {
        dev->errcode = *response;
    }
    return 0;
}
long maple_update_root(long port, KDS_DEVICEINFO *info,
                                struct maple_device *dev, Uint32 *response)
{
    maple_read_response(dev, response);
    /* The original caller loads the response into R5. The callee only reads R4. */
    maple_decide_presence(dev, response);
    dev->connect = (dev->old ^ dev->on) & dev->on;
    dev->remove = ~dev->on & (dev->old ^ dev->on);
    if (mpdrv_work->swapmode == 1) {
        if (dev->response != 0xff && dev->response != 0) {
            mpdrv_swaplong(response, (unsigned char)*response + 1);
        }
    }
    if (dev->on) {
        dev->command = 9;
    } else {
        dev->command = 1;
    }
    if (dev->remove) {
    }
    if (dev->connect) {
        info->is_root = 1;
        maple_read_device_info(info, dev, response);
    }
    if (dev->remove) {
        maple_clear_device_info(info);
    }
    return 0;
}
long maple_update_expansion(unsigned char socket_bit, KDS_PORT *state,
                                     KDS_DEVICEINFO *info,
                                     struct maple_device *dev, Uint32 *response)
{
    maple_read_response(dev, response);
    dev->connect = 0;
    dev->remove = 0;
    if (state->lmcon & socket_bit) {
        dev->command = 1;
        dev->on = 0;
        dev->retries++;
    }
    if (state->lmremv & socket_bit) {
        dev->command = 4;
        dev->on = 0;
        dev->remove = 1;
        dev->retries = 0;
    } else {
    }
    if (state->lmon & socket_bit) {
        if (dev->sent == 0) {
            if (dev->on) {
                dev->command = 0;
            }
        } else if (dev->sent == 1) {
            if (dev->response == 0x05) {
                dev->connect = 1;
                dev->on = 1;
                dev->command = 0;
            } else {
                dev->retries++;
                if (dev->retries > mpdrv_work->dreqcount) {
                    dev->on = 0;
                    dev->command = 0xff;
                    dev->retries = 0;
                } else {
                    dev->command = 1;
                }
            }
        } else if (dev->sent == 4) {
            dev->remove = 1;
            dev->on = 0;
            dev->command = 0xff;
            dev->retries = 0;
        } else if (dev->sent) {
            dev->command = 0;
        }
    } else {
        dev->command = 0xff;
        dev->on = 0;
    }
    if (dev->on && dev->sent) {
        if (mpdrv_work->swapmode == 1) {
            if (*response != 0xffffffff && *response != 0xffffff00) {
                mpdrv_swaplong(response, (unsigned char)*response + 1);
            }
        }
    }
    if (dev->connect) {
        info->is_root = 0;
        maple_read_device_info(info, dev, response);
    }
    if (dev->remove) {
        info->is_root = 0;
        maple_clear_device_info(info);
    }
    return 0;
}
long maple_read_device_info(KDS_DEVICEINFO *info, struct maple_device *dev,
                              Uint32 *response)
{
    unsigned char *from;
    char zero = 0;
    unsigned char *to;
    response++;
    from = (unsigned char *)response;
    info->function = ((((from[0]) << 24) & 0xff000000) | (((from[1]) << 16) & 0xff0000) | (((from[2]) << 8) & 0xff00) | ((from[3]) & 0xff));
    from += 4;
    for (to = info->fd[0]; to < &info->fd[0][4]; to++) {
        *to = *from++;
    }
    for (to = info->fd[1]; to < &info->fd[1][4]; to++) {
        *to = *from++;
    }
    for (to = info->fd[2]; to < &info->fd[2][4]; to++) {
        *to = *from++;
    }
    info->area_code = *from++;
    if (info->is_root) {
        info->connector_dir[0] = *from & 3;
        info->connector_dir[1] =
            *from >> 2 & 3;
    } else {
        info->connector_dir[0] =
            maple_expansion_direction[*from & 0x0f];
        ((char *)info->connector_dir)[1] = zero;
    }
    if (mpdrv_work->swapmode == 1) {
        for (to = (unsigned char *)info->product_name;
             to < (unsigned char *)&info->product_name[30 + 1]; to++) {
            *to = *from++;
        }
    } else {
        from++;
        for (to = (unsigned char *)info->product_name;
             to < (unsigned char *)&info->product_name[30]; to++) {
            *to = *from++;
        }
        info->product_name[30] = zero;
    }
    info->product_name[31] = zero;
    for (to = (unsigned char *)info->license;
         to < (unsigned char *)&info->license[60]; to++) {
        *to = *from++;
    }
    info->license[60] = zero;
    info->stdby_pow = from[0] | from[1] << 8;
    info->max_pow = from[2] | from[3] << 8;
    return 0;
}
long maple_clear_device_info(KDS_DEVICEINFO *info)
{
    long i;
    mpdrv_memset_l(info, 0, (sizeof(*info) / 4));
    info->product_name[0] = '(';
    info->product_name[1] = 'n';
    info->product_name[2] = 'o';
    info->product_name[3] = 'n';
    info->product_name[4] = 'e';
    info->product_name[5] = ')';
    for (i = 6; i < 31; i++) {
        info->product_name[i] = ' ';
    }
    info->product_name[31] = 0;
    return 0;
}
long mpdrv_set_getcond(long device, long func)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_getcond_ns(device, func);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_getcond_ns(long device, long func)
{
    long function_word = func;
    return mpdrv_setcmd(device, 9, &function_word, 1, ((void *)0), 0);
}
long mpdrv_set_dreq(long device)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_dreq_ns(device);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_dreq_ns(long device)
{
    return mpdrv_setcmd(device, 1, ((void *)0), 0, ((void *)0), 0);
}
long mpdrv_set_dkill(long device)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_dkill_ns(device);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_dkill_ns(long device)
{
    return mpdrv_setcmd(device, 4, ((void *)0), 0, ((void *)0), 0);
}
long mpdrv_set_dreset(long device)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_dreset_ns(device);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_dreset_ns(long device)
{
    return mpdrv_setcmd(device, 3, ((void *)0), 0, ((void *)0), 0);
}
long mpdrv_set_allstatreq(long device)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_allstatreq_ns(device);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_allstatreq_ns(long device)
{
    return mpdrv_setcmd(device, 2, ((void *)0), 0, ((void *)0), 0);
}
long mpdrv_set_getminfo(long device, long func, long pt)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_getminfo_ns(device, func, pt);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_getminfo_ns(long device, long func, long pt)
{
    long words[2];
    words[0] = func;
    words[1] = pt << 24;
    return mpdrv_setcmd(device, 10, words, 2, ((void *)0), 0);
}
long mpdrv_set_bread(long device, long func, long pt, long phase,
                       long block)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_bread_ns(device, func, pt, phase, block);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_bread_ns(long device, long func, long pt, long phase,
                          long block)
{
    long words[2];
    words[0] = func;
    words[1] = pt << 24 | phase << 16 | block;
    return mpdrv_setcmd(device, 11, words, 2, ((void *)0), 0);
}
long mpdrv_set_bwrite(long device, long func, long pt, long phase,
                        long block, const void *src, long size)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_bwrite_ns(device, func, pt, phase, block, src, size);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_bwrite_ns(long device, long func, long pt, long phase,
                           long block, const void *src, long size)
{
    long words[2];
    words[0] = func;
    words[1] = pt << 24 | phase << 16 | block;
    return mpdrv_setcmd(device, 12, words, 2, src, size);
}
long mpdrv_set_getlerr(long device, long func, long pt, long phase,
                         long block)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_getlerr_ns(device, func, pt, phase, block);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_getlerr_ns(long device, long func, long pt, long phase,
                            long block)
{
    long words[2];
    words[0] = func;
    words[1] = pt << 24 | phase << 16 | block;
    return mpdrv_setcmd(device, 13, words, 2, ((void *)0), 0);
}
long mpdrv_set_transagain(long device)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_transagain_ns(device);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_transagain_ns(long device)
{
    return mpdrv_setcmd(device, 0xfc, ((void *)0), 0, ((void *)0), 0);
}
long mpdrv_set_arctrl(long device, const void *buf)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_arctrl_ns(device, buf);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_arctrl_ns(long device, const void *buf)
{
    long func = 0x00000020;
    return mpdrv_setcmd(device, 16, &func, 1, buf, 1);
}
long mpdrv_set_ft4ctrl(long device, const void *buf)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_ft4ctrl_ns(device, buf);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_ft4ctrl_ns(long device, const void *buf)
{
    long func = 0x00000010;
    return mpdrv_setcmd(device, 15, &func, 1, buf, 1);
}
long mpdrv_set_setcond(long device, long func, const void *buf,
                         long size)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_setcond_ns(device, func, buf, size);
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_setcond_ns(long device, long func, const void *buf,
                            long size)
{
    long function_word = func;
    return mpdrv_setcmd(device, 14, &function_word, 1, buf,
                        size);
}
long mpdrv_set_hreset(long port)
{
    return mpdrv_set_hreset_ns(port);
}
long mpdrv_set_hreset_ns(long port)
{
    return mpdrv_hreset(port);
}
long mpdrv_set_end(void)
{
    long result;
    if (!_builtin_tas(mpdrv_command_lock)) {
        mpdrv_dpf(maple_semaphore_error);
        return (-2);
    }
    result = mpdrv_set_end_ns();
    *mpdrv_command_lock = 0;
    return result;
}
long mpdrv_set_end_ns(void)
{
    Uint32 *word = mpdrv_work->last_cmd;
    *word |= 0x80000000;
    return 0;
}
long mpdrv_memset_l(void *record, long value, long count)
{
    long i;
    long *p;
    for (i = 0, p = record; i < count; i++) {
        *p++ = value;
    }
    return count;
}
void *maple_dma_physical_address(void *addr)
{
    return (void *)((Uint32)addr & 0x0fffffff);
}
void *maple_dma_logical_address(void *addr)
{
    return addr;
}
void maple_bind_registers(void)
{
    mpdrv_work->reg = ((volatile long *)0xa05f6c00);
}
