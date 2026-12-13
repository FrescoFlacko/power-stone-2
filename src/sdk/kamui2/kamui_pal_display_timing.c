/* @unit 0c2c9140-0c2c93d8 @fill 00 -extra=a=800 */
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
#define DOUBLED() (((km_display_mode.value & one) == 1) ? 0 : ((km_display_mode.value & 0x2c) ? 1 : 0))
int kamui_set_pal_display_timing(unsigned long mode)
{
    VideoCfg cfg;
    unsigned long zero;
    register unsigned long one;
    km_display_mode.value = mode;
    kmyiSetScreenSize(mode);
    cfg.f02 = 851;
    one = 1;
    if (((km_display_mode.value & one) == 1) ? 0 : ((km_display_mode.value & 0x2c) ? one : 0)) cfg.f05 = 536; else cfg.f05 = 268;
    cfg.f00 = 140;
    cfg.f01 = 820;
    if (((km_display_mode.value & one) == 1) ? 0 : ((km_display_mode.value & 0x2c) ? one : 0)) { cfg.f03 = 36; cfg.f04 = 532; }
    else { cfg.f03 = 18; cfg.f04 = 266; }
    cfg.f06 = 87;
    {
        register KMDWORD last;
        last = 21;
        if (km_display_mode.value & 32)
            cfg.f30 = (cfg.f29 = 260, last);
        else
            cfg.f30 = (cfg.f29 = 258, last);
    }
    if (((km_display_mode.value & one) == 1) ? 0 : ((km_display_mode.value & 0x2c) ? one : 0)) cfg.f07 = 12; else cfg.f07 = 6;
    if (((km_display_mode.value & one) == 1) ? 0 : ((km_display_mode.value & 0x2c) ? one : 0)) cfg.f08 = 364; else cfg.f08 = 793;
    if (((km_display_mode.value & one) == 1) ? 0 : ((km_display_mode.value & 0x2c) ? one : 0)) cfg.f09 = 31; else cfg.f09 = 15;
    zero = 0;
    cfg.f10 = one;
    cfg.f11 = zero;
    if (((km_display_mode.value & one) == 1) ? zero : ((km_display_mode.value & 0x2c) ? one : zero)) cfg.f12 = one; else cfg.f12 = zero;
    cfg.f13 = zero;
    cfg.f14 = zero;
    cfg.f15 = zero;
    cfg.f16 = zero;
    cfg.f17 = zero;
    cfg.f28 = 22;
    if (km_display_mode.value & 16) cfg.f27 = zero; else cfg.f27 = one;
    cfg.f18 = one;
    cfg.f19 = zero;
    cfg.f20 = zero;
    cfg.f21 = zero;
    cfg.f22 = zero;
    cfg.f23 = zero;
    cfg.f26 = zero;
    cfg.f62 = 160;
    cfg.f25 = 480;
    cfg.f24 = zero;
    {
        KMDWORD wide = 23;
        if (((km_display_mode.value & one) == 1) ? zero : ((km_display_mode.value & 0x2c) ? one : zero)) cfg.f60 = wide; else cfg.f60 = 22;
        cfg.f61 = wide;
    }
    km_display_vblank_height.value = 240;
    km_display_vblank_end.value = (int)cfg.f03 / 2 + km_display_vblank_height.value;
    km_display_vblank_start.value = cfg.f03;
    km_display_timing_callback(&cfg);
    return 0;
}
