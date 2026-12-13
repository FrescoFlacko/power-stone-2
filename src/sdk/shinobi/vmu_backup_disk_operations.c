/* @unit 0c2b236c-0c2b2fc4 @fill 00 */

typedef struct {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
    unsigned char dayofweek;
} BUS_TIME;
#define BUD_ERR_BUSY ((int)0xffffffff)
#define BUD_OP_UNMOUNT 2
#define BUD_OP_NOP 0
#define BUD_OP_MOUNT 1
#define BUD_OP_FORMATDISK 3
#define BUD_OP_CLOSEFILE 4
#define BUD_OP_READFILE 5
#define BUD_OP_WRITEFILE 6
#define BUD_OP_DELETEFILE 7
#define BUD_OP_RENAMEFILE 8
#define BUD_OP_DEFRAGDISK 9
#define BUD_OP_SETFILEATTR 10
#define BUD_OP_LOADFILE 11
#define BUD_OP_SAVEFILE 12
#define BUD_OP_SAVEEXECFILE 13
#define BUD_OP_LOADFILEEX 14
#define BUD_OP_READIMAGE 15
#define BUD_OP_WRITEIMAGE 16
#define BUD_OP_DELETEFILEEX 17
#define BUD_OP_CONNECT 18
#define BUD_OP_REWRITEEXECFILE 20
#define BUD_OP_CHANGEBANK 21
#define BUD_OP_LOCKBANK 22
#define BUD_OP_GETBANKINFO 23
#define BUD_OP_REWRITEFILE 24
int vmsfs_c_getstate(int);
void vmsfs_c_setfunc(int, int);
void vmsfs_c_setparam(int, int, int, int, int, int, int);
void vmsfs_c_setfname(int, int, int);
void vmsfs_c_settime(int, const BUS_TIME *);
void vmsfs_setretry(int);
int vmsfs_setwork(int, void *, int);
int buMount(int);
int buUnmount(int);
extern void (*_vmsfs_dbg_out)(const char *);
#define NULL ((void *)0)

typedef unsigned char Uint8;
void buExecServer(void);
int buStat(int);
int buConnect(int);
int vmsfs_c_init(int);
int vmsfs_c_exit(void);
void vmsfs_c_synch(void);
int vmsfs_init(int, int, void *);
int vmsfs_exit(void);
int vmsfs_isready(void);
int vmsfs_ismount(int);
int vmsfs_isformat(int);
int vmsfs_unmount(int);
void kdSetHandler(unsigned int, void (*)(void));
void vmsfs_c_setcompletecallback(long (*callback)(long, long, long, unsigned long));
void vmsfs_c_setprogresscallback(long (*callback)(long, long, long, long));
void vmsfs_c_setcallbackparam(unsigned int);
void vmsfs_c_execcallback(int, int, int);
void vmsfs_c_setvolume(int, const Uint8 *);
extern int buUseDrive;
extern void *buWorkTop;
extern unsigned int buInitializeFlag, buHandlerNo, library_version;
extern unsigned int drives_last_ready, drives_ready, drives_to_attach, drives_to_remove;
#define VMS_DRIVES 8
#define IMASK_ALL 15
#define get_imask _builtin_get_imask
#define set_imask _builtin_set_imask

int vmsfs_diskfree(int, int);
int vmsfs_findfirst(int, int);
int vmsfs_findnext(int, int);
int vmsfs_xfind(int, int);
int vmsfs_fcreate(int, int, int, int);
int vmsfs_getinfo(int, int);
int vmsfs_xcreate(int, int, int, int);
int vmsfs_findfirst_ex(int, int, int);
int vmsfs_findnext_ex(int, int, int);
int vmsfs_fopen(int, int, int);
int vmsfs_fsetparam(int, int, int);
int vmsfs_fgetsize(int, int);
int vmsfs_fisexist(int, int);
int vmsfs_fgetinfo(int, int, int);

void vmu_backup_server_entry(void)
{
    buExecServer();
}

int buInit(int capacity, int drives, void *workspace,
              void (*initialized)(void))
{
    int result;
    int mask;

    mask = get_imask();
    set_imask(IMASK_ALL);
    buUseDrive = drives;
    buWorkTop = workspace;
    drives_last_ready = 0;
    drives_ready = 0;
    drives_to_attach = 0;
    drives_to_remove = 0;
    vmsfs_c_init(drives);
    result = vmsfs_init(capacity, drives, workspace);
    kdSetHandler(buHandlerNo, buExecServer);
    if (result == 0) {
        if (initialized != NULL) {
            initialized();
        }
    }
    buInitializeFlag = 1;
    set_imask(mask);
    return result;
}

void buDisableServer(void)
{
    int mask;

    mask = get_imask();
    set_imask(IMASK_ALL);
    kdSetHandler(buHandlerNo, NULL);
    set_imask(mask);
}

int buExitForce(void)
{
    buInitializeFlag = 0;
    kdSetHandler(buHandlerNo, NULL);
    vmsfs_c_exit();
    return vmsfs_exit();
}

int buExit(void)
{
    int drive;

    for (drive = 0; drive < VMS_DRIVES; drive++) {
        if (vmsfs_c_getstate(drive) != 0) {
            return BUD_ERR_BUSY;
        }
    }
    return buExitForce();
}

void buExecServer(void)
{
    int drive;
    int bit;
    unsigned int inserted;
    unsigned int idle;
    unsigned int removed;
    int (*attach)(int drive);

    if (!buInitializeFlag) {
        return;
    }
    if (buWorkTop != NULL) {
        attach = buMount;
    } else {
        attach = buConnect;
    }
    vmsfs_c_synch();
    drives_last_ready = drives_ready;
    drives_ready = vmsfs_isready();
    drives_ready &= buUseDrive;
    idle = 0;
    for (drive = 0, bit = 1; drive < VMS_DRIVES; drive++, bit <<= 1) {
        idle |= buStat(drive) == 0 ? bit : 0;
    }
    inserted = (drives_last_ready ^ drives_ready) & drives_ready;
    for (drive = 0, bit = 1; drive < VMS_DRIVES; drive++, bit <<= 1) {
        if (bit & inserted) {
            if (bit & idle) {
                attach(drive);
                drives_to_attach &= ~bit;
            } else {
                drives_to_attach |= bit;
            }
        }
        if (bit & idle) {
            if ((drives_to_attach & bit) != 0) {
                attach(drive);
                drives_to_attach &= ~bit;
            }
        }
    }
    removed = (drives_last_ready ^ drives_ready) & drives_last_ready;
    for (drive = 0, bit = 1; drive < VMS_DRIVES; drive++, bit <<= 1) {
        if (bit & removed) {
            if (bit & idle) {
                vmsfs_c_execcallback(drive, BUD_OP_UNMOUNT, 0);
                drives_to_remove &= ~bit;
            } else {
                drives_to_remove |= bit;
            }
        }
        if (bit & idle) {
            if ((drives_to_remove & bit) != 0) {
                vmsfs_c_execcallback(drive, BUD_OP_UNMOUNT, 0);
                drives_to_remove &= ~bit;
            }
        }
    }
}

void buSetCompleteCallback(long (*callback)(long, long, long, unsigned long) )
{
    vmsfs_c_setcompletecallback(callback);
}

void buSetProgressCallback(long (*callback)(long, long, long, long) )
{
    vmsfs_c_setprogresscallback(callback);
}

void buSetCallbackParam(unsigned int argument)
{
    vmsfs_c_setcallbackparam(argument);
}

unsigned int buGetVersion(void)
{
    return library_version;
}

int buIsReady(int drive)
{
    return vmsfs_ismount(drive);
}

int buMount(int drive)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_MOUNT);
    vmsfs_c_setparam(drive, drive, 0, 0, 0, 0, 0);
    return 0;
}

int buConnect(int drive)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_CONNECT);
    vmsfs_c_setparam(drive, drive, 0, 0, 0, 0, 0);
    return 0;
}

int buRemount(int drive)
{
    return buMount(drive);
}

int buUnmount(int drive)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    return vmsfs_unmount(drive);
}

int buIsFormat(int drive)
{
    return vmsfs_isformat(drive);
}

int buFormatDisk(int drive, const Uint8 *label, int icon,
                    const BUS_TIME *time, unsigned int flags)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_FORMATDISK);
    vmsfs_c_setparam(drive, drive, (int)label, icon, (int)time, flags, 0);
    vmsfs_c_setvolume(drive, label);
    vmsfs_c_settime(drive, time);
    return 0;
}

int buGetDiskInfo(int a4, int a5)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_getinfo(a4, a5);
}

int buGetDiskFree(int a4, int a5)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_diskfree(a4, a5);
}

int buFindFirstFile(int a4, int a5)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_findfirst(a4, a5);
}

int buFindNextFile(int a4, int a5)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_findnext(a4, a5);
}

int buFindFirstFileEx(int a4, int a5, int a6)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_findfirst_ex(a4, a5, a6);
}

int buFindNextFileEx(int a4, int a5, int a6)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_findnext_ex(a4, a5, a6);
}

int buFindExecFile(int a4, int a5)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_xfind(a4, a5);
}

int buOpenFile(int a4, int a5, int a6)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_fopen(a4, a5, a6);
}

int buCreateFile(int a4, int a5, int a6, int a7)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_fcreate(a4, a5, a6, a7);
}

int buCreateExecFile(int a4, int a5, int a6, int a7)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_xcreate(a4, a5, a6, a7);
}

int buSetFileParam(int file, short blocks, signed char attr)
{
    if (vmsfs_c_getstate(*(int *)(file + 40)) != 0)
        return -1;
    return vmsfs_fsetparam(file, blocks, attr);
}

int buCloseFile(int file)
{
    int volume = *(int *)(file + 40);
    if (vmsfs_c_getstate(volume) != 0)
        return -1;
    vmsfs_c_setfunc(volume, 4);
    vmsfs_c_setparam(volume, file, 1, 0, 0, 0, 0);
    return 0;
}

int buReadFile(int file, int buffer, int length)
{
    int volume = *(int *)(file + 40);
    if (vmsfs_c_getstate(volume) != 0)
        return -1;
    vmsfs_c_setfunc(volume, 5);
    vmsfs_c_setparam(volume, file, buffer, length, 0, 0, 0);
    return 0;
}

int buWriteFile(int file, int buffer, int length)
{
    int volume = *(int *)(file + 40);
    if (vmsfs_c_getstate(volume) != 0)
        return -1;
    vmsfs_c_setfunc(volume, 6);
    vmsfs_c_setparam(volume, file, buffer, length, 0, 0, 0);
    return 0;
}

int buDeleteFile(int volume, int name)
{
    if (vmsfs_c_getstate(volume) != 0)
        return -1;
    vmsfs_c_setfunc(volume, 7);
    vmsfs_c_setparam(volume, volume, name, 0, 0, 0, 0);
    vmsfs_c_setfname(volume, name, name);
    return 0;
}

int buDeleteFileEx(int volume, int name, int flags)
{
    if (vmsfs_c_getstate(volume) != 0)
        return -1;
    vmsfs_c_setfunc(volume, 17);
    vmsfs_c_setparam(volume, volume, name, flags, 0, 0, 0);
    return 0;
}

int buSetFileAttr(int volume, int name, unsigned short blocks, unsigned char attributes)
{
    if (vmsfs_c_getstate(volume) != 0)
        return -1;
    vmsfs_c_setfunc(volume, 10);
    vmsfs_c_setparam(volume, volume, name, blocks, attributes, 0, 0);
    vmsfs_c_setfname(volume, name, name);
    return 0;
}

int buIsExistFile(int a4, int a5)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_fisexist(a4, a5);
}

int buGetFileInfo(int a4, int a5, int a6)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_fgetinfo(a4, a5, a6);
}

int buStat(int a4)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return 0x0;
}

int buGetLastError(int a4)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return ((int *)0x0c8c21cc)[a4];
}

int buRenameFile(int volume, int old_name, int new_name)
{
    if (vmsfs_c_getstate(volume) != 0)
        return -1;
    vmsfs_c_setfunc(volume, 8);
    vmsfs_c_setparam(volume, volume, old_name, new_name, 0, 0, 0);
    vmsfs_c_setfname(volume, old_name, new_name);
    return 0;
}

int buGetFileSize(int a4, int a5)
{
    if (vmsfs_c_getstate(a4) != 0) {
        return 0xFFFFFFFF;
    }
    return vmsfs_fgetsize(a4, a5);
}

int buDefragDisk(int volume, int args)
{
    if (vmsfs_c_getstate(volume) != 0)
        return -1;
    vmsfs_c_setfunc(volume, 9);
    vmsfs_c_setparam(volume, volume, args, 0, 0, 0, 0);
    return 0;
}

int buLoadFile(int drive, const char *name, void *buffer, unsigned int blocks)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_LOADFILE);
    vmsfs_c_setparam(drive, drive, (int)name, (int)buffer, blocks, 0, 0);
    vmsfs_c_setfname(drive, (int)name, (int)name);
    return 0;
}

int buSaveFile(int drive, const char *name, const void *buffer,
                  unsigned int blocks, BUS_TIME *time, unsigned int flags)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_SAVEFILE);
    vmsfs_c_setparam(drive, drive, (int)name, (int)buffer, blocks,
                     (int)time, flags);
    vmsfs_c_setfname(drive, (int)name, (int)name);
    vmsfs_c_settime(drive, time);
    return 0;
}

int buSaveExecFile(int drive, const char *name, const void *buffer,
                      unsigned int blocks, BUS_TIME *time, unsigned int flags)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_SAVEEXECFILE);
    vmsfs_c_setparam(drive, drive, (int)name, (int)buffer, blocks,
                     (int)time, flags);
    vmsfs_c_setfname(drive, (int)name, (int)name);
    vmsfs_c_settime(drive, time);
    return 0;
}

int buLoadFileEx(int drive, const char *name, void *buffer, unsigned int first,
                    unsigned int blocks)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_LOADFILEEX);
    vmsfs_c_setparam(drive, drive, (int)name, (int)buffer, first, blocks,
                     0);
    vmsfs_c_setfname(drive, (int)name, (int)name);
    return 0;
}

int buRewriteExecFile(int drive, const char *name, const void *buffer,
                         unsigned int first, unsigned int blocks)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_REWRITEEXECFILE);
    vmsfs_c_setparam(drive, drive, (int)name, (int)buffer, first, blocks,
                     0);
    vmsfs_c_setfname(drive, (int)name, (int)name);
    return 0;
}

int buReadDiskImage(int drive, void *buffer)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_READIMAGE);
    vmsfs_c_setparam(drive, drive, (int)buffer, 0, 0, 0, 0);
    return 0;
}

int buWriteDiskImage(int drive, const void *buffer)
{
    if (vmsfs_c_getstate(drive) != 0) {
        return BUD_ERR_BUSY;
    }
    vmsfs_c_setfunc(drive, BUD_OP_WRITEIMAGE);
    vmsfs_c_setparam(drive, drive, (int)buffer, 0, 0, 0, 0);
    return 0;
}

void buSetPrintFunc(void (*print)(const char *message))
{
    _vmsfs_dbg_out = print;
}

void buSetRetryCount(int count)
{
    vmsfs_setretry(count);
}

int buMountDisk(int drive, void *workspace, int size)
{
    int result = vmsfs_setwork(drive, workspace, size);
    if (result == 0) {
        return buMount(drive);
    }
    /* The SDK falls through here. In the retail SHC output the failure
       result from vmsfs_setwork is still in r0 at the function exit. */
}

int vmu_backup_unmount_disk(int drive)
{
    return buUnmount(drive);
}
