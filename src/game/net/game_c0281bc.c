/* @unit 0c0281bc-0c028370 @fill 00 */
#include "ps2_types.h"
extern int net_lobby_socket;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern short net_menu_countdown[1];
extern signed char net_link_error;
extern signed char net_lobby_room_cursor;
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern int network_socket_read(int handle, void *buffer, int size);
extern int network_socket_write(int handle, void *buffer, int size);
extern void screen_fade_out_start(int colour, int value, int frames);
extern void net_lobby_save_and_reset_mode(void);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern short menu_buttons_pressed(int mask);
extern void audio_play_player_sound(int bank, int sound);
extern int pad_cancel_pressed_alt(void);

void net_lobby_yes_no_prompt_tick(void)
{
    signed char command, type, status;
    u8 length;
    signed char packet[128];

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        if (command == 'e' && type == 2) {
            network_socket_read(net_lobby_socket, &status, 1);
            if (status == 1) {
                packet[0] = 'v';
                packet[1] = 3;
                packet[2] = 1;
                network_socket_write(net_lobby_socket, packet, packet[1]);
                net_lobby_phase = 2;
                net_lobby_step = 0;
                net_menu_countdown[0] = 0;
                screen_fade_out_start(0xff000000, 0, 20);
            }
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
        } else {
            network_profile_command_handle(&command, &length, &type);
        }
    } else {
        if (menu_buttons_pressed(0x800) && net_lobby_room_cursor) {
            net_lobby_room_cursor = 0;
            audio_play_player_sound(0, 5);
        } else if ((menu_buttons_pressed(0x400) && !net_lobby_room_cursor) ||
                   (pad_cancel_pressed_alt() && !net_lobby_room_cursor)) {
            net_lobby_room_cursor = 1;
            audio_play_player_sound(0, 5);
        } else if (menu_buttons_pressed(0x101) && net_lobby_room_cursor) {
            packet[0] = 'u';
            packet[1] = 3;
            packet[2] = 4;
            network_socket_write(net_lobby_socket, packet, packet[1]);
            ++net_lobby_phase;
            net_menu_countdown[0] = 0;
            audio_play_player_sound(0, 3);
        }
    }
}
