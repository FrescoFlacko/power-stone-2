/* @unit 0c2db30c-0c2db8cc @fill 00 */
typedef int Int;
typedef float Float;
typedef struct {
    unsigned char lmon;
    unsigned char lmold;
    unsigned char lmcon;
    unsigned char lmremv;
    unsigned long playcount;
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
    unsigned long reserved[2];
} KDS_DEVICE;
typedef struct {
    unsigned long function;
    unsigned char fd[3][4];
    unsigned char is_root;
    unsigned char area_code;
    unsigned char connector_dir[2];
    char product_name[32];
    char license[64];
    unsigned short stdby_pow;
    unsigned short max_pow;
} KDS_DEVICEINFO;
typedef struct {
    unsigned short partition;
    unsigned short blocksize;
    unsigned short writecount;
    unsigned char direction;
    unsigned char normally;
} KDS_LCDINFO;
typedef struct {
    unsigned short partition;
    unsigned short blocksize;
    unsigned short writecount;
    unsigned short readcount;
    unsigned short removable;
    unsigned short reserved;
} KDS_STORAGEINFO;
typedef struct {
    unsigned char write_timer;
    unsigned char read_timer;
    unsigned char button;
    unsigned char alarm;
} KDS_TIMERINFO;
typedef struct {
    unsigned long button;
} KDS_CONTROLLERINFO;
typedef struct {
    unsigned long function;
} KDS_SIPINFO;
typedef struct {
    unsigned long button;
} KDS_GUNINFO;
typedef struct {
    unsigned long vn;
    unsigned long se;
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
void kdSetHandler(unsigned long no, void (*handler)(void));
long kdDevGetControllerInfo(KDS_CONTROLLERINFO *sinfo,
                              const KDS_DEVICEINFO *info);
long kdDevGetLCDInfo(KDS_LCDINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetStorageInfo(KDS_STORAGEINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetTimerInfo(KDS_TIMERINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetSIPInfo(KDS_SIPINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetGunInfo(KDS_GUNINFO *sinfo, const KDS_DEVICEINFO *info);
long kdDevGetVibrationInfo(KDS_VIBRATIONINFO *sinfo,
                             const KDS_DEVICEINFO *info);
const unsigned char *kdDevGetFD(const KDS_DEVICEINFO *dev, unsigned long func);
typedef void (*KD_CALLBACK)(long device, long seqno, KDS_DEVICE *dev,
                            KDS_DEVICEINFO *info);
long kdSetBlockReadEx(long device, long func, long pt, long phase,
                        long block, KD_CALLBACK cbfunc);
long kdSetBlockWriteEx(long device, long func, long pt, long phase,
                         long block, const void *src, long size,
                         KD_CALLBACK cbfunc);
typedef struct {
    unsigned long send_count;
    unsigned long recv_count;
    unsigned long vbin_count;
    unsigned long dmaend_count;
    unsigned long cannot_send_count;
    unsigned long blocked_count;
    unsigned long total_vover_count;
    unsigned long error_count[4];
    unsigned short send_line[2];
    unsigned short recv_line[2];
    unsigned short vover_count[2];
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
void kdSetGunTrigger(unsigned long port);
void kdGetGunPosition(long *x, long *y);
long kdGetGunLatchedPort(void);
typedef struct {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char dayofweek;
} BUS_TIME;
typedef struct {
    char vms_comment[18];
    char btr_comment[34];
    unsigned char game_name[16];
    void *icon_palette;
    void *icon_data;
    unsigned short icon_num;
    unsigned short icon_speed;
    void *visual_data;
    unsigned short visual_type;
    unsigned short reserved;
    void *save_data;
    unsigned long save_size;
} BUS_BACKUPFILEHEADER;
long buMakeBackupFileImage(void *buffer, const BUS_BACKUPFILEHEADER *header);
long buCalcBackupFileSize(unsigned long icon_num, unsigned long visual_type,
                            unsigned long save_size);
long buAnalyzeBackupFileImage(BUS_BACKUPFILEHEADER *header, void *buffer);
unsigned short buCalcCRC(const void *buffer, unsigned long size);
typedef struct {
    unsigned char volume[32];
    unsigned short total_blocks;
    unsigned short total_user_blocks;
    unsigned short free_blocks;
    unsigned short free_user_blocks;
    unsigned short total_exe_blocks;
    unsigned short free_exe_blocks;
    unsigned short block_size;
    unsigned short icon_no;
    BUS_TIME time;
} BUS_DISKINFO;
typedef struct {
    unsigned long filesize;
    unsigned short blocks;
    unsigned char type;
    unsigned char copyflag;
    unsigned short headerofs;
    BUS_TIME time;
} BUS_FILEINFO;
typedef long (*BU_COMPLETECALLBACK)(long drive, long operation,
                                      long result, unsigned long argument);
typedef long (*BU_PROGRESSCALLBACK)(long drive, long operation,
                                      long done, long total);
long buInit(long capacity, long drives, void *workspace,
              void (*initialized)(void));
long buExit(void);
long buExitForce(void);
void buExecServer(void);
void buSetCompleteCallback(BU_COMPLETECALLBACK callback);
void buSetProgressCallback(BU_PROGRESSCALLBACK callback);
void buSetCallbackParam(unsigned long argument);
unsigned long buGetVersion(void);
long buIsReady(long drive);
long is_multi_bank(long drive);
long buMount(long drive);
long buRemount(long drive);
long buFormatDisk(long drive, const unsigned char *label, long icon,
                    const BUS_TIME *time, unsigned long flags);
long buDeleteFile(long drive, const char *name);
long buDeleteFileEx(long drive, const char **names, long count);
long buSetFileAttr(long drive, const char *name, unsigned short header, unsigned char copy);
long buRenameFile(long drive, const char *name, const char *new_name);
long buDefragDisk(long drive, void *workspace);
long buLoadFile(long drive, const char *name, void *buffer, unsigned long blocks);
long buSaveFile(long drive, const char *name, const void *buffer,
                  unsigned long blocks, BUS_TIME *time, unsigned long flags);
long buSaveExecFile(long drive, const char *name, const void *buffer,
                      unsigned long blocks, BUS_TIME *time, unsigned long flags);
long buLoadFileEx(long drive, const char *name, void *buffer, unsigned long first,
                    unsigned long blocks);
long buRewriteExecFile(long drive, const char *name, const void *buffer,
                         unsigned long first, unsigned long blocks);
long buRewriteFile(long drive, const char *name, const void *buffer,
                     unsigned long first, unsigned long blocks);
long buGetBankInfo(long drive, long *current, long *locked);
long buChangeBank(long drive, long bank);
long buLockBank(long drive, long locked);
long buMountDisk(long drive, void *workspace, long size);
long buUnmount(long drive);
long buUnmountDisk(long drive);
long buIsFormat(long drive);
long buGetDiskInfo(long drive, BUS_DISKINFO *info);
long buGetDiskFree(long drive, long kind);
long buFindFirstFile(long drive, char *name);
long buFindNextFile(long drive, char *name);
long buFindFirstFileEx(long drive, char *name, BUS_FILEINFO *info);
long buFindNextFileEx(long drive, char *name, BUS_FILEINFO *info);
long buFindExecFile(long drive, char *name);
long buIsExistFile(long drive, const char *name);
long buGetFileInfo(long drive, const char *name, BUS_FILEINFO *info);
long buGetFileSize(long drive, const char *name);
long buStat(long drive);
long buGetLastError(long drive);
void buSetPrintFunc(void (*print)(const char *message));
void buSetRetryCount(long count);
typedef struct {
    long last_block;
    long partition;
    long system_block;
    long fat_block;
    long fat_blocks;
    long directory_block;
    long directory_blocks;
    long extra_block;
    long extra_blocks;
    long icon;
    long sort;
    long last_byte;
    long user_blocks;
    long exec_block;
    long exec_blocks;
    long read_count;
    long write_count;
    long read_bytes;
    long write_bytes;
} VMS_MEDIA;
typedef struct {
    long byte_order;
    long cache_class;
    long separate_workspaces;
    unsigned short (*read_word)(void *buffer, long offset);
    void (*write_word)(void *buffer, long offset, unsigned short value);
} VMS_CONTEXT;
extern VMS_CONTEXT buVmsContext;
extern VMS_CONTEXT *vmsfs_control;
typedef struct bu_file {
    char open;
    unsigned char copy;
    unsigned short header;
    long mode;
    long type;
    long index;
    char name[16];
    unsigned char time[8];
    long drive;
    long directory_slot;
    long written_blocks;
    long remaining_blocks;
    long first_block;
    long previous_block;
    long next_block;
    long unk_44;
} BU_FILE;
typedef struct {
    long unk_00;
    long kind;
    unsigned short header;
    unsigned char copy;
    char unk_0b;
    long first_block;
    char name[16];
    unsigned char time[8];
    long blocks;
} VMS_DIRINFO;
typedef struct {
    short drive;
    char enabled;
    long capacity_class;
    char mounted;
    char connected;
    char system_cached;
    char fat_cached;
    char directory_cached;
    short system_capacity;
    short fat_capacity;
    short directory_capacity;
    short guard_size;
    long directory_cursor;
    VMS_MEDIA *media;
    unsigned char *system_cache;
    unsigned char *fat_cache;
    unsigned char *directory_cache;
    unsigned char *guard;
    long progress_done;
    long progress_total;
    char unk_38[16];
    char dir_unsaved[256];
} VMS_DRIVE;
extern VMS_DRIVE vmsfs_drives[8];
long vmsio_isready(long drive);
long vmsio_ismount(long drive);
void vmsio_init(void);
void vmsio_exit(void);
long vmsio_get_media_info(long drive, VMS_MEDIA *media);
long vmsio_block_read(long drive, long block, void *buffer);
long vmsio_block_write(long drive, long block, const void *buffer);
long vmsio_bank_change(long drive, long bank);
long vmsio_bank_lock(long drive, long locked);
long vmsio_bank_info(long drive, long *current, long *locked,
                       long *count);
long vmsfs_setretry(long count);
long vmsfs_mediainfo_retry(long drive, VMS_MEDIA *media);
long vmsfs_read_retry(long drive, long block, void *buffer);
long vmsfs_write_retry(long drive, long block, const void *buffer);
long vmsfs_bank_change_retry(long drive, long bank);
long vmsfs_bank_lock_retry(long drive, long locked);
long vmsfs_bank_info_retry(long drive, long *current, long *locked,
                             long *count);
extern void (*_vmsfs_dbg_out)(const char *message);
long vmsfs_init(long capacity, long enabled_drives, void *workspace);
long vmsfs_setwork(long drive, void *workspace, long size);
long vmsfs_exit(void);
long vmsfs_isready(void);
long vmsfs_ismount(long drive);
long vmsfs_mount(long drive);
long vmsfs_connect(long drive);
long vmsfs_unmount(long drive);
long vmsfs_isformat(long drive);
long vmsfs_format(long drive, const char *label, long icon,
                    const BUS_TIME *timestamp, long erase_blocks);
long vmsfs_getinfo(long drive, BUS_DISKINFO *output);
long vmsfs_diskfree(long drive, long kind);
long vmsfs_fgetinfo(long drive, const char *name, BUS_FILEINFO *output);
long vmsfs_fgetsize(long drive, const char *name);
long vmsfs_fisexist(long drive, const char *name);
long vmsfs_findfirst(long drive, char *name);
long vmsfs_findnext(long drive, char *name);
long vmsfs_findfirst_ex(long drive, char *name, BUS_FILEINFO *output);
long vmsfs_findnext_ex(long drive, char *name, BUS_FILEINFO *output);
long vmsfs_xfind(long drive, char *name);
long vmsfs_fsetattr(long drive, const char *name, unsigned short header_offset,
                      unsigned char copy_flag);
long vmsfs_frename(long drive, const char *old_name, const char *new_name);
long vmsfs_fdelete(long drive, const char *name);
long vmsfs_fdelete_ex(long drive, const char **names, long count);
long vmsfs_xdefrag(long drive, void *buffer);
long vmsfs_fopen(long drive, const char *name, BU_FILE **output);
long vmsfs_fcreate(long drive, const char *name, const BUS_TIME *timestamp,
                     BU_FILE **opened);
long vmsfs_xcreate(long drive, const char *name, const BUS_TIME *timestamp,
                     BU_FILE **opened);
long vmsfs_fsetparam(BU_FILE *file, unsigned short header_offset, unsigned char copy_flag);
long vmsfs_fclose(BU_FILE *file, long report_progress);
long vmsfs_fread(BU_FILE *file, void *buffer, long count);
long vmsfs_fwrite(BU_FILE *file, const void *buffer, long count);
long vmsfs_read_disk_image(long drive, void *buffer);
long vmsfs_write_disk_image(long drive, const void *buffer);
long vmsfs_load_file(long drive, const char *name, void *buffer,
                       unsigned long block_count);
long vmsfs_load_file_ex(long drive, const char *name, void *buffer,
                          unsigned long first_block, unsigned long block_count);
long vmsfs_save_file(long drive, const char *name, const void *buffer,
                       unsigned long block_count, BUS_TIME *timestamp, long flags);
long vmsfs_save_exec_file(long drive, const char *name, const void *buffer,
                            unsigned long block_count, BUS_TIME *timestamp,
                            long flags);
long vmsfs_rewrite_exec_file(long drive, const char *name,
                               const void *buffer, unsigned long first_block,
                               unsigned long block_count);
long vmsfs_rewrite_file(long drive, const char *name, const void *buffer,
                          unsigned long first_block, unsigned long block_count);
long vmsfs_getbankinfo(long drive, long *current, long *locked,
                         long *count);
long vmsfs_changebank(long drive, long bank);
long vmsfs_lockbank(long drive, long locked);
typedef struct {
    long unk_00;
    volatile long state;
    long operation;
    long unk_0c;
    long drive;
    long argument[6];
    char name[16];
    char new_name[16];
    char label[32];
    BUS_TIME time;
    BU_COMPLETECALLBACK completed;
    BU_PROGRESSCALLBACK progress;
    unsigned long callback_argument;
} VMS_COMMAND;
extern long buLastError[8];
extern VMS_COMMAND buVmsCmd[8];
long vmsfs_c_init(long drives);
long vmsfs_c_exit(void);
void vmsfs_c_synch(void);
void vmsfs_c_execcallback(long drive, long operation, long result);
void vmsfs_c_progress(long drive, long operation, long done,
                      long total);
void vmsfs_c_setcompletecallback(BU_COMPLETECALLBACK callback);
void vmsfs_c_setprogresscallback(BU_PROGRESSCALLBACK callback);
void vmsfs_c_setcallbackparam(unsigned long argument);
long vmsfs_c_getstate(long drive);
void vmsfs_c_setfunc(long drive, long operation);
void vmsfs_c_setparam(long drive, long param0, long param1, long param2,
                      long param3, long param4, long param5);
void vmsfs_c_setvolume(long drive, const unsigned char *label);
void vmsfs_c_setfname(long drive, const char *name, const char *new_name);
void vmsfs_c_settime(long drive, const BUS_TIME *time);
typedef struct bu_fbr_server BU_FBR_SERVER;
void buFbrInit(void);
BU_FBR_SERVER *buFbrCreateServer(long fibers);
long buFbrCreateFiber(BU_FBR_SERVER *server, void (*entry)(void),
                        unsigned long *stack, unsigned long size);
void buFbrDestroyServer(BU_FBR_SERVER *server);
void buFbrEndFiber(void);
void buFbrSleepVFiber(void);
void buFbrExecFiberServer(BU_FBR_SERVER *server);
BU_FBR_SERVER *vmsfb_init(void);
long vmsfb_create(void (*entry)(void), void *stack, long size);
void vmsfb_exec(void);
void vmsfb_sleep(void);
long vmsfs_memcmp(const unsigned char *first, const unsigned char *second);
void vmsfs_memcpyl(void *destination, const void *source, long bytes);
unsigned short vmsfs_getword_big(void *buffer, long offset);
unsigned short vmsfs_getword_little(void *buffer, long offset);
void vmsfs_setword_big(void *buffer, long offset, unsigned short value);
void vmsfs_setword_little(void *buffer, long offset, unsigned short value);
extern const long vmsio_drive_devices[8];
long vmsio_kd_bank_command(long device, long set_lock, long locked,
                             long set_bank, long bank);
extern long (*vmsio_sim_error)(long drive, long block, unsigned char *response,
                          long *error);
void vmsio_init(void)
{
    vmsio_sim_error = ((void *)0);
}
void vmsio_exit(void)
{
}
long vmsio_get_media_info(long drive, VMS_MEDIA *media)
{
    long device;
    long sequence;
    const KDS_DEVICE *state;
    const KDS_DEVICEINFO *info;
    KDS_STORAGEINFO storage;
    unsigned char *data;
    device = vmsio_drive_devices[drive];
    state = kdGetDevice(device);
    info = kdGetDeviceInfo(device);
    if (!state->on) {
        goto absent;
    }
    if (!(info->function & 0x00000002)) {
        goto absent;
    }
    kdRecognizeChanged(device);
retry:
    for (;;) {
        state = kdGetDevice(device);
        sequence = kdSetGetMediaInfo(device, 0x00000002, 0);
        if (sequence >= 0) {
            break;
        }
        vmsfb_sleep();
    }
    for (;;) {
        if (kdGetStatus(device, sequence)) {
            break;
        }
        vmsfb_sleep();
    }
    state = kdGetDevice(device);
    if (kdIsChanged(device)) {
        vmsfb_sleep();
        return ((long)0xffffff30);
    }
    data = (unsigned char *)state->recvdata + 8;
    switch (state->response) {
    case 0x08:
        break;
    case 0xfc:
        goto retry;
    default:
        return ((long)0xffffff01);
    }
    media->last_block = vmsfs_control->read_word(data, ((64) - 64));
    media->partition = vmsfs_control->read_word(data, ((66) - 64));
    media->system_block = vmsfs_control->read_word(data, ((68) - 64));
    media->fat_block = vmsfs_control->read_word(data, ((70) - 64));
    media->fat_blocks = vmsfs_control->read_word(data, ((72) - 64));
    media->directory_block = vmsfs_control->read_word(data, ((74) - 64));
    media->directory_blocks = vmsfs_control->read_word(data, ((76) - 64));
    media->extra_block = vmsfs_control->read_word(data, ((80) - 64));
    media->extra_blocks = vmsfs_control->read_word(data, ((82) - 64));
    media->exec_block = vmsfs_control->read_word(data, ((84) - 64));
    media->exec_blocks = 128;
    media->icon = data[((78) - 64)];
    media->sort = data[((79) - 64)];
    media->last_byte = 512 - 1;
    info = kdGetDeviceInfo(device);
    if (kdDevGetStorageInfo(&storage, info) < 0) {
        goto absent;
    }
    media->read_count = storage.readcount;
    media->write_count = storage.writecount;
    media->read_bytes = 512 / storage.readcount;
    media->write_bytes = 512 / storage.writecount;
    return 0;
absent:
    vmsfb_sleep();
    return ((long)0xffffff01);
}
long vmsio_block_read(long drive, long block, void *buffer)
{
    long count;
    long device;
    long sequence;
    long phase;
    unsigned char *cursor;
    const KDS_DEVICE *state;
    unsigned char *reply;
    VMS_DRIVE *record;
    record = &vmsfs_drives[drive];
    if (!vmsio_ismount(drive)) {
        vmsfb_sleep();
        return ((long)0xffffff01);
    }
    device = vmsio_drive_devices[drive];
    state = kdGetDevice(device);
    cursor = buffer;
    for (count = 0, phase = 0; count < record->media->read_count;
         count++, phase++) {
    retry:
        for (;;) {
            if (kdIsChanged(device)) {
                return ((long)0xffffff30);
            }
            sequence =
                kdSetBlockRead(device, 0x00000002, 0, phase, block);
            if (sequence >= 0) {
                break;
            }
            vmsfb_sleep();
        }
        while (1) {
            if (kdGetStatus(device, sequence)) break;
            vmsfb_sleep();
        }
        state = kdGetDevice(device);
        if (kdIsChanged(device)) {
            return ((long)0xffffff30);
        }
        reply = state->recvdata;
        switch (state->response) {
        case 0x08:
            break;
        case 0xfc:
            goto retry;
        case 0xfb:
            return ((long)0xffff0000);
        default:
            return ((long)0xffffff01);
        }
        vmsfs_memcpyl(cursor, reply + (8 + 4),
                      record->media->read_bytes);
        cursor += record->media->read_bytes;
    }
    return 0;
}
long vmsio_block_write(long drive, long block, const void *buffer)
{
    long count;
    long device;
    long sequence;
    long phase;
    long bytes;
    const unsigned char *cursor;
    const KDS_DEVICE *state;
    unsigned char *reply;
    VMS_DRIVE *record;
    unsigned char response;
    long error;
    record = &vmsfs_drives[drive];
    if (!vmsio_ismount(drive)) {
        vmsfb_sleep();
        return ((long)0xffffff01);
    }
    device = vmsio_drive_devices[drive];
    state = kdGetDevice(device);
    cursor = buffer;
    bytes = record->media->write_bytes;
    for (count = 0, phase = 0; count < record->media->write_count;
         count++, phase++) {
    retry_write:
        for (;;) {
            if (kdIsChanged(device)) {
                return ((long)0xffffff30);
            }
            sequence = kdSetBlockWrite(device, 0x00000002, 0, phase,
                                       block, cursor, bytes / 4);
            if (sequence >= 0) {
                break;
            }
            vmsfb_sleep();
        }
        while (1) {
            if (kdGetStatus(device, sequence)) break;
            vmsfb_sleep();
        }
        state = kdGetDevice(device);
        if (kdIsChanged(device)) {
            return ((long)0xffffff30);
        }
        reply = state->recvdata;
        switch (state->response) {
        case 0x07:
            break;
        case 0xfc:
            goto retry_write;
        default:
            return ((long)0xffffff01);
        }
        cursor += bytes;
    }
retry_error:
    for (;;) {
        if (kdIsChanged(device)) {
            return ((long)0xffffff30);
        }
        sequence = kdSetGetLastError(device, 0x00000002, 0, phase, block);
        if (sequence >= 0) {
            break;
        }
        vmsfb_sleep();
    }
    while (1) {
        if (kdGetStatus(device, sequence)) {
            break;
        }
        vmsfb_sleep();
    }
    state = kdGetDevice(device);
    if (kdIsChanged(device)) {
        return ((long)0xffffff30);
    }
    if (vmsio_sim_error != ((void *)0)) {
        if (!vmsio_sim_error(drive, block, &response, &error)) {
            response = state->response;
            error = state->errcode;
        }
    } else {
        response = state->response;
        error = state->errcode;
    }
    switch (response) {
    case 0x07:
        return 0;
    case 0xfc:
        goto retry_error;
    case 0xfb:
        return ((long)0xffffff40);
    default:
        return ((long)0xffffff01);
    }
}
long vmsfs_memcmp(const unsigned char *first, const unsigned char *second)
{
    long i;
    long result;
    result = 0;
    for (i = 0; i < 512; i++, first++, second++) {
        if (*first != *second) {
            result = -1;
        }
    }
    return result;
}
long vmsio_isready(long drive)
{
    long device;
    const KDS_DEVICE *state;
    const KDS_DEVICEINFO *info;
    device = vmsio_drive_devices[drive];
    state = kdGetDevice(device);
    info = kdGetDeviceInfo(device);
    if (!state->on) {
        return 0;
    }
    if (!(info->function & 0x00000002)) {
        return 0;
    }
    return 1;
}
long vmsio_ismount(long drive)
{
    long device;
    const KDS_DEVICE *state;
    const KDS_DEVICEINFO *info;
    device = vmsio_drive_devices[drive];
    state = kdGetDevice(device);
    info = kdGetDeviceInfo(device);
    if (!state->on) {
        return 0;
    }
    if (kdIsChanged(device)) {
        return 0;
    }
    if (!(info->function & 0x00000002)) {
        return 0;
    }
    return 1;
}
