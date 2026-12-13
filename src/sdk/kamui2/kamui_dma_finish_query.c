/* @unit 0c2c9cc0-0c2c9e28 @fill 00 @poolalign 32 -extra=a=800 -speed */
/* Kamui internal video and DMA routines. SDK scalar types: kmbase.h. */
typedef unsigned long KMDWORD;
typedef int KMINT32;
/* Internal kmy/kmi declarations are not exposed by the public R9 headers. */
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
typedef struct {
    KMINT32 id;
    KMDWORD flags, type, size, source, destination;
    KMDWORD reserved[3];
    KMDWORD start_time, state, reserved2;
    KMDWORD parameter, parameter2, reserved3, mode;
} DMAQueue;

typedef struct {
    KMDWORD reserved[2];
    KMINT32 busy;
    KMDWORD reserved2[3];
    DMAQueue *normal_active, *special_active;
    DMAQueue *active[3];
    short write0, read0, count0;
    short write1, read1, count1;
    short write2, read2, count2;
    short padding;
    DMAQueue queue0[32], queue1[32], queue2[32];
} DMAState;
extern DMAState kamui_values;
#define DMA_STATE (&kamui_values)

/* Search the three DMA rings while interrupts are masked. */
int kmyQueryFinishDMA(int id)
{
    DMAState *s;
    unsigned int i, count;
    int index, mask;
    if (id < 0) return 0x101;
    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    s = DMA_STATE;
    i = 0;
    index = s->read0;
    count = s->count0;
    for (; i < count;) {
        if (s->queue0[index++].id == id) {
            _builtin_set_imask(mask);
            return 0x100;
        }
        i = (index &= 31, i + 1);
    }
    index = s->read1;
    count = s->count1;
    for (i = 0; i < count; ++i, index &= 31) {
        if (s->queue1[index++].id == id) {
            _builtin_set_imask(mask);
            return 0x100;
        }
    }
    index = s->read2;
    count = s->count2;
    for (i = 0; i < count;) {
        if (s->queue2[index++].id == id) {
            _builtin_set_imask(mask);
            return 0x100;
        }
        i = (index &= 31, i + 1);
    }
    _builtin_set_imask(mask);
    return 0x101;
}
