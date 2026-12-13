/*
 * ps2_render_display.h - display and render-state blocks shared by the Kamui
 * display system, the projection/viewport code and the debug text printer.
 *
 * C89 / SHC 5.x safe, types only (externs stay in the .c files). Phase 6
 * (p6-render-system): one canonical type per global for globals that only
 * src/game/render and src/game/system units declare.
 *
 *   address       global                          type
 *   0x0c8a6ca4    display_screen_info             DisplayScreenInfo
 *   0x0c8b85c0    render_view_state               RenderViewState
 *   0x0c8b85d8    palette_records                 RenderPaletteRecord *
 *   0x0c868768    render_material_control         RenderMaterialControl
 *   0x0c8a6ae0    render_strip_context            RenderStripContext *
 *   0x0c203544    render_attachment_colors[] (and the model/owner
 *                 attachment colours)             RenderAttachmentColor
 */
#ifndef PS2_RENDER_DISPLAY_H
#define PS2_RENDER_DISPLAY_H

/*
 * Current display mode (12 bytes): render_set_display_mode stores the mode
 * table's width/height and the wide/interlace flags it passes to
 * kmSetDisplayMode; the viewport, clip-tile and debug text code read them.
 */
typedef struct DisplayScreenInfo {
    int reserved; /* +0x00 */
    short width; /* +0x04 pixels */
    short height; /* +0x06 lines */
    short wide; /* +0x08 antialias / wide flag */
    short interlace; /* +0x0a 1 when the mode is interlaced */
} DisplayScreenInfo;

/*
 * Palette allocator record (8 bytes; palette_records[], and the table that
 * render_view_state.palettes points at). render_palette_block_allocator.c
 * owns it; the texture binders and sprite renderer read it through their own
 * record views (signed/unsigned bytes at +0x02/+0x03).
 */
typedef struct RenderPaletteRecord {
    short id; /* +0x00 also: value */
    char tag; /* +0x02 also: bank, kind, mode */
    unsigned char blocks; /* +0x03 16-colour blocks in use */
    short refs; /* +0x04 also: users, used */
    short next; /* +0x06 also: id, index */
} RenderPaletteRecord;

/*
 * Render state block that render_kamui_init_system points GBR at
 * (render_view_state, 0x48 bytes). Each user touches its own members:
 *   +0x00 palette upload pending flag (render_palette_updates.c)
 *   +0x04/+0x18 palette table count and records (palette allocator,
 *         texture binders, sprite renderer)
 *   +0x1c..+0x24 depth range of the current projection (frustum setup,
 *         projection/viewport)
 *   +0x28/+0x44 set to 1.0 / 0 by the Kamui init
 */
typedef struct RenderViewState {
    signed char palette_dirty; /* +0x00 */
    char pad01[3];
    short palette_count; /* +0x04 also: count */
    char pad06[0x18 - 0x06];
    RenderPaletteRecord *palettes; /* +0x18 also: records, entries */
    float near_z; /* +0x1c */
    float far_z; /* +0x20 */
    float inv_near; /* +0x24 1 / near_z */
    float bank_scale; /* +0x28 also: scale */
    char pad2c[0x44 - 0x2c];
    int bank_count; /* +0x44 also: count */
} RenderViewState;

/*
 * Material control words (render_material_control, 8 bytes): state bits
 * ORed into each strip's ISP/TSP state word and format bits ORed into its
 * texture control word; render_material_control_setters.c sets the fields.
 */
typedef struct RenderMaterialControl {
    unsigned int state; /* +0x00 also: low */
    unsigned int format; /* +0x04 also: high */
} RenderMaterialControl;

/*
 * Kamui strip context that render_strip_context points at (the scene
 * context's strip block, 0x9c bytes). Kamui display code fills the list,
 * clip, colour, alpha and texture modes from render_strip_presets[] and
 * patches the ISP/TSP words; the primitive queue binds a texture surface and
 * palette and ORs in render_material_control. Names follow the Kamui view;
 * the primitive queue's names are listed after "also".
 */
typedef struct RenderStripContext {
    unsigned int control; /* +0x00 */
    unsigned int pad04; /* +0x04 the primitive queue's debug fill writes 0x12345678 */
    unsigned int listType; /* +0x08 also: mode */
    unsigned int userClip; /* +0x0c also: color */
    unsigned int pad10[4];
    unsigned int colorType; /* +0x20 also: blending */
    unsigned int pad24[7];
    unsigned int textureMode; /* +0x40 also: depth */
    unsigned int alphaMode; /* +0x44 also: alpha */
    unsigned int pad48[3];
    unsigned int filterMode; /* +0x54 */
    unsigned int pad58[4];
    unsigned int palette; /* +0x68 */
    struct TextureSurface *source; /* +0x6c */
    unsigned int pad70[8];
    unsigned int state; /* +0x90 */
    unsigned int ispTsp; /* +0x94 */
    unsigned int tsp; /* +0x98 also: format */
} RenderStripContext;

/*
 * Attachment effect colour (16 bytes, one word per channel) that the
 * attachment spawners pass to render_effect_allocate:
 * render_attachment_colors[], render_model_attachment_color,
 * render_owner_attachment_color, render_owner_attachment_colors[].
 */
typedef struct RenderAttachmentColor {
    unsigned int r, g, b, a;
} RenderAttachmentColor;

#endif /* PS2_RENDER_DISPLAY_H */
