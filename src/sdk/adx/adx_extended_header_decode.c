/* @unit 0c2c2eb0-0c2c306c @fill 00 */
typedef unsigned char U8;
typedef unsigned short U16;
typedef unsigned int U32;
#define BE16(p) ((U16)((U8)((*(U16 *)(p)) >> 8) | ((*(U16 *)(p) << 8) & 0xff00)))
#define SWAP32(x) ((U8)((x) >> 24) | (((x) >> 8) & 0xff00) | (((x) << 8) & middle_mask) | ((U32)(x) << 24))

typedef struct {
    U16 signature;
    short header_size;
    U8 reserved4[12];
    U16 block_size;
} AdxBlockHeader;

int ADX_DecodeInfoExADPCM2(const AdxBlockHeader *header, int size, U16 *block)
{
    int word;

    if (size < 18)
        return -1;
    word = header->signature;
    word = (U8)(word >> 8) | ((word << 8) & 0xff00);
    if ((U16)word != 0x8000)
        return -2;
    word = header->header_size;
    word = (U8)(word >> 8) | ((word << 8) & 0xff00);
    if (word < 14)
        return -1;
    {
        *block = (U8)(header->block_size >> 8) | (short)((header->block_size << 8) & -256);
    }
    return 0;
}

int ADX_DecodeInfoExLoop(const U8 *header, int size, int *version, short *loop,
                        short *count, U32 *start_sample, U32 *start_byte,
                        U32 *end_sample, U32 *end_byte)
{
    int word, half;
    unsigned short signature;

    *loop = 0;
    half = 48;
    if (size < half) return -1;
    signature = (U8)((half = *(const U16 *)header) >> 8) | ((half << 8) & 0xff00);
    if (signature != 0x8000) return -2;
    half = (U8)((half = *(const short *)(header + 2)) >> 8) | ((half << 8) & 0xff00);
    if (half < 44) return -1;
    *version = ((U8)((half = *(const short *)(header + 20)) >> 8) | ((half << 8) & 0xff00));
    *loop = ((U8)((half = *(const short *)(header + 22)) >> 8) | ((half << 8) & 0xff00));
    if (*loop != 1) return -2;
    *count = ((U8)((half = *(const short *)(header + 26)) >> 8) | ((half << 8) & 0xff00));
    { int middle_mask = 0x00ff0000;
    word = *(const int *)(header + 28);
    *start_sample = SWAP32(word);
    word = *(const int *)(header + 32);
    *start_byte = SWAP32(word);
    word = *(const int *)(header + 36);
    *end_sample = SWAP32(word);
    *end_byte = SWAP32((*(const int *)(header + 40)));
    }
    return 0;
}
