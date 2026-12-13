/* @unit 0c027720-0c027fc4 @fill 00 -extra=a=400 */
#include "ps2_net.h"

typedef NetMenuTimers FadeCtrl;

typedef NetLobbyRoom LobbyRoomEntry;

extern int net_lobby_socket;
extern signed char net_local_player_index;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern signed char data_0c30541e[1];
extern signed char net_menu_choice[1];
extern signed char net_lobby_room_cursor;
extern signed char net_local_option_flag;
extern short net_lobby_wait_frames;
extern signed char net_link_error;
extern signed char net_remote_option_flag;
extern signed char net_profile_title[16];
extern NetReceiveBuffer net_receive_buffer;
extern NetTextBuffer net_text_buffer;
extern signed char net_lobby_selected_room;
extern LobbyRoomEntry net_lobby_rooms[];
extern signed char net_peer_id[8];
extern char net_peer_name[];
extern signed char net_peer_rank;
extern unsigned short net_peer_wins;
extern signed char net_peer_wins_hi;
extern unsigned short net_peer_losses;
extern signed char net_peer_losses_hi;
extern unsigned short net_peer_draws;
extern signed char net_peer_draws_hi;
extern FadeCtrl net_menu_timers;
extern short net_menu_countdown[1];

extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *, void *, signed char *);
extern int network_socket_read(int, void *, int);
extern void net_lobby_save_and_reset_mode(void);
extern void network_profile_command_handle(signed char *, void *, signed char *);
extern int pad_confirm_pressed_alt(void);
extern int pad_cancel_pressed_alt(void);
extern int network_socket_write(int, void *, int);
extern void game_reset_flags_and_state(void);
extern void result_screen_spawn(void);
extern void screen_fade_in_start(int, int, int);
extern void lobby_select_sprites_spawn(void);
extern void play_time_overlay_spawn(void);
extern void screen_fade_out_start(int, int, int);

void net_lobby_wait_room_confirm_tick(void)
{
    unsigned char len[132];
    signed char type;
    signed char cmd;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, len, &type);
        if (cmd == 103 && type == 1) {
            network_socket_read(net_lobby_socket, &net_local_player_index, 1);
            net_local_player_index--;
            net_lobby_phase++;
            net_menu_choice[0] = data_0c30541e[0] = 0;
            net_lobby_wait_frames = 0;
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
        } else {
            network_profile_command_handle(&cmd, len, &type);
        }
    }
}

void net_lobby_wait_start_timeout_tick(void)
{
    signed char packet[128];
    signed char type;
    unsigned char len;
    signed char cmd;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, &len, &type);
        if (net_link_error) {
            net_lobby_save_and_reset_mode();
            return;
        } else {
            network_profile_command_handle(&cmd, &len, &type);
        }
    }
    if (net_lobby_wait_frames++ >= 300 ||
        (net_lobby_wait_frames >= 60 && (pad_confirm_pressed_alt() || pad_cancel_pressed_alt()))) {
        packet[0] = 117;
        packet[1] = 6;
        packet[2] = 9;
        packet[3] = 1;
        packet[4] = 1;
        packet[5] = net_local_option_flag;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_lobby_phase++;
        game_reset_flags_and_state();
        result_screen_spawn();
        net_menu_countdown[0] = 0;
        screen_fade_in_start(0xff000000, 0, 20);
    }
}

void net_lobby_room_sync_packet_tick(void)
{
    signed char packet[384];
    signed char status;
    signed char cmd;
    unsigned char count;
    signed char type;
    unsigned char payload;
    int i;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, &payload, &type);
        if (cmd == 101 && type == 8) {
            network_socket_read(net_lobby_socket, &status, 1);
            network_socket_read(net_lobby_socket, &payload, 1);
            if (status == 1) {
                network_socket_read(net_lobby_socket, &net_remote_option_flag, 1);
                packet[0] = 119;
                packet[1] = 3;
                packet[2] = 2;
                network_socket_write(net_lobby_socket, packet, packet[1]);
            } else {
                if (net_lobby_mode != 7) {
                    net_lobby_mode = 2;
                    net_lobby_phase = 6;
                    net_lobby_step = 0;
                } else {
                    net_lobby_mode = 1;
                    net_lobby_phase = 0;
                    net_lobby_step = 0;
                }
            }
        } else if (cmd == 103 && type == 2) {
            for (i = 0; i < 14; i++) {
                network_socket_read(net_lobby_socket, (void *)((unsigned int)net_profile_title + i),
                                    1);
            }
            packet[0] = 118;
            packet[1] = 3;
            packet[2] = 6;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else if (cmd == 102 && type == 6) {
            network_socket_read(net_lobby_socket, &count, 1);
            for (i = 0; i < count; i++) {
                network_socket_read(net_lobby_socket, &net_receive_buffer.payload[i], 1);
            }
            if (!net_local_player_index) {
                packet[0] = 119;
                packet[1] = 3;
                packet[2] = 3;
                network_socket_write(net_lobby_socket, packet, packet[1]);
            } else {
                net_lobby_phase = 8;
                net_lobby_substep = net_lobby_step = 0;
            }
        } else if (cmd == 103 && type == 3) {
            network_socket_read(net_lobby_socket, &payload, 1);
            {
                signed char *p = net_text_buffer.lobby_text;
                for (i = 0; i < payload; i++) {
                    network_socket_read(net_lobby_socket, &p[i], 1);
                }
            }
            net_text_buffer.lobby_text[i] = 0;
            net_lobby_phase = 8;
            net_lobby_substep = net_lobby_step = 0;
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
        } else {
            network_profile_command_handle(&cmd, &payload, &type);
        }
    }
}

void net_lobby_send_room_join_request(void)
{
    signed char packet[128];
    signed char type;
    unsigned char len;
    signed char cmd;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, &len, &type);
        if (net_link_error) {
            net_lobby_save_and_reset_mode();
            return;
        } else {
            network_profile_command_handle(&cmd, &len, &type);
        }
    }
    packet[0] = 116;
    packet[1] = 5;
    packet[2] = 3;
    packet[3] = (signed char)net_lobby_rooms[net_lobby_selected_room].id;
    packet[4] = (signed char)((net_lobby_rooms[net_lobby_selected_room].id & 0xff00) >> 8);
    network_socket_write(net_lobby_socket, packet, packet[1]);
    net_lobby_mode = 2;
    net_lobby_phase = 6;
    net_lobby_step = 0;
    net_lobby_room_cursor = 0;
    game_reset_flags_and_state();
    lobby_select_sprites_spawn();
    net_menu_countdown[0] = 0;
    screen_fade_in_start(0xff000000, 0, 20);
}

void net_lobby_fade_out_disconnect_tick(void)
{
    signed char packet[128];

    switch (net_lobby_step) {
    case 0:
        net_menu_timers.timer = 0;
        screen_fade_in_start(0xff000000, 0, 20);
        net_lobby_step++;
    case 1:
        if (net_menu_timers.timer++ < 32)
            break;
        packet[0] = 117;
        packet[1] = 3;
        packet[2] = 2;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        play_time_overlay_spawn();
        net_lobby_phase++;
        net_lobby_step = 0;
        net_link_error = 0;
        net_menu_timers.timer = 0;
        break;
    }
}

void net_lobby_wait_join_ack_tick(void)
{
    signed char packet[128];
    unsigned char len;
    signed char status;
    signed char type;
    signed char cmd;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, &len, &type);
        if (cmd == 101 && type == 2) {
            network_socket_read(net_lobby_socket, &status, 1);
            switch (status) {
            case 0:
                net_lobby_mode = 1;
                net_lobby_phase = 0;
                break;
            case 1:
                packet[0] = 118;
                packet[1] = 3;
                packet[2] = 1;
                network_socket_write(net_lobby_socket, packet, packet[1]);
                net_lobby_phase++;
                net_menu_countdown[0] = 0;
                screen_fade_out_start(0xff000000, 0, 20);
                break;
            case 2:
                net_lobby_phase = 4;
                break;
            }
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
        } else {
            network_profile_command_handle(&cmd, &len, &type);
        }
    }
}

void net_lobby_peer_profile_recv_tick(void)
{
    signed char packet[128];
    signed char cmd;
    unsigned char len;
    signed char type;
    int i;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, &len, &type);
        if (cmd == 102 && type == 1) {
            i = 0;
            for (; i < 6; i++) {
                network_socket_read(net_lobby_socket, (void *)((unsigned int)net_peer_id + i), 1);
            }
            packet[0] = 118;
            packet[1] = 3;
            packet[2] = 2;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else if (cmd == 102 && type == 2) {
            network_socket_read(net_lobby_socket, &len, 1);
            {
                signed char *p;
                for (i = 0, p = net_peer_name; i < len; i++) {
                    network_socket_read(net_lobby_socket, &p[i], 1);
                }
            }
            net_peer_name[i] = 0;
            packet[0] = 118;
            packet[1] = 3;
            packet[2] = 3;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else if (cmd == 102 && type == 3) {
            network_socket_read(net_lobby_socket, &net_peer_rank, 1);
            packet[0] = 118;
            packet[1] = 3;
            packet[2] = 4;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else if (cmd == 102 && type == 4) {
            network_socket_read(net_lobby_socket, &net_peer_wins, 1);
            network_socket_read(net_lobby_socket, &net_peer_wins_hi, 1);
            network_socket_read(net_lobby_socket, &net_peer_losses, 1);
            network_socket_read(net_lobby_socket, &net_peer_losses_hi, 1);
            network_socket_read(net_lobby_socket, &net_peer_draws, 1);
            network_socket_read(net_lobby_socket, &net_peer_draws_hi, 1);
            packet[0] = 119;
            packet[1] = 4;
            packet[2] = 1;
            packet[3] = 0;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else if (cmd == 103 && type == 1) {
            network_socket_read(net_lobby_socket, &net_local_player_index, 1);
            net_local_player_index--;
            packet[0] = 117;
            packet[1] = 6;
            packet[2] = 9;
            packet[3] = 1;
            packet[4] = 1;
            packet[5] = net_local_option_flag;
            network_socket_write(net_lobby_socket, packet, packet[1]);
            net_lobby_phase++;
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
        } else {
            network_profile_command_handle(&cmd, &len, &type);
        }
    }
}
