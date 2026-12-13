/* @unit 0c2dcc4a-0c2dcdc8 @fill 00 */
extern const char mwsnd_err_dma_handle_null[];
extern const char mwsnd_err_dma_src_align[];
extern const char mwsnd_err_dma_dst_align[];
extern const char mwsnd_err_dma_size_align[];
typedef struct {
    char reserved[16];
    int block_bits;
    char reserved14[12];
    int position[2];
    int size;
    int channel[2];
} SndObject;

extern int nlsnd_g2_dma_transfer_data(int channel, int value, int position, int size);
extern void middleware_mw_rna_err_call_func(const char *fmt, ...);

#define REPORT_TRANSFER_ERROR(status) \
    if ((status) < 0) { \
        if ((status) == -1) { middleware_mw_rna_err_call_func(mwsnd_err_dma_handle_null); return; } \
        else if ((status) == -2) { middleware_mw_rna_err_call_func(mwsnd_err_dma_src_align); return; } \
        else if ((status) == -3) { middleware_mw_rna_err_call_func(mwsnd_err_dma_dst_align); return; } \
        else if ((status) == -4) middleware_mw_rna_err_call_func(mwsnd_err_dma_size_align); \
    }

void mwsnd_dma_write_samples(SndObject *object, int index, int start, int value, int length)
{
    int byte_index, block_bits, divisor, offset, bytes, result;
    register int position;
    int (*send)(int,int,int,int);
    int payload = value;
    index *= sizeof(int);
    byte_index = index;
    index += (int)object->position;
    block_bits = object->block_bits;
    divisor = 8;
    position = *(int *)index + (start * block_bits / divisor);
    bytes = length * block_bits / divisor;
    result = (send = nlsnd_g2_dma_transfer_data)(*(int *)((char *)object->channel + byte_index), payload, position, bytes);
    REPORT_TRANSFER_ERROR(result)
}

void mwsnd_dma_write_guard_block(SndObject *object, int index, int start, int value)
{
    unsigned int byte_index;
    int result;
    int payload = value;
    index *= sizeof(int);
    byte_index = index;
    index += (int)object->position;
    start = (start * object->block_bits / 8) + *(int *)index;
    result = nlsnd_g2_dma_transfer_data(*(int *)((char *)object->channel + byte_index), payload, start, 32);
    REPORT_TRANSFER_ERROR(result)
}

void mwsnd_dma_write_with_guard(register SndObject *object, int index, int start, int value, int length)
{
    mwsnd_dma_write_samples(object, index, start, value, length);
    if (start == 0) {
        int frame = object->size / object->block_bits;
        frame *= 8;
        frame += start;
        mwsnd_dma_write_guard_block(object, index, frame, value);
    }
}
