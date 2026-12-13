/* @unit 0c2e2600-0c2e2794 @fill 00 @poolalign 32 -extra=a=800 */
typedef unsigned int U32;
extern int kmiWriteRegister(int, int);
extern void kamui_mem_copy(void *dest, const volatile void *source, U32 bytes);
typedef volatile struct {
    unsigned char bytes[4096];
} PaletteStaging;
typedef volatile union {
    int word[4];
    struct {
        int flags;
        int dirty[2];
        int mode;
    } fields;
} PaletteControl;
extern PaletteStaging kmi_palette_staging;
extern PaletteControl kmi_palette_control;
extern volatile int kmi_palette_dirty_low;
extern volatile int kmi_palette_dirty_high;

#pragma inline(kamui_palette_write_mode_register, copy_bank)
int kamui_palette_write_mode_register(int mode)
{
    int ret = 0;
    kmiWriteRegister(0x108, mode);
    return ret;
}

static void copy_bank(int entry)
{
    kamui_mem_copy((U32 *)0xa05f9000 + entry, &kmi_palette_staging.bytes[entry * 4], 64);
}

int kmyUpdatePalette(void)
{
    int i;
    int status = 0;
    if (kmi_palette_control.fields.flags & 1) {
        { int m = *(int *)&kmi_palette_control.fields.mode; status = kamui_palette_write_mode_register(m); }
    }
    if (kmi_palette_control.fields.flags & 2) {
        int reg, off, limit;
        off = 0;
        limit = 1024;
        i = 0;
        reg = 0x1000;
        do {
            kmiWriteRegister(reg, *(volatile U32 *)&kmi_palette_staging.bytes[off]);
            reg = reg + 4;
            off += 4;
            i++;
        } while (i < limit);
    } else if (kmi_palette_control.fields.flags & 4) {
        if (kmi_palette_dirty_low) {
            for (i = 0; i < 32; i++) {
                if (kmi_palette_dirty_low & (1 << i)) {
                    copy_bank(i * 16);
                }
            }
        }
        if (kmi_palette_dirty_high) {
            for (i = 0; i < 32; i++) {
                if (kmi_palette_dirty_high & (1 << i)) {
                    copy_bank(i * 16 + 512);
                }
            }
        }
        kmi_palette_dirty_low = 0;
        kmi_palette_dirty_high = 0;
    }
    kmi_palette_control.fields.flags = 0;
    return status;
}
