/* @unit 0c2c9760-0c2c9b44 @data 0c3000dc-0c300104 @fill 00:0009 @poolalign 32 -extra=a=800 -speed */
typedef unsigned long KMDWORD;
typedef int KMINT32;
extern void kmyiSetScreenSize(KMDWORD mode);
typedef volatile struct { KMDWORD value; } DisplayWord;
extern DisplayWord km_display_mode;
typedef volatile struct { int value; } DisplayInt;
extern DisplayInt km_display_height;
extern DisplayInt km_pal_selection;
extern DisplayWord km_display_vblank_end;
extern DisplayWord km_display_vblank_start;
extern DisplayInt km_display_vblank_height;
/* Kamui keeps its callbacks in the volatile device extension (SA2 kamui_internal.h). */
typedef void (*volatile KamuiCallback)(void *);
extern KamuiCallback km_display_timing_callback;
typedef struct {
    KMDWORD f00, f01, f02, f03, f04, f05, f06, f07, f08, f09;
    KMDWORD f10, f11, f12, f13, f14, f15, f16, f17, f18, f19;
    KMDWORD f20, f21, f22, f23, f24, f25, f26, f27, f28, f29;
    KMDWORD f30;
    KMDWORD pad[29];
    KMDWORD f60, f61, f62;
} VideoCfg;
typedef struct {
    int nDisplayMode;
    int nPALExtMode;
} KamuiPalRequest;
extern KamuiCallback kamui_pal_ratio_callback;
extern void kmi_display_ready_flag_set(void *);
int kmyiGetPALExtRatio(int mode);

int kamui_set_pal_extended_timing(unsigned long mode)
{
    VideoCfg cfg;
    unsigned long one;
    unsigned long scan;
    unsigned long extended;
    unsigned long half;
    KMDWORD zero;
    KMDWORD lines;
    km_display_mode.value = mode;
    kmyiSetScreenSize(mode);
    extended = mode & 0x42;
    half = mode & 32;
    if (extended == 0x42) {
        KMDWORD table[5] = {496, 512, 528, 544, 560};
        km_pal_selection.value = kmyiGetPALExtRatio(mode);
        km_display_height.value = table[km_pal_selection.value];
        if (!half) km_display_height.value = km_display_height.value / 2;
    }
    cfg.f02 = 863;
    cfg.f00 = 141;
    cfg.f01 = 843;
    cfg.f06 = 63;
    one = 1; scan = mode; scan = scan & one;
    if ((scan == 1) ? 0 : ((mode & 0x2c) ? one : 0)) cfg.f05 = 624; else cfg.f05 = 312;
    if (extended == 0x42) {
        if ((scan == 1) ? 0 : ((mode & 0x2c) ? 1 : 0)) { cfg.f03 = 44; cfg.f04 = 620; }
        else { cfg.f03 = 22; cfg.f04 = 308; }
        if (half) cfg.f29 = 310; else cfg.f29 = 308;
        cfg.f30 = 21;
    } else {
        if ((scan == 1) ? 0 : ((mode & 0x2c) ? 1 : 0)) { cfg.f03 = 44; cfg.f04 = 620; }
        else { cfg.f03 = 22; cfg.f04 = 308; }
        if (half) cfg.f29 = 310; else cfg.f29 = 308;
        cfg.f30 = 21;
    }
    zero = 0;
    if ((scan == 1) ? 0 : ((mode & 0x2c) ? 1 : 0)) { cfg.f08 = 362; cfg.f09 = 31; cfg.f07 = 5; cfg.f12 = one; }
    else { cfg.f08 = 799; cfg.f09 = 15; cfg.f07 = 3; cfg.f12 = zero; }
    cfg.f13 = zero;
    cfg.f14 = zero;
    cfg.f15 = zero;
    cfg.f16 = zero;
    if ((scan == 1) ? zero : ((mode & 0x2c) ? 1 : zero)) cfg.f17 = zero; else cfg.f17 = 2;
    cfg.f28 = 22;
    if (mode & 16) cfg.f27 = zero; else cfg.f27 = one;
    cfg.f10 = zero;
    cfg.f11 = one;
    cfg.f18 = one;
    cfg.f19 = zero;
    cfg.f20 = zero;
    cfg.f21 = zero;
    cfg.f22 = zero;
    cfg.f23 = zero;
    cfg.f26 = zero;
    cfg.f24 = zero;
    cfg.f25 = 240;
    cfg.f62 = 174;
    if (extended == 0x42) {
        KMDWORD table[5] = {42, 38, 34, 30, 26};
        cfg.f61 = table[km_pal_selection.value];
        lines = cfg.f61;
        if ((scan == 1) ? 0 : ((mode & 0x2c) ? 1 : 0)) lines = lines - 1;
        cfg.f60 = lines;
        if (half) km_display_vblank_height.value = km_display_height.value / 2;
        else km_display_vblank_height.value = km_display_height.value;
    } else {
        if ((scan == 1) ? 0 : ((mode & 0x2c) ? 1 : 0)) cfg.f60 = 45; else cfg.f60 = 46;
        cfg.f61 = 46;
        km_display_vblank_height.value = 240;
    }
    km_display_vblank_end.value = (KMINT32)cfg.f03 / 2 + km_display_vblank_height.value;
    km_display_vblank_start.value = cfg.f03;
    km_display_timing_callback(&cfg);
    return 0;
}

int kmyRegisterPALEXTCallback(void (*callback)(void *))
{
    if (callback != 0) {
        kamui_pal_ratio_callback = callback;
        return 0;
    } else {
        kamui_pal_ratio_callback = kmi_display_ready_flag_set;
        return 0xEEEE;
    }
}

int kmyiGetPALExtRatio(int mode)
{
    KamuiPalRequest request;
    request.nDisplayMode = mode;
    kamui_pal_ratio_callback(&request);
    if (request.nPALExtMode < 0 || request.nPALExtMode > 4)
        request.nPALExtMode = 1;
    return request.nPALExtMode;
}
