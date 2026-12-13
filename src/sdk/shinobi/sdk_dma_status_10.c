/* @unit 0c2f0104-0c2f0118 @fill 00 */

int shinobi_g2_fifo_is_empty(int a4)
{
    *(unsigned int *)((a4 + 0x0)) = (((((*(int *)0xA05F688C) & 16) == 0)) ? 1 : 0);
    return 0x0;
}
