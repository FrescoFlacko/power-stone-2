/* @unit 0c17e740-0c17e7b0 @fill 00:0009 -align16 */
#include "ps2_math.h"
typedef Vec3 RenderVector;
extern RenderVector render_color_scale;
extern RenderVector render_color_scale_secondary;
extern float model_spec_threshold_scale[2];
extern void (*data_0c17ec38[2])(void);
extern void (*data_0c17eca8[2])(void);
extern void model_mesh_draw_opaque(void);
extern void model_mesh_draw_alpha(void);
extern void model_spec_draw_opaque(void);
extern void model_spec_draw_alpha(void);

void render_color_scale_set_both(float x, float y, float z)
{
    render_color_scale.x = x;
    render_color_scale.y = y;
    render_color_scale.z = z;
    render_color_scale_secondary = render_color_scale;
}

void render_color_scale_set_primary(float x, float y, float z)
{
    render_color_scale.x = x;
    render_color_scale.y = y;
    render_color_scale.z = z;
}

void render_color_scale_set_secondary(float x, float y, float z)
{
    render_color_scale_secondary.x = x;
    render_color_scale_secondary.y = y;
    render_color_scale_secondary.z = z;
}

extern unsigned int render_blend_factor_bits;

void render_blend_factors_set_inverted(unsigned int first, unsigned int second)
{
    render_blend_factor_bits = ((~first & 7) << 5) + ((~second & 7) << 2);
}
