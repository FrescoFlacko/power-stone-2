/* @unit 0c2b5ea0-0c2b5f0c @fill 00 @poolalign 32 */
extern volatile unsigned int kmi_palette_control;
extern struct { unsigned int colors[1024]; } kmi_palette_staging;
extern void kamui_mem_copy(void *destination, const void *source, int size);

int kmSetPaletteEntry4bppMode(int palette, int first, const unsigned char *colors)
{
    int i;
    int limit;
    void (*transfer)(void *, const void *, int);
    const unsigned char *cursor;
    kmi_palette_control &= ~4U;
    transfer = kamui_mem_copy;
    i = 0;
    limit = 32;
    cursor = colors;
    do {
        transfer(&kmi_palette_staging, cursor, 64);
        cursor += 64;
        i++;
    } while (i < limit);
    kmi_palette_control |= 4;
    return 0;
}
