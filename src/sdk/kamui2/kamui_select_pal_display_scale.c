/* @unit 0c2c8540-0c2c8688 @data 0c3000b4-0c3000dc @fill 00 -extra=a=800 -speed */
typedef unsigned int U32;
extern int kmyiGetPALExtRatio(int mode);

int kamui_select_pal_display_scale(register unsigned int mode, unsigned int enabled,
                 unsigned int *enabled_out, register unsigned int *scale_out)
{
    U32 normal[5] = {20, 21, 22, 23, 24};
    U32 doubled[5] = {30, 31, 32, 33, 34};
    U32 ratio;
    register U32 extended;
    U32 interlaced;

    *enabled_out = enabled;
    if ((extended = mode & 0x42) == 0x42) {
call_ratio:
        ratio = kmyiGetPALExtRatio(mode);
    }
    interlaced = mode & 1;
    if (enabled) {
        if (extended == 0x42) {
            if ((interlaced != 1) && ((mode & 0x2c) == 0x20))
                *scale_out = doubled[ratio];
            else
                *scale_out = normal[ratio];
        } else if (mode & 0x20) {
            if ((interlaced != 1) && ((mode & 0x2c) == 0x20)) {
                goto enabled_double;
enabled_double:
                *scale_out = 2;
                goto done;
            } else {
                *scale_out = 1;
            }
        } else {
            *scale_out = 4;
        }
        return 0;
    }
    if (interlaced) {
        goto clear_scale;
clear_scale:
        *scale_out = 0;
    } else if (extended == 0x42) {
        if ((interlaced != 1) && ((mode & 0x2c) == 0x20))
            *scale_out = doubled[ratio];
        else
            *scale_out = normal[ratio];
    } else {
        if ((interlaced != 1) && ((mode & 0x2c) == 0x20)) {
            goto plain_double;
plain_double:
            *scale_out = 2;
            return 0;
        }
        *scale_out = 1;
    }
done:
    return 0;
}
