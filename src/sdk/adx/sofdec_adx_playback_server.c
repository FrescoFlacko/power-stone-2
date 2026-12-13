/* @unit 0c2c3f60-0c2c4770 @fill 00 */
/* CRI ADX playback states and stream recovery. */
typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
typedef int Sint32;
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

#define SJ_Destroy(sj) (*(sj)->vtbl->Destroy)(sj)
#define SJ_Reset(sj) (*(sj)->vtbl->Reset)(sj)
#define SJ_GetChunk(sj, id, nbyte, ck)                                         \
    (*(sj)->vtbl->GetChunk)(sj, id, nbyte, ck)
#define SJ_UngetChunk(sj, id, ck) (*(sj)->vtbl->UngetChunk)(sj, id, ck)
#define SJ_PutChunk(sj, id, ck) (*(sj)->vtbl->PutChunk)(sj, id, ck)
#define SJ_GetNumData(sj, id) (*(sj)->vtbl->GetNumData)(sj, id)

void SJ_SplitChunk(SJCK *ck, Sint32 nbyte, SJCK *ck1, SJCK *ck2);


#define ADXT_MAX_NCH 2
#define ADXT_STAT_STOP 0
#define ADXT_STAT_DECINFO 1
#define ADXT_STAT_PREP 2
#define ADXT_STAT_PLAYING 3
#define ADXT_STAT_DECEND 4
#define ADXT_STAT_PLAYEND 5
#define ADXT_RMODE_NOACT 0
#define ADXT_RMODE_STOP 1
#define ADXT_RMODE_REPLAY 2
#define ADXT_PAN_AUTO (-128)
#define ADXT_PAN_LEFT (-15)
#define ADXT_PAN_CENTER 0
#define ADXT_PAN_RIGHT 15
#define ADXT_PMODE_FNAME 0
#define ADXT_PMODE_MEM 2
#define ADXT_PMODE_SJ 3
#define ADXT_PMODE_SLFILE 4
#define ADXT_ERR_OK 0
#define ADXT_ERR_SHRTBUF (-1)
#define ADXT_ERR_SNDBLK (-2)
#define SECTOR_BYTES 2048
#define NO_LIMIT 0x7fffffff
#define TRANSFER_BYTES 32
#define LOOPED_PERIODS 3
#define LIMIT_BLOCKS 2
#define LOW_WATER_BYTES 64
#define STALL_PLAY_SECONDS 5
#define STALL_PREP_SECONDS 20
#define ADXSJD_STAT_DECODE 2
#define ADXSJD_STAT_DECEND 3
#define ADXB_FORMAT_SPSD 2
#define ADXSTM_STAT_ERROR 4

typedef struct _adxsjd_obj *ADXSJD;
typedef struct _adxstm_obj *ADXSTM;
typedef struct _adx_rna *ADXRNA;
typedef struct _adx_amp *ADXAMP;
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
    SJ sjo[ADXT_MAX_NCH];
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
    Sint16 outpan[ADXT_MAX_NCH];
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
    SJ ampsji[ADXT_MAX_NCH];
    SJ ampsjo[ADXT_MAX_NCH];
    Sint32 time_ofst;

    Sint32 lesct;
    Sint32 trpnsmpl;
    struct _lsc_obj *lsc;

    Sint8 lnkflg;

    Sint8 ahxflg;
    Sint16 rsv2;

    Sint32 tvofst;
    Sint32 svcnt;
    struct adxahx_player *ahx;
    SJ ahxsjo[ADXT_MAX_NCH];
} ADX_TALK;

extern const char adxt_trap_data_error[];
extern const char adxt_channel_count_error[];
extern void ADXERR_CallErrFunc(const char *, ...);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern int ADXSTM_GetStat(ADXSTM);
extern int ADXSTM_Seek(ADXSTM, int);
extern int ADXSTM_Start(ADXSTM);
extern void ADXSTM_Stop(ADXSTM);
extern void ADXSTM_SetEos(ADXSTM, int);
extern void ADXSTM_EntryEosFunc(ADXSTM, void (*)(void *), void *);
extern int ADXSJD_GetStat(ADXSJD);
extern void ADXSJD_Stop(ADXSJD);
extern void ADXSJD_SetMaxDecSmpl(ADXSJD, int);
extern int adxsjd_get_format(ADXSJD);
extern int adxsjd_get_sample_rate(ADXSJD);
extern int adxsjd_get_channel_count(ADXSJD);
extern int adxsjd_get_output_bit_depth(ADXSJD);
extern int adxsjd_get_block_samples(ADXSJD);
extern int adxsjd_get_total_samples(ADXSJD);
extern int adxsjd_get_loop_count(ADXSJD);
extern int adxsjd_get_loop_start_sample(ADXSJD);
extern int adxsjd_get_loop_start_offset(ADXSJD);
extern int adxsjd_get_loop_end_sample(ADXSJD);
extern int adxsjd_get_loop_end_offset(ADXSJD);
extern int adxsjd_get_decoded_samples(ADXSJD);
extern char *adxsjd_get_spsd_header(ADXSJD);
extern void adxsjd_set_trap_count(ADXSJD, int);
extern void adxsjd_set_trap_sample_count(ADXSJD, int);
extern void adxsjd_set_trap_data_length(ADXSJD, int);
extern void adxsjd_set_decode_position(ADXSJD, int);
extern void adxsjd_entry_trap_func(ADXSJD, void (*)(void *), void *);
extern int ADXRNA_GetNumData(ADXRNA);
extern int ADXRNA_GetNumRoom(ADXRNA);
extern void ADXRNA_SetOutPan(ADXRNA, int, int);
extern void ADXRNA_SetPlaySw(ADXRNA, int);
extern void ADXRNA_SetTransSw(ADXRNA, int);
extern void ADXRNA_SetBitPerSmpl(ADXRNA, int);
extern void ADXRNA_SetSfreq(ADXRNA, int);
extern void ADXRNA_SetNumChan(ADXRNA, int);
extern void ADXRNA_SetTotalNumSmpl(ADXRNA, int);
extern void ADXRNA_SetOutVol(ADXRNA, int);
extern void ADXRNA_SetStmHdInfo(ADXRNA, char *);
extern void sofdec_adxamp_set_sfreq(ADXAMP, int);
extern void ADXT_Stop(ADX_TALK *);
extern int ADXT_GetNumChan(ADX_TALK *);
extern void adxt_start_sj(ADX_TALK *, SJ);
extern void *memset(void *, int, unsigned int);

void adxt_trap_entry(void *obj)
{
    ADX_TALK * adxt = obj;
    ADXSJD sjd = adxt->sjd;
    SJ input = adxt->sji;
    Sint32 start_sample;
    Sint32 start_offset;
    Sint32 end_sample;
    SJCK chunk;

    start_sample = adxsjd_get_loop_start_sample(sjd);
    start_offset = adxsjd_get_loop_start_offset(sjd);
    end_sample = adxsjd_get_loop_end_sample(sjd);

    adxsjd_get_loop_end_offset(sjd);
    SJ_GetChunk(input, SJ_LIN_DATA, adxt->lp_skiplen, &chunk);
    if (chunk.len < adxt->lp_skiplen) {
        ADXERR_CallErrFunc(adxt_trap_data_error);
    }
    SJ_PutChunk(input, SJ_LIN_FREE, &chunk);
    adxsjd_set_trap_count(sjd, 0);

    adxsjd_set_trap_sample_count(sjd, end_sample - start_sample);
    adxsjd_set_trap_data_length(sjd, start_offset);
    adxsjd_set_decode_position(sjd, start_sample);
    if (adxt->pmode == ADXT_PMODE_MEM) {
        SJ_Reset(input);
        SJ_GetChunk(input, SJ_LIN_DATA, start_offset, &chunk);
        SJ_PutChunk(input, SJ_LIN_FREE, &chunk);
    }
    adxt->lpcnt++;
}

void adxt_eos_entry(void *obj)
{
    ADX_TALK * adxt = obj;
    ADXSTM reader = adxt->stm;
    ADXSJD sjd = adxt->sjd;
    Sint32 start_offset;

    start_offset = adxsjd_get_loop_start_offset(sjd);
    ADXSTM_Seek(reader, start_offset / SECTOR_BYTES);
}

void adxt_set_outpan(ADX_TALK * adxt)
{
    int channels = adxsjd_get_channel_count(adxt->sjd);

    if (channels == 1) {
        if (adxt->outpan[0] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, 0, ADXT_PAN_CENTER);
        } else {
            ADXRNA_SetOutPan(adxt->rna, 0, adxt->outpan[0]);
        }
    } else {
        if (adxt->outpan[0] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, 0, ADXT_PAN_LEFT);
        } else {
            ADXRNA_SetOutPan(adxt->rna, 0, adxt->outpan[0]);
        }
        if (adxt->outpan[1] == ADXT_PAN_AUTO) {
            ADXRNA_SetOutPan(adxt->rna, 1, ADXT_PAN_RIGHT);
        } else {
            ADXRNA_SetOutPan(adxt->rna, 1, adxt->outpan[1]);
        }

    }
}

void adxt_stat_decinfo(ADX_TALK * adxt)
{
    ADXSJD sjd = adxt->sjd;

    Sint32 sector_bytes = SECTOR_BYTES;
    Sint32 state;
    Sint32 rate;
    Sint32 loops;
    Sint32 block_samples;
    Sint32 end_offset;
    Sint32 channels;
    Sint32 total;
    Sint32 bits;
    Sint32 end_sample;
    Sint32 end_sector;

    state = ADXSJD_GetStat(sjd);
    if (state != ADXSJD_STAT_DECODE) {
        return;
    }
    channels = adxsjd_get_channel_count(sjd);
    if (channels > adxt->maxnch) {
        ADXERR_CallErrFunc(adxt_channel_count_error, channels, adxt->maxnch);
        ADXT_Stop(adxt);
        return;
    }
    rate = adxsjd_get_sample_rate(sjd);
    loops = adxsjd_get_loop_count(sjd);
    if (loops > 0) {
        adxt->maxdecsmpl = rate / adxt->svrfreq * LOOPED_PERIODS;
    } else {
        adxt->maxdecsmpl = rate / adxt->svrfreq * LOOPED_PERIODS / 2;
    }
    block_samples = adxsjd_get_block_samples(sjd) * LIMIT_BLOCKS;
    adxt->maxdecsmpl =
        (adxt->maxdecsmpl + block_samples) / block_samples * block_samples;
    ADXSJD_SetMaxDecSmpl(sjd, adxt->maxdecsmpl);
    if (loops > 0) {
        if (adxt->pmode == ADXT_PMODE_MEM) {
            adxt->lp_skiplen = 0;
        } else {
            end_offset = adxsjd_get_loop_end_offset(sjd);

            adxt->lp_skiplen = sector_bytes - (end_offset % sector_bytes);
            adxt->lp_skiplen %= sector_bytes;
            end_sector =
                (end_offset + sector_bytes - 1) / sector_bytes;
            ADXSTM_SetEos(adxt->stm, end_sector);
            ADXSTM_EntryEosFunc(adxt->stm, adxt_eos_entry, adxt);
        }
        end_sample = adxsjd_get_loop_end_sample(sjd);
        adxsjd_set_trap_sample_count(sjd, end_sample);
        adxsjd_set_trap_data_length(sjd, 0);
        adxsjd_set_trap_count(sjd, 0);
        adxsjd_entry_trap_func(sjd, adxt_trap_entry, adxt);
    } else {
        if (adxt->stm) {
            ADXSTM_SetEos(adxt->stm, NO_LIMIT);
        }
    }

    rate = adxsjd_get_sample_rate(sjd);
    channels = adxsjd_get_channel_count(sjd);
    total = adxsjd_get_total_samples(sjd);
    bits = adxsjd_get_output_bit_depth(sjd);
    ADXRNA_SetBitPerSmpl(adxt->rna, bits);
    ADXRNA_SetSfreq(adxt->rna, rate);
    ADXRNA_SetNumChan(adxt->rna, channels);
    ADXRNA_SetTotalNumSmpl(adxt->rna, total);
    ADXRNA_SetOutVol(adxt->rna, adxt->outvol);
    adxt_set_outpan(adxt);
    if (adxt->amp) {
        sofdec_adxamp_set_sfreq(adxt->amp, rate);
    }
    if (adxsjd_get_format(sjd) == ADXB_FORMAT_SPSD) {
        ADXRNA_SetStmHdInfo(adxt->rna, adxsjd_get_spsd_header(sjd));
    }
    ADXRNA_SetTransSw(adxt->rna, TRUE);
    adxt->stat = ADXT_STAT_PREP;
}

void adxt_stat_prep(ADX_TALK * adxt)
{
    ADXSJD sjd = adxt->sjd;
    ADXRNA renderer = adxt->rna;
    Sint32 buffered;
    Sint32 room;
    Sint32 channels;
    Sint32 bytes;
    Sint32 channel;
    SJ output;
    SJCK chunk;

    buffered = ADXRNA_GetNumData(renderer);
    room = ADXRNA_GetNumRoom(renderer);
    if (buffered >= adxt->maxdecsmpl || room <= adxsjd_get_block_samples(sjd) ||
        ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        if (adxt->pstwait_flag == 0) {
            if (adxt->pause_flag == 0) {
                ADXRNA_SetPlaySw(renderer, TRUE);


            }
            adxt->stat = ADXT_STAT_PLAYING;
        }
        adxt->pstready_flag = TRUE;
    }
    if (ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        channels = ADXT_GetNumChan(adxt);
        bytes = adxt->maxdecsmpl * channels * sizeof(Sint16);
        for (channel = 0; channel < channels; channel++) {
            output = adxt->sjo[channel];
            SJ_GetChunk(output, SJ_LIN_FREE, bytes, &chunk);
            memset(chunk.data, 0, chunk.len);
            SJ_PutChunk(output, SJ_LIN_DATA, &chunk);
        }
    }
}

void adxt_stat_playing(ADX_TALK * adxt)
{
    Sint32 channel;
    Sint32 channels;

    if (ADXSJD_GetStat(adxt->sjd) == ADXSJD_STAT_DECEND) {
        channels = adxsjd_get_channel_count(adxt->sjd);
        for (channel = 0; channel < channels; channel++) {
            if (SJ_GetNumData(adxt->sjo[channel], SJ_LIN_DATA) >=
                TRANSFER_BYTES) {
                break;
            }
        }
        if (channel == channels) {
            ADXRNA_SetTransSw(adxt->rna, FALSE);
            adxt->stat = ADXT_STAT_DECEND;
        }
    }
}

void adxt_stat_decend(ADX_TALK * adxt)
{
    if (ADXRNA_GetNumData(adxt->rna) <= 0) {
        ADXRNA_SetPlaySw(adxt->rna, FALSE);
        adxt->stat = ADXT_STAT_PLAYEND;
    }
}

void adxt_stat_playend()
{
}

void adxt_RcvrReplay(ADX_TALK * adxt)
{
    Sint32 channel;

    ADXCRS_Lock();
    ADXRNA_SetTransSw(adxt->rna, FALSE);
    ADXRNA_SetPlaySw(adxt->rna, FALSE);
    ADXSJD_Stop(adxt->sjd);
    if (adxt->stm) {
        ADXSTM_Stop(adxt->stm);
        SJ_Reset(adxt->sji);
    }
    for (channel = 0; channel < adxt->maxnch; channel++) {
        SJ_Reset(adxt->sjo[channel]);
    }
    if (adxt->stm) {
        ADXSTM_Seek(adxt->stm, 0);
        ADXSTM_Start(adxt->stm);
    }
    adxt_start_sj(adxt, adxt->sji);
    ADXCRS_Unlock();
}

void adxt_check_playback_errors(ADX_TALK * adxt)
{
    Sint32 state = adxt->stat;
    Sint32 position;
    Sint32 bytes;

    if (state == ADXT_STAT_PLAYING && adxt->pause_flag == 0 &&
        ADXSJD_GetStat(adxt->sjd) != ADXSJD_STAT_DECEND) {
        position = adxsjd_get_decoded_samples(adxt->sjd);
        if (adxt->edecpos == position) {
            adxt->edeccnt++;
            if (adxt->edeccnt > adxt->svrfreq * STALL_PLAY_SECONDS) {
                adxt->ercode = ADXT_ERR_SNDBLK;
            }
        } else {
            adxt->edeccnt = 0;
        }
        adxt->edecpos = position;
        if (adxt->ercode != ADXT_ERR_OK) {
            if (adxt->autorcvr == ADXT_RMODE_STOP || adxt->autorcvr == ADXT_RMODE_REPLAY) {
                ADXT_Stop(adxt);
            }
            if (adxt->autorcvr) {
                adxt->ercode = ADXT_ERR_OK;
                adxt->edeccnt = 0;
            }
        }
    } else {
        adxt->edeccnt = 0;
    }

    if (state >= ADXT_STAT_DECINFO && state <= ADXT_STAT_PLAYING &&
        adxt->pause_flag == 0 &&
        ADXSJD_GetStat(adxt->sjd) != ADXSJD_STAT_DECEND) {
        if (adxt->sji) {
            bytes = SJ_GetNumData(adxt->sji, SJ_LIN_DATA);
        } else {
            bytes = 0;
        }
        if (bytes < LOW_WATER_BYTES) {
            adxt->eshrtcnt++;
            if (state == ADXT_STAT_PLAYING) {
                if (adxt->eshrtcnt > adxt->svrfreq * STALL_PLAY_SECONDS) {
                    adxt->ercode = ADXT_ERR_SHRTBUF;
                }
            } else if (adxt->eshrtcnt > adxt->svrfreq * STALL_PREP_SECONDS) {
                adxt->ercode = ADXT_ERR_SHRTBUF;
            }
            if (adxt->ercode != ADXT_ERR_OK) {
                if (adxt->autorcvr == ADXT_RMODE_STOP) {
                    ADXT_Stop(adxt);
                } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
                    adxt_RcvrReplay(adxt);
                }
                if (adxt->autorcvr) {
                    adxt->ercode = ADXT_ERR_OK;
                    adxt->eshrtcnt = 0;
                }
            }
        } else {
            adxt->eshrtcnt = 0;
        }
    } else {
        adxt->eshrtcnt = 0;
    }
    if (adxt->stm) {
        if (ADXSTM_GetStat(adxt->stm) == ADXSTM_STAT_ERROR) {
            if (adxt->autorcvr == ADXT_RMODE_STOP) {
                ADXT_Stop(adxt);
            } else if (adxt->autorcvr == ADXT_RMODE_REPLAY) {
                adxt_RcvrReplay(adxt);
            }
            if (adxt->autorcvr) {
                adxt->ercode = ADXT_ERR_OK;
                adxt->eshrtcnt = 0;
            }
        }
    }
}

void ADXT_ExecHndl(ADX_TALK * adxt)
{
    if (adxt->stat == ADXT_STAT_PLAYING) {
        adxt_stat_playing(adxt);
    } else if (adxt->stat == ADXT_STAT_DECINFO) {
        adxt_stat_decinfo(adxt);
    } else if (adxt->stat == ADXT_STAT_PREP) {
        adxt_stat_prep(adxt);
    } else if (adxt->stat == ADXT_STAT_DECEND) {
        adxt_stat_decend(adxt);
    } else if (adxt->stat == ADXT_STAT_PLAYEND) {
        adxt_stat_playend(adxt);
    }
    adxt_check_playback_errors(adxt);
}
