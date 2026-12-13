/* @unit 0c2b6700-0c2b6860 @fill 00 @poolalign 32 -extra=a=800 */
typedef unsigned int U32;
typedef struct {
    U32 hardware;
    U32 reserved04[2];
    U32 mode;
    U32 width;
    U32 sync[1];
    U32 bpp;
    U32 flags;
    U32 scale[1];
    U32 active;
    U32 interlace;
    char reserved2c[0x93c - 0x2c];
    U32 started;
    char reserved940[0x964 - 0x940];
    U32 pal_mode;
    U32 pal_value;
    U32 pal_saved;
} KamuiState;
extern KamuiState km_render_state;
extern int kamui_dispatch_event_callback(U32);
extern int kamui_set_ntsc_display_timing(U32);
extern int kamui_set_vga_display_timing(U32);
extern int kamui_set_pal_extended_timing(U32);
extern int kamui_set_pal_display_timing(U32);
extern int kamui_set_pal_vga_timing(U32);
extern int kamui_select_pal_display_scale(U32, U32, U32 *, U32 *);
extern int kmyWaitVBlank(void);
extern int kmySetDisplayBpp(U32);
extern int kmyBlankScreen(U32);

/* Kamui: select the display-mode setter for the video hardware, record the mode and program it. */
int kmSetDisplayMode(unsigned int in_mode, unsigned int bpp, unsigned int in_width, unsigned int in_enabled)
{
    int (*setmode[4])(U32);
    U32 hardware;
    int scale;

    U32 mode = in_mode;
    U32 width = in_width;
    U32 enabled = in_enabled;
    if ((hardware = km_render_state.hardware) == 0) {
        setmode[0] = kamui_set_ntsc_display_timing;
        setmode[1] = kamui_set_vga_display_timing;
        setmode[2] = kamui_set_pal_extended_timing;
        setmode[3] = kamui_set_vga_display_timing;
        if ((mode & 66) == 66) {
            km_render_state.pal_mode = mode;
            kamui_dispatch_event_callback(11);
            km_render_state.pal_saved = km_render_state.pal_value;
        }
    } else if (hardware == 0x10000) {
        setmode[0] = kamui_set_pal_display_timing;
        setmode[1] = kamui_set_pal_vga_timing;
        setmode[2] = kamui_set_pal_display_timing;
        setmode[3] = kamui_set_pal_vga_timing;
    } else
        return 1;
    km_render_state.active = 1;
    km_render_state.mode = mode;
    km_render_state.bpp = bpp;
    km_render_state.width = width;
    kamui_select_pal_display_scale(km_render_state.mode, enabled, km_render_state.sync, km_render_state.scale);
    scale = km_render_state.scale[0];
    if (scale == 2 || scale == 10 || (scale >= 30 && scale <= 34))
        km_render_state.interlace = 1;
    else
        km_render_state.interlace = 0;
    km_render_state.flags |= 3;
    kmyWaitVBlank();
    setmode[mode & 3](mode);
    kmySetDisplayBpp(bpp);
    kmyBlankScreen(1);
    km_render_state.started = 1;
    return 0;
}
