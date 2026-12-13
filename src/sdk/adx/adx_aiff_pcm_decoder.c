/* @unit 0c2f0534-0c2f0c1e @fill 00 */
/* Adapted from the supplied Sonic Adventure 2 Sofdec adx_baif.c reference. */
extern const char adx_aiff_form_magic[];
extern const char adx_aiff_type_magic[];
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

Bool adx_aiff_check_magic(const Sint8 *header);

Sint32 ADXB_DecodeHeaderAiff(ADXB adxb, Sint8 *header, Sint32 size);

void ADXB_ExecOneAiff(ADXB adxb);

extern void *memset(void *, int, unsigned int);
extern int runtime_memory_compare(const void *, const void *, unsigned int);

Uint8 *adx_aiff_parse_chunks(Uint8 *header, long *rate,
                                   long *channels, long *bits,
                                   long *samples)
{
    Uint8 *p = header;
    Uint8 *end;
    Sint32 form;
    Uint8 *data;
    Sint32 form_size;
    Sint32 id;
    Sint32 bytes;
    Uint32 offset;
    Bool have_format = (0);
    Bool have_sound = (0);
    Uint16 exponent;
    Uint16 mantissa;
    form = ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24));
    p = p + 4;
    form_size = ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24));
    form_size = ((((form_size) >> 24) & 0xff) | (((form_size) >> 8) & 0xff00) | (((Uint32)(form_size) << 8) & 0xff0000) | ((Uint32)(form_size) << 24));
    p += 4;
    id = ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24));
    p += 4;
    if (form != 0x4d524f46UL) {
        return ((void *)0);
    }
    if (id != 0x46464941UL) {
        return ((void *)0);
    }
    end = p + form_size - 4;
    while (p < end) {
        id = ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24));
        p += 4;
        bytes = ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24));
        bytes = ((((bytes) >> 24) & 0xff) | (((bytes) >> 8) & 0xff00) | (((Uint32)(bytes) << 8) & 0xff0000) | ((Uint32)(bytes) << 24));
        p += 4;
        switch (id) {
        case 0x4d4d4f43UL:
            if (!have_format) {
                if (bytes < 18) {
                    return ((void *)0);
                }
                *channels = ((p)[0] | ((p)[1] << 8));
                *channels = ((((*channels) >> 8) & 0xff) | (((*channels) << 8) & 0xff00));
                p += 2;
                *samples = ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) | ((Uint32)(p)[3] << 24));
                *samples = ((((*samples) >> 24) & 0xff) | (((*samples) >> 8) & 0xff00) | (((Uint32)(*samples) << 8) & 0xff0000) | ((Uint32)(*samples) << 24));
                p += 4;
                *bits = ((p)[0] | ((p)[1] << 8));
                *bits = ((((*bits) >> 8) & 0xff) | (((*bits) << 8) & 0xff00));
                p += 2;
                exponent = ((p)[0] | ((p)[1] << 8));
                exponent = ((((exponent) >> 8) & 0xff) | (((exponent) << 8) & 0xff00));
                p += 2;
                mantissa = ((p)[0] | ((p)[1] << 8));
                mantissa = ((((mantissa) >> 8) & 0xff) | (((mantissa) << 8) & 0xff00));
                *rate = mantissa >> (0x400e - exponent);
                p += 8;
                have_format = (1);
                if (have_format && have_sound) {
                    return data;
                }
            }
            break;
        case 0x444e5353UL:
            if (!have_sound) {
                Uint8 *sound = p;
                offset = ((Uint32)(sound)[0] | ((Uint32)(sound)[1] << 8) | ((Uint32)(sound)[2] << 16) | ((Uint32)(sound)[3] << 24));
                offset = ((((offset) >> 24) & 0xff) | (((offset) >> 8) & 0xff00) | (((Uint32)(offset) << 8) & 0xff0000) | ((Uint32)(offset) << 24));
                sound += 4;
                data = sound + offset;
                p = sound;
                have_sound = (1);
                if (have_format && have_sound) {
                    return data;
                }
            }
            break;
        default:
            p += (((bytes) + 1) & ~1);
            break;
        }
    }
    return data;
}
Bool adx_aiff_check_magic(const Sint8 *header)
{
    return runtime_memory_compare(header, adx_aiff_form_magic, 4) == 0 && runtime_memory_compare(header + 8, adx_aiff_type_magic, 4) == 0;
}
Sint32 ADX_DecodeInfoAiff(Sint8 *header, long size, Sint16 *offset,
                                 Sint8 *enc, Sint8 *bits, Sint8 *block_bytes,
                                 Sint8 *channels, long *rate, long *total,
                                 long *block_samples)
{
    Sint32 sample_rate;
    Sint32 channel_count;
    Sint32 sample_bits;
    Sint32 samples;
    Sint8 *data;
    if (size < 0x1000) {
        *offset = 0;
        return -1;
    }
    data = (Sint8 *)adx_aiff_parse_chunks(
        (Uint8 *)header, &sample_rate, &channel_count, &sample_bits, &samples);
    if (!data) {
        return -1;
    }
    if ((*offset = data - header) <= 0) {
        return -1;
    }
    *rate = sample_rate;
    *channels = channel_count;
    *bits = sample_bits;
    *total = samples;
    *enc = -1;
    *block_bytes = *channels * *bits / 8;
    *block_samples = 1;
    return 0;
}
Sint32 ADXB_DecodeHeaderAiff(struct adxb_obj *adxb, Sint8 *header, long size)
{
    Sint16 offset;
    Sint32 status;
    adxb->unk_02 = 1;
    status = ADX_DecodeInfoAiff(header, size, &offset, &adxb->enc, &adxb->bps,
                                &adxb->blklen, &adxb->nch, &adxb->sfreq,
                                &adxb->total, &adxb->blksmpl);
    if (status < 0) {
        return 0;
    }
    do { (adxb)->cof = 0; (adxb)->k1 = 0; (adxb)->k0 = 0; (adxb)->lp_type = 0; (adxb)->nloop = 0; (adxb)->lp_end_ofst = 0; (adxb)->lp_end_pos = 0; (adxb)->lp_start_ofst = 0; (adxb)->lp_start_pos = 0; (adxb)->lp_ins_nsmpl = 0; (adxb)->dec.nch = (adxb)->nch; (adxb)->dec.blklen = (adxb)->blklen; (adxb)->dec.blksmpl = (adxb)->blksmpl; (adxb)->dec.obuf = (adxb)->pcmbuf; (adxb)->dec.obufsize = (adxb)->pcmbsize; (adxb)->dec.obufdist = (adxb)->pcmbdist; (adxb)->dec.coef[0] = (adxb)->k0; (adxb)->dec.coef[1] = (adxb)->k1; (adxb)->dec.dly = (adxb)->dly; (adxb)->wpos = 0; (adxb)->nsmpl = 0; (adxb)->format = (3); } while (0);
    if (adxb->bps == 8) {
        adxb->pcm_encoding = 1;
    } else {
        adxb->pcm_encoding = 0;
    }
    memset(adxb->dly, 0, sizeof(adxb->dly));
    return offset;
}
void ADXB_ExecOneAiff16(struct adxb_obj *adxb)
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
void ADXB_ExecOneAiff8(struct adxb_obj *adxb)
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
void ADXB_ExecOneAiff(struct adxb_obj *adxb)
{
    if (adxb->pcm_encoding == 1) {
        ADXB_ExecOneAiff8(adxb);
    } else {
        ADXB_ExecOneAiff16(adxb);
    }
}
