/* @unit 0c05f76a-0c05f7a0 @fill 00 */
#include "ps2_types.h"
extern s8 pad_disconnect_flag;
extern s8 game_mode;
extern int pad_connection_masks[1];
extern u8 active_player_mask;

int pad_get_disconnect_flag(void)
{
    return pad_disconnect_flag;
}
int pad_get_disconnected_player_mask(void)
{
    if (game_mode == 1)
        return 0;
    return (pad_connection_masks[0] & active_player_mask) ^ active_player_mask;
}
