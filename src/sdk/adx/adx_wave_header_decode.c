/* @unit 0c2f164c-0c2f18ec @fill 00 */
/* CRI audio header readers, PCM transfers, and dictionary-code stream helpers. */
#define B(p,o) (*(signed char *)((char *)(p)+(o)))
#define U(p,o) (*(unsigned char *)((char *)(p)+(o)))
#define H(p,o) (*(short *)((char *)(p)+(o)))
#define W(p,o) (*(unsigned short *)((char *)(p)+(o)))
#define I(p,o) (*(int *)((char *)(p)+(o)))
#define LE32(p) ((unsigned int)U(p,0) | ((unsigned int)U(p,1)<<8) | ((unsigned int)U(p,2)<<16) | ((unsigned int)U(p,3)<<24))
extern void ADXB_ExecOneAuUlaw(void *);
extern void ADXB_ExecOneAu8(void *);
extern void ADXB_ExecOneAu16(void *);
extern int ADXPD_GetStat(int);
extern void *memset(void *, int, unsigned int);
extern int runtime_memory_compare(const void *, const void *, int);

/* manual: dispatch the AU sample format without changing the decoder pointer. */
void ADXB_ExecOneAu(void *decoder);

/* manual: preserve format-specific writes even though common defaults overwrite them. */
int ADX_DecodeInfoSpsd(void *header, int size, short *offset, signed char *encoding,
                     signed char *bits, signed char *block, signed char *channels,
                     int *rate, int *samples, int *scale, short *format);

/* manual: locate aligned format/data chunks and validate the PCM output fields. */
extern void *adx_wav_fmt_tag;
extern void *adx_wav_data_tag;
int ADX_DecodeInfoWav(void *header, int size, short *offset, signed char *encoding, signed char *bits, signed char *block, signed char *channels, int *rate, int *samples, int *scale, short *format) {
    long pos = 0;
    char *fmt;
    char *p;
    unsigned int bytes;
    while (pos < size) {
        if (runtime_memory_compare(((char *) header) + pos, adx_wav_fmt_tag, 4) == 0)
            break;
        pos += 1;
    }
    if ((pos == size) || (pos % 4))
        return -1;
    fmt = ((char *) header) + (pos + 8);
    if (*(unsigned short *)fmt > 1)
        goto invalid_fmt;
    pos = 0;
    while (pos < size) {
        if (runtime_memory_compare(((char *) header) + pos, adx_wav_data_tag, 4) == 0)
            break;
        ++pos;
    }
    if (pos == size) {
invalid_fmt:
        return -1;
    }
    p = ((char *) header) + (pos + 4);
    bytes = ((((unsigned int) (*((unsigned char *) (((char *) p) + 0)))) | (((unsigned int) (*((unsigned char *) (((char *) p) + 1)))) << 8)) | (((unsigned int) (*((unsigned char *) (((char *) p) + 2)))) << 16)) | (((unsigned int) (*((unsigned char *) (((char *) p) + 3)))) << 24);
    pos += 8;
    *offset = pos;
    *encoding = -1;
    p = fmt + 4;
    *rate = ((((unsigned int) (*((unsigned char *) (((char *) p) + 0)))) | (((unsigned int) (*((unsigned char *) (((char *) p) + 1)))) << 8)) | (((unsigned int) (*((unsigned char *) (((char *) p) + 2)))) << 16)) | (((unsigned int) (*((unsigned char *) (((char *) p) + 3)))) << 24);
    *channels = *((short *) (((char *) fmt) + 2));
    *bits = *((short *) (((char *) fmt) + 14));
    *block = *((short *) (((char *) fmt) + 12));
    *samples = ((int) bytes) / (*block);
    *scale = 1;
    if ((*bits) == 16)
        *format = 0;
    else
        if ((*bits) == 8)
        *format = 1;
    else
        if ((*bits) == 4) {
        *block = (*channels) * 2;
        *scale = 4;
        *samples = (bytes >> 1) / ((unsigned int) ((int) (*channels)));
        *bits = 16;
        *format = 2;
    }
    if (!*bits)
        return -1;
    else if (!*block)
        return -1;
    else if (*channels <= 0 || *channels > 2)
        return -1;
    {
        int sample_rate;
        if (!(sample_rate = *rate))
            return -1;
    }
    return 0;
}

/* manual: decode header outputs and reset the audio transfer bookkeeping. */
int ADXB_DecodeHeaderSpsd(void *decoder, void *header, int size);

/* manual: decode header outputs and reset the audio transfer bookkeeping. */
typedef struct {
    short f00, state;
    char g04[8];
    signed char encoding, bits, channels, block;
    int scale, rate, samples;
    short h28, g30;
    int i32;
    short h36, h38;
    int i40, i44, i48, i52, g56, i60, i64, i68;
    short h72, h74;
    unsigned char buf[4];
    char g80[8];
    int i88, i92, i96, i100, i104, i108;
    char g112[12];
    short copy[2];
    unsigned char *p128;
    char g132[20];
    int i152, i156;
    char g160[8];
    short h168, format;
} AdxbWav;
int ADXB_DecodeHeaderWav(AdxbWav *d, void *header, int size) {
    short offset;
    int result;
    d->state = 1;
    result = ADX_DecodeInfoWav(header, size, &offset, &d->encoding, &d->bits, &d->block, &d->channels, &d->rate, &d->samples, &d->scale, &d->format);
    if (result < 0)
        return 0;
    d->h28 = 0;
    d->h74 = 0;
    d->h72 = 0;
    d->h38 = 0;
    d->h36 = 0;
    d->i52 = 0;
    d->i48 = 0;
    d->i44 = 0;
    d->i40 = 0;
    d->i32 = 0;
    d->i88 = d->channels;
    d->i92 = d->block;
    d->i96 = d->scale;
    d->i100 = d->i60;
    d->i104 = d->i64;
    d->i108 = d->i68;
    d->copy[0] = d->h72;
    d->copy[1] = d->h74;
    d->p128 = d->buf;
    d->i156 = 0;
    d->i152 = 0;
    d->h168 = 1;
    memset(d->buf, 0, 4);
    return offset;
}

/* manual: transfer interleaved PCM into planar output and notify the owner. */
void ADXB_ExecOneSpsd(void *decoder);

/* manual: transfer interleaved PCM into planar output and notify the owner. */
void ADXB_ExecOneWav16(void *decoder);

/* manual: transfer interleaved PCM into planar output and notify the owner. */
void ADXB_ExecOneWav8(void *decoder);

/* manual: transfer interleaved PCM into planar output and notify the owner. */
void ADXB_ExecOneWav4(void *decoder);

/* manual: enqueue a mono transfer only when the PCM decoder is idle. */

/* manual: enqueue both planar channel destinations when the decoder is idle. */

#define VB(a) (*(volatile signed char *)(a))
#define VU(a) (*(volatile unsigned char *)(a))
#define VH(a) (*(volatile short *)(a))
#define VW(a) (*(volatile unsigned short *)(a))
#define VI(a) (*(volatile int *)(a))
extern void modem_dte_finish_tx_data(int);
extern int modem_dte_provide_tx_buffer(void *);
extern void modem_v42_empty_rx(void);
extern void modem_decoder_compressed_mode(void);
extern int modem_decrypt(int);
extern void modem_write_to_dte(int);
extern void modem_decoder_search_dictionary_tm(void);
extern void modem_init_decoder(void);
extern int modem_find_d_left_brother(int, short *);
extern int modem_encrypt(int);
void modem_decoder_transparent_mode(void);

/* manual: drain compressed input while honoring output batching and the initial time budget. */
void modem_v42bis_decoder(void);

/* manual: consume an escaped dictionary byte, wrap the input ring, and update escape state. */
void modem_decoder_transparent_mode(void);

/* manual: insert a dictionary entry, find a free code, and splice it into the prefix chains. */
void modem_add_node_decoder(void);

/* manual: emit a packed dictionary code into the byte ring, retaining the remaining bits. */
void modem_write_codeword_to_tm(int value);
