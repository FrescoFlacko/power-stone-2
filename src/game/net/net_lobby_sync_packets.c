/* @unit 0c0264d0-0c026b8c @fill 00 -extra=a=400 */
#include "ps2_net.h"
typedef unsigned char u8;

typedef NetLobbyRoom LinkRecord;

extern int net_lobby_socket;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern signed char net_lobby_fade_step_0c30985d;
extern signed char net_local_player_index;
extern signed char net_remote_option_flag;
extern short data_0c309bc8;
extern const unsigned char net_received_link_config[28];
extern signed char net_profile_title[];
extern NetReceiveBuffer net_receive_buffer;
extern NetTextBuffer net_text_buffer;
extern signed char net_chat_sender_id[];
extern signed char net_chat_sender_name[];
extern signed char net_chat_message[];
extern LinkRecord net_lobby_rooms[];
extern short net_menu_countdown[1];
#define net_menu_countdown (*(short *)&net_menu_countdown) /* this unit's view */
extern signed char net_link_error;
extern signed char net_lobby_chat_cursor;

extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern int network_socket_read(int handle, void *buffer, int size);
extern int network_socket_write(int handle, void *buffer, int size);
extern void net_lobby_save_and_reset_mode(void);
extern void configuration_load_link_defaults(void);
extern int game_reset_flags_and_state(void);
extern void result_screen_spawn(void);
extern void screen_fade_in_start(int color, int value, int frames);
extern void screen_fade_out_start(int color, int value, int frames);
extern void net_lobby_room_header_draw(void);
extern void menu_message_log_draw(void);
extern void menu_message_queue_append(void *first, void *second, void *third);
extern short menu_buttons_pressed(int mask);
extern int pad_confirm_pressed_alt(void);
extern int pad_cancel_pressed_alt(void);
extern int text_entry_confirm_pressed(void);
extern void net_lobby_chat_entry_tick(void);
extern void audio_play_player_sound(int player, int sound);


extern signed char net_local_option_flag;
extern signed char data_0c30541e[1], net_menu_choice[1];


void net_lobby_poll_ready_packet(void)
{
    signed char payload[132];
    signed char length, command;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, (u8 *)payload, &length);
        if (command == 103 && length == 1) {
            network_socket_read(net_lobby_socket, &net_local_player_index, 1);
            net_local_player_index--;
            net_lobby_phase++;
            net_menu_choice[0] = data_0c30541e[0] = 0;
        } else if (net_link_error)
            net_lobby_save_and_reset_mode();
        else
            network_profile_command_handle(&command, (u8 *)payload, &length);
    }
}
void net_lobby_send_profile_request(void)
{
    signed char packet[128];
    packet[0] = 117;
    packet[1] = 6;
    packet[2] = 9;
    packet[3] = 1;
    packet[4] = 1;
    packet[5] = net_local_option_flag;
    network_socket_write(net_lobby_socket, packet, packet[1]);
    net_lobby_phase++;
}

void net_lobby_dispatch_sync_packets(void)
{
    signed char command, flag, type;
    u8 length, count;
    signed char packet[384];
    int i;

    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 'e' && type == 8) {
        network_socket_read(net_lobby_socket, &flag, 1);
        network_socket_read(net_lobby_socket, &length, 1);
        if (flag == 1) {
            network_socket_read(net_lobby_socket, &net_remote_option_flag, 1);
            packet[0] = 't';
            packet[1] = 5;
            packet[2] = 6;
            packet[3] = data_0c309bc8;
            packet[4] = (data_0c309bc8 & 0xff00) >> 8;
            network_socket_write(net_lobby_socket, packet, packet[1]);
            return;
        }
        if (net_lobby_mode != 7) {
            net_lobby_mode = 2;
            net_lobby_phase = 6;
            net_lobby_step = 0;
        } else {
            net_lobby_mode = 1;
            net_lobby_phase = 0;
            net_lobby_step = 0;
        }
    } else if (command == 'd' && type == 6) {
        network_socket_read(net_lobby_socket, &data_0c309bc8, 1);
        network_socket_read(net_lobby_socket, (char *)&data_0c309bc8 + 1, 1);
        network_socket_read(net_lobby_socket, &length, 1);
        for (i = 0; i < length; i++)
            network_socket_read(net_lobby_socket,
                                (void *)(i + (unsigned int)net_received_link_config), 1);
        configuration_load_link_defaults();
        packet[0] = 'w';
        packet[1] = 3;
        packet[2] = 2;
        network_socket_write(net_lobby_socket, packet, packet[1]);
    } else if (command == 'g' && type == 2) {
        {
            char *cursor;
            i = 0;
            cursor = (char *)net_profile_title;
            for (; i < 14; cursor = cursor + 1) {
                network_socket_read(net_lobby_socket, cursor, 1);
                ++i;
            }
        }
        packet[0] = 'v';
        packet[1] = 3;
        packet[2] = 6;
        network_socket_write(net_lobby_socket, packet, packet[1]);
    } else if (command == 'f' && type == 6) {
        network_socket_read(net_lobby_socket, &count, 1);
        for (i = 0; i < count; i++)
            network_socket_read(net_lobby_socket, &net_receive_buffer.payload[i], 1);
        if (!net_local_player_index) {
            packet[0] = 'w';
            packet[1] = 3;
            packet[2] = 3;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else {
            goto start;
        }
    } else if (command == 'g' && type == 3) {
        network_socket_read(net_lobby_socket, &length, 1);
        {
            signed char *buffer = net_text_buffer.lobby_text;
            for (i = 0; i < length; i++)
                network_socket_read(net_lobby_socket, buffer + i, 1);
        }
        net_text_buffer.lobby_text[i] = 0;
    start:
        net_lobby_phase = 11;
        net_lobby_step = 0;
        net_lobby_substep = 0;
        game_reset_flags_and_state();
        result_screen_spawn();
        net_menu_countdown = 0;
        screen_fade_in_start(0xff000000, 0, 20);
    } else if (net_link_error) {
        net_lobby_save_and_reset_mode();
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_dispatch_chat_packets(void)
{
    signed char command, type, flag;
    u8 length;
    short id, value;
    signed char state;
    signed char packet[384];
    /* @unused-frame 128 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 24 words */
    char unused_frame[128];
    int i;

    net_lobby_room_header_draw();
    menu_message_log_draw();
    if (net_control_socket_poll_ready()) {
        {
            signed char *p = &type;
            net_control_packet_dispatch(&command, &length, p);
        }
        if (command == 'k' && type == 1) {
            {
                signed char *buffer = net_chat_sender_id;
                for (i = 0; i < 6; i++)
                    network_socket_read(net_lobby_socket, buffer + i, 1);
            }
            net_chat_sender_id[i] = 0;
            network_socket_read(net_lobby_socket, &length, 1);
            {
                signed char *buffer = net_chat_sender_name;
                for (i = 0; i < length; i++)
                    network_socket_read(net_lobby_socket, buffer + i, 1);
            }
            net_chat_sender_name[i] = 0;
            network_socket_read(net_lobby_socket, &length, 1);
            {
                signed char *buffer = net_chat_message;
                for (i = 0; i < length; i++)
                    network_socket_read(net_lobby_socket, buffer + i, 1);
            }
            net_chat_message[i] = 0;
            menu_message_queue_append(net_chat_sender_id, net_chat_sender_name, net_chat_message);
        } else if (command == 'e' && type == 1) {
            network_socket_read(net_lobby_socket, &flag, 1);
            if (flag == 1) {
                packet[0] = 'v';
                packet[1] = 3;
                packet[2] = 1;
                network_socket_write(net_lobby_socket, packet, packet[1]);
                net_lobby_phase = 9;
                net_menu_countdown = 0;
                screen_fade_out_start(0xff000000, 0, 20);
                return;
            }
        } else if (command == 'd' && type == 3) {
            network_socket_read(net_lobby_socket, &id, 1);
            network_socket_read(net_lobby_socket, (char *)&id + 1, 1);
            network_socket_read(net_lobby_socket, &state, 1);
            network_socket_read(net_lobby_socket, &value, 1);
            network_socket_read(net_lobby_socket, (char *)&value + 1, 1);
            for (i = 0; i < 10; i++) {
                if (net_lobby_rooms[i].id == id) {
                    net_lobby_rooms[i].status = state;
                    net_lobby_rooms[i].value = value;
                    break;
                }
            }
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
            return;
        } else {
            network_profile_command_handle(&command, &length, &type);
        }
    }
    if (!net_lobby_substep) {
        if (pad_confirm_pressed_alt() && net_lobby_chat_cursor == 2) {
            packet[0] = 'u';
            packet[1] = 3;
            packet[2] = 4;
            network_socket_write(net_lobby_socket, packet, packet[1]);
            net_lobby_phase++;
            audio_play_player_sound(0, 3);
        } else if (text_entry_confirm_pressed()) {
            net_lobby_substep++;
            net_lobby_fade_step_0c30985d = 0;
        } else if (menu_buttons_pressed(0x800)) {
            if (net_lobby_chat_cursor == 2) {
                net_lobby_chat_cursor = 0;
                audio_play_player_sound(0, 5);
            }
        } else if (menu_buttons_pressed(0x400) || pad_cancel_pressed_alt()) {
            if (!net_lobby_chat_cursor) {
                net_lobby_chat_cursor = 2;
                audio_play_player_sound(0, 5);
            }
        }
    } else {
        net_lobby_chat_entry_tick();
    }
}
