/* @unit 0c2c2970-0c2c2cac @fill 00 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef float Float;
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
    void (*GetChunk)(SJ sj, Sint32 id, Sint32 nbyte, SJCK *ck);
    void (*UngetChunk)(SJ sj, Sint32 id, SJCK *ck);
    void (*PutChunk)(SJ sj, Sint32 id, SJCK *ck);
    Sint32 (*GetNumData)(SJ sj, Sint32 id);
    Sint32 (*IsGetChunk)(SJ sj, Sint32 id, Sint32 nbyte, Sint32 *rbyte);
    void (*EntryErrFunc)(SJ sj, void (*func)(void *obj, Sint32 ecode),
                         void *obj);
} SJ_IF;
typedef struct _adxamp_obj *ADXAMP;
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
typedef unsigned long size_t;
extern void *memset(void *s, int c, size_t n);
typedef struct _adxamp_obj {
    Sint8 used;
    Sint8 stat;
    Sint8 maxnch;
    SJ sji[2];
    SJ sjo[2];
    Sint32 nsmpl[2];
    Sint32 nch;
    Sint32 sfreq;
    Float frmlen;
    Float frmprd;
    Sint32 nfrm;
} ADXAMP_OBJ;
typedef struct {
    Sint32 peak;
    Sint32 pos;
    Sint32 sfreq;
    Sint32 nsmpl;
} AMP_FRAME;
extern Sint32 adxamp_init_count;
extern ADXAMP_OBJ adxamp_objects[8];
typedef struct _adxamp_obj * sa2__adxamp_obj_p1;
void ADXAMP_Init(void);
void ADXAMP_Finish(void);
sa2__adxamp_obj_p1 ADXAMP_Create(long maxnch, SJ_OBJ * *sji, SJ_OBJ * *sjo);
void ADXAMP_Destroy(struct _adxamp_obj * amp);
long ADXAMP_GetStat(struct _adxamp_obj * amp);
void ADXAMP_Start(struct _adxamp_obj * amp);
void ADXAMP_Stop(struct _adxamp_obj * amp);
void adxamp_extract(struct _adxamp_obj * amp);
void sofdec_adxamp_exec_hndl(struct _adxamp_obj * amp);
void sofdec_adxamp_exec_server(void);
long sofdec_adxamp_get_extract_num_smpl(struct _adxamp_obj * amp);
void sofdec_adxamp_set_sfreq(struct _adxamp_obj * amp, long sfreq);
long sofdec_adxamp_get_sfreq(struct _adxamp_obj * amp);
void sofdec_adxamp_set_frm_len(struct _adxamp_obj * amp, float frmlen);
float sofdec_adxamp_get_frm_len(struct _adxamp_obj * amp);
void sofdec_adxamp_set_frm_prd(struct _adxamp_obj * amp, float frmprd);
float sofdec_adxamp_get_frm_prd(struct _adxamp_obj * amp);

void ADXAMP_Init(void)
{
    if (adxamp_init_count == 0) {
        memset(adxamp_objects, 0, sizeof(adxamp_objects));
    }
    adxamp_init_count++;
}

void ADXAMP_Finish(void)
{
    adxamp_init_count--;
    if (adxamp_init_count == 0) {
        memset(adxamp_objects, 0, sizeof(adxamp_objects));
    }
}

sa2__adxamp_obj_p1 ADXAMP_Create(long maxnch, SJ_OBJ * *sji, SJ_OBJ * *sjo)
{
    ADXAMP amp;
    Sint32 i;
    for (i = 0; i < 8; i++) {
        if (adxamp_objects[i].used == (0)) {
            break;
        }
    }
    if (i == 8) {
        return ((void *)0);
    }
    ADXCRS_Lock();
    amp = &adxamp_objects[i];
    amp->maxnch = maxnch;
    for (i = 0; i < maxnch; i++) {
        amp->sji[i] = sji[i];
        amp->sjo[i] = sjo[i];
        amp->nsmpl[i] = 0;
    }
    amp->stat = 0;
    amp->nfrm = 0;
    amp->nch = maxnch;
    amp->sfreq = 44100;
    amp->frmlen = 0.1F;
    amp->frmprd = 0.1F;
    amp->used = (1);
    ADXCRS_Unlock();
    return amp;
}

void ADXAMP_Destroy(struct _adxamp_obj * amp)
{
    if (amp != ((void *)0)) {
        ADXCRS_Lock();
        memset(amp, 0, sizeof(ADXAMP_OBJ));
        ADXCRS_Unlock();
    }
}

long ADXAMP_GetStat(struct _adxamp_obj * amp)
{
    return amp->stat;
}

void ADXAMP_Start(struct _adxamp_obj * amp)
{
    Sint32 i;
    for (i = 0; i < amp->maxnch; i++) {
        amp->nsmpl[i] = 0;
    }
    amp->nfrm = 0;
    amp->stat = 2;
}

void ADXAMP_Stop(struct _adxamp_obj * amp)
{
    amp->stat = 0;
}

void adxamp_extract(struct _adxamp_obj * amp)
{
    Sint32 frmsmpl;
    Sint32 nsmpl;
    Sint32 nfrm;
    Sint32 nroom;
    Sint32 nbyte;
    Sint32 n;
    Sint32 peak;
    register Sint32 ch;
    register Sint32 j;
    register Sint32 k;
    register Sint32 i;
    register Sint16 *p;
    register Sint32 v;
    SJCK ick;
    SJCK ock;
    AMP_FRAME *frm;
    frmsmpl = (Sint32)(amp->sfreq * amp->frmlen);
    for (ch = 0; ch < amp->nch; ch++) {
        nsmpl = (*(amp->sji[ch])->vtbl->GetNumData)(amp->sji[ch], 1) / sizeof(Sint16);
        nfrm = nsmpl / frmsmpl;
        nroom = (*(amp->sjo[ch])->vtbl->GetNumData)(amp->sjo[ch], 0) / sizeof(AMP_FRAME);
        nfrm = (nfrm < nroom) ? nfrm : nroom;
        for (j = 0; j < nfrm; j++) {
            peak = 0;
            for (k = 0; k < frmsmpl; k += n) {
                nbyte = (frmsmpl - k) * sizeof(Sint16);
                (*(amp->sji[ch])->vtbl->GetChunk)(amp->sji[ch], 1, nbyte, &ick);
                n = ick.len / sizeof(Sint16);
                p = (Sint16 *)ick.data;
                for (i = 0; i < n; i++) {
                    v = *p;
                    if (v < 0) {
                        v = -v;
                    }
                    if (v > peak) {
                        peak = v;
                    }
                    p++;
                }
                (*(amp->sji[ch])->vtbl->PutChunk)(amp->sji[ch], 0, &ick);
            }
            (*(amp->sjo[ch])->vtbl->GetChunk)(amp->sjo[ch], 0, sizeof(AMP_FRAME), &ock);
            if (ock.len == 0) {
                for (;;) {
                }
            }
            frm = (AMP_FRAME *)ock.data;
            frm->peak = peak;
            frm->pos = amp->nsmpl[ch];
            frm->sfreq = amp->sfreq;
            frm->nsmpl = frmsmpl;
            (*(amp->sjo[ch])->vtbl->PutChunk)(amp->sjo[ch], 1, &ock);
            amp->nsmpl[ch] += frmsmpl;
            amp->nfrm++;
        }
    }
}

void sofdec_adxamp_exec_hndl(struct _adxamp_obj * amp)
{
    if (amp->stat == 2) {
        adxamp_extract(amp);
    }
}

void sofdec_adxamp_exec_server(void)
{
    ADXAMP amp;
    Sint32 i;
    for (i = 0; i < 8; i++) {
        amp = &adxamp_objects[i];
        if (amp->used == (1)) {
            sofdec_adxamp_exec_hndl(amp);
        }
    }
}

long sofdec_adxamp_get_extract_num_smpl(struct _adxamp_obj * amp)
{
    return amp->nsmpl[0];
}

void sofdec_adxamp_set_sfreq(struct _adxamp_obj * amp, long sfreq)
{
    amp->sfreq = sfreq;
}

long sofdec_adxamp_get_sfreq(struct _adxamp_obj * amp)
{
    return amp->sfreq;
}

void sofdec_adxamp_set_frm_len(struct _adxamp_obj * amp, float frmlen)
{
    amp->frmlen = frmlen;
}

float sofdec_adxamp_get_frm_len(struct _adxamp_obj * amp)
{
    return amp->frmlen;
}

void sofdec_adxamp_set_frm_prd(struct _adxamp_obj * amp, float frmprd)
{
    amp->frmprd = frmprd;
}

float sofdec_adxamp_get_frm_prd(struct _adxamp_obj * amp)
{
    return amp->frmprd;
}
