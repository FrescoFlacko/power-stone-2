/* @unit 0c2fb924-0c2fba3c @fill 00 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef short Sint16;
typedef int Sint32;
extern const float adx_float_high_nibble_table[256];
extern const float adx_float_low_nibble_table[256];
int ADX_DecodeMonoFloat(signed char *ibuf, int nblk, short *obuf, short *dly,
                           short k0, short k1);

int ADX_DecodeMonoFloat(signed char *ibuf, int nblk, short *obuf, short *dly,
                           short k0, short k1)
{
    Uint8 *in;
    Sint32 blk;
    Sint16 header;
    Sint32 j;
    register Sint32 code;
    register Sint32 sample;
    register float c0;
    register float c1;
    register float newer;
    register float older;
    register float scale;
    register float step;
    register float x;
    in = (Uint8 *)ibuf;
    newer = (float)(dly[0] << 16);
    older = (float)(dly[1] << 16);
    c0 = (float)(k0 << (16 - 12)) / ((float)(1 << 16));
    c1 = (float)(k1 << (16 - 12)) / ((float)(1 << 16));
    for (blk = 0; blk < nblk; blk++) {
        header = ((((*(Sint16 *)in) >> 8) & 0xff) | (((*(Sint16 *)in) << 8) & ~0xff));
        if (header & 0x8000) {
            return blk;
        }
        scale = (float)((header & 0x1fff) + 1);
        in += 2;
        for (j = 0; j < 32; j += 2) {
            code = *in++;
            step = adx_float_high_nibble_table[code];
            x = (c0 * newer) + (c1 * older) + (scale * step);
            older = newer;
            newer = x;
            sample = (Sint32)x;
            *obuf++ = sample >> 16;
            step = adx_float_low_nibble_table[code];
            x = (c0 * newer) + (c1 * older) + (scale * step);
            older = newer;
            newer = x;
            sample = (Sint32)x;
            *obuf++ = sample >> 16;
        }
    }
    dly[0] = (Sint32)newer >> 16;
    dly[1] = (Sint32)older >> 16;
    return nblk;
}
