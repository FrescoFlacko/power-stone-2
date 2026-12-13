/* @unit 0c2c9b60-0c2c9c70 @fill 00 @shc 5.1r13 -extra=a=800 */
typedef unsigned long KMDWORD;
extern void kmyiSetScreenSize(KMDWORD mode);
typedef struct { KMDWORD value; } DisplayWord;
extern volatile DisplayWord km_display_mode;
extern volatile DisplayWord km_display_vblank_end;
extern volatile DisplayWord km_display_vblank_start;
extern volatile DisplayWord km_display_vblank_height;
extern void (*km_display_timing_callback)(void *);
typedef struct {
    KMDWORD f00, f01, f02, f03, f04, f05, f06, f07, f08, f09;
    KMDWORD f10, f11, f12, f13, f14, f15, f16, f17, f18, f19;
    KMDWORD f20, f21, f22, f23, f24, f25, f26, f27, f28, f29;
    KMDWORD f30;
    KMDWORD pad[29];
    KMDWORD f60, f61, f62;
} VideoCfg;
unsigned long kamui_set_vga_display_timing(unsigned long mode)
{
    VideoCfg cfg;
    km_display_mode.value = mode;
    kmyiSetScreenSize(mode);
    cfg.f02 = 857; cfg.f05 = 524; cfg.f00 = 126; cfg.f01 = 837; cfg.f03 = 40;
    cfg.f04 = 520; cfg.f06 = 63; cfg.f07 = 3; cfg.f08 = 793; cfg.f09 = 15;
    cfg.f29 = 520; cfg.f30 = 21;
    cfg.f13 = 0; cfg.f14 = 0; cfg.f15 = 0; cfg.f16 = 0; cfg.f17 = 0;
    cfg.f28 = 22;
    if (mode & 16) cfg.f27 = 0; else cfg.f27 = 1;
    cfg.f10 = 0; cfg.f11 = 0; cfg.f12 = 0; cfg.f18 = 1;
    cfg.f19 = 0; cfg.f20 = 0; cfg.f21 = 0; cfg.f22 = 0; cfg.f23 = 0;
    cfg.f26 = 0; cfg.f24 = 0; cfg.f25 = 480;
    cfg.f62 = 168; cfg.f60 = 40; cfg.f61 = 40;
    km_display_vblank_height.value = 480;
    km_display_vblank_end.value = cfg.f03 + km_display_vblank_height.value;
    km_display_vblank_start.value = cfg.f03;
    km_display_timing_callback(&cfg);
    return 0;
}
