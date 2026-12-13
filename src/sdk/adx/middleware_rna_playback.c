/* @unit 0c2c4b14-0c2c6030 @fill 00 */
/* Adapted from the Sonic Adventure 2 SDK decompilation, middleware/mw_rna.c. */
extern const char rna_error_channel_count[];
extern const char rna_error_missing_joints[];
extern const char rna_error_pool_exhausted[];
extern const char rna_error_port_open[];
extern const char rna_error_bad_handle[];
extern const char rna_error_put_missing_joint[];
extern const char rna_error_transfer_timeout[];
extern const char rna_error_transfer_missing_joint[];
extern const char rna_error_channel_limit[];
extern const char rna_error_effect_channel[];

typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Bool;
#define FALSE 0
#define TRUE 1
#define NULL ((void *)0)
extern void *memset(void *buf, int val, unsigned int size);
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
    long len;
} SJCK;

typedef struct {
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

    void (*GetChunk)(SJ sj, long id, long nbyte, SJCK *ck);

    void (*UngetChunk)(SJ sj, long id, SJCK *ck);

    void (*PutChunk)(SJ sj, long id, SJCK *ck);

    long (*GetNumData)(SJ sj, long id);

    long (*IsGetChunk)(SJ sj, long id, long nbyte, long *rbyte);

    void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, long ecode),
                         void *obj);
} SJ_IF;

#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define SJ_GetChunk(sj, id, nbyte, ck)                                         \
    (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_UngetChunk(sj, id, ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_PutChunk(sj, id, ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_GetNumData(sj, id) (*(sj)->vtbl->GetNumData)(sj, id)

void SJ_SplitChunk(SJCK *ck, long nbyte, SJCK *ck1, SJCK *ck2);

typedef struct _adxrna_obj {
    Uint8 used;
    Uint8 stat;
    Uint8 maxnch;
    Uint8 nch;
    Uint8 ovrflw;
    Uint8 copying;
    Uint8 flush;
    Uint8 pause;
    long bps;
    long sfreq;
    SJ sj[2];
    SJCK ck[2];
    long bufsize;
    long wrpos;
    long rdpos;
    long ndata;
    struct mw_sb *snd;
    long trnsnsmpl;
    long stopsmpl;
    long startsmpl;
    long nplay;
    long ntotal;
    long flshpos;
    long nflsh;
    long flshnsmpl;
    long trnsing;
    long outvol;
    long outpan[2];
    long fxch;
    long fxlev;
    long semi;
    long fine;
    long coff;
    long q;
    long drctlvl;
    long swsave;
    long hold;
} Rna;

#define MW_RNA_SW_TRANSFER 1
#define MW_RNA_PLAY_SHIFT 1
#define MW_RNA_SW_PLAY (1 << MW_RNA_PLAY_SHIFT)
#define MW_RNA_AUTO_SHIFT 2
#define MW_RNA_SW_AUTO (1 << MW_RNA_AUTO_SHIFT)

void mwRnaInit(void);
void mwRnaFinish(void);
Rna *mwRnaCreate(SJ *joints, long channels);
void mwRnaDestroy(Rna *rna);
void mwRnaStart(Rna *rna);
void mwRnaStop(Rna *rna);
void mwRnaSetPlaySw(Rna *rna, long enabled);
void mwRnaSetTransSw(Rna *rna, long enabled);
void mwRnaExecServer(void);
void mwRnaAdjustBuf(Rna *rna);
void mwRnaGetTime(Rna *rna, long *count, long *scale);
long mwRnaGetStat(Rna *rna);
long mwRnaGetNumData(Rna *rna);
void mwRnaSetStartSmpl(Rna *rna, long samples);
void mwRnaSetNumChan(Rna *rna, long channels);
void mwRnaSetBitPerSmpl(Rna *rna, long bits);
long mwRnaGetBitPerSmpl(Rna *rna);
void mwRnaSetSfreq(Rna *rna, long rate);
long mwRnaGetSfreq(Rna *rna);
void mwRnaSetOutVol(Rna *rna, long volume);
long mwRnaGetOutVol(Rna *rna);
void mwRnaSetOutPan(Rna *rna, long channel, long pan);
long mwRnaGetOutPan(Rna *rna, long channel);
void mwRnaSetFx(Rna *rna, long channel, long level);
void mwRnaGetFx(Rna *rna, long *channel, long *level);
void rna_set_output_pitch(Rna *rna, long semitones, long cents);
void mwRnaGetPitch(Rna *rna, long *semitones, long *cents);
void mwRnaSetDrctLvl(Rna *rna, long level);
long mwRnaGetDrctLvl(Rna *rna);
void mwRnaSetFilter(Rna *rna, long cutoff, long resonance);
void mwRnaGetFilter(Rna *rna, long *cutoff, long *resonance);
void mwRnaSetStmHdInfo(Rna *rna, char *header, long *count);

void mw_rna_init_critical_section(void);
void mw_rna_finish_critical_section(void);

void mw_rna_lock_critical_section(long *mask);

void mw_rna_unlock_critical_section(const long *mask);

#define MW_RNA_ERR_MSG_LEN 256

typedef void (*MW_RNA_ERR_FUNC)(void *obj, char *message);
void mwRnaErrEntryFunc_thunk(void (*func)(void *, char *), void *obj);
void mwRnaErrEntryFunc(MW_RNA_ERR_FUNC func, void *obj);

void middleware_mw_rna_err_call_func(const char *format, ...);

#define MW_SB_NUM 8
#define MW_SB_CHAN_MAX 2

#define MW_SB_RING_SIZE 0x4000
#define MW_SB_EX_SIZE 32
#define MW_SB_RING_PITCH 0x4040

#define MW_SB_BLOCK_SIZE 256
#define MW_SB_BLOCK_NUM (MW_SB_RING_SIZE / MW_SB_BLOCK_SIZE)

#define MW_SB_VOL_MIN (-959)

#define MW_SB_PAN_MAX 15

#define MW_SB_LVL_MIN (-42)

#define MW_SB_FX_LVL_OPEN (-45)

#define MW_SB_PITCH_NOTES_MAX 96
#define MW_SB_PITCH_CENTS_MAX 99

#define MW_SB_SD_LVL_MAX 127

#define MW_SB_SD_SEMITONE 256

#define MW_SB_EX_PRM_FX 0
#define MW_SB_EX_PRM_PITCH 1
#define MW_SB_EX_PRM_DRCT_LVL 2
#define MW_SB_EX_PRM_FILTER 3
#define MW_SB_EX_PRM_STM_HD 4

struct mw_sb;

struct mw_sblib_vtbl {
    void *unk_00[3];
    void (*init)(void *obj);
    void (*finish)(void);
    struct mw_sb *(*open_port)(long nch);
};
struct mw_sblib_vtbl *mwsnd_get_driver_interface(void);

struct mw_sb_vtbl {
    void *unk_00[3];
    void (*close_port)(void *mwsnd);
    void (*play)(void *mwsnd);
    void (*stop)(void *mwsnd);
    long (*get_buf_size)(void *mwsnd);
    void (*set_num_chan)(void *mwsnd, long nch);
    long (*get_play_pos)(void *mwsnd, long ch);
    void (*set_sfreq)(void *mwsnd, long sfreq);
    long (*get_sfreq)(void *mwsnd);
    void (*set_bit_per_smpl)(void *mwsnd, long bits);
    long (*get_bit_per_smpl)(void *mwsnd);
    void (*set_vol)(void *mwsnd, long vol);
    long (*get_vol)(void *mwsnd);
    void (*set_pan)(void *mwsnd, long ch, long pan);
    long (*get_pan)(void *mwsnd, long ch);
    void (*set_ex_prm)(void *mwsnd, long kind, long a, long b);
    void (*get_ex_prm)(void *mwsnd, long kind, long *a, long *b);
    void (*trns)(void *mwsnd, long ch, long ofs, void *src, long nsmpl);
    long (*get_trns_stat)(void *mwsnd, long ch);
    long (*adjst_buf_pause)(void *mwsnd, long nsmpl, long *adjusted);
    long (*adjst_buf_dscrd)(void *mwsnd, long nsmpl);
};

struct mw_sb { const struct mw_sb_vtbl *vtbl; };

#define RENDERERS 8
#define MAX_CHANNELS 2

#define NO_AUTO_PLAY 0x7fffffff

#define DMA_BYTES 32
#define BYTE_BITS 8
#define ADPCM_BITS 4

#define SILENCE_BYTES 2048
#define SILENCE_WORDS (SILENCE_BYTES / (long)sizeof(Uint32))

#define ADPCM_SILENCE 0x80808080UL

#define WAIT_POLLS 200
#define WAIT_SPINS 5000

#define DEFAULT_BITS 16
#define DEFAULT_SFREQ 44100
#define DEFAULT_START_SAMPLES 8192
#define MIN_VOLUME (-999)
#define FX_CHANNEL_MAX 16
#define BAD_HANDLE rna_error_bad_handle

extern struct mw_sblib_vtbl *rna_driver;
extern void *rna_driver_context;

extern long rna_wait_count;
extern long rna_pending_count;
extern struct _adxrna_obj rna_handles[RENDERERS];

extern Uint32 rna_silence16[(SILENCE_BYTES + DMA_BYTES) / sizeof(Uint32)];
extern Uint32 rna_silence8[(SILENCE_BYTES + DMA_BYTES) / sizeof(Uint32)];

extern Uint32 rna_transfer_ticks[2];

void mwRnaSetupSnd(struct mw_sblib_vtbl *port, void *obj);
void mwRnaFlush(Rna *rna);
void mwRnaPause(Rna *rna);
void mwRnaContinue(Rna *rna);
long mwRnaIsPause(Rna *rna);
long mwRnaGetTransSw(Rna *rna);
long mwRnaGetPlaySw(Rna *rna);
long mwRnaGetAutoSw(Rna *rna);
long mwRnaGetNumRoom(Rna *rna);

void mwl_rna_set_server_interrupt(void)
{
}

void mwRnaInit(void)
{
    long i;
    Uint32 *silence;
    long words;

    mw_rna_init_critical_section();
    memset(rna_handles, 0, sizeof(rna_handles));
    memset(rna_silence16, 0, sizeof(rna_silence16));
    silence = rna_silence8;

    words = SILENCE_WORDS;
    for (i = 0; i < words; i++) {
        *silence++ = ADPCM_SILENCE;
    }
    if (rna_driver == NULL) {
        rna_driver = mwsnd_get_driver_interface();
    }
    rna_driver->init(rna_driver_context);
    mwl_rna_set_server_interrupt();
    mwRnaErrEntryFunc(NULL, NULL);
}

void mwRnaFinish(void)
{
    long i;
    Uint32 *silence;
    long words;

    for (i = 0; i < RENDERERS; i++) {
        if (rna_handles[i].used == TRUE) {
            mwRnaStop(&rna_handles[i]);
        }
    }
    for (i = 0; i < RENDERERS; i++) {
        if (rna_handles[i].used == TRUE) {
            mwRnaDestroy(&rna_handles[i]);
        }
    }
    memset(rna_handles, 0, sizeof(rna_handles));
    memset(rna_silence16, 0, sizeof(rna_silence16));
    silence = rna_silence8;

    words = SILENCE_WORDS;
    for (i = 0; i < words; i++) {
        *silence++ = ADPCM_SILENCE;
    }
    rna_driver->finish();
    mw_rna_finish_critical_section();
}

void mwRnaSetupSnd(struct mw_sblib_vtbl *port, void *obj)
{
    rna_driver = port;
    rna_driver_context = obj;
}

void mwlRnaSetInitMember(Rna *rna)
{
    rna->stat = 0;
    rna->ovrflw = FALSE;
    rna->copying = FALSE;
    rna->flush = FALSE;
    rna->ndata = 0;
    rna->wrpos = 0;
    rna->rdpos = 0;
    rna->stopsmpl = DEFAULT_START_SAMPLES;
    rna->startsmpl = DEFAULT_START_SAMPLES;
    rna->nplay = 0;
    rna->outvol = 0;
    rna->fxch = -1;
    rna->fxlev = 0;
    rna->semi = 0;
    rna->fine = 0;
    rna->coff = 0;
    rna->q = 0;
    rna->hold = FALSE;
    rna->pause = FALSE;
    rna->swsave = 0;
}

Rna *mwlRnaAlloc(void)
{
    Rna *rna = NULL;
    long i;

    for (i = 0; i < RENDERERS; i++) {
        if (!rna_handles[i].used) {
            rna = &rna_handles[i];
            break;
        }
    }
    return rna;
}

Rna *mwRnaCreate(SJ *joints, long channels)
{
    Rna *rna;
    long mask;
    long i;
    SJ *unused_joints;

    if (channels < 1 || channels > MAX_CHANNELS) {
        middleware_mw_rna_err_call_func(rna_error_channel_count);
        return NULL;
    }
    if (joints == NULL) {
        middleware_mw_rna_err_call_func(rna_error_missing_joints);
        return NULL;
    }

    unused_joints = joints;
    (void)unused_joints;
    for (i = 0; i < channels; i++) {
        if (joints[i] == NULL) {
            middleware_mw_rna_err_call_func(rna_error_missing_joints);
            return NULL;
        }
    }
    mw_rna_lock_critical_section(&mask);
    rna = mwlRnaAlloc();
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(rna_error_pool_exhausted);
    } else {
        rna->nch = channels;
        rna->maxnch = channels;
        for (i = 0; i < channels; i++) {
            rna->sj[i] = joints[i];
        }
        rna->snd = rna_driver->open_port(channels);
        if (rna->snd == NULL) {
            middleware_mw_rna_err_call_func(rna_error_port_open);
            rna = NULL;
        } else {
            mwlRnaSetInitMember(rna);
            mwRnaSetBitPerSmpl(rna, DEFAULT_BITS);
            mwRnaSetSfreq(rna, DEFAULT_SFREQ);
            mwRnaSetNumChan(rna, rna->nch);
            rna->bufsize = rna->snd->vtbl->get_buf_size(rna->snd);
            rna->used = TRUE;
        }
    }
    mw_rna_unlock_critical_section(&mask);
    return rna;
}

void mwRnaDestroy(Rna *rna)
{
    long mask;
    long i;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    mw_rna_lock_critical_section(&mask);
    if (rna->stat != 0) {
        mwRnaStop(rna);
    }
    rna->used = FALSE;
    for (i = 0; i < rna->maxnch; i++) {
        rna->sj[i] = NULL;
    }
    rna->snd->vtbl->close_port(rna->snd);
    memset(rna, 0, sizeof(*rna));
    mw_rna_unlock_critical_section(&mask);
}

void mwRnaStart(Rna *rna)
{
    long mask;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    mw_rna_lock_critical_section(&mask);
    if (rna->stat != 0) {
        mwRnaStop(rna);
    }
    rna->stat = MW_RNA_SW_AUTO;
    rna->stopsmpl = rna->startsmpl;
    mwRnaSetTransSw(rna, TRUE);
    mw_rna_unlock_critical_section(&mask);
}

void mwlRnaClearBuf()
{
}

void mwRnaStop(Rna *rna)
{
    long mask;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    if (rna->stat != 0) {
        mw_rna_lock_critical_section(&mask);
        mwRnaSetPlaySw(rna, FALSE);
        mwRnaSetTransSw(rna, FALSE);
        mwlRnaClearBuf(rna);
        rna->pause = FALSE;
        rna->stat = 0;
        mw_rna_unlock_critical_section(&mask);
    }
}

void mwRnaFlush(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    if (rna->flush != TRUE) {
        rna->flush = TRUE;
    }
}

long mwlRnaStartCopy(Rna *rna, long channel, long pos,
                              void *source, long samples)
{
    if (samples <= 0) {
        return 0;
    }
    rna->snd->vtbl->trns(rna->snd, channel, pos, source, samples);
    rna->trnsing = TRUE;
    return samples;
}

Bool mwlRnaIsCopyEnd(Rna *rna)
{
    Bool done[MAX_CHANNELS];
    Bool complete;
    long status;
    long i;

    if (!rna->trnsing) {
        return FALSE;
    }
    complete = TRUE;

    done[0] = done[1] = TRUE;
    for (i = 0; i < rna->nch; i++) {
        status = rna->snd->vtbl->get_trns_stat(rna->snd, i);
        if (status != TRUE) {
            done[i] = FALSE;
        }
    }
    if (!done[0] || !done[1]) {
        complete = FALSE;
    }
    if (complete == TRUE) {
        rna->trnsing = FALSE;
    }
    return complete;
}

void mwlRnaAddRdPos(Rna *rna)
{
    long previous;
    long position;
    long block;
    long played;
    long remaining;

    previous = rna->rdpos;
    position = rna->snd->vtbl->get_play_pos(rna->snd, 0);
    block = DMA_BYTES / rna->bps * BYTE_BITS;
    rna->rdpos = position / block * block;
    played = rna->rdpos - previous;
    if (played < 0) {
        played += rna->bufsize;
    }
    remaining = rna->ndata - played;
    if (remaining < 0) {
        played = rna->wrpos - previous;
        remaining = 0;
        rna->ovrflw = TRUE;
    }
    if (rna->ovrflw == TRUE && mwRnaGetTransSw(rna) == TRUE) {
        rna->wrpos = rna->rdpos;
        rna->ovrflw = FALSE;
    }
    rna->ndata = remaining;
    rna->nplay += played;
}

void mwlRnaAddWrPos(Rna *rna)
{
    SJCK chunk;
    SJCK consumed;
    SJCK remaining;
    long i;

    for (i = 0; i < rna->nch; i++) {
        if (rna->sj[i] == NULL) {

            middleware_mw_rna_err_call_func(rna_error_put_missing_joint);
        }
    }
    for (i = 0; i < rna->nch; i++) {

        chunk.data = rna->ck[i].data;
        chunk.len = rna->ck[i].len;
        SJ_SplitChunk(&chunk, rna->trnsnsmpl * rna->bps / BYTE_BITS, &consumed,
                      &remaining);
        SJ_PutChunk(rna->sj[i], SJ_LIN_FREE, &consumed);
        SJ_UngetChunk(rna->sj[i], SJ_LIN_DATA, &remaining);
    }
    rna->wrpos = (rna->wrpos + rna->trnsnsmpl) % rna->bufsize;
    rna->ndata += rna->trnsnsmpl;
    rna->ntotal += rna->trnsnsmpl;
    rna->trnsnsmpl = 0;
}

void mwlRnaAddFlshPos(Rna *rna)
{
    rna->flshpos = (rna->flshpos + rna->flshnsmpl) % rna->bufsize;
    rna->nflsh += rna->flshnsmpl;
    rna->flshnsmpl = 0;
}

void mwlRnaWaitTransEnd(Rna *rna)
{
    long poll;
    long spin;

    rna_wait_count = 0;
    for (poll = 0; poll < WAIT_POLLS; poll++) {
        if (mwlRnaIsCopyEnd(rna) == TRUE) {
            break;
        }
        for (spin = 0; spin < WAIT_SPINS; spin++) {
        }
        rna_wait_count++;
    }

    if (poll == WAIT_POLLS) {
        middleware_mw_rna_err_call_func(rna_error_transfer_timeout);
    }
}

void mwRnaSetTransSw(Rna *rna, long enabled)
{
    long mask;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    rna->hold = TRUE;
    if (rna->copying == TRUE) {
        mwlRnaWaitTransEnd(rna);
        if (mwRnaGetTransSw(rna) == TRUE) {
            mwlRnaAddWrPos(rna);
        } else {
            mwlRnaAddFlshPos(rna);
        }
        rna->copying = FALSE;
    }
    mw_rna_lock_critical_section(&mask);
    rna->hold = FALSE;
    if (enabled == FALSE) {
        if (mwRnaGetTransSw(rna) != FALSE) {
            rna->flshpos = rna->wrpos;
            rna->nflsh = 0;
            rna->flshnsmpl = 0;
            rna->stat &= MW_RNA_SW_PLAY | MW_RNA_SW_AUTO;
        }
    } else if (enabled == TRUE) {
        if (mwRnaGetTransSw(rna) != TRUE) {
            rna->wrpos = 0;
            rna->rdpos = 0;
            rna->ndata = 0;
            rna->flush = FALSE;
            rna->trnsing = FALSE;
            rna->nplay = 0;
            rna->ntotal = 0;
            rna->trnsnsmpl = 0;
            rna->ovrflw = FALSE;
            rna->flshpos = rna->wrpos;
            rna->nflsh = 0;
            rna->stat |= MW_RNA_SW_TRANSFER;
        }
    }
    mw_rna_unlock_critical_section(&mask);
}

void mwRnaSetPlaySw(Rna *rna, long enabled)
{
    long mask;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    mw_rna_lock_critical_section(&mask);
    if (enabled == FALSE) {
        if (mwRnaGetPlaySw(rna) != FALSE) {
            rna->snd->vtbl->stop(rna->snd);
            rna->stat &= MW_RNA_SW_TRANSFER | MW_RNA_SW_AUTO;
        }
    } else if (enabled == TRUE) {
        if (mwRnaGetPlaySw(rna) != TRUE) {
            rna->snd->vtbl->play(rna->snd);
            rna->stat |= MW_RNA_SW_PLAY;
        }
    }
    mw_rna_unlock_critical_section(&mask);
}

long rna_start_sample_transfer(Rna *rna)
{
    long block;
    long room;
    long samples;
    long contiguous;

#ifdef NONMATCHING

    long size = 0;
#else
    long size;
#endif
    long i;
    long position;
    char *source;

    block = DMA_BYTES / rna->bps * BYTE_BITS;
    room = rna->bufsize - rna->ndata;
    room = room / block * block;
    for (i = 0; i < rna->nch; i++) {
        if (rna->sj[i] == NULL) {
            middleware_mw_rna_err_call_func(rna_error_transfer_missing_joint);

#ifdef NONMATCHING

            rna->ck[i].len = 0;
            continue;
#endif
        }
        SJ_GetChunk(rna->sj[i], SJ_LIN_DATA, room * rna->bps / BYTE_BITS,
                    &rna->ck[i]);
    }
    if (rna->nch == 1) {
        samples = rna->ck[0].len / rna->bps * BYTE_BITS;
    } else {
        samples = (rna->ck[0].len < rna->ck[1].len ? rna->ck[0].len
                                                   : rna->ck[1].len) /
                  rna->bps * BYTE_BITS;
    }
    samples = samples < room ? samples : room;

    samples = samples < (contiguous = rna->bufsize - rna->wrpos) ? samples
                                                                 : contiguous;
    samples = samples / block * block;
    if (samples <= 0) {
        for (i = 0; i < rna->nch; i++) {
            if (rna->sj[i] == NULL) {
                middleware_mw_rna_err_call_func(rna_error_transfer_missing_joint);

#ifdef NONMATCHING

                continue;
#endif
            }
            SJ_UngetChunk(rna->sj[i], SJ_LIN_DATA, &rna->ck[i]);
        }
        return 0;
    }
    for (i = 0; i < rna->nch; i++) {
        source = rna->ck[i].data;
        position = rna->wrpos;
        rna_transfer_ticks[0] = 0;
        size = mwlRnaStartCopy(rna, i, position, source, samples);
        rna_transfer_ticks[1] = 0;
    }
    rna->trnsnsmpl = size;

    return rna->trnsnsmpl;
}

long mwlRnaInsrtSlntDat(Rna *rna)
{
    long bits;
    long capacity;
    long room;
    long block;
    long contiguous;
    long samples;
    long position;

#ifdef NONMATCHING

    long size = 0;
#else
    long size;
#endif
    Uint32 *silence;
    long i;

    capacity = rna->bufsize;
    room = capacity - rna->ndata - rna->nflsh;
    bits = rna->bps;
    block = DMA_BYTES / bits * BYTE_BITS;
    room = room / block * block;

    samples = room < (contiguous = capacity - rna->flshpos) ? room : contiguous;
    samples = samples < SILENCE_BYTES / bits * BYTE_BITS
                  ? samples
                  : SILENCE_BYTES / bits * BYTE_BITS;
    samples = samples / block * block;
    if (samples <= 0) {
        return 0;
    }
    if (rna->bps == ADPCM_BITS) {
        silence = rna_silence8;
    } else {
        silence = rna_silence16;
    }
    silence = (Uint32 *)(((Uint32)silence + DMA_BYTES) & ~(DMA_BYTES - 1));
    for (i = 0; i < rna->nch; i++) {
        position = rna->flshpos;
        size = mwlRnaStartCopy(rna, i, position, silence, samples);
    }
    rna->flshnsmpl = size;
    return size;
}

void mwlRnaExecSvrHndl(Rna *rna)
{

    if (rna->hold == TRUE) {
        return;
    }
    if (mwRnaGetTransSw(rna) == TRUE && rna->copying == TRUE) {
        if (mwlRnaIsCopyEnd(rna) == TRUE) {
            mwlRnaAddWrPos(rna);
            rna->copying = FALSE;
            rna_pending_count = 0;
        } else {
            rna_pending_count++;
        }
    }
    if (rna->flush == TRUE && rna->copying == FALSE) {
        if (SJ_GetNumData(rna->sj[0], SJ_LIN_DATA) < DMA_BYTES) {
            mwRnaSetTransSw(rna, FALSE);
            rna->flush = FALSE;
        }
    }
    if (mwRnaGetPlaySw(rna) == TRUE) {
        mwlRnaAddRdPos(rna);
    }
    if (mwRnaGetTransSw(rna) == TRUE) {
        if (rna->copying == FALSE && rna_start_sample_transfer(rna) > 0) {
            rna->copying = TRUE;
        }
    } else if (mwRnaGetPlaySw(rna) == TRUE && rna->nflsh < rna->bufsize) {
        if (rna->copying == TRUE && mwlRnaIsCopyEnd(rna) == TRUE) {
            mwlRnaAddFlshPos(rna);
            rna->copying = FALSE;
        }
        if (rna->copying == FALSE && mwlRnaInsrtSlntDat(rna) > 0) {
            rna->copying = TRUE;
        }
    }
    if (rna->stat == (MW_RNA_SW_AUTO | MW_RNA_SW_TRANSFER) &&
        rna->ndata >= rna->stopsmpl && rna->pause == 0) {
        mwRnaSetPlaySw(rna, TRUE);
        rna->stopsmpl = NO_AUTO_PLAY;
    }
    if (rna->stat == (MW_RNA_SW_AUTO | MW_RNA_SW_PLAY) && rna->ndata == 0) {
        mwRnaSetPlaySw(rna, FALSE);
        mwlRnaClearBuf(rna);
    }
}

void mwRnaExecServer(void)
{
    long mask;
    long i;

    mw_rna_lock_critical_section(&mask);
    for (i = 0; i < RENDERERS; i++) {
        if (rna_handles[i].used == TRUE) {
            mwlRnaExecSvrHndl(&rna_handles[i]);
        }
    }
    mw_rna_unlock_critical_section(&mask);
}

void mwRnaPause(Rna *rna)
{
    long mask;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    mw_rna_lock_critical_section(&mask);
    if (rna->pause == 0) {
        rna->swsave =
            (mwRnaGetPlaySw(rna) << MW_RNA_PLAY_SHIFT) | mwRnaGetTransSw(rna);
        mwlRnaAddRdPos(rna);
        mwRnaSetPlaySw(rna, FALSE);
        rna->pause = TRUE;
        if (rna->copying == TRUE) {
            rna->hold = TRUE;
            mw_rna_unlock_critical_section(&mask);
            mwlRnaWaitTransEnd(rna);
            mw_rna_lock_critical_section(&mask);
            rna->hold = FALSE;
        }
        mwRnaAdjustBuf(rna);
    }
    mw_rna_unlock_critical_section(&mask);
}

void mwRnaContinue(Rna *rna)
{
    long mask;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    mw_rna_lock_critical_section(&mask);
    if (rna->pause == TRUE) {
        if (rna->swsave != 0 && rna->swsave != MW_RNA_SW_TRANSFER) {
            mwRnaSetPlaySw(rna, TRUE);
        }
        rna->pause = FALSE;
    }
    mw_rna_unlock_critical_section(&mask);
}

long mwRnaIsPause(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return FALSE;
    }
    return rna->pause;
}

void mwRnaAdjustBuf(Rna *rna)
{
    long adjusted;
    long mask;
    long dropped;
    long position;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    mw_rna_lock_critical_section(&mask);
    if (rna->copying == TRUE) {
        if (mwRnaGetTransSw(rna) == TRUE) {
            mwlRnaAddWrPos(rna);
        } else {
            mwlRnaAddFlshPos(rna);
        }
        rna->copying = FALSE;
    }

    if (rna->rdpos == 0) {
    } else if (rna->ndata > 0) {
        position = rna->rdpos;
        dropped =
            rna->snd->vtbl->adjst_buf_pause(rna->snd, position, &adjusted);
        if (rna->swsave == MW_RNA_SW_PLAY) {
            rna->flshpos =
                (rna->flshpos + rna->bufsize - adjusted) % rna->bufsize;
        }
        rna->wrpos = (rna->wrpos + rna->bufsize - adjusted) % rna->bufsize;
        rna->rdpos = rna->rdpos + dropped - adjusted;
        rna->ndata -= dropped;
    }
    mw_rna_unlock_critical_section(&mask);
}

int rna_discard_data_stub(void)
{
    return 0;
}

void mwRnaGetTime(Rna *rna, long *count, long *scale)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    mwlRnaAddRdPos(rna);
    *count = rna->ntotal - rna->ndata;
    *scale = mwRnaGetSfreq(rna);
}

long mwRnaGetStat(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }
    return rna->stat;
}

long mwRnaGetTransSw(Rna *rna)
{
    long result;
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }

    result = rna->stat & MW_RNA_SW_TRANSFER;
    return result;
}

long mwRnaGetPlaySw(Rna *rna)
{
    long result;
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }

    result = rna->stat & MW_RNA_SW_PLAY;
    result >>= MW_RNA_PLAY_SHIFT;
    return result;
}

long mwRnaGetAutoSw(Rna *rna)
{
    long result;
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }

    result = rna->stat & MW_RNA_SW_AUTO;
    result >>= MW_RNA_AUTO_SHIFT;
    return result;
}

long mwRnaGetNumData(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }
    return rna->ndata;
}

long mwRnaGetNumRoom(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }
    return rna->bufsize - rna->ndata;
}

void mwRnaSetNumChan(Rna *rna, long channels)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    if (channels > rna->maxnch) {
        middleware_mw_rna_err_call_func(rna_error_channel_limit);
        return;
    }
    rna->nch = channels;
    rna->snd->vtbl->set_num_chan(rna->snd, (Sint8)channels);
    if (channels == 1) {
        rna->outpan[0] = 0;
        rna->outpan[1] = 0;
    } else {
        rna->outpan[0] = -MW_SB_PAN_MAX;
        rna->outpan[1] = MW_SB_PAN_MAX;
    }
    mwRnaSetOutPan(rna, 0, rna->outpan[0]);
    mwRnaSetOutPan(rna, 1, rna->outpan[1]);
}

void mwRnaSetStartSmpl(Rna *rna, long samples)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    rna->startsmpl = samples;
}

void mwRnaSetBitPerSmpl(Rna *rna, long bits)
{
    long bytes;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    bytes = rna->bufsize * rna->bps / BYTE_BITS;
    rna->bufsize = bytes / bits * BYTE_BITS;
    rna->snd->vtbl->set_bit_per_smpl(rna->snd, bits);
    rna->bps = bits;
}

void mwRnaSetSfreq(Rna *rna, long rate)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    rna->snd->vtbl->set_sfreq(rna->snd, rate);
    rna->sfreq = rate;
}

void mwRnaSetOutVol(Rna *rna, long volume)
{
    long clamped;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    if (volume >= 0) {
        clamped = 0;
    } else if (volume <= MIN_VOLUME) {
        clamped = MIN_VOLUME;
    } else {
        clamped = volume;
    }
    rna->snd->vtbl->set_vol(rna->snd, clamped);
    rna->outvol = clamped;
}

void mwRnaSetOutPan(Rna *rna, long channel, long pan)
{
    long clamped;

    if (rna == NULL) {
    middleware_mw_rna_err_call_func(BAD_HANDLE);
    return;
    }
    if (pan < -MW_SB_PAN_MAX) {
        clamped = -MW_SB_PAN_MAX;
    } else if (pan > MW_SB_PAN_MAX) {
        clamped = MW_SB_PAN_MAX;
    } else {
        clamped = pan;
    }
    rna->snd->vtbl->set_pan(rna->snd, channel, clamped);
    rna->outpan[channel] = clamped;
}

void mwRnaSetFx(Rna *rna, long channel, long level)
{
    long clamped;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    if (channel < 0 || channel > FX_CHANNEL_MAX) {
        middleware_mw_rna_err_call_func(rna_error_effect_channel);
        return;
    }
    if (level < MW_SB_FX_LVL_OPEN) {
        clamped = MW_SB_FX_LVL_OPEN;
    } else if (level > 0) {
        clamped = 0;
    } else {
        clamped = level;
    }
    rna->snd->vtbl->set_ex_prm(rna->snd, MW_SB_EX_PRM_FX, channel, clamped);
    rna->fxch = channel;
    rna->fxlev = clamped;
}

void rna_set_output_pitch(Rna *rna, long semitones, long cents)
{
    long coarse;
    long fine;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    rna->snd->vtbl->set_ex_prm(rna->snd, MW_SB_EX_PRM_PITCH, semitones, cents);
    rna->snd->vtbl->get_ex_prm(rna->snd, MW_SB_EX_PRM_PITCH, &coarse, &fine);
    rna->semi = coarse;
    rna->fine = fine;
}

void mwRnaSetDrctLvl(Rna *rna, long level)
{
    long clamped;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    if (level < MW_SB_FX_LVL_OPEN) {
        clamped = MW_SB_FX_LVL_OPEN;
    } else if (level > 0) {
        clamped = 0;
    } else {
        clamped = level;
    }
    rna->snd->vtbl->set_ex_prm(rna->snd, MW_SB_EX_PRM_DRCT_LVL, clamped, 0);
    rna->drctlvl = clamped;
}

long mwRnaGetBitPerSmpl(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }
    return rna->bps;
}

long mwRnaGetSfreq(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }
    return rna->sfreq;
}

long mwRnaGetOutVol(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }
    return rna->outvol;
}

long mwRnaGetOutPan(Rna *rna, long channel)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }
    return rna->outpan[channel];
}

void mwRnaGetFx(Rna *rna, long *channel, long *level)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        *channel = -1;
        *level = -1;
        return;
    }
    *channel = rna->fxch;
    *level = rna->fxlev;
}

void mwRnaGetPitch(Rna *rna, long *semitones, long *cents)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        *semitones = -1;
        *cents = -1;
        return;
    }
    *semitones = rna->semi;
    *cents = rna->fine;
}

long mwRnaGetDrctLvl(Rna *rna)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return -1;
    }
    return rna->drctlvl;
}

void mwRnaErrEntryFunc_thunk(void (*func)(void *, char *), void *obj)
{
    mwRnaErrEntryFunc(func, obj);
}

void mwRnaSetFilter(Rna *rna, long cutoff, long resonance)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    rna->coff = cutoff;
    rna->q = resonance;
    rna->snd->vtbl->set_ex_prm(rna->snd, MW_SB_EX_PRM_FILTER, cutoff,
                               resonance);
}

void mwRnaGetFilter(Rna *rna, long *cutoff, long *resonance)
{
    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    *cutoff = rna->coff;
    *resonance = rna->q;
}

void mwRnaSetStmHdInfo(Rna *rna, char *header, long *count)
{
    long unused;
    long bits;
    long rate;
    long volume;
    long pan[MAX_CHANNELS];
    long effect_channel;
    long effect_level;
    long cutoff;
    long resonance;

    if (rna == NULL) {
        middleware_mw_rna_err_call_func(BAD_HANDLE);
        return;
    }
    rna->snd->vtbl->set_ex_prm(rna->snd, MW_SB_EX_PRM_STM_HD, (long)header,
                               0);
    rna->snd->vtbl->get_ex_prm(rna->snd, MW_SB_EX_PRM_STM_HD, count, &unused);
    if (*count > 0) {
        bits = rna->snd->vtbl->get_bit_per_smpl(rna->snd);
        rate = rna->snd->vtbl->get_sfreq(rna->snd);
        volume = rna->snd->vtbl->get_vol(rna->snd);
        pan[0] = rna->snd->vtbl->get_pan(rna->snd, 0);
        pan[1] = rna->snd->vtbl->get_pan(rna->snd, 1);
        rna->snd->vtbl->get_ex_prm(rna->snd, MW_SB_EX_PRM_FX, &effect_channel,
                                   &effect_level);
        rna->snd->vtbl->get_ex_prm(rna->snd, MW_SB_EX_PRM_FILTER, &cutoff,
                                   &resonance);
        mwRnaSetBitPerSmpl(rna, bits);
        mwRnaSetSfreq(rna, rate);
        rna->outvol = volume;
        rna->outpan[0] = pan[0];
        rna->outpan[1] = pan[1];
        rna->fxch = effect_channel;
        rna->fxlev = effect_level;
        rna->coff = cutoff;
        rna->q = resonance;
    }
}
