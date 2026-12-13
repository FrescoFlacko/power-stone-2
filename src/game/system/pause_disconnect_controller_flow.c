/* @unit 0c05f3d4-0c05f76a @fill 00 -extra=a=400 */
#include "ps2_menu.h"


typedef struct {
    char pad0[2];
    signed char phase[2];
    char pad4[9];
    signed char timer;
    signed char f14;
    char pad15[5];
    signed char player;
    signed char mask;
    signed char action;
} PauseMenuState;

typedef struct {
    char pad0;
    signed char submode;
    char pad2[3];
    unsigned char mode[1];
    char pad6[0x29c - 6];
    int pause_flag;
} GameState;

extern int pad_connection_masks[1];
extern PauseMenuState pause_menu_state;
extern GameState scene_state;
extern unsigned char active_player_mask;
extern signed char game_mode;
extern ControllerPadState controller_port_inputs[];

extern int round_is_active_stage_three(void);
extern void audio_play_player_sound(int, int);
extern void vib_stop_all_ports(void);
extern void *memset(void *, int, int);
extern void scene_fade_start(int);
extern void round_flags_mark_started(void);
extern void object_list_update_all(int);
extern void audio_reset_playback_state(void);
extern void round_reset_players_from_mask(void);
extern void anim_list_compose_inline_channels(int);
extern void audio_mute_stereo_and_streams(void);
extern void audio_restore_requested_stereo_volume(void);

void pause_poll_disconnect_and_start(void);
void pause_menu_set_action(signed char a4);
signed char pause_menu_get_action(void);
void pause_menu_state_tick(void);
int pad_read_connected_mask(void);
void pad_update_connection_edges(void);
int pad_check_required_disconnected(void);
int pad_find_start_pressed_mask(void);
void pause_menu_enter_state(signed char state, signed char mask);
void pause_menu_exit_state(void);
int pause_menu_get_active_player(void);

void pause_poll_disconnect_and_start(void)
{
    int mask;

    pad_update_connection_edges();
    scene_state.pause_flag = 0;
    if (scene_state.mode[0] == 5 && round_is_active_stage_three()) {
        if (pad_check_required_disconnected()) {
            pause_menu_enter_state(1, 0);
        } else if ((mask = pad_find_start_pressed_mask()) & active_player_mask) {
            pause_menu_enter_state(0, mask);
        }
    }
}

void pause_menu_set_action(signed char a4)
{
    pause_menu_state.action = a4;
}

signed char pause_menu_get_action(void)
{
    return pause_menu_state.action;
}

void pause_menu_state_tick(void)
{
    int i;
    pad_update_connection_edges();
    switch (pause_menu_state.phase[0]) {
    case 0:
        if (pad_check_required_disconnected()) {
            pause_menu_state.phase[0] = 1;
            pause_menu_state.phase[1] = 0;
            break;
        }
        switch (pause_menu_state.phase[1]) {
        case 0:
            pause_menu_state.phase[1]++;
            break;
        }
        switch (pause_menu_state.action) {
        case 0:
            break;
        case 1:
            pause_menu_exit_state();
            break;
        case 2:
            audio_reset_playback_state();
            scene_fade_start(4);
            break;
        case 3:
            round_flags_mark_started();
            audio_reset_playback_state();
            pause_menu_exit_state();
            break;
        case 4:
            round_reset_players_from_mask();
            audio_reset_playback_state();
            pause_menu_exit_state();
            break;
        default:
            break;
        }
        break;
    case 1:
        switch (pause_menu_state.phase[1]) {
        case 0:
            pause_menu_state.phase[1]++;
            pause_menu_state.timer = 30;
            pause_menu_state.f14 = 0;
        case 1:
            if (--pause_menu_state.timer <= 30)
                pause_menu_state.phase[1]++;
            if (pad_check_required_disconnected())
                pause_menu_state.timer = 30;
            if (pad_connection_masks[2]) {
                for (i = 0; i < 4; i++) {
                    if ((pad_connection_masks[2] & (1 << i)) & active_player_mask) {
                        pause_menu_state.player = i;
                        pause_menu_state.mask = 1 << i;
                        break;
                    }
                }
            }
            break;
        default:
            if (pad_check_required_disconnected())
                break;
            pause_menu_state.phase[0] = 0;
            pause_menu_state.phase[1] = 0;
            if (pad_connection_masks[2]) {
                for (i = 0; i < 4; i++) {
                    if ((pad_connection_masks[2] & (1 << i)) & active_player_mask) {
                        pause_menu_state.player = i;
                        pause_menu_state.mask = 1 << i;
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
    object_list_update_all(7);
    anim_list_compose_inline_channels(7);
}

int pad_read_connected_mask(void)
{
    int index, mask = 0;
    for (index = 0; index < 4; ++index) {
        if (controller_port_inputs[index].connected)
            mask |= 1 << index;
    }
    return mask;
}

void pad_update_connection_edges(void)
{
    pad_connection_masks[1] = pad_connection_masks[0];
    pad_connection_masks[0] = pad_read_connected_mask();
    pad_connection_masks[2] = ~pad_connection_masks[1] & pad_connection_masks[0];
    pad_connection_masks[3] = ~pad_connection_masks[0] & pad_connection_masks[1];
}

int pad_check_required_disconnected(void)
{
    return ((pad_connection_masks[0] & active_player_mask) != active_player_mask && game_mode != 1)
               ? 1
               : 0;
}

int pad_find_start_pressed_mask(void)
{
    int index;
    for (index = 0; index < 4; ++index)
        if (controller_port_inputs[index].pressed & 0x8000)
            return 1 << index;
    return 0;
}

void pause_menu_enter_state(signed char state, signed char mask)
{
    int i;
    scene_state.pause_flag = 1;
    scene_state.submode = 10;
    vib_stop_all_ports();
    audio_mute_stereo_and_streams();
    audio_play_player_sound(0, 3);
    memset(&pause_menu_state, 0, sizeof(pause_menu_state));
    pause_menu_state.action = 0;
    pause_menu_state.phase[0] = state;
    pause_menu_state.phase[1] = 0;
    pause_menu_state.mask = mask;
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            pause_menu_state.player = i;
            break;
        }
    }
}

void pause_menu_exit_state(void)
{
    scene_state.pause_flag = 0;
    scene_state.submode = 2;
    audio_restore_requested_stereo_volume();
    memset(&pause_menu_state, 0, sizeof(pause_menu_state));
}

int pause_menu_get_active_player(void)
{
    if (scene_state.pause_flag)
        return pause_menu_state.player + 1;
    return 0;
}
