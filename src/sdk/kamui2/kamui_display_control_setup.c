/* @unit 0c2caa80-0c2cb614 @data 0c300104-0c300144 @fill 00:0009 -extra=a=800 -noloop -speed */
/* Kamui display setup: frame buffer read/write control and video signal timing. */
void kmi_display_signal_timing_program();
extern volatile unsigned int km_blank_display;
extern volatile unsigned int km_blank_control;
void kmiInitFBControl(void);
int kmiWriteRegister(unsigned int, unsigned int);

void kmi_display_ready_flag_set(int a4)
{
    *(unsigned int *)((a4 + 0x4)) = 0x1;
}

void kmi_display_callbacks_init(int a4)
{
    int t0;

    t0 = *(int *)(a4 + 0x8);
    *(unsigned int *)(t0 + 0x8) = (unsigned int)kmi_display_signal_timing_program;
    *(unsigned int *)(t0 + 0xB8) = 0x0;
    *(unsigned int *)(t0 + 0xC4) = (unsigned int)kmi_display_ready_flag_set;
    kmiInitFBControl();
}

void kmi_display_registers_commit(void)
{
    kmiWriteRegister(0x68, *(volatile unsigned int *)0xC8D05D8);
    kmiWriteRegister(0x6C, *(volatile unsigned int *)0xC8D05DC);
    kmiWriteRegister(0x5C, *(volatile unsigned int *)0xC8D05E4);
    kmiWriteRegister(0x4C, *(volatile unsigned int *)0xC8D05E8);
    kmiWriteRegister(0x118, *(volatile unsigned int *)0xC8D0620);
    kmiWriteRegister(0xF4, *(volatile unsigned int *)0xC8D0624);
    kmiWriteRegister(0x48, *(volatile unsigned int *)0xC8D05F0);
    kmiWriteRegister(0x44, km_blank_display & ~1U);
    kmiWriteRegister(0xE8, km_blank_control | 8U);
}

struct frame_setup {
    int read_width;
    int read_lines;
    int modulus;
    int half_width;
    int vertical_scale;
    int filter_a;
    int filter_b;
    int scaler_field;
    int read_enable;
    int interlace;
    int repeat_lines;
    int dither;
    int write_format;
    int pad_value;
    int alpha_cutoff;
    int read_format;
    int concat;
    int write_stride;
    int video_burst;
    int video_latency;
    int write_burst;
    int max_x;
    int min_x;
    int max_y;
    int min_y;
    int strip_buffer;
    int strip_lines;
    int full_clock;
    int key_threshold;
};

struct scan_setup {
    int hblank_end;
    int hblank_start;
    int line_clocks;
    int vblank_end;
    int vblank_start;
    int lines;
    int hsync_width;
    int vsync_width;
    int broad_width;
    int equalize_width;
    int ntsc;
    int pal;
    int interlace;
    int hsync_polarity;
    int vsync_polarity;
    int blank_polarity;
    int blank_output;
    int field_source;
    int drive_sync;
    int composite_on_hsync;
    int master_hsync;
    int master_vsync;
    int master_blank;
    int master_csync;
    int second_field_only;
    int compare_lines;
    int sync_lock;
    int repeat_pixels;
    int pixel_delay;
    int vblank_start_interrupt;
    int vblank_end_interrupt;
};

struct display_setup {
    struct scan_setup scan;
    struct frame_setup frame;
    int origin_y1;
    int origin_y2;
    int origin_x;
};

/* the driver's display state, from display_mode on */
struct display_state {
    int display_mode;
    unsigned int bpp;
    void *timing_callback;
    unsigned int fb_clip_x;
    unsigned int fb_clip_y;
    unsigned int fb_burst_control;
    unsigned int fb_read_size;
    unsigned int fb_write_stride;
    unsigned int fb_read_control;
    unsigned int fb_write_control;
    unsigned int unk_028[4];
    unsigned int sync_control;
    unsigned int hblank_interrupt;
    unsigned int vblank_interrupt;
    unsigned int hblank;
    unsigned int sync_load;
    unsigned int vblank;
    unsigned int sync_width;
    unsigned int y_coefficients;
    unsigned int scaler_control;
    unsigned int video_control;
    unsigned int video_start_x;
    unsigned int video_start_y;
    unsigned int unk_068[2];
    int display_width;
    int display_height;
    int offset_x;
    int offset_y;
    unsigned int fb_width;
    unsigned int fb_lines;
    int origin_x;
    int origin_y1;
    int origin_y2;
    unsigned int field_offset[2];
    unsigned int tiles_x;
    unsigned int tiles_y;
    int skip_lines;
    unsigned int level_adjust;
    unsigned int unk_0ac[5];
    int pal_selection;
};
extern volatile struct display_state km_display_mode;
#define DISPLAY km_display_mode

#define KM_VGA 1
#define KMI_HEIGHT_480 0x20
#define KMI_FIELD_MODES 0x2c
#define KMI_PAL_EXTENDED 0x42
#define SCALE_ONE 0x400
#define SCALE_FIELD 0x401
#define SCALE_DOUBLE 0x800
#define TILE_SIZE 32
#define TILE_ROWS 15
#define KMI_VGA_MODE ((DISPLAY.display_mode & KM_VGA) == KM_VGA ? 1 : 0)
#define KMI_TWO_FIELDS ((DISPLAY.display_mode & KM_VGA) == KM_VGA ? 0 : (DISPLAY.display_mode & KMI_FIELD_MODES) ? 1 : 0)
#define KMI_FLICKER_FREE ((DISPLAY.display_mode & KM_VGA) == KM_VGA ? 0 : (DISPLAY.display_mode & KMI_FIELD_MODES) == KMI_HEIGHT_480 ? 1 : 0)
#define KMI_PAL_EXTENDED_MODE ((DISPLAY.display_mode & KMI_PAL_EXTENDED) == KMI_PAL_EXTENDED)

#define PACK_PAIR(low, high) (((low) & 0x7ff) | (((high) & 0x7ff) << 16))

extern unsigned int kamui_read_register(unsigned int reg);

void kmi_display_frame_setup_store(struct frame_setup frame)
{
    DISPLAY.fb_clip_x = PACK_PAIR(frame.min_x, frame.max_x);
    DISPLAY.fb_clip_y = PACK_PAIR(frame.min_y, frame.max_y);
    DISPLAY.fb_burst_control = (frame.video_burst & 15) |
                               ((frame.video_latency & 31) << 4) |
                               ((frame.write_burst & 15) << 9);
    DISPLAY.fb_width = frame.read_width;
    DISPLAY.fb_lines = frame.read_lines;
    if (DISPLAY.offset_y > 0) {
        DISPLAY.fb_read_size = (frame.read_width & 0x3ff) |
                               (((frame.read_lines - DISPLAY.offset_y) & 0x3ff) << 10) |
                               ((frame.modulus & 0x3ff) << 20);
    } else {
        DISPLAY.fb_read_size = (frame.read_width & 0x3ff) |
                               ((frame.read_lines & 0x3ff) << 10) |
                               ((frame.modulus & 0x3ff) << 20);
    }
    DISPLAY.y_coefficients = (unsigned char)frame.filter_a | ((unsigned char)frame.filter_b << 8);
    DISPLAY.scaler_control = (unsigned short)frame.vertical_scale |
                             ((frame.half_width & 1) << 16) |
                             ((frame.scaler_field & 1) << 18);
    DISPLAY.fb_write_stride = frame.write_stride & 0x1ff;
    DISPLAY.fb_write_control = (frame.write_format & 7) | ((frame.dither & 1) << 3) |
                               ((unsigned char)frame.pad_value << 8) |
                               ((unsigned char)frame.alpha_cutoff << 16);
    DISPLAY.fb_read_control = (frame.read_enable & 1) | ((frame.repeat_lines & 1) << 1) |
                              ((frame.read_format & 3) << 2) | ((frame.concat & 7) << 4) |
                              ((unsigned char)frame.key_threshold << 8) |
                              ((frame.strip_lines & 31) << 16) |
                              ((frame.strip_buffer & 1) << 22) |
                              ((frame.full_clock & 1) << 23);
}

int kmi_display_fb_control_configure(int format, int anti_alias)
{
    struct frame_setup frame;
    int pixel_bits[] = {16, 16, 16, 16, 24, 32};
    int pal_field[] = {990, 959, 930, 903, 877};
    int pal_double[] = {1981, 1920, 1861, 1807, 1755};
    int extra_rows;
    int width;
    int height;
    int fields;
    int vertical_factor;
    int bits;
    int horizontal_factor;
    int two_fields;

    bits = pixel_bits[format];
    if (KMI_TWO_FIELDS) {
        two_fields = 1;
    } else {
        two_fields = 0;
    }
    width = DISPLAY.display_width;
    height = DISPLAY.display_height;
    if (anti_alias && !(DISPLAY.display_mode & KMI_HEIGHT_480)) {
        vertical_factor = 2;
    } else {
        vertical_factor = 1;
    }
    frame.read_enable = 1;
    frame.alpha_cutoff = 0;
    frame.pad_value = 0;
    frame.concat = 0;
    frame.key_threshold = 0;
    frame.strip_lines = 0;
    frame.strip_buffer = 0;
    if (KMI_VGA_MODE) {
        frame.full_clock = 1;
        fields = 1;
        extra_rows = 0;
    } else {
        frame.full_clock = 0;
        if (two_fields == 1) {
            fields = 2;
            extra_rows = 0;
        } else {
            fields = 1;
            extra_rows = 1;
        }
    }
    switch (bits) {
    case 16:
        if (format == 3) {
            frame.write_format = 3;
            frame.read_format = 0;
            frame.dither = 0;
        } else if (format == 0) {
            frame.write_format = 1;
            frame.read_format = 1;
            frame.dither = 0;
        } else if (format == 1) {
            frame.write_format = 0;
            frame.read_format = 0;
            frame.dither = 0;
        } else {
            frame.write_format = 1;
            frame.read_format = 1;
            frame.dither = 0;
        }
        break;
    case 24:
        frame.write_format = 4;
        frame.read_format = 2;
        frame.dither = 0;
        break;
    case 32:
        frame.write_format = 6;
        frame.read_format = 3;
        frame.dither = 0;
        break;
    }
    if (KMI_VGA_MODE) {
        if (!(DISPLAY.display_mode & KMI_HEIGHT_480)) {
            frame.repeat_lines = 1;
        } else {
            goto no_repeat;
        }
    } else {
no_repeat:
        frame.repeat_lines = 0;
    }
    frame.interlace = two_fields;
    frame.scaler_field = 0;
    frame.write_stride = width * bits / 64;
    frame.read_width = width * bits / 32 - 1;
    if (two_fields == 1) {
        if (DISPLAY.display_mode & KMI_HEIGHT_480) {
            frame.read_lines = height / 2 - 1;
            frame.modulus = width * bits / 32 + 1;
            DISPLAY.field_offset[0] = 0;
            DISPLAY.field_offset[1] = bits / 8 * width;
        } else {
            frame.read_lines = height - 1;
            DISPLAY.field_offset[0] = 0;
            DISPLAY.field_offset[1] = bits / 8 * width;
            frame.modulus = 1;
        }
    } else if (DISPLAY.display_mode & KM_VGA) {
        frame.read_lines = height - 1;
        DISPLAY.field_offset[0] = 0;
        DISPLAY.field_offset[1] = bits / 8 * width;
        frame.modulus = 1;
    } else if (DISPLAY.display_mode & KMI_HEIGHT_480) {
        frame.read_lines = height / 2 - 1;
        DISPLAY.field_offset[0] = 0;
        DISPLAY.field_offset[1] = bits / 8 * width;
        frame.modulus = width * bits / 32 + 1;
    } else {
        frame.read_lines = height - 1;
        DISPLAY.field_offset[0] = 0;
        DISPLAY.field_offset[1] = bits / 8 * width;
        frame.modulus = 1;
    }
    if (anti_alias) {
        horizontal_factor = 2;
        frame.half_width = 1;
        frame.read_lines = frame.read_lines - 2;
        if (DISPLAY.display_mode & KM_VGA) {
            frame.vertical_scale = SCALE_FIELD;
        } else {
            switch (DISPLAY.display_mode & ~0x13) {
            case 100:
            case 104:
                frame.vertical_scale = pal_field[DISPLAY.pal_selection];
                frame.modulus = width * bits / 32 + 1;
                break;
            case 96:
            case 64:
            case 68:
                DISPLAY.field_offset[0] = 0;
                DISPLAY.field_offset[1] = 0;
                frame.vertical_scale = pal_double[DISPLAY.pal_selection];
                frame.modulus = 1;
                break;
            case 36:
            case 40:
                frame.vertical_scale = SCALE_FIELD;
                frame.modulus = width * bits / 32 + 1;
                break;
            case 32:
            case 0:
            case 4:
                DISPLAY.field_offset[0] = 0;
                DISPLAY.field_offset[1] = 0;
                frame.vertical_scale = SCALE_DOUBLE;
                frame.modulus = 1;
                break;
            default:
                break;
            }
        }
    } else {
        frame.half_width = 0;
        frame.read_lines = frame.read_lines - 1;
        if (KMI_FLICKER_FREE) {
            if (KMI_PAL_EXTENDED_MODE) {
                frame.vertical_scale = pal_double[DISPLAY.pal_selection];
            } else {
                frame.vertical_scale = SCALE_DOUBLE;
            }
            DISPLAY.field_offset[0] = 0;
            DISPLAY.field_offset[1] = 0;
            frame.modulus = 1;
            frame.read_lines = frame.read_lines - 1;
        } else if (DISPLAY.display_mode & KM_VGA) {
            frame.vertical_scale = SCALE_ONE;
        } else if (KMI_PAL_EXTENDED_MODE) {
            frame.vertical_scale = pal_field[DISPLAY.pal_selection];
        } else if (DISPLAY.display_mode & KMI_HEIGHT_480) {
            frame.vertical_scale = SCALE_FIELD;
        } else {
            frame.vertical_scale = SCALE_ONE;
        }
        horizontal_factor = 1;
    }
    frame.read_lines = frame.read_lines - 1;
    frame.filter_a = 64;
    frame.filter_b = 128;
    DISPLAY.tiles_x = width / TILE_SIZE * horizontal_factor;
    DISPLAY.tiles_y = fields * height * vertical_factor / TILE_SIZE + extra_rows;
    if (DISPLAY.tiles_y > TILE_ROWS) {
        DISPLAY.tiles_y = TILE_ROWS;
    }
    frame.video_latency = 9;
    frame.video_burst = 6;
    if (bits == 16) {
        frame.write_burst = 8;
    } else {
        frame.write_burst = 11;
    }
    frame.min_x = 0;
    frame.max_x = width - 1;
    frame.min_y = 0;
    if (KMI_FLICKER_FREE) {
        frame.max_y = height / 2 - 1;
    } else {
        frame.max_y = height - 1;
    }
    kmi_display_frame_setup_store(frame);
    DISPLAY.skip_lines = 0;
    DISPLAY.level_adjust = 0;
    return 0;
}

void kmi_display_signal_timing_program(struct display_setup *display)
{
    DISPLAY.offset_x = 0;
    DISPLAY.offset_y = 0;
    DISPLAY.origin_x = display->origin_x;
    DISPLAY.origin_y1 = display->origin_y1;
    DISPLAY.origin_y2 = display->origin_y2;
    DISPLAY.sync_control =
        display->scan.master_hsync | (display->scan.master_vsync << 1) |
        (display->scan.master_csync << 2) | (display->scan.sync_lock << 3) |
        (display->scan.interlace << 4) | (display->scan.second_field_only << 5) |
        (display->scan.ntsc << 6) | (display->scan.pal << 7) |
        (display->scan.drive_sync << 8) | (display->scan.composite_on_hsync << 9);
    DISPLAY.hblank = PACK_PAIR(display->scan.hblank_start, display->scan.hblank_end);
    DISPLAY.hblank_interrupt = (display->scan.hblank_start & 0x7ff) << 16;
    DISPLAY.sync_load = PACK_PAIR(display->scan.line_clocks, display->scan.lines);
    DISPLAY.vblank = PACK_PAIR(display->scan.vblank_start, display->scan.vblank_end);
    DISPLAY.vblank_interrupt = PACK_PAIR(display->scan.vblank_start_interrupt,
                                         display->scan.vblank_end_interrupt);
    DISPLAY.sync_width = (display->scan.hsync_width & 127) |
                         ((display->scan.vsync_width & 15) << 8) |
                         ((display->scan.broad_width & 0x3ff) << 12) |
                         ((display->scan.equalize_width & 127) << 22);
    DISPLAY.video_control = (display->scan.hsync_polarity & 1) |
                            ((display->scan.vsync_polarity & 1) << 1) |
                            ((display->scan.blank_polarity & 1) << 2) |
                            ((display->scan.blank_output & 1) << 3) |
                            ((display->scan.field_source & 15) << 4) |
                            ((display->scan.repeat_pixels & 1) << 8) |
                            ((display->scan.pixel_delay & 63) << 16);
    DISPLAY.video_start_x = DISPLAY.origin_x + DISPLAY.offset_x;
    DISPLAY.video_start_y = (DISPLAY.origin_y1 + DISPLAY.offset_y) |
                            ((DISPLAY.origin_y2 + DISPLAY.offset_y) << 16);
    kmiWriteRegister(0x44, kamui_read_register(0x44) & 0x800000);
    kmiWriteRegister(0x5c, 0);
    kmiWriteRegister(0xcc, DISPLAY.vblank_interrupt);
    kmiWriteRegister(0xd0, DISPLAY.sync_control);
    kmiWriteRegister(0xd4, DISPLAY.hblank);
    kmiWriteRegister(0xd8, DISPLAY.sync_load);
    kmiWriteRegister(0xdc, DISPLAY.vblank);
    kmiWriteRegister(0xe0, DISPLAY.sync_width);
    kmiWriteRegister(0xec, DISPLAY.video_start_x);
    kmiWriteRegister(0xf0, DISPLAY.video_start_y);
    kmiWriteRegister(0xe8, DISPLAY.video_control | 8);
    kmiWriteRegister(0xc8, DISPLAY.hblank_interrupt);
}

void kmyiSetScreenSize(unsigned int mode)
{
    if (mode & KMI_HEIGHT_480) {
        if ((mode & KMI_PAL_EXTENDED) == KMI_PAL_EXTENDED)
            DISPLAY.display_height = 512;
        else
            DISPLAY.display_height = 480;
    } else {
        if ((mode & KMI_PAL_EXTENDED) == KMI_PAL_EXTENDED)
            DISPLAY.display_height = 256;
        else
            DISPLAY.display_height = 240;
    }
    if (mode & 0x10)
        DISPLAY.display_width = 640;
    else
        DISPLAY.display_width = 320;
}

int kmySetDisplayBpp(int bpp)
{
    DISPLAY.bpp = bpp;
    kmi_display_fb_control_configure(bpp, 0);
    kmi_display_registers_commit();
    return 0;
}
