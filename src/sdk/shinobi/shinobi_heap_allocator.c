/* @unit 0c2b15c8-0c2b19fc @fill 00 */
typedef int Int;
typedef float Float;
void syMallocInit(void *heap, unsigned long size);
void syMallocFinish(void);
void syMallocStat(unsigned long *wholeFreeSize, unsigned long *biggestFreeBlockSize);
typedef struct {
    void *(*malloc)(unsigned long size);
    void (*free)(void *ptr);
    void *(*calloc)(unsigned long count, unsigned long size);
    void *(*realloc)(void *ptr, unsigned long size);
} SYS_MALLOC_IF;
SYS_MALLOC_IF *syMallocChangeIF(SYS_MALLOC_IF *malloc_if);
void *syMalloc(unsigned long size);
void *syCalloc(unsigned long count, unsigned long size);
void *syRealloc(void *ptr, unsigned long size);
void syFree(void *ptr);
void syBtExit(void);
long syBtCheckDisc(void);
void syCachePurgeAll(void);
void syCacheOCWB(void *address, unsigned long size);
void syCacheOCBI(void *address, unsigned long size);
void syCacheOCBP(void *address, unsigned long size);
void syCachePREF(void *address, unsigned long size);
void syCacheMOVCAL(void *address, unsigned long data);
void syCacheAllocCacheRAM(void **address, unsigned long pages);
void syCacheFreeCacheRAM(void *address);
typedef enum SYE_CBL_CABLE_TAG {
    SYE_CBL_CABLE_VGA = 0,
    SYE_CBL_CABLE_RESERVED = 1,
    SYE_CBL_CABLE_RGB = 2,
    SYE_CBL_CABLE_VBS = 3
} SYE_CBL_CABLE;
SYE_CBL_CABLE syCblCheckCable(void);
typedef enum SYE_CBL_BROADCAST_TAG {
    SYE_CBL_BROADCAST_NTSC = 0,
    SYE_CBL_BROADCAST_PAL = 1,
    SYE_CBL_BROADCAST_PALM = 2,
    SYE_CBL_BROADCAST_PALN = 3
} SYE_CBL_BROADCAST;
SYE_CBL_BROADCAST syCblCheckBroadcast(void);
typedef enum SYE_CBL_TAG {
    SYE_CBL_NTSC = 0,
    SYE_CBL_VGA = 1,
    SYE_CBL_PAL = 2
} SYE_CBL;
SYE_CBL syCblCheck(void);
long kbCfgIni(long permit);
signed char *kbCfgGetId(void);
long syCfgGetIndividualID(signed char *id);
long syBtCfgSet(long permit, void *work);
void syCacheICI_P2_(void);
void syCacheOCI_P2_(void);
void syCacheInit_P2_(unsigned long form);
void syCacheFinish_P2_(void);
unsigned long syCacheGetForm_P2_(void);
void syCacheSetForm_P2_(unsigned long form);
typedef struct PDS_PERIPHERALINFO {
    unsigned long type;
    unsigned long reserved[3];
    unsigned char is_root;
    unsigned char area_code;
    unsigned char connector_dir[2];
    char product_name[32];
    char license[64];
    unsigned short stdby_pow;
    unsigned short max_pow;
} PDS_PERIPHERALINFO;
typedef struct PDS_PERIPHERAL {
    unsigned long id;
    unsigned long support;
    unsigned long on;
    unsigned long off;
    unsigned long press;
    unsigned long release;
    unsigned short r, l;
    short x1, y1, x2, y2;
    char *name;
    void *extend;
    unsigned long old;
    struct PDS_PERIPHERALINFO *info;
} PDS_PERIPHERAL;
void pdInitPeripheral(long logic, void *recvbuf, void *sendbuf);
void pdInitPeripheralEx(long logic, long *permap, void **recvbuf,
                        void *sendbuf, long num);
void pdExitPeripheral(void);
const PDS_PERIPHERAL *pdGetPeripheral(unsigned long port);
const PDS_PERIPHERALINFO *pdGetPeripheralInfo(unsigned long port);
void pdExecPeripheralServer(void);
void pdExecPeripheralServerUser(void);
long pdGetPeripheralError(unsigned long port);
void pdSetMode(long mode);
long pdGetMode(void);
void pdSetOptimize(unsigned long count);
unsigned long pdGetOptimize(void);
void pdSetThreshold(unsigned char on, unsigned char off);
void pdGunEnter(unsigned long portbit);
void pdGunLeave(void);
long pdGunCheck(void);
void pdGunGetPosition(long *x, long *y);
long pdGunGetLatchedPort(void);
void pdGunSetFlashColor(unsigned long color);
unsigned long pdGunGetFlashColor(void);
void pdGunSetTrigger(unsigned long port);
void pdGunSetCallback(long (*func)(void));
typedef PDS_PERIPHERAL NJS_PERIPHERAL;
const NJS_PERIPHERAL *njGetPeripheral(unsigned long port);
void njPrintPeripheralInfo(Int loc, unsigned long port);
typedef unsigned short SY_TMR_CLOCK;
void syTmrInit(void);
unsigned long syTmrGetCount(void);
unsigned long syTmrDiffCount(unsigned long count1, unsigned long count2);
unsigned long syTmrCountToMicro(unsigned long count);
unsigned long syTmrMicroToCount(unsigned long micro);
void syTmrGenStart(void);
void syTmrGenStop(void);
void syTmrGenSetInt(void (*func)(void *), void *arg);
void syTmrGenCancelInt(void);
void syTmrGenSetClock(SY_TMR_CLOCK clock);
void syTmrGenSetCount(unsigned long count);
unsigned long syTmrGenGetCount(void);
unsigned long syTmrGenMicroToCount(unsigned long micro, SY_TMR_CLOCK clock);
unsigned long syTmrGenCountToMicro(unsigned long count, SY_TMR_CLOCK clock);
unsigned long syTmrGenDiffCount(unsigned long count1, unsigned long count2);
long syTmrInt1Set(unsigned long count, void (*func)(void *), void *arg);
void syTmrInt1Cancel(void);
long syTmrInt1SetEx(unsigned long count, void (*func)(void *), void *arg,
                      SY_TMR_CLOCK clock);
void syIntBrkRteRte(void);
extern void *sygIntStack;
void syIntInit(unsigned long mode, void *stack);
void syIntEnableInt(unsigned long level);
void sySqInit(void);
void sySqFinish(void);
void *sySqStart(void *dstArray);
void *sySqEnd(void *sqArray);
typedef unsigned long SYMMU;
typedef signed char SY_MMU_PAGESIZE;
typedef signed char SY_MMU_CACHE;
extern void syMmuInit(void);
SYMMU syMmuAddEntry(void *paddress, void *vaddress, SY_MMU_PAGESIZE size);
void syMmuDeleteEntry(SYMMU mmuPageNum);
void syMmuCacheCtrl(SYMMU mmuPageNum, SY_MMU_CACHE cacheCtrl);
long syExtChkInit(void);
long syExtChkExit(void);
long syExtChkConnect(unsigned long type);
long syExtChkModemCountry(void);
long syExtChkModemSpeed(void);
typedef struct GDS_FS_HANDLE *GDFS;
typedef struct GDS_FS_DIRREC_TBL *GDFS_DIRREC;
typedef struct GDS_FS_WORK GDFS_WORK;
typedef struct GDS_DCF GD_DCF;
typedef struct GDS_FS_LIF GDFS_LIF;
typedef void (*GDFS_FUNC)(void *obj);
typedef void (*GDFS_ERRFUNC)(void *obj, long err);
typedef struct GDS_FS_HANDLE {
    GDFS_WORK *wk;
    long fid;
    long fad;
    long fsize;
    long fsctsize;
    long ofs;
    long trnsed;
    long rsize;
    long trsize;
    GDFS_FUNC rdendcb;
    void *rdcb_1st;
    GDFS_FUNC trendcb;
    void *trcb_1st;
    GDFS_ERRFUNC errcb;
    void *errcb_1st;
    long gdchn;
    volatile long gdchn_wait;
    long ex_errcode;
    short act;
    short trflag;
    short used;
    short tmode;
    short stat;
    short err;
} GDFS_HANDLE;
typedef struct GDS_FS_DIRREC_ENT {
    long fad;
    long fsize;
    unsigned char flag;
    unsigned char sid;
    signed char fname[(30 + 1) + 1];
    signed char pad[2];
} GDFS_DIRREC_ENT;
typedef struct GDS_FS_DIRREC_TBL {
    long dir_num;
    long max_ent;
    long dir_fad;
    long pad;
    GDFS_DIRREC_ENT dirrec_tbl[1];
} GDFS_DIRREC_TBL;
typedef struct GDS_FS_DIRINFO {
    long fad;
    long fsize;
    unsigned char flag;
    unsigned char pad[3];
} GDFS_DIRINFO;
typedef struct GDS_FS_DAINFO {
    long track;
    long min;
    long sec;
    long frame;
    long fad;
} GDFS_DAINFO;
struct GDS_FS_WORK {
    long max_open;
    long pathtbl_fad;
    long pathtbl_size;
    GD_DCF *dcf;
    GDFS_DIRREC curdir;
    GDFS syshdl;
    GDFS hndtbl;
    volatile GDFS now_work;
    volatile long f_svr;
    GDFS_ERRFUNC g_errcb;
    void *g_errcb_1st;
    long gdc_ver;
    long errstat;
    long istray;
    short f_init;
    short daplayed;
    GDFS_LIF *liftbl;
    unsigned long sctbuf[((2048 * 2) + 64) / 4];
    GDFS_HANDLE hndlist[1];
};
long gdFsInit(long max_open, void *gdfs_work, long max_dirent,
                void *dirbuf);
long gdFsInitOvl(long max_open, void *gdfs_work, long max_dirent,
                   void *dirbuf);
void gdFsFinish(void);
long gdFsReinit(void);
long gdFsLoadDir(const char *dirname, GDFS_DIRREC gf_dirrec);
long gdFsSetDir(GDFS_DIRREC gf_dirrec);
long gdFsGetDirInfo(const char *name, GDFS_DIRINFO *dirinfo);
GDFS gdFsOpen(const char *fname, GDFS_DIRREC gf_dirrec);
GDFS gdFsOpenRange(long stsct, long nsct);
GDFS gdFsGetWorkHn(void);
GDFS gdFsGetSysHn(void);
void gdFsExecServer(void);
void gdFsEntryErrFuncAll(GDFS_ERRFUNC erfunc, void *obj);
long gdFsGetToc(long type, void *buf);
long gdFsGetDrvStat(void);
long gdFsReqDrvStat(void);
long gdFsDaPlay(long st_track, long end_track, long reptime);
long gdFsDaPlaySct(long st_sct, long end_sct, long reptime);
long gdFsDaStop(void);
long gdFsDaPause(void);
long gdFsDaRelease(long reptime);
long gdFsDaGetInfo(GDFS_DAINFO *dainfo);
long gdFsIsTrayOpen(void);
GDFS_DIRREC gdFsCreateDirhn(void *dirbuf, long max_dirent);
long gdFsChangeDir(const char *dirname);
void gdFsClose(GDFS gdfs);
long gdFsGetFileSize(GDFS gdfs, long *fsize);
long gdFsGetFileSctSize(GDFS gdfs, long *fsctsize);
long gdFsGetFileFad(GDFS gdfs, long *fad);
long gdFsSeek(GDFS gdfs, long sctno, long type);
long gdFsTell(GDFS gdfs);
long gdFsCheckEof(GDFS gdfs, long *iseof);
long gdFsReqRd32(GDFS gdfs, long nsct, void *buf);
long gdFsGetNumRd(GDFS gdfs);
long gdFsStopRd(GDFS gdfs);
void gdFsEntryErrFunc(GDFS gdfs, GDFS_ERRFUNC erfunc, void *obj);
void gdFsEntryRdEndFunc(GDFS gdfs, GDFS_FUNC func, void *obj);
void gdFsEntryTrEndFunc(GDFS gdfs, GDFS_FUNC func, void *obj);
long gdFsRead(GDFS gdfs, long nsct, void *buf);
long gdFsGetStat(GDFS gdfs);
long gdFsGetErrStat(GDFS gdfs);
long gdFsReqGdRd(GDFS gdfs, long nsct);
long gdFsTrans32(GDFS gdfs, long nbytes, void *buf);
long gdFsGetTransStat(GDFS gdfs);
long gdFsMovePickup(GDFS gdfs);
long gdFsWaitCompleteReq(GDFS gdfs);
GDFS gdFsReopenHn(GDFS gdfs, long fid, long fad, long fsize);
void gdGdcG1DmaEnd(GDFS_FUNC func, void *obj);
long gdGdcReqCmd(long cmd, void *param);
long gdGdcGetCmdStat(long gdchn, void *stat);
void gdGdcExecServer(void);
void gdGdcInitSystem(void);
long gdGdcGetDrvStat(long *info);
long gdGdcReqDmaTrans(long gdchn, long *param);
long gdGdcCheckDmaTrans(long gdchn, long *size);
long gdGdcReadAbort(long gdchn);
void gdGdcReset(void);
long syCfgInit(void *work);
long syCfgExit(void);
long syCfgGetLanguage(long *language);
long syCfgGetSoundMode(long *mode);
long syCfgSetSoundMode(long mode);
long syCfgGetCountryCode(long *country);
long syCfgGetDefaultLanguage(long *language);
long syCfgGetBroadcastType(long *broadcast);
int abs(int value);
int atoi(const char *nptr);
long strtol(const char *nptr, char **endptr, int base);
int rand(void);
void srand(unsigned int seed);
void *calloc(unsigned long nmemb, unsigned long size);
void *malloc(unsigned long size);
void free(void *ptr);
void *realloc(void *ptr, unsigned long size);
union heap_unit {
    struct {
        union heap_unit *next;
        unsigned long units;
    } header;
    char bytes[32];
};
void *syMalloc_default_malloc(unsigned long size);
void syMalloc_default_free(void *ptr);
void *syMalloc_default_calloc(unsigned long nmemb, unsigned long size);
void *syMalloc_default_realloc(void *ptr, unsigned long size);
extern const SYS_MALLOC_IF sygMallocIF;
extern SYS_MALLOC_IF *sygMallocIFPtr;
extern union heap_unit sygMallocBase;
extern union heap_unit *sygMallocFreep;
extern char *sy_malloc_heap_base;
extern unsigned long sy_malloc_heap_size;
extern char *sy_malloc_heap_first;
void syMallocInit(void *heap, unsigned long size)
{
    union heap_unit *block;
    sy_malloc_heap_first = sy_malloc_heap_base =
        (char *)(((unsigned long)heap + sizeof(union heap_unit) - 1) &
                 ~(sizeof(union heap_unit) - 1));
    size &= ~(sizeof(union heap_unit) - 1);
    sy_malloc_heap_size = size;
    sygMallocBase.header.next = sygMallocFreep = &sygMallocBase;
    sygMallocBase.header.units = 0;
    syMallocChangeIF(((void *)0));
    block = (union heap_unit *)sy_malloc_heap_base;
    block->header.units = size / sizeof(union heap_unit);
    free(block + 1);
}
SYS_MALLOC_IF *syMallocChangeIF(SYS_MALLOC_IF *malloc_if)
{
    SYS_MALLOC_IF *before = sygMallocIFPtr;
    if (malloc_if == ((void *)0)) {
        sygMallocIFPtr = (SYS_MALLOC_IF *)&sygMallocIF;
    } else {
        sygMallocIFPtr = malloc_if;
    }
    return before;
}
void syMallocFinish(void)
{
}
void syMallocStat(unsigned long *wholeFreeSize, unsigned long *biggestFreeBlockSize)
{
    unsigned long largest;
    unsigned long whole;
    union heap_unit *block;
    union heap_unit *before;
    unsigned short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    before = sygMallocFreep;
    whole = 0;
    largest = 0;
    for (block = before->header.next;;
         before = block, block = block->header.next) {
        if (block->header.units > 0) {
            whole += block->header.units - 1;
            if (largest < block->header.units - 1) {
                largest = block->header.units - 1;
            }
        }
        if (block == sygMallocFreep) {
            break;
        }
    }
    *wholeFreeSize = whole * sizeof(union heap_unit);
    *biggestFreeBlockSize = largest * sizeof(union heap_unit);
    _builtin_set_imask(mask);
}
void *syMalloc(unsigned long size)
{
    return sygMallocIFPtr->malloc(size);
}
void *malloc(unsigned long size)
{
    return sygMallocIFPtr->malloc(size);
}
void *syMalloc_default_malloc(unsigned long size)
{
    union heap_unit *block;
    union heap_unit *before;
    unsigned long units;
    unsigned short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    units =
        ((size + sizeof(union heap_unit) - 1) / sizeof(union heap_unit)) + 1;
    before = sygMallocFreep;
    for (block = before->header.next;;
         before = block, block = block->header.next) {
        if (block->header.units >= units) {
            if (block->header.units == units) {
                before->header.next = block->header.next;
            } else {
                block->header.units -= units;
                block += block->header.units;
                block->header.units = units;
            }
            sygMallocFreep = before;
            _builtin_set_imask(mask);
            return block + 1;
        }
        if (block == sygMallocFreep) {
            _builtin_set_imask(mask);
            return ((void *)0);
        }
    }
    _builtin_set_imask(mask);
}
void syFree(void *ptr)
{
    sygMallocIFPtr->free(ptr);
}
void free(void *ptr)
{
    sygMallocIFPtr->free(ptr);
}
void syMalloc_default_free(void *ptr)
{
    union heap_unit *block;
    union heap_unit *before;
    unsigned short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    if (ptr != ((void *)0)) {
        block = (union heap_unit *)ptr - 1;
        for (before = sygMallocFreep;
             !(block > before && block < before->header.next);
             before = before->header.next) {
            if (before >= before->header.next &&
                (block > before || block < before->header.next)) {
                break;
            }
        }
        if (block + block->header.units == before->header.next) {
            block->header.units += before->header.next->header.units;
            block->header.next = before->header.next->header.next;
        } else {
            block->header.next = before->header.next;
        }
        if (before + before->header.units == block) {
            before->header.units += block->header.units;
            before->header.next = block->header.next;
        } else {
            before->header.next = block;
        }
        sygMallocFreep = before;
    }
    _builtin_set_imask(mask);
}
void *syRealloc(void *ptr, unsigned long size)
{
    return sygMallocIFPtr->realloc(ptr, size);
}
void *realloc(void *ptr, unsigned long size)
{
    return sygMallocIFPtr->realloc(ptr, size);
}
void *syMalloc_default_realloc(void *ptr, unsigned long size)
{
    union heap_unit *to;
    union heap_unit *from;
    union heap_unit *before;
    union heap_unit *block;
    union heap_unit *old;
    unsigned long units;
    unsigned long kept;
    union heap_unit *first;
    unsigned short mask;
    old = (union heap_unit *)ptr;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    units = size + sizeof(union heap_unit) - 1;
    units >>= 2;
    units >>= 2;
    units = units >> 1;
    ++units;
    to = old - 1;
    if (units <= to->header.units) {
        kept = units;
    } else {
        kept = to->header.units;
    }
    free(from = old);
    before = first = sygMallocFreep;
    for (block = before->header.next;;
         before = block, block = block->header.next) {
        if (block->header.units >= units) {
            if (block->header.units == units) {
                before->header.next = block->header.next;
            } else {
                block->header.units -= units;
                block += block->header.units;
            }
            if (from != block + 1) {
                if (from < block + 1) {
                    for (to = block + kept + 1; to > block + 1;) {
                        *to-- = *from--;
                    }
                } else if (from > block + 1) {
                    for (to = block + 1; to < block + kept + 1;) {
                        *to++ = *from++;
                    }
                }
            }
            block->header.units = units;
            sygMallocFreep = before;
            _builtin_set_imask(mask);
            return block + 1;
        }
        if (block == first) {
            _builtin_set_imask(mask);
            return ((void *)0);
        }
    }
}
void *syCalloc(unsigned long count, unsigned long size)
{
    return sygMallocIFPtr->calloc(count, size);
}
void *calloc(unsigned long nmemb, unsigned long size)
{
    return sygMallocIFPtr->calloc(nmemb, size);
}
void *syMalloc_default_calloc(unsigned long nmemb, unsigned long size)
{
    unsigned char *block;
    unsigned long at;
    unsigned short mask;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    size *= nmemb;
    if ((block = malloc(size)) != ((void *)0)) {
        for (at = 0; at < size; at += sizeof(unsigned long)) {
            *(unsigned long *)(block + at) = 0;
        }
        for (at -= sizeof(unsigned long); at < (size & (sizeof(unsigned long) - 1)); at++) {
            block[at] = 0;
        }
        _builtin_set_imask(mask);
        return block;
    } else {
        _builtin_set_imask(mask);
        return ((void *)0);
    }
}
