/* @unit 0c023b60-0c023ca0 @fill 00 -extra=a=400 */
#include "ps2_net.h"
typedef unsigned char u8;
typedef NetMenuTimers LobbyTimer;
extern LobbyTimer net_menu_timers;
extern signed char net_menu_choice[], net_local_option_flag;
extern signed char net_lobby_mode, net_lobby_phase, net_lobby_step;
extern int net_lobby_socket;
extern signed char net_entry_kind;
extern void menu_currency_summary_draw(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *, u8 *, signed char *);
extern void network_profile_command_handle(signed char *, u8 *, signed char *);
extern int network_socket_write(int, void *, int);
extern void screen_fade_out_start(int, int, int);
extern void game_reset_flags_and_state(void);
extern void play_time_overlay_spawn(void);

void net_lobby_result_wait_and_advance(void)
{
    signed char command, type;
    u8 length;
    signed char packet[128];
    signed char *byte;
    signed char *next;

    menu_currency_summary_draw();
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
    if (++net_menu_timers.timer == 16)
        screen_fade_out_start(0xff000000, 0, 20);
    if (net_menu_timers.timer < 36)
        return;
    game_reset_flags_and_state();
    net_local_option_flag = 0;
    net_entry_kind = *(byte = net_menu_choice);
    net_menu_timers.timer = 0;
    play_time_overlay_spawn();
    next = &net_lobby_phase;
    switch (*byte) {
    case 1:
        packet[0] = 'p';
        *(byte = &packet[1]) = 4;
        packet[2] = 5;
        packet[3] = net_menu_choice[0] + 1;
        network_socket_write(net_lobby_socket, packet, *byte);
        *next = 6;
        net_lobby_step = 0;
        break;
    case 0:
        *next = 7;
        net_lobby_step = 0;
        break;
    case 2:
        ++*next;
        net_lobby_step = 0;
        break;
    case 3:
        *next += 2;
        net_lobby_step = 0;
        break;
    case 4:
        net_lobby_mode = 8;
        *next = 0;
        net_lobby_step = 0;
        break;
    default:
        break;
    }
}
