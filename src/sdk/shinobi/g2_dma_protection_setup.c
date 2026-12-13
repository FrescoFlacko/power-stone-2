/* @unit 0c2d9574-0c2d95ac @fill 00 */
typedef unsigned int U32;
extern U32 g2_dma_protect_mirror;

int syG2DmaSetProtect(unsigned int start, unsigned int end)
{
    U32 upper = (start & 0x07f00000) >> 20;
    U32 lower = (end & 0x07f00000) >> 20;
    /* SHC shares the packed value when both stores spell out the expression. */
    *(volatile U32 *)0xa05f78bc = ((upper << 8) | lower) | 0x46590000;
    g2_dma_protect_mirror = ((upper << 8) | lower) | 0x46590000;
    return 0;
}
