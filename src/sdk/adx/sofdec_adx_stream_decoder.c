/* @unit 0c2c3224-0c2c3980 @fill 00 */
/* CRI ADX stream-joint decoder, adapted to the Katana SDK. */
typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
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


#define ADXB_STAT_STOP 0
#define ADXB_STAT_PREP 1
#define ADXB_STAT_EXEC 2
#define ADXB_STAT_END 3
#define ADXB_FORMAT_ADX 0
#define ADXB_FORMAT_WAV 1
#define ADXB_FORMAT_SPSD 2
#define ADXB_FORMAT_AIFF 3
#define ADXB_FORMAT_AU 4
#define ADXSJD_STAT_STOP 0
#define ADXSJD_STAT_DECINFO 1
#define ADXSJD_STAT_DECODE 2
#define ADXSJD_STAT_DECEND 3
#define ADX_END_MARK 0x8001
#define ADX_MARK_LEN 2
#define ADX_HDR_INFO_LEN 16
#define ADX_SWAP16(v) ((((v) >> 8) & 0xff) | (((v) << 8) & 0xff00))
#define ADXT_MAX_NCH 2
typedef struct _adxb_obj *ADXB;
#define ADXSJD_OBJ_MAX 8

#define MAX_HDLEN 0x1000

#define SPSD_LEN 64

#define MAX_OUTLEN 0x4000

#define NO_LIMIT 0x7fffffff

#define NO_TRAP (-1)

#define NO_TRAP_LEFT 0x1fffffff

#define MIN(a, b) (((a) < (b)) ? (a) : (b))

typedef struct _adxsjd_obj {
    Sint8 used;
    Sint8 stat;
    Sint8 maxnch;

    Sint8 endonempty;
    ADXB adxb;
    SJ_OBJ * sji;
    SJ_OBJ * sjo[ADXT_MAX_NCH];
    SJCK ick;
    SJCK ock[ADXT_MAX_NCH];

    int decnsmpl;
    int decdtlen;
    int decpos;
    int maxdecsmpl;

    int trapnsmpl;
    int trapcnt;
    int trapdtlen;
    void (*trapfunc)(void *obj);
    void *trapobj;

    void (*fltfunc)(void *obj, int ch, void *data, int dtlen);
    void *fltobj;
    char spsd[SPSD_LEN];
} ADXSJD_OBJ;

extern ADXSJD_OBJ adxsjd_obj_pool[ADXSJD_OBJ_MAX];
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void adx_buffer_init_pool(void);
extern char *SJRBF_GetBufPtr(SJ_OBJ *);
extern unsigned int SJRBF_GetBufSize(SJ_OBJ *);
extern unsigned int SJRBF_GetXtrSize(SJ_OBJ *);
extern int ADXB_GetFormat(ADXB);
extern int ADXB_GetSfreq(ADXB);
extern int ADXB_GetNumChan(ADXB);
extern int ADXB_GetOutBps(ADXB);
extern int ADXB_GetBlkSmpl(ADXB);
extern int ADXB_GetBlkLen(ADXB);
extern int ADXB_GetTotalNumSmpl(ADXB);
extern int ADXB_GetCof(ADXB);
extern int ADXB_GetNumLoop(ADXB);
extern int ADXB_GetLpInsNsmpl(ADXB);
extern int ADXB_GetLpStartPos(ADXB);
extern int ADXB_GetLpStartOfst(ADXB);
extern int ADXB_GetLpEndPos(ADXB);
extern int ADXB_GetLpEndOfst(ADXB);
extern int ADXB_GetDecDtLen(ADXB);
extern int ADXB_GetDecNumSmpl(ADXB);
extern int ADXB_GetStat(ADXB);
extern ADXB ADXB_Create(int, void *, int, int);
extern void ADXB_EntryGetWrFunc(ADXB, Sint16 *(*)(void *, int *, int *, int *), void *);
extern void ADXB_Destroy(ADXB);
extern void ADXB_Start(ADXB);
extern void ADXB_Stop(ADXB);
extern void ADXB_Reset(ADXB);
extern void ADXB_ExecHndl(ADXB);
extern void ADXB_EntryData(ADXB, Sint8 *, int);
extern int ADXB_DecodeHeader(ADXB, Sint8 *, int);
extern Sint16 *ADXB_GetPcmBuf(ADXB);
Sint16 *adxsjd_get_wr(void *, int *, int *, int *);
int adxsjd_get_block_samples(ADXSJD_OBJ *);
int adxsjd_get_total_samples(ADXSJD_OBJ *);

void adxsjd_init_pool(void)
{
    adx_buffer_init_pool();
    memset(adxsjd_obj_pool, 0, sizeof(adxsjd_obj_pool));
}

void adxsjd_finish_pool(void)
{
    memset(adxsjd_obj_pool, 0, sizeof(adxsjd_obj_pool));
}

void adxsjd_clear(ADXSJD_OBJ * sjd)
{
    sjd->decnsmpl = 0;
    sjd->decdtlen = 0;
    sjd->decpos = 0;
    sjd->maxdecsmpl = NO_LIMIT;
    sjd->trapnsmpl = NO_TRAP;
    sjd->trapcnt = 0;
    sjd->trapdtlen = 0;
    sjd->endonempty = FALSE;
}

ADXSJD_OBJ * ADXSJD_Create(SJ_OBJ * sji, int maxnch, SJ_OBJ * *sjo)
{
    ADXSJD_OBJ * sjd;
    SJ_OBJ * sj;
    int i;
    Sint16 *buf;
    int bsize;

    sj = sjo[0];
    for (i = 0; i < ADXSJD_OBJ_MAX; i++) {
        if (adxsjd_obj_pool[i].used == FALSE) {
            break;
        }
    }
    if (i == ADXSJD_OBJ_MAX) {
        return NULL;
    }
    sjd = &adxsjd_obj_pool[i];
    buf = (Sint16 *)SJRBF_GetBufPtr(sj);
    bsize = SJRBF_GetBufSize(sj) / sizeof(Sint16);
    sjd->adxb = ADXB_Create(maxnch, buf, bsize,
                            bsize + (SJRBF_GetXtrSize(sj) / sizeof(Sint16)));

    ADXB_EntryGetWrFunc(sjd->adxb, adxsjd_get_wr, sjd);
    if (sjd->adxb == NULL) {
        return NULL;
    }
    sjd->sji = sji;
    sjd->maxnch = maxnch;
    for (i = 0; i < maxnch; i++) {
        sjd->sjo[i] = sjo[i];
    }
    sjd->stat = ADXSJD_STAT_STOP;
    adxsjd_clear(sjd);
    sjd->trapfunc = NULL;
    sjd->trapobj = NULL;
    sjd->fltfunc = NULL;
    sjd->fltobj = NULL;
    sjd->used = TRUE;
    return sjd;
}

void ADXSJD_Destroy(ADXSJD_OBJ * sjd)
{
    if (sjd != NULL) {
        if (sjd->adxb != NULL) {
            ADXB_Destroy(sjd->adxb);
        }
        ADXCRS_Lock();
        memset(sjd, 0, sizeof(ADXSJD_OBJ));
        ADXCRS_Unlock();
    }
}

int ADXSJD_GetStat(ADXSJD_OBJ * sjd)
{
    return sjd->stat;
}

void ADXSJD_SetInSj(ADXSJD_OBJ * sjd, SJ_OBJ * sji)
{
    sjd->sji = sji;
}

void ADXSJD_SetOutSj(ADXSJD_OBJ * sjd, int ch, SJ_OBJ * sjo)
{
    sjd->sjo[ch] = sjo;
}

void ADXSJD_SetMaxDecSmpl(ADXSJD_OBJ * sjd, int nsmpl)
{
    sjd->maxdecsmpl = nsmpl;
}

void ADXSJD_Start(ADXSJD_OBJ * sjd)
{
    adxsjd_clear(sjd);
    sjd->stat = ADXSJD_STAT_DECINFO;
}

void ADXSJD_Stop(ADXSJD_OBJ * sjd)
{
    ADXB_Stop(sjd->adxb);
    sjd->stat = ADXSJD_STAT_STOP;
}

void adxsjd_decode_prep(ADXSJD_OBJ * sjd)
{
    ADXB adxb;
    SJ_OBJ * sji;
    SJCK ck1;
    SJCK ck2;
    int hdlen;

    adxb = sjd->adxb;
    sji = sjd->sji;
    SJ_GetChunk(sji, SJ_LIN_DATA, MAX_HDLEN, &ck1);
    if (ck1.len < ADX_HDR_INFO_LEN) {
        goto unget;
    }
    hdlen = ADXB_DecodeHeader(adxb, (Sint8 *)ck1.data, ck1.len);
    if (hdlen == 0 || hdlen > ck1.len) {
    unget:
        SJ_UngetChunk(sji, SJ_LIN_DATA, &ck1);
        return;
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_AU) {
        sjd->endonempty = TRUE;
    }
    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_SPSD) {
        memcpy(sjd->spsd, ck1.data, MIN(ck1.len, SPSD_LEN));
    }
    SJ_SplitChunk(&ck1, hdlen, &ck1, &ck2);
    SJ_PutChunk(sji, SJ_LIN_FREE, &ck1);
    SJ_UngetChunk(sji, SJ_LIN_DATA, &ck2);
    sjd->stat = ADXSJD_STAT_DECODE;
}

Sint16 *adxsjd_get_wr(void *obj, int *wpos, int *nroom, int *nleft)
{
    ADXSJD_OBJ * sjd = obj;
    SJ_OBJ * sjo;
    char *buf;
    int i;
    int n;

    sjo = sjd->sjo[0];
    for (i = 0; i < ADXB_GetNumChan(sjd->adxb); i++) {
        SJ_GetChunk(sjd->sjo[i], SJ_LIN_FREE, MAX_OUTLEN, &sjd->ock[i]);
    }
    buf = SJRBF_GetBufPtr(sjo);
    *wpos = (unsigned long)(sjd->ock[0].data - buf) / sizeof(Sint16);
    n = sjd->ock[0].len / sizeof(Sint16);
    *nroom = MIN(n, sjd->maxdecsmpl);
    if (sjd->trapnsmpl >= 0) {
        *nleft = sjd->trapnsmpl - sjd->trapcnt;
    } else {
        *nleft = NO_TRAP_LEFT;
    }
    return ADXB_GetPcmBuf(sjd->adxb);
}

void adxsjd_decexec_start(ADXSJD_OBJ * sjd)
{
    ADXB adxb;
    SJ_OBJ * sji;
    int nsmpl;
    int n;
    Uint16 mark;

    adxb = sjd->adxb;
    sji = sjd->sji;
    if (sjd->endonempty == TRUE && SJ_GetNumData(sji, SJ_LIN_DATA) == 0) {
        sjd->stat = ADXSJD_STAT_DECEND;
        return;
    }
    SJ_GetChunk(sji, SJ_LIN_DATA, NO_LIMIT, &sjd->ick);

    if (ADXB_GetFormat(adxb) == ADXB_FORMAT_ADX) {
        if (sjd->ick.len >= ADX_MARK_LEN) {
            mark = ADX_SWAP16(*(Sint16 *)sjd->ick.data);
            if (mark == ADX_END_MARK) {
                sjd->stat = ADXSJD_STAT_DECEND;
                SJ_UngetChunk(sji, SJ_LIN_DATA, &sjd->ick);
                return;
            }
        }
    }
    if (sjd->decpos >= adxsjd_get_total_samples(sjd)) {
        sjd->stat = ADXSJD_STAT_DECEND;
        SJ_UngetChunk(sji, SJ_LIN_DATA, &sjd->ick);
        return;
    }
    nsmpl = adxsjd_get_block_samples(sjd);
    n = SJ_GetNumData(sjd->sjo[0], SJ_LIN_FREE) / sizeof(Sint16);
    if (n < nsmpl) {
        SJ_UngetChunk(sji, SJ_LIN_DATA, &sjd->ick);
        return;
    }
    ADXB_EntryData(adxb, (Sint8 *)sjd->ick.data, sjd->ick.len);
    ADXB_Start(adxb);
}

void adxsjd_decexec_end(ADXSJD_OBJ * sjd)
{
    ADXB adxb;
    SJ_OBJ * sji;
    SJCK ck1;
    SJCK ck2;
    int total;
    int dtlen;
    int decn;
    int nsmpl;
    int i;

    adxb = sjd->adxb;
    sji = sjd->sji;
    total = ADXB_GetTotalNumSmpl(adxb);
    dtlen = ADXB_GetDecDtLen(adxb);
    decn = ADXB_GetDecNumSmpl(adxb);
    nsmpl = MIN(decn, total - sjd->decpos);
    SJ_SplitChunk(&sjd->ick, dtlen, &ck1, &ck2);
    SJ_PutChunk(sji, SJ_LIN_FREE, &ck1);
    SJ_UngetChunk(sji, SJ_LIN_DATA, &ck2);
    for (i = 0; i < ADXB_GetNumChan(sjd->adxb); i++) {
        SJ_SplitChunk(&sjd->ock[i], nsmpl * sizeof(Sint16), &ck1, &ck2);
        if (sjd->fltfunc != NULL) {
            sjd->fltfunc(sjd->fltobj, i, ck1.data, ck1.len);
        }
        SJ_PutChunk(sjd->sjo[i], SJ_LIN_DATA, &ck1);
        SJ_UngetChunk(sjd->sjo[i], SJ_LIN_FREE, &ck2);
    }
    sjd->decnsmpl += nsmpl;
    sjd->decdtlen += dtlen;
    sjd->decpos += nsmpl;
    sjd->trapcnt += nsmpl;
    sjd->trapdtlen += dtlen;

    if (sjd->trapnsmpl >= 0) {
        if (sjd->trapcnt >= sjd->trapnsmpl && sjd->trapfunc != NULL) {
            sjd->trapfunc(sjd->trapobj);
        }
    }
    ADXB_Reset(adxb);
}

void adxsjd_decode_exec(ADXSJD_OBJ * sjd)
{
    ADXB adxb;

    adxb = sjd->adxb;
    if (ADXB_GetStat(adxb) == ADXB_STAT_STOP) {
        adxsjd_decexec_start(sjd);
    }
    ADXB_ExecHndl(adxb);
    if (ADXB_GetStat(adxb) == ADXB_STAT_END) {
        adxsjd_decexec_end(sjd);
    }
}

void ADXSJD_ExecHndl(ADXSJD_OBJ * sjd)
{
    if (sjd->stat == ADXSJD_STAT_DECODE) {
        adxsjd_decode_exec(sjd);
    } else if (sjd->stat == ADXSJD_STAT_DECINFO) {
        adxsjd_decode_prep(sjd);
    }
}

void ADXSJD_ExecServer(void)
{
    ADXSJD_OBJ * sjd;
    int i;

    for (i = 0; i < ADXSJD_OBJ_MAX; i++) {
        sjd = &adxsjd_obj_pool[i];
        if (sjd->used == TRUE) {
            ADXSJD_ExecHndl(sjd);
        }
    }
}

int adxsjd_get_decoded_length(ADXSJD_OBJ * sjd)
{
    return sjd->decdtlen;
}

int adxsjd_get_decoded_samples(ADXSJD_OBJ * sjd)
{
    return sjd->decnsmpl;
}

void adxsjd_set_decode_position(ADXSJD_OBJ * sjd, int pos)
{
    sjd->decpos = pos;
}

int adxsjd_get_decode_position(ADXSJD_OBJ * sjd)
{
    return sjd->decpos;
}

void adxsjd_entry_filter_func(ADXSJD_OBJ * sjd,
                         void (*f)(void *obj, int ch, void *data,
                                   int dtlen),
                         void *obj)
{
    sjd->fltfunc = f;
    sjd->fltobj = obj;
}

void adxsjd_entry_trap_func(ADXSJD_OBJ * sjd, void (*func)(void *obj), void *obj)
{
    sjd->trapfunc = func;
    sjd->trapobj = obj;
}

void adxsjd_set_trap_sample_count(ADXSJD_OBJ * sjd, int nsmpl)
{
    sjd->trapnsmpl = nsmpl;
}

int adxsjd_get_trap_sample_count(ADXSJD_OBJ * sjd)
{
    return sjd->trapnsmpl;
}

void adxsjd_set_trap_count(ADXSJD_OBJ * sjd, int cnt)
{
    sjd->trapcnt = cnt;
}

int adxsjd_get_trap_count(ADXSJD_OBJ * sjd)
{
    return sjd->trapcnt;
}

void adxsjd_set_trap_data_length(ADXSJD_OBJ * sjd, int len)
{
    sjd->trapdtlen = len;
}

int adxsjd_get_trap_data_length(ADXSJD_OBJ * sjd)
{
    return sjd->trapdtlen;
}

int adxsjd_get_format(ADXSJD_OBJ * sjd)
{
    return ADXB_GetFormat(sjd->adxb);
}

int adxsjd_get_sample_rate(ADXSJD_OBJ * sjd)
{
    return ADXB_GetSfreq(sjd->adxb);
}

int adxsjd_get_channel_count(ADXSJD_OBJ * sjd)
{
    return ADXB_GetNumChan(sjd->adxb);
}

int adxsjd_get_output_bit_depth(ADXSJD_OBJ * sjd)
{
    return ADXB_GetOutBps(sjd->adxb);
}

int adxsjd_get_block_samples(ADXSJD_OBJ * sjd)
{
    return ADXB_GetBlkSmpl(sjd->adxb);
}

int adxsjd_get_block_length(ADXSJD_OBJ * sjd)
{
    return ADXB_GetBlkLen(sjd->adxb);
}

int adxsjd_get_total_samples(ADXSJD_OBJ * sjd)
{
    return ADXB_GetTotalNumSmpl(sjd->adxb);
}

int adxsjd_get_filter_coefficient(ADXSJD_OBJ * sjd)
{
    return ADXB_GetCof(sjd->adxb);
}

int adxsjd_get_loop_count(ADXSJD_OBJ * sjd)
{
    return ADXB_GetNumLoop(sjd->adxb);
}

int adxsjd_get_loop_insert_samples(ADXSJD_OBJ * sjd)
{
    return ADXB_GetLpInsNsmpl(sjd->adxb);
}

int adxsjd_get_loop_start_sample(ADXSJD_OBJ * sjd)
{
    return ADXB_GetLpStartPos(sjd->adxb);
}

int adxsjd_get_loop_start_offset(ADXSJD_OBJ * sjd)
{
    return ADXB_GetLpStartOfst(sjd->adxb);
}

int adxsjd_get_loop_end_sample(ADXSJD_OBJ * sjd)
{
    return ADXB_GetLpEndPos(sjd->adxb);
}

int adxsjd_get_loop_end_offset(ADXSJD_OBJ * sjd)
{
    return ADXB_GetLpEndOfst(sjd->adxb);
}

char *adxsjd_get_spsd_header(ADXSJD_OBJ * sjd)
{
    return sjd->spsd;
}
