/* @unit 0c2c93e0-0c2c9514 @fill 00 @poolalign 32 */
typedef unsigned long KMDWORD;
extern void kmyiSetScreenSize(KMDWORD mode);
typedef volatile struct { KMDWORD value; } DisplayWord;
extern DisplayWord km_display_mode;
extern DisplayWord km_display_vblank_end;
extern DisplayWord km_display_vblank_start;
extern DisplayWord km_display_vblank_height;
extern void (*km_display_timing_callback)(void *);
typedef struct {
    KMDWORD f00, f01, f02, f03, f04, f05, f06, f07, f08, f09;
    KMDWORD f10, f11, f12, f13, f14, f15, f16, f17, f18, f19;
    KMDWORD f20, f21, f22, f23, f24, f25, f26, f27, f28, f29;
    KMDWORD f30;
    KMDWORD pad[29];
    KMDWORD f60, f61, f62;
} VideoCfg;

int kamui_set_pal_vga_timing(unsigned long mode)
{
    VideoCfg cfg;
    register unsigned long zero;
    register unsigned long wide;
    unsigned long rows;
    unsigned long one;
    unsigned long edge;
    km_display_mode.value = mode;
    zero = (kmyiSetScreenSize(mode), 0);
    cfg.f02 = 851;
    cfg.f05 = 529;
    cfg.f00 = 136;
    cfg.f01 = 835;
    cfg.f03 = (rows = 36);
    cfg.f04 = (wide = 520);
    cfg.f06 = 81;
    cfg.f07 = 3;
    cfg.f08 = 793;
    cfg.f09 = 15;
    cfg.f29 = wide;
    cfg.f30 = 21;
    cfg.f13 = zero;
    cfg.f14 = zero;
    cfg.f15 = zero;
    cfg.f16 = zero;
    cfg.f17 = zero;
    cfg.f28 = 22;
    one = 1;
    if (mode & 16)
        cfg.f27 = zero;
    else
        cfg.f27 = one;
    cfg.f10 = zero;
    cfg.f11 = zero;
    cfg.f12 = zero;
    cfg.f18 = one;
    cfg.f19 = zero;
    cfg.f20 = zero;
    cfg.f21 = zero;
    cfg.f22 = zero;
    cfg.f23 = zero;
    cfg.f26 = zero;
    cfg.f24 = zero;
    {
        unsigned long lines = 480;
        cfg.f25 = lines;
        cfg.f62 = edge = 144;
        cfg.f60 = (unsigned long)(short)35;
        cfg.f61 = (unsigned long)(short)35;
        cfg.f62 = (unsigned short)edge + 21;
        cfg.f60 = rows;
        cfg.f61 = rows;
        if (0U) cfg.f61 = 35;
        km_display_vblank_height.value = lines;
        km_display_vblank_end.value = (cfg.f03 + km_display_vblank_height.value);
        km_display_vblank_start.value = (unsigned long)cfg.f03;
    }
    km_display_timing_callback(&cfg);
    return zero;
}
