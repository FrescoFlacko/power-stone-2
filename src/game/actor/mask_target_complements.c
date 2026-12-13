/* @unit 0c066c94-0c066cd8 @fill 00 */
#include "ps2_main_state.h"
extern GameState game_state;

typedef struct {
    char pad0;
    signed char index;
    char pad1[0x12a - 2];
    short masks[2];
} MaskTarget;

int mask_target_update_complements(MaskTarget *p)
{
    int i;
    for (i = 0; i < game_state.count; ++i) {
        if (game_state.masks[i] & (1 << p->index)) {
            p->masks[0] = p->masks[1] = ~game_state.masks[i];
        }
    }
    return 0;
}
