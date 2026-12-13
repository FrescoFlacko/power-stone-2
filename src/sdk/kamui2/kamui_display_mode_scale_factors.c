/* @unit 0c2c86a0-0c2c86de @fill 00 */
/* Select the display scale factors for a mode word: the scan flag and mode bits 4 and 5. */
int kamui_get_display_mode_scale_factors(unsigned int mode, unsigned int *horizontal, unsigned int *vertical, unsigned int flag)
{
    unsigned int h, v;
    if (flag) {
        if (mode & 0x10) {
            h = 40;
            v = 15;
            goto done;
        }
        h = 20;
        v = 15;
        goto done;
    }
    if (mode & 0x10) h = 20;
    else h = 10;
    if (mode & 0x20) v = 15;
    else v = 8;
done:
    if (horizontal) *horizontal = h;
    if (vertical) *vertical = v;
    return 0;
}
