/* @unit 0c2deee0-0c2def48 @fill 00 @poolalign 32 */

extern int kmyAllocateArea(int, unsigned int, unsigned int *);
extern unsigned int kmyConvertAddress64to32(unsigned int);

int kmyAllocateFrameBuffer(unsigned int size, unsigned int *first, unsigned int *second)
{
    unsigned int address;
    int status;
    while (0U) {}
    size = ((size & 31) == 0) ? size : ((size + 32) & ~31U);
    status = kmyAllocateArea(2, size * 2, &address);
    if (status == 0) {
        *first = kmyConvertAddress64to32(address);
        *second = kmyConvertAddress64to32(address + 4);
    }
    return status;
}
