/* @unit 0c02ae40-0c02afc8 @fill 00 */
#include "ps2_types.h"
#include "ps2_text.h"


typedef struct {
    char pad[8];
    void *cache;
} GlyphTransfer;

extern FontCache *font_glyph_cache;
extern TextBank text_banks[2];
extern int font_glyph_cache_ready;
extern int font_glyph_cache_widths[], font_glyph_cache_heights[];
extern int font_glyph_bank;
extern GlyphTransfer font_glyph_texture_transfer[];
extern int font_text_queue_count;
extern GlyphEntry font_text_queue_entries[];

extern void *memset(void *, int, unsigned int);
extern void texture_set_slot_base(int);
extern void sprite_texture_load_direct(GlyphTransfer *, int, int);
extern void sprite_texture_release_direct(GlyphTransfer *, int, int);

void font_glyph_cache_init(int font)
{
    int glyph;
    if (font_glyph_cache_ready)
        return;

    font_glyph_cache_ready = 1;
    font_glyph_cache = (FontCache *)text_banks;
    font_glyph_cache->font = font;
    font_glyph_cache->height = font_glyph_cache_widths[font];
    font_glyph_cache->row_bytes = font_glyph_cache_heights[font];
    font_glyph_cache->tile_size = font_glyph_cache->height * font_glyph_cache->row_bytes + 16;
    font_glyph_cache->bank = (unsigned char *)font_glyph_bank;
    font_glyph_texture_transfer->cache = font_glyph_cache->cache;
    memset(font_glyph_cache->cache, 0, sizeof font_glyph_cache->cache);
    for (glyph = 1000; glyph < 1512; glyph++) {
        texture_set_slot_base(glyph);
        sprite_texture_load_direct(font_glyph_texture_transfer, 0, 0);
    }
    memset(font_glyph_cache->codes, 0, sizeof font_glyph_cache->codes);
    memset(font_glyph_cache->flags, 0, sizeof font_glyph_cache->flags);
    memset(font_text_queue_entries, 0, 14336);
    font_text_queue_count = 0;
    font_glyph_cache->current = 0;
    font_glyph_cache->alpha = 1.0f;
    font_glyph_cache->scale_x = 1.0f;
    font_glyph_cache->scale_y = 1.0f;
    font_glyph_cache->palette = 0;
    font_glyph_cache->drawn = 0;
}

void font_glyph_cache_shutdown(void)
{
    if (font_glyph_cache_ready) {
        int glyph;
        for (glyph = 1000; glyph < 1512; glyph++) {
            texture_set_slot_base(glyph);
            sprite_texture_release_direct(font_glyph_texture_transfer, 0, 0);
        }
        font_glyph_cache_ready = 0;
    }
}
