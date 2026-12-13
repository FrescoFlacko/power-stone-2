/* @unit 0c2b5d00-0c2b5dd8 @fill 00 @poolalign 32 -speed */
typedef struct {
    unsigned int dwPaletteData[1024];
} KMPALETTEDATA;

extern volatile unsigned int kmi_palette_control;
extern volatile unsigned int kmi_palette_dirty_low;
extern volatile unsigned int kmi_palette_dirty_high;
extern unsigned int kmi_palette_staging[];
extern void kamui_mem_copy(void *, const void *, int);

int kmSetPaletteBankData(int entry, int count, const KMPALETTEDATA *colors)
{
    int start, end, first, diff, n, i;
    kmi_palette_control &= ~4U;
    start = entry & 0x3ff;
    if ((end = count + start) > 1024)
        count = 1024 - start;
    kamui_mem_copy(&kmi_palette_staging[start], &colors->dwPaletteData[start], count * 4);
    first = start >> 4;
    diff = ((count + start - 1) >> 4) - first;
    n = diff + 1;
    for (i = 0; i < n; i++) {
        if (first + i >= 32)
            kmi_palette_dirty_high |= 1 << (first + i - 32);
        else
            kmi_palette_dirty_low |= 1 << (first + i);
    }
    kmi_palette_control |= 4;
    return 0;
}
