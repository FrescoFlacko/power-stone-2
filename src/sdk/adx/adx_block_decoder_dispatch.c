/* @unit 0c2dbdc0-0c2dc158 @fill 00 */
/* Adapted from the supplied Sonic Adventure 2 Sofdec adx_bsc.c reference. */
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

Sint32 ADXB_GetDecNumSmpl(ADXB adxb);
void ADXB_ExecHndl(ADXB adxb);
typedef struct _adxpd_obj *ADXPD;

Sint32 ADXPD_GetStat(ADXPD xpd);
Sint32 ADXPD_EntryMono(ADXPD xpd, Sint8 *ibuf, Sint32 nblk, Sint16 *obuf);
Sint32 ADXPD_EntrySte(ADXPD xpd, Sint8 *ibuf, Sint32 nblk, Sint16 *obufl,
                      Sint16 *obufr);
void ADXPD_Start(ADXPD xpd);

void ADXPD_Reset(ADXPD xpd);
Sint32 ADXPD_GetNumBlk(ADXPD xpd);
void ADXPD_ExecHndl(ADXPD xpd);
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

void ADXB_ExecOneWav(ADXB adxb);
void ADXB_ExecOneSpsd(ADXB adxb);
void ADXB_ExecOneAiff(ADXB adxb);
void ADXB_ExecOneAu(ADXB adxb);

extern struct adxb_obj adxb_obj[8];

ADXPD ADXB_GetAdxpd(ADXB adxb);
void adx_block_service_decoders(void);

Sint32 ADXB_GetDecNumSmpl(struct adxb_obj *adxb)
{
    return adxb->dec_nsmpl;
}
ADXPD ADXB_GetAdxpd(struct adxb_obj *adxb)
{
    return adxb->xpd;
}
void ADXB_EvokeExpandMono(struct adxb_obj *adxb, long blocks)
{
    ADXB_DEC *step = &adxb->dec;
    ADXPD expander = adxb->xpd;
    Sint8 *input = adxb->dec.ibuf;
    Sint16 *output = step->obuf;
    output += step->wpos;
    ADXPD_EntryMono(expander, input, blocks, output);
    ADXPD_Start(expander);
}
void ADXB_EvokeExpandSte(struct adxb_obj *adxb, long blocks)
{
    ADXB_DEC *step = &adxb->dec;
    ADXPD expander = adxb->xpd;
    Sint8 *input = adxb->dec.ibuf;
    Sint16 *left = step->obuf;
    Sint16 *right;
    left += step->wpos;
    right = left + step->obufdist;
    ADXPD_EntrySte(expander, input, 2 * blocks, left, right);
    ADXPD_Start(expander);
}
void ADXB_EvokeDecode(struct adxb_obj *adxb)
{
    ADXB_DEC *step = &adxb->dec;
    Sint32 blocks;
    Sint32 ring_blocks;
    Sint32 end_sample;
    Sint32 padding;
    Sint32 position;
    Sint32 room;
    Sint32 left;
    Sint32 samples_per_block;
    Sint32 left_blocks;
    Sint32 room_blocks;
    blocks = step->nblk / step->nch;
    ring_blocks = step->obufsize;
    position = step->wpos;
    room = step->nroom;
    samples_per_block = step->blksmpl;
    left = step->nleft;
    left_blocks = (left + samples_per_block - 1) / samples_per_block;
    padding = samples_per_block -
              ((left + samples_per_block - 1) % samples_per_block) - 1;
    ring_blocks -= position;
    ring_blocks = (ring_blocks + samples_per_block - 1) / samples_per_block;
    end_sample = ring_blocks * samples_per_block;
    if (left_blocks < ring_blocks) {
        if (end_sample - padding + position < step->obufsize) {
            ring_blocks++;
        }
    }
    if (left < room) {
        room += padding;
    }
    room_blocks = room / samples_per_block;
    if (blocks > room_blocks) {
        blocks = room_blocks;
    }
    if (blocks > left_blocks) {
        blocks = left_blocks;
    }
    if (blocks > ring_blocks) {
        blocks = ring_blocks;
    }
    if (step->nch == 2) {
        ADXB_EvokeExpandSte(adxb, blocks);
    } else {
        ADXB_EvokeExpandMono(adxb, blocks);
    }
}
void memcpy2(Sint16 *destination, const Sint16 *source, long count)
{
    for (; count > 0; count--) {
        *destination++ = *source++;
    }
}
void ADXB_CopyExtraBufSte(Sint16 *buffer, long size, long distance,
                                 long samples)
{
    memcpy2(buffer, buffer + size, samples);
    memcpy2(buffer + distance, buffer + (size + distance), samples);
}
void ADXB_CopyExtraBufMono(Sint16 *buffer, long size, long distance,
                                  long samples)
{
    memcpy2(buffer, buffer + size, samples);
}
void ADXB_EndDecode(struct adxb_obj *adxb)
{
    ADXB_DEC *step = &adxb->dec;
    Sint32 block_samples = step->blksmpl;
    Sint32 block_bytes = step->blklen;
    Sint32 left = step->nleft;
    Sint32 position = step->wpos;
    Sint16 *buffer = step->obuf;
    Sint32 size = adxb->pcmbsize;
    Sint32 distance = adxb->pcmbdist;
    Sint32 left_blocks = (left + block_samples - 1) / block_samples;
    Sint32 padding =
        block_samples - ((left + block_samples - 1) % block_samples) - 1;
    Sint32 blocks = ADXPD_GetNumBlk(adxb->xpd);
    Sint32 samples = block_samples * blocks / step->nch;
    if (left_blocks <= blocks) {
        samples -= padding;
    }
    position = position + samples;
    adxb->dec_nsmpl = samples;
    adxb->dec_dtlen = block_bytes * blocks;
    if (position >= size) {
        position -= size;
        if (step->nch == 2) {
            ADXB_CopyExtraBufSte(buffer, size, distance, position);
        } else {
            ADXB_CopyExtraBufMono(buffer, size, distance, position);
        }
    }
}
void ADXB_ExecOneAdx(struct adxb_obj *adxb)
{
    ADXB_DEC *step = &adxb->dec;
    if (adxb->stat == 1 &&
        ADXPD_GetStat(adxb->xpd) == 0) {
        adxb->get_wr(adxb->get_obj, &step->wpos, &step->nroom, &step->nleft);
        ADXB_EvokeDecode(adxb);
        adxb->stat = 2;
    }
    if (adxb->stat == 2) {
        ADXPD_ExecHndl(adxb->xpd);
        if (ADXPD_GetStat(adxb->xpd) == 3) {
            ADXB_EndDecode(adxb);
            ADXPD_Reset(adxb->xpd);
            adxb->add_wr(adxb->add_obj, adxb->dec_dtlen, adxb->dec_nsmpl);
            adxb->stat = 3;
        }
    }
}
void ADXB_ExecHndl(struct adxb_obj *adxb)
{
    if (adxb->format == 0) {
        ADXB_ExecOneAdx(adxb);
    } else if (adxb->format == 2) {
        ADXB_ExecOneSpsd(adxb);
    } else if (adxb->format == 3) {
        ADXB_ExecOneAiff(adxb);
    } else if (adxb->format == 4) {
        ADXB_ExecOneAu(adxb);
    } else if (adxb->format == 1) {
        ADXB_ExecOneWav(adxb);
    }
}
void adx_block_service_decoders(void)
{
    Sint32 i;
    ADXB adxb;
    for (i = 0; i < 8; i++) {
        adxb = &adxb_obj[i];
        if (adxb->used == (1)) {
            ADXB_ExecHndl(adxb);
        }
    }
}
