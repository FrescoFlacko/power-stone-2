/* @unit 0c2c2d0c-0c2c2eb0 @fill 00 */
typedef int Sint32;
typedef unsigned int Uint32;
typedef short Sint16;
typedef unsigned short Uint16;
typedef signed char Sint8;
typedef unsigned char Uint8;
typedef float Float;
extern float _builtin_sqrtf(float);
extern float runtime_cos(float);
#define sqrtf _builtin_sqrtf
#define cos runtime_cos
#define TWO_PI 6.283185307F
#define BYTE_BITS 8
#define COEF_ONE 4096.0F
#define BLK_HDR_LEN 2
#define ADX_MARK 0x8000
#define ADX_DTOFS_BASE 4
#define ADX_HDR_INFO_LEN 16
#define READ16(p) ((((Uint16)*(const Sint16 *)(p) >> 8) & 0xff) | (((Uint16)*(const Sint16 *)(p) << 8) & 0xff00))
#define READ32(p) ((Uint8)((*(const Sint32 *)(p)) >> 24) | (((*(const Sint32 *)(p)) >> 8) & 0xff00) | (((*(const Sint32 *)(p)) << 8) & mask) | ((Uint32)(*(const Sint32 *)(p)) << 24))
void ADX_GetCoefficient(int cof, int sfreq, Sint16 *k0, Sint16 *k1)
{
    Float a;
    Float b;
    Float c;

    a = sqrtf(2.0F) - cos(TWO_PI * cof / sfreq);
    b = sqrtf(2.0F) - 1.0F;
    c = (a - sqrtf((a + b) * (a - b))) / b;
    *k0 = (Sint16)(c * (2.0F * COEF_ONE));
    *k1 = (Sint16)(-(c * c * COEF_ONE));
}

int ADX_DecodeInfo(Sint8 *hdr, int hdrsize, Sint16 *dtofs, Sint8 *enc,
                      Sint8 *bps, Sint8 *blklen, Sint8 *nch, Sint32 *sfreq,
                      Sint32 *total, Sint32 *blksmpl)
{
    /* @hack spelling: data, a copy of hdr that the fields after the mark
     * are read through, where hdr would do */
    Sint8 *data = hdr;
    Uint16 mark;
    Sint16 offset;
    Sint32 pos;
    Sint32 mask;

    if (hdrsize < ADX_HDR_INFO_LEN) {
        return -1;
    }
    mark = READ16(hdr);
    if (mark != ADX_MARK) {
        return -2;
    }
    pos = sizeof(Uint16);
    *dtofs = ((Uint8)((offset = *(const Sint16 *)(data + pos)) >> 8) | (Sint16)((offset << 8) & 0xff00)) + ADX_DTOFS_BASE;
    pos += sizeof(Sint16);
    *enc = data[pos++];
    *blklen = data[pos++];
    *bps = data[pos++];
    *nch = data[pos++];
    mask = 0xff0000;
    *sfreq = READ32(data + pos);
    pos += sizeof(Sint32);
    *total = READ32(data + pos);
    *blksmpl = (*blklen - BLK_HDR_LEN) * BYTE_BITS / *bps;

    return 0;
}
