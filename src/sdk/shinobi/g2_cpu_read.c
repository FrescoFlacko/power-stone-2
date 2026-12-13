/* @unit 0c2bb964-0c2bbaac @fill 00 */
/* Katana R9 sg_syg2.h types. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef signed short Sint16;
typedef unsigned long Uint32;
typedef signed long Sint32;
typedef void Void;
typedef Sint16 SY_CHAIN_EVENT;
typedef Uint32 SYCHAIN;
typedef struct SYS_CHAIN_ISR_ {
    Void (*usrIsr)(Void *);
    struct SYS_CHAIN_ISR_ *next;
    Void *arg;
    Uint32 priority;
} SYS_CHAIN_ISR;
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
typedef struct { Uint32 words[13]; } G2Channel;
typedef struct { Uint32 registers; G2Channel channel[4]; Sint32 enabled; } G2Work;
extern G2Work *g2_work;

/* G2 bus: CPU read with G2 DMA suspended (and interrupts masked when enabled), per data width and address mode. */
int syG2Read(void *g2_adr, void *buf_ptr, int data_width,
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
        Uint8 *dst = (Uint8 *)buf_ptr;
        Uint8 *src = (Uint8 *)g2_adr;
        for (i = 0; i < data_num; ++i) {
            *dst = *src;
            src += src_step; dst += dst_step;
        }
        break;
    }
    case SYE_G2_DATA_WIDTH_16BIT: {
        Uint16 *dst = (Uint16 *)buf_ptr;
        Uint16 *src = (Uint16 *)g2_adr;
        for (i = 0; i < data_num; ++i) {
            *dst = *src;
            src += src_step; dst += dst_step;
        }
        break;
    }
    case SYE_G2_DATA_WIDTH_32BIT: {
        Uint32 *dst = (Uint32 *)buf_ptr;
        Uint32 *src = (Uint32 *)g2_adr;
        for (i = 0; i < data_num; ++i) {
            *dst = *src;
            src += src_step; dst += dst_step;
        }
        break;
    }
    }
    syG2DmaResumeAll();
    if (g2_work->enabled == 1) _builtin_set_imask(mask);
    return 0;
}
