/* @unit 0c2f1384-0c2f164c @fill 00 */
/* Adapted from the supplied Sonic Adventure 2 Sofdec adx_bsps.c reference. */
extern const char adx_spsd_magic[];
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

Bool ADXB_CheckSpsd(const Uint8 *header);

Sint32 ADXB_DecodeHeaderSpsd(ADXB adxb, Uint8 *header, Sint32 size);

void ADXB_ExecOneSpsd(ADXB adxb);

extern void *memset(void *, int, unsigned int);
extern int runtime_memory_compare(const void *, const void *, unsigned int);

struct spsd_header {
    char id[4];
    Uint8 reserved04[3];
    Uint8 data_paragraph;
    Uint8 format;
    Uint8 channels;
    Uint8 reserved0a[2];
    Sint32 bytes;
    Uint8 reserved10[26];
    Uint16 sample_rate;
};
Sint32 ADX_DecodeInfoSpsd(struct spsd_header *header, long size,
                                 Sint16 *offset, Sint8 *enc, Sint8 *bits,
                                 Sint8 *block_bytes, Sint8 *channels,
                                 long *rate, long *total,
                                 long *block_samples, Sint16 *encoding)
{
    struct spsd_header *p = header;
    Sint32 *bytes;
    Uint8 format;
    *offset = p->data_paragraph << 4;
    *channels = (p->channels & 3) + 1;
    *rate = header->sample_rate;
    format = header->format;
    switch (bytes = &header->bytes, format) {
    case 0:
        *bits = 16;
        *block_bytes = *channels * 2;
        *block_samples = 1;
        *total = *bytes / 2;
        *encoding = 0;
        break;
    case 1:
        *bits = 8;
        *block_bytes = *channels;
        *block_samples = 1;
        *total = *bytes;
        *encoding = 1;
        break;
    case 2:
    case 3:
        *bits = 4;
        *block_bytes = *channels;
        *block_samples = 2;
        *total = *bytes * 2;
        *encoding = 2;
        break;
    }
    *block_bytes = 2;
    *block_samples = 1;
    *total = *bytes / 2;
    *bits = 16;
    *enc = -1;
    return 0;
}
Sint32 ADXB_DecodeHeaderSpsd(struct adxb_obj *adxb, Uint8 *header, long size)
{
    Sint16 offset;
    Sint32 status;
    adxb->unk_02 = 1;
    status = ADX_DecodeInfoSpsd((struct spsd_header *)header, size, &offset,
                                &adxb->enc, &adxb->bps, &adxb->blklen,
                                &adxb->nch, &adxb->sfreq, &adxb->total,
                                &adxb->blksmpl, &adxb->pcm_encoding);
    if (status < 0) {
        return 0;
    }
    do { (adxb)->cof = 0; (adxb)->k1 = 0; (adxb)->k0 = 0; (adxb)->lp_type = 0; (adxb)->nloop = 0; (adxb)->lp_end_ofst = 0; (adxb)->lp_end_pos = 0; (adxb)->lp_start_ofst = 0; (adxb)->lp_start_pos = 0; (adxb)->lp_ins_nsmpl = 0; (adxb)->dec.nch = (adxb)->nch; (adxb)->dec.blklen = (adxb)->blklen; (adxb)->dec.blksmpl = (adxb)->blksmpl; (adxb)->dec.obuf = (adxb)->pcmbuf; (adxb)->dec.obufsize = (adxb)->pcmbsize; (adxb)->dec.obufdist = (adxb)->pcmbdist; (adxb)->dec.coef[0] = (adxb)->k0; (adxb)->dec.coef[1] = (adxb)->k1; (adxb)->dec.dly = (adxb)->dly; (adxb)->wpos = 0; (adxb)->nsmpl = 0; (adxb)->format = (2); } while (0);
    memset(adxb->dly, 0, sizeof(adxb->dly));
    return offset;
}
void ADXB_ExecOneSpsd(struct adxb_obj *adxb)
{
    ADXB_DEC *step = &adxb->dec;
    Sint16 *input = (Sint16 *)step->ibuf;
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
                    ((left[i]) = (((input)[(i) * 2])));
                    ((right[i]) = (((input)[(i) * 2 + 1])));
                }
            } else {
                for (i = 0; i < samples; i++) {
                    ((left[i]) = (((input)[i])));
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
Bool ADXB_CheckSpsd(const Uint8 *header)
{
    if (runtime_memory_compare(header, adx_spsd_magic, 4) == 0) {
        return (1);
    }
    return (0);
}
