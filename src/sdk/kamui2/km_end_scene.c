/* @unit 0c2b6f00-0c2b6f60 @fill 00 @poolalign 32 */
#include "abi_data.h"
typedef ABI_GDSceneState SceneState;
typedef struct { int reserved; unsigned int flags; } SceneContext;
#define gd_callback_state (gd_callback_state.scene)
extern int kamui_scene_wait;
extern int kmWaitVBlank(void);
extern int kmiFLWCTRLCheckFreeNBuf(void);

int kmEndScene(int context)
{
    *(unsigned int *)&gd_callback_state[0].flags = gd_callback_state[0].flags & 0xfffffffc;
    if (context != 0) {
        if ((((SceneContext *)context)->flags & 32) == 0 && kamui_scene_wait == 0) {
            kmWaitVBlank();
            if (kmiFLWCTRLCheckFreeNBuf() == 0)
                kmWaitVBlank();
        }
    }
    return 0;
}
