/* @unit 0c2c8380-0c2c8528 @fill 00:0009 @poolalign 32 -extra=a=800 */
typedef struct {
    unsigned int serial, reserved[7], type, reserved36, in_use, tail[5];
} DMAHandle;

typedef struct { short write, read, count; } DMARing;

typedef struct {
    unsigned int reserved0, serial, depth, mask;
    unsigned int reserved16[7];
    DMARing ring[3];
    short padding;
    DMAHandle bank0[32], bank1[32], bank2[32];
} DMAAllocator;

extern DMAAllocator kamui_values;
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
extern int kamui_zero_memory(void *, unsigned int);

DMAHandle *kmyGetDMAHANDLE(unsigned int type)
{
    DMAAllocator *dma = &kamui_values;
    DMAHandle *handle = 0;


    if (dma->depth == 0) {
        dma->mask = _builtin_get_imask();
        _builtin_set_imask(15);
    }
    dma->depth++;

    switch (type) {
    case 0:
        if (dma->ring[0].count < 32) {
            dma->ring[0].count++;
            handle = &dma->bank0[dma->ring[0].write++];
            dma->ring[0].write &= 31;
        } else {
            handle = 0;
        }
        break;
    case 1:
        if (dma->ring[1].count < 32) {
            dma->ring[1].count++;
            handle = &dma->bank1[dma->ring[1].write++];
            dma->ring[1].write &= 31;
        } else {
            handle = 0U;
        }
        break;
    case 2:
        if (dma->ring[2].count < 32) {
            dma->ring[2].count++;
            handle = &dma->bank2[dma->ring[2].write++];
            dma->ring[2].write &= 31;
        } else {
            handle = 0;
            goto done;
        }
        break;
    }

done:
    if (handle) goto acquired;
    {
        --dma->depth;
        (void)(!dma->depth && (_builtin_set_imask(dma->mask), 1));
        return 0;
    }
acquired:
    kamui_zero_memory(handle, 64);
    handle->in_use = 1;
    goto set_type;
set_type:
    handle->type = type;
    handle->serial = dma->serial++;
    if (dma->serial >= 0x80000000U)
        dma->serial = 1;
    return handle;
}
