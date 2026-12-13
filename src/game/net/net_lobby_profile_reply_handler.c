/* @unit 0c027fc4-0c0281bc @fill 00 -extra=a=400 */
#include "ps2_net.h"
typedef unsigned char u8;

extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern int network_socket_read(int handle, void *buffer, int size);
extern int network_socket_write(int handle, void *buffer, int size);
extern signed char net_remote_option_flag;
#define net_remote_option_flag ((signed char *)&net_remote_option_flag) /* this unit's view */
extern signed char net_profile_title[];
extern NetReceiveBuffer net_receive_buffer;
extern signed char net_local_player_index;
extern NetTextBuffer net_text_buffer;
extern short net_lobby_wait_frames;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern int net_lobby_socket;
extern signed char net_link_error;
#define net_link_error (*(signed char(*)[1]) & net_link_error) /* this unit's view */
extern void net_lobby_save_and_reset_mode(void);
extern void game_reset_flags_and_state(void);
extern void result_screen_spawn(void);
extern void screen_fade_in_start(int colour, int value, int frames);

void net_lobby_poll_profile_reply(void)
{
    signed char command;
    signed char type;
    signed char skip;
    u8 length;
    u8 count;
    signed char packet[384];
    int i;
    signed char *profile;
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if ((command == 'e') && (type == 8)) {
        network_socket_read(net_lobby_socket, &skip, 1);
        network_socket_read(net_lobby_socket, &length, 1);
        network_socket_read(net_lobby_socket, (void *)net_remote_option_flag, 1);
        packet[0] = 'w';
        packet[1] = 3;
        packet[2] = 2;
        network_socket_write(net_lobby_socket, packet, packet[1]);
    } else if (command == 'g' && type == 2) {
        char *cursor;
        i = 0;
        cursor = (char *)net_profile_title;
        for (; i < 14; cursor = cursor + 1) {
            network_socket_read(net_lobby_socket, cursor, 1);
            ++i;
        }
        packet[0] = 'v';
        packet[1] = 3;
        packet[2] = 6;
        network_socket_write(net_lobby_socket, packet, packet[1]);
    } else if ((command == 'f') && (type == 6)) {
        network_socket_read(net_lobby_socket, &count, 1);
        for (i = 0; i < count; i++)
            network_socket_read(net_lobby_socket, (void *)(net_receive_buffer.text + i), 1);
        if (!(net_local_player_index)) {
            packet[0] = 'w';
            packet[1] = 3;
            packet[2] = 3;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else {
            goto transition;
        }
    } else {
        if (command != 'g' || type != 3)
            goto fallback;
        network_socket_read(net_lobby_socket, &length, 1);
        profile = net_text_buffer.lobby_text;
        for (i = 0; i < length; i++) {
            network_socket_read(net_lobby_socket, (void *)(profile + i), 1);
            continue;
        }
        net_text_buffer.lobby_text[i] = 0;
    transition:
        net_lobby_wait_frames = 300;
        net_lobby_phase = 6;
        net_lobby_step = 0;
        net_lobby_substep = 0;
        game_reset_flags_and_state();
        result_screen_spawn();
        screen_fade_in_start(0xff000000, 0, 20);
        return;
    fallback:
        if (net_link_error[0])
            net_lobby_save_and_reset_mode();
        else
            network_profile_command_handle(&command, &length, &type);
    }
}
