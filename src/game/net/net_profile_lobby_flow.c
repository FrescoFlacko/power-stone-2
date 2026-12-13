/* @unit 0c023ca0-0c023e9c @fill 00 */
#include "ps2_net.h"
typedef unsigned char u8;
typedef NetMenuTimers FadeState;
extern FadeState net_menu_timers;
extern signed char net_lobby_mode, net_lobby_phase, net_lobby_step, net_lobby_substep;
extern signed char net_local_option_flag, net_entry_kind;
extern int net_lobby_socket;
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *, u8 *, signed char *);
extern void network_profile_command_handle(signed char *, u8 *, signed char *);
extern int menu_input_slot_is_active(int);
extern void menu_dialog_open_message(int);
extern void menu_spawn_diagonal_sprites(void);
extern int pad_confirm_pressed_alt(void), pad_cancel_pressed_alt(void);
extern void screen_fade_in_start(unsigned int, int, int),
    screen_fade_out_start(unsigned int, int, int);
extern void audio_play_player_sound(int, int);
extern void game_reset_flags_and_state(void);
extern int network_socket_write(int, const signed char *, int);
void net_profile_lobby_update(void)
{
    signed char command;
    u8 length;
    signed char type;
    signed char packet[128];
    FadeState *fade;
    short *timer;
    int zero;
    unsigned int black;


    if (0U)
        command = 1;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
    black = 0xff000000;
    fade = &net_menu_timers;
    zero = 0;
    switch ((timer = &fade->timer, net_lobby_step)) {
    case 0:
        if (menu_input_slot_is_active(0) && menu_input_slot_is_active(1)) {
            ++net_lobby_step;
            net_lobby_substep = zero;
            net_local_option_flag = 1;
            menu_dialog_open_message(11);
            menu_spawn_diagonal_sprites();
            screen_fade_in_start(black, 0, 20);
            fade->timer = zero;
            return;
        } else {
            net_lobby_step = 4;
            net_local_option_flag = zero;
        }
        break;
    case 1:
        if (++*timer >= 52) {
            ++net_lobby_step;
            fade->timer = 300;
            return;
        }
        break;
    case 2:
        if (--fade->timer < 0 || pad_confirm_pressed_alt()) {
            ++net_lobby_step;
            fade->timer = 20;
            audio_play_player_sound(0, 3);
            goto change_fade;
        } else if (pad_cancel_pressed_alt()) {
            net_lobby_step = 5;
            fade->timer = 20;
            audio_play_player_sound(0, 4);
        change_fade:
            screen_fade_out_start(black, 0, 20);
            return;
        } else
            return;
    case 3:
        if (++*timer == 16)
            screen_fade_out_start(black, 0, 20);
        if (fade->timer < 36)
            return;
        game_reset_flags_and_state();
    case 4:
        packet[0] = 'p';
        packet[1] = 4;
        packet[2] = 5;
        packet[3] = net_entry_kind + 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_lobby_phase = 6;
        net_lobby_step = zero;
        break;
    case 5:
        if (--*timer > 0)
            break;
        net_lobby_mode = 13;
        net_lobby_phase = zero;
        net_lobby_step = zero;
        return;
    }
}
