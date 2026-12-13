/* @unit 0c2b5de0-0c2b5e98 @fill 00 @poolalign 32 */
extern volatile unsigned int kmi_palette_control;
extern volatile unsigned int kmi_palette_dirty_low;
extern volatile unsigned int kmi_palette_dirty_high;
extern unsigned int kmi_palette_staging[];
extern void kamui_mem_copy(void *, const void *, int);

int kmSetPaletteBank(int bank, int count, const void *colors)
{
    int start, i, offset;
    kmi_palette_control &= ~4U;
    if (count == 256)
        start = bank & 48;
    else
        start = bank & 63;
    offset = start * 16;
    kamui_mem_copy(&kmi_palette_staging[offset], colors, count * 4);
    for (i = 0; i < count / 16; i++) {
        if (start + i >= 32)
            kmi_palette_dirty_high |= 1 << (start + i - 32);
        else
            kmi_palette_dirty_low |= 1 << (start + i);
    }
    kmi_palette_control |= 4;
    return 0;
}
