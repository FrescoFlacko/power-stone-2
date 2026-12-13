/* @unit 0c2ca620-0c2ca660 @fill 00 @poolalign 32 */
int kmiWriteRegister(int, int);

int kmySetBorderColor(int a4)
{
    kmiWriteRegister(0x40, (a4 & 0xFFFFFF));
    return 0x0;
}
