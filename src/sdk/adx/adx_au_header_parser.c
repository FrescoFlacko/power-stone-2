/* @unit 0c2f0c20-0c2f1028 @fill 00 */
/* Adapted from the Dreamcast SDK sdk/sofdec/adx_bau.c excerpt in the SA2 decomp. */
typedef unsigned int Uint32;
typedef short Sint16;
typedef signed char Sint8;
typedef unsigned char Uint8;
typedef int Bool;
typedef void *ADXPD;
typedef Sint16 *(*ADXB_GETWR)(void *, int *, int *, int *);
extern int runtime_memory_compare(const void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern const char adx_au_magic[], adx_au_legacy_magic[];
#define NULL 0
#define TRUE 1
#define FALSE 0
#define ADXB_FORMAT_AU 4
#define ADXB_PCM16 0
#define ADXB_PCM8 1
#define ADXB_ULAW 2
#define AU_MAGIC 0x646e732eUL
#define AU_MAGIC_OLD 0x0064732eUL
#define AU_ULAW 1
#define AU_LINEAR8 2
#define AU_LINEAR16 3
#define AU_MIN_BYTES 8
#define ENDLESS 0x7fff0000
typedef void (*ADXB_ADDWR)(void *obj, int bytes, int samples);

/* a step's input, at ibuf, and the rings it writes. obufsize, obufdist,
 * wpos, nroom and nleft count samples of one channel */
typedef struct {
    Sint8 *ibuf;
    int nblk;
    int nch;
    int blklen;
    int blksmpl;
    Sint16 *obuf;
    int obufsize;
    int obufdist;
    int wpos;
    int nroom;
    int nleft;
    Sint16 coef[2];
    Sint16 *dly;
    int unk_34;
} ADXB_DEC;

struct adxb_obj {
    Sint16 used;
    Sint16 unk_02;
    int stat;
    ADXPD xpd;
    Sint8 enc;
    Sint8 bps;
    Sint8 nch;
    Sint8 blklen;
    int blksmpl;
    int sfreq;
    int total;
    Sint16 cof;
    Sint16 unk_1e;
    int lp_ins_nsmpl;
    Sint16 nloop;
    Sint16 lp_type;
    int lp_start_pos;
    int lp_start_ofst;
    int lp_end_pos;
    int lp_end_ofst;
    int maxnch;
    Sint16 *pcmbuf;
    int pcmbsize;
    int pcmbdist;
    Sint16 k0;
    Sint16 k1;
    Sint16 dly[2];
    ADXB_DEC dec;
    ADXB_GETWR get_wr;
    void *get_obj;
    ADXB_ADDWR add_wr;
    void *add_obj;
    int nsmpl;
    int wpos;
    int dec_nsmpl;
    int dec_dtlen;
    Sint16 format;
    Sint16 pcm_encoding;
};

#define ADX_LE16(p) ((p)[0] | ((p)[1] << 8))
#define ADX_LE32(p)                                                            \
    ((Uint32)(p)[0] | ((Uint32)(p)[1] << 8) | ((Uint32)(p)[2] << 16) |         \
     ((Uint32)(p)[3] << 24))
#define ADX_SWAP16(v) ((((v) >> 8) & 0xff) | (((v) << 8) & 0xff00))
#define ADX_SWAP32(v)                                                          \
    ((((v) >> 24) & 0xff) | (((v) >> 8) & 0xff00) |                            \
     (((Uint32)(v) << 8) & 0xff0000) | ((Uint32)(v) << 24))

/* set adxb up for a PCM format, once a header reader has read its channels
 * and block sizes. it clears the prediction coefficients and the loop, and
 * points the decode step's output at adxb's PCM buffer */
/* @hack spelling: the assignments as a macro each header reader expands,
 * where a function they all call would do */
#define ADXB_SETUP_PCM(adxb, format_id)                                        \
    do {                                                                       \
        (adxb)->cof = 0;                                                       \
        (adxb)->k1 = 0;                                                        \
        (adxb)->k0 = 0;                                                        \
        (adxb)->lp_type = 0;                                                   \
        (adxb)->nloop = 0;                                                     \
        (adxb)->lp_end_ofst = 0;                                               \
        (adxb)->lp_end_pos = 0;                                                \
        (adxb)->lp_start_ofst = 0;                                             \
        (adxb)->lp_start_pos = 0;                                              \
        (adxb)->lp_ins_nsmpl = 0;                                              \
        (adxb)->dec.nch = (adxb)->nch;                                         \
        (adxb)->dec.blklen = (adxb)->blklen;                                   \
        (adxb)->dec.blksmpl = (adxb)->blksmpl;                                 \
        (adxb)->dec.obuf = (adxb)->pcmbuf;                                     \
        (adxb)->dec.obufsize = (adxb)->pcmbsize;                               \
        (adxb)->dec.obufdist = (adxb)->pcmbdist;                               \
        (adxb)->dec.coef[0] = (adxb)->k0;                                      \
        (adxb)->dec.coef[1] = (adxb)->k1;                                      \
        (adxb)->dec.dly = (adxb)->dly;                                         \
        (adxb)->wpos = 0;                                                      \
        (adxb)->nsmpl = 0;                                                     \
        (adxb)->format = (format_id);                                          \
    } while (0)
Uint8 *adxb_parse_au_header(Uint8 *header, int size, int *rate,
                                 int *channels, int *bits, int *total,
                                 int *encoding)
{
    Uint8 *p = header;
    Uint32 signature;
    Uint32 raw;
    int offset;
    Uint32 bytes;
    Uint32 format;

    signature = ADX_LE32(p);
    p += 4;
    if (signature != AU_MAGIC_OLD && signature != AU_MAGIC) {
        return NULL;
    }
    raw = ADX_LE32(p);
    p += 4;
    offset = ADX_SWAP32(raw);
    if (offset > size) {
        return NULL;
    }
    raw = ADX_LE32(p);
    bytes = ADX_SWAP32(raw);
    p += 4;
    raw = ADX_LE32(p);
    format = ADX_SWAP32(raw);
    p += 4;
    switch (format) {
    case AU_ULAW:
        *encoding = ADXB_ULAW;
        *bits = 8;
        break;
    case AU_LINEAR8:
        *encoding = ADXB_PCM8;
        *bits = 8;
        break;
    case AU_LINEAR16:
        *encoding = ADXB_PCM16;
        *bits = 16;
        break;
    default:
        return NULL;
    }
    *rate = ADX_LE32(p);
    *rate = ADX_SWAP32(*rate);
    p += 4;
    *channels = ADX_LE32(p);
    *channels = ADX_SWAP32(*channels);
    /* @hack spelling: a branch for each encoding and an else none reaches,
     * where one test for ADXB_PCM16 would do */
    if (*encoding == ADXB_ULAW) {
        *total = bytes / *channels;
    } else if (*encoding == ADXB_PCM8) {
        *total = bytes / *channels;
    } else if (*encoding == ADXB_PCM16) {
        *total = (bytes >> 1) / *channels;
    } else {
        *total = ENDLESS;
    }
    /* @hack type: offset added to header's address as a Uint32, where
     * header + offset would do */
    return (Uint8 *)((Uint32)header + offset);
}

Bool ADXB_CheckAu(const Sint8 *header)
{
    /* @hack spelling: an if that returns TRUE or FALSE, where returning the
     * test would do */
    if (runtime_memory_compare(header, adx_au_magic, 4) == 0 || runtime_memory_compare(header, adx_au_legacy_magic, 4) == 0) {
        return TRUE;
    }
    return FALSE;
}

int ADX_DecodeInfoAu(Sint8 *header, int size, Sint16 *offset,
                               Sint8 *enc, Sint8 *bits, Sint8 *block_bytes,
                               Sint8 *channels, int *rate, int *total,
                               int *block_samples, int *encoding)
{
    int sample_rate;
    int channel_count;
    int sample_bits;
    int samples;
    Sint8 *data;
    Sint16 start;

    if (size < AU_MIN_BYTES) {
        *offset = 0;
        return -1;
    }
    data = (Sint8 *)adxb_parse_au_header((Uint8 *)header, size, &sample_rate,
                                       &channel_count, &sample_bits, &samples,
                                       encoding);
    if (!data) {
        return -1;
    }
    /* @hack redundant: the else after a return, where its block alone would
     * do */
    else {
        start = data - header;
        *offset = start;
        if (start <= 0) {
            return -1;
        }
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

int ADXB_DecodeHeaderAu(struct adxb_obj *adxb, Sint8 *header, int size)
{
    Sint16 offset;
    int encoding;
    int status;

    adxb->unk_02 = 1;
    status = ADX_DecodeInfoAu(header, size, &offset, &adxb->enc, &adxb->bps,
                              &adxb->blklen, &adxb->nch, &adxb->sfreq,
                              &adxb->total, &adxb->blksmpl, &encoding);
    if (status < 0) {
        return 0;
    }
    ADXB_SETUP_PCM(adxb, ADXB_FORMAT_AU);
    adxb->pcm_encoding = encoding;
    memset(adxb->dly, 0, sizeof(adxb->dly));
    return offset;
}
