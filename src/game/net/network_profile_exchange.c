/* @unit 0c026df0-0c027720 @fill 00 -extra=a=400 */
#include "ps2_net.h"

extern signed char net_entry_kind;
extern signed char net_local_option_flag;
extern signed char net_lobby_challenge_accept;
extern int net_lobby_reply_timeout;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_local_player_index;
extern int net_lobby_socket;
extern char net_profile_comment[];
extern signed char net_peer_id[];
extern char net_peer_name[];
extern signed char net_peer_rank;
extern unsigned short net_peer_wins;
extern signed char net_peer_wins_hi;
extern unsigned short net_peer_losses;
extern signed char net_peer_losses_hi;
extern unsigned short net_peer_draws;
extern signed char net_peer_draws_hi;
extern int net_match_phase;
extern signed char network_profile_reply_result;
extern char net_entered_peer_id[];
extern short menu_choice_panel_result;
extern signed char net_link_error;
typedef struct {
    char pad[8];
    short timer[1];
} FadeState;
extern NetMenuTimers net_menu_timers;
#define net_menu_timers (*(FadeState *)&net_menu_timers) /* this unit's view */

extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(void *, void *, void *);
extern void network_profile_command_handle(void *, void *, void *);
extern void network_profile_payload_read(void);
extern void net_lobby_save_and_reset_mode(void);
extern void net_match_phase_dispatch(void);
extern void opponent_message_scene_start(void);
extern int network_socket_read(int, void *, int);
extern int network_socket_write(int, void *, int);
extern void screen_fade_out_start(int, int, int);
extern void game_reset_flags_and_state(void);
extern void name_entry_reset_editor(void);
extern void name_entry_update(void);
extern int menu_apply_pending_mode(void);
extern int pad_confirm_pressed(void);
extern int pad_cancel_pressed(void);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned int strlen(const char *);

extern signed char net_lobby_room_cursor;

#define PROFILE_REPLY(packet, step)                                    \
    do {                                                               \
        (packet)[0] = 'v';                                             \
        (packet)[1] = 3;                                               \
        (packet)[2] = (step);                                          \
        network_socket_write(net_lobby_socket, (packet), (packet)[1]); \
    } while (0)

void network_profile_receive_initial_fields(void)
{
    signed char command, type;
    unsigned char length;
    signed char packet[128];
    int i;
    signed char *name_start;
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 'f' && type == 1) {
        signed char *id;
        i = 0;
        id = net_peer_id;
        do {
            network_socket_read(net_lobby_socket, id, 1);
            ++i;
            ++id;
        } while (i < 6);
        PROFILE_REPLY(packet, 2);
    } else if (command == 'f' && type == 2) {
        network_socket_read(net_lobby_socket, &length, 1);
        i = 0;
        name_start = net_peer_name;
        while (i < length) {
            network_socket_read(net_lobby_socket, name_start + i, 1);
            ++i;
        }
        net_peer_name[i] = 0;
        PROFILE_REPLY(packet, 3);
    } else if (command == 'f' && type == 3) {
        network_socket_read(net_lobby_socket, &net_peer_rank, 1);
        PROFILE_REPLY(packet, 4);
    } else if (command == 'f' && type == 4) {
        network_socket_read(net_lobby_socket, &net_peer_wins, 1);
        network_socket_read(net_lobby_socket, &net_peer_wins_hi, 1);
        network_socket_read(net_lobby_socket, &net_peer_losses, 1);
        network_socket_read(net_lobby_socket, &net_peer_losses_hi, 1);
        network_socket_read(net_lobby_socket, &net_peer_draws, 1);
        network_socket_read(net_lobby_socket, &net_peer_draws_hi, 1);
        net_lobby_phase++;
        net_lobby_room_cursor = 0;
        net_lobby_reply_timeout = 600;
    } else if (net_link_error) {
        net_lobby_save_and_reset_mode();
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void network_profile_send_initial_confirmation(void)
{
    signed char command, length, kind, packet[128];
    packet[0] = 117;
    packet[1] = 4;
    packet[2] = 8;
    packet[3] = 1;
    network_socket_write(net_lobby_socket, packet, packet[1]);
    net_lobby_phase = 3;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &kind);
        if (net_link_error)
            net_lobby_save_and_reset_mode();
        else
            network_profile_command_handle(&command, &length, &kind);
    }
}

void network_profile_send_details(void)
{
    signed char packet[128];
    memcpy(net_peer_id, net_entered_peer_id, 6);
    packet[0] = 117;
    packet[2] = 5;
    memcpy(packet + 3, net_peer_id, 6);
    packet[9] = (signed char)(strlen(net_profile_comment) + 2);
    packet[10] = net_entry_kind - 128;
    packet[11] = net_local_option_flag - 128;
    memcpy(packet + 12, net_profile_comment, packet[9]);
    packet[1] = packet[9] + 10;
    network_socket_write(net_lobby_socket, packet, packet[1]);
    net_lobby_phase++;
    net_lobby_step = 0;
    network_profile_reply_result = 0;
}

void network_profile_finish_exchange(void)
{
    if (net_lobby_mode != 7) {
        net_lobby_phase = 7;
    } else {
        net_lobby_mode = 1;
        net_lobby_phase = 0;
        net_lobby_step = 0;
    }
    menu_choice_panel_result = 0;
}

void network_profile_poll_details(void)
{
    signed char kind, length, subtype;
    signed char reply[128];
    if (net_match_phase) {
        net_match_phase_dispatch();
        return;
    }
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&kind, &length, &subtype);
        if (kind == 101 && subtype == 6) {
            network_profile_payload_read();
            if (net_lobby_challenge_accept) {
                net_match_phase = 1;
                opponent_message_scene_start();
                return;
            } else {
                reply[0] = 117;
                reply[1] = 10;
                reply[2] = 6;
                memcpy(reply + 3, net_peer_id, 6);
                reply[9] = 2;
                network_socket_write(net_lobby_socket, reply, reply[1]);
            }
        } else {
            if (net_link_error) {
                net_lobby_save_and_reset_mode();
                return;
            }
            network_profile_command_handle(&kind, &length, &subtype);
        }
    }
    if (!menu_apply_pending_mode())
        name_entry_update();
}

void network_profile_poll_response(void)
{
    signed char kind, length, subtype;
    signed char result;
    signed char reply[128];
    signed char *alternate = &net_link_error;
    signed char *phase = &net_lobby_phase;
    switch (net_lobby_step) {
    case 0:
        if (net_control_socket_poll_ready()) {
            net_control_packet_dispatch(&kind, &length, &subtype);
            if (kind == 101 && subtype == 5) {
                network_socket_read(net_lobby_socket, &result, 1);
                switch (result) {
                case 1:
                    reply[0] = 118;
                    reply[1] = 3;
                    reply[2] = 2;
                    network_socket_write(net_lobby_socket, reply, reply[1]);
                    (*phase)++;
                    network_profile_reply_result = 0;
                    net_menu_timers.timer[0] = 0;
                    screen_fade_out_start(0xff000000, 0, 20);
                    break;
                case 0:
                    net_lobby_reply_timeout = 600;
                    net_lobby_step = 1;
                    network_profile_reply_result = 1;
                    break;
                case 2:
                    net_lobby_reply_timeout = 600;
                    net_lobby_step = 1;
                    network_profile_reply_result = 2;
                    break;
                case 3:
                case 4:
                case 5:
                    net_lobby_reply_timeout = 600;
                    net_lobby_step = 1;
                    network_profile_reply_result = 5;
                    break;
                default:
                    break;
                }
                return;
            }
            if (*alternate) {
                net_lobby_save_and_reset_mode();
                return;
            } else
                network_profile_command_handle(&kind, &length, &subtype);
        }
        break;
    case 1:
        if (net_control_socket_poll_ready()) {
            net_control_packet_dispatch(&kind, &length, &subtype);
            if (*alternate) {
                net_lobby_save_and_reset_mode();
                return;
            } else
                network_profile_command_handle(&kind, &length, &subtype);
        }
        if (--net_lobby_reply_timeout < 0 ||
            (net_lobby_reply_timeout < 540 && (pad_confirm_pressed() || pad_cancel_pressed()))) {
            *phase = 9;
            net_lobby_step = 0;
            *alternate = 0;
            return;
        }
        break;
    }
    name_entry_update();
}

void network_profile_tick_transition(void)
{
    signed char kind, length, subtype;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&kind, &length, &subtype);
        if (net_link_error) {
            net_lobby_save_and_reset_mode();
            return;
        } else
            network_profile_command_handle(&kind, &length, &subtype);
    }
    switch (net_lobby_step) {
    case 0:
        net_lobby_step++;
        net_menu_timers.timer[0] = 0;
        screen_fade_out_start(0xff000000, 0, 20);
        break;
    case 1:
        if ((net_menu_timers.timer[0] += 1) >= 20) {
            net_lobby_step++;
            net_menu_timers.timer[0] = 0;
            game_reset_flags_and_state();
            name_entry_reset_editor();
            name_entry_update();
        }
        break;
    case 2:
        if ((net_menu_timers.timer[0] += 1) >= 20) {
            net_lobby_phase = 0;
            net_lobby_step = 0;
        }
        break;
    }
}

void network_profile_receive_fields(void)
{
    signed char kind, length, subtype;
    int i;
    signed char reply[128];
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&kind, &length, &subtype);
    if (kind == 102 && subtype == 2) {
        network_socket_read(net_lobby_socket, &length, 1);
        {
            signed char *buffer = net_peer_name;
            for (i = 0; i < (unsigned char)length; i++)
                network_socket_read(net_lobby_socket, buffer + i, 1);
        }
        ((signed char *)net_peer_name)[i] = 0;
        reply[0] = 118;
        reply[1] = 3;
        reply[2] = 3;
        network_socket_write(net_lobby_socket, reply, reply[1]);
    } else if (kind == 102 && subtype == 3) {
        network_socket_read(net_lobby_socket, &net_peer_rank, 1);
        reply[0] = 118;
        reply[1] = 3;
        reply[2] = 4;
        network_socket_write(net_lobby_socket, reply, reply[1]);
    } else if (kind == 102 && subtype == 4) {
        network_socket_read(net_lobby_socket, &net_peer_wins, 1);
        network_socket_read(net_lobby_socket, &net_peer_wins_hi, 1);
        network_socket_read(net_lobby_socket, &net_peer_losses, 1);
        network_socket_read(net_lobby_socket, &net_peer_losses_hi, 1);
        network_socket_read(net_lobby_socket, &net_peer_draws, 1);
        {
            signed char *payload_byte = &net_peer_draws_hi;
            network_socket_read(net_lobby_socket, payload_byte, 1);
        }
        net_lobby_phase++;
        net_local_player_index = 0;
    } else if (net_link_error)
        net_lobby_save_and_reset_mode();
    else
        network_profile_command_handle(&kind, &length, &subtype);
}

void network_profile_send_confirmation(void)
{
    signed char command, length, kind, packet[128];
    packet[0] = 119;
    packet[1] = 4;
    packet[2] = 1;
    packet[3] = 1;
    network_socket_write(net_lobby_socket, packet, packet[1]);
    net_lobby_phase++;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &kind);
        if (net_link_error)
            net_lobby_save_and_reset_mode();
        else
            network_profile_command_handle(&command, &length, &kind);
    }
}
