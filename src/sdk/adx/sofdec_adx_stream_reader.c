/* @unit 0c2c3980-0c2c3f60 @fill 00 */
/* CRI ADX stream reads using the Katana GDFS backend. */
typedef signed char Sint8;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
#define TRUE 1
#define FALSE 0
#define NULL ((void *)0)


#define SJ_LIN_FREE 0
#define SJ_LIN_DATA 1

#define SJ_ERR_PRM (-3)

typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;

typedef struct {
    char *data;
    int len;
} SJCK;

typedef struct {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;

typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();

    void (*Destroy)(SJ_OBJ * sj);

    UUID *(*GetUuid)(SJ_OBJ * sj);

    void (*Reset)(SJ_OBJ * sj);

    void (*GetChunk)(SJ_OBJ * sj, int id, int nbyte, SJCK *ck);

    void (*UngetChunk)(SJ_OBJ * sj, int id, SJCK *ck);

    void (*PutChunk)(SJ_OBJ * sj, int id, SJCK *ck);

    int (*GetNumData)(SJ_OBJ * sj, int id);

    int (*IsGetChunk)(SJ_OBJ * sj, int id, int nbyte, int *rbyte);

    void (*EntryErrFunc)(SJ_OBJ * sj, void (*func)(void *obj, int ecode),
                         void *obj);
} SJ_IF;

#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define SJ_GetChunk(sj, id, nbyte, ck)                                         \
    (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_UngetChunk(sj, id, ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_PutChunk(sj, id, ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_GetNumData(sj, id) (*(sj)->vtbl->GetNumData)(sj, id)

void SJ_SplitChunk(SJCK *ck, int nbyte, SJCK *ck1, SJCK *ck2);


#define ADXSTM_OBJ_MAX 32
#define ADXSTM_FNAME_MAX 32
#define DEF_REQ_RD_SCT 32
#define ADXSTM_STAT_STOP 1
#define ADXSTM_STAT_READING 2
#define ADXSTM_STAT_READEND 3
#define ADXSTM_STAT_ERROR 4
#define ADXSTM_SCT_SIZE 2048
#define ADXSTM_SCT_COUNT(bytes) (((bytes) + 2047) / 2048)
typedef struct gdfs_file GdfsFile;
typedef struct _adxstm_obj {
    Sint8 used;
    Sint8 stat;
    Sint8 reading;
    Sint8 reserved;
    SJ_OBJ * sj;
    GdfsFile *file;
    int stsct;
    int ofst;
    int fsize;
    int rdsize;

    int bufsize;
    int rdsct;
    SJCK ck;
    int maxsct;
    int eossct;
    int rdbyte;

    void (*eosfunc)(void *obj);
    void *eosobj;
    char fname[ADXSTM_FNAME_MAX + 4];
} ADXSTM_OBJ;
extern ADXSTM_OBJ adxstmf_obj[ADXSTM_OBJ_MAX];
extern int adxstm_sj_internal_error_cnt;
extern unsigned int adxstm_stop_ticks;
extern char adxstm_open_name_error[];
extern char adxstm_size_error[];
extern char adxstm_open_range_error[];
extern char adxstm_range_name[];
extern char adxstm_open_file_range_error[];
extern char adxstm_read_error[];
extern GdfsFile *gdFsOpen(char *, void *);
extern GdfsFile *gdFsOpenRange(int, int);
extern int gdFsGetFileSize(GdfsFile *, int *);
extern void gdFsClose(GdfsFile *);
extern int gdFsTell(GdfsFile *);
extern int gdFsSeek(GdfsFile *, int, int);
extern void gdFsStopRd(GdfsFile *);
extern int gdFsGetStat(GdfsFile *);
extern int gdFsReqRd32(GdfsFile *, int, void *);
extern int gdFsGetDirInfo(void *, int *);
extern unsigned int syTmrGetCount(void);
extern unsigned int syTmrDiffCount(unsigned int, unsigned int);
extern void *memset(void *, int, unsigned int);
extern char *strncpy(char *, const char *, unsigned int);
extern void ADXERR_CallErrFunc(const char *, ...);
int ADXSTM_Seek(ADXSTM_OBJ *, int);
int ADXSTM_Tell(ADXSTM_OBJ *);
void ADXSTM_Stop(ADXSTM_OBJ *);

int adxstm_init_pool(void)
{
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    return 1;
}

void adxstm_reset(void) {}
void adxstm_finish(void) {}

ADXSTM_OBJ * adxstm_create_gdfs_reader(GdfsFile *file, int ofst, int fsize, SJ_OBJ * sj)
{
    ADXSTM_OBJ * stm;
    int i;
    for (i = 0; i < ADXSTM_OBJ_MAX; i++) {
        if (adxstmf_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == ADXSTM_OBJ_MAX) {
        return NULL;
    }
    stm = &adxstmf_obj[i];
    stm->stat = ADXSTM_STAT_STOP;
    stm->reading = FALSE;
    stm->sj = sj;
    stm->file = file;
    stm->stsct = 0;
    stm->ofst = ofst;
    stm->fsize = fsize;
    stm->maxsct = DEF_REQ_RD_SCT;
    stm->eossct = ADXSTM_SCT_COUNT(stm->fsize);
    stm->used = TRUE;
    stm->bufsize = stm->rdsize = SJ_GetNumData(sj, SJ_LIN_FREE);
    return stm;
}

void adxstm_clear_reader(ADXSTM_OBJ * stm)
{
    memset(stm, 0, sizeof(ADXSTM_OBJ));
}

ADXSTM_OBJ * ADXSTM_OpenFname(char *fname, SJ_OBJ * sj)
{
    GdfsFile *file;
    int fsize;
    ADXSTM_OBJ * stm;

    if ((file = gdFsOpen(fname, NULL)) == NULL) {
        ADXERR_CallErrFunc(adxstm_open_name_error, fname);
        return NULL;
    }
    if (gdFsGetFileSize(file, &fsize) == FALSE) {
        ADXERR_CallErrFunc(adxstm_size_error);
        gdFsClose(file);
        return NULL;
    }
    stm = adxstm_create_gdfs_reader(file, 0, fsize, sj);
    if (stm != NULL) {
        strncpy(stm->fname, fname, ADXSTM_FNAME_MAX);
    }
    return stm;
}

ADXSTM_OBJ * ADXSTM_OpenRange(int fad, int nsct, SJ_OBJ * sj)
{
    GdfsFile *file;
    ADXSTM_OBJ * stm;
    if ((file = gdFsOpenRange(fad, nsct)) == NULL) {
        ADXERR_CallErrFunc(adxstm_open_range_error, fad, nsct);
        return NULL;
    }
    stm = adxstm_create_gdfs_reader(file, 0, nsct * ADXSTM_SCT_SIZE, sj);
    if (stm != NULL) {
        strncpy(stm->fname, adxstm_range_name, ADXSTM_FNAME_MAX);
    }
    return stm;
}

ADXSTM_OBJ * ADXSTM_OpenFileRange(char *fname, int ofst, int nsct, SJ_OBJ * sj)
{
    GdfsFile *file;
    ADXSTM_OBJ * stm;
    if ((file = gdFsOpen(fname, NULL)) == NULL) {
        ADXERR_CallErrFunc(adxstm_open_file_range_error, fname);
        return NULL;
    }
    stm = adxstm_create_gdfs_reader(file, ofst, nsct * ADXSTM_SCT_SIZE, sj);
    if (stm != NULL) {
        strncpy(stm->fname, fname, ADXSTM_FNAME_MAX);
        ADXSTM_Seek(stm, 0);
    }
    return stm;
}

void ADXSTM_Close(ADXSTM_OBJ * stm)
{

    ADXSTM_OBJ *obj = stm;

    if (obj != NULL) {
        ADXSTM_Stop(stm);
        if (obj->file != NULL) {
            gdFsClose(obj->file);
        }
        adxstm_clear_reader(obj);
    }
}

int ADXSTM_Start(ADXSTM_OBJ * stm)
{
    ADXSTM_OBJ * obj = stm;
    if (obj->fsize == 0) {
        obj->rdbyte = 0;
        obj->stsct = 0;
        obj->stat = ADXSTM_STAT_READEND;
    } else {
        obj->stat = ADXSTM_STAT_READING;
        obj->rdbyte = 0;
        obj->stsct = ADXSTM_Tell(stm);
    }
    return 1;
}

void ADXSTM_Stop(ADXSTM_OBJ * stm)
{
    if (stm->reading == TRUE && stm->file != NULL) {
        unsigned int start = syTmrGetCount();
        gdFsStopRd(stm->file);
        adxstm_stop_ticks = syTmrDiffCount(start, syTmrGetCount());
        stm->reading = FALSE;
    }
    stm->stat = ADXSTM_STAT_STOP;
}

int ADXSTM_Tell(ADXSTM_OBJ * stm)
{
    if (stm->file != NULL) {
        return gdFsTell(stm->file) - stm->ofst;
    }
    return 0;
}

int ADXSTM_Seek(ADXSTM_OBJ * stm, int sct)
{
    ADXSTM_OBJ *obj = stm;
    int end = ADXSTM_SCT_COUNT(obj->fsize);
    int pos = (sct <= end) ? sct : end;
    gdFsSeek(obj->file, obj->ofst + pos, 0);
    return ADXSTM_Tell(stm);
}

void ADXSTM_EntryEosFunc(ADXSTM_OBJ * stm, void (*func)(void *obj), void *obj)
{
    stm->eosfunc = func;
    stm->eosobj = obj;
}

void ADXSTM_SetEos(ADXSTM_OBJ * stm, int eossct)
{
    if (eossct >= 0) {
        stm->eossct = eossct;
    } else {
        stm->eossct = ADXSTM_SCT_COUNT(stm->fsize);
    }
}

void adxstm_sj_internal_error(void)
{
    adxstm_sj_internal_error_cnt++;
}

void adxstmf_stat_exec(ADXSTM_OBJ * stm)
{
    SJ_OBJ * sj;
    int stat;
    int nbyte;
    SJCK read;
    SJCK left;
    int pos;
    int end;
    int ndata;
    int nsct;
    int eos;
    int rest;
    int req;

    sj = stm->sj;
    if (stm->reading == TRUE) {
        if ((stat = gdFsGetStat(stm->file)) == 1) {
            nbyte = stm->rdsct * ADXSTM_SCT_SIZE;
            SJ_SplitChunk(&stm->ck, nbyte, &read, &left);
            SJ_PutChunk(sj, SJ_LIN_DATA, &read);
            SJ_UngetChunk(sj, SJ_LIN_FREE, &left);
            if (ADXSTM_Tell(stm) == stm->eossct && stm->eosfunc != NULL) {
                stm->eosfunc(stm->eosobj);
            }
            stm->rdbyte += nbyte;
            stm->reading = FALSE;

            pos = ADXSTM_Tell(stm);
            end = ADXSTM_SCT_COUNT(stm->fsize);
            if (pos >= end) {
                stm->stat = ADXSTM_STAT_READEND;
            }
        } else if (stat == 5) {
            ADXERR_CallErrFunc(adxstm_read_error);
            stm->stat = ADXSTM_STAT_ERROR;
            stm->reading = FALSE;
        }
    }
    if (stm->reading == FALSE) {
        if (sj == NULL || sj->vtbl == NULL) {
            adxstm_sj_internal_error();
        } else {

            ndata = SJ_GetNumData(sj, SJ_LIN_DATA);
            if (ndata < stm->bufsize) {
                SJ_GetChunk(sj, SJ_LIN_FREE, stm->rdsize, &stm->ck);
                nsct = stm->ck.len / ADXSTM_SCT_SIZE;

                eos = stm->eossct;
                pos = ADXSTM_Tell(stm);
                rest = eos;
                rest -= pos;
                req = stm->maxsct;
                if (nsct < rest) {
                    rest = nsct;
                }
                if (rest < req) {
                    req = rest;
                }
                if (req == 0) goto unget;
                stm->rdsct = gdFsReqRd32(stm->file, req, stm->ck.data);
                if (stm->rdsct <= 0) {
                unget:
                    SJ_UngetChunk(sj, SJ_LIN_FREE, &stm->ck);
                } else {
                    stm->reading = TRUE;
                }
            }
        }
    }
}

void ADXSTMF_ExecHndl(ADXSTM_OBJ * stm)
{
    if (stm->stat == ADXSTM_STAT_READING) {
        adxstmf_stat_exec(stm);
    }
}

void ADXSTM_ExecServer(void)
{
    int i;
    ADXSTM_OBJ * stm;

    for (i = 0; i < ADXSTM_OBJ_MAX; i++) {
        stm = &adxstmf_obj[i];
        if (stm->used == TRUE) {
            ADXSTMF_ExecHndl(stm);
        }
    }
}

int ADXSTM_GetStat(ADXSTM_OBJ * stm)
{
    return stm->stat;
}

int ADXSTM_GetCurOfst(ADXSTM_OBJ * stm, int *ofst)
{

    int *out = ofst;
    ADXSTM_OBJ * obj = stm;
    *out = ADXSTM_Tell(stm) - obj->stsct;
    return 1;
}

int ADXSTM_GetBufSize(ADXSTM_OBJ * stm, int *bufsize, int *rdsize)
{
    *bufsize = stm->bufsize;
    *rdsize = stm->rdsize;
    return 1;
}

SJ_OBJ * ADXSTM_GetSj(ADXSTM_OBJ * stm)
{
    return stm->sj;
}

int ADXSTM_SetBufSize(ADXSTM_OBJ * stm, int bufsize, int rdsize)
{
    stm->bufsize = bufsize;
    stm->rdsize = rdsize;
    return 1;
}

int ADXSTM_SetReqRdSize(ADXSTM_OBJ * stm, int nsct)
{
    stm->maxsct = nsct;
    return 1;
}

void ADXSTM_EntryErrFunc(void)
{
}

int ADXSTM_GetFileLen(ADXSTM_OBJ * stm)
{
    return stm->fsize;
}

/* Return and publish the underlying GDFS status. */
void ADXSTM_GetGdfsStat(ADXSTM_OBJ * stream, int *status)
{
    ADXSTM_OBJ * f = stream;
    *status = gdFsGetStat(f->file);
}

/* manual: Publish the first sector returned by GDFS. */
int ADXSTM_GetFad(void *handle, int *fad)
{
    int info[3];
    int result = gdFsGetDirInfo(handle, info);
    *fad = info[0];
    return result;
}

/* manual: Round the GDFS byte count up to a sector count using signed division. */
int ADXSTM_GetFsizeSct(void *handle, int *sectors)
{
    int info[3];
    int result = gdFsGetDirInfo(handle, info);
    *sectors = (info[1] + 2047) / 2048;
    return result;
}

/* manual: Publish the byte count returned by GDFS. */
int ADXSTM_GetFsizeByte(void *handle, int *bytes)
{
    int info[3];
    int result = gdFsGetDirInfo(handle, info);
    *bytes = info[1];
    return result;
}
