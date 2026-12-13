/* @unit 0c2d9464-0c2d9530 @fill 00 */
/* Adapted from the Dreamcast SDK sdk/shinobi/sy_g2_dma_reset.c excerpt in the SA2 decomp. */
typedef int SYE_G2_ERR;
typedef unsigned int Uint32;
#define FALSE 0
#define NULL 0
#define SYE_G2_ERR_NOTHING 0
struct sy_g2_dma_regs {
    Uint32 g2_adr, root_bus_adr, sz, dir, mode, enable, start, suspend;
};
struct sy_g2_regs { struct sy_g2_dma_regs dma[4]; };
struct sy_g2_dma {
    int type;
    Uint32 g2_adr, root_bus_adr, sz, dir, mode;
    int unk_18;
    void (*callback)(void *);
    void *callback_1st_arg;
    int end_chain, open, running, transfer_ended;
};
struct sy_g2_work {
    volatile struct sy_g2_regs *regs;
    struct sy_g2_dma dma[4];
};
extern struct sy_g2_work *g2_work;
SYE_G2_ERR syG2DmaReset(struct sy_g2_dma *dma)
{
    /* @hack spelling: regs, set to the address of the registers' first
     * member, where g2_work->regs->dma[dma->type].enable stored in place
     * would do */
    volatile struct sy_g2_dma_regs *regs;

    /* This SDK revision leaves the interrupt mask unchanged. */

    /* @hack spelling: the record looked up again for each of its twelve
     * stores, where a pointer to it would do */
    g2_work->dma[dma->type].type = dma->type;
    g2_work->dma[dma->type].open = FALSE;
    g2_work->dma[dma->type].running = FALSE;
    g2_work->dma[dma->type].transfer_ended = FALSE;
    g2_work->dma[dma->type].g2_adr = 0;
    g2_work->dma[dma->type].root_bus_adr = 0;
    g2_work->dma[dma->type].sz = 0;
    g2_work->dma[dma->type].dir = 0;
    g2_work->dma[dma->type].mode = 0;
    g2_work->dma[dma->type].unk_18 = 3;
    g2_work->dma[dma->type].callback = NULL;
    g2_work->dma[dma->type].callback_1st_arg = NULL;
    regs = (volatile struct sy_g2_dma_regs *)&g2_work->regs->dma[dma->type]
               .g2_adr;
    regs->enable = 0;
    return SYE_G2_ERR_NOTHING;
}
