/* @unit 0c17dcb0-0c17e310 @fill 00 -align16 -macsave=1 -speed */
#include "ps2_render.h"
#include "ps2_render_display.h"
extern unsigned int render_clip_mode_bits;
extern int render_palette_release_disabled;

typedef unsigned char c1_u8;

#define c1_W(p, o) (*(int *)((c1_u8 *)(p) + (o)))

extern int texture_slot_alloc(void);


extern void texture_surface_refresh_words(int);

extern void texture_context_bind_surface(void *, int);

extern void texture_context_bind_default(void *);

extern int render_palette_find_free_blocks(int, int);

extern void render_palette_mark_blocks_used(int, int);

extern void render_palette_store_entries(int, int, int);

extern void material_bind_post_hook_noop(void *);

typedef unsigned int c4_u32;

typedef unsigned short c4_u16;

typedef struct {
    c4_u32 command[3];
    c4_u32 command3;
    c4_u32 color;
    c4_u16 format, resource;
    float width, height;
    int texture;
    c4_u32 unused[6];
    int resource_id;
    c4_u32 tail[3];
    int extra_bytes;
} c4_MaterialRecord;

typedef TextureSlot c4_TextureRef;
typedef struct {
    short value;
    signed char kind, blocks;
    short refs, index;
} PaletteEntry;

typedef struct {
    short pad;
    union {
        short half;
        signed char byte;
    } kind;
    int source, size;
} PaletteSource;
extern RenderViewState render_view_state;
typedef struct TexDefault {
    short width, height;
    int type;
    void *data;
} TexDefault;
typedef struct {
    TexDefault desc;
    int remap;
} TextureMapping;
extern int texture_surface_create_and_load(TexDefault *, int, void *);
extern int tex_slot_base;
extern void *material_palette_source;
extern c4_TextureRef *tex_slots;
extern TextureSurface *tex_surfaces;

extern int kmFreeTexture(void *);

extern void texture_slot_free(int);

extern void render_palette_release(int);

void material_texture_state_reset(void)
{
    tex_slot_base = 0x0;
    material_palette_source = 0x0;
}

int material_load_and_bind_step(c1_u8 *object, c1_u8 *definitions, c1_u8 *cursor, c1_u8 **next,
                                int indirect)
{
    c4_MaterialRecord *p;
    c1_u8 *walk;
    c1_u8 **out;
    TextureSurface *surface;
    PaletteEntry *texture;
    PaletteSource *source;
    PaletteSource *palbase;
    c4_TextureRef **slots;
    int original_index, index, mode, palette, handle, first;
    int offset;
    int result;
    TextureMapping *def;
    int created;

    result = created = 0;
    out = next;
    *out = 0;
    if (!cursor) {
        if (c1_W(object, 0) < 0 || !c1_W(object, 24))
            return 0;
        walk = object + 24;
    } else
        walk = cursor;
material_loop : {
    p = (c4_MaterialRecord *)walk;
    index = original_index = p->texture;
    walk = (c1_u8 *)((c4_MaterialRecord *)walk + 1);
    if (index >= 0) {
        if (indirect == 1)
            index = ((TextureMapping *)definitions)[index].remap;
        index += tex_slot_base;
        slots = &tex_slots;
        if (!(*slots)[index].used)
            (*slots)[index].surface = texture_slot_alloc();
        (*slots)[index].used++;
        index = ((c4_TextureRef *)((c1_u8 *)(*slots) + +(index * sizeof(c4_TextureRef))))->surface;
        surface = &tex_surfaces[index];
        if (!surface->loaded) {
            def = &((TextureMapping *)definitions)[original_index];
            result |= texture_surface_create_and_load(&def->desc, index, def->desc.data);
            texture_surface_refresh_words(index);
            surface->link = index;
            created = 1;
        }
        surface->loaded++;
    }
    if (original_index < 0) {
        p->command[0] |= 1;
        p->command[1] |= 0x00400000;
    }
    *(unsigned int *)p =
        +((+(*(unsigned int *)p)) & 0xfffcffff) | +((render_clip_mode_bits << 16) | 0x008c0000);
    if (index >= 0)
        texture_context_bind_surface(p, index);
    else
        texture_context_bind_default(p);
    if (render_palette_release_disabled == 0) {
        mode = (p->command3 >> 27) & 7;
        palbase = material_palette_source;
        if (palbase && (mode == 5 || mode == 6)) {
            palette = p->resource_id;
            if (palette < render_view_state.palette_count) {
                texture = (PaletteEntry *)render_view_state.palettes;
                source = palbase + palette;
                texture += palette;
                if (texture->refs) {
                    texture->refs++;
                    handle = texture->value;
                } else {
                    texture->kind = source->kind.byte;
                    texture->blocks = (source->size + 15) >> 4;
                    texture->refs = 1;
                    texture->index = palette;
                    offset = source->size;
                    handle = render_palette_find_free_blocks(source->kind.half, offset);
                    if (handle >= 0) {
                        texture->value = handle;
                        render_palette_mark_blocks_used(handle, offset);
                        render_palette_store_entries(handle * 16, source->source, offset);
                    } else
                        handle = 0;
                }
                p->command3 = (p->command3 & 0xf81fffff) | (handle << 21);
            }
        }
    } else {
        mode = (p->command3 >> 27) & 7;
        if (mode == 5 || mode == 6) {
            palette = p->resource_id;
            p->command3 = (p->command3 & 0xf81fffff) | (palette << 21);
        }
    }
    material_bind_post_hook_noop(p);
    walk += p->extra_bytes;
    first = c1_W(walk, 0);
    if (!first) {
        *out = 0;
        goto done;
    } else if (created) {
        *out = walk;
        goto done;
    }
    goto material_loop;
}
done:
    return result;
}


void material_load_step_direct(unsigned char *object, unsigned char *definitions,
                               unsigned char *cursor, unsigned char **next)
{
    {
        material_load_and_bind_step(object, definitions, cursor, next, 0);
        return;
    }
}

int material_load_all_direct(int object, int argument)
{
    unsigned char *cursor = 0;
    int result = 0;
    do {
        result |= material_load_and_bind_step((unsigned char *)object, (unsigned char *)argument,
                                              cursor, &cursor, 0);
    } while (cursor);
    return result;
}

void material_load_step_mapped(unsigned char *object, unsigned char *definitions,
                               unsigned char *cursor, unsigned char **next)
{
    {
        material_load_and_bind_step(object, definitions, cursor, next, 1);
        return;
    }
}

int material_load_all_mapped(int object, int argument)
{
    unsigned char *cursor = 0;
    int result = 0;
    do {
        result |= material_load_and_bind_step((unsigned char *)object, (unsigned char *)argument,
                                              cursor, &cursor, 1);
    } while (cursor);
    return result;
}

/*
 * Compiler proof (SHC R08 -align16 -macsave=1 -speed):
 * - Single-field struct `saved` avoids AST opcode 0x70 scalar-store caching in
 *   SHCGEN (0x404f35 -> 0x417a10), keeping R2 uncached for both `jsr @r2` calls
 *   while emitting `mov.l r2, @(8,r15)`.
 * - Preheader `mask/none/one; cursor=model; mapped=(mapping!=0); cursor+=24;`
 *   emits D E C A0 B A1, which SHCASM schedules identically to 0c17e050..0c17e060.
 * - `register` qualifiers + copy-coalesced `invalid_index`/`blend_mask` give exact
 *   SHCMDL priorities: p (w=65549, pri=34961 -> R14), cursor (w=65548, pri=32775 -> R13),
 *   missing (w=65540, pri=30840 -> R12), none (w=65540, pri=30840 -> R11),
 *   mask (w=65540, pri=30840 -> R10), one (w=65538, pri=30837 -> R9),
 *   mapping (w=65538, pri=30837 -> R8), spilling &saved (w=6), remap, mapped, saved.
 */
/* SHCMDL register weight proof: register adds +65535 so R8..R14 fill with w>=65538,
   forcing &saved (glbx w=6, pri=-36863) to spill to @(8,r15) while struct saved.v skips
   SHCGEN 0x404f35 opcode-0x70 caching so R2 stays uncached for both jsr @r2 calls;
   copy-coalesced invalid_index/blend_mask lift none/mask 65538->65540 for exact R11/R10. */
int material_rebind_textures(register int *model, register TextureMapping *mapping, int remap)
{
    register c4_MaterialRecord *cursor, *p;
    register c4_TextureRef *entry;
    register int missing = 0;
    int index;
    register int first;
    int mapped;
    struct {
        unsigned int v;
    } saved;
    register unsigned int mask;
    register int none, one;

    if (model[0] < 0 || model[6] == 0)
        return 0;
    mask = 0x07e00000;
    none = -1;
    one = 1;
    cursor = (c4_MaterialRecord *)model;
    mapped = mapping != 0;
    cursor = (c4_MaterialRecord *)((char *)cursor + 24);
    do {
        p = cursor;
        index = p->texture;
        cursor++;
        if (index < 0) {
            /* stripped debug/assert block */
        } else {
            if (remap && mapped)
                index = mapping[index].remap;
            index = index + tex_slot_base;
            entry = &tex_slots[index];
            if (!entry->used) {
                int invalid_index = none;
                missing = one;
                index = invalid_index;
            } else
                index = entry->surface;
        }
        {
            unsigned int blend_mask = mask;
            saved.v = p->command3 & blend_mask;
        }
        if (index >= 0)
            texture_context_bind_surface(p, index);
        else
            texture_context_bind_default(p);
        p->command3 |= saved.v;
        cursor = (c4_MaterialRecord *)((char *)cursor + p->extra_bytes);
        first = cursor->command[0];
        if (!first)
            return missing;
    } while (1);
}
int material_rebind_direct(int *model)
{
    return material_rebind_textures(model, 0, 0);
}

int material_rebind_mapped(int *model, TextureMapping *mapping)
{
    return material_rebind_textures(model, mapping, 1);
}

int material_release_textures(int *model, TextureMapping *mapping, int remap)
{
    c4_MaterialRecord *cursor, *p;
    TextureSurface **surf;
    c4_TextureRef **slots;
    int index, slot, error = 0, mapped, first;
    unsigned int kind;

    int *m = model;
    if (m[0] < 0 || m[6] == 0)
        return 0;
    mapped = mapping != 0;
    cursor = (c4_MaterialRecord *)(m + 6);
    surf = &tex_surfaces;
    slots = &tex_slots;
    do {
        c4_TextureRef **sl = slots;
        TextureSurface **sf = surf;
        p = cursor;
        index = p->texture;
        cursor = p + 1;
        if (index < 0) {
            /* stripped debug/assert block */
        } else {
            TextureSurface **sf2 = sf;
            if (remap && mapped)
                index = mapping[index].remap;
            index = tex_slot_base + index;
            if ((*sl)[index].used > 0U) {
                (*sl)[index].used--;
                if ((*sl)[index].used == 0) {
                    slot = (*sl)[index].surface;
                    if ((*sf2)[slot].bound == 0) {
                        int status = kmFreeTexture(&(*sf2)[slot]);
                        if (status != 0)
                            error = 1;
                    }
                    (*sf2)[slot].loaded = 0;
                    (*sf2)[slot].link = -1;
                    texture_slot_free(slot);
                    (*sl)[index].surface = -1;
                }
            }
        }
        if (render_palette_release_disabled == 0) {
            kind = (p->command3 >> 27) & 7;
            if (material_palette_source && (kind == 5 || kind == 6)) {
                int res = p->resource_id;
                render_palette_release(res);
            }
        }
        cursor = (c4_MaterialRecord *)((char *)cursor + p->extra_bytes);
        first = cursor->command[0];
    } while (first);
    return error;
}
int material_release_direct(int *model)
{
    return material_release_textures(model, 0, 0);
}

int material_release_mapped(int *model, TextureMapping *mapping)
{
    return material_release_textures(model, mapping, 1);
}

void material_palette_source_set(PaletteSource *a4)
{
    material_palette_source = a4;
}

void material_palette_bank_offset_apply(int *model, int offset)
{
    c4_MaterialRecord *cursor, *p;
    int mode;
    int first;

    if (render_palette_release_disabled == 1 && model[0] >= 0 && model[6]) {
        cursor = (c4_MaterialRecord *)(model + 6);
        do {
            p = cursor++;
            mode = (p->command3 >> 27) & 7;
            if (mode == 5 || mode == 6) {
                int palette = (int)p->resource_id + offset;
                p->command3 = (p->command3 & 0xf81fffff) | (palette << 21);
            }
            cursor = (c4_MaterialRecord *)((char *)cursor + p->extra_bytes);
            first = cursor->command[0];
        } while (first);
    }
}
