/* @unit 0c2b5c80-0c2b5cf4 @fill 00 @poolalign 32 */

typedef volatile union {
    unsigned int word[4];
    struct {
        unsigned int flags;
        unsigned int dirty[2];
        unsigned int mode;
    } fields;
} PaletteControl;

extern PaletteControl kmi_palette_control;
#define PALETTE kmi_palette_control
extern void kamui_mem_copy(int destination, const void *source, int size);

int kmSetPaletteMode(int mode)
{
    if (mode & ~3) {
        mode = 0xeeee;
    } else {
        PALETTE.fields.flags &= ~1U;
        PALETTE.fields.mode = mode;
        PALETTE.fields.flags |= 1;
        mode = 0;
    }
    return mode;
}

int kmSetPaletteData(const void *colors)
{
    PALETTE.fields.flags &= ~2U;
    kamui_mem_copy(0x0c8d0d98, colors, 4096);
    PALETTE.word[0] |= 2;
    return 0;
}
