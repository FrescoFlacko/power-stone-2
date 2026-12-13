/* @unit 0c2b431c-0c2b4c44 @fill 00 */
extern const char adxt_err_set_out_pan[];
extern void ADXERR_CallErrFunc(const char *, ...);
/* Adapted from the supplied Sonic Adventure 2 Sofdec adx_tlk.c reference. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef int Int;
typedef float Float;
typedef Sint32 Bool;
typedef struct _UUID {
    Uint32 Data1;
    Uint16 Data2;
    Uint16 Data3;
    Uint8 Data4[8];
} UUID;
typedef struct {
    char *data;
    Sint32 len;
} SJCK;
typedef struct _sj_obj {
    struct _sj_vtbl *vtbl;
} SJ_OBJ;
typedef SJ_OBJ *SJ;
typedef struct _sj_vtbl {
    void (*QueryInterface)();
    void (*AddRef)();
    void (*Release)();
    void (*Destroy)(SJ sj);
    UUID *(*GetUuid)(SJ sj);
    void (*Reset)(SJ sj);
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
    Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
    void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode),
                         void *obj);
} SJ_IF;

typedef struct _adxstm_obj *ADXSTM;

void ADXSTM_Close(ADXSTM stm);

void ADXSTM_Stop(ADXSTM stm);
void ADXSTM_ExecServer(void);

typedef struct _adx_talk *ADXT;
typedef struct _adxsjd_obj *ADXSJD;
typedef struct _adxrna_obj *ADXRNA;
typedef struct _adxamp_obj *ADXAMP;
typedef struct _adx_talk {
    Sint8 used;
    Sint8 stat;
    Sint8 pmode;
    Sint8 maxnch;
    ADXSJD sjd;
    ADXSTM stm;
    ADXRNA rna;
    SJ sjf;
    SJ sji;
    SJ sjo[2];
    char *ibuf;
    Sint32 ibuflen;
    Sint32 ibufxlen;
    Sint16 *obuf;
    Sint32 obufsize;
    Sint32 obufdist;
    Sint32 svrfreq;
    Sint16 maxsct;
    Sint16 minsct;
    Sint16 outvol;
    Sint16 outpan[2];
    Sint32 maxdecsmpl;
    Sint32 lpcnt;
    Sint32 lp_skiplen;
    Sint32 trp;
    Sint32 wpos;
    Sint32 mofst;
    Sint16 ercode;
    Sint32 edecpos;
    Sint16 edeccnt;
    Sint16 eshrtcnt;
    Sint8 lpflg;
    Sint8 autorcvr;
    Sint8 fltmode;
    Sint8 execflag;
    Sint8 pstwait_flag;
    Sint8 pstready_flag;
    Sint8 pause_flag;
    ADXAMP amp;
    SJ ampsji[2];
    SJ ampsjo[2];
    Sint32 time_ofst;
} ADX_TALK;

void adxt_service_playback_streams(void);
void ADXT_ExecHndl(ADXT adxt);

void ADXT_StartSj(ADXT adxt, SJ sj);
void ADXT_Stop(ADXT adxt);
Sint32 ADXT_GetStat(ADXT adxt);

void ADXT_GetTime(ADXT adxt, Sint32 *ncount, Sint32 *tscale);
Sint32 ADXT_GetTimeReal(ADXT adxt);
Sint32 ADXT_GetNumSmpl(ADXT adxt);
Sint32 ADXT_GetSfreq(ADXT adxt);
Sint32 ADXT_GetNumChan(ADXT adxt);

void ADXT_SetOutPan(ADXT adxt, Sint32 ch, Sint32 pan);
Sint32 ADXT_GetOutPan(ADXT adxt, Sint32 ch);
void ADXT_SetOutVol(ADXT adxt, Sint32 vol);
Sint32 ADXT_GetOutVol(ADXT adxt);

void ADXT_SetSvrFreq(ADXT adxt, Sint32 freq);

void ADXT_SetReloadSct(ADXT adxt, Sint32 minsct);
Sint32 ADXT_GetNumSctIbuf(ADXT adxt);

Sint32 ADXT_IsIbufSafety(ADXT adxt);
void adxt_set_auto_recovery_mode(ADXT adxt, Sint32 rmode);
Sint32 ADXT_IsCompleted(ADXT adxt);
Sint32 adxt_get_error_code(ADXT adxt);
void ADXT_ClearErrCode(ADXT adxt);
Sint32 ADXT_GetLpCnt(ADXT adxt);
void ADXT_SetLpFlg(ADXT adxt, Sint32 flg);
SJ ADXT_GetInputSj(ADXT adxt);
void ADXT_SetWaitPlayStart(ADXT adxt, Sint32 flg);
Sint32 ADXT_IsReadyPlayStart(ADXT adxt);
void ADXT_Pause(ADXT adxt, Sint32 sw);

Sint32 ADXT_DiscardSmpl(ADXT adxt);
void adxt_set_playback_time_offset(ADXT adxt, Sint32 ofst);

Sint32 adxt_check_adx_header(char *adr, Sint32 siz, Sint32 *hdrsiz);
Sint32 adxt_check_adx_endmark(char *adr, Sint32 siz, Sint32 *endsiz);

void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
typedef struct adxahx_player *ADXAHX;

Sint32 ADX_DecodeInfo(Sint8 *hdr, Sint32 hdrsize, Sint16 *dtofs, Sint8 *enc,
                      Sint8 *bps, Sint8 *blklen, Sint8 *nch, Sint32 *sfreq,
                      Sint32 *total, Sint32 *blksmpl);

extern ADX_TALK adx_player_table[8];

void ADXRNA_SetTransSw(ADXRNA rna, Sint32 sw);
void ADXRNA_SetPlaySw(ADXRNA rna, Sint32 sw);
void ADXRNA_GetTime(ADXRNA rna, Sint32 *ncount, Sint32 *tscale);
void ADXRNA_ExecServer(void);
void ADXRNA_SetOutVol(ADXRNA rna, Sint32 vol);
void ADXRNA_SetOutPan(ADXRNA rna, Sint32 ch, Sint32 pan);
Sint32 ADXRNA_DiscardData(ADXRNA rna);

void ADXSJD_SetInSj(ADXSJD sjd, SJ sji);
void ADXSJD_Start(ADXSJD sjd);
void ADXSJD_Stop(ADXSJD sjd);
void ADXSJD_ExecServer(void);

Sint32 adxsjd_get_sample_rate(ADXSJD sjd);
Sint32 adxsjd_get_channel_count(ADXSJD sjd);
Sint32 adxsjd_get_output_bit_depth(ADXSJD sjd);
Sint32 adxsjd_get_total_samples(ADXSJD sjd);

typedef struct _adx_fs {
    Sint8 used;
    Sint8 stat;
    Sint8 sjflag;
    Sint8 rev;
    ADXSTM stm;
    SJ sj;
    Sint32 fnsct;
    Sint32 fsize;
    Sint32 skpos;
    Sint32 rdstpos;
    Sint32 rqsct;
    Sint32 rdsct;
    char *buf;
    Sint32 bsize;
    Sint32 rqrdsct;
    Sint32 ofst;
    char fname[40];
    void *dir;
} ADX_FS;
typedef ADX_FS *ADXF;
typedef struct _adxf_ptinfo {
    struct _adxf_ptinfo *next;
    Sint32 size;
    Sint32 nfile;
    Uint16 nentry;
    Sint8 type;
    Sint8 rev;
    char fname[40];
    void *curdir;
    Sint32 top;
} ADXF_PTINFO;
typedef struct _adxf_add_info {
    Uint16 flid;
    Uint16 fnsct;
    Sint32 ofst;
} ADXF_ADD_INFO;
typedef struct _adxf_cmd_hstry {
    Uint8 cmdid;
    Uint8 fg;
    Uint16 ncall;
    Sint32 prm[3];
} ADXF_CMD_HSTRY;

void ADXF_ExecServer(void);

typedef void (*LSC_ERRFN)(void *obj, char *msg);
typedef void (*LSC_STATFN)(void *obj1, void *obj2);
typedef struct _lsc_sinfo {
    Sint32 sid;
    char fname[40];
    void *dir;
    Sint32 ofst;
    Sint32 fsct;
    Sint32 stat;
    Sint32 rdsct;
} LSC_SINFO;
typedef ADXSTM LSC_FP;
typedef struct _lsc_obj {
    Sint8 used;
    Sint8 stat;
    Sint8 rdflg;
    Sint8 lpflg;
    Sint8 pause;
    Sint8 rsv1;
    Sint16 rsv2;
    SJ sj;
    SJCK ck;
    Sint32 bufmin;
    Sint32 bsize;
    Sint32 wpos;
    Sint32 rpos;
    Sint32 nstm;
    LSC_FP fp;
    Sint32 fsct;
    Sint32 reqsct;
    Sint32 errcnt;
    LSC_SINFO sinfo[16];
} LSC_OBJ;
typedef LSC_OBJ *LSC;

struct _adxrna_obj {
    Uint8 used;
    Uint8 stat;
    Uint8 maxnch;
    Uint8 nch;
    Uint8 ovrflw;
    Uint8 copying;
    Uint8 flush;
    Uint8 pause;
    Sint32 bps;
    Sint32 sfreq;
    SJ sj[2];
    SJCK ck[2];
    Sint32 bufsize;
    Sint32 wrpos;
    Sint32 rdpos;
    Sint32 ndata;
    struct mw_sb *snd;
    Sint32 trnsnsmpl;
    Sint32 stopsmpl;
    Sint32 startsmpl;
    Sint32 nplay;
    Sint32 ntotal;
    Sint32 flshpos;
    Sint32 nflsh;
    Sint32 flshnsmpl;
    Sint32 trnsing;
    Sint32 outvol;
    Sint32 outpan[2];
    Sint32 fxch;
    Sint32 fxlev;
    Sint32 semi;
    Sint32 fine;
    Sint32 coff;
    Sint32 q;
    Sint32 drctlvl;
    Sint32 swsave;
    Sint32 hold;
};

void mwRnaAdjustBuf(ADXRNA rna);

void mwRnaSetFx(ADXRNA rna, Sint32 channel, Sint32 level);
void mwRnaGetFx(ADXRNA rna, Sint32 *channel, Sint32 *level);

void mwRnaGetPitch(ADXRNA rna, Sint32 *semitones, Sint32 *cents);

void mwRnaSetFilter(ADXRNA rna, Sint32 cutoff, Sint32 resonance);
void mwRnaGetFilter(ADXRNA rna, Sint32 *cutoff, Sint32 *resonance);

typedef void (*MW_RNA_ERR_FUNC)(void *obj, char *message);

typedef struct {
    void *(*malloc)(Uint32 size);
    void (*free)(void *ptr);
    void *(*calloc)(Uint32 count, Uint32 size);
    void *(*realloc)(void *ptr, Uint32 size);
} SYS_MALLOC_IF;

typedef enum SYE_CBL_CABLE_TAG {
    SYE_CBL_CABLE_VGA = 0,
    SYE_CBL_CABLE_RESERVED = 1,
    SYE_CBL_CABLE_RGB = 2,
    SYE_CBL_CABLE_VBS = 3
} SYE_CBL_CABLE;

typedef enum SYE_CBL_BROADCAST_TAG {
    SYE_CBL_BROADCAST_NTSC = 0,
    SYE_CBL_BROADCAST_PAL = 1,
    SYE_CBL_BROADCAST_PALM = 2,
    SYE_CBL_BROADCAST_PALN = 3
} SYE_CBL_BROADCAST;

typedef enum SYE_CBL_TAG {
    SYE_CBL_NTSC = 0,
    SYE_CBL_VGA = 1,
    SYE_CBL_PAL = 2
} SYE_CBL;

typedef Uint32 SY_CACHE_FORM;

typedef struct PDS_PERIPHERALINFO {
    Uint32 type;
    Uint32 reserved[3];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} PDS_PERIPHERALINFO;
typedef struct PDS_PERIPHERAL {
    Uint32 id;
    Uint32 support;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint16 r, l;
    Sint16 x1, y1, x2, y2;
    char *name;
    void *extend;
    Uint32 old;
    struct PDS_PERIPHERALINFO *info;
} PDS_PERIPHERAL;

typedef PDS_PERIPHERAL NJS_PERIPHERAL;

typedef Uint16 SY_TMR_CLOCK;

typedef Uint32 SY_INT_MODE;

typedef Uint32 SYMMU;
typedef Sint8 SY_MMU_PAGESIZE;
typedef Sint8 SY_MMU_CACHE;

typedef struct GDS_FS_HANDLE *GDFS;
typedef struct GDS_FS_DIRREC_TBL *GDFS_DIRREC;
typedef struct GDS_FS_WORK GDFS_WORK;
typedef struct GDS_DCF GD_DCF;
typedef struct GDS_FS_LIF GDFS_LIF;
typedef void (*GDFS_FUNC)(void *obj);
typedef void (*GDFS_ERRFUNC)(void *obj, Sint32 err);
typedef struct GDS_FS_HANDLE {
    GDFS_WORK *wk;
    Sint32 fid;
    Sint32 fad;
    Sint32 fsize;
    Sint32 fsctsize;
    Sint32 ofs;
    Sint32 trnsed;
    Sint32 rsize;
    Sint32 trsize;
    GDFS_FUNC rdendcb;
    void *rdcb_1st;
    GDFS_FUNC trendcb;
    void *trcb_1st;
    GDFS_ERRFUNC errcb;
    void *errcb_1st;
    Sint32 gdchn;
    volatile Sint32 gdchn_wait;
    Sint32 ex_errcode;
    Sint16 act;
    Sint16 trflag;
    Sint16 used;
    Sint16 tmode;
    Sint16 stat;
    Sint16 err;
} GDFS_HANDLE;
typedef struct GDS_FS_DIRREC_ENT {
    Sint32 fad;
    Sint32 fsize;
    Uint8 flag;
    Uint8 sid;
    Sint8 fname[(30 + 1) + 1];
    Sint8 pad[2];
} GDFS_DIRREC_ENT;
typedef struct GDS_FS_DIRREC_TBL {
    Sint32 dir_num;
    Sint32 max_ent;
    Sint32 dir_fad;
    Sint32 pad;
    GDFS_DIRREC_ENT dirrec_tbl[1];
} GDFS_DIRREC_TBL;
typedef struct GDS_FS_DIRINFO {
    Sint32 fad;
    Sint32 fsize;
    Uint8 flag;
    Uint8 pad[3];
} GDFS_DIRINFO;
typedef struct GDS_FS_DAINFO {
    Sint32 track;
    Sint32 min;
    Sint32 sec;
    Sint32 frame;
    Sint32 fad;
} GDFS_DAINFO;
struct GDS_FS_WORK {
    Sint32 max_open;
    Sint32 pathtbl_fad;
    Sint32 pathtbl_size;
    GD_DCF *dcf;
    GDFS_DIRREC curdir;
    GDFS syshdl;
    GDFS hndtbl;
    volatile GDFS now_work;
    volatile Sint32 f_svr;
    GDFS_ERRFUNC g_errcb;
    void *g_errcb_1st;
    Sint32 gdc_ver;
    Sint32 errstat;
    Sint32 istray;
    Sint16 f_init;
    Sint16 daplayed;
    GDFS_LIF *liftbl;
    Uint32 sctbuf[((2048 * 2) + 64) / 4];
    GDFS_HANDLE hndlist[1];
};

Sint32 adxt_get_pause_buffer_limit(void);

extern Sint32 adxt_server_flag;
extern Sint32 adxt_server_sjd_flag;
extern Sint32 adxt_server_rna_flag;
extern Sint32 adxt_server_adxf_flag;
extern Sint32 adxt_server_stm_flag;
extern Sint32 adxt_server_handles_flag;


#define ADXT_WORK_ALIGN 32
#define ADXT_MAX_OBJ 8
#define ADXT_OBUF_SIZE 8192
#define ADXT_OBUF_DIST 8224
#define ADXT_IBUF_XLEN 36
#define ADXSTM_SCT_SIZE 2048
#define ADXT_DEF_SVRFREQ 60
#define ADXT_PAN_AUTO (-128)
#define ADXT_RMODE_STOP 1
#define PREP_RDSCT 25
#define ADXT_PMODE_FNAME 0
#define ADXT_STAT_DECINFO 1
#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef NULL
#define NULL 0
#endif

extern ADX_TALK adx_player_table[];
extern void *memset(void *s, int c, unsigned int n);
extern SJ SJRBF_Create(char *buf, Sint32 bsize, Sint32 xsize);
extern ADXSJD ADXSJD_Create(SJ sji, Sint32 maxnch, SJ *sjo);
extern ADXRNA mwRnaCreate_thunk(SJ *sjo, Sint32 maxnch);
extern void ADXRNA_Destroy(ADXRNA rna);
extern void ADXSJD_Destroy(ADXSJD sjd);
extern void ADXAMP_Destroy(ADXAMP amp);
extern void ADXSTM_SetBufSize(ADXSTM stm, Sint32 minsct, Sint32 maxsct);
extern void ADXSTM_SetEos(ADXSTM stm, Sint32 eos);
extern void ADXSTM_Start(ADXSTM stm);

void ADXT_Destroy(struct _adx_talk *adxt);
void adxt_start_sj(struct _adx_talk *adxt, struct _sj_obj *sj);
void adxt_start_stm(struct _adx_talk *adxt);

void *adxt_create_stream_handle(long maxnch, void *work, long worksize)
{
    ADXT adxt;
    char *buf;
    Sint32 size;
    Sint32 i;

    buf = (char *)(((Uint32)work + ADXT_WORK_ALIGN - 1) & ~(ADXT_WORK_ALIGN - 1));
    size = worksize - (buf - (char *)work);
    for (i = 0; i < ADXT_MAX_OBJ; i++) {
        if (adx_player_table[i].used == FALSE) {
            break;
        }
    }
    if (i == ADXT_MAX_OBJ) {
        return NULL;
    }
    adxt = &adx_player_table[i];
    memset(adxt, 0, sizeof(ADX_TALK));
    adxt->maxnch = maxnch;
    adxt->ibuf = buf + (ADXT_OBUF_DIST * maxnch * sizeof(Sint16));
    adxt->ibuflen =
        (size - (ADXT_OBUF_DIST * maxnch * sizeof(Sint16)) - ADXT_IBUF_XLEN) /
        ADXSTM_SCT_SIZE * ADXSTM_SCT_SIZE;
    adxt->ibufxlen = ADXT_IBUF_XLEN;
    adxt->obuf = (Sint16 *)buf;
    adxt->obufsize = ADXT_OBUF_SIZE;
    adxt->obufdist = ADXT_OBUF_DIST;
    adxt->sji = adxt->sjf = SJRBF_Create(adxt->ibuf, adxt->ibuflen, adxt->ibufxlen);
    if (adxt->sji == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    for (i = 0; i < maxnch; i++) {
        adxt->sjo[i] =
            SJRBF_Create((char *)(adxt->obuf + (adxt->obufdist * i)),
                         adxt->obufsize * sizeof(Sint16),
                         (adxt->obufdist - adxt->obufsize) * sizeof(Sint16));
        if (adxt->sjo[i] == NULL) {
            ADXT_Destroy(adxt);
            return NULL;
        }
    }
    if ((adxt->sjd = ADXSJD_Create(adxt->sji, maxnch, adxt->sjo)) == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    if ((adxt->rna = mwRnaCreate_thunk(adxt->sjo, maxnch)) == NULL) {
        ADXT_Destroy(adxt);
        return NULL;
    }
    adxt->svrfreq = ADXT_DEF_SVRFREQ;
    adxt->maxsct = adxt->ibuflen / ADXSTM_SCT_SIZE;
    adxt->minsct = adxt->maxsct * 0.8500000238418579f;
    adxt->outvol = 0;
    for (i = 0; i < maxnch; i++) {
        adxt->outpan[i] = ADXT_PAN_AUTO;
    }
    adxt->lpflg = TRUE;
    adxt->trp = 0;
    adxt->wpos = 0;
    adxt->mofst = 0;
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
    adxt->autorcvr = ADXT_RMODE_STOP;
    adxt->pause_flag = FALSE;
    adxt->time_ofst = 0;
    adxt->used = TRUE;
    return adxt;
}

void ADXT_Destroy(struct _adx_talk *adxt)
{
    Sint32 i;

    if (adxt == NULL) {
        return;
    }
    ADXT_Stop(adxt);
    if (adxt->rna != NULL) {
        ADXRNA_Destroy(adxt->rna);
    }
    if (adxt->sjd != NULL) {
        ADXSJD_Destroy(adxt->sjd);
    }
    if (adxt->stm != NULL) {
        ADXSTM_Close(adxt->stm);
    }
    ADXCRS_Lock();
    if (adxt->sjf != NULL) {
        adxt->sjf->vtbl->Destroy(adxt->sjf);
    }
    for (i = 0; i < adxt->maxnch; i++) {
        if (adxt->sjo[i] != NULL) {
            adxt->sjo[i]->vtbl->Destroy(adxt->sjo[i]);
        }
        if (adxt->ampsji[i] != NULL) {
            adxt->ampsji[i]->vtbl->Destroy(adxt->ampsji[i]);
        }
        if (adxt->ampsjo[i] != NULL) {
            adxt->ampsjo[i]->vtbl->Destroy(adxt->ampsjo[i]);
        }
    }
    if (adxt->amp != NULL) {
        ADXAMP_Destroy(adxt->amp);
    }
    memset(adxt, 0, sizeof(ADX_TALK));
    adxt->used = FALSE;
    ADXCRS_Unlock();
}

void adxt_start_sj(struct _adx_talk *adxt, struct _sj_obj *sj)
{
    Sint32 i;

    for (i = 0; i < adxt->maxnch; i++) {
        adxt->sjo[i]->vtbl->Reset(adxt->sjo[i]);
    }
    ADXSJD_SetInSj(adxt->sjd, sj);
    adxt->sji = sj;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = ADXT_STAT_DECINFO;
    adxt->lpcnt = 0;
    adxt->pstready_flag = FALSE;
}

void adxt_start_stm(struct _adx_talk *adxt)
{
    ADXSTM_SetBufSize(adxt->stm, adxt->minsct * ADXSTM_SCT_SIZE,
                      adxt->maxsct * ADXSTM_SCT_SIZE);
    ADXSTM_SetEos(adxt->stm, PREP_RDSCT);
    ADXSTM_Start(adxt->stm);
    adxt_start_sj(adxt, adxt->sjf);
    adxt->pmode = ADXT_PMODE_FNAME;
}

void ADXT_StartSj(struct _adx_talk *adxt, struct _sj_obj *sj)
{
    Sint32 i;
    ADXT_Stop(adxt);
    ADXCRS_Lock();
    for (i = 0; i < adxt->maxnch; i++) {
        SJ joint = adxt->sjo[i];
        joint->vtbl->Reset(joint);
    }
    ADXSJD_SetInSj(adxt->sjd, sj);
    adxt->sji = sj;
    ADXSJD_Start(adxt->sjd);
    adxt->stat = 1;
    adxt->pmode = 3;
    adxt->lpcnt = 0;
    ADXCRS_Unlock();
}

void ADXT_Stop(struct _adx_talk *adxt)
{
    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, 0);
    ADXRNA_SetPlaySw(adxt->rna, 0);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->stm != 0) {
        ADXSTM_Stop(adxt->stm);
        ADXSTM_Close(adxt->stm);
        (*(adxt->sji)->vtbl->Reset)(adxt->sji);
        adxt->stm = 0;
    }
    if (adxt->pmode == 2 && adxt->sji != 0) {
        (*(adxt->sji)->vtbl->Destroy)(adxt->sji);
    }
    adxt->sji = 0;
    adxt->stat = 0;
    ADXCRS_Unlock();
}
Sint32 ADXT_GetStat(struct _adx_talk *adxt)
{
    return adxt->stat;
}

void ADXT_GetTime(struct _adx_talk *adxt, long *ncount, long *tscale)
{
    if (adxt->stat == 3 || adxt->stat == 4) {
        ADXRNA_GetTime(adxt->rna, ncount, tscale);
    } else if (adxt->stat == 5) {
        *ncount = adxsjd_get_total_samples(adxt->sjd);
        *tscale = adxsjd_get_sample_rate(adxt->sjd);
        *ncount *= 16 / adxsjd_get_output_bit_depth(adxt->sjd);
    } else {
        *ncount = 0;
        *tscale = 1;
    }
    *ncount += adxt->time_ofst;
}
Sint32 ADXT_GetTimeReal(struct _adx_talk *adxt)
{
    Sint32 ncount;
    Sint32 tscale;
    ADXT_GetTime(adxt, &ncount, &tscale);
    return (Float)ncount / (Float)tscale * 100.0F;
}
Sint32 ADXT_GetNumSmpl(struct _adx_talk *adxt)
{
    if (adxt->stat >= 2) {
        return adxsjd_get_total_samples(adxt->sjd);
    }
    return 0;
}
Sint32 ADXT_GetSfreq(struct _adx_talk *adxt)
{
    if (adxt->stat >= 2) {
        return adxsjd_get_sample_rate(adxt->sjd);
    }
    return 0;
}
Sint32 ADXT_GetNumChan(struct _adx_talk *adxt)
{
    if (adxt->stat >= 2) {
        return adxsjd_get_channel_count(adxt->sjd);
    }
    return 0;
}

void ADXT_SetOutPan(struct _adx_talk *adxt, long ch, long pan)
{
    adxt->outpan[ch] = pan;
    if (ch < adxt->maxnch) {
        ADXRNA_SetOutPan(adxt->rna, ch, pan);
    } else {
        ADXERR_CallErrFunc(adxt_err_set_out_pan);
    }
}
Sint32 ADXT_GetOutPan(struct _adx_talk *adxt, long ch)
{
    return adxt->outpan[ch];
}
void ADXT_SetOutVol(struct _adx_talk *adxt, long vol)
{
    adxt->outvol = vol;
    ADXRNA_SetOutVol(adxt->rna, vol);
}
Sint32 ADXT_GetOutVol(struct _adx_talk *adxt)
{
    return adxt->outvol;
}
void ADXT_SetSvrFreq(struct _adx_talk *adxt, long freq)
{
    adxt->svrfreq = freq;
}

void ADXT_SetReloadSct(struct _adx_talk *adxt, long minsct)
{
    adxt->minsct = minsct;
}
Sint32 ADXT_GetNumSctIbuf(struct _adx_talk *adxt)
{
    /* The original has no return value on the no-input path. */
    if (adxt->sji != ((void *)0)) {
        return (*(adxt->sji)->vtbl->GetNumData)(adxt->sji, 1) / 2048;
    }
}

Sint32 ADXT_IsIbufSafety(struct _adx_talk *adxt)
{
    Sint32 nbyte;
    if (adxt->sji != ((void *)0)) {
        nbyte = (*(adxt->sji)->vtbl->GetNumData)(adxt->sji, 1);
        if (nbyte >= adxt->minsct * 2048) {
            return (1);
        }
    }
    return (0);
}
void adxt_set_auto_recovery_mode(struct _adx_talk *adxt, long rmode)
{
    adxt->autorcvr = rmode;
}
Sint32 ADXT_IsCompleted(struct _adx_talk *adxt)
{
    if (adxt->stat == 5) {
        return (1);
    }
    return (0);
}
void adxt_service_playback_streams(void)
{
    Sint32 i;
    ADXT adxt;

    ADXSJD_ExecServer();
    adxt_server_sjd_flag = 0;
    ADXRNA_ExecServer();
    adxt_server_rna_flag = 0;
    ADXF_ExecServer();
    adxt_server_adxf_flag = 0;
    ADXSTM_ExecServer();
    adxt_server_stm_flag = 0;
    for (i = 0; i < 8; i++) {
        adxt = &adx_player_table[i];
        if (adxt->used == 1) {
            ADXT_ExecHndl(adxt);
        }
    }
    adxt_server_handles_flag = 0;
    adxt_server_flag = 0;
}
Sint32 adxt_get_error_code(struct _adx_talk *adxt)
{
    return adxt->ercode;
}
void ADXT_ClearErrCode(struct _adx_talk *adxt)
{
    adxt->ercode = 0;
    adxt->edecpos = 0;
    adxt->edeccnt = 0;
    adxt->eshrtcnt = 0;
}
Sint32 ADXT_GetLpCnt(struct _adx_talk *adxt)
{
    return adxt->lpcnt;
}
void ADXT_SetLpFlg(struct _adx_talk *adxt, long flg)
{
    adxt->lpflg = flg;
}
SJ ADXT_GetInputSj(struct _adx_talk *adxt)
{
    return adxt->sji;
}
void ADXT_SetWaitPlayStart(struct _adx_talk *adxt, long flg)
{
    adxt->pstwait_flag = flg;
}
Sint32 ADXT_IsReadyPlayStart(struct _adx_talk *adxt)
{
    return adxt->pstready_flag;
}
void ADXT_Pause(struct _adx_talk *adxt, long sw)
{
    Sint32 stat = ADXT_GetStat(adxt);
    Sint32 i;
    adxt->pause_flag = sw;
    if (stat == 3 || stat == 4) {
        if (sw == 1) {
            ADXRNA_SetPlaySw(adxt->rna, 0);
            for (i = 0; i < 500000; i++) {
            }
            mwRnaAdjustBuf(adxt->rna);
        } else {
            ADXRNA_SetPlaySw(adxt->rna, 1);
        }
    }
}

extern void mwRnaSetFx(ADXRNA, Sint32, Sint32);
extern void mwRnaGetFx(ADXRNA, Sint32 *, Sint32 *);
extern void mwRnaSetFilter(ADXRNA, Sint32, Sint32);
extern void mwRnaGetFilter(ADXRNA, Sint32 *, Sint32 *);
extern void rna_set_output_pitch(ADXRNA, Sint32, Sint32);
extern void mwRnaGetPitch(ADXRNA, Sint32 *, Sint32 *);
extern void adx_error_set_callback(void (*)(void *, char *), void *);

void adxt_set_output_effect(struct _adx_talk *adxt, long channel, long level)
{
    mwRnaSetFx(adxt->rna, channel, level);
}

void adxt_get_output_effect(struct _adx_talk *adxt, long *channel, long *level)
{
    mwRnaGetFx(adxt->rna, channel, level);
}

void adxt_set_output_filter(struct _adx_talk *adxt, long coefficient, long q)
{
    mwRnaSetFilter(adxt->rna, coefficient, q);
}

void adxt_get_output_filter(struct _adx_talk *adxt, long *coefficient, long *q)
{
    mwRnaGetFilter(adxt->rna, coefficient, q);
}

void adxt_set_output_transpose(struct _adx_talk *adxt, long semitones, long detune)
{
    rna_set_output_pitch(adxt->rna, semitones, detune);
}

void adxt_get_output_transpose(struct _adx_talk *adxt, long *semitones, long *detune)
{
    mwRnaGetPitch(adxt->rna, semitones, detune);
}

void adxt_set_error_callback(void (*callback)(void *, char *), void *object)
{
    adx_error_set_callback(callback, object);
}

Sint32 adxt_get_pause_buffer_limit(void)
{
    return 0x4000;
}
Sint32 ADXT_DiscardSmpl(struct _adx_talk *adxt)
{
    Sint32 ndiscard;
    if (!adxt->pause_flag) {
        return 0;
    }
    ndiscard = ADXRNA_DiscardData(adxt->rna);
    adxt_service_playback_streams();
    return ndiscard;
}
void adxt_set_playback_time_offset(struct _adx_talk *adxt, long ofst)
{
    adxt->time_ofst = ofst;
}

Sint32 adxt_check_adx_header(char *adr, long siz, long *hdrsiz)
{
    Sint16 dtofs;
    Sint8 enc;
    Sint8 bps;
    Sint8 blklen;
    Sint8 nch;
    Sint32 sfreq;
    Sint32 total;
    Sint32 blksmpl;
    Uint16 mark;
    Sint32 ret;
    if (siz < 2) {
        return (0);
    }
    mark = ((((*(Uint16 *)adr) >> 8) & 0xff) | (((*(Uint16 *)adr) << 8) & 0xff00));
    if (mark != 0x8000) {
        return (0);
    }
    ret = ADX_DecodeInfo((Sint8 *)adr, siz, &dtofs, &enc, &bps, &blklen, &nch,
                         &sfreq, &total, &blksmpl);
    if (ret < 0) {
        return (0);
    }
    *hdrsiz = dtofs;
    return (1);
}
Sint32 adxt_check_adx_endmark(char *adr, long siz, long *endsiz)
{
    Uint16 mark;
    if (siz < 2) {
        return (0);
    }
    mark = ((((*(Uint16 *)adr) >> 8) & 0xff) | (((*(Uint16 *)adr) << 8) & 0xff00));
    if (mark != 0x8001) {
        return (0);
    }
    *endsiz = siz;
    return (1);
}
