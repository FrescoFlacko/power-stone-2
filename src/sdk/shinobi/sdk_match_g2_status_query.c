/* @unit 0c2f00b0-0c2f00c4 @fill 00 */
#define G2_DMA_STATUS (*(volatile unsigned int *)0xa05f688c)

int shinobi_g2_aica_fifo_is_empty(int *result)
{
    *result = (G2_DMA_STATUS & 1) ? 0 : 1;
    return 0;
}
