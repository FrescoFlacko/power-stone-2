/* @unit 0c02ec70-0c02f874 @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_text.h"
typedef char *va_list;
#define va_start(ap, param)                                                     \
    ((ap) = ((unsigned int)((char *)&(param) + sizeof(param)) % 4u              \
                 ? (char *)&(param) + sizeof(param) + (4u - sizeof(param) % 4u) \
                 : (char *)&(param) + sizeof(param)))


typedef struct {
    unsigned char width;
    unsigned char height;
} FontInfo;
typedef TextGlyphTexture TextureEntry;
typedef TextSprite Sprite;
typedef TextBankLine TextLine;


extern TextBank text_banks[2];
extern int text_banks_ready;
extern signed char text_bank_index;
extern unsigned char *text_glyph_buffer;
extern unsigned char text_glyph_storage[];

extern int shinobi_bt_font_get(int);
extern int shinobi_bt_font_check_semaphore(void);
extern void shinobi_bt_font_clear_semaphore(void);
extern void syBtFntGetInfo(short, short, FontInfo *);
extern int syBtFntGetAddr(short, short);
extern void texture_set_slot_base(int);
extern int texture_slot_load_data(int, void *);
extern int sprite_texture_load_list(void *, int);
extern int sprite_texture_release_list(void *, int);
extern int sprite_submit_quad(void *);
extern int vsprintf(char *, const char *, va_list);

int text_glyph_render_bitmap(unsigned char *bits, short font, short code, short color);
int text_bank_layout_begin(void);
int text_bank_layout_continue(void);

void text_bank_init_all(void)
{
    int k;
    TextBank *b;
    int i;
    unsigned int j;
    int *ready;

    if (!*(ready = &text_banks_ready)) {
        *ready = 1;
        text_bank_index = 0;
        text_glyph_buffer = (unsigned char *)(((unsigned int)text_glyph_storage & ~31) + 32);
    }
    for (k = 0; k < 2; k++) {
        b = &text_banks[k];
        b->font = shinobi_bt_font_get(0);
        for (i = 0; i < 2048; i++)
            text_glyph_buffer[i] = 0;
        for (j = 0; j < 1008; j += 16) {
            ((TextureEntry *)((unsigned int)b->sub.tex + j))->width = 32;
            ((TextureEntry *)((unsigned int)b->sub.tex + j))->height = 32;
            ((TextureEntry *)((unsigned int)b->sub.tex + j))->type = 0x902;
            ((TextureEntry *)((unsigned int)b->sub.tex + j))->data = text_glyph_buffer;
            ((TextureEntry *)((unsigned int)b->sub.tex + j))->remap = 0;
        }
        ((TextureEntry *)((unsigned int)b->sub.tex + 1008))->width = -1;
        ((TextureEntry *)((unsigned int)b->sub.tex + 1008))->height = -1;
        ((TextureEntry *)((unsigned int)b->sub.tex + 1008))->type = -1;
        ((TextureEntry *)((unsigned int)b->sub.tex + 1008))->data = (void *)-1;
        ((TextureEntry *)((unsigned int)b->sub.tex + 1008))->remap = -1;
        texture_set_slot_base(1000 + k * 64);
        sprite_texture_load_list(b->sub.tex, 0);
        b->slot = 1000 + k * 64;
        b->sprite.texture = 1000 + k * 64;
        b->sprite.y = b->sprite.x = 0.0f;
        b->sprite.scale_y = b->sprite.scale_x = b->sprite.z = 1.0f;
        b->sprite.u0 = 0.0f;
        b->sprite.u1 = 1.0f;
        b->sprite.v0 = 1.0f;
        b->sprite.v1 = 0.0f;
        b->sprite.angle = 0;
        b->sprite.alpha = 1.0f;
        b->sprite.list = -1;
        b->sprite.flags = 5;
        for (i = 0; i < 64; i++)
            b->delay[i] = 0;
        b->event = -1;
        b->line = -1;
        for (i = 0; i < 32; i++)
            b->line_end[i] = 0;
        b->state = 1;
        b->flag5 = 0;
        b->flag6 = 0;
        b->flag7 = 0;
        b->hidden = 0;
        b->paused = 0;
        b->held = 0;
        b->chars = 0;
        b->lines = 0;
        b->glyphs = 0;
        b->shown = 0;
        b->timer = 0;
        b->skip = 0;
    }
}


void text_bank_reset_current(void)
{
    TextBank *b = &text_banks[text_bank_index];
    int i;

    for (i = 0; i < 64; i++)
        b->delay[i] = 0;
    b->event = -1;
    b->line = -1;
    for (i = 0; i < 32; i++)
        b->line_end[i] = 0;
    b->state = 1;
    b->flag5 = 0;
    b->flag6 = 0;
    b->flag7 = 0;
    b->chars = 0;
    b->lines = 0;
    b->glyphs = 0;
    b->shown = 0;
    b->timer = 0;
    b->skip = 0;
    b->group = 0;
    b->offset = 0;
}

void text_glyph_plot_pixel(char *buffer, int x, int y, unsigned short color, short on)
{
    if (on) {
        *(unsigned short *)(buffer + ((y * 32 + x) << 1)) = color;
        *(unsigned short *)(buffer + ((y * 32 + x + 1) << 1)) = color;
        if (*(unsigned short *)(buffer + (((y + 1) * 32 + x + 1) << 1)) != color)
            *(unsigned short *)(buffer + (((y + 1) * 32 + x + 1) << 1)) = 0xf000;
        if (*(unsigned short *)(buffer + (((y + 1) * 32 + x + 2) << 1)) != color)
            *(unsigned short *)(buffer + (((y + 1) * 32 + x + 2) << 1)) = 0xf000;
    }
}

int text_glyph_render_bitmap(unsigned char *bits, short font, short code, short color)
{
    FontInfo info;
    int tries;
    int i;
    int j;
    int k;
    unsigned char byte;
    unsigned char *p;
    short c = color;

    for (tries = 0; tries < 1; tries = tries + 1) {
        if (shinobi_bt_font_check_semaphore() == 0) {
            syBtFntGetInfo(font, code, &info);
            p = bits;
            p += syBtFntGetAddr(font, code);
            for (i = 0; i < 2048; i++)
                text_glyph_buffer[i] = 0;
            for (i = 0; i < info.height * info.width;) {
                byte = *p++;
                for (j = 0; j < 8; j++) {
                    /* Both arms end in the same stripped debug statement ((void)0, an
                       NDEBUG trace/assert macro). SHC cross-jumps the shared arm tail, and
                       that is the only form that gives the ROM's function-top init
                       placement (decision_trace place). ?:, goto, switch, flipped and
                       one-armed forms all hoist 0x800 into a register. */
                    if (byte & 128) {
                        k = 1;
                        (void)0;
                    } else {
                        k = 0;
                        (void)0;
                    }
                    text_glyph_plot_pixel((char *)text_glyph_buffer, i % info.width, i / info.width,
                                          c, k);
                    i = i + 1;
                    byte <<= 1;
                    if (i >= info.width * info.height)
                        break;
                }
            }
            shinobi_bt_font_clear_semaphore();
            return 0;
        }
    }
    return 1;
}

int text_bank_layout_begin(void)
{
    TextBank *b = &text_banks[text_bank_index];
    int group;
    int limit;
    int offset;
    int wide;
    unsigned short code;
    int font;
    float x;
    float y;
    unsigned char *text;

    b->glyphs = 0;
    b->shown = 0;
    b->timer = 0;
    b->group = 0;
    b->offset = 0;
    offset = b->offset;
    limit = b->glyphs;
    for (group = b->group; group < b->lines; group++) {
        b->group = group;
        text = b->text[group].text;
        y = b->text[group].y;
        if (offset == 0)
            x = b->text[group].x;
        else
            x = b->pen_x;
        while (text[offset] != 0) {
            for (;;) {
                if (text[offset] >= 32 && text[offset] <= 127) {
                    wide = 0;
                    code = text[offset];
                    font = 1;
                    break;
                }
                code = text[offset];
                code = (unsigned short)code << 8;
                code += text[offset + 1];
                if (code >= 0x8140 && code <= 0x8396) {
                    wide = 1;
                    font = 2;
                    break;
                }
                if (code >= 0x889f && code <= 0x9872) {
                    wide = 1;
                    font = 3;
                    break;
                }
                if (code >= 0x989f && code <= 0xeaa4) {
                    wide = 1;
                    font = 4;
                    break;
                }
                wide = 0;
                code = 32;
                font = 1;
                break;
            }
            b->offset = offset;
            b->pen_x = x;
            b->pen_y = y;
            if (text_glyph_render_bitmap((unsigned char *)b->font, font, code,
                                         b->text[group].color)) {
                b->state = 1;
                return 1;
            }
            texture_set_slot_base(b->slot);
            texture_slot_load_data(b->glyphs, text_glyph_buffer);
            b->glyph_x[b->glyphs] = x;
            b->glyph_y[b->glyphs] = y;
            b->delay[b->glyphs] = b->text[group].delay;
            b->glyphs++;
            b->line_end[group] = b->glyphs;
            x += 12.0f * wide + 12.0f;
            if (wide)
                offset += 2;
            else
                offset++;
            b->offset = offset;
            b->pen_x = x;
            b->pen_y = y;
            if (b->glyphs >= limit + 5) {
                b->state = 0;
                return 0;
            }
        }
        offset = 0;
    }
    b->state = 2;
    text_bank_index = 1 - text_bank_index;
    return 0;
}

int text_bank_layout_continue(void)
{
    TextBank *b = &text_banks[text_bank_index];
    int group;
    int limit;
    int offset;
    int wide;
    unsigned short code;
    int font;
    float x;
    float y;
    unsigned char *text;

    offset = b->offset;
    limit = b->glyphs;
    for (group = b->group; group < b->lines; group++) {
        b->group = group;
        text = b->text[group].text;
        y = b->text[group].y;
        if (offset == 0)
            x = b->text[group].x;
        else
            x = b->pen_x;
        while (text[offset] != 0) {
            for (;;) {
                if (text[offset] >= 32 && text[offset] <= 127) {
                    wide = 0;
                    code = text[offset];
                    font = 1;
                    break;
                }
                code = text[offset];
                code = (unsigned short)code << 8;
                code += text[offset + 1];
                if (code >= 0x8140 && code <= 0x8396) {
                    wide = 1;
                    font = 2;
                    break;
                }
                if (code >= 0x889f && code <= 0x9872) {
                    wide = 1;
                    font = 3;
                    break;
                }
                if (code >= 0x989f && code <= 0xeaa4) {
                    wide = 1;
                    font = 4;
                    break;
                }
                wide = 0;
                code = 32;
                font = 1;
                break;
            }
            b->offset = offset;
            b->pen_x = x;
            b->pen_y = y;
            if (text_glyph_render_bitmap((unsigned char *)b->font, font, code,
                                         b->text[group].color))
                return 1;
            texture_set_slot_base(b->slot);
            texture_slot_load_data(b->glyphs, text_glyph_buffer);
            b->glyph_x[b->glyphs] = x;
            b->glyph_y[b->glyphs] = y;
            b->delay[b->glyphs] = b->text[group].delay;
            b->glyphs++;
            b->line_end[group] = b->glyphs;
            x += 12.0f * wide + 12.0f;
            if (wide)
                offset += 2;
            else
                offset++;
            b->offset = offset;
            b->pen_x = x;
            b->pen_y = y;
            if (b->glyphs >= limit + 5)
                return 0;
        }
        offset = 0;
    }
    b->state = 2;
    text_bank_index = 1 - text_bank_index;
    return 0;
}

int text_bank_get_event(void)
{
    TextBank *b = &text_banks[1 - text_bank_index];

    return b->event;
}

int text_bank_update_draw(void)
{
    TextBank *b = &text_banks[1 - text_bank_index];
    int i;
    int result;
    TextBank *next;

    for (;;) {
        if (b->skip) {
            b->shown = b->glyphs;
            b->skip = 0;
            break;
        }
        if (!b->held && !b->paused) {
            for (;;) {
                if (b->timer >= b->delay[b->shown]) {
                    b->timer = 0;
                    if (b->shown >= b->glyphs) {
                        b->event = -1;
                        break;
                    }
                    b->shown++;
                } else {
                    b->timer++;
                }
                if (b->delay[b->shown] > 0) {
                    b->event = -1;
                    break;
                }
            }
        } else {
            b->event = -1;
        }
        if (b->line == -1) {
            b->line = 0;
            b->event = 0;
        } else if (b->shown >= b->line_end[b->line]) {
            if (b->lines - 1 < b->line) {
                b->event = -1;
            } else {
                b->line++;
                b->event = b->line;
            }
        }
        break;
    }
    if (b->hidden == 0) {
        for (i = 0; i < b->shown; i++) {
            b->sprite.texture = b->slot + i;
            b->sprite.x = b->glyph_x[i];
            b->sprite.y = b->glyph_y[i];
            sprite_submit_quad(&b->sprite);
        }
    }
    if (b->shown == b->glyphs) {
        b->event = -1;
        result = -1;
    } else {
        result = b->shown;
    }
    next = &text_banks[text_bank_index];
    switch (next->state) {
    case 0:
        text_bank_layout_continue();
        result = 0;
        break;
    case 1:
        text_bank_layout_begin();
        result = 0;
        break;
    case 2:
        break;
    }
    return result;
}

void text_bank_print_line(short x, short y, short color, char style, int shadow, const char *format,
                          ...)
{
    TextBank *b = &text_banks[text_bank_index];
    va_list args;
    TextLine *line;
    char *buf;
    unsigned char *text;
    int n;

    if (b->chars == 54)
        return;
    if (b->lines == 32)
        return;
    va_start(args, format);
    line = &b->text[b->lines];
    line->x = x;
    line->y = y;
    line->color = color;
    line->style = style;
    line->shadow = shadow;
    buf = (char *)line->text;
    text = (unsigned char *)buf;
    n = vsprintf(buf, format, args);
    text += n;
    *text = 0;
    b->chars += n;
    b->lines++;
}

void text_bank_print_line_delayed(short x, short y, short color, char style, int shadow,
                                  short delay, const char *format, ...)
{
    TextBank *b = &text_banks[text_bank_index];
    va_list args;
    TextLine *line;
    char *buf;
    unsigned char *text;
    int n;

    if (b->lines == 32)
        return;
    va_start(args, format);
    line = &b->text[b->lines];
    line->x = x;
    line->y = y;
    line->color = color;
    line->style = style;
    line->shadow = shadow;
    line->delay = delay;
    buf = (char *)line->text;
    text = (unsigned char *)buf;
    n = vsprintf(buf, format, args);
    text += n;
    *text = 0;
    b->chars += n;
    b->lines++;
}

void text_bank_request_skip(void)
{
    TextBank *b = &text_banks[1 - text_bank_index];

    if (!b->held)
        b->skip = 1;
}

void text_bank_release_all(void)
{
    TextBank *b;

    if (text_banks_ready == 1) {
        text_banks_ready = 0;
        texture_set_slot_base(1000);
        b = &text_banks[0];
        sprite_texture_release_list(b->sub.tex, 0);
        texture_set_slot_base(1064);
        b = &text_banks[1];
        sprite_texture_release_list(b->sub.tex, 0);
    }
}

void text_banks_pause(void)
{
    TextBank *b;

    b = &text_banks[0];
    b->paused = 1;
    b = &text_banks[1];
    b->paused = 1;
}

void text_banks_resume(void)
{
    TextBank *b;

    b = &text_banks[0];
    b->paused = 0;
    b = &text_banks[1];
    b->paused = 0;
}

void text_banks_hold(void)
{
    TextBank *b;

    b = &text_banks[0];
    b->held = 1;
    b = &text_banks[1];
    b->held = 1;
}

void text_banks_unhold(void)
{
    TextBank *b;

    b = &text_banks[0];
    b->held = 0;
    b = &text_banks[1];
    b->held = 0;
}

void text_banks_hide(void)
{
    TextBank *b;

    b = &text_banks[0];
    b->hidden = 1;
    b = &text_banks[1];
    b->hidden = 1;
}

void text_banks_show(void)
{
    TextBank *b;

    b = &text_banks[0];
    b->hidden = 0;
    b = &text_banks[1];
    b->hidden = 0;
}
