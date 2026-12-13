/* @unit 0c2b9620-0c2b96a4 @fill 00 @poolalign 32 */
typedef struct {
    int current;
    unsigned dirty, background[2];
    float depth;
    int stride, width, height;
    float culling;
    unsigned reg24, reg28;
} RenderState;

typedef struct { unsigned value; } RenderWord;
extern RenderState km_pending_render_state;

int kamui_stage_render_register_pair(RenderWord reg24, RenderWord reg28)
{
    unsigned mask = 32;
    unsigned background_bit = 1;
    unsigned long limit;

    int current;
    km_pending_render_state.current = (current = km_pending_render_state.current | 16, current | mask);
    km_pending_render_state.reg24 = reg24.value;
    km_pending_render_state.reg28 = reg28.value;
    limit = sizeof(km_pending_render_state.background);
    if (mask & 1) {
        unsigned long offset;
        for (offset = 0; offset < limit; offset += 4) {
            *(unsigned *)((char *)km_pending_render_state.background + offset) |= background_bit;
        }
    } else {
        km_pending_render_state.dirty |= mask;
    }
    if (16u & 1) {
        unsigned long offset;
        for (offset = 0; offset < limit; offset += 4) {
            *(unsigned *)((char *)km_pending_render_state.background + offset) |= background_bit;
        }
    } else {
        km_pending_render_state.dirty |= 16u;
    }
    km_pending_render_state.current &= ~mask;
    km_pending_render_state.current &= ~16u;
    return 0;
}
