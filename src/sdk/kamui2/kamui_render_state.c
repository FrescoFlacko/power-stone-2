/* @unit 0c2ceea0-0c2cef80 @fill 00 @poolalign 32 */
typedef struct {
    unsigned current, dirty, background[2];
    float depth;
    int stride, width, height;
    float culling;
    int reg24, reg28, reg2c;
} RenderState;
extern RenderState km_pending_render_state;
void kamui_set_background_depth(int, float);
void kmySetBGPlane(int);
void kmySetCullingValue(float);
void kamui_set_cheap_shadow_mode(int, int);
void kmySetStrideWidth(int);
void kamui_set_color_clamp_max(int);
void kamui_set_color_clamp_min(int);
void kamui_set_punch_through_threshold(int);
int kmiSetupRender(int index, int context)
{
    unsigned dirty = km_pending_render_state.dirty;

    dirty &= ~km_pending_render_state.current;
    km_pending_render_state.dirty = 0;
    if (km_pending_render_state.background[index] & 1) {
        kamui_set_background_depth(context, km_pending_render_state.depth);
        kmySetBGPlane(context);
        km_pending_render_state.background[index] &= ~1;
    }
    if (2 & dirty) kmySetCullingValue(km_pending_render_state.culling);
    if (4 & dirty) kamui_set_cheap_shadow_mode(km_pending_render_state.width, km_pending_render_state.height);
    if (8 & dirty) kmySetStrideWidth(km_pending_render_state.stride);
    if (16 & dirty) kamui_set_color_clamp_max(km_pending_render_state.reg24);
    if (32 & dirty) kamui_set_color_clamp_min(km_pending_render_state.reg28);
    if (dirty & 64) kamui_set_punch_through_threshold(km_pending_render_state.reg2c);
    return 0;
}
