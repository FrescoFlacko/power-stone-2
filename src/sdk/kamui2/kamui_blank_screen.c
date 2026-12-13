/* @unit 0c2c6fc0-0c2c7040 @fill 00 @poolalign 32 */
extern volatile unsigned int km_blank_display;
extern volatile unsigned int km_blank_control;
extern int kmiWriteRegister(int, unsigned int);

/* manual: Disable display while changing blanking, then restore its shadow value. */
int kmyBlankScreen(int blank)
{
    unsigned int control;
    if (blank == 1) {
        kmiWriteRegister(0x44, km_blank_display & ~1U);
        control = km_blank_control | 8;
    } else {
        kmiWriteRegister(0x44, km_blank_display & ~1U);
        control = km_blank_control;
    }
    kmiWriteRegister(0xe8, control);
    kmiWriteRegister(0x44, km_blank_display);
    return 0;
}
