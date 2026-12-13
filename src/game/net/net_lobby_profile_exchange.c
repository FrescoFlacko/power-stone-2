/* @unit 0c0247a0-0c024cd4 @fill 00 -extra=a=400 */
#include "ps2_lobby.h"
#include "ps2_net.h"
extern signed char net_menu_secondary_choice[1];
extern signed char net_lobby_room_cursor;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_link_error;
extern int net_lobby_socket;
extern const char net_status_room_count_please[];
extern const char net_status_room_count_get[];
extern char net_status_room_info_please[];

extern signed char net_lobby_room_first;
extern signed char net_lobby_room_count;
extern signed char net_lobby_room_page;
extern char net_lobby_status_text[];
extern char data_0c309bc6[];
extern unsigned char data_0c309bc7;
typedef NetLobbyRoundInfo NetRound;
extern NetRound net_lobby_round_info;
extern unsigned char data_0c30a3f5;
extern signed char net_lobby_room_page_max;
extern int net_match_phase;
extern short net_menu_countdown[1];
#define net_menu_countdown (*(short *)&net_menu_countdown) /* this unit's view */

typedef struct {
    signed char bytes[128];
} ProfilePacket;
typedef unsigned char u8;
#define B(a) (*(signed char *)(a))
#define W(a) (*(short *)(a))
#define L(a) (*(int *)(a))
extern NetMenuTimers net_menu_timers;
#define PROFILE_TIMING net_menu_timers
extern int menu_currency_summary_draw(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern int network_socket_write(int handle, void *buffer, int size);
extern void screen_fade_out_start(int colour, int value, int frames);
extern void game_reset_flags_and_state(void);
extern void menu_dialog_open_message(int id);
extern void menu_spawn_diagonal_sprites(void);
extern void menu_dialog_open_horizontal_prompt(void *selection);
extern void lobby_room_list_init(void);
extern void name_entry_reset_editor(void);
#define MODE (net_lobby_phase)
#define TIMER (PROFILE_TIMING.ticks)
#define LINK (net_lobby_socket)
extern int network_socket_read(int handle, void *buffer, int size);
extern char *strcpy(char *destination, const char *source);
extern void lobby_room_list_dispatch(void);
extern void network_profile_payload_read(void);
extern void opponent_message_scene_start(void);


void net_lobby_profile_transition_tick(void)
{
    signed char command, type;
    u8 length;
    signed char packet[128];

    menu_currency_summary_draw();
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
    if (++PROFILE_TIMING.timer == 16)
        screen_fade_out_start(0xff000000, 0, 20);
    if (PROFILE_TIMING.timer < 36)
        return;
    game_reset_flags_and_state();
    PROFILE_TIMING.timer = 0;
    switch (net_menu_secondary_choice[0]) {
    case 0:
    send_profile:;
        if (0U)
            packet[0] = 0;
        packet[0] = 'p';
        packet[1] = 4;
        packet[2] = 1;
        packet[3] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_lobby_mode = 2;
        net_lobby_phase = 0;
        net_lobby_step = 0;
        net_lobby_room_first = 1;
        net_lobby_room_count = 0;
        net_lobby_room_page = 0;
        lobby_room_list_init();
        if (0U)
            return;
        return;
    case 1:
        net_lobby_mode = 5;
        net_lobby_phase = 0;
        net_lobby_step = 0;
        net_lobby_room_cursor = 0;
        menu_dialog_open_message(12);
        menu_dialog_open_horizontal_prompt(&net_lobby_room_cursor);
        menu_spawn_diagonal_sprites();
        break;
    case 2:
        net_lobby_mode = 6;
        net_lobby_phase = 0;
        net_lobby_step = 0;
        net_lobby_room_cursor = 0;
        menu_dialog_open_message(12);
        menu_dialog_open_horizontal_prompt(&net_lobby_room_cursor);
        menu_spawn_diagonal_sprites();
        break;
    case 3:
    reset_editor:;
        net_lobby_mode = 7;
        net_lobby_phase = 0;
        net_lobby_step = 0;
        net_lobby_room_cursor = 0;
        net_link_error = 0;
        name_entry_reset_editor();
        return;
    default:
        return;
    }
}

void net_lobby_profile_reply_tick(void)
{
    signed char command, type, answer;
    u8 length;
    signed char packet[128];
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 0x60 && type == 1) {
        network_socket_read(LINK, &answer, 1);
        network_socket_read(LINK, &answer, 1);
        if (answer) {
            packet[0] = 'p';
            packet[1] = 4;
            packet[2] = 4;
            packet[3] = 1;
            network_socket_write(LINK, packet, packet[1]);
            net_lobby_room_first = 1;
            net_lobby_room_count = 0;
            net_lobby_room_page = 0;
            MODE++;
            goto display;
        } else {
            net_lobby_mode = 1;
            MODE = 0;
            *(signed char *)&net_menu_secondary_choice[0] = 0;
            return;
        }
    } else if (command == 0x60 && type == 2) {
        network_socket_read(LINK, &answer, 1);
        network_socket_read(LINK, &answer, 1);
        if (answer) {
            MODE = 9;
            *(signed char *)&net_menu_secondary_choice[0] = 0;
            net_menu_countdown = 0;
            return;
        }
    send_reply:;
        if (0U)
            packet[0] = 0;
        packet[0] = 'p';
        packet[1] = 4;
        packet[2] = 4;
        packet[3] = 1;
        network_socket_write(LINK, packet, packet[1]);
        net_lobby_room_first = 1;
        net_lobby_room_count = 0;
        net_lobby_room_page = 0;
        MODE++;
        lobby_room_list_init();
    display:
        lobby_room_list_dispatch();
        strcpy(net_lobby_status_text, net_status_room_count_please);
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_profile_rounds_tick(void)
{
    signed char command, type;
    u8 length;
    int rounds;
    NetRound *record;
    ProfilePacket
        packet; /* @unused-frame 128 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 45 words */
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 0x60 && type == 4) {
        network_socket_read(LINK, &data_0c309bc6, 1);
        network_socket_read(LINK, &data_0c309bc7, 1);
        network_socket_read(LINK, &net_lobby_round_info, 1);
        network_socket_read(LINK, &data_0c30a3f5, 1);
        record = &net_lobby_round_info;
        rounds = record->rounds;
        if (net_lobby_room_first > rounds - 9)
            net_lobby_room_first = record->bytes[0] - rounds % 10 + 1;
        if (0U) {
            command = rounds;
            type = rounds;
        }
        net_lobby_room_page_max = (record->rounds - 1) / 10;
        MODE++;
        strcpy(net_lobby_status_text, net_status_room_count_get);
    } else if (command == 0x65 && type == 6) {
        network_profile_payload_read();
        net_match_phase = 1;
        opponent_message_scene_start();
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_profile_submit_tick(void)
{
    signed char command, kind, packet[128];
    unsigned char length;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &kind);
        if (command == 101 && kind == 6) {
            network_profile_payload_read();
            net_match_phase = 1;
            opponent_message_scene_start();
            return;
        }
        network_profile_command_handle(&command, &length, &kind);
    }
    packet[0] = 116;
    packet[1] = 5;
    packet[2] = 1;
    packet[3] = net_lobby_room_first;
    packet[4] = (unsigned char)((net_lobby_room_first & 0xff00) >> 8);
    network_socket_write(net_lobby_socket, packet, (signed char)packet[1]);
    net_lobby_phase++;
    strcpy(net_lobby_status_text, net_status_room_info_please);
}
