/* @unit 0c2b7f00-0c2b7f40 @fill 00 @poolalign 32 */
#include "abi_data.h"
#define gd_callback_state (gd_callback_state.count)
int kamui_set_wait_vsync_count(int count)
{
    if (count <= 0) {
        count = -count;
        gd_callback_state.limit = count + 1;
    }
    gd_callback_state.count = count - 1;
    return 0;
}
