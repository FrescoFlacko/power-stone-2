/* @unit 0c2fba3c-0c2fbc38 @fill 00 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef short Sint16;
typedef int Sint32;
extern const float adx_float_high_nibble_table[256];
extern const float adx_float_low_nibble_table[256];
int ADX_DecodeSteFloat(signed char *ibuf, int nblk, short *obufl, short *dlyl,
                          short *obufr, short *dlyr, short k0, short k1);

int ADX_DecodeSteFloat(signed char *ibuf, int nblk, short *obufl, short *dlyl,
                          short *obufr, short *dlyr, short k0, short k1)
{
    Sint32 blk;
    Sint32 right_blk;
    Sint32 left_blk;
    float step;
    Uint8 *in;
    float x;
    float newer_l;
    float c1;
    float scale;
    float newer_r;
    float older_l;
    Sint32 code;
    float c0;
    Sint16 header;
    Sint32 j;
    float older_r;
    register Sint32 sample;
    in = (Uint8 *)ibuf;
    newer_l = (float)(dlyl[0] << 16);
    older_l = (float)(dlyl[1] << 16);
    newer_r = (float)(dlyr[0] << 16);
    older_r = (float)(dlyr[1] << 16);
    c0 = (float)(k0 << (16 - 12)) / ((float)(1 << 16));
    c1 = (float)(k1 << (16 - 12)) / ((float)(1 << 16));
    for (blk = 0, right_blk = 1, left_blk = 0; blk < nblk / 2;
         blk++, right_blk = right_blk + 2, left_blk += 2) {
        header = ((((*(Sint16 *)in) >> 8) & 0xff) | (((*(Sint16 *)in) << 8) & ~0xff));
        if (header & 0x8000) {
            return left_blk;
        }
        scale = (float)((header & 0x1fff) + 1);
        in += 2;
        for (j = 0; j < 32; j += 2) {
            code = *in++;
            step = adx_float_high_nibble_table[code];
            x = (c0 * newer_l) + (c1 * older_l) + (scale * step);
            older_l = newer_l;
            newer_l = x;
            sample = (Sint32)x;
            *obufl++ = sample >> 16;
            step = adx_float_low_nibble_table[code];
            x = (c0 * newer_l) + (c1 * older_l) + (scale * step);
            older_l = newer_l;
            newer_l = x;
            sample = (Sint32)x;
            *obufl++ = sample >> 16;
        }
        header = ((((*(Sint16 *)in) >> 8) & 0xff) | (((*(Sint16 *)in) << 8) & ~0xff));
        if (header & 0x8000) {
            return right_blk;
        }
        scale = (float)((header & 0x1fff) + 1);
        in += 2;
        for (j = 0; j < 32; j += 2) {
            code = *in++;
            step = adx_float_high_nibble_table[code];
            x = (c0 * newer_r) + (c1 * older_r) + (scale * step);
            older_r = newer_r;
            newer_r = x;
            sample = (Sint32)x;
            *obufr++ = sample >> 16;
            step = adx_float_low_nibble_table[code];
            x = (c0 * newer_r) + (c1 * older_r) + (scale * step);
            older_r = newer_r;
            newer_r = x;
            sample = (Sint32)x;
            *obufr++ = sample >> 16;
        }
    }
    dlyl[0] = (Sint32)newer_l >> 16;
    dlyl[1] = (Sint32)older_l >> 16;
    dlyr[0] = (Sint32)newer_r >> 16;
    dlyr[1] = (Sint32)older_r >> 16;
    return nblk;
}
