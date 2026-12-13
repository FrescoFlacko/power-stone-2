/* @unit 0c2f00c4-0c2f00e4 @fill 00 */
typedef unsigned int Uint32;
typedef int Sint32;
typedef Sint32 Bool;
typedef enum SYE_G2_ERR {
    SYE_G2_ERR_NOTHING = 0x00000000,
    SYE_G2_ERR_DMA_ALREADY_OPEN = 0x00090101,
    SYE_G2_ERR_DMA_NOT_OPEN = 0x00090102,
    SYE_G2_ERR_DMA_BUSY = 0x00090180,
    SYE_G2_ERR_UNKNOW = 0x7fffffff
} SYE_G2_ERR;
typedef struct SYS_G2_DMA_HANDLE *SYG2DMA;
typedef enum SYE_G2_DMA_TYPE {
    SYE_G2_DMA_TYPE_AICA,
    SYE_G2_DMA_TYPE_EXT0,
    SYE_G2_DMA_TYPE_EXT1,
    SYE_G2_DMA_TYPE_DEV
} SYE_G2_DMA_TYPE;
struct sy_g2_dma_regs {
    Uint32 g2_adr;
    Uint32 root_bus_adr;
    Uint32 sz;
    Uint32 dir;
    Uint32 mode;
    Uint32 enable;
    Uint32 start;
    Uint32 suspend;
};
typedef void (*SYE_G2_CALLBACK_FUNC)(void *arg);
typedef Uint32 SYCHAIN;
struct sy_g2_regs {
    struct sy_g2_dma_regs dma[4];
};
struct sy_g2_dma {
    SYE_G2_DMA_TYPE type;
    Uint32 g2_adr;
    Uint32 root_bus_adr;
    Uint32 sz;
    Uint32 dir;
    Uint32 mode;
    Sint32 unk_18;
    SYE_G2_CALLBACK_FUNC callback;
    void *callback_1st_arg;
    SYCHAIN end_chain;
    Bool open;
    Bool running;
    Bool transfer_ended;
};
struct sy_g2_work {
    volatile struct sy_g2_regs *regs;
    struct sy_g2_dma dma[4];
    Bool mask_interrupts;
    Uint32 unk_d8;
    Uint32 transfers_started[4];
    Uint32 transfers_ended[4];
    Uint32 unk_fc[4];
    Uint32 fifo_waits;
    Uint32 aica_fifo_waits;
};
extern struct sy_g2_work *g2_work;
SYE_G2_ERR shinobi_sy_g2_dma_resume_2(struct SYS_G2_DMA_HANDLE * handle);

SYE_G2_ERR shinobi_sy_g2_dma_resume_2(struct SYS_G2_DMA_HANDLE * handle)
{
    struct sy_g2_dma *dma = (struct sy_g2_dma *)handle;
    volatile struct sy_g2_dma_regs *regs;
    regs = (volatile struct sy_g2_dma_regs *)&g2_work->regs->dma[dma->type]
               .g2_adr;
    regs->suspend = 0;
    return SYE_G2_ERR_NOTHING;
}
