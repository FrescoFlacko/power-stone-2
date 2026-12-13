/*
 * ps2_text.h - font glyph cache, text draw queue, text banks and the
 * keyboard input block read by the menus (src/game/menu, src/game/net).
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files).
 *
 *   KeyboardState  DAT_0c30ef9c: the keyboard's last key code, raw
 *                  modifier byte and the edge/event bytes derived from
 *                  them each frame (menu_input_and_vmu_save_flows.c);
 *                  +0x02 is also named keyboard_last_key.
 *   FontCache      *font_glyph_cache: the glyph cache of the text draw
 *                  queue, 0x1d1c bytes; font_glyph_cache_init() points it
 *                  at text_banks, so its storage is the text banks'.
 *                  font_glyph_cache_lifecycle.c writes the glyph height and
 *                  row bytes from font_glyph_cache_widths/heights[font].
 *   GlyphEntry     font_text_queue_entries[]: one queued glyph, 0x1c bytes
 *                  (the queue is cleared as 14336 bytes = 512 entries).
 *   NameEntryRecord name_entry_records[50]: the name list (ID and
 *                  comment), copied to and from save_profile_entries as
 *                  1300 bytes.
 *   TextBoxMessage *ui_text_box_messages[]: per message id, a list of
 *                  text box lines ending with x == -1; each line has
 *                  its print format and the voice track to play
 *                  (shop_menu_scene_flow.c reads the track).
 *   TextBank       text_banks[2] (text_bank_glyph_renderer.c): one text
 *                  window, 0xf7c bytes.
 *
 * Signedness is part of the match: keep each member's type as declared.
 */
#ifndef PS2_TEXT_H
#define PS2_TEXT_H

/* Keyboard input state, 6 bytes. */
typedef struct KeyboardState {
    unsigned char code; /* +0x00 key code this frame */
    unsigned char previous_code; /* +0x01 */
    unsigned char event; /* +0x02 newly pressed key code */
    unsigned char raw; /* +0x03 raw modifier byte */
    unsigned char previous_raw; /* +0x04 */
    unsigned char edge; /* +0x05 newly set raw bits */
} KeyboardState;

/* Font glyph cache, 0x1d1c bytes. */
typedef struct FontCache {
    char cache[2048]; /* +0x000 */
    short codes[512]; /* +0x800 also: dimensions */
    unsigned char flags[512]; /* +0xc00 */
    unsigned char palettes[512]; /* +0xe00 */
    int font; /* +0x1000 */
    int height; /* +0x1004 glyph rows (font_glyph_cache_widths[font]) */
    int row_bytes; /* +0x1008 bytes per glyph row (font_glyph_cache_heights[font]) */
    int tile_size; /* +0x100c height * row_bytes + 16 */
    unsigned char *bank; /* +0x1010 glyph bitmap bank (font_glyph_bank) */
    int current; /* +0x1014 */
    float alpha; /* +0x1018 */
    float scale_x; /* +0x101c */
    float scale_y; /* +0x1020 */
    unsigned char palette; /* +0x1024 */
    unsigned char drawn; /* +0x1025 */
    char pad1026[6];
    char prefixes[50][8]; /* +0x102c */
    char labels[50][17]; /* +0x11bc */
    char messages[50][41]; /* +0x150e */
    int clock; /* +0x1d10 */
    int latched; /* +0x1d14 */
    int next; /* +0x1d18 */
} FontCache;

/* One queued glyph, 0x1c bytes. */
typedef struct GlyphEntry {
    unsigned short code; /* +0x00 */
    char palette; /* +0x02 */
    unsigned char half; /* +0x03 */
    float x; /* +0x04 */
    float y; /* +0x08 */
    float z; /* +0x0c */
    float scale_x; /* +0x10 */
    float scale_y; /* +0x14 */
    float alpha; /* +0x18 */
} GlyphEntry;

/* Glyph texture descriptor, 16 bytes. */
typedef struct TextGlyphTexture {
    short width; /* +0x00 */
    short height; /* +0x02 */
    int type; /* +0x04 */
    void *data; /* +0x08 */
    int remap; /* +0x0c */
} TextGlyphTexture;

/* Sprite quad of a text bank, 0x40 bytes. */
typedef struct TextSprite {
    int texture; /* +0x00 */
    float x, y, z, scale_x, scale_y; /* +0x04 */
    float u0, v0, u1, v1; /* +0x18 */
    unsigned int angle; /* +0x28 */
    float alpha; /* +0x2c */
    int list; /* +0x30 */
    int flags; /* +0x34 */
    unsigned int color; /* +0x38 */
    unsigned int offset_color; /* +0x3c */
} TextSprite;

/* One text line of a text bank, 0x42 bytes. */
typedef struct TextBankLine {
    short x; /* +0x00 */
    short y; /* +0x02 */
    short color; /* +0x04 */
    signed char style; /* +0x06 */
    signed char shadow; /* +0x07 */
    short delay; /* +0x08 */
    char pad_a[2];
    unsigned char text[54]; /* +0x0c */
} TextBankLine;

/* One text window, 0xf7c bytes. */
typedef struct TextBank {
    int slot; /* +0x000 */
    signed char state; /* +0x004 */
    signed char flag5; /* +0x005 */
    signed char flag6; /* +0x006 */
    signed char flag7; /* +0x007 */
    signed char hidden; /* +0x008 */
    signed char paused; /* +0x009 */
    signed char held; /* +0x00a */
    signed char event; /* +0x00b */
    signed char line; /* +0x00c */
    char pad_d;
    short chars; /* +0x00e */
    short lines; /* +0x010 */
    short glyphs; /* +0x012 */
    short shown; /* +0x014 */
    signed char skip; /* +0x016 */
    char pad_17;
    short line_end[32]; /* +0x018 */
    char pad_58[2];
    short delay[64]; /* +0x05a */
    short timer; /* +0x0da */
    short group; /* +0x0dc */
    short offset; /* +0x0de */
    float pen_x; /* +0x0e0 */
    float pen_y; /* +0x0e4 */
    int font; /* +0x0e8 */
    TextSprite sprite; /* +0x0ec */
    char pad_12c[0x10];
    float glyph_x[64]; /* +0x13c */
    float glyph_y[64]; /* +0x23c */
    struct {
        TextGlyphTexture tex[64];
    } sub; /* +0x33c */
    TextBankLine text[32]; /* +0x73c */
} TextBank;

/* One name list entry, 26 bytes. */
typedef struct NameEntryRecord {
    char name[8]; /* +0x00 */
    char comment[18]; /* +0x08 */
} NameEntryRecord;

/* One text box line, 16 bytes. */
typedef struct TextBoxMessage {
    short x, y, w, h; /* +0x00 */
    char *fmt; /* +0x08 */
    int track; /* +0x0c voice track, -1: none */
} TextBoxMessage;

#endif /* PS2_TEXT_H */
