/* @unit 0c02afc8-0c02bad0 @fill 00 -extra=a=400 */
#include "ps2_text.h"
#include "ps2_types.h"
/* Font glyph cache slots, glyph pixel expansion, and the text draw queue. */


typedef struct {
    int texture;
    float x, y, z;
    float width, height;
    float u0, v0, u1, v1;
    int mode;
    float alpha;
    int color;
    int flags;
    char pad38[80 - 56];
} GlyphDraw;

extern FontCache *font_glyph_cache;
extern int font_text_queue_count;
extern GlyphEntry font_text_queue_entries[];
extern short font_glyph_palettes[][4];
extern unsigned char *font_ascii_sjis_table;

extern void *memset(void *, int, unsigned int);
extern void texture_set_slot_base(int);
extern int texture_slot_load_data(int, void *);
extern int sprite_submit_quad(GlyphDraw *);
extern void cpu_cache_purge_range(void *, int);
extern int syBtFntSjis2Jis(short);

int font_glyph_cache_find_slot(short code, unsigned char palette)
{
    FontCache *c = font_glyph_cache;
    int i;
    for (i = 0; i < 512; i++) {
        if (c->codes[i] == code && c->palettes[i] == palette)
            return i;
    }
    return -1;
}

int font_glyph_cache_alloc_slot(void)
{
    int i, slot;
    for (i = 0; i < 512; i++) {
        slot = (font_glyph_cache->current + i) % 512;
        if (font_glyph_cache->codes[slot] == 0 || !(font_glyph_cache->flags[slot] & 1)) {
            font_glyph_cache->current++;
            font_glyph_cache->current %= 512;
            return slot;
        }
    }
    return -1;
}

int font_sjis_to_glyph_index(short code)
{
    int jis = syBtFntSjis2Jis(code);
    int hi = (unsigned char)((short)jis >> 8);
    return (short)(hi - 33) * (short)94 + (unsigned char)jis - 33;
}

void font_glyph_expand_2bpp_pixels(short glyph, char *out, unsigned char palette)
{
    unsigned char *src = font_glyph_cache->bank + font_glyph_cache->tile_size * glyph + 16;
    int y, x, k, v, mask, shift;
    unsigned char pixels;
    short *dst;
    for (y = 0; y < font_glyph_cache->height; y++) {
        dst = (short *)out;
        for (x = 0; x < font_glyph_cache->row_bytes; x++) {
            pixels = *src++;
            shift = 6;
            mask = 0xc0;
            for (k = 0; k < 4; k++) {
                v = (pixels & mask) >> shift;
                if (v-- == 0)
                    *dst = font_glyph_palettes[palette][0];
                else if (v-- == 0)
                    *dst = font_glyph_palettes[palette][1];
                else if (v == 0)
                    *dst = font_glyph_palettes[palette][2];
                else
                    *dst = font_glyph_palettes[palette][3];
                dst++;
                mask >>= 2;
                shift -= 2;
            }
        }
        out += 64;
    }
}

void font_text_queue_flush_draw(int force)
{
    GlyphEntry *e;
    int i, slot;
    int glyph;
    GlyphDraw d;
    if (!force && font_glyph_cache->drawn)
        return;
    memset(font_glyph_cache->cache, 0, sizeof font_glyph_cache->cache);
    texture_set_slot_base(0);
    d.u0 = d.v0 = 0.0f;
    d.v1 = (float)font_glyph_cache->height / 32.0f;
    d.mode = 0;
    d.color = -1;
    d.flags = 4133;
    e = font_text_queue_entries;
    for (i = 0; i < font_text_queue_count; i++, e++) {
        slot = font_glyph_cache_find_slot(e->code, e->palette);
        if (slot < 0) {
            slot = font_glyph_cache_alloc_slot();
            if (slot < 0)
                break;
            font_glyph_cache->codes[slot] = e->code;
            font_glyph_cache->palettes[slot] = e->palette;
            glyph = (short)font_sjis_to_glyph_index(e->code);
            font_glyph_expand_2bpp_pixels(glyph, font_glyph_cache->cache, e->palette);
            cpu_cache_purge_range(font_glyph_cache->cache, sizeof font_glyph_cache->cache);
            texture_slot_load_data(slot + 1000, font_glyph_cache->cache);
        }
        font_glyph_cache->flags[slot] |= 1;
        d.texture = slot + 1000;
        d.x = e->x;
        d.y = e->y;
        d.z = e->z;
        if (e->half & 1)
            d.u1 = (float)(font_glyph_cache->height / 2) / 32.0f;
        else
            d.u1 = (float)font_glyph_cache->height / 32.0f;
        d.width = d.u1 * e->scale_x;
        d.height = d.v1 * e->scale_y;
        d.alpha = e->alpha;
        sprite_submit_quad(&d);
    }
    font_glyph_cache->drawn = 1;
}

void font_text_queue_reset_if_drawn(void)
{
    FontCache *c = font_glyph_cache;
    if (c->drawn) {
        memset(c->flags, 0, sizeof c->flags);
        font_glyph_cache->drawn = 0;
        font_text_queue_count = 0;
    }
}

void font_ascii_to_sjis_string(unsigned char *src, char *dst)
{
    int ch;
    unsigned char *pair;
    for (; *src != 0;) {
        ch = *src;
        if ((ch >= 128 && ch <= 159) || (ch >= 224 && ch <= 255)) {
            *dst++ = *src++;
            *dst++ = *src++;
        } else {
            pair = font_ascii_sjis_table + (*src++) * 2;
            *dst++ = *pair++;
            *dst++ = *pair;
        }
    }
    *dst = 0;
}

void font_text_queue_append_string(float x, float y, float z, unsigned char *text)
{
    GlyphEntry *e;
    unsigned char *s;
    int ch;
    unsigned char c;
    font_text_queue_reset_if_drawn();
    if (font_text_queue_count >= 512)
        return;
    {
        unsigned char *t0 = text;
        s = t0;
        e = &font_text_queue_entries[font_text_queue_count];
        while (*s != 0) {
            ch = *s;
            if ((ch >= 128 && ch <= 159) || (ch >= 224 && ch <= 255)) {
                c = *s++;
                ch = *s++;
                e->code = c << 8 | ch;
                e->half = 0;
            } else {
                c = *s++;
                if (c < 96)
                    e->code = c + 0x851f;
                else if (c < 128)
                    e->code = c + 0x8520;
                else
                    e->code = c + 0x84fe;
                e->half = 1;
            }
            e->palette = font_glyph_cache->palette;
            e->scale_x = font_glyph_cache->scale_x;
            e->scale_y = font_glyph_cache->scale_y;
            e->alpha = font_glyph_cache->alpha;
            e->x = x;
            e->y = y;
            e->z = z;
            if (e->half & 1)
                x += (float)(font_glyph_cache->height / 2) * font_glyph_cache->scale_x;
            else
                x += (float)font_glyph_cache->height * font_glyph_cache->scale_x;
            z -= 0.001f;
            if (++font_text_queue_count < 512)
                e++;
            else
                break;
        }
    }
}

void font_text_set_palette(int palette)
{
    font_glyph_cache->palette = palette & 0xff;
}

void font_text_set_uniform_scale(float scale)
{
    font_glyph_cache->scale_x = scale;
    font_glyph_cache->scale_y = scale;
}

void font_text_set_scale_xy(float scale_x, float scale_y)
{
    font_glyph_cache->scale_x = scale_x;
    font_glyph_cache->scale_y = scale_y;
}

void font_text_set_alpha(float alpha)
{
    font_glyph_cache->alpha = alpha;
}

int font_sjis_is_single_byte(int ch)
{
    if ((unsigned char)ch >= 128 && (unsigned char)ch <= 159)
        return 0;
    if ((unsigned char)ch >= 224 && (unsigned char)ch <= 255)
        return 0;
    return 1;
}

typedef struct {
    char pad[16];
    unsigned short secondary;
    unsigned short unused;
    unsigned short primary;
} ButtonState;

extern unsigned char menu_up_repeat_delay[];
extern unsigned char menu_down_repeat_delay[];

extern short menu_message_log_open;

void menu_tick_repeat_clock(void)
{
    FontCache **current = &font_glyph_cache;
    FontCache *timing;
    int old_next;

    ++(*current)->clock;
    if ((*current)->clock >= 50)
        (*current)->clock -= 50;

    timing = *current;
    if (timing->clock == timing->next) {
        old_next = timing->next;
        ++timing->next;
        if ((*current)->next >= 50)
            (*current)->next -= 50;
        (menu_message_log_open && old_next == font_glyph_cache->latched)
            ? (void)((*current)->latched = (*current)->next)
            : (void)0;
    }
}

extern ButtonState request_settings;

extern KeyboardState DAT_0c30ef9c;

short menu_check_up_repeat(void)
{
    signed char *delay = (signed char *)menu_up_repeat_delay;
    ButtonState *buttons = &request_settings;
    unsigned mask = 0x2000;
    unsigned char *codes;
    if (buttons->primary & mask) {
        *delay = 20;
        return 1;
    } else if ((codes = (unsigned char *)&DAT_0c30ef9c)[2] == 82) {
        *delay = 20;
        return 1;
    } else if (*delay) {
        (*delay)--;
        return 0;
    } else if ((buttons->secondary & mask) || codes[0] == 82) {
        *delay = 4;
        return 1;
    }
    return 0;
}

short menu_check_down_repeat(void)
{
    signed char *delay = (signed char *)menu_down_repeat_delay;
    ButtonState *buttons = &request_settings;
    unsigned mask = 0x1000;
    unsigned char *codes;
    if (buttons->primary & mask) {
        *delay = 20;
        return 1;
    } else if ((codes = (unsigned char *)&DAT_0c30ef9c)[2] == 81) {
        *delay = 20;
        return 1;
    } else if (*delay) {
        (*delay)--;
        return 0;
    } else if ((buttons->secondary & mask) || codes[0] == 81) {
        *delay = 4;
        return 1;
    }
    return 0;
}

extern char *strcpy(char *, const char *);
extern unsigned int strlen(const char *);

void menu_message_queue_append(char *prefix, char *label, char *message)
{
    char fragment[44];
    int length, limit, n, ch;
    strcpy(font_glyph_cache->prefixes[font_glyph_cache->clock], prefix);
    strcpy(font_glyph_cache->labels[font_glyph_cache->clock], label);
    if (*prefix != 0) {
        length = strlen(label) + strlen(message) + 13;
        limit = 51 - strlen(label);
    } else {
        length = strlen(label) + strlen(message) + 1;
        limit = 63 - strlen(label);
    }
    if (length > 64) {
        int end;
        n = 0;
        end = limit;
        do {
            ch = *message;
            if (font_sjis_is_single_byte(ch)) {
                fragment[n++] = *message++;
            } else {
                if (n + 1 >= end)
                    break;
                fragment[n] = *message++;
                n++;
                fragment[n++] = *message++;
            }
            continue;
        } while (n < end);
        fragment[n] = '\0';
        strcpy(font_glyph_cache->messages[font_glyph_cache->clock], fragment);
        menu_tick_repeat_clock();
        font_glyph_cache->labels[font_glyph_cache->clock][0] = 0;
    }
    strcpy(font_glyph_cache->messages[font_glyph_cache->clock], message);
    menu_tick_repeat_clock();
}

void menu_message_queue_clear(void)
{
    memset(font_glyph_cache->prefixes, 0,
           sizeof(font_glyph_cache->prefixes) + sizeof(font_glyph_cache->labels) +
               sizeof(font_glyph_cache->messages) + 12);
}

extern int strcmp(const char *, const char *);
extern char net_profile_name[];
extern char menu_message_log_blank_line[];

void menu_message_log_draw(void)
{
    char converted[128];
    float advance;
    float line, x, z;
    int delta, index, row;

    font_text_set_scale_xy(0.75f, 0.75f);
    advance = line = (float)font_glyph_cache->height * font_glyph_cache->scale_x;
    advance -= 0.2f;
    line += 0.2f;
    z = 638.0f;
    if (menu_message_log_open) {
        if (menu_check_up_repeat()) {
            if (font_glyph_cache->next != font_glyph_cache->latched) {
                delta = font_glyph_cache->latched - 1;
                if (delta < 0)
                    delta += 50;
                font_glyph_cache->latched = delta;
            }
        } else if (menu_check_down_repeat()) {
            delta = font_glyph_cache->clock - font_glyph_cache->latched;
            if (delta < 0)
                delta += 50;
            if (delta > 10) {
                font_glyph_cache->latched++;
                if (font_glyph_cache->latched == 50)
                    font_glyph_cache->latched = 0;
            }
        }
        row = 0;
    } else {
        delta = font_glyph_cache->clock - font_glyph_cache->next;
        if (delta < 0)
            delta += 50;
        if (delta < 10)
            font_glyph_cache->latched = font_glyph_cache->next;
        else {
            index = font_glyph_cache->clock - 10;
            if (index < 0)
                index += 50;
            font_glyph_cache->latched = index;
        }
        row = 0;
    }
    index = font_glyph_cache->latched;
    for (; row < 10; row++) {
        x = 40.0f;
        if (font_glyph_cache->labels[index][0] != 0) {
            if (font_glyph_cache->prefixes[index][0]) {
                font_text_set_palette(3);
                font_ascii_to_sjis_string((unsigned char *)font_glyph_cache->prefixes[index],
                                          converted);
                font_text_queue_append_string(x, line * row + 87.0f, z, (unsigned char *)converted);
                x += advance * 6.0f;
            }
            if (!strcmp(font_glyph_cache->labels[index], net_profile_name)) {
                font_text_set_palette(8);
                font_text_queue_append_string(x, line * row + 87.0f, z,
                                              (unsigned char *)font_glyph_cache->labels[index]);
            } else {
                font_text_set_palette(2);
                font_text_queue_append_string(x, line * row + 87.0f, z,
                                              (unsigned char *)font_glyph_cache->labels[index]);
            }
            {
                float len = (int)strlen(font_glyph_cache->labels[index]);
                x += (len / 2.0f) * advance;
            }
        }
        font_text_set_palette(7);
        font_text_queue_append_string(x, line * row + 87.0f, z,
                                      (unsigned char *)menu_message_log_blank_line);
        x += advance / 2.0f;
        font_glyph_cache->messages[index][40] = 0;
        if (!menu_message_log_open) {
            font_text_set_palette(7);
            font_text_queue_append_string(x, line * row + 87.0f, z,
                                          (unsigned char *)font_glyph_cache->messages[index]);
        } else {
            font_text_set_palette(6);
            font_text_queue_append_string(x, line * row + 87.0f, z,
                                          (unsigned char *)font_glyph_cache->messages[index]);
        }
        index = index + 1;
        if (index >= 50)
            index = 0;
    }
    font_text_set_scale_xy(1.0f, 1.0f);
}
