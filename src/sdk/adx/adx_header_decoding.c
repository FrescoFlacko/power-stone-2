/* @unit 0c2dba70-0c2dbc74 @fill 00 */
typedef unsigned int U32;
typedef unsigned short U16;
typedef unsigned char U8;
#define W(a) (*(volatile U32 *)(a))

typedef struct {
    short state;
    short format;
    int reserved4;
    int predictor;
    signed char header_type, bits, block_size, channels;
    int field16, rate, samples;
    short coefficient;
    short reserved30;
    int loop_enabled;
    union {
        int start;
        struct { short low, high; } halves;
    } loop;
    int loop_field40, loop_field44, loop_field48, loop_field52;
    int reserved56, field60, field64, field68;
    short field72, field74;
    unsigned char work[12];
    int active_block_size, active_channels, active16, active60, active64, active68;
    int reserved112[3];
    short active72, active74;
    void *write_data;
    int reserved132[6];
    int offset;
    int reserved160[2];
    short count;
} AdxBufferHeader;

/* ---- ADXB: the decoder object, as byte offsets ---- */
#define AB8(o) (*(signed char *)(adxb + (o)))
#define AB16(o) (*(short *)(adxb + (o)))
#define AB32(o) (*(int *)(adxb + (o)))

extern int ADX_DecodeInfo(char *ibuf, int ibuflen, short *hdrsize, char *hdrtype, char *nbits,
                          char *nch, char *blklen, int *sfreq, int *nsmpl, int *f16);
extern int ADX_DecodeInfoExADPCM2(char *ibuf, int ibuflen, short *coef);
extern int ADX_DecodeInfoExLoop(char *ibuf, int ibuflen, int *f32, int *f36, short *f38,
                                int *f40, int *f44, int *f48, int *f52);
extern void ADXPD_SetCoef(int adxpd, int sfreq, int coef);
extern int ADXPD_GetNumBlk(int adxpd);
extern void ADXB_CopyExtraBufSte(int a, int b, int c, int d);
extern void ADXB_CopyExtraBufMono(int a, int b, int c, int d);
extern void memset(void *, int, U32);

int ADXB_CheckAu(int);
int ADXB_CheckSpsd(int);
int ADXB_CheckWav(int);
int ADXB_DecodeHeaderAiff(int, int, int);
int ADXB_DecodeHeaderAu(int, int, int);
int ADXB_DecodeHeaderSpsd(int, int, int);
int ADXB_DecodeHeaderWav(int, int, int);

int ADXB_DecodeHeaderAdx(AdxBufferHeader *adxb, char *ibuf, int ibuflen)
{
    short hdrsize;
    int status;
    adxb->format = 1;
    status = ADX_DecodeInfo(ibuf, ibuflen, &hdrsize, (char *)&adxb->header_type, (char *)&adxb->bits, (char *)&adxb->channels, (char *)&adxb->block_size,
                       &adxb->rate, &adxb->samples, &adxb->field16);
    if (status < 0)
        return 0;
    status = ADX_DecodeInfoExADPCM2(ibuf, ibuflen, &adxb->coefficient);
    if (status < 0)
        return 0;
    ADXPD_SetCoef(adxb->predictor, adxb->rate, adxb->coefficient);
    ADX_DecodeInfoExLoop(ibuf, ibuflen, &adxb->loop_enabled, &adxb->loop.start, &adxb->loop.halves.high,
                         &adxb->loop_field40, &adxb->loop_field44, &adxb->loop_field48, &adxb->loop_field52);
    adxb->active_block_size = adxb->block_size;
    adxb->active_channels = adxb->channels;
    adxb->active16 = adxb->field16;
    adxb->active60 = adxb->field60;
    adxb->active64 = adxb->field64;
    adxb->active68 = adxb->field68;
    *(short *)((char *)adxb + 124) = adxb->field72;
    adxb->active74 = adxb->field74;
    adxb->write_data = (char *)adxb + 76;
    adxb->offset = 0;
    adxb->count = 0;
    memset(adxb->work, 0, 4);
    return hdrsize;
}

int ADXB_DecodeHeader(int a4, int a5, int a6)
{
    int tag = *(unsigned short *)a5;
    tag = (unsigned char)(tag >> 8) | ((tag << 8) & 0xff00);
    if ((unsigned short)tag == 0x8000) {
        return ADXB_DecodeHeaderAdx((AdxBufferHeader *)a4, (char *)a5, a6);
    } else if (ADXB_CheckSpsd(a5)) {
        return ADXB_DecodeHeaderSpsd(a4, a5, a6);
    } else if (ADXB_CheckWav(a5)) {
        return ADXB_DecodeHeaderWav(a4, a5, a6);
    } else if (adx_aiff_check_magic(a5)) {
        return ADXB_DecodeHeaderAiff(a4, a5, a6);
    } else if (ADXB_CheckAu(a5)) {
        return ADXB_DecodeHeaderAu(a4, a5, a6);
    }
    return 0x0;
}
