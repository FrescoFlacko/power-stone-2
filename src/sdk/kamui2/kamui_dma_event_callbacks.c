/* @unit 0c2defe0-0c2df2f0 @fill 00:0009 -extra=a=800 -speed */
typedef unsigned int U32;
typedef unsigned short U16;
#define W(a) (*(volatile U32 *)(a))

typedef struct DMAQ DMAQ;
struct DMAQ {
    int id;
    U32 flags, type, size, source, destination;
    void (*callback)(DMAQ *);
    union { unsigned short u; short s; } done; short status;
    int ring;
    U32 start_time, state, reserved2;
    U32 count, src_step, dst_step, mode;
};
typedef struct {
    U32 reserved[2];
    int busy;
    U32 reserved2;
    void (*render_error)(void *);
    void (*transfer_error)(void *);
    DMAQ *normal_active, *special_active;
    DMAQ *active[3];
    short write0, read0, count0;
    short write1, read1, count1;
    short write2, read2, count2;
} DMAState;
extern DMAState kamui_values;

extern int kmiGetITPCurrent(U32 a);
extern int kmiStartupDMA(void);

/* manual: DMA-end event handler: records the event bit, chains the next chunk or retires the queue entry. */
int kamui_dma_complete_callback(int *event)
{
    DMAState *s = &kamui_values;
    DMAQ *q;
    if (*event == 17) q = s->normal_active;
    else q = s->special_active;
    if (q == 0) return 1;
    switch (*event) {
    case 17: q->status |= 0x4000; break;
    case 18: q->status |= 0x8000; break;
    case 19: q->status |= 0x100; break;
    case 25: q->status |= 1; kmiGetITPCurrent(q->count); break;
    case 24: q->status |= 2; kmiGetITPCurrent(q->count); break;
    case 23: q->status |= 4; kmiGetITPCurrent(q->count); break;
    case 22: q->status |= 8; kmiGetITPCurrent(q->count); break;
    case 21: q->status |= 16; kmiGetITPCurrent(q->count); break;
    }
    {
        short mask = q->done.s;
        short status = q->status;
        unsigned short covered = mask;
        if (0U) { q->status = mask + covered; q->done.s = mask; }
        if ((U16)(covered &= status) != q->done.u) return 1;
    }
    if (q->type == 4 && q->count > 0) {
        if (q->flags & 8) {
            q->count--;
            q->source += q->src_step;
            q->destination += q->dst_step;
            q->status = 0;
            (void)W(0xffa0002c);
            W(0xffa0002c) = 0;
            W(0xffa00020) = q->source;
            W(0xffa00028) = q->size >> 5;
            W(0xffa0002c) = 0x12c1;
            W(0xffa00040) = 0x8201;
            W(0xa05f6800) = q->destination;
            W(0xa05f6804) = q->size;
            W(0xa05f6808) = 1;
        } else {
            q->count--;
            q->source += q->src_step;
            q->destination += q->dst_step;
            q->status = 0;
            W(0xa05f7c80) = 0x6702007f;
            W(0xa05f7c00) = q->destination;
            W(0xa05f7c04) = q->source;
            W(0xa05f7c08) = q->size;
            W(0xa05f7c0c) = q->mode;
            W(0xa05f7c10) = 0;
            W(0xa05f7c14) = 1;
            W(0xa05f7c18) = 1;
        }
        goto done;
    }
    switch (q->ring) {
    case 0:
        s->count0--;
        s->read0++;
        s->read0 &= 31;
        s->active[0] = 0;
        break;
    case 1:
        s->count1--;
        s->read1++;
        s->read1 &= 31;
        s->active[1] = 0;
        break;
    case 2:
        s->count2--;
        s->read2++;
        s->read2 &= 31;
        s->active[2] = 0;
        break;
    }
    if (q->flags & 8) s->special_active = 0;
    else s->normal_active = 0;
    q->start_time = ((q->start_time - W(0xffd8000c)) * 128U) / 100;
    q->state = 0;
    if (q->callback) q->callback(q);
    kmiStartupDMA();
done:
    return 1;
}

int kmiCallbackError(int *event)
{
    DMAState *s = &kamui_values;
    void *context = s->special_active;
    void (*callback)(void *);
    switch (*event) {
    case 27:
        callback = s->render_error;
        if (callback != 0)
            callback(context);
        break;
    case 28:
        callback = s->transfer_error;
        if (callback != 0)
            callback(context);
        break;
    }
    return 1;
}
