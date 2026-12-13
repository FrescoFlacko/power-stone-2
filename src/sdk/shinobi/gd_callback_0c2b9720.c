/* @unit 0c2b9720-0c2b9760 @fill 00 @poolalign 32 */
#include "abi_data.h"
#define gd_callback_state (gd_callback_state.callback)
int kamui_set_pixel_clipping(int a4, int a5, int a6, int a7)
{
    gd_callback_state.a = a4;
    gd_callback_state.c = a6;
    gd_callback_state.b = a5;
    gd_callback_state.d = a7;
    return 0;
}
