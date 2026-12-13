/* @unit 0c2c86e0-0c2c8884 @fill 00:0009 @poolalign 32 -extra=a=800 -speed */
typedef struct FBEntry FBEntry;
struct FBEntry {
    unsigned short flags, reserved;
    FBEntry *prev, *next;
    unsigned int address, size;
    unsigned int *owner;
};
typedef struct { FBEntry *used, *used_tail, *free, *free_tail; } FBLists;
typedef struct VQEntry VQEntry;
struct VQEntry {
    unsigned short flags, reserved;
    VQEntry *next;
    unsigned int address;
    unsigned int *slots[16];
};
typedef struct {
    unsigned int mode, memory_size, param8, param12;
    unsigned int start0, size0, start1, size1, param32;
    FBLists lists[2];
    VQEntry *vq;
} Allocator;
extern Allocator kmytex_fb_work;

int kmyGetFreeSize(unsigned int *total_out, unsigned int *largest_out)
{
    Allocator *dma = &kmytex_fb_work;
    unsigned int sum0, sum1, sum_vq;
    unsigned int max1 = (sum0 = sum1 = 0), max0 = 0, size, count, i;
    FBEntry *entry;
    VQEntry *vq;

    sum_vq = 0;
    (void)&sum0;
    (void)&sum1;
    (void)&sum_vq;
    entry = dma->lists[0].free;
    if (entry) do {
        if (entry->size > max0)
            max0 = entry->size;
        sum0 += entry->size;
        entry = entry->next;
    } while (entry);
    entry = dma->lists[1].free;
    if (entry) do {
        if (entry->size > max1)
            max1 = entry->size;
        sum1 += entry->size;
        entry = entry->next;
    } while (entry);
    vq = dma->vq;
    if (vq) do {
        switch (vq->flags & 0xf000) {
        case 0x1000: size = 144; count = 16; break;
        case 0x2000: size = 160; count = 16; break;
        case 0x3000: size = 192; count = 16; break;
        case 0x4000: size = 224; count = 16; break;
        case 0x5000: size = 512; count = 8; break;
        case 0x6000: size = 864; count = 4; break;
        case 0x7000: size = 2048; count = 2; break;
        case 0x8000: size = 3424; count = 1; break;
        default: size = 0; count = 0; break;
        }
        for (i = 0; i < count; i++)
            if (!vq->slots[i])
                sum_vq += size;
        vq = vq->next;
    } while (vq);
    *total_out = sum0 + sum1 + sum_vq;
    *largest_out = max0 < max1 ? max1 : max0;
    return 0;
}
