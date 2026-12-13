/* @unit 0c2d95ac-0c2d95f0 @fill 00 */
typedef unsigned int U32;
typedef struct { U32 words[13]; } G2Channel;
typedef struct { U32 reserved; G2Channel channel[4]; } G2Work;
extern G2Work *g2_work;
extern int shinobi_g2_dma_set_suspend(G2Channel *);

/* G2 bus: suspend every G2 DMA channel and set the global suspend flag. */
int syG2DmaSuspendAll(void)
{
    unsigned int offset;
    G2Channel *ch;
    for (offset = 0; offset < 0xd0; offset += 0x34) {
        ch = (G2Channel *)((char *)g2_work->channel + offset);
        shinobi_g2_dma_set_suspend(ch);
    }
    *(U32 *)0x0c8d3b84 = 1;
    return 0;
}
