/* @unit 0c2b96c0-0c2b9720 @fill 00 @poolalign 32 */
typedef struct {
    unsigned int current, dirty, background[2];
    float depth;
    int stride, alpha_enabled, alpha_reference;
    float culling;
} RenderState;

extern RenderState km_pending_render_state;

int kamui_stage_culling_value(float culling)
{
    unsigned int mask = 2;

    km_pending_render_state.current |= mask;
    km_pending_render_state.culling = culling;
    if (mask & 1) {
        register unsigned long offset = 0;
        unsigned int background_bit = 1;
        do {
            *(unsigned int *)((char *)km_pending_render_state.background + offset) |= background_bit;
            offset += 4;
        } while (offset < sizeof(km_pending_render_state.background));
    } else {
        km_pending_render_state.dirty |= mask;
    }
    km_pending_render_state.current &= ~mask;
    return 120;
}
