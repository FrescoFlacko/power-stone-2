/* @unit 0c2e1fa0-0c2e1fe0 @fill 00 @poolalign 32 */
int kmiWriteRegister(int, int);

int kamui_set_punch_through_threshold(int a4)
{
    kmiWriteRegister(0x11C, (unsigned char)a4);
    return 0x0;
}
