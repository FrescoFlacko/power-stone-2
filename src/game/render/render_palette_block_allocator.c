/* @unit 0c177100-0c17734c @fill 00 -align16 */
#include "ps2_render_display.h"
extern RenderViewState render_view_state;
extern short palette_count;
extern RenderPaletteRecord *palette_records;
extern short render_palette_block_bits[4];
extern void render_palette_store_entries(int start, const void *data, int count);

void render_palette_allocator_init(RenderPaletteRecord *records, int count)
{
    short *p;
    int i;

    render_view_state.palettes = records;
    render_view_state.palette_count = count;
    for (i = count; i-- != 0; records++) {
        records->next = -1;
        records->id = -1;
        records->tag = -1;
        records->refs = 0;
        records->blocks = 0;
    }
    p = render_palette_block_bits;
    do {
        *p = 0;
        p++;
    } while (p < render_palette_block_bits + 4);
}

void render_palette_allocator_reset(void)
{
    render_palette_allocator_init(palette_records, palette_count);
}

void render_palette_release(int index)
{
    RenderPaletteRecord *rec;
    int n;
    int word;
    int mask;
    short *w;

    rec = palette_records;
    rec += index;
    if (rec->refs > 1) {
        rec->refs = rec->refs - 1;
    } else {
        n = rec->blocks;
        index = rec->id;
        rec->next = -1;
        rec->id = -1;
        rec->tag = -1;
        rec->refs = 0;
        mask = 1 << (index & 15);
        word = index >> 4;
        for (w = &render_palette_block_bits[word]; n-- > 0;) {
            *w &= ~mask;
            mask += mask;
            if (mask == 0x10000) {
                mask = 1;
                w++;
            }
        }
    }
}

int render_palette_start_get(int index)
{
    return palette_records[index].id;
}

void render_palette_upload(int index, const void *data)
{
    RenderPaletteRecord *rec;
    int id;
    int blocks;

    rec = palette_records;
    rec += index;
    if (rec->refs) {
        id = rec->id;
        blocks = rec->blocks;
        render_palette_store_entries(id << 4, data, blocks << 4);
    }
}

void render_palette_upload_entry(int index, const void *data)
{
    render_palette_upload(index, data);
}

int render_palette_find_free_blocks(int bits, int size)
{
    int run;
    int found;
    int i;
    int j;
    int pos;
    int mask;

    size = (size + 15) >> 4;
    if (bits == 16) {
        run = 0;
        found = -1;
        for (i = 0; i < 4; i++) {
            mask = 1;
            pos = i << 4;
            for (j = 0; j < 16; j++) {
                if ((render_palette_block_bits[i] & mask) == 0) {
                    if (run == 0) {
                        found = pos;
                    }
                    run++;
                    if (run >= size) {
                        break;
                    }
                } else {
                    run = 0;
                }
                mask += mask;
                pos = pos + 1;
            }
        }
    } else {
        run = 0;
        found = -1;
        mask = (1 << size) - 1;
        for (i = 0; i < 4; i++) {
            if ((render_palette_block_bits[i] & mask) == 0) {
                found = i << 4;
                run = size;
                break;
            }
        }
    }
    if (run < size) {
        found = -1;
    }
    return found;
}

void render_palette_mark_blocks_used(int start, int size)
{
    int word;
    int mask;
    short *w;

    word = start >> 4;
    mask = 1 << (start & 15);
    size = (size + 15) >> 4;
    for (w = &render_palette_block_bits[word]; size-- > 0;) {
        *w |= mask;
        mask += mask;
        if (mask >= 0x10000) {
            w = w + 1;
            mask = 1;
        }
    }
}
