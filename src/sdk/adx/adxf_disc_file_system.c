/* @unit 0c2b4d44-0c2b5a74 @fill 00 */
/* CRI ADX disc-file handles and AFS partition directories.
 * Adapted from the SA2 Sofdec reference to this earlier, FAD-based interface. */
typedef struct AdxfFile AdxfFile;
typedef struct AdxfGroup AdxfGroup;
typedef struct Sj Sj;
typedef struct {
    void *reserved[3];
    void (*destroy)(Sj *);
} SjOps;
struct Sj { const SjOps *ops; };
struct AdxfFile {
    signed char used, stat, sjflag;
    void *stm;
    Sj *sj;
    int ofst, fnsct, fsize, skpos, rdstpos, rqsct, rdsct;
    void *buf;
    int bsize;
};
typedef struct {
    unsigned short file, size;
    unsigned int offset;
} AdxfRange;
struct AdxfGroup {
    AdxfGroup *next;
    unsigned int size, first_sector;
    int file_count;
    unsigned short range_count;
    unsigned char type;
    union {
        AdxfRange ranges[1];
        unsigned short lengths[1];
    } table;
};
typedef struct {
    unsigned char cmdid, fg;
    unsigned short ncall;
    int prm[3];
} AdxfHistory;

extern AdxfFile adxf_file_work[16];
extern AdxfGroup *adxf_io_work[256];
extern int adxf_load_sector_storage[], adxf_add_sector_storage[];
extern int adxf_status, adxf_work_count;
extern AdxfHistory adxf_transfer_work[256];
extern unsigned short adxf_work_tail[16];

extern void ADXERR_CallErrFunc(const char *);
extern void PART_ERROR(const char *, char *);
#define SJ_Destroy(s) ((s)->ops->destroy(s))
extern void ADXCRS_Lock(void), ADXCRS_Unlock(void);
extern int gdFsExecServer(void);
extern void ADXSTM_ExecServer(void);
extern int ADXSTM_GetFad(char *, int *);
extern int ADXSTM_GetFsizeSct(char *, int *);
extern int ADXSTM_GetFsizeByte(char *, int *);
extern void *ADXSTM_OpenRange(int, int, Sj *);
extern void ADXSTM_Start(void *);
extern void ADXSTM_Stop(void *);
extern void ADXSTM_Close(void *);
extern int ADXSTM_GetStat(void *);
extern void ADXSTM_GetCurOfst(void *, int *);
extern Sj *SJRBF_Create(void *, int, int);
extern void adxf_ocbi(void *, int);
extern void *memset(void *, int, unsigned int);

int ADXF_ReadNw32(AdxfFile *, int, void *);
void ADXF_ExecServer(void);
int ADXF_GetStat(AdxfFile *);
int ADXF_GetNumReadSct(AdxfFile *);
AdxfFile *ADXF_Open(char *, void *);
void ADXF_Close(AdxfFile *);
int ADXF_Stop(AdxfFile *);
int ADXF_GetFileRange(int, int, int *, int *);

#define ADXF_ERR_OK 0
#define ADXF_ERR_FATAL (-1)
#define ADXF_ERR_INTERNAL (-2)
#define ADXF_ERR_PRM (-3)
#define ADXF_ERR_AFS_FILE (-4)
#define ADXF_STAT_STOP 1
#define ADXF_STAT_READING 2
#define ADXF_STAT_READEND 3
#define ADXF_STAT_ERROR 4
#define ADXF_SEEK_SET 0
#define ADXF_SEEK_CUR 1
#define ADXF_SEEK_END 2
#define ADXF_CMD_OPEN 1
#define ADXF_CMD_OPEN_AFS 2
#define ADXF_CMD_CLOSE 3
#define ADXF_CMD_READ_NW32 4
#define ADXF_CMD_STOP 5
#define ADXF_CMD_SEEK 6
#define ADXF_HSTRY_ENTRY 0
#define ADXF_HSTRY_EXIT 1
#define ADXF_HSTRY_NO_PRM (-1)
#define ADXF_DEF_SCT_SIZE 2048
#define ADXF_DEF_DMA_ALIGN 32
#define ADXF_PART_MAX 256
#define ADXF_OBJ_MAX 16
#define ADXF_CMD_HSTRY_MAX 256
#define ADXF_FILE_MAX 65536
#define AFS_NFILE 1
#define AFS_FILES 2
#define AFS_PAIR 2
#define AFS_SIZE 1
#define SCT_WORDS 512
#define LOAD_RETRIES 3
#define LOAD_PASSES 10000
#define WAIT_TURNS 50000
#define FALSE 0
#define TRUE 1
#define NULL 0

extern const char adxf_err_chk_ptid_range[];
extern const char adxf_err_chk_ptinfo_null[];
extern const char adxf_err_load_get_fad[];
extern const char adxf_err_load_open[];
extern const char adxf_err_load_read[];
extern const char adxf_err_load_broken[];
extern const char adxf_err_add_find[];
extern const char adxf_err_add_open[];
extern const char adxf_err_add_read[];
extern const char adxf_err_add_broken[];
extern const char adxf_err_open_find[];
extern const char adxf_err_open_size_sct[];
extern const char adxf_err_open_size_byte[];
extern const char adxf_err_read_sj32_adxf_null[];
extern const char adxf_err_read_sj32_nsct_negative[];
extern const char adxf_err_read_sj32_sj_null[];
extern const char adxf_err_read_sj32_stm_busy[];
extern const char adxf_err_read_nw32_adxf_null[];
extern const char adxf_err_read_nw32_nsct_negative[];
extern const char adxf_err_read_nw32_buf_null[];
extern const char adxf_err_read_nw32_buf_align[];
extern const char adxf_err_read_nw32_sj_null[];
extern const char adxf_err_stop_adxf_null[];
extern const char adxf_err_stop_stm_null[];
extern const char adxf_err_seek_adxf_null[];
extern const char adxf_err_seek_type[];
extern const char adxf_err_tell_adxf_null[];
extern const char adxf_err_fsize_sct_adxf_null[];
extern const char adxf_err_fsize_byte_adxf_null[];
extern const char adxf_err_num_req_sct_adxf_null[];
extern const char adxf_err_num_read_sct_adxf_null[];
extern const char adxf_err_get_stat_adxf_null[];
extern const char adxf_err_file_range_ptid[];
extern const char adxf_err_file_range_flid[];

void adxf_SetCmdHstry(int cmdid, int fg, int prm1, int prm2,
                      int prm3)
{
    AdxfHistory *hstry;

    adxf_work_count %= ADXF_CMD_HSTRY_MAX;
    hstry = &adxf_transfer_work[adxf_work_count];
    if (fg == ADXF_HSTRY_ENTRY) {
        adxf_work_tail[cmdid]++;
    }
    hstry->cmdid = cmdid;
    hstry->fg = fg;
    hstry->ncall = adxf_work_tail[cmdid];
    hstry->prm[0] = prm1;
    hstry->prm[1] = prm2;
    hstry->prm[2] = prm3;
    adxf_work_count++;
}

void adxf_wait_1ms(void)
{
    int i;

    for (i = 0; i < WAIT_TURNS; i++) {
    }
}

int adxf_ChkPrmPt(int ptid, void *ptinfo)
{
    if (ptid < 0 || ptid >= ADXF_PART_MAX) {
        ADXERR_CallErrFunc(adxf_err_chk_ptid_range);
        return ADXF_ERR_PRM;
    }
    if (ptinfo == NULL) {
        ADXERR_CallErrFunc(adxf_err_chk_ptinfo_null);
        return ADXF_ERR_PRM;
    }
    return ADXF_ERR_OK;
}

int adxf_LoadData(AdxfFile *adxf, int nsct, void *buf)
{
    int i;
    int n;

    for (i = 0; i < LOAD_PASSES; i++) {
        n = ADXF_ReadNw32(adxf, nsct, buf);
        if (n > 0) {
            break;
        }
        gdFsExecServer();
        ADXSTM_ExecServer();
        ADXF_ExecServer();
        adxf_wait_1ms();
    }
    if (i == LOAD_PASSES) {
        return 0;
    }
    for (i = 0; i < LOAD_PASSES; i++) {
        gdFsExecServer();
        ADXSTM_ExecServer();
        ADXF_ExecServer();
        if (ADXF_GetStat(adxf) == ADXF_STAT_READEND) {
            break;
        }
        adxf_wait_1ms();
    }
    return ADXF_GetNumReadSct(adxf);
}

int ADXF_LoadPartition(int ptid, char *fname, void *ptinfo, int file_count)
{
    AdxfGroup *pt;
    AdxfFile *adxf;
    int ret;
    unsigned short *first;
    unsigned short *sizes;
    int i;
    int j;
    int nword;
    int retry;
    register unsigned int initial_count;
    int fad;
    int open_info;
    int *adxf_sct;

    ret = adxf_ChkPrmPt(ptid, ptinfo);
    if (ret < 0) {
        return ret;
    }
    if (ADXSTM_GetFad(fname, &fad) < 0) {
        PART_ERROR(adxf_err_load_get_fad, fname);
        return ADXF_ERR_FATAL;
    }
    if ((adxf = ADXF_Open(fname, &open_info)) == NULL) {
        PART_ERROR(adxf_err_load_open, fname);
        return ADXF_ERR_FATAL;
    }
    ret = ADXF_ERR_FATAL;
    memset(ptinfo, 0, 24);
    pt = ptinfo;
    initial_count = 0;
    adxf_io_work[ptid] = pt;
    pt->next = (AdxfGroup *)initial_count;
    pt->first_sector = fad;
    pt->type = initial_count;
    first = (unsigned short *)&pt->table;
    sizes = first + 1;
    adxf_sct = (int *)((unsigned int)adxf_load_sector_storage & ~31);
    i = initial_count;
    pt->file_count = initial_count;
    retry = initial_count;
    while (retry < LOAD_RETRIES) {
        if (adxf_LoadData(adxf, 1, adxf_sct) > 0) {
            if (pt->file_count == 0) {
                if (adxf_sct[AFS_NFILE] > ADXF_FILE_MAX) {
                    adxf_sct[AFS_NFILE] = ADXF_FILE_MAX;
                    ret = ADXF_ERR_AFS_FILE;
                    goto end;
                }
                pt->file_count = pt->range_count =
                    (file_count < adxf_sct[AFS_NFILE]) ? file_count : adxf_sct[AFS_NFILE];
                pt->size = ((5*sizeof(long) + ((pt->file_count + 1)*sizeof(short)) + sizeof(short))/4*4);
                *first = adxf_sct[AFS_FILES] / ADXF_DEF_SCT_SIZE;
                j = AFS_FILES + AFS_SIZE;
            } else {
                j = AFS_SIZE;
            }
            nword = SCT_WORDS;
            for (; j < nword; j += AFS_PAIR) {
                sizes[i++] =
                    (adxf_sct[j] + ADXF_DEF_SCT_SIZE - 1) / ADXF_DEF_SCT_SIZE;
                if (i >= pt->file_count) {
                    ret = ADXF_ERR_OK;
                    goto end;
                }
            }
            retry = 0;
        } else {
            retry++;
        }
    }
    retry == LOAD_RETRIES ? PART_ERROR(adxf_err_load_read, fname) : (void)0;
end:
    if (ret != ADXF_ERR_AFS_FILE) {
        goto close;
    }
    PART_ERROR(adxf_err_load_broken, fname);
close:
    ADXF_Close(adxf);
    return ret;
}

int ADXF_AddPartition(int ptid, char *fname, void *ptinfo, int file_count)
{
    AdxfGroup *pt = ptinfo;
    AdxfFile *adxf;
    int ret;
    AdxfRange *add;
    AdxfRange *entry;
    int range_count;
    int flid;
    int j;
    int nword;
    int retry;
    int fad;
    int open_info;
    int *adxf_sct;

    ret = adxf_ChkPrmPt(ptid, ptinfo);
    if (ret < 0) {
        return ret;
    }
    if (ADXSTM_GetFad(fname, &fad) < 0) {
        PART_ERROR(adxf_err_add_find, fname);
        return ADXF_ERR_FATAL;
    }
    if ((adxf = ADXF_Open(fname, &open_info)) == NULL) {
        PART_ERROR(adxf_err_add_open, fname);
        return ADXF_ERR_FATAL;
    }
    pt->next = adxf_io_work[ptid];
    adxf_io_work[ptid] = ptinfo;
    ret = ADXF_ERR_FATAL;
    pt->first_sector = fad;
    pt->type = 1;
    add = (AdxfRange *)&pt->table;
    adxf_sct = (int *)((unsigned int)adxf_add_sector_storage & ~31);
    flid = 0;
    range_count = 0;
    pt->file_count = 0;
    retry = 0;
    while (retry < LOAD_RETRIES) {
        if (adxf_LoadData(adxf, 1, adxf_sct) > 0) {
            j = 0;
            if (pt->file_count == 0) {
                if (adxf_sct[AFS_NFILE] > ADXF_FILE_MAX) {
                    adxf_sct[AFS_NFILE] = ADXF_FILE_MAX;
                    ret = ADXF_ERR_AFS_FILE;
                                    goto end;
                }
                pt->file_count =
                    (file_count < adxf_sct[AFS_NFILE]) ? file_count : adxf_sct[AFS_NFILE];
                j = AFS_FILES;
            }
            nword = SCT_WORDS;
            while (j < nword) {
                if (adxf_sct[j] == 0) {
                    j += AFS_PAIR;
                } else {
                    entry = &add[range_count++];
                    entry->file = flid;
                    entry->offset = (adxf_sct[j++] + ADXF_DEF_SCT_SIZE - 1) /
                                  ADXF_DEF_SCT_SIZE;
                    entry->size = (adxf_sct[j++] + ADXF_DEF_SCT_SIZE - 1) /
                                   ADXF_DEF_SCT_SIZE;
                }
                flid++;
                if (flid >= pt->file_count) {
                    ret = ADXF_ERR_OK;
                    goto end;
                }
            }
            retry = 0;
        } else {
            retry++;
        }
    }
    if (retry == LOAD_RETRIES) {
            PART_ERROR(adxf_err_add_read, fname);
    }
end:
    if (ret == ADXF_ERR_AFS_FILE) {
        PART_ERROR(adxf_err_add_broken, fname);
    }
    pt->range_count = range_count;
    pt->size = pt->next->size + pt->range_count *8 + 20;
    ADXF_Close(adxf);
    return ret;
}

int ADXF_GetPtinfoSize(int ptid)
{
    AdxfGroup *pt;

    pt = adxf_io_work[ptid];
    return pt->size;
}

AdxfFile *adxf_AllocAdxFs(void)
{
    AdxfFile *adxf = NULL;
    int i;

    for (i = 0; i < ADXF_OBJ_MAX; i++) {
        if (adxf_file_work[i].used == FALSE) {
            adxf = &adxf_file_work[i];
            break;
        }
    }
    return adxf;
}

AdxfFile *adxf_CreateAdxFs(void)
{
    AdxfFile *adxf;

    adxf = adxf_AllocAdxFs();
    if (adxf == NULL) {
        return NULL;
    }
    adxf->stat = ADXF_STAT_STOP;
    adxf->stm = NULL;
    adxf->rdstpos = 0;
    adxf->rqsct = 0;
    adxf->rdsct = 0;
    adxf->sjflag = FALSE;
    adxf->sj = NULL;
    adxf->used = TRUE;
    return adxf;
}

int adxf_SetFileInfo(AdxfFile *adxf, char *fname)
{
    int fsize, fnsct, fad;
    int ret;

    ret = ADXSTM_GetFad(fname, &fad);
    if (ret < 0) {
        PART_ERROR(adxf_err_open_find, fname);
        return ret;
    }
    ret = ADXSTM_GetFsizeSct(fname, &fnsct);
    if (ret < 0) {
        PART_ERROR(adxf_err_open_size_sct, fname);
        return ret;
    }
    ret = ADXSTM_GetFsizeByte(fname, &fsize);
    if (ret < 0) {
        PART_ERROR(adxf_err_open_size_byte, fname);
        return ret;
    }
    adxf->ofst = fad;
    adxf->fnsct = fnsct;
    adxf->fsize = fsize;
    return ADXF_ERR_OK;
}

AdxfFile *ADXF_Open(char *fname, void *atr)
{
    AdxfFile *adxf;
    int ret;

    adxf_SetCmdHstry(ADXF_CMD_OPEN, ADXF_HSTRY_ENTRY, (int)fname,
                     (int)atr, ADXF_HSTRY_NO_PRM);
    ADXCRS_Lock();
    adxf = adxf_CreateAdxFs();
    if (adxf != NULL) {
        ret = adxf_SetFileInfo(adxf, fname);
        if (ret < 0) {
            ADXF_Close(adxf);
            adxf = NULL;
        }
    }
    ADXCRS_Unlock();
    adxf_SetCmdHstry(ADXF_CMD_OPEN, ADXF_HSTRY_EXIT, (int)fname, (int)atr,
                     ADXF_HSTRY_NO_PRM);
    return adxf;
}

int adxf_SetAfsFileInfo(AdxfFile *adxf, int ptid, int flid)
{
    int ret;
    int fnsct;
    int ofst;

    ret = ADXF_GetFileRange(ptid, flid, &ofst, &fnsct);
    if (ret < 0) {
        return ADXF_ERR_PRM;
    }
    adxf->ofst = ofst;
    adxf->fnsct = fnsct;
    adxf->fsize = fnsct *ADXF_DEF_SCT_SIZE;
    return ADXF_ERR_OK;
}

AdxfFile *ADXF_OpenAfs(int ptid, int flid)
{
    AdxfFile *adxf;
    int ret;

    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, ADXF_HSTRY_ENTRY, ptid, flid,
                     ADXF_HSTRY_NO_PRM);
    ADXCRS_Lock();
    adxf = adxf_CreateAdxFs();
    if (adxf != NULL) {
        ret = adxf_SetAfsFileInfo(adxf, ptid, flid);
        if (ret < 0) {
            ADXF_Close(adxf);
            adxf = NULL;
        }
    }
    ADXCRS_Unlock();
    adxf_SetCmdHstry(ADXF_CMD_OPEN_AFS, ADXF_HSTRY_EXIT, ptid, flid,
                     ADXF_HSTRY_NO_PRM);
    return adxf;
}

void adxf_CloseSjStm(AdxfFile *adxf)
{
    if (adxf->stm != NULL) {
        ADXSTM_Close(adxf->stm);
        adxf->stm = NULL;
    }
    if (adxf->sj != NULL && adxf->sjflag == FALSE) {
        if (adxf_status == TRUE) {
            adxf_ocbi(adxf->buf, adxf->bsize);
        }
        SJ_Destroy(adxf->sj);
        adxf->sj = NULL;
    }
}

void ADXF_Close(AdxfFile *adxf)
{
    adxf_SetCmdHstry(ADXF_CMD_CLOSE, ADXF_HSTRY_ENTRY, (int)adxf,
                     ADXF_HSTRY_NO_PRM, ADXF_HSTRY_NO_PRM);
    if (adxf == NULL) {
        return;
    }
    ADXCRS_Lock();
    if (adxf->stat == ADXF_STAT_READING) {
        ADXF_Stop(adxf);
    }
    memset(adxf, 0, sizeof(AdxfFile));
    ADXCRS_Unlock();
    adxf_SetCmdHstry(ADXF_CMD_CLOSE, ADXF_HSTRY_EXIT, (int)adxf,
                     ADXF_HSTRY_NO_PRM, ADXF_HSTRY_NO_PRM);
}

int adxf_read_sj32(AdxfFile *adxf, int nsct, Sj *sj)
{
    void *stm;

    if (adxf == NULL) {
        ADXERR_CallErrFunc(adxf_err_read_sj32_adxf_null);
        return ADXF_ERR_PRM;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc(adxf_err_read_sj32_nsct_negative);
        return ADXF_ERR_PRM;
    }
    if (sj == NULL) {
        ADXERR_CallErrFunc(adxf_err_read_sj32_sj_null);
        return ADXF_ERR_PRM;
    }
    if (adxf->stat == ADXF_STAT_READING) {
        return 0;
    }
    if (adxf->stm != NULL) {
        ADXERR_CallErrFunc(adxf_err_read_sj32_stm_busy);
        return ADXF_ERR_FATAL;
    }
    ADXCRS_Lock();
    adxf->rdstpos = adxf->ofst + adxf->skpos;
    adxf->rqsct =
        (nsct < adxf->fnsct - adxf->skpos) ? nsct : adxf->fnsct - adxf->skpos;
    adxf->rdsct = 0;
    stm = ADXSTM_OpenRange(adxf->rdstpos, adxf->rqsct, sj);
    if (stm == NULL) {
        nsct = ADXF_ERR_FATAL;
    } else {
        adxf->stm = stm;
        adxf->stat = ADXF_STAT_READING;
            ADXSTM_Start(adxf->stm);
        nsct = adxf->rqsct;
    }
    ADXCRS_Unlock();
    return nsct;
}

int ADXF_ReadSj32(AdxfFile *adxf, int nsct, Sj *sj)
{
    int ret;

    ADXCRS_Lock();
    ret = adxf_read_sj32(adxf, nsct, sj);
    adxf->sjflag = TRUE;
    ADXCRS_Unlock();
    return ret;
}

int ADXF_ReadNw32(AdxfFile *adxf, int nsct, void *buf)
{
    Sj *sj;
    int ret;
    unsigned int addr;

    adxf_SetCmdHstry(ADXF_CMD_READ_NW32, ADXF_HSTRY_ENTRY, (int)adxf, nsct,
                     (int)buf);
    if (adxf == NULL) {
        ADXERR_CallErrFunc(adxf_err_read_nw32_adxf_null);
        return ADXF_ERR_PRM;
    }
    if (nsct < 0) {
        ADXERR_CallErrFunc(adxf_err_read_nw32_nsct_negative);
        return ADXF_ERR_PRM;
    }
    if (buf == NULL) {
        ADXERR_CallErrFunc(adxf_err_read_nw32_buf_null);
        return ADXF_ERR_PRM;
    }
    addr = (unsigned int)buf;
    if ((addr & (ADXF_DEF_DMA_ALIGN - 1)) != 0) {
        ADXERR_CallErrFunc(adxf_err_read_nw32_buf_align);
        return ADXF_ERR_PRM;
    }
    if (adxf->stat == ADXF_STAT_READING) {
        return 0;
    }
    if (adxf->sj != NULL) {
            ADXERR_CallErrFunc(adxf_err_read_nw32_sj_null);
        return ADXF_ERR_FATAL;
    }
    sj = SJRBF_Create(buf, nsct * ADXF_DEF_SCT_SIZE, 0);
    if (sj == NULL) {
        return ADXF_ERR_INTERNAL;
    }
    adxf->buf = buf;
    adxf->bsize = nsct * ADXF_DEF_SCT_SIZE;
    if (adxf_status == TRUE) {
        adxf_ocbi(adxf->buf, adxf->bsize);
    }
    ADXCRS_Lock();
    if ((ret = adxf_read_sj32(adxf, nsct, sj)) <= 0) {
        SJ_Destroy(sj);
    } else {
        adxf->sj = sj;
    }
    adxf->sjflag = FALSE;
    ADXCRS_Unlock();
    adxf_SetCmdHstry(ADXF_CMD_READ_NW32, ADXF_HSTRY_EXIT, (int)adxf, nsct,
                     (int)buf);
    return ret;
}

int ADXF_Stop(AdxfFile *adxf)
{
    int ofst;

    adxf_SetCmdHstry(ADXF_CMD_STOP, ADXF_HSTRY_ENTRY, (int)adxf,
                     ADXF_HSTRY_NO_PRM, ADXF_HSTRY_NO_PRM);
    if (adxf == NULL) {
        ADXERR_CallErrFunc(adxf_err_stop_adxf_null);
        return ADXF_ERR_PRM;
    }
    if (adxf->stat != ADXF_STAT_STOP) {
        if (adxf->stat == ADXF_STAT_READEND) {
            adxf->stat = ADXF_STAT_STOP;
        } else {
            if (adxf->stm == NULL) {
                ADXERR_CallErrFunc(adxf_err_stop_stm_null);
                return ADXF_ERR_FATAL;
            }
            ADXCRS_Lock();
            ADXSTM_Stop(adxf->stm);
            ADXSTM_GetCurOfst(adxf->stm, &ofst);
            adxf->rdsct = ofst;
            adxf_CloseSjStm(adxf);
            adxf->stat = ADXF_STAT_STOP;
            ADXCRS_Unlock();
            adxf_SetCmdHstry(ADXF_CMD_STOP, ADXF_HSTRY_EXIT, (int)adxf,
                             ADXF_HSTRY_NO_PRM, ADXF_HSTRY_NO_PRM);
        }
    }
    return adxf->skpos;
}

void adxf_ExecOne(AdxfFile *adxf)
{
    int ofst;
    int stat;

    if (adxf->stat != ADXF_STAT_READING) {
        return;
    }
    adxf->stat = ADXSTM_GetStat(adxf->stm);
    ADXSTM_GetCurOfst(adxf->stm, &ofst);
    adxf->rdsct = ofst;
    stat = adxf->stat;
    if (stat == ADXF_STAT_READEND || stat == ADXF_STAT_ERROR) {
        adxf->skpos += adxf->rdsct;
        adxf_CloseSjStm(adxf);
    }
}

void ADXF_ExecServer(void)
{
    int i;
    AdxfFile *adxf;

    ADXCRS_Lock();
    for (i = 0; i < ADXF_OBJ_MAX; i++) {
        adxf = &adxf_file_work[i];
        if (adxf->used == TRUE) {
            adxf_ExecOne(adxf);
        }
    }
    ADXCRS_Unlock();
}

int ADXF_Seek(AdxfFile *adxf, int pos, int type)
{
    adxf_SetCmdHstry(ADXF_CMD_SEEK, ADXF_HSTRY_ENTRY, (int)adxf, pos, type);
    if (adxf == NULL) {
        ADXERR_CallErrFunc(adxf_err_seek_adxf_null);
        return ADXF_ERR_PRM;
    }
    if (adxf->stat == ADXF_STAT_READING) {
        ADXF_Stop(adxf);
    }
    if (type == ADXF_SEEK_SET) {
        adxf->skpos = pos;
    } else if (type == ADXF_SEEK_CUR) {
        adxf->skpos += pos;
    } else if (type == ADXF_SEEK_END) {
        adxf->skpos = adxf->fnsct + pos;
    } else {
        ADXERR_CallErrFunc(adxf_err_seek_type);
        return ADXF_ERR_PRM;
    }
    if (adxf->skpos < 0) {
        adxf->skpos = 0;
    } else if (adxf->skpos > adxf->fnsct) {
        adxf->skpos = adxf->fnsct;
    }
    adxf_SetCmdHstry(ADXF_CMD_SEEK, ADXF_HSTRY_EXIT, (int)adxf, pos, type);
    return adxf->skpos;
}

int ADXF_Tell(AdxfFile *adxf)
{
    if (adxf == NULL) {
        ADXERR_CallErrFunc(adxf_err_tell_adxf_null);
        return ADXF_ERR_PRM;
    }
    return adxf->skpos;
}

int ADXF_GetFsizeSct(AdxfFile *file)
{
    if (file == 0) {
        ADXERR_CallErrFunc(adxf_err_fsize_sct_adxf_null);
        return -3;
    }
    return file->fnsct;
}

int ADXF_GetFsizeByte(AdxfFile *file)
{
    if (file == 0) {
        ADXERR_CallErrFunc(adxf_err_fsize_byte_adxf_null);
        return -3;
    }
    return file->fsize;
}

int ADXF_GetNumReqSct(AdxfFile *file, int *start)
{
    if (file == 0) {
        ADXERR_CallErrFunc(adxf_err_num_req_sct_adxf_null);
        *start = 0;
        return -3;
    }
    *start = file->rdstpos;
    return file->rqsct;
}

int ADXF_GetNumReadSct(AdxfFile *file)
{
    if (file == 0) {
        ADXERR_CallErrFunc(adxf_err_num_read_sct_adxf_null);
        return -3;
    }
    return file->rdsct;
}

int ADXF_GetStat(AdxfFile *file)
{
    if (file == 0) {
        ADXERR_CallErrFunc(adxf_err_get_stat_adxf_null);
        return -3;
    }
    return file->stat;
}

int adxf_ChkPrmGfr(int group, int file)
{
    AdxfGroup *entry;
    if (group < 0 || group >= 256) {
        ADXERR_CallErrFunc(adxf_err_file_range_ptid);
        return -3;
    }
    entry = adxf_io_work[group];
    if (file < 0 || file >= entry->file_count) {
        ADXERR_CallErrFunc(adxf_err_file_range_flid);
        return -3;
    }
    return 0;
}

int ADXF_GetFileRange(int group, int file, int *first, int *count)
{
    int status = adxf_ChkPrmGfr(group, file);
    AdxfGroup *entry;
    int i;
    unsigned short *lengths;
    unsigned int offset;

    if (status < 0) {
        *first = -1;
        *count = -1;
        return status;
    }
    entry = adxf_io_work[group];
    while (entry->next != 0) {
        AdxfRange *ranges = entry->table.ranges;
        for (i = 0; i < entry->range_count; ++i) {
            AdxfRange *range = &ranges[i];
            if (range->file == file) {
                *first = entry->first_sector + range->offset;
                *count = range->size;
                return status;
            }
        }
        entry = entry->next;
    }
    offset = entry->table.lengths[0];
    lengths = &entry->table.lengths[1];
    for (i = 0; i < file; ++i)
        offset += lengths[i];
    *first = offset + entry->first_sector;
    *count = lengths[file];
    return status;
}

void adxf_set_status(int status)
{
    adxf_status = status;
}
