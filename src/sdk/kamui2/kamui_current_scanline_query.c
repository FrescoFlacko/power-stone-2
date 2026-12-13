/* @unit 0c2b6160-0c2b6280 @fill 00 -extra=a=800 -speed */
typedef unsigned int U32;
typedef volatile U32 DisplayRegister;
extern volatile union { U32 value; struct { U32 bits; } first; } km_display_mode;
#define MODE km_display_mode.value
extern DisplayRegister km_display_total;
extern volatile struct { int value; } km_display_height;
extern volatile struct { U32 value; } km_display_border, km_display_offset;
extern U32 kamui_read_register(U32);

void kmGetCurrentScanline(int *out)
{
    register U32 status = kamui_read_register(268);
    int line = status & 1023;
    int origin = km_display_border.value + km_display_offset.value;
    int height = km_display_height.value;
    int total;
    unsigned int single = 1;
    float half = 0.5f;
    float scale;
    if (((((km_display_mode.first.bits & single) != 1 && (MODE & 44)) != 0) && single)) {
        origin += origin;
        if (MODE & 32)
            scale = 1.0f;
        else
            scale = half;
    } else {
        scale = 1.0f;
        if (((!MODE & 32) && ((MODE & single) == 1)) != 0 && single)
            scale = half;
    }
    total = km_display_total >> 16;
    if ((MODE & single) != 1 && (MODE & 44) && single)
        if (status & 0x40000) ++line;
    line -= origin;
    line = (int)((float)line * scale);
    if (line <= height)
        *out = line;
    else
        *out = line - total;
}
