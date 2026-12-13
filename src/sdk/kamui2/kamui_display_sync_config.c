/* @unit 0c2ca780-0c2ca7d0 @fill 00 @poolalign 32 */
extern volatile unsigned int km_blank_display;
#define DISPLAY_SYNC_ENABLE (*(volatile int *)0x0c8d0684)
#define DISPLAY_SYNC_LINE (*(int *)0x0c8d0688)

int kamui_set_display_sync(int enabled, int line)
{
    register int scaled;
    register unsigned int control;
    unsigned int flags;
    scaled = line;
    scaled /= 32;
    control = 0xffa0ffffU & (unsigned int)(int)km_blank_display;
    flags = ((scaled & 31) << 16) | ((enabled & 1) << 22);
    km_blank_display = control | flags;
    DISPLAY_SYNC_ENABLE = enabled;
    DISPLAY_SYNC_LINE = line;
    return 0;
}
