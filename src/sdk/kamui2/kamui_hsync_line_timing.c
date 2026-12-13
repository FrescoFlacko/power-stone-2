/* @unit 0c2b5f80-0c2b6158 @fill 00 -extra=a=800 -speed */

typedef unsigned int U32;
int kamui_read_register(int);
typedef struct { U32 value; } DisplayWord;
extern volatile DisplayWord km_display_total, km_display_hsync_settings, km_display_mode, km_display_offset, km_display_border;
#define MODE km_display_mode.value
extern int kmiWriteRegister(U32, U32);

int kmyIsDisplayOddField(void)
{
    return (kamui_read_register(268) & 1024U) >> 10;
}

int kmySetHSyncInterruptLine(int line)
{
    int offset = km_display_border.value + km_display_offset.value;
    unsigned int scale_mode = 1;
    int limit;
    int value, wrapped;

    if ((MODE & scale_mode) != 1 && (MODE & 44) && scale_mode)
        limit = (km_display_total.value >> 16) >> 1;
    else
        limit = km_display_total.value >> 16;
    wrapped = line + offset;
    if ((MODE & scale_mode) == 1 && scale_mode) {
        value = wrapped;
    } else {
        if ((unsigned short)(MODE & 32))
            value = line / 2 + offset;
        else
            value = wrapped;
    }
    if (value < 0)
        value += limit;
    if (value > limit)
        value = limit;
    if (value < 0)
        value = 0;
    line = value & 1023;
    offset = (km_display_hsync_settings.value & 0x03ff0000) | line;
    km_display_hsync_settings.value = offset;
    kmiWriteRegister(200, offset);
    return 0;
}

int kmSetHSyncLine(int line)
{
    int offset = km_display_border.value + km_display_offset.value;
    unsigned int scale_mode = 1;
    int limit;
    int value, wrapped;

    if ((MODE & scale_mode) != 1 && (MODE & 44) && scale_mode)
        limit = (km_display_total.value >> 16) >> 1;
    else
        limit = km_display_total.value >> 16;
    wrapped = line + offset;
    if ((MODE & scale_mode) == 1 && scale_mode) {
        value = wrapped;
    } else {
        if ((unsigned short)(MODE & 32))
            value = line / 2 + offset;
        else
            value = wrapped;
    }
    if (value < 0)
        value += limit;
    if (value > limit)
        value = limit;
    if (value < 0)
        value = 0;
    line = value & 1023;
    offset = (km_display_hsync_settings.value & 0x03ff0000) | line;
    km_display_hsync_settings.value = offset;
    kmiWriteRegister(200, offset);
    return 0;
}
