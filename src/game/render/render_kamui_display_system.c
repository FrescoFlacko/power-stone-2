/* @unit 0c1773d0-0c1793b0 @fill 00 -align16 -macsave=1 */
#include "ps2_render_display.h"
typedef struct {
    int first;
    int border;
} RenderBorder;
typedef void (*RenderHook)(void);
typedef struct {
    unsigned int color;
} RenderColor;
typedef struct {
    int x0, y0, x1, y1;
} KMRECT;

typedef struct DisplayPass {
    unsigned int attr;
    unsigned int buffer;
    unsigned int size;
    unsigned int list;
    float percent[5];
    unsigned int reserved[5];
} DisplayPass;

typedef struct DisplayState {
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
    void *first, *second;
} DisplayBuffers;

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

typedef struct {
    int first, second, third;
} BackColors;

typedef struct {
    unsigned int a, b, c, d, e;
} PassBudget;

typedef RenderStripContext RenderStrip;

typedef struct RenderPreset {
    unsigned int listType;
    unsigned int userClip;
    unsigned int colorType;
    unsigned int alphaMode;
    unsigned int textureMode;
} RenderPreset;

typedef struct RenderContext {
    unsigned int flags;
    int polygon, depthCompare, depthWrite, cull, shade, userClip, reserved;
    int filter, clamp, flip, srcBlend, dstBlend, srcAccum, dstAccum, textureMode;
    unsigned int texAddress;
    unsigned int texWidth;
    unsigned int texHeight;
    unsigned int texFlags;
    unsigned int texFormat;
    unsigned int texBase;
    unsigned int texPalette;
    unsigned int colorMode;
    unsigned int listType;
    unsigned int depthBias;
    unsigned int fog;
    unsigned int alpha;
    float diffuseR, diffuseG, diffuseB, diffuseA;
    float offsetR, offsetG, offsetB, offsetA;
} RenderContext;


typedef struct {
    unsigned int flags;
} MetricsHeader;
typedef struct {
    int value;
} RenderWord;
typedef struct DisplayBuffer {
    unsigned int unused[7];
    unsigned int vram;
} DisplayBuffer;

extern char render_library_build_date[];
extern int render_border_color;
extern RenderHook render_pass_hook_begin, render_pass_hook_middle, render_pass_hook_end;
extern unsigned int display_render_list;
extern DisplayState display_state;
extern DisplayBuffers display_buffers;
extern char display_front_buffer[], display_back_buffer[], display_work[];
extern unsigned int display_pitch, display_phase, display_pending, display_mode;
extern unsigned int *render_list_counters;
extern RenderStripContext *render_strip_context;
extern unsigned int render_display_vertical;
extern int render_strip_presets[][5];
extern unsigned int render_strip_filter_modes[];
extern unsigned int render_fog_mode_bits[];
extern RenderPreset render_strip_preset;
extern int render_list_counter_snapshot[];
extern unsigned int *render_user_clip_word;
extern DisplayScreenInfo display_screen_info;
extern BackColors render_background_colors;
extern DisplayModeEntry display_mode_table[];
extern unsigned int display_format_table[];
extern int tex_copy_wait_off, tex_copy_wait_mode;
extern unsigned int render_display_vga_mode, render_display_palext_mode, render_wait_vsync_count;
extern int render_system_passes_configured;
extern unsigned int render_display_format;
extern unsigned int render_blend_factor_bits;
extern unsigned int render_clip_mode_bits;
extern unsigned int kamui_display_status_lo, kamui_display_status_hi, kamui_display_param;
extern PassBudget kamui_pass_budgets[];
extern RenderContext render_background_context, render_scene_context;
extern int data_0c8a6c98, data_0c8a6ca0, data_0c8a6cb0, tex_surface_cursor;
extern int data_0c8a6cb4[4];
extern float data_0c8a6cc4[4];
extern RenderViewState render_view_state;
extern float render_viewport_rect_width, render_viewport_rect_height, render_viewport_rect_x,
    render_viewport_rect_y;
extern int render_flip_rect_result, render_clip_dirty_prev, render_clip_dirty;
extern int render_clip_tile_left, render_clip_tile_right, render_clip_tile_top,
    render_clip_tile_bottom;
extern int render_clip_applied_left, render_clip_applied_right, render_clip_applied_top,
    render_clip_applied_bottom;
extern MetricsHeader timer_kamui_metrics_record;
extern float timer_ticks_per_unit;
extern const float timer_mode_tick_scales[];
extern unsigned int timer_kamui_counters[];
extern unsigned int timer_kamui_load_history[];
extern unsigned int timer_kamui_memory_c;
extern unsigned int timer_kamui_memory_a;
extern int tmu0_stopwatch_start_ticks;
extern DisplayBuffer **display_buffer_list;
extern char display_buffer_index[];

extern void _builtin_set_imask(int);
extern int kmEndPass(unsigned int *);
extern int kmBeginPass(unsigned int *);
extern int kmEndScene(DisplayState *);
extern int kmBeginScene(DisplayState *);
extern void render_scissor_flush_pending(void);
extern int kamui_render(int);
extern int kamui_process_vertex_render_state(void *);
extern int kamui_pack_material_parameters(void *, RenderContext *);
extern void kmSetBackGroundRenderState(RenderContext *);
extern void kamui_display_background_plane_set(float, int, int, int);
extern int kamui_startup_driver(unsigned int);
extern int kamui_set_palext_callback(void (*)(RenderBorder *), int);
extern int kmSetDisplayMode(int, unsigned int, int, int);
extern void kamui_set_wait_vsync_count(unsigned int);
extern int kmSetFogTableColor(RenderColor);
extern int kmSetFogVertexColor(RenderColor);
extern int kmSetFogTable(void *);
extern int kamui_stage_culling_value(float);
extern int kmSetBorderColor(RenderColor);
extern int kmSetUserClipping(void *, int, int, KMRECT *);
extern int kamui_set_antialias_filter_mode(int, int);
extern void render_viewport_set_rect(float, float, float, float);
extern void kmGetCurrentScanline(int *);
extern int kamui_set_eor_callback(int, int);
extern int kamui_set_end_of_vertex_callback(int, int);
extern int kamui_set_vsync_callback(int, int);
extern int kamui_set_hsync_callback(int, int);
extern int kmSetHSyncLine(int);
extern int kamui_set_tex_overflow_callback(int, int);
extern int kamui_set_strip_overrun_callback(int, int);
extern void kamui_change_latency_model(int, int);
extern int kmSetSystemConfiguration(DisplayState *);
extern void texture_default_surface_create(void);
extern int kmGetSystemMetrics(MetricsHeader *);
extern void kamui_stage_render_register_pair(RenderWord, RenderWord);
extern int kamui_set_fatal_error_callback(void (*)(int), int);
extern int kamui_discard_vertex_buffer(unsigned int *);
extern int kmSetBackGroundPlane(void **, int, int);
extern void kamui_set_region_clipping(int, int, int, int);
extern int kamui_render_rect(int);

int kamui_display_pass_end(void);
int kamui_display_render_flip(int);
int kamui_display_scene_end(void);
int kamui_display_scene_begin(void);
int kamui_display_pass_begin(void);
void kamui_display_param_store(int, unsigned int);
int kamui_display_pass_buffer_layout(unsigned int, int, int, int, int, int);
void kamui_display_error_noop(void);
void kamui_display_error_callback_set(int);
void render_initialize_display_state(int);

char *render_version_string_get(void)
{
    return render_library_build_date;
}
void render_border_color_set(int color)
{
    render_border_color = color;
}
void render_border_color_read(RenderBorder *dst)
{
    dst->border = render_border_color;
}

void render_sh4_store_queue_flush_reset(void)
{
    volatile int count, status;
    *(volatile unsigned int *)0xffa00020 = 0;
    *(volatile unsigned int *)0xffa0002c = 0x1201;
    *(volatile unsigned int *)0xffa00040 = 0x8201;
    while ((status = *(volatile unsigned int *)0xffa00040) != 0x8201) {
        for (count = 0; count < 0x10000; count++)
            ;
        *(volatile unsigned int *)0xffa00040 = 0x8201;
    }
}

void render_scene_pass_cycle_with_hooks(void)
{
    register RenderHook hook;
    kmEndPass(&display_render_list);
    render_scissor_flush_pending();
    kamui_render(0);
    if ((hook = render_pass_hook_begin) != 0)
        hook();
    kmEndScene(&display_state);
    if ((hook = render_pass_hook_middle) != 0)
        hook();
    kmBeginScene(&display_state);
    kmBeginPass(&display_render_list);
    render_list_counters = (unsigned int *)display_render_list;
    if ((hook = render_pass_hook_end) != 0)
        hook();
}

void render_strip_apply_preset(int index)
{
    render_strip_context->control = 0x600608;
    render_strip_context->listType = render_strip_presets[index][0];
    render_strip_context->userClip = render_strip_presets[index][1];
    render_strip_context->colorType = render_strip_presets[index][2];
    render_strip_context->alphaMode = render_strip_presets[index][3];
    render_strip_context->textureMode = render_strip_presets[index][4];
    render_strip_preset.listType = render_strip_presets[index][0];
    render_strip_preset.userClip = render_strip_presets[index][1];
    render_strip_preset.colorType = render_strip_presets[index][2];
    render_strip_preset.alphaMode = render_strip_presets[index][3];
    render_strip_preset.textureMode = render_strip_presets[index][4];
    kamui_process_vertex_render_state(render_strip_context);
}

void render_strip_set_color_type(int index)
{
    unsigned int word = render_strip_context->ispTsp;
    render_strip_context->colorType = render_strip_presets[index][2];
    word = (word & 0xfcffffff) | (render_strip_context->colorType << 24);
    render_strip_context->ispTsp = word;
}

void render_strip_set_mode_texture_bit(int mode)
{
    unsigned int word = render_strip_context->tsp;
    render_strip_context->filterMode = mode;
    word = (word & 0xffdfffff) | (render_strip_context->textureMode << 21);
    render_strip_context->tsp = word;
}

void render_strip_set_mode_alpha_bit(int mode)
{
    unsigned int word = render_strip_context->tsp;
    render_strip_context->filterMode = mode;
    word = (word & 0xffefffff) | (render_strip_context->alphaMode << 20);
    render_strip_context->tsp = word;
}

void render_strip_set_filter_mode(int index)
{
    unsigned int word = render_strip_context->tsp;
    render_strip_context->filterMode = render_strip_filter_modes[index];
    word = (word & 0xffff9fff) | (render_strip_context->filterMode << 13);
    render_strip_context->tsp = word;
}

void render_init_scene_context(RenderContext *context)
{
    context->flags = 0x03f3ffff;
    context->polygon = 0;
    context->depthCompare = 0;
    context->depthWrite = 1;
    context->texAddress = 0;
    context->cull = 0;
    context->shade = 4;
    context->userClip = 0;
    context->filter = 1;
    context->clamp = 0;
    context->flip = 0;
    context->srcBlend = 8;
    context->dstBlend = 6;
    context->srcAccum = 0;
    context->dstAccum = 0;
    context->textureMode = 2;
    context->texAddress = 0;
    context->texWidth = 0;
    context->texHeight = 0;
    context->texFlags = 0;
    context->texFormat = 0;
    context->texBase = 0;
    context->texPalette = 0;
    context->colorMode = 4;
    context->listType = 3;
    context->alpha = 0;
    context->depthBias = 0;
    context->fog = 0;
    context->diffuseR = 1.0f;
    context->diffuseG = 1.0f;
    context->diffuseB = 1.0f;
    context->diffuseA = 1.0f;
    context->offsetR = 1.0f;
    context->offsetG = 1.0f;
    context->offsetB = 1.0f;
    context->offsetA = 1.0f;
    kamui_process_vertex_render_state(context);
    kamui_pack_material_parameters(&display_render_list, context);
}

void render_init_background_context(RenderContext *context)
{
    context->flags = 0x03f3ffff;
    context->polygon = 0;
    context->depthCompare = 0;
    context->depthWrite = 0;
    context->texAddress = 0;
    context->cull = 0;
    context->shade = 4;
    context->userClip = 0;
    context->filter = 1;
    context->clamp = 0;
    context->flip = 0;
    context->srcBlend = 10;
    context->dstBlend = 11;
    context->srcAccum = 0;
    context->dstAccum = 0;
    context->textureMode = 2;
    context->texAddress = 0;
    context->texWidth = 0;
    context->texHeight = 1;
    context->texFlags = 0;
    context->texFormat = 0;
    context->texBase = 0;
    context->texPalette = 0;
    context->colorMode = 4;
    context->listType = 1;
    context->alpha = 0;
    context->depthBias = 0;
    context->fog = 0;
    context->diffuseR = 1.0f;
    context->diffuseG = 1.0f;
    context->diffuseB = 1.0f;
    context->diffuseA = 1.0f;
    context->offsetR = 1.0f;
    context->offsetG = 1.0f;
    context->offsetB = 1.0f;
    context->offsetA = 1.0f;
    kamui_process_vertex_render_state(context);
    kmSetBackGroundRenderState(context);
}

void render_refresh_background_geometry(int left, int middle, int right)
{
    kamui_display_background_plane_set(100000.0f, left, middle, right);
}

int render_default_setup_result(void)
{
    return 1;
}

void render_system_init_core(int mode, unsigned int flags, int param, int boot)
{
    render_display_vga_mode = 0;
    if (mode == 0 || mode == 21 || mode == 21 || mode == 21)
        render_display_vga_mode = 1;
    render_display_palext_mode = 0;
    if (mode == 25 || mode == 24 || mode == 26 || mode == 27)
        render_display_palext_mode = 1;
    _builtin_set_imask(14);
    if (*(int *)0xa05f689c >= 8)
        display_mode = 1;
    else
        display_mode = 0;
    _builtin_set_gbr(&render_view_state);
    render_sh4_store_queue_flush_reset();
    display_screen_info.wide = 0;
    display_screen_info.interlace = 0;
    if (flags & 0x80)
        display_screen_info.wide = 1;
    if (flags & 0x8000)
        display_screen_info.interlace = 1;
    render_display_format = display_format_table[flags & 15];
    if (boot == 1)
        kamui_startup_driver(0x10000);
    else
        kamui_startup_driver(0);
    if (render_display_palext_mode == 1)
        kamui_set_palext_callback(render_border_color_read, 0);
    kmSetDisplayMode(display_mode_table[mode].mode, render_display_format, display_screen_info.wide,
                     display_screen_info.interlace);
    display_screen_info.width = display_mode_table[mode].width;
    display_screen_info.height = display_mode_table[mode].height;
    data_0c8a6c98 = -1;
    data_0c8a6ca0 = 0;
    data_0c8a6cb0 = 0;
    tex_surface_cursor = 0;
    data_0c8a6cc4[0] = 0.0f;
    data_0c8a6cc4[1] = 0.0f;
    data_0c8a6cc4[2] = 0.0f;
    data_0c8a6cc4[3] = 0.0f;
    data_0c8a6cb4[0] = 0;
    data_0c8a6cb4[1] = 0;
    data_0c8a6cb4[2] = 0;
    data_0c8a6cb4[3] = 0;
    render_view_state.bank_scale = 1.0f;
    render_view_state.bank_count = 0;
    *(unsigned int *)0xff000038 = 12;
    *(unsigned int *)0xff00003c = 12;
    render_wait_vsync_count = param;
    render_initialize_display_state(0x200000);
    kamui_display_error_callback_set(0);
    render_system_passes_configured = 0;
    render_blend_factor_bits = 104;
    tex_copy_wait_off = 0;
    tex_copy_wait_mode = 0;
    render_pass_hook_begin = 0;
    render_pass_hook_middle = 0;
    render_pass_hook_end = 0;
    _builtin_set_imask(0);
}

void render_system_init_boot(int mode, unsigned int flags, int param)
{
    render_system_init_core(mode, flags, param, 1);
}

void render_system_init_warm(int mode, unsigned int flags, int param)
{
    render_system_init_core(mode, flags, param, 0);
}

void render_scene_param_set(unsigned int param)
{
    render_wait_vsync_count = param;
    kamui_set_wait_vsync_count(param);
}

void render_set_fog_table_color(unsigned int color)
{
    RenderColor arg;
    arg.color = color;
    kmSetFogTableColor(arg);
}
void render_set_fog_vertex_color(unsigned int color)
{
    RenderColor arg;
    arg.color = color;
    kmSetFogVertexColor(arg);
}

void render_set_fog_table(void *table)
{
    kmSetFogTable(table);
}

void render_set_fog_mode(int index)
{
    unsigned int f = render_strip_context->ispTsp;
    render_strip_context->ispTsp = render_fog_mode_bits[index] | (f & 0xE7FFFFFF);
}

void render_set_culling_value(float value)
{
    kamui_stage_culling_value(value);
}

void render_set_border_color(int color)
{
    RenderColor arg;
    arg.color = color | 0xFF000000;
    kmSetBorderColor(arg);
}

void render_snapshot_list_counters(void)
{
    int *live = (int *)render_list_counters;
    int *saved = render_list_counter_snapshot;
    int i;
    for (i = 0; i < 5; i++)
        *saved++ = *live++;
}

void render_diff_list_counters(int *delta)
{
    int *saved = render_list_counter_snapshot;
    int *live = (int *)render_list_counters;
    int i;
    for (i = 0; i < 5; i++)
        *delta++ = *live++ - *saved++;
}

void render_apply_user_clipping(int x0, int y0, int x1, int y1, register int mask)
{
    KMRECT rect;
    register int mode = 3 & (*render_user_clip_word >> 16);
    int i;
    rect.x0 = x0;
    rect.y0 = y0;
    rect.x1 = x1;
    rect.y1 = y1;
    for (i = 0; i < 5; ++i, mask >>= 1) {
        if (mask & 1)
            kmSetUserClipping(&display_render_list, mode, i, &rect);
    }
}

void render_set_clip_mode_flag(unsigned int mode)
{
    mode &= 3;
    if (mode == 1)
        mode = 0;
    render_clip_mode_bits = mode;
}

void render_set_user_clip_mode(int unused, int value)
{
    *render_user_clip_word = (value << 16) | 0x800000;
}

void render_update_display_flags(unsigned int flags)
{
    display_screen_info.wide = 0;
    if (flags & 0x80)
        display_screen_info.wide = 1;
    display_screen_info.interlace = 0;
    if (flags & 0x8000)
        display_screen_info.interlace = 1;
    kamui_set_antialias_filter_mode(display_screen_info.wide, display_screen_info.interlace);
    render_refresh_background_geometry(render_background_colors.first,
                                       render_background_colors.second,
                                       render_background_colors.third);
    render_viewport_set_rect(render_viewport_rect_x, render_viewport_rect_y,
                             render_viewport_rect_width, render_viewport_rect_height);
}

int render_get_current_scanline(void)
{
    int line;
    kmGetCurrentScanline(&line);
    return line;
}

void render_set_event0_callback(int callback)
{
    kamui_set_eor_callback(callback, 0);
}
void render_set_event5_callback(int callback)
{
    kamui_set_end_of_vertex_callback(callback, 0);
}
void render_set_event1_callback(int callback)
{
    kamui_set_vsync_callback(callback, 0);
}
void render_set_event2_callback(int callback)
{
    kamui_set_hsync_callback(callback, 0);
}
void render_set_hsync_line(int line)
{
    kmSetHSyncLine(line);
}
void render_set_event3_callback(int callback)
{
    kamui_set_tex_overflow_callback(callback, 0);
}
void render_set_event4_callback(int callback)
{
    kamui_set_strip_overrun_callback(callback, 0);
}

void render_initialize_display_state(int pitch)
{
    display_state.size = 504;
    display_state.flags = 0;
    {
        DisplayBuffers *buffers = &display_buffers;
        buffers->first = display_front_buffer;
        buffers->second = display_back_buffer;
        display_state.buffers = buffers;
    }
    display_state.count = 2;
    display_state.flags |= 0x100;
    display_state.pitch = pitch << 2;
    display_state.width = 4096;
    display_state.height = 1024;
    display_state.work = display_work;
    display_state.render_list = &display_render_list;
    display_state.depth = 2;
    display_state.vertex_buffer = 0xacc00000;
    display_state.vertex_size = 0x400000;
    display_state.pass_count = 1;
    display_state.pass[0].attr = 0;
    display_state.pass[0].percent[0] = 70.0f;
    display_state.pass[0].percent[1] = 5.0f;
    display_state.pass[0].percent[2] = 25.0f;
    display_state.pass[0].percent[3] = 0.0f;
    display_state.pass[0].percent[4] = 0.0f;
    display_state.pass[0].list = 0;
    display_phase = 3;
    display_pending = 0;
}

void render_update_display_pitch(int pitch)
{
    display_pitch = pitch << 2;
}

void render_enable_display_output(void)
{
    if (display_mode == 1) {
        display_state.pass[0].list = 0;
        display_state.flags |= 0x10u;
        display_phase = 2;
    } else {
        kamui_change_latency_model(1, 0);
    }
}

void render_disable_display_output(void)
{
    if (display_mode == 1) {
        display_state.pass[0].list = 0;
        display_state.flags &= ~0x10u;
        display_phase = 3;
    } else {
        kamui_change_latency_model(0, 0);
    }
}

void render_set_pass0_list_type(int type)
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
    if (display_mode == 1)
        display_state.pass[0].list = list;
    else
        kamui_change_latency_model(1, list);
}

void display_flags_set_bit1(void)
{
    display_state.flags |= 2;
}

void display_flags_clear_bit1(void)
{
    display_state.flags &= ~2;
}

void render_scene_param_clear(void)
{
    render_wait_vsync_count = 0;
}

void kamui_display_param_store_default(void)
{
    kamui_display_param_store(10, 10);
}

void render_set_display_pending(int pending)
{
    display_pending = pending;
}

void render_set_vertex_buffer_base(unsigned int buffer)
{
    if (display_mode == 1)
        display_state.vertex_buffer = buffer | 0xa0000000;
}

int render_configure_system_passes(int a, int b, int c, int d)
{
    int e;
    int total;
    int result;
    int mask;
    unsigned int i;
    DisplayState *cfg = &display_state;

    e = display_pending;
    if (display_phase == 3) {
        total = a + b + c + d;
        total += e;
        total += total;
    } else if (cfg->pass->list == 0) {
        total = b + c + d + e;
    } else if (cfg->pass->list == 2) {
        total = a + b;
        total += d;
        total += e;
    } else if (cfg->pass->list == 4) {
        total = a + b + c + d;
    }
    cfg->vertex_size = total * 4;
    if (display_phase == 3) {
        total /= 2;
        cfg->pass->percent[0] = (float)a * 100.0f / (float)total;
        cfg->pass->percent[1] = (float)b * 100.0f / (float)total;
        cfg->pass->percent[2] = (float)c * 100.0f / (float)total;
        cfg->pass->percent[3] = (float)d * 100.0f / (float)total;
        cfg->pass->percent[4] = (float)e * 100.0f / (float)total;
    } else if (cfg->pass->list == 0) {
        cfg->pass->percent[0] = 0.0f;
        cfg->pass->percent[1] = (float)b * 100.0f / (float)total;
        cfg->pass->percent[2] = (float)c * 100.0f / (float)total;
        cfg->pass->percent[3] = (float)d * 100.0f / (float)total;
        cfg->pass->percent[4] = (float)e * 100.0f / (float)total;
    } else if (cfg->pass->list == 2) {
        cfg->pass->percent[0] = (float)a * 100.0f / (float)total;
        cfg->pass->percent[1] = (float)b * 100.0f / (float)total;
        cfg->pass->percent[2] = 0.0f;
        cfg->pass->percent[3] = (float)d * 100.0f / (float)total;
        cfg->pass->percent[4] = (float)e * 100.0f / (float)total;
    } else if (cfg->pass->list == 4) {
        cfg->pass->percent[0] = (float)a * 100.0f / (float)total;
        cfg->pass->percent[1] = (float)b * 100.0f / (float)total;
        cfg->pass->percent[2] = (float)c * 100.0f / (float)total;
        cfg->pass->percent[3] = (float)d * 100.0f / (float)total;
        cfg->pass->percent[4] = 0.0f;
    }
    if (tex_copy_wait_off) {
        DisplayState *ds = &display_state;

        if (display_phase == 3) {
            for (i = 1; i < ds->pass_count; i++) {
                ds->pass[i].percent[0] = ds->pass->percent[0];
                ds->pass[i].percent[1] = ds->pass->percent[1];
                ds->pass[i].percent[2] = ds->pass->percent[2];
                ds->pass[i].percent[3] = ds->pass->percent[3];
                ds->pass[i].percent[4] = ds->pass->percent[4];
            }
        } else {
            mask = 0;
            for (i = 0; i < ds->pass_count; i++) {
                if (ds->pass[i].list == 0) {
                    total = b + c + d + e;
                    ds->pass[i].percent[0] = 0.0f;
                    ds->pass[i].percent[1] = (float)b * 100.0f / (float)total;
                    ds->pass[i].percent[2] = (float)c * 100.0f / (float)total;
                    ds->pass[i].percent[3] = (float)d * 100.0f / (float)total;
                    ds->pass[i].percent[4] = (float)e * 100.0f / (float)total;
                    mask |= 1;
                } else if (ds->pass[i].list == 2) {
                    mask |= 0x10;
                    total = a + b + d + e;
                    ds->pass[i].percent[0] = (float)a * 100.0f / (float)total;
                    ds->pass[i].percent[1] = (float)b * 100.0f / (float)total;
                    ds->pass[i].percent[2] = 0.0f;
                    ds->pass[i].percent[3] = (float)d * 100.0f / (float)total;
                    ds->pass[i].percent[4] = (float)e * 100.0f / (float)total;
                } else if (ds->pass[i].list == 4) {
                    mask |= 0x100;
                    total = a + b + c + d;
                    ds->pass[i].percent[0] = (float)a * 100.0f / (float)total;
                    ds->pass[i].percent[1] = (float)b * 100.0f / (float)total;
                    ds->pass[i].percent[2] = (float)c * 100.0f / (float)total;
                    ds->pass[i].percent[3] = (float)d * 100.0f / (float)total;
                    ds->pass[i].percent[4] = 0.0f;
                }
            }
            if (mask == 1 || mask == 0x10 || mask == 0x100)
                ds->vertex_size = total * 4;
            else
                ds->vertex_size = (a + b + c + d + e) * 4;
        }
    }
    result = kmSetSystemConfiguration(&display_state);
    if (result)
        _builtin_trapa(65);
    *render_user_clip_word = 0x800000;
    if (!render_system_passes_configured) {
        texture_default_surface_create();
        render_system_passes_configured = 1;
    }
    return result;
}

int render_begin_display_pipeline(int a, int b, int c, int d)
{
    int vertical = 0;
    int result;
    int height;
    RenderContext *scene;

    if (display_mode == 1)
        result = render_configure_system_passes(a, b, c, d);
    else
        result = render_default_setup_result();
    render_init_background_context(&render_background_context);
    render_init_scene_context(scene = &render_scene_context);
    render_strip_context = (RenderStrip *)scene;
    render_display_vertical = vertical;
    if (vertical) {
        height = display_screen_info.height;
        if (display_screen_info.interlace == 1) {
            height += height;
            if (height > 480)
                height = 480;
        }
        render_viewport_set_rect(0.0f, 0.0f, display_screen_info.width, height);
    } else {
        render_viewport_set_rect(0.0f, 0.0f, display_screen_info.width, display_screen_info.height);
    }
    kamui_stage_culling_value(0.02f);
    *(unsigned int *)0xff000038 = 12;
    *(unsigned int *)0xff00003c = 12;
    kamui_set_wait_vsync_count(render_wait_vsync_count);
    if (!tex_copy_wait_off) {
        kmBeginScene(&display_state);
        kmBeginPass(&display_render_list);
        render_list_counters = (unsigned int *)display_render_list;
    }
    return result;
}

void render_display_flags_clear_bit20(void)
{
    display_state.flags &= ~0x100000;
}

void render_display_flags_set_bit20(void)
{
    display_state.flags |= 0x100000;
}

void timer_initialize_default_tmu(void)
{
    int control;
    _builtin_set_imask(14);
    control = *(signed char *)0xffd80004;
    *(signed char *)0xffd80004 = control & -2;
    *(unsigned char *)0xffd80000 = 1;
    *(unsigned short *)0xffd80010 = 2;
    *(unsigned int *)0xffd80008 = ~0U;
    *(unsigned int *)0xffd8000c = ~0U;
    *(unsigned char *)0xffd80004 = control | 1;
    timer_ticks_per_unit = 1.28f;
    _builtin_set_imask(0);
    timer_kamui_metrics_record.flags = 30;
}


void timer_initialize_prescaled_tmu(int mode)
{
    int control;
    _builtin_set_imask(14);
    if (mode < 0 || mode > 4)
        mode = 2;
    control = *(signed char *)0xffd80004;
    *(signed char *)0xffd80004 = control & -2;
    *(unsigned char *)0xffd80000 = 1;
    *(unsigned short *)0xffd80010 = mode;
    *(unsigned int *)0xffd80008 = ~0U;
    *(unsigned int *)0xffd8000c = ~0U;
    *(unsigned char *)0xffd80004 = control | 1;
    timer_ticks_per_unit = timer_mode_tick_scales[mode];
    _builtin_set_imask(0);
    timer_kamui_metrics_record.flags = 14;
}

void timer_refresh_kamui_metrics(void)
{
    kmGetSystemMetrics(&timer_kamui_metrics_record);
}

int timer_read_kamui_counter(void)
{
    return timer_kamui_counters[0];
}
int timer_read_kamui_load(void)
{
    return timer_kamui_load_history[0];
}
int timer_read_kamui_memory_c(void)
{
    return timer_kamui_memory_c;
}
int timer_read_kamui_memory_a(void)
{
    return timer_kamui_memory_a;
}

#define FRAME_AREA display_screen_info
#define DISPLAY_INDEX (*(int *)display_buffer_index)
#define DISPLAY_BUFFERS display_buffer_list
#define DISPLAY_FORMAT render_display_format

void vram_framebuffer_copy_full(unsigned int *dst)
{
    unsigned int *out = dst;
    int width = FRAME_AREA.width;
    if (DISPLAY_INDEX >= 0) {
        unsigned int *src = (unsigned int *)(DISPLAY_BUFFERS[DISPLAY_INDEX]->vram + 0xa5000000);
        int format;
        int x, y;
        format = DISPLAY_FORMAT;
        if (format <= 3) {
            width += width;
        } else if (format <= 4) {
            width = width * 3;
        } else if (format <= 5) {
            width <<= 2;
        } else {
            while (1) {
            }
        }
        width /= 4;
        for (y = 0; y < FRAME_AREA.height; ++y) {
            for (x = 0; x < width; ++x)
                *out++ = *src++;
        }
    }
}

void vram_framebuffer_copy_thumb(unsigned short *dst)
{
    unsigned short *out = dst;
    int width = FRAME_AREA.width;
    if (DISPLAY_INDEX >= 0) {
        unsigned short *src = (unsigned short *)(DISPLAY_BUFFERS[DISPLAY_INDEX]->vram + 0xa5000000);
        int format;
        int x, y;
        if ((format = DISPLAY_FORMAT) <= 3) {
            width *= 2;
        } else if (format <= 4) {
            width = width * 3;
        } else if (format <= 5) {
            width *= 4;
        } else {
            for (;;) {
            }
        }
        width /= 2;
        out += 2048;
        for (y = 0; y < FRAME_AREA.height; y += 5) {
            for (x = 0; x < width; x += 5) {
                *out++ = *src;
                src += 5;
            }
            src += 2560;
        }
    }
}

int tmu0_counter_read(void)
{
    return (*(int *)0xFFD8000C);
}
int tmu0_ticks_to_units(int a4)
{
    return (int)((float)a4 * timer_ticks_per_unit);
}
int timer_counter_difference(int start, int current)
{
    return start - current;
}
void tmu0_stopwatch_start(void)
{
    tmu0_stopwatch_start_ticks = tmu0_counter_read();
}
int tmu0_stopwatch_elapsed(void)
{
    int t0 = tmu0_counter_read();
    int t2 = timer_counter_difference(tmu0_stopwatch_start_ticks, t0);
    return tmu0_ticks_to_units(t2);
}
void tmu0_stopwatch_sample_discard(void)
{
    int t0 = tmu0_counter_read();
    int t2 = timer_counter_difference(tmu0_stopwatch_start_ticks, t0);
    (void)(tmu0_ticks_to_units(t2));
}
void kamui_stage_render_pair_wrap(int first, int second)
{
    RenderWord a, b;
    a.value = first;
    b.value = second;
    kamui_stage_render_register_pair(a, b);
}
void kamui_pack_display_mode_bits(unsigned int first, unsigned int second)
{
    render_blend_factor_bits = ((~first & 7u) << 5) + ((~second & 7u) << 2);
}

void kamui_display_error_border_trap(int mode)
{
    RenderColor color;

    switch (mode) {
    case 1:
        color.color = 0xff0000ff;
        break;
    case 2:
        color.color = 0xffff0000;
        break;
    case 3:
        color.color = 0xff00ff00;
        break;
    case 4:
        color.color = 0xffff00ff;
        break;
    }
    if (mode != 3) {
        kmSetBorderColor(color);
        _builtin_set_cr(_builtin_get_cr() & 0xefffff0f);
        switch (mode) {
        case 1:
            _builtin_trapa(48);
        case 2:
            _builtin_trapa(49);
        case 3:
            _builtin_trapa(50);
        case 4:
            _builtin_trapa(51);
        }
    }
}

void kamui_display_error_noop(void)
{
}

void kamui_display_error_callback_set(int on)
{
    if (!on) {
        kamui_set_fatal_error_callback(kamui_display_error_border_trap, 0);
    } else {
        kamui_set_fatal_error_callback((void (*)(int))kamui_display_error_noop, 0);
    }
}

void kamui_display_pass0_attr_enable(void)
{
    display_state.pass[0].attr |= 0xa0;
}

void kamui_display_fb_reg_write(unsigned int value)
{
    *(unsigned int *)0xa05f811c = value;
}

unsigned int display_vertex_size_get(void)
{
    return (display_state.vertex_size << 2) >> 2;
}

unsigned int kamui_display_status_hi_get(void)
{
    return kamui_display_status_hi;
}

unsigned int kamui_display_status_lo_get(void)
{
    return kamui_display_status_lo;
}

void kamui_display_param_store_wrap(int a, unsigned int b)
{
    kamui_display_param_store(a, b);
}

void kamui_display_render_list_flush(void)
{
    kamui_discard_vertex_buffer(&display_render_list);
}

void kamui_display_background_plane_set(float depth, int first, int second, int third)
{
    BackVertex vertex[3];
    void *plane[3];
    float z;
    short w;
    DisplayScreenInfo *scr;
    z = 1.0f / depth;
    render_background_colors.first = first;
    render_background_colors.second = second;
    render_background_colors.third = third;
    vertex[0].ctrl = 0xe0000000;
    vertex[0].x = 0.0f;
    vertex[0].y = 0.0f;
    vertex[0].z = z;
    vertex[0].base = first;
    vertex[0].offset = first;
    vertex[1].ctrl = 0xe0000000;
    scr = &display_screen_info;
    w = scr->width;
    if (scr->interlace) {
        vertex[1].x = (float)(w * 2);
    } else {
        vertex[1].x = (float)w;
    }
    vertex[1].y = 0.0f;
    vertex[1].z = z;
    vertex[1].base = second;
    vertex[1].offset = second;
    vertex[2].ctrl = 0xf0000000;
    vertex[2].x = 0.0f;
    vertex[2].y = scr->height;
    vertex[2].z = z;
    vertex[2].base = third;
    vertex[2].offset = third;
    plane[0] = &vertex[0];
    plane[1] = &vertex[1];
    plane[2] = &vertex[2];
    kmSetBackGroundPlane(plane, 0, 32);
}

int display_mode_is_one(int mode)
{
    if (mode == 1)
        return mode;
    return mode;
}

int kamui_display_mode_configure(int mode, unsigned int flags)
{
    int vertical = 0;
    unsigned int format;
    int height;

    render_display_vga_mode = 0;
    if (mode == 0 || mode == 21 || mode == 21 || mode == 21)
        render_display_vga_mode = 1;
    render_display_palext_mode = 0;
    if (mode == 25 || mode == 24 || mode == 26 || mode == 27)
        render_display_palext_mode = 1;
    if (!tex_copy_wait_off) {
        kamui_display_pass_end();
        kamui_display_render_flip(0);
        kamui_display_scene_end();
    }
    display_screen_info.wide = 0;
    display_screen_info.interlace = 0;
    if (flags & 0x80)
        display_screen_info.wide = 1;
    if (flags & 0x8000)
        display_screen_info.interlace = 1;
    format = display_format_table[flags & 15];
    if (render_display_palext_mode == 1)
        kamui_set_palext_callback(render_border_color_read, 0);
    kmSetDisplayMode(display_mode_table[mode].mode, format, display_screen_info.wide,
                     display_screen_info.interlace);
    display_screen_info.width = display_mode_table[mode].width;
    display_screen_info.height = display_mode_table[mode].height;
    format = kmSetSystemConfiguration(&display_state);
    texture_default_surface_create();
    render_system_passes_configured = 1;
    render_refresh_background_geometry(render_background_colors.first,
                                       render_background_colors.second,
                                       render_background_colors.third);
    if (vertical) {
        height = display_screen_info.height;
        if (display_screen_info.interlace == 1) {
            height += height;
            if (height > 480)
                height = 480;
        }
        render_viewport_set_rect(0.0f, 0.0f, display_screen_info.width, height);
    } else {
        render_viewport_set_rect(0.0f, 0.0f, display_screen_info.width, display_screen_info.height);
    }
    if (!tex_copy_wait_off) {
        kamui_display_scene_begin();
        kamui_display_pass_begin();
    }
    return format;
}

void kamui_display_param_store(int a, unsigned int b)
{
    kamui_display_param = b;
}

int kamui_display_pass_buffer_layout(unsigned int index, int a, int b, int c, int d, int e)
{
    int total, result;
    unsigned int prev;

    if (display_phase == 3) {
        total = a + b + c + d;
        total += e;
        total = total + total;
    } else if (display_state.pass[index].list == 0) {
        total = b + c + d + e;
    } else if (display_state.pass[index].list == 2) {
        total = a + b;
        total += d;
        total += e;
    } else if (display_state.pass[index].list == 4) {
        total = a + b + c + d;
    }
    result = total;
    display_state.pass[index].size = result * 4;
    prev = index;
    if (prev == 0) {
        display_state.pass[index].buffer = display_state.vertex_buffer;
    } else {
        display_state.pass[index].buffer =
            display_state.pass[prev - 1].buffer + display_state.pass[prev - 1].size;
    }
    if (display_phase == 3) {
        display_state.pass[index].percent[0] = (float)a * 100.0f / (float)(total / 2);
        display_state.pass[index].percent[1] = (float)b * 100.0f / (float)(total / 2);
        display_state.pass[index].percent[2] = (float)c * 100.0f / (float)(total / 2);
        display_state.pass[index].percent[3] = (float)d * 100.0f / (float)(total / 2);
        display_state.pass[index].percent[4] = (float)e * 100.0f / (float)(total / 2);
    } else {
        if (display_state.pass[index].list == 0) {
            display_state.pass[index].percent[0] = 0.0f;
            display_state.pass[index].percent[1] = (float)b * 100.0f / (float)total;
            display_state.pass[index].percent[2] = (float)c * 100.0f / (float)total;
            display_state.pass[index].percent[3] = (float)d * 100.0f / (float)total;
            display_state.pass[index].percent[4] = (float)e * 100.0f / (float)total;
        } else if (display_state.pass[index].list == 2) {
            display_state.pass[index].percent[0] = (float)a * 100.0f / (float)total;
            display_state.pass[index].percent[1] = (float)b * 100.0f / (float)total;
            display_state.pass[index].percent[2] = 0.0f;
            display_state.pass[index].percent[3] = (float)d * 100.0f / (float)total;
            display_state.pass[index].percent[4] = (float)e * 100.0f / (float)total;
        } else if (display_state.pass[index].list == 4) {
            display_state.pass[index].percent[0] = (float)a * 100.0f / (float)total;
            display_state.pass[index].percent[1] = (float)b * 100.0f / (float)total;
            display_state.pass[index].percent[2] = (float)c * 100.0f / (float)total;
            display_state.pass[index].percent[3] = (float)d * 100.0f / (float)total;
            display_state.pass[index].percent[4] = 0.0f;
        }
    }
    return result;
}

void kamui_display_passes_reset(int count)
{
    DisplayState *ds = &display_state;
    int i;

    render_enable_display_output();
    tex_copy_wait_off = 1;
    ds->pass_count = count;
    for (i = 0; i < count; i++) {
        ds->pass[i].list = 0;
        ds->pass[i].attr = 0;
    }
}

int kamui_display_pass_budget_commit(unsigned int index, int a, int b, int c, int d, int e)
{
    int vertical = 0;
    unsigned int j;
    int result;
    int height;
    PassBudget *budget;
    RenderContext *scene;

    budget = &kamui_pass_budgets[index];
    budget->a = a;
    budget->b = b;
    budget->c = c;
    budget->d = d;
    budget->e = e;
    if (index >= display_state.pass_count - 1) {
        {
            DisplayState *cfg = &display_state;
            cfg->flags |= 0x40;
        }
        for (j = vertical; j < display_state.pass_count; j++) {
            budget = &kamui_pass_budgets[j];
            kamui_display_pass_buffer_layout(j, budget->a, budget->b, budget->c, budget->d,
                                             budget->e);
        }
        result = kmSetSystemConfiguration(&display_state);
        if (result)
            _builtin_trapa(65);
        *render_user_clip_word = 0x800000;
        if (!render_system_passes_configured) {
            texture_default_surface_create();
            render_system_passes_configured = 1;
        }
        render_init_background_context(&render_background_context);
        render_init_scene_context(scene = &render_scene_context);
        render_strip_context = (RenderStrip *)scene;
        render_display_vertical = vertical;
        if (vertical) {
            height = display_screen_info.height;
            if (display_screen_info.interlace == 1) {
                height += height;
                if (height > 480)
                    height = 480;
            }
            render_viewport_set_rect(0.0f, 0.0f, display_screen_info.width, height);
        } else {
            render_viewport_set_rect(0.0f, 0.0f, display_screen_info.width,
                                     display_screen_info.height);
        }
        kamui_stage_culling_value(0.02f);
        *(unsigned int *)0xff000038 = 12;
        *(unsigned int *)0xff00003c = 12;
        kamui_set_wait_vsync_count(render_wait_vsync_count);
        return result;
    }
    return 0;
}

int kamui_display_scene_begin(void)
{
    tex_copy_wait_mode = 1;
    kmBeginScene(&display_state);
    return 0;
}

int kamui_display_scene_end(void)
{
    kmEndScene(&display_state);
    return 0;
}

int kamui_display_pass_begin(void)
{
    kmBeginPass(&display_render_list);
    render_list_counters = (unsigned int *)display_render_list;
    return 0;
}

int kamui_display_pass_end(void)
{
    kmEndPass(&display_render_list);
    return 0;
}

int kamui_display_render_flip(int mode)
{
    register int right;
    register int bottom;
    int left, top, x, y;
    register DisplayScreenInfo *scr;
    int w;
    register int h;
    register int z;

    z = 0;
    if (render_clip_dirty != z || render_clip_dirty_prev != z) {
        left = render_clip_tile_left;
        x = render_clip_tile_right;
        top = render_clip_tile_top;
        y = render_clip_tile_bottom;
        scr = &display_screen_info;
        w = scr->width;
        h = scr->height;
        if (scr->interlace) {
            right = ((w + 15) >> 4) - 1;
            if (h * 2 <= 480)
                bottom = ((h + 15) >> 4) - 1;
            else
                bottom = ((h + 31) >> 5) - 1;
        } else {
            right = ((w + 31) >> 5) - 1;
            bottom = ((h + 31) >> 5) - 1;
        }
        if (render_clip_dirty)
            render_clip_dirty_prev = 1;
        else
            render_clip_dirty_prev = z;
        render_clip_applied_left = left;
        render_clip_applied_right = x;
        render_clip_applied_top = top;
        render_clip_applied_bottom = y;
        if (x > right)
            x = right;
        if (y >= bottom)
            y = bottom;
        kamui_set_region_clipping(left, top, x, y);
        render_scissor_flush_pending();
        if (mode == 1)
            render_flip_rect_result = kamui_render_rect(0);
        else
            render_flip_rect_result = kamui_render_rect(1);
        render_clip_dirty = z;
    } else {
        if (mode == 1)
            kamui_render(0);
        else
            kamui_render(1);
        render_flip_rect_result = -1;
    }
    return tex_copy_wait_mode = z;
}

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
    if (mode == 1)
        return mode;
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
