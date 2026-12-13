/* @unit 0c2ce4c0-0c2ce560 @fill 00:nop @poolalign 32 */
#include "abi_data.h"
typedef ABI_GDWorkState WorkState;
typedef struct { int reserved[3]; int count; int reserved2; int texture; } WorkConfig;
#define gd_callback_state (gd_callback_state.size)
int kmyGetFrameBufferSize(int);
int kmiCalculateWorkSize(int config)
{
    gd_callback_state.texture = ((WorkConfig *)config)->texture;
    gd_callback_state.frames = kmyGetFrameBufferSize(gd_callback_state.framebuffer) * ((((WorkConfig *)config)->count + 1) & ~1);
    if (gd_callback_state.texture + gd_callback_state.frames >= gd_callback_state.total)
        gd_callback_state.texture = gd_callback_state.total - gd_callback_state.frames - 0x40000;
    gd_callback_state.available = gd_callback_state.total - gd_callback_state.frames - gd_callback_state.texture;
    return 0;
}
