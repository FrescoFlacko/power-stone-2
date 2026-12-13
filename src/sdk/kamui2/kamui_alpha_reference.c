/* @unit 0c2b95a0-0c2b9608 @fill 00 @poolalign 32 */
typedef struct {
    unsigned int current, dirty, background[2];
    float depth;
    int stride, alpha_enabled, alpha_reference;
    float culling;
} KamuiPendingRenderState;

extern KamuiPendingRenderState km_pending_render_state;

int kamui_stage_alpha_reference(int reference)
{
    unsigned int mask;
    int enabled, clamped;

    if (reference >= 0)
        enabled = 1;
    else
        enabled = 0;
    clamped = 255;
    if (reference <= clamped)
        clamped = reference;

    mask = 4;
    km_pending_render_state.current |= mask;
    km_pending_render_state.alpha_enabled = enabled;
    km_pending_render_state.alpha_reference = clamped;

    if (mask & 1) {
        unsigned long offset;
        unsigned int background_bit;
        for (background_bit = 1, offset = 0;
             offset < sizeof(km_pending_render_state.background);
             offset += 4) {
            *(unsigned int *)((char *)km_pending_render_state.background + offset) |= background_bit;
        }
    } else {
        km_pending_render_state.dirty |= mask;
    }

    km_pending_render_state.current &= ~mask;
    return 0;
}
