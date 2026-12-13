/* @unit 0c17ed00-0c17fd90 @fill 00 -align16 -macsave=1 */
#include "ps2_render.h"
#include "ps2_render_display.h"
/* libspr: texture references, sprite materials and 2D sprite submission. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct {
    short width, height;
    int type;
    void *data;
    int remap;
} TextureEntry;


typedef struct {
    u32 command;
    u32 mode;
    u32 tsp;
    u32 tcw;
    u32 color;
    u16 translucent;
    u16 palette;
    float width;
    float height;
} SpriteMaterial;

typedef struct {
    short value;
    u8 bank;
    u8 blocks;
    short users;
    short id;
} PaletteRecord;


typedef struct {
    u8 pad0[2];
    short format;
    void *data;
    int size;
} PaletteDefinition;

typedef struct {
    int texture;
    float x, y, z, scale_x, scale_y;
    float u0, v0, u1, v1;
    int angle;
    float alpha;
    int list;
    int flags;
    u32 color, offset_color;
} Sprite;

typedef RenderMaterialControl StateBits;
typedef struct {
    float v[8];
} CornerTable;

extern char nlsprite_build_date[];
extern int tex_slot_base;
extern TextureSlot *tex_slots;
extern TextureSurface *tex_surfaces;
extern int render_palette_release_disabled;
extern void *material_palette_source;
#define material_palette_source \
    ((PaletteDefinition *)material_palette_source) /* this unit's view */
extern RenderViewState render_view_state;
extern short palette_count;
extern RenderPaletteRecord *palette_records;
#define palette_records ((PaletteRecord *)palette_records) /* this unit's view */
extern RenderMaterialControl render_material_control;
extern u32 render_blend_factor_bits;
extern u32 *render_list_counters;
extern float render_viewport_width;
extern float render_viewport_height;
extern Vec3 render_color_scale;
extern CornerTable sprite_corner_table;
extern float sprite_texture_sizes[8];

extern int sprite_tex_error;
extern short *sprite_tex_handles;
extern int sprite_tex_count;
extern int sprite_material_count;
extern u32 *sprite_material_bits;
extern SpriteMaterial *sprite_materials;
extern float sprite_screen_scale[2];
extern float sprite_screen_size[2];

extern int texture_slot_alloc(void);
extern void texture_slot_free(int);
extern int texture_surface_create_and_load(TextureEntry *, int, void *);
extern void texture_surface_refresh_words(int);
extern void texture_context_bind_surface(SpriteMaterial *, int);
extern int kmFreeTexture(TextureSurface *);
extern void render_palette_release(int);
extern int render_palette_find_free_blocks(int, int);
extern void render_palette_mark_blocks_used(int, int);
extern void render_palette_store_entries(int, void *, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void _builtin_prefetch(void *);

void sprite_set_screen_size(float width, float height);
void sprite_transform_corners(Sprite *sprite, float *x, float *y, float half_width,
                              float half_height, float sine, float cosine);
u32 sprite_pack_argb_color(float a, float r, float g, float b);
void sprite_material_bind_surface(SpriteMaterial *material, int surface);
int sprite_material_alloc_handle(void);
void sprite_material_free_handle(int handle);
u32 sprite_pack_alpha_byte(float a);

char *sprite_get_build_timestamp(void)
{
    return nlsprite_build_date;
}

void sprite_renderer_init(short *handles, int materials, int count)
{
    int i, p;

    sprite_tex_error = -1;
    sprite_set_screen_size(640.0f, 480.0f);
    sprite_tex_count = count;
    sprite_material_count = materials;
    sprite_tex_handles = handles;
    p = (int)(handles + count) + 3 & ~3;
    sprite_material_bits = (u32 *)p;
    p = (int)((u32 *)p + (materials + 31) / 32) + 3 & ~3;
    sprite_materials = (SpriteMaterial *)p;
    for (i = 0; i < count; i++)
        sprite_tex_handles[i] = -1;
    for (i = 0; i < (sprite_material_count + 31) / 32; i++)
        sprite_material_bits[i] = 0;
}

int sprite_texture_load_entry(TextureEntry *list, int *palettes, int index, int remap)
{
    TextureEntry *entry;
    int number;
    int logical;
    int slot;
    int amount;
    int palette;
    int allocation;
    int handle;
    int result = 0;
    TextureSurface *surface;
    SpriteMaterial *material;
    PaletteRecord *record;
    PaletteDefinition *definition;
    u32 kind;

    number = index;
    entry = &list[number];
    if (remap == 1)
        index = entry->remap;
    index = index + tex_slot_base;
    logical = index;
    if (tex_slots[index].used == 0)
        tex_slots[index].surface = texture_slot_alloc();
    tex_slots[index].used++;
    slot = tex_slots[index].surface;
    surface = &tex_surfaces[slot];
    if (sprite_tex_handles[logical] == -1) {
        handle = sprite_material_alloc_handle();
        if (handle != -1)
            sprite_tex_handles[logical] = handle;
        else {
            sprite_tex_error = 3;
            return 2;
        }
    } else
        handle = sprite_tex_handles[logical];
    if (surface->loaded == 0) {
        result |= texture_surface_create_and_load(entry, slot, entry->data);
        texture_surface_refresh_words(slot);
        surface->link = slot;
        goto L_loaded;
    }
L_loaded:
    surface->loaded++;
    sprite_material_bind_surface(&sprite_materials[handle], slot);
    if (!palettes)
        return result;
    palette = palettes[number];
    material = &sprite_materials[handle];
    kind = (material->tcw >> 27) & 7;
    material->palette = 0xffff;
    if (!render_palette_release_disabled) {
        if (material_palette_source) {
            if (kind == 5 || kind == 6) {
                if (palette >= palette_count)
                    return result;
                material->palette = palette;
                record = palette_records;
                definition = &material_palette_source[palette];
                if ((record += palette)->users) {
                    record->users++;
                    allocation = record->value;
                } else {
                    record->bank = *(u8 *)&definition->format;
                    record->blocks = (definition->size + 15) >> 4;
                    record->users = 1;
                    record->id = palette;
                    amount = definition->size;
                    allocation = render_palette_find_free_blocks(definition->format, amount);
                    if (allocation >= 0) {
                        record->value = allocation;
                        render_palette_mark_blocks_used(allocation, amount);
                        render_palette_store_entries(allocation * 16, definition->data, amount);
                    } else
                        allocation = 0;
                }
                material->tcw = (material->tcw & 0xf81fffff) | (allocation << 21);
            }
        }
    } else if (kind == 5 || kind == 6) {
        int p2 = palette;
        material->tcw = (material->tcw & 0xf81fffff) | (p2 << 21);
    }
    return result;
}

void sprite_texture_load_direct(TextureEntry *list, int *palettes, int index)
{
    sprite_texture_load_entry(list, palettes, index, 0);
}

int sprite_texture_load_remapped(TextureEntry *list, int *palettes, int index)
{
    return sprite_texture_load_entry(list, palettes, index, 1);
}

int sprite_texture_load_list(TextureEntry *list, int *palettes)
{
    TextureEntry *entry;
    int i, result = 0;

    for (i = 0, entry = list; entry->type != -1; entry++, i++)
        result |= sprite_texture_load_entry(list, palettes, i, 0);
    return result;
}

int sprite_texture_load_list_remapped(TextureEntry *list, int *palettes)
{
    TextureEntry *entry;
    int i, result = 0;

    for (i = 0, entry = list; entry->type != -1; entry++, i++)
        result |= sprite_texture_load_entry(list, palettes, i, 1);
    return result;
}

int sprite_texture_rebind_entry(TextureEntry *list, int index, int remap)
{
    TextureEntry *entry;
    int logical, surface, handle, result = 0;
    int material;
    u32 saved;

    if (remap == 1)
        index = entry->remap;
    logical = index += tex_slot_base;
    if (tex_slots[index].used == 0)
        result = -1;
    else {
        surface = tex_slots[index].surface;
        handle = sprite_tex_handles[logical];
        saved = ((SpriteMaterial *)(material = (int)&sprite_materials[handle]))->tcw & 0x07e00000;
        texture_context_bind_surface((SpriteMaterial *)material, surface);
        sprite_materials[handle].tcw |= saved;
    }
    return result;
}

int sprite_texture_rebind_list(TextureEntry *list)
{
    TextureEntry *entry;
    int i, result = 0;

    for (i = 0, entry = list; entry->type != -1; entry++, i++)
        result |= sprite_texture_rebind_entry(list, i, 0);
    return result;
}

int sprite_texture_rebind_list_remapped(TextureEntry *list)
{
    TextureEntry *entry;
    int i, result = 0;

    for (i = 0, entry = list; entry->type != -1; entry++, i++)
        result |= sprite_texture_rebind_entry(list, i, 1);
    return result;
}

int sprite_texture_rebind(TextureEntry *list, int index)
{
    return sprite_texture_rebind_entry(list, index, 0);
}

int sprite_texture_rebind_remapped(TextureEntry *list, int index)
{
    return sprite_texture_rebind_entry(list, index, 1);
}

int sprite_texture_release_entry(TextureEntry *list, int *palettes, int index, int remap)
{
    TextureEntry *entry;
    int number, logical, slot, handle, error;
    SpriteMaterial *material;
    u32 kind;
    int palette;

    number = index;
    entry = &list[number];
    if (remap == 1)
        index = entry->remap;
    index += tex_slot_base;
    logical = index;
    if (tex_slots[index].used > 0) {
        tex_slots[index].used--;
        if (tex_slots[index].used == 0) {
            slot = tex_slots[index].surface;
            if (tex_surfaces[slot].bound == 0) {
                error = kmFreeTexture(&tex_surfaces[slot]);
                if (error) {
                    sprite_tex_error = 2;
                    return error;
                }
            }
            tex_surfaces[slot].loaded = 0;
            tex_surfaces[slot].link = -1;
            handle = sprite_tex_handles[logical];
            texture_slot_free(slot);
            sprite_material_free_handle(handle);
            tex_slots[index].surface = -1;
            sprite_tex_handles[logical] = -1;
            if (!render_palette_release_disabled) {
                material = &sprite_materials[handle];
                kind = (material->tcw >> 27) & 7;
                palette = material->palette;
                if (material_palette_source && (kind == 5 || kind == 6) && palette < palette_count)
                    render_palette_release(palette);
            }
        }
    }
    return 0;
}

void sprite_texture_release_direct(TextureEntry *list, int *palettes, int index)
{
    sprite_texture_release_entry(list, palettes, index, 0);
}

int sprite_texture_release_remapped(TextureEntry *list, int *palettes, int index)
{
    return sprite_texture_release_entry(list, palettes, index, 1);
}

int sprite_texture_release_list(TextureEntry *list, int *palettes)
{
    TextureEntry *entry;
    int i, result = 0;

    for (i = 0, entry = list; entry->type != -1; entry++, i++)
        result |= sprite_texture_release_entry(list, palettes, i, 0);
    return result;
}

int sprite_texture_release_list_remapped(TextureEntry *list, int *palettes)
{
    TextureEntry *entry;
    int i, result = 0;

    for (i = 0, entry = list; entry->type != -1; entry++, i++)
        result |= sprite_texture_release_entry(list, palettes, i, 1);
    return result;
}

void sprite_set_screen_size(float width, float height)
{
    sprite_screen_scale[0] = 1.0f / width;
    sprite_screen_scale[1] = 1.0f / height;
    sprite_screen_size[0] = width;
    sprite_screen_size[1] = height;
}

void sprite_get_screen_size(float *width, float *height)
{
    *width = sprite_screen_size[0];
    *height = sprite_screen_size[1];
}

int sprite_submit_quad(Sprite *sprite)
{
    int handle, blend, list, i, selection;
    u32 flags, position, color, u0, u1, v0, v1;
    SpriteMaterial *material;
    StateBits *sb;
    u32 *queue;
    float alpha, half_width, half_height, reciprocal_z, sine, cosine;
    float x[4], y[4], sx, sy, tu0, tu1, tv0, tv1;
    union {
        float f;
        u32 u;
    } bits;

    if (sprite->texture >= sprite_tex_count)
        return -1;
    if ((handle = sprite_tex_handles[sprite->texture]) == -1)
        return 0;
    material = &sprite_materials[handle];
    switch (sprite->list) {
    default:
        alpha = sprite->alpha;
        blend = 0;
        if (alpha < 1.0f || material->translucent)
            blend = 1;
        break;
    case 0:
        blend = 0;
        break;
    case 2:
    case 4:
        alpha = sprite->alpha;
        blend = 1;
        break;
    }
    half_width = material->width * sprite->scale_x * 0.5f;
    half_height = material->height * sprite->scale_y * 0.5f;
    reciprocal_z = 1.0f / sprite->z;
    sine = math_sin_angle16(sprite->angle);
    cosine = math_cos_angle16(sprite->angle);
    sprite_transform_corners(sprite, x, y, half_width, half_height, sine, cosine);
    sx = sprite_screen_scale[0] * render_viewport_width;
    sy = sprite_screen_scale[1] * render_viewport_height;
    for (i = 0; i < 4; i++) {
        x[i] *= sx;
        y[i] *= sy;
    }
    material->command &= 0xf8fcffff;
    material->mode &= 0x1fffffff;
    material->tsp &= 0x03278fff;
    if (!(sprite->flags & 0x800))
        material->tsp |= 0x00800000;
    if (sprite->flags & 0x1000)
        material->tsp |= 0x2000;
    if (sprite->flags & 0x10000)
        material->tsp |= 0x1000;
    selection = (sprite->flags >> 8) & 7;
    if (!selection)
        selection = 4;
    material->mode |= selection << 29;
    if (blend) {
        if (sprite->list == 4) {
            material->tsp |= 0x94100000;
            material->command |= 0x04000000;
        } else {
            material->tsp |= ((render_blend_factor_bits ^ 0xfc) << 24) | 0x00100000;
            material->command |= 0x02000000;
        }
    } else {
        material->tsp |= 0x20080000;
        alpha = 1.0f;
    }
    if (sprite->flags & 0x2000)
        material->color = sprite_pack_argb_color(alpha, render_color_scale.x, render_color_scale.y,
                                                 render_color_scale.z);
    else if (sprite->flags & 0x20000)
        material->color = (sprite_pack_alpha_byte(alpha) << 24) | sprite->color;
    else
        material->color = sprite_pack_argb_color(alpha, 1.0f, 1.0f, 1.0f);
    flags = sprite->flags & 0x30;
    tu0 = sprite->u0;
    tu1 = sprite->u1;
    if (flags & 0x10) {
        tu0 = 1.0f - tu0;
        tu1 = 1.0f - tu1;
    }
    tv0 = sprite->v0;
    tv1 = sprite->v1;
    if (!(flags & 0x20)) {
        tv0 = 1.0f - tv0;
        tv1 = 1.0f - tv1;
    }
    switch (sprite->flags & 0xc000) {
    case 0x8000:
        material->command |= 0x20000;
        break;
    case 0xc000:
        material->command |= 0x30000;
        break;
    }
    bits.f = tu0;
    u0 = bits.u & 0xffff0000;
    bits.f = tu1;
    u1 = bits.u & 0xffff0000;
    bits.f = tv0;
    v0 = bits.u >> 16;
    bits.f = tv1;
    v1 = bits.u >> 16;
    if ((list = sprite->list) == -1)
        list = blend ? 2 : 0;
    position = render_list_counters[list];
    *(u32 *)0xff00003c = *(u32 *)0xff000038 = position >> 24;
    queue = (u32 *)((position & 0x03ffffff) | 0xe0000000);
    sb = &render_material_control;
    if (sprite->flags & 0x20000)
        queue[0] = material->command | sb->state | 4;
    else
        queue[0] = material->command | sb->state;
    queue[1] = material->mode;
    queue[2] = material->tsp | sb->format;
    queue[3] = material->tcw;
    queue[4] = material->color;
    queue[5] = (sprite_pack_alpha_byte(alpha) << 24) | sprite->offset_color;
    _builtin_prefetch(queue);
    queue += 8;
    queue[0] = 0xf0000000;
    queue[1] = ((u32 *)x)[0];
    queue[2] = ((u32 *)y)[0];
    *(float *)&queue[3] = reciprocal_z;
    queue[4] = ((u32 *)x)[1];
    queue[5] = ((u32 *)y)[1];
    *(float *)&queue[6] = reciprocal_z;
    queue[7] = ((u32 *)x)[2];
    queue[8] = ((u32 *)y)[2];
    *(float *)&queue[9] = reciprocal_z;
    queue[10] = ((u32 *)x)[3];
    queue[11] = ((u32 *)y)[3];
    queue[12] = 0x53500000 | handle;
    queue[13] = u0 | v0;
    queue[14] = u1 | v0;
    queue[15] = u1 | v1;
    _builtin_prefetch(queue);
    queue += 8;
    _builtin_prefetch(queue);
    queue += 8;
    render_list_counters[list] =
        (render_list_counters[list] & 0xfc000000) | ((u32)queue & 0x03ffffff);
    return 0;
}

int sprite_texture_set_palette(int index, int value)
{
    int palette, handle, old_palette, allocation, amount;
    SpriteMaterial *material;
    PaletteRecord *record;
    PaletteDefinition *definition;
    u32 kind;

    index += tex_slot_base;
    handle = sprite_tex_handles[index];
    material = &sprite_materials[handle];
    kind = (material->tcw >> 27) & 7;
    if (render_palette_release_disabled) {
        if (kind == 5 || kind == 6) {
            old_palette = (material->tcw >> 21) & 63;
            material->tcw = (material->tcw & 0xf81fffff) | (value << 21);
        }
        return old_palette;
    }
    if (!material_palette_source || kind != 5 && kind != 6)
        return old_palette;
    old_palette = material->palette;
    render_palette_release(material->palette);
    material->palette = 0xffff;
    palette = value;
    if (palette >= render_view_state.palette_count)
        return old_palette;
    material->palette = palette;
    record = (PaletteRecord *)render_view_state.palettes;
    definition = &material_palette_source[palette];
    if ((record += palette)->users) {
        record->users++;
        allocation = record->value;
    } else {
        record->bank = *(u8 *)&definition->format;
        record->blocks = (definition->size + 15) >> 4;
        record->users = 1;
        record->id = palette;
        amount = definition->size;
        allocation = render_palette_find_free_blocks(definition->format, amount);
        if (allocation >= 0) {
            record->value = allocation;
            render_palette_mark_blocks_used(allocation, amount);
            render_palette_store_entries(allocation * 16, definition->data, amount);
        } else
            allocation = 0;
    }
    material->tcw = (material->tcw & 0xf81fffff) | (allocation << 21);
    return old_palette;
}

void sprite_transform_corners(Sprite *sprite, float *x, float *y, float half_width,
                              float half_height, float sine, float cosine)
{
    CornerTable corners;
    register float *corner;
    register float wc, hs;
    float dx, dy, px, py;
    int flags, i;

    wc = half_width * cosine;
    hs = half_height * sine;
    half_height *= cosine;
    half_width *= sine;
    corner = corners.v;
    corners = sprite_corner_table;
    if ((sprite->flags & 15) == 0) {
        sine = 1.0f;
        cosine = 1.0f;
    } else {
        sine = (float)((flags = sprite->flags) & 3);
        cosine = (float)((flags >> 2) & 3);
    }
    for (i = 0; i < 4; i++) {
        dx = *corner++;
        dy = *corner++;
        dy -= cosine;
        dx -= sine;
        px = sprite->x;
        py = sprite->y;
        if (dx != 0.0f) {
            px += wc * dx;
            py += -(half_width * dx);
        }
        if (dy != 0.0f) {
            px += dy * hs;
            py += dy * half_height;
        }
        *x++ = px;
        *y++ = py;
    }
}

u32 sprite_pack_argb_color(float a, float r, float g, float b)
{
    register u32 ia, ir, ig, ib;
    u32 color;

    a *= 255.0f;
    r *= 255.0f;
    g *= 255.0f;
    b *= 255.0f;
    ia = (u32)a;
    ir = (u32)r;
    ig = (u32)g;
    ib = (u32)b;
    if (ia > 255)
        ia = 255;
    else if (ia < 0)
        ia = 0;
    if (ir > 255)
        ir = 255;
    else if (ir < 0)
        ir = 0;
    if (ig > 255)
        ig = 255;
    else if (ig < 0)
        ig = 0;
    if (ib > 255)
        ib = 255;
    else if (ib < 0)
        ib = 0;
    color = ((((ia << 8) | ir) << 8 | ig) << 8) | ib;
    return color;
}

void sprite_material_bind_surface(SpriteMaterial *material, int surface)
{
    u32 kind;

    material->command = 0xa0000009;
    material->mode = 0;
    material->tsp = 0x4c0;
    material->tcw = 0;
    texture_context_bind_surface(material, surface);
    kind = (material->tcw >> 27) & 7;
    material->translucent = 0;
    switch (kind) {
    case 0:
    case 2:
    case 5:
    case 6:
        material->translucent = 1;
        break;
    }
    material->width = sprite_texture_sizes[(material->tsp >> 3) & 7];
    material->height = sprite_texture_sizes[material->tsp & 7];
}

int sprite_material_alloc_handle(void)
{
    int i, j;
    u32 bit;
    int word;

    for (i = 0; i < (sprite_material_count + 31) / 32; i++) {
        word = sprite_material_bits[i];
        if (word != 0xffffffff) {
            for (j = 0, bit = 1;; bit <<= 1, j++) {
                if (!(word & bit)) {
                    sprite_material_bits[i] |= bit;
                    return i * 32 + j;
                }
            }
        }
    }
    return -1;
}

void sprite_material_free_handle(int handle)
{
    u32 bit;

    bit = 1 << (handle & 31);
    handle >>= 5;
    sprite_material_bits[handle] &= ~bit;
}

u32 sprite_pack_alpha_byte(float a)
{
    u32 value;

    a *= 255.0f;
    value = (u32)a;
    if (value > 255)
        value = 255;
    return value;
}
