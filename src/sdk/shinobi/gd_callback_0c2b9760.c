/* @unit 0c2b9760-0c2b97a0 @fill 00 @poolalign 32 */
#include "abi_data.h"
#define gd_callback_state (gd_callback_state.callback)
int kamui_set_region_clipping(int a4, int a5, int a6, int a7)
{
    gd_callback_state.e = a4;
    gd_callback_state.g = a6;
    gd_callback_state.f = a5;
    gd_callback_state.h = a7;
    return 0;
}
