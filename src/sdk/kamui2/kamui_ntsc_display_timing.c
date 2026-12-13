/* @unit 0c2c9520-0c2c9758 @fill 00 -extra=a=800 */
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
#define DOUBLED() ((scan == 1) ? 0 : ((mode & 0x2c) ? 1 : 0))
int kamui_set_ntsc_display_timing(unsigned long mode)
{
    VideoCfg cfg;
    unsigned long one;
    unsigned long scan;
    int zero;
    km_display_mode.value = mode;
    kmyiSetScreenSize(mode);
    cfg.f02 = 857;
    one = 1; scan = mode; scan = scan & one;
    if ((scan == 1) ? 0 : ((mode & 0x2c) ? one : 0)) cfg.f05 = 524; else cfg.f05 = 262;
    cfg.f00 = 126;
    cfg.f01 = 837;
    if (DOUBLED()) { cfg.f03 = 36; cfg.f04 = 516; }
    else { cfg.f03 = 18; cfg.f04 = 258; }
    cfg.f06 = 63;
    if (mode & 32) cfg.f29 = 260; else cfg.f29 = 258;
    cfg.f30 = 21;
    if (DOUBLED()) cfg.f07 = 6; else cfg.f07 = 3;
    if (DOUBLED()) cfg.f08 = 364; else cfg.f08 = 793;
    if (DOUBLED()) cfg.f09 = 31; else cfg.f09 = 15;
    zero = 0;
    cfg.f10 = one;
    cfg.f11 = zero;
    if ((scan == 1) ? zero : ((mode & 0x2c) ? one : zero)) cfg.f12 = one; else cfg.f12 = zero;
    cfg.f13 = zero;
    cfg.f14 = zero;
    cfg.f15 = zero;
    cfg.f16 = zero;
    cfg.f17 = zero;
    cfg.f28 = 22;
    if (mode & 16) cfg.f27 = zero; else cfg.f27 = one;
    cfg.f18 = one;
    cfg.f19 = zero;
    cfg.f20 = zero;
    cfg.f21 = zero;
    cfg.f22 = zero;
    cfg.f23 = zero;
    cfg.f26 = zero;
    cfg.f62 = 164;
    cfg.f25 = 480;
    cfg.f24 = zero;
    if ((scan == 1) ? zero : ((mode & 0x2c) ? one : zero)) cfg.f60 = 18; else cfg.f60 = 17;
    cfg.f61 = 18;
    km_display_vblank_height.value = 240;
    km_display_vblank_end.value = (int)cfg.f03 / 2 + km_display_vblank_height.value;
    km_display_vblank_start.value = cfg.f03;
    km_display_timing_callback(&cfg);
    return 0;
}
