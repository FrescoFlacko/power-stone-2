/* @unit 0c17a6d0-0c17a7b0 @fill 00 -align16 */
#include "ps2_render_display.h"
extern RenderMaterialControl render_material_control;

void render_set_material_control_bits16(int value)
{
    render_material_control.state &= 0xfffcffff;
    render_material_control.state |= value << 16;
}

void FUN_0c17a6f0(int value)
{
    render_material_control.state &= 0xffffff3f;
    render_material_control.state |= value << 6;
}

void FUN_0c17a710(int value)
{
    render_material_control.format &= 0xff3fffff;
    render_material_control.format |= value << 22;
}

void FUN_0c17a730(int value)
{
    render_material_control.format &= 0xffdfffff;
    render_material_control.format |= value << 21;
}

void FUN_0c17a750(int value)
{
    render_material_control.format &= 0xfffff0ff;
    render_material_control.format |= value << 8;
}

void render_set_material_control_bit31(int enabled)
{
    if (enabled == 0)
        render_material_control.state &= 0x7fffffff;
    else
        render_material_control.state |= 0x80000000;
}
