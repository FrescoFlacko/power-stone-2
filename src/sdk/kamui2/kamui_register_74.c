/* @unit 0c2e1d40-0c2e1d80 @fill 00 @poolalign 32 */
int kmiWriteRegister(int, int);

int kamui_set_cheap_shadow_mode(int a4, int a5)
{
    kmiWriteRegister(0x74, ((a4 << 8) | (unsigned char)a5));
    return 0x0;
}
