/* @unit 0c186b00-0c1874ac @fill 00 -align16 -macsave=1 */
#include "ps2_types.h"
#include "ps2_render.h"
#include "ps2_render_display.h"

typedef struct {
    u32 *positions;
    void *header;
    u32 *header_info;
} QueueContext;
typedef struct {
    u32 command;
    float x, y, reciprocal_z, u, v;
    u32 color, offset_color;
} Vertex;
typedef struct {
    short value;
    signed char mode;
    signed char blocks;
    short used;
    short id;
} PaletteEntry;

typedef RenderStripContext Material;


extern u32 render_untextured_material_default[];
extern u32 render_untextured_material_fmt[];
extern u32 render_textured_material_a[];
extern u32 render_textured_material_b[];
extern u32 render_textured_material_offset_a[];
extern u32 render_textured_material_offset_b[];
extern int render_palette_release_disabled;
extern u32 render_untextured_format_info[][2];

extern unsigned int display_render_list;
#define display_render_list (*(QueueContext *)&display_render_list) /* this unit's view */
extern TextureSlot *tex_slots;
extern TextureSurface *tex_surfaces;
extern RenderStripContext *render_strip_context;
extern RenderMaterialControl render_material_control;
extern u32 render_blend_factor_bits;
extern RenderViewState render_view_state;
extern int render_material_alpha_mode;
extern int render_texture_mode;

extern int kamui_process_vertex_render_state(void *);
extern int kamui_pack_material_parameters(void *, void *);
extern int kamui_mem_copy(void *, const void *, u32);
extern void matrix_transform_point_xyz(const float *, float *);
extern void _builtin_prefetch(void *);

void render_submit_untextured_strip_default(int count, float *vertices);
void render_submit_untextured_strip_fmt(int count, int format, float *vertices);
void render_submit_textured_strip_a(int count, float *vertices, int texture);
void render_submit_textured_strip_b(int count, float *vertices, int texture);
void render_submit_textured_strip_offset_a(int count, float *vertices, int texture);
void render_submit_textured_strip_offset_b(int count, float *vertices, int texture);
void render_setup_untextured_material(const u32 *parameters);
int render_setup_textured_material(u32 *parameters, int texture);
void render_queue_untextured_vertices(int count, int format, float *vertices);
void render_queue_textured_vertices(int count, float *vertices);
void render_queue_textured_vertices_offset(int count, float *vertices);

typedef struct {
    u32 pad0;
    u32 pad4;
    u32 field8;
} TextureDesc;
typedef struct {
    short pad0;
    short mode;
    void *data;
    int count;
} PaletteInfo;
extern u32 render_untextured_material_a[];
extern u32 render_untextured_material_b[];
extern int render_texture_error_state;
extern int texture_slot_alloc(void);
extern int texture_surface_create_and_load(TextureDesc *, int, u32);
extern void texture_surface_refresh_words(int);
extern int kmFreeTexture(TextureSurface *);
extern void texture_slot_free(int);
extern int render_palette_find_free_blocks(int, int);
extern void render_palette_mark_blocks_used(int, int);
extern void render_palette_store_entries(int, void *, int);
extern void render_palette_release(int);

void render_texture_error_state_reset(void)
{
    render_texture_error_state = 0;
    render_texture_mode = 0;
}

void render_texture_mode_set(int value)
{
    render_texture_mode = value;
}

int render_texture_slot_acquire(int id, TextureDesc *desc)
{
    int slot;
    TextureSurface *surf;
    if (tex_slots[id].used == 0) {
        tex_slots[id].surface = texture_slot_alloc();
    }
    tex_slots[id].used++;
    slot = tex_slots[id].surface;
    surf = &tex_surfaces[slot];
    if (surf->loaded == 0) {
        int status = texture_surface_create_and_load(desc, slot, desc->field8);
        if (status != 0) {
            render_texture_error_state = 1;
            return 1;
        }
        texture_surface_refresh_words(slot);
        surf->link = slot;
        surf->loaded++;
        return 0;
    }
    surf->loaded++;
    return 0;
}

void render_texture_slot_release(int id)
{
    int slot;
    TextureSurface *surf;
    if (tex_slots[id].used > 0) {
        tex_slots[id].used--;
        if (tex_slots[id].used == 0) {
            slot = tex_slots[id].surface;
            surf = &tex_surfaces[slot];
            if (surf->bound == 0) {
                int status = kmFreeTexture(surf);
                if (status != 0) {
                    render_texture_error_state = 2;
                    for (;;) {
                    }
                }
            }
            surf->loaded = 0;
            surf->link = -1;
            texture_slot_free(slot);
            tex_slots[id].surface = -1;
        }
    }
}

int render_palette_slot_acquire(int index, PaletteInfo *info)
{
    PaletteEntry *entry;
    int block;
    if (render_palette_release_disabled != 0) {
        return 0;
    }
    if (index < render_view_state.palette_count) {
        entry = &((PaletteEntry *)render_view_state.palettes)[index];
        if (entry->used != 0) {
            entry->used++;
            return 0;
        }
        block = render_palette_find_free_blocks(info->mode, info->count);
        if (block >= 0) {
            entry->mode = (signed char)info->mode;
            entry->blocks = (signed char)((info->count + 15) >> 4);
            entry->used = 1;
            entry->id = (short)index;
            entry->value = (short)block;
            render_palette_mark_blocks_used(block, info->count);
            render_palette_store_entries(block << 4, info->data, info->count);
            return 0;
        }
    }
    return 1;
}

void render_palette_slot_release(int index)
{
    if (render_palette_release_disabled != 0) {
        return;
    }
    if (index < render_view_state.palette_count) {
        render_palette_release(index);
    }
}

void render_material_alpha_mode_set(int value)
{
    render_material_alpha_mode = value;
}

void render_submit_untextured_strip_a(int count, float *vertices)
{
    render_setup_untextured_material(render_untextured_material_a);
    render_queue_untextured_vertices(count, 0, vertices);
}

void render_submit_untextured_strip_b(int count, int format, float *vertices)
{
    render_setup_untextured_material(render_untextured_material_b);
    render_queue_untextured_vertices(count, format, vertices);
}

void render_submit_untextured_strip_default(int count, float *vertices)
{
    render_setup_untextured_material(render_untextured_material_default);
    render_queue_untextured_vertices(count, 0, vertices);
}

void render_submit_untextured_strip_fmt(int count, int format, float *vertices)
{
    render_setup_untextured_material(render_untextured_material_fmt);
    render_queue_untextured_vertices(count, format, vertices);
}

void render_submit_textured_strip_a(int count, float *vertices, int texture)
{
    int result = render_setup_textured_material(render_textured_material_a, texture);
    if (result == 0)
        render_queue_textured_vertices(count, vertices);
}

void render_submit_textured_strip_b(int count, float *vertices, int texture)
{
    int result = render_setup_textured_material(render_textured_material_b, texture);
    if (result == 0)
        render_queue_textured_vertices(count, vertices);
}

void render_submit_textured_strip_offset_a(int count, float *vertices, int texture)
{
    int result = render_setup_textured_material(render_textured_material_offset_a, texture);
    if (result == 0)
        render_queue_textured_vertices_offset(count, vertices);
}

void render_submit_textured_strip_offset_b(int count, float *vertices, int texture)
{
    int result = render_setup_textured_material(render_textured_material_offset_b, texture);
    if (result == 0)
        render_queue_textured_vertices_offset(count, vertices);
}

void render_setup_untextured_material(const u32 *parameters)
{
    render_strip_context->control = 0x00600608;
    render_strip_context->listType = *parameters++;
    render_strip_context->userClip = *parameters++;
    render_strip_context->colorType = *parameters++;
    render_strip_context->alphaMode = *parameters++;
    render_strip_context->textureMode = *parameters;
    kamui_process_vertex_render_state(render_strip_context);
    render_strip_context->state &= 0xfffcff3f;
    render_strip_context->state |= render_material_control.state;
    render_strip_context->tsp &= 0x031ff0ff;
    render_strip_context->tsp |=
        render_material_control.format | ((render_blend_factor_bits ^ 0xfc) << 24);
    kamui_pack_material_parameters(&display_render_list, render_strip_context);
}

int render_setup_textured_material(u32 *parameters, int texture)
{
    int surface;
    int palette;
    PaletteEntry *entry;
    Material *material;
    u32 bits;
    if (tex_slots[texture].used == 0)
        return 1;
    surface = tex_slots[texture].surface;
    render_strip_context->source = tex_surfaces + surface;
    render_strip_context->control = 0x00600608;
    render_strip_context->listType = parameters[0];
    render_strip_context->userClip = parameters[1];
    render_strip_context->colorType = parameters[2];
    render_strip_context->alphaMode = parameters[3];
    render_strip_context->textureMode = parameters[4];
    switch (((int)tex_surfaces[surface].tcw >> 27) & 7) {
    case 5:
    case 6:
        render_strip_context->control |= 0x80000;
        palette = render_material_alpha_mode;
        if (render_palette_release_disabled)
            render_strip_context->palette = palette;
        else if (palette < render_view_state.palette_count) {
            entry = (PaletteEntry *)render_view_state.palettes + palette;
            if (entry->used != 0) {
                render_strip_context->palette = entry->value;
            }
        }
        break;
    }
    kamui_process_vertex_render_state(render_strip_context);
    render_strip_context->state &= 0xfffcff3f;
    render_strip_context->state |= render_material_control.state;
    render_strip_context->tsp &= 0x031ff0ff;
    material = render_strip_context;
    if (!parameters[0])
        material->tsp |= render_material_control.format | 0x20000000;
    else
        material->tsp |= render_material_control.format | ((render_blend_factor_bits ^ 0xfc) << 24);
    kamui_pack_material_parameters(&display_render_list, render_strip_context);
    if (0U) {
        render_strip_context->pad04 = 0x12345678;
        render_strip_context->userClip = 0x12345678;
    }
    return 0;
}
void render_queue_untextured_vertices(int count, int format, float *vertices)
{
    u32 *format_info = render_untextured_format_info[format];
    QueueContext *ctx = &display_render_list;
    int buffer_index = ctx->header_info[0];
    u32 position = ctx->positions[buffer_index];
    u32 bytes = ctx->header_info[1];
    u32 *queue;
    Vertex vertex;
    u32 *color_ptr;
    if (0U) {
        bytes += (bytes >> 1) + bytes;
        render_palette_release_disabled = (int)ctx->positions + (int)ctx->header;
    }
    *((u32 *)0xff000038) = *((u32 *)0xff00003c) = position >> 24;
    queue = (u32 *)((position & 0x03ffffff) | 0xe0000000);
    kamui_mem_copy(queue, ctx->header, bytes);
    _builtin_prefetch(queue);
    if (bytes == 64)
        _builtin_prefetch(queue + 8);
    ctx->positions[buffer_index] += (bytes >> 2) << 2;
    vertex.command = 0xe0000000;
    color_ptr = format_info + 1;
    if (count > 0)
        do {
            if (count == 1)
                vertex.command = 0xf0000000;
            if (render_texture_mode) {
                matrix_transform_point_xyz(vertices, &vertex.x);
                vertex.reciprocal_z = 1.0f / vertex.reciprocal_z;
            } else {
                vertex.x = vertices[0];
                vertex.y = vertices[1];
                vertex.reciprocal_z = 1.0f / vertices[2];
            }
            vertex.color = ((u32 *)vertices)[*color_ptr];
            buffer_index = ctx->header_info[0];
            position = ctx->positions[buffer_index];
            *((u32 *)0xff000038) = *((u32 *)0xff00003c) = position >> 24;
            queue = (u32 *)((position & 0x03ffffff) | 0xe0000000);
            kamui_mem_copy(queue, &vertex, 32);
            _builtin_prefetch(queue);
            if (0U) {
            }
            ctx->positions[buffer_index] += 32;
            vertices += format_info[0];
        } while ((--count) > 0);
}

void render_queue_textured_vertices(int count, float *vertices)
{
    QueueContext *ctx = &display_render_list;
    u32 index = ctx->header_info[0];
    u32 position = ctx->positions[index];
    u32 bytes = ctx->header_info[1];
    u32 *queue;
    Vertex vertex;
    if (0U)
        bytes += (bytes >> 1) + bytes + bytes + bytes;
    *((u32 *)0xff000038) = *((u32 *)0xff00003c) = position >> 24;
    queue = (u32 *)((position & 0x03ffffff) | 0xe0000000);
    kamui_mem_copy(queue, ctx->header, bytes);
    _builtin_prefetch(queue);
    if (bytes == 64)
        _builtin_prefetch(queue + 8);
    ctx->positions[index] += (bytes >> 2) << 2;
    vertex.command = 0xe0000000;
    if (count > 0)
        do {
            if (count == 1)
                vertex.command = 0xf0000000;
            if (render_texture_mode) {
                matrix_transform_point_xyz(vertices, &vertex.x);
                vertex.reciprocal_z = 1.0f / vertex.reciprocal_z;
            } else {
                vertex.x = vertices[0];
                vertex.y = vertices[1];
                vertex.reciprocal_z = 1.0f / vertices[2];
            }
            vertex.u = vertices[3];
            vertex.v = vertices[4];
            vertex.color = ((u32 *)vertices)[5];
            index = ctx->header_info[0];
            position = ctx->positions[index];
            *((u32 *)0xff000038) = *((u32 *)0xff00003c) = position >> 24;
            queue = (u32 *)((position & 0x03ffffff) | 0xe0000000);
            kamui_mem_copy(queue, &vertex, 32);
            _builtin_prefetch(queue);
            if (0U) {
            }
            ctx->positions[index] += 32;
            vertices = vertices + 7;
        } while ((--count) > 0);
    if (0U) {
        render_material_alpha_mode = count;
        render_material_alpha_mode = count;
        render_material_alpha_mode = 0xe0000000;
        render_material_alpha_mode = 0xe0000000;
        render_material_alpha_mode = 0x03ffffff;
        render_material_alpha_mode = 0x03ffffff;
        *((u32 *)0xff00003c) = 0;
    }
}

void render_queue_textured_vertices_offset(int count, float *vertices)
{
    QueueContext *ctx = &display_render_list;
    u32 index = ctx->header_info[0];
    u32 position = ctx->positions[index];
    u32 bytes = ctx->header_info[1];
    u32 *queue;
    Vertex vertex;
    if (0U)
        bytes += (bytes >> 1) + bytes + bytes + bytes;
    *((u32 *)0xff000038) = *((u32 *)0xff00003c) = position >> 24;
    queue = (u32 *)((position & 0x03ffffff) | 0xe0000000);
    kamui_mem_copy(queue, ctx->header, bytes);
    _builtin_prefetch(queue);
    if (bytes == 64)
        _builtin_prefetch(queue + 8);
    ctx->positions[index] += (bytes >> 2) << 2;
    vertex.command = 0xe0000000;
    if (count > 0)
        do {
            if (count == 1)
                vertex.command = 0xf0000000;
            if (render_texture_mode) {
                matrix_transform_point_xyz(vertices, &vertex.x);
                vertex.reciprocal_z = 1.0f / vertex.reciprocal_z;
            } else {
                vertex.x = vertices[0];
                vertex.y = vertices[1];
                vertex.reciprocal_z = 1.0f / vertices[2];
            }
            vertex.u = vertices[3];
            vertex.v = vertices[4];
            vertex.color = ((u32 *)vertices)[5];
            vertex.offset_color = ((u32 *)vertices)[6];
            index = ctx->header_info[0];
            position = ctx->positions[index];
            *((u32 *)0xff000038) = *((u32 *)0xff00003c) = position >> 24;
            queue = (u32 *)((position & 0x03ffffff) | 0xe0000000);
            kamui_mem_copy(queue, &vertex, 32);
            _builtin_prefetch(queue);
            if (0U) {
            }
            ctx->positions[index] += 32;
            vertices += 7;
        } while ((--count) > 0);
    if (0U) {
        render_material_alpha_mode = count;
        render_material_alpha_mode = count;
        render_material_alpha_mode = 0xe0000000;
        render_material_alpha_mode = 0xe0000000;
        render_material_alpha_mode = 0x03ffffff;
        render_material_alpha_mode = 0x03ffffff;
        *((u32 *)0xff000038) = 0;
    }
}
