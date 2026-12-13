/* @unit 0c177350-0c1773c4 @fill 00 -align16 */
#include "ps2_types.h"
#include "ps2_render_display.h"
extern int kmSetPaletteData(const void *);
extern int kmSetPaletteMode(int);
extern const int render_palette_mode_table[];
extern int render_palette_release_disabled;

extern RenderViewState render_view_state;
extern u8 render_palette_pending_mode;
extern const u32 render_palette_pending_data[];
#define PALETTE_DIRTY render_view_state.palette_dirty
#define PALETTE_MODE render_palette_pending_mode
#define PALETTE_DATA render_palette_pending_data

void render_upload_pending_palette(void)
{
    if (PALETTE_DIRTY != 0) {
        PALETTE_DIRTY = 0;
        kmSetPaletteData(PALETTE_DATA);
        return;
    }
}

void render_set_palette_mode(int mode)
{
    PALETTE_MODE = mode;
    kmSetPaletteMode(render_palette_mode_table[mode]);
}

void render_set_palette_release_disabled(unsigned int disabled)
{
    render_palette_release_disabled = disabled;
}
