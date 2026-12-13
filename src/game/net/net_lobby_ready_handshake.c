/* @unit 0c028bd8-0c02917c @fill 00 -extra=a=400 */
#include "ps2_types.h"
extern int net_lobby_socket;
extern signed char net_lobby_phase, net_lobby_step;
extern signed char net_link_error;
extern signed char net_lobby_room_cursor;
extern short net_menu_countdown[1];
extern int net_match_phase;
extern signed char net_lobby_confirm_phase, net_lobby_confirm_choice;
extern short net_lobby_confirm_timer, net_lobby_confirm_wait_frames;
extern signed char net_lobby_confirm_timed_out, net_lobby_confirm_active;
extern signed char net_remote_entry_kind;
extern signed char net_peer_id[];
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, signed char *length,
                                        signed char *type);
extern void network_profile_command_handle(signed char *command, signed char *length,
                                           signed char *type);
extern int network_socket_read(int handle, signed char *buffer, int size);
extern int network_socket_write(int handle, signed char *buffer, int size);
extern void screen_fade_out_start(int color, int a, int frames);
extern void net_lobby_save_and_reset_mode(void);
extern short menu_buttons_pressed(int mask);
extern int pad_cancel_pressed_alt(void);
extern int pad_confirm_pressed(void);
extern void audio_play_player_sound(int a, int b);
extern signed char menu_adjust_value_silently(signed char *value, int step, int limit);
extern int menu_input_slot_is_active(int port);
extern void *memcpy(void *, const void *, unsigned int);
void net_lobby_ready_wait_tick(void);
void net_lobby_ack_wait_tick(void);
void net_lobby_countdown_delay_tick(void);
void net_lobby_confirm_packet_tick(void);
void net_lobby_start_packet_tick(void);

void net_lobby_ready_wait_tick(void)
{
    signed char command;
    signed char type;
    signed char status;
    signed char length;
    signed char packet[128];
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        if ((command == 'e') && (type == 3)) {
            network_socket_read(net_lobby_socket, &status, 1);
            if (status == 1) {
                packet[0] = 'v';
                packet[1] = 3;
                packet[2] = 1;
                network_socket_write(net_lobby_socket, packet, *(packet + 1));
                net_lobby_phase = 2;
                net_lobby_step = 0;
                screen_fade_out_start(0xff000000, 0, 20);
            }
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
        } else {
            network_profile_command_handle(&command, &length, &type);
        }
    } else if (menu_buttons_pressed(0x800) && net_lobby_room_cursor) {
        net_lobby_room_cursor = 0;
        audio_play_player_sound(0, 5);
    } else if ((menu_buttons_pressed(0x400) && (!net_lobby_room_cursor)) ||
               (pad_cancel_pressed_alt() && (!net_lobby_room_cursor))) {
        net_lobby_room_cursor = 1;
        audio_play_player_sound(0, 5);
    } else if (menu_buttons_pressed(0x101) && net_lobby_room_cursor) {
        packet[0] = 'u';
        packet[1] = 3;
        packet[2] = 4;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_lobby_phase++;
        audio_play_player_sound(0, 3);
    }
}

void net_lobby_ack_wait_tick(void)
{
    signed char command;
    signed char type;
    signed char status;
    signed char length;
    signed char packet[128];
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if ((command == 'e') && (type == 3)) {
        network_socket_read(net_lobby_socket, &status, 1);
        if (status == 1) {
            packet[0] = 'v';
            packet[1] = 3;
            packet[2] = 1;
            network_socket_write(net_lobby_socket, packet, packet[1]);
            net_lobby_phase = 2;
            net_lobby_step = 0;
            screen_fade_out_start(0xff000000, 0, 20);
        }
    } else if ((command == 'e') && (type == 4)) {
        network_socket_read(net_lobby_socket, &status, 1);
        if (status == 1) {
            net_lobby_phase = 7;
            net_menu_countdown[0] = 0;
        } else {
            net_lobby_phase--;
        }
    } else if (net_link_error) {
        net_lobby_save_and_reset_mode();
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_countdown_delay_tick(void)
{
    if (!net_lobby_confirm_phase) {
        net_lobby_confirm_phase++;
        net_lobby_confirm_timer = 92;
    } else {
        net_lobby_confirm_timer--;
        if (net_lobby_confirm_timer == 0) {
            net_lobby_confirm_timer = 0;
            net_lobby_confirm_phase = 0;
            net_match_phase = 2;
        }
    }
}

void net_lobby_confirm_packet_tick(void)
{
    signed char command;
    signed char length;
    signed char type;
    signed char packet[384];
    net_lobby_confirm_active = 1;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        if (net_link_error) {
            net_lobby_save_and_reset_mode();
            return;
        } else {
            network_profile_command_handle(&command, &length, &type);
        }
    }
    if (menu_adjust_value_silently(&net_lobby_confirm_choice, 1, 3)) {
        if (net_remote_entry_kind == 2) {
            if (!menu_input_slot_is_active(0) || !menu_input_slot_is_active(1))
                net_lobby_confirm_choice = 1;
            else
                audio_play_player_sound(0, 5);
        } else {
            audio_play_player_sound(0, 5);
        }
    } else if (pad_cancel_pressed_alt() && !net_lobby_confirm_choice) {
        net_lobby_confirm_choice = 1;
        audio_play_player_sound(0, 5);
    }
    if (net_remote_entry_kind == 2) {
        if (!menu_input_slot_is_active(0) || !menu_input_slot_is_active(1))
            net_lobby_confirm_choice = 1;
    }
    if (++net_lobby_confirm_wait_frames > 1800)
        net_lobby_confirm_timed_out = 1;
    if (pad_confirm_pressed() || net_lobby_confirm_timed_out) {
        net_menu_countdown[0] = 0;
        audio_play_player_sound(0, 3);
        if (!net_lobby_confirm_choice && !net_lobby_confirm_timed_out) {
            if (net_remote_entry_kind != 3) {
                net_match_phase = 3;
                packet[0] = 117;
                packet[1] = 10;
                packet[2] = 6;
                memcpy(packet + 3, net_peer_id, 6);
                packet[9] = 1;
                network_socket_write(net_lobby_socket, packet, packet[1]);
            } else {
                net_match_phase = 9;
                net_lobby_confirm_phase = 0;
            }
        } else {
            net_match_phase = 8;
            packet[0] = 117;
            packet[1] = 10;
            packet[2] = 6;
            memcpy(packet + 3, net_peer_id, 6);
            packet[9] = 0;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        }
    }
}

void net_lobby_start_packet_tick(void)
{
    signed char command;
    signed char length;
    signed char type;
    signed char packet[384];
    if (++net_menu_countdown[0] == 16)
        screen_fade_out_start(0xff000000, 0, 20);
    if (net_menu_countdown[0] < 36)
        return;
    {
        net_menu_countdown[0] = 0;
        packet[0] = 'w';
        packet[1] = 4;
        packet[2] = 1;
        packet[3] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_match_phase++;
        if (net_control_socket_poll_ready()) {
            net_control_packet_dispatch(&command, &length, &type);
            if (net_link_error)
                net_lobby_save_and_reset_mode();
            else
                network_profile_command_handle(&command, &length, &type);
        }
    }
}
