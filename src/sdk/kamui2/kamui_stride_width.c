/* @unit 0c2e2040-0c2e2080 @fill 00 @poolalign 32 */
extern int kmiWriteRegister(int,int);
int kmySetStrideWidth(int a4)
{
    int value = (a4 & 0x3e0) >> 5;
    kmiWriteRegister(0xE4, value);
    return 0x0;
}
