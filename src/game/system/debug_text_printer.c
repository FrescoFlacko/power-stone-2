/* @unit 0c179fe0-0c17a5dc @fill 00:0009 -align16 -macsave=1 */
#include "ps2_render_display.h"
/* Debug text printer: glyph table, cursor, and packed sprite packets. */
typedef char *va_list;
#define va_start(ap, param)                                                     \
    ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u              \
                 ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) \
                 : (char *)&(param) + sizeof(param)))

extern void _builtin_prefetch(void *);
extern int kamui_create_texture_surface(int, int, int, int);
extern int kmLoadTexture(int, int);
extern int vsprintf(char *, const char *, va_list);

extern int debug_text_rotated;
extern float debug_text_inverse_depth;
extern int debug_text_font_texture;
extern float render_viewport_width;
extern float render_viewport_origin_x;
extern float render_viewport_origin_y;
extern unsigned int *render_list_counters;

extern unsigned int debug_text_flags;
extern int debug_text_cursor_x;
extern int debug_text_cursor_y;
extern int debug_text_char_width;
extern int debug_text_char_height;
extern int debug_text_margin;
extern short debug_text_glyph_size;
extern int debug_text_id;
extern float debug_text_z_near;
extern float debug_text_z_far;
extern float debug_text_uv_scale;
typedef struct {
    unsigned int control, mode, param, texture, color, rotation;
} TextHeader;
typedef struct {
    unsigned int unused0[2];
    unsigned int format;
    unsigned int unused1[3];
    unsigned int address;
    unsigned int stride;
} TextSurface;
extern TextHeader debug_text_header;
extern unsigned int debug_text_color;
extern TextSurface debug_text_font_surface;
extern short debug_text_uv_table[];
extern char debug_text_buffer[];
extern DisplayScreenInfo display_screen_info;
#define FLAGS debug_text_flags
#define CURSOR_X debug_text_cursor_x
#define CURSOR_Y debug_text_cursor_y
#define CHAR_W debug_text_char_width
#define CHAR_H debug_text_char_height
#define MARGIN debug_text_margin
#define GLYPH_SIZE debug_text_glyph_size
#define TEXT_ID debug_text_id
#define TEXT_Z0 debug_text_z_near
#define TEXT_Z1 debug_text_z_far
#define UV_SCALE debug_text_uv_scale
#define HEADER debug_text_header
#define SURFACE debug_text_font_surface
#define UV_TABLE debug_text_uv_table
#define SCREEN_H display_screen_info.width
#define TEXT_BUFFER debug_text_buffer

void debug_text_reset_header(void);
unsigned int *debug_text_emit_glyph_packet(int x, int y, signed char glyph, unsigned int *packet);
void debug_text_draw_string(signed char *text);

void debug_text_set_font_texture(int texture)
{
    debug_text_font_texture = texture;
}

void debug_text_set_depth(float depth)
{
    debug_text_inverse_depth = 1.0f / depth;
}

void debug_text_set_blend_mode(int mode)
{
    HEADER.control &= 0xfffcffff;
    HEADER.control |= mode << 16;
}

void debug_text_init(void)
{
    int i;
    float f;
    CURSOR_X = 0;
    CURSOR_Y = 0;
    MARGIN = 0;
    TEXT_ID = -1;
    GLYPH_SIZE = 8;
    CHAR_W = 8;
    CHAR_H = 8;
    FLAGS = 0;
    TEXT_Z0 = 0.0f;
    TEXT_Z1 = 1.0f;
    UV_SCALE = 0.0078125f;
    for (i = 0; i < 257; i++) {
        f = (float)i * UV_SCALE;
        UV_TABLE[i] = ((short *)&f)[1];
    }
    kamui_create_texture_surface((int)&debug_text_font_surface, 8, 0x400, 0x902);
    kmLoadTexture((int)&debug_text_font_surface, debug_text_font_texture);
    debug_text_reset_header();
}

void debug_text_set_rotated(int rotated)
{
    debug_text_rotated = rotated;
}

void debug_text_set_list_type(int mode)
{
    HEADER.rotation = mode;
    HEADER.control &= 0xf8ffffff;
    HEADER.param &= 0x03ffffff;
    if (mode) {
        HEADER.param |= 0x20000000;
    } else {
        HEADER.control |= 0x02000000;
        HEADER.param |= 0x94000000;
    }
}

void debug_text_update_texture_word(void)
{
    TextHeader *h = &HEADER;
    h->texture = ((SURFACE.address | SURFACE.format) & 0xff800000) | (SURFACE.stride >> 3);
}

void debug_text_reset_header(void)
{
    HEADER.control = 0xa2000009;
    HEADER.mode = 0x80000000;
    HEADER.param = 0x949004c7;
    debug_text_update_texture_word();
    HEADER.color = -1;
    HEADER.rotation = 0;
}

unsigned int *debug_text_emit_glyph_packet(int x, int y, signed char glyph, unsigned int *packet)
{
    float depth = debug_text_inverse_depth;
    float x0, y0, x1, y1;
    int u, v, t;
    if (!debug_text_rotated) {
        x1 = (x0 = (float)x) + (float)CHAR_W;
        y1 = (y0 = (float)y) + (float)CHAR_H;
        u = UV_TABLE[glyph];
        v = (&UV_TABLE[glyph])[1];
        packet[0] = 0xf0000000;
        ((float *)packet)[1] = x0;
        ((float *)packet)[2] = y0;
        ((float *)packet)[3] = depth;
        ((float *)packet)[4] = x1;
        ((float *)packet)[5] = y0;
        ((float *)packet)[6] = depth;
        ((float *)packet)[7] = x1;
        _builtin_prefetch(packet);
        packet += 8;
        ((float *)packet)[0] = y1;
        ((float *)packet)[1] = depth;
        ((float *)packet)[2] = x0;
        ((float *)packet)[3] = y1;
        packet[4] = (glyph << 24) | (glyph << 16) | (glyph << 8) | glyph;
        packet[5] = u;
        packet[6] = u | 0x3f800000;
        packet[7] = v | 0x3f800000;
    } else {
        t = x;
        x = -y - CHAR_H + SCREEN_H;
        y = t;
        y0 = (x0 = (float)x) + (float)CHAR_H;
        y1 = (x1 = (float)y) + (float)CHAR_W;
        u = UV_TABLE[glyph];
        v = (&UV_TABLE[glyph])[1];
        packet[0] = 0xf0000000;
        ((float *)packet)[1] = x0;
        ((float *)packet)[2] = x1;
        ((float *)packet)[3] = depth;
        ((float *)packet)[4] = y0;
        ((float *)packet)[5] = x1;
        ((float *)packet)[6] = depth;
        ((float *)packet)[7] = y0;
        _builtin_prefetch(packet);
        packet += 8;
        ((float *)packet)[0] = y1;
        ((float *)packet)[1] = depth;
        ((float *)packet)[2] = x0;
        ((float *)packet)[3] = y1;
        packet[4] = (glyph << 24) | (glyph << 16) | (glyph << 8) | glyph;
        packet[5] = v;
        packet[6] = u;
        packet[7] = u | 0x3f800000;
    }
    _builtin_prefetch(packet);
    packet += 8;
    return packet;
}
void debug_text_enable_margin_wrap(void)
{
    FLAGS |= 1;
}

void debug_print_clear_wrap(void)
{
    FLAGS &= ~1;
}

void debug_text_set_char_size(int width, int height)
{
    CHAR_W = width;
    CHAR_H = height;
}

void debug_text_draw_string(signed char *text)
{
    unsigned int slot = HEADER.rotation ? 0 : 2;
    unsigned int address = render_list_counters[slot];
    unsigned int *packet;
    int x = CURSOR_X, y = CURSOR_Y, origin = FLAGS & 1;
    *(unsigned int *)0xff00003c = *(unsigned int *)0xff000038 = address >> 24;
    packet = (unsigned int *)((address & 0x03ffffff) | 0xe0000000);
    packet[0] = HEADER.control;
    packet[1] = HEADER.mode;
    packet[2] = HEADER.param;
    packet[3] = HEADER.texture;
    packet[4] = HEADER.color;
    _builtin_prefetch(packet);
    packet += 8;
    while (*text) {
        if (*text != ' ') {
            if (*text == '\n') {
                x = 0;
                if (origin)
                    x = MARGIN;
                y += CHAR_H;
                text++;
                continue;
            } else if (*text == '\r') {
                x = 0;
                if (origin)
                    x = MARGIN;
                text++;
                continue;
            }
            packet = debug_text_emit_glyph_packet(x, y, *text, packet);
        }
        x += CHAR_W;
        text++;
    }
    CURSOR_X = x;
    CURSOR_Y = y;
    render_list_counters[slot] =
        (render_list_counters[slot] & 0xfc000000) | ((unsigned int)packet & 0x03ffffff);
}

void debug_text_set_cursor(int column, int row)
{
    if (!debug_text_rotated) {
        MARGIN = CURSOR_X = (int)((float)(column * CHAR_W) + render_viewport_origin_x);
        CURSOR_Y = (int)((float)(row * CHAR_H) + render_viewport_origin_y);
    } else {
        MARGIN = CURSOR_X = (int)((float)(column * CHAR_W) + render_viewport_origin_y);
        CURSOR_Y = (int)((float)(row * CHAR_H + SCREEN_H) - render_viewport_origin_x -
                         render_viewport_width);
    }
}

void debug_text_set_color(int color)
{
    debug_text_color = color;
}

int debug_text_printf(const char *format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    vsprintf(TEXT_BUFFER, format, arguments);
    debug_text_draw_string((signed char *)TEXT_BUFFER);
    return 0;
}
