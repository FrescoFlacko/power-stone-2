/* @unit 0c2e1c80-0c2e1ce0 @fill 00 @poolalign 32 */
extern int kmiWriteRegister(int, int);

/* The reset pulse is followed by a zero write whose result is returned. */
int kmyResetTA(void)
{
    kmiWriteRegister(8, 1);
    return kmiWriteRegister(8, 0);
}

int kmyResetRenderer(void)
{
    kmiWriteRegister(8, 2);
    return kmiWriteRegister(8, 0);
}

int kamui_reset_fatal_error(void)
{
    kmiWriteRegister(8, 7);
    return kmiWriteRegister(8, 0);
}
