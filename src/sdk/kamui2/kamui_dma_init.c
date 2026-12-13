/* @unit 0c2c8b80-0c2c8c80 @fill 00 @poolalign 32 */
#include "abi_data.h"
typedef ABI_KamuiValues DMAWork;
extern DMAWork *kamui_dma_work;
extern int kamui_zero_memory(int, int);
typedef int (*Callback)(int);
extern int kmyConnectInterrupt(int, Callback, int);
extern int kamui_dma_complete_callback(int *);
extern int kmiCallbackError(int);
int kmyInitDMADevice(void)
{
    Callback handler;
    int mask = _builtin_get_imask();
    _builtin_set_imask(15);
    kamui_dma_work = &kamui_values;
    kamui_zero_memory((int)&kamui_values, 0x1840);
    kamui_values.size = 0x1840;
    kamui_values.enabled = 1;
    handler = (Callback)kamui_dma_complete_callback;
    kmyConnectInterrupt(17, handler, 0);
    kmyConnectInterrupt(18, handler, 0);
    kmyConnectInterrupt(19, handler, 0);
    kmyConnectInterrupt(25, handler, 0);
    kmyConnectInterrupt(24, handler, 0);
    kmyConnectInterrupt(23, handler, 0);
    kmyConnectInterrupt(22, handler, 0);
    kmyConnectInterrupt(21, handler, 0);
    kmyConnectInterrupt(28, kmiCallbackError, 0);
    kmyConnectInterrupt(27, kmiCallbackError, 0);
    *(volatile unsigned int *)0xa05f6884 = 0;
    *(volatile unsigned int *)0xa05f6888 = 1;
    _builtin_set_imask(mask);
    return 0;
}
