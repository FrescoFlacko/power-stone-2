/* @unit 0c2bbc84-0c2bbe28 @fill 00 */
/* G2 CPU writes use the same data widths and address modes as G2 CPU reads. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef signed long Sint32;
typedef enum { SYE_G2_ERR_NOTHING = 0 } SYE_G2_ERR;
typedef enum {
    SYE_G2_DATA_WIDTH_8BIT = 1, SYE_G2_DATA_WIDTH_16BIT = 2,
    SYE_G2_DATA_WIDTH_32BIT = 4
} SYE_G2_DATA_WIDTH;
typedef enum {
    SYE_G2_ADR_MODE_FIX, SYE_G2_ADR_MODE_ADD, SYE_G2_ADR_MODE_SUB
} SYE_G2_ADR_MODE;

extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
extern SYE_G2_ERR syG2DmaSuspendAll(void);
extern SYE_G2_ERR syG2DmaResumeAll(void);
extern SYE_G2_ERR shinobi_g2_fifo_wait_empty(void);
extern int syG2AicaFifoWaitEmpty(void);
typedef struct { Uint32 words[13]; } G2Channel;
typedef struct { Uint32 registers; G2Channel channel[4]; Sint32 enabled; } G2Work;
extern G2Work *g2_work;

/* CPU writes to the G2 bus with DMA suspended and periodic FIFO waits. */
int g2_write_cpu_transfer(const void *source, void *destination, int data_width,
                 long data_num, int src_mode, int dst_mode)
{
    int mask;
    Sint32 src_step, dst_step, i;
    if (g2_work->enabled == 1) {
        mask = _builtin_get_imask();
        _builtin_set_imask(15);
    }
    switch (src_mode) {
    case SYE_G2_ADR_MODE_FIX: src_step = 0; break;
    case SYE_G2_ADR_MODE_ADD: src_step = 1; break;
    case SYE_G2_ADR_MODE_SUB: src_step = -1; break;
    }
    switch (dst_mode) {
    case SYE_G2_ADR_MODE_FIX: dst_step = 0; break;
    case SYE_G2_ADR_MODE_ADD: dst_step = 1; break;
    case SYE_G2_ADR_MODE_SUB: dst_step = -1; break;
    }
    syG2DmaSuspendAll();
    shinobi_g2_fifo_wait_empty();
    switch (data_width) {
    case SYE_G2_DATA_WIDTH_8BIT: {
        Uint8 *dst = (Uint8 *)destination;
        Uint8 *src = (Uint8 *)source;
        for (i = 0; i < data_num; ++i) {
            if (!(i & 7)) {
                shinobi_g2_fifo_wait_empty();
                syG2AicaFifoWaitEmpty();
            }
            *dst = *src;
            src += src_step;
            dst += dst_step;
        }
        break;
    }
    case SYE_G2_DATA_WIDTH_16BIT: {
        Uint16 *dst = (Uint16 *)destination;
        Uint16 *src = (Uint16 *)source;
        for (i = 0; i < data_num; ++i) {
            if (!(i & 7)) {
                shinobi_g2_fifo_wait_empty();
                syG2AicaFifoWaitEmpty();
            }
            *dst = *src;
            src += src_step;
            dst += dst_step;
        }
        break;
    }
    case SYE_G2_DATA_WIDTH_32BIT: {
        Uint32 *dst = (Uint32 *)destination;
        Uint32 *src = (Uint32 *)source;
        for (i = 0; i < data_num; ++i) {
            if (!(i & 7)) {
                shinobi_g2_fifo_wait_empty();
                syG2AicaFifoWaitEmpty();
            }
            *dst = *src;
            src += src_step;
            dst += dst_step;
        }
        break;
    }
    }
    syG2DmaResumeAll();
    if (g2_work->enabled == 1) _builtin_set_imask(mask);
    return 0;
}
