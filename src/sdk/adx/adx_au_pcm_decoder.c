/* @unit 0c2f1028-0c2f1384 @fill 00 */
/* Adapted from the supplied Sonic Adventure 2 Sofdec adx_bau.c reference. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef int Int;
typedef float Float;
typedef Sint32 Bool;
typedef struct adxb_obj *ADXB;
typedef Sint16 *(*ADXB_GETWR)(void *obj, Sint32 *wpos, Sint32 *nroom,
                              Sint32 *nleft);

typedef struct _adxpd_obj *ADXPD;

Sint32 ADXPD_GetStat(ADXPD xpd);

typedef void (*ADXB_ADDWR)(void *obj, Sint32 bytes, Sint32 samples);
typedef struct {
    Sint8 *ibuf;
    Sint32 nblk;
    Sint32 nch;
    Sint32 blklen;
    Sint32 blksmpl;
    Sint16 *obuf;
    Sint32 obufsize;
    Sint32 obufdist;
    Sint32 wpos;
    Sint32 nroom;
    Sint32 nleft;
    Sint16 coef[2];
    Sint16 *dly;
    Sint32 unk_34;
} ADXB_DEC;
struct adxb_obj {
    Sint16 used;
    Sint16 unk_02;
    Sint32 stat;
    ADXPD xpd;
    Sint8 enc;
    Sint8 bps;
    Sint8 nch;
    Sint8 blklen;
    Sint32 blksmpl;
    Sint32 sfreq;
    Sint32 total;
    Sint16 cof;
    Sint16 unk_1e;
    Sint32 lp_ins_nsmpl;
    Sint16 nloop;
    Sint16 lp_type;
    Sint32 lp_start_pos;
    Sint32 lp_start_ofst;
    Sint32 lp_end_pos;
    Sint32 lp_end_ofst;
    Sint32 maxnch;
    Sint16 *pcmbuf;
    Sint32 pcmbsize;
    Sint32 pcmbdist;
    Sint16 k0;
    Sint16 k1;
    Sint16 dly[2];
    ADXB_DEC dec;
    ADXB_GETWR get_wr;
    void *get_obj;
    ADXB_ADDWR add_wr;
    void *add_obj;
    Sint32 nsmpl;
    Sint32 wpos;
    Sint32 dec_nsmpl;
    Sint32 dec_dtlen;
    Sint16 format;
    Sint16 pcm_encoding;
};

void ADXB_ExecOneAu(ADXB adxb);

extern Sint16 adx_au_mulaw_samples[];

void ADXB_ExecOneAu16(struct adxb_obj *adxb)
{
    ADXB_DEC *step = &adxb->dec;
    Uint16 *input = (Uint16 *)step->ibuf;
    Sint16 *buffer;
    Sint16 *left;
    Sint16 *right;
    Sint32 samples;
    Sint32 i;
    Uint16 sample;
    if (adxb->stat == 1) {
        if (ADXPD_GetStat(adxb->xpd) == 0) {
            adxb->get_wr(adxb->get_obj, &step->wpos, &step->nroom,
                         &step->nleft);
            samples = step->obufsize - step->wpos;
            if (samples > step->nroom) {
                samples = step->nroom;
            }
            if (samples > step->nblk) {
                samples = step->nblk;
            }
            buffer = step->obuf;
            left = buffer + step->wpos;
            if (adxb->nch == 2) {
                right = buffer + (step->obufdist + step->wpos);
                for (i = 0; i < samples; i++) {
                    { sample = (((input)[(i) * 2])); (left[i]) = (sample << 8) | (sample >> 8); };
                    { sample = (((input)[(i) * 2 + 1])); (right[i]) = (sample << 8) | (sample >> 8); };
                }
            } else {
                for (i = 0; i < samples; i++) {
                    { sample = (((input)[i])); (left[i]) = (sample << 8) | (sample >> 8); };
                }
            }
            adxb->dec_nsmpl = samples;
            adxb->dec_dtlen = samples * adxb->nch * 2;
            adxb->stat = 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->add_wr(adxb->add_obj, adxb->dec_dtlen, adxb->dec_nsmpl);
        adxb->stat = 3;
    }
}
void ADXB_ExecOneAu8(struct adxb_obj *adxb)
{
    ADXB_DEC *step = &adxb->dec;
    Uint8 *input = (Uint8 *)step->ibuf;
    Sint16 *buffer;
    Sint16 *left;
    Sint16 *right;
    Sint32 samples;
    Sint32 i;
    if (adxb->stat == 1) {
        if (ADXPD_GetStat(adxb->xpd) == 0) {
            adxb->get_wr(adxb->get_obj, &step->wpos, &step->nroom,
                         &step->nleft);
            samples = step->obufsize - step->wpos;
            if (samples > step->nroom) {
                samples = step->nroom;
            }
            if (samples > step->nblk) {
                samples = step->nblk;
            }
            buffer = step->obuf;
            left = buffer + step->wpos;
            if (adxb->nch == 2) {
                right = buffer + (step->obufdist + step->wpos);
                for (i = 0; i < samples; i++) {
                    ((left[i]) = (((input)[(i) * 2] << 8)));
                    ((right[i]) = (((input)[(i) * 2 + 1] << 8)));
                }
            } else {
                for (i = 0; i < samples; i++) {
                    ((left[i]) = (((input)[i] << 8)));
                }
            }
            adxb->dec_nsmpl = samples;
            adxb->dec_dtlen = samples * adxb->nch * 1;
            adxb->stat = 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->add_wr(adxb->add_obj, adxb->dec_dtlen, adxb->dec_nsmpl);
        adxb->stat = 3;
    }
}
void ADXB_ExecOneAuUlaw(struct adxb_obj *adxb)
{
    ADXB_DEC *step = &adxb->dec;
    Uint8 *input = (Uint8 *)step->ibuf;
    Sint16 *buffer;
    Sint16 *left;
    Sint16 *right;
    Sint32 samples;
    Sint32 i;
    if (adxb->stat == 1) {
        if (ADXPD_GetStat(adxb->xpd) == 0) {
            adxb->get_wr(adxb->get_obj, &step->wpos, &step->nroom,
                         &step->nleft);
            samples = step->obufsize - step->wpos;
            if (samples > step->nroom) {
                samples = step->nroom;
            }
            if (samples > step->nblk) {
                samples = step->nblk;
            }
            buffer = step->obuf;
            left = buffer + step->wpos;
            if (adxb->nch == 2) {
                right = buffer + (step->obufdist + step->wpos);
                for (i = 0; i < samples; i++) {
                    ((left[i]) = (adx_au_mulaw_samples[(input)[(i) * 2]]));
                    ((right[i]) = (adx_au_mulaw_samples[(input)[(i) * 2 + 1]]));
                }
            } else {
                for (i = 0; i < samples; i++) {
                    ((left[i]) = (adx_au_mulaw_samples[(input)[i]]));
                }
            }
            adxb->dec_nsmpl = samples;
            adxb->dec_dtlen = samples * adxb->nch * 1;
            adxb->stat = 2;
        }
    }
    if (adxb->stat == 2) {
        adxb->add_wr(adxb->add_obj, adxb->dec_dtlen, adxb->dec_nsmpl);
        adxb->stat = 3;
    }
}
void ADXB_ExecOneAu(struct adxb_obj *adxb)
{
    if (adxb->pcm_encoding == 2) {
        ADXB_ExecOneAuUlaw(adxb);
    } else if (adxb->pcm_encoding == 1) {
        ADXB_ExecOneAu8(adxb);
    } else {
        ADXB_ExecOneAu16(adxb);
    }
}
