/* @unit 0c2e24a0-0c2e2500 @fill 00 @poolalign 32 */
/* This SDK object aligns its final literal pool to 32 bytes; the following gap is zero-filled. */
int kmiWriteRegister(int, int);

int kamui_set_color_clamp_max(int a4)
{
    kmiWriteRegister(0xBC, a4);
    return 0x0;
}

int kamui_set_color_clamp_min(int a4)
{
    kmiWriteRegister(0xC0, a4);
    return 0x0;
}
