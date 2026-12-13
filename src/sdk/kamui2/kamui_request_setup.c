/* @unit 0c2b6520-0c2b6580 @fill 00 @poolalign 32 */
#include "abi_data.h"
typedef ABI_GDRequestState RequestState;
#define gd_callback_state (gd_callback_state.request)
int kamui_select_pal_display_scale(int, int, int, int);
int kamui_set_antialias_filter_mode(int mode, int param)
{
    gd_callback_state.mode = mode;
    kamui_select_pal_display_scale(gd_callback_state.work, param,
        (int)gd_callback_state.request, (int)gd_callback_state.output);
    gd_callback_state.flags = (int)gd_callback_state.flags | 3;
    return 0;
}
