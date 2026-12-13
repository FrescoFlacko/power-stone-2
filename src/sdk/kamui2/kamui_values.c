/* @unit 0c2e1dc0-0c2e1e20 @fill 00 @poolalign 32 */
#include "abi_data.h"
typedef ABI_KamuiValues KamuiValues;
int kamui_set_dma_error_callback(int index, int value)
{
    switch (index) {
    case 0:
        kamui_values.value[0] = value;
        break;
    case 1:
        kamui_values.value[1] = value;
        break;
    default:
        return 0xeeee;
    }
    return 0;
}
