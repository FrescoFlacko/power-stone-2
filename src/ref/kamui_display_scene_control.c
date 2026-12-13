typedef struct {
    unsigned int attr;
    unsigned int buffer;
    unsigned int size;
    unsigned int list;
    float percent[5];
    unsigned int reserved[5];
} DisplayPass;

typedef struct {
    unsigned int size, flags;
    void *buffers;
    unsigned int count, reserved, pitch, width, height;
    void *work, *render_list;
    unsigned int depth;
    unsigned int vertex_buffer;
    unsigned int vertex_size;
    unsigned int pass_count;
    DisplayPass pass[5];
} DisplayState;

typedef struct {
    int reserved;
    short width, height;
    short wide, interlace;
} ScreenInfo;

typedef struct {
    int reserved;
    int mode;
    short width, height;
} DisplayModeEntry;

typedef struct {
    unsigned int ctrl;
    float x, y, z;
    unsigned int base;
    unsigned int reserved0;
    unsigned int offset;
    unsigned int reserved1;
} BackVertex;

typedef struct { unsigned int color; } BorderColor;

typedef struct { int first, second, third; } BackColors;

typedef struct { unsigned int a, b, c, d, e; } PassBudget;

extern DisplayState display_state;
extern ScreenInfo display_screen_info;
extern BackColors render_background_colors;
extern DisplayModeEntry display_mode_table[];
extern unsigned int display_format_table[];
extern unsigned int display_render_list;
extern unsigned int render_list_counters;
extern unsigned int display_phase;
extern unsigned int tex_copy_wait_off, tex_copy_wait_mode;
extern unsigned int render_display_vga_mode, render_display_palext_mode, render_wait_vsync_count, render_system_passes_configured;
extern unsigned int kamui_display_status_lo, kamui_display_status_hi, kamui_display_param;
extern PassBudget kamui_pass_budgets[];
extern unsigned int *render_user_clip_word;
extern char render_background_context[], render_scene_context[];
extern void *render_strip_context;
extern unsigned int render_display_vertical;
extern unsigned int render_flip_rect_result, render_clip_dirty_prev, render_clip_dirty;
extern int render_clip_tile_left, render_clip_tile_right, render_clip_tile_top, render_clip_tile_bottom;
extern int render_clip_applied_left, render_clip_applied_right, render_clip_applied_top, render_clip_applied_bottom;

extern int kmSetBorderColor(BorderColor);
extern int kamui_set_fatal_error_callback(void (*)(int), int);
extern int kamui_discard_vertex_buffer(unsigned int *);
extern int kmSetBackGroundPlane(void **, int, int);
extern int kamui_set_palext_callback(void *, int);
extern void render_border_color_read(void *);
extern int kmSetDisplayMode(int, unsigned int, int, int);
extern int kmSetSystemConfiguration(DisplayState *);
extern void texture_default_surface_create(void);
extern void render_refresh_background_geometry(int, int, int);
extern void render_viewport_set_rect(float, float, float, float);
extern void render_enable_display_output(void);
extern void render_init_background_context(void *);
extern void render_init_scene_context(void *);
extern int kamui_stage_culling_value(float);
extern void kamui_set_wait_vsync_count(unsigned int);
extern int kmBeginScene(DisplayState *);
extern int kmEndScene(DisplayState *);
extern int kmBeginPass(unsigned int *);
extern int kmEndPass(unsigned int *);
extern void kamui_set_region_clipping(int, int, int, int);
extern void render_scissor_flush_pending(void);
extern int kamui_render_rect(int);
extern int kamui_render(int);

int kamui_display_pass_end(void);
int kamui_display_render_flip(int);
int kamui_display_scene_end(void);
int kamui_display_scene_begin(void);
int kamui_display_pass_begin(void);
void kamui_display_param_store(int, unsigned int);
int kamui_display_pass_buffer_layout(unsigned int, int, int, int, int, int);
void kamui_display_error_noop(void);

extern void kamui_display_error_border_trap(int mode);



extern void kamui_display_error_callback_set(int on);

extern void kamui_display_pass0_attr_enable(void);

extern void kamui_display_fb_reg_write(unsigned int value);

unsigned int display_vertex_size_get(void)
{
    return (display_state.vertex_size << 2) >> 2;
}

extern unsigned int kamui_display_status_hi_get(void);

extern unsigned int kamui_display_status_lo_get(void);

extern void kamui_display_param_store_wrap(int a, unsigned int b);

extern void kamui_display_render_list_flush(void);

extern void kamui_display_background_plane_set(float depth, int first, int second, int third);

int display_mode_is_one(int mode)
{
    if (mode == 1) {
    }
    return mode;
}

extern int kamui_display_mode_configure(int mode, unsigned int flags);





extern void kamui_display_passes_reset(int count);

extern int kamui_display_pass_budget_commit(unsigned int index, int a, int b, int c, int d, int e);











void display_flags_clear_bit5(void)
{
    display_state.flags &= ~0x20;
}

void display_flags_set_bit5(void)
{
    display_state.flags |= 0x20;
}

int display_second_is_one(int unused, int mode)
{
    if (mode == 1) {
    }
    return mode;
}

void display_pass_attr_set(int index)
{
    display_state.pass[index].attr |= 0xa0;
}

void display_pass_attr_clear(int index)
{
    display_state.pass[index].attr &= ~0xa0;
}

void display_pass_list_set(int index, int type)
{
    int list = 0;

    switch (type) {
    case 0:
        list = 0;
        break;
    case 2:
        list = 2;
        break;
    case 4:
        list = 4;
        break;
    }
    display_state.pass[index].list = list;
}
