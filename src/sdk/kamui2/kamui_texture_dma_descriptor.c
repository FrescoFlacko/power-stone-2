/* @unit 0c2ca7e0-0c2ca808 @fill 0009 */
void kmySetTextureDMA(unsigned int *dma, unsigned int destination, unsigned int source, unsigned int size)
{
    unsigned int *desc;
    unsigned int mark;

    desc = dma;
    mark = 0x00008000;
    *(desc + 4) = source;
    destination |= 0x11000000;
    *(desc + 5) = destination;
    dma = 0;
    *(desc + 3) = size;
    *(desc + 2) = (unsigned int)dma;
    *(desc + 1) = 8;
    *(unsigned short *)((unsigned char *)desc + 28) = mark;
    *(unsigned short *)((unsigned char *)desc + 30) = (unsigned int)dma;
}
