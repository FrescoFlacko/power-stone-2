/* @unit 0c2ca140-0c2ca568 @fill 00 @poolalign 32 -extra=a=800 -speed */
typedef unsigned long KMDWORD;
typedef int KMINT32;
typedef volatile KMDWORD MMIO;
#define REG(a) (*(MMIO *)(a))

typedef struct {
    KMINT32 id;
    KMDWORD flags, type;
    KMDWORD size;
    KMDWORD source;
    KMDWORD destination;
    KMDWORD reserved[3];
    KMDWORD start_time, state, reserved2;
    KMDWORD parameter, parameter2, reserved3, mode;
} DMAQueue;

extern int kmySetupTA(void *);
extern int kmyContinueTA(void *);
extern int kmiWriteRegister(KMDWORD, KMDWORD);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);

#define CH2_DMA(q) \
    (void)REG(0xffa0002c); \
    REG(0xffa0002c) = 0; \
    REG(0xffa00020) = (q)->source; \
    REG(0xffa00028) = (q)->size >> 5; \
    REG(0xffa0002c) = 0x12c1; \
    REG(0xffa00040) = 0x8201; \
    REG(0xa05f6800) = (q)->destination; \
    REG(0xa05f6804) = (q)->size; \
    REG(0xa05f6808) = 1

#define PVR_DMA(q, p) \
    REG(0xa05f7c80) = 0x6702007f; \
    REG(0xa05f7c00) = (q)->destination; \
    REG(0xa05f7c04) = (q)->source; \
    REG(0xa05f7c08) = (q)->size; \
    REG(0xa05f7c0c) = (p); \
    REG(0xa05f7c10) = 0; \
    REG(0xa05f7c14) = 1; \
    REG(0xa05f7c18) = 1

void kmiLaunchQ(DMAQueue *q) {
    switch (q->type) {
    default:
        break;
    case 0:
        CH2_DMA(q);
        break;
    case 4:
        if (q->flags & 8) {
            CH2_DMA(q);
        } else {
            PVR_DMA(q, q->mode);
        }
        break;
    case 1:
        kmySetupTA((void *)q->parameter);
        CH2_DMA(q);
        break;
    case 2:
        kmyContinueTA((void *)q->parameter);
        CH2_DMA(q);
        break;
    case 3:
        kmiWriteRegister(8, 1);
        kmiWriteRegister(8, 0);
        kmiWriteRegister(0x14c, q->parameter2);
        kmiWriteRegister(0x148, q->parameter);
        CH2_DMA(q);
        break;
    case 5:
    case 7:
    case 6:
        PVR_DMA(q, q->parameter);
        break;
    }
    q->start_time = REG(0xffd8000c);
    q->state = 3;
}

typedef struct {
    KMDWORD reserved[2];
    KMINT32 depth;
    KMDWORD mask, reserved2[2];
    DMAQueue *normal, *special;
    DMAQueue *active[3];
    short write0, read0, count0;
    short write1, read1, count1;
    short write2, read2, count2;
    short padding;
    DMAQueue queue0[32], queue1[32], queue2[32];
} DMAState;

extern DMAState kamui_values;

int kmiStartupDMA(void)
{
    DMAState *s = &kamui_values;
    DMAQueue *q;
    register DMAQueue *normal, *special;
    if (s->depth) return 0x102;
    special = s->special;
    if (normal = s->normal, s->count0 > 0 && s->active[0] == 0) {
        q = &s->queue0[s->read0];
        if (q->flags & 8) {
            if (special) q = 0;
            else s->special = q;
        } else {
            if (normal) q = 0;
            else s->normal = q;
        }
        if (q) { s->active[0] = q; kmiLaunchQ(q); }
    } else if (s->count1 > 0 && s->active[1] == 0) {
        q = &s->queue1[s->read1];
        if (q->flags & 8) {
            if (special) q = 0;
            else s->special = q;
        } else {
            if (normal) q = 0;
            else s->normal = q;
        }
        if (q) { s->active[1] = q; kmiLaunchQ(q); }
    }
    if (s->count2 > 0 && s->active[2] == 0) {
        q = &s->queue2[s->read2];
        if (q->flags & 8) {
            if (s->special) q = 0;
            else s->special = q;
        } else {
            if (s->normal) q = 0;
            else s->normal = q;
        }
        if (q) { s->active[2] = q; kmiLaunchQ(q); }
    }
    return 0;
}

int kmyRequestDMA(DMAQueue *q)
{
    DMAState *s = &kamui_values;
    int id = q->id;
    q->state = 2;
    s->depth--;
    kmiStartupDMA();
    if (s->depth == 0)
        _builtin_set_imask(s->mask);
    return id;
}
