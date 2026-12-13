/* @unit 0c022050-0c0235ac @fill 00 -extra=a=400 */
#include "ps2_types.h"

typedef struct {
    unsigned int fds_bits[8];
} FdSet;

typedef struct {
    int tv_sec;
    int tv_usec;
} TimeVal;

extern void network_buffer_zero_bytes(void *, int);
extern int network_socket_select_poll(int, FdSet *, FdSet *, FdSet *, TimeVal *);
extern int network_socket_read(int, void *, int);
extern int network_socket_write(int, void *, int);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern int strlen(const char *);
extern void save_profile_copy_records_in(void);
extern void game_reset_flags_and_state(void);
extern void menu_spawn_diagonal_sprites(void);
extern void text_entry_spawn_notice_overlay(void);
extern void lobby_message_overlay_spawn(void);
extern void ufExitSystem(void);
extern short menu_buttons_pressed(int);
extern void rank_result_banner_trigger(int);
extern void configuration_defaults_reset(void);
extern int pad_confirm_pressed(void);
extern void rank_result_banner_mark_done(void);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);

extern int net_lobby_socket;
extern FdSet net_control_read_fds;
extern TimeVal net_control_poll_timeout;
extern short net_lobby_server_close;
extern short net_lobby_keepalive_count;
extern signed char net_link_error;
extern unsigned char net_link_error_code;
extern signed char net_remote_option_flag;
extern signed char net_peer_id[];
extern signed char net_lobby_confirm_timed_out, net_lobby_confirm_choice, net_lobby_confirm_phase;
extern short net_lobby_confirm_wait_frames;
extern signed char net_remote_entry_kind;
extern char net_lobby_status_text[];
extern signed char net_peer_rank;
extern unsigned short net_peer_wins;
extern signed char net_peer_wins_hi;
extern unsigned short net_peer_losses;
extern signed char net_peer_losses_hi;
extern unsigned short net_peer_draws;
extern signed char net_peer_draws_hi;
extern char net_peer_name[];
#define net_peer_name ((unsigned char *)net_peer_name) /* this unit's view */
extern char net_opponent_message[];
#define net_opponent_message ((unsigned char *)net_opponent_message) /* this unit's view */
extern signed char data_0c309ac6[];
extern unsigned char net_profile_postal_address[128];
#define net_profile_postal_address \
    ((signed char *)net_profile_postal_address) /* this unit's view */
extern unsigned char data_0c309b86[64];
#define data_0c309b86 ((signed char *)data_0c309b86) /* this unit's view */
extern char net_lobby_notice_text[];
extern char net_lobby_message_text[];
extern int net_match_phase;
extern signed char net_boot_entry_mode;
extern signed char net_lobby_phase;
extern signed char net_profile_title[];
extern signed char net_profile_wish_flag;
extern signed char data_0c30a3ef;
extern signed char data_0c30a3f0;
extern signed char data_0c30a3f1;
extern signed char net_lobby_mode;
typedef struct {
    short words[8];
} LobbyTimer;
extern LobbyTimer net_menu_timers;
extern signed char net_lobby_step;
extern signed char net_report_kind;
extern signed char data_0c309e08;
extern short net_report_matches;
extern short net_report_wins;
extern short net_report_losses;
extern signed char net_report_draws;
extern int net_report_score;
extern int data_0c30a508;
extern char net_report_details[10];
extern short net_lobby_wait_frames;
extern signed char menu_choice_panel_active;
extern short menu_choice_panel_result;
extern signed char net_lobby_menu_ready;
extern signed char net_lobby_challenge_accept;
extern signed char data_0c30985f;
extern int play_time_frames;
extern signed char play_time_counting;
extern signed char net_profile_rank;
extern signed char net_profile_prev_rank;
extern short net_session_matches;
extern short net_session_draws;
extern short net_session_losses;
extern short net_session_wins;
extern short net_profile_matches;
extern short net_profile_wins;
extern short net_profile_losses;
extern short net_profile_draws;
extern char net_profile_code[];
extern char net_money_monthly_usage[];
extern char net_profile_play_time[];
extern unsigned int net_ranking_position;
extern unsigned char net_console_id[6];
extern char network_user_misc_text[];
extern const unsigned char net_received_link_config[28];
extern char net_status_individual_id_send[];
extern char net_status_game_code_send[];
extern char net_auth_blank_game_code[];
extern char net_status_user_id_send[];
extern char net_profile_name[];
extern char net_status_user_handle_send[];
extern char net_auth_blank_handle[];
extern char net_status_battle_code_send[];
extern char net_lobby_status_text[];
extern char net_profile_mail_address[];
extern char net_status_user_mail_address_send[];
extern char net_profile_telephone[];
extern char net_status_user_telephone_send[];
extern char net_status_user_profile_send[];
extern char data_0c30a3f2[];
extern char net_status_sega_message_please[];
extern char net_status_bad_connect[];
extern char data_0c309bc6[];
extern short data_0c309bc8;
#define data_0c309bc8 ((char *)&data_0c309bc8) /* this unit's view */
extern char data_0c309bc9[];
extern char net_status_good_connect[];
extern char net_status_battle_data_send[];
extern unsigned char data_0c30ab2e[];
extern char net_status_game_param_send[];
extern char net_status_money_get_time_please[];
extern char net_status_time_get_rank_please[];
extern char net_status_rank_get_ranking_please[];
extern char net_status_ranking_get_win_lose_please[];
extern char net_status_win_lose_get_message_please[];
extern char net_status_message_get[];

int net_control_socket_poll_ready(void)
{
    network_buffer_zero_bytes(&net_control_read_fds, 32);
    net_control_read_fds.fds_bits[(unsigned int)net_lobby_socket >> 5] |=
        (1 << (net_lobby_socket & 31));
    net_control_poll_timeout.tv_sec = 0;
    net_control_poll_timeout.tv_usec = 0;
    if (network_socket_select_poll(net_lobby_socket + 1, &net_control_read_fds, 0, 0,
                                   &net_control_poll_timeout) > 0) {
        if (net_control_read_fds.fds_bits[(unsigned int)net_lobby_socket >> 5] &
            (1 << ((unsigned int)net_lobby_socket & 31)))
            return 1;
    }
    return 0;
}

void net_control_packet_dispatch(signed char *command, unsigned char *length, signed char *kind)
{
    unsigned char reply[384];
    network_socket_read(net_lobby_socket, command, 1);
    network_socket_read(net_lobby_socket, length, 1);
    network_socket_read(net_lobby_socket, kind, 1);
    if (*command == 95 && *kind == 1) {
        net_lobby_keepalive_count++;
        reply[0] = 94;
        reply[1] = 3;
        reply[2] = 1;
        network_socket_write(net_lobby_socket, reply, reply[1]);
    } else if (*command == 103 && *kind == 4) {
        network_socket_read(net_lobby_socket, &net_link_error_code, 1);
        *length = 3;
        net_link_error++;
    } else if (*command == 111 && *kind == 3) {
        if (net_lobby_server_close >= 0)
            net_lobby_server_close = 1;
    }
}


void network_profile_payload_read(void)
{
    u8 size;
    int i;
    net_lobby_confirm_timed_out = 0;
    net_lobby_confirm_wait_frames = 0;
    net_lobby_confirm_choice = 0;
    net_lobby_confirm_phase = 0;
    for (i = 0; i < 6; ++i)
        network_socket_read(net_lobby_socket, (void *)((unsigned int)net_peer_id + i), 1);
    network_socket_read(net_lobby_socket, &net_peer_rank, 1);
    network_socket_read(net_lobby_socket, &net_peer_wins, 1);
    network_socket_read(net_lobby_socket, &net_peer_wins_hi, 1);
    network_socket_read(net_lobby_socket, &net_peer_losses, 1);
    network_socket_read(net_lobby_socket, &net_peer_losses_hi, 1);
    network_socket_read(net_lobby_socket, &net_peer_draws, 1);
    network_socket_read(net_lobby_socket, &net_peer_draws_hi, 1);
    network_socket_read(net_lobby_socket, &size, 1);
    {
        unsigned char *reply = net_peer_name;
        for (i = 0; i < size; ++i)
            network_socket_read(net_lobby_socket, reply + i, 1);
    }
    net_peer_name[i] = 0;
    network_socket_read(net_lobby_socket, &size, 1);
    network_socket_read(net_lobby_socket, &net_remote_entry_kind, 1);
    network_socket_read(net_lobby_socket, &net_remote_option_flag, 1);
    net_remote_entry_kind &= 0x7f;
    net_remote_option_flag &= 0x7f;
    {
        unsigned char *reply = net_opponent_message;
        for (i = 0; i < (int)size - 2; ++i)
            network_socket_read(net_lobby_socket, reply + i, 1);
    }
    net_opponent_message[i] = 0;
}

void network_profile_command_handle(signed char *command, u8 *length, signed char *type)
{
    signed char packet[10];
    signed char discard;

    if (*command == 'e' && *type == 6) {
        network_profile_payload_read();
        packet[0] = 'u';
        packet[1] = 10;
        packet[2] = 6;
        memcpy(&packet[3], net_peer_id, 6);
        packet[9] = 2;
        network_socket_write(net_lobby_socket, packet, packet[1]);
    } else {
        int tmp = *length;
        int cnt = (u8)tmp;
        while (cnt - 3 > 0) {
            network_socket_read(net_lobby_socket, &discard, 1);
            cnt--;
        }
    }
}

void net_lobby_handle_auth_queries(void)
{
    signed char type;
    signed char command;
    u8 length;
    u8 packet[384];

    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 'a' && type == 1) {
        packet[0] = 'q';
        packet[1] = 57;
        packet[2] = 1;
        memcpy(packet + 3, net_console_id, 6);
        memcpy(packet + 9, network_user_misc_text, 48);
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_match_phase = 0;
        net_link_error = 0;
        memset(net_received_link_config, 0, 250);
        strcpy(net_lobby_status_text, net_status_individual_id_send);
    } else if (command == 'a' && type == 2) {
        packet[0] = 'q';
        packet[1] = 4;
        packet[2] = 2;
        packet[3] = 2;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        strcpy(net_lobby_status_text, net_status_game_code_send);
    } else if (command == 'a' && type == 6) {
        packet[0] = 'q';
        packet[1] = 10;
        packet[2] = 6;
        memcpy(packet + 3, net_profile_code, 6);
        switch (net_boot_entry_mode) {
        case 0:
            memcpy(packet + 3, net_auth_blank_game_code, 7);
            break;
        case 1:
        case 3:
            packet[9] = 37;
            break;
        case 2:
            packet[9] = 35;
            break;
        }
        network_socket_write(net_lobby_socket, packet, packet[1]);
        strcpy(net_lobby_status_text, net_status_user_id_send);
    } else if (command == 'a' && type == 7) {
        packet[3] = strlen(net_profile_name);
        packet[0] = 'q';
        packet[1] = packet[3] + 4;
        packet[2] = 7;
        memcpy(packet + 4, net_profile_name, packet[3]);
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_lobby_phase = 1;
        strcpy(net_lobby_status_text, net_status_user_handle_send);
    } else if (command == 'a' && type == 3) {
        packet[0] = 'q';
        packet[1] = 17;
        packet[2] = 3;
        if (net_profile_title[0])
            memcpy(packet + 3, net_profile_title, 14);
        else
            memcpy(packet + 3, net_auth_blank_handle, 14);
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_lobby_phase = 2;
        strcpy(net_lobby_status_text, net_status_battle_code_send);
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_handle_profile_upload(void)
{
    int i;
    int offset;
    char *p;
    signed char type;
    u8 length;
    signed char command;
    signed char packet[384];
    u8 combined[384];

    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 'a' && type == 8) {
        packet[3] = strlen(net_profile_mail_address);
        packet[0] = 'q';
        packet[1] = packet[3] + 4;
        packet[2] = 8;
        memcpy(packet + 4, net_profile_mail_address, packet[3]);
        network_socket_write(net_lobby_socket, packet, packet[1]);
        strcpy(net_lobby_status_text, net_status_user_mail_address_send);
    } else if (command == 'a' && type == 9) {
        packet[3] = strlen(net_profile_telephone);
        packet[0] = 'q';
        packet[1] = packet[3] + 4;
        packet[2] = 9;
        memcpy(packet + 4, net_profile_telephone, packet[3]);
        for (i = 0; i < strlen(net_profile_telephone); i++)
            packet[4 + i] += 53;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        strcpy(net_lobby_status_text, net_status_user_telephone_send);
    } else if (command == 'a' && type == 12) {
        combined[0] = 'q';
        combined[2] = 12;
        combined[3] = net_profile_wish_flag;
        combined[4] = data_0c30a3ef;
        combined[5] = data_0c30a3f0;
        combined[6] = data_0c30a3f1;
        combined[7] = strlen(data_0c309ac6);
        for (i = 0; i < strlen(data_0c309ac6); i++) {
            combined[8 + i] = data_0c309ac6[i];
            combined[8 + i] = combined[8 + i] + 53;
        }
        offset = combined[7] + 8;
        combined[offset] = strlen(net_profile_postal_address);
        for (i = 0; i < strlen(net_profile_postal_address); i++) {
            combined[offset + i + 1] = net_profile_postal_address[i];
            combined[offset + i + 1] += 53;
        }
        offset = combined[offset] + offset + 1;
        combined[offset] = strlen(data_0c309b86);
        for (i = 0; i < strlen(data_0c309b86); i++) {
            combined[offset + i + 1] = data_0c309b86[i];
            combined[offset + i + 1] += 53;
        }
        combined[1] = combined[offset] + offset + 1;
        network_socket_write(net_lobby_socket, combined, combined[1]);
        strcpy(net_lobby_status_text, net_status_user_profile_send);
    } else if (command == 'o' && type == 2) {
        network_socket_read(net_lobby_socket, data_0c30a3f2, 1);
        packet[0] = '~';
        packet[1] = 3;
        packet[2] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        strcpy(net_lobby_status_text, net_status_sega_message_please);
    } else if (command == 'n' && type == 1) {
        network_socket_read(net_lobby_socket, &length, 1);
        p = net_lobby_notice_text;
        for (i = 0; i < length; i++)
            network_socket_read(net_lobby_socket, p + i, 1);
        net_lobby_notice_text[i] = 0;
        net_lobby_mode = 11;
        net_lobby_phase = 0;
        strcpy(net_lobby_status_text, net_status_bad_connect);
    } else if (command == 'o' && type == 1) {
        network_socket_read(net_lobby_socket, data_0c309bc6, 1);
        network_socket_read(net_lobby_socket, data_0c309bc8, 1);
        network_socket_read(net_lobby_socket, data_0c309bc9, 1);
        for (i = 0, p = net_profile_code; i < 6; i++, p = p + 1)
            network_socket_read(net_lobby_socket, p, 1);
        packet[0] = '~';
        packet[1] = 3;
        packet[2] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_menu_timers.words[4] = 0;
        if (net_boot_entry_mode == 0) {
            net_lobby_phase = 7;
            net_lobby_step = 0;
        } else
            net_lobby_phase = 3;
        strcpy(net_lobby_status_text, net_status_good_connect);
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_handle_ranking_queries(void)
{
    int i;
    char *p;
    signed char type;
    u8 length;
    signed char command;
    signed char packet[128];

    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 'a' && type == 10) {
        if (data_0c309e08)
            net_report_kind = 3;
        else
            net_report_kind = 0;
        packet[0] = 'q';
        packet[1] = 24;
        packet[2] = 10;
        packet[3] = net_report_kind;
        packet[4] = (char)net_report_matches;
        packet[5] = (char)net_report_wins;
        packet[6] = (char)net_report_losses;
        packet[7] = net_report_draws;
        packet[8] = net_report_score;
        packet[9] = (net_report_score & 0xff00) >> 8;
        packet[10] = (net_report_score & 0xff0000) >> 16;
        packet[11] = (net_report_score & 0xff000000) >> 24;
        packet[12] = data_0c30a508;
        packet[13] = (data_0c30a508 & 0xff00) >> 8;
        packet[14] = net_report_details[0];
        packet[15] = net_report_details[1];
        packet[16] = net_report_details[2];
        packet[17] = net_report_details[3];
        packet[18] = net_report_details[4];
        packet[19] = net_report_details[5];
        packet[20] = net_report_details[6];
        packet[21] = net_report_details[7];
        packet[22] = net_report_details[8];
        packet[23] = net_report_details[9];
        network_socket_write(net_lobby_socket, packet, packet[1]);
        strcpy(net_lobby_status_text, net_status_battle_data_send);
    } else if (command == 'o' && type == 2) {
        network_socket_read(net_lobby_socket, data_0c30a3f2, 1);
        packet[0] = '~';
        packet[1] = 3;
        packet[2] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        strcpy(net_lobby_status_text, net_status_sega_message_please);
    } else if (command == 'n' && type == 1) {
        network_socket_read(net_lobby_socket, &length, 1);
        p = net_lobby_notice_text;
        for (i = 0; i < length; i++)
            network_socket_read(net_lobby_socket, p + i, 1);
        net_lobby_notice_text[i] = 0;
        net_lobby_mode = 11;
        net_lobby_phase = 0;
        strcpy(net_lobby_status_text, net_status_bad_connect);
    } else if (command == 'o' && type == 1) {
        network_socket_read(net_lobby_socket, data_0c309bc6, 1);
        network_socket_read(net_lobby_socket, data_0c309bc8, 1);
        network_socket_read(net_lobby_socket, data_0c309bc9, 1);
        for (i = 0, p = net_profile_code; i < 6; i++, p = p + 1)
            network_socket_read(net_lobby_socket, p, 1);
        packet[0] = '~';
        packet[1] = 3;
        packet[2] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_menu_timers.words[4] = 0;
        net_lobby_phase = 3;
        strcpy(net_lobby_status_text, net_status_good_connect);
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_handle_sync_packets(void)
{
    int i;
    char *p;
    signed char type;
    u8 length;
    signed char command;
    signed char answer[384];
    u8 packet[384];

    if (net_menu_timers.words[4] > 0) {
        net_menu_timers.words[4]--;
        return;
    }
    if (!net_control_socket_poll_ready())
        return;
    {
        signed char *tp = &type;
        net_control_packet_dispatch(&command, &length, tp);
    }
    if (command == 'n' && type == 1) {
        network_socket_read(net_lobby_socket, &length, 1);
        p = net_lobby_notice_text;
        for (i = 0; i < length; i++)
            network_socket_read(net_lobby_socket, p + i, 1);
        net_lobby_notice_text[i] = 0;
    } else if (command == 'a' && type == 13) {
        save_profile_copy_records_in();
        packet[0] = 'q';
        packet[1] = 254;
        packet[2] = 13;
        packet[3] = 250;
        memcpy(packet + 4, data_0c30ab2e, packet[3]);
        network_socket_write(net_lobby_socket, packet, packet[1]);
        {
            const char *m = net_status_game_param_send;
            strcpy(net_lobby_status_text, m);
        }
        answer[0] = 'r';
        answer[1] = 9;
        answer[2] = 6;
        memcpy(answer + 3, net_profile_code, 6);
        network_socket_write(net_lobby_socket, answer, answer[1]);
    } else if (command == 'b' && type == 6) {
        network_socket_read(net_lobby_socket, net_money_monthly_usage, 1);
        network_socket_read(net_lobby_socket, &net_money_monthly_usage[1], 1);
        network_socket_read(net_lobby_socket, &net_money_monthly_usage[2], 1);
        network_socket_read(net_lobby_socket, &net_money_monthly_usage[3], 1);
        network_socket_read(net_lobby_socket, &net_money_monthly_usage[4], 1);
        network_socket_read(net_lobby_socket, &net_money_monthly_usage[5], 1);
        network_socket_read(net_lobby_socket, &net_money_monthly_usage[6], 1);
        network_socket_read(net_lobby_socket, &net_money_monthly_usage[7], 1);
        answer[0] = 'r';
        answer[1] = 9;
        answer[2] = 7;
        memcpy(answer + 3, net_profile_code, 6);
        network_socket_write(net_lobby_socket, answer, answer[1]);
        {
            const char *m = net_status_money_get_time_please;
            strcpy(net_lobby_status_text, m);
        }
    } else if (command == 'b' && type == 7) {
        network_socket_read(net_lobby_socket, net_profile_play_time, 1);
        network_socket_read(net_lobby_socket, &net_profile_play_time[1], 1);
        network_socket_read(net_lobby_socket, &net_profile_play_time[2], 1);
        network_socket_read(net_lobby_socket, &net_profile_play_time[3], 1);
        answer[0] = 'r';
        answer[1] = 9;
        answer[2] = 2;
        memcpy(answer + 3, net_profile_code, 6);
        network_socket_write(net_lobby_socket, answer, answer[1]);
        strcpy(net_lobby_status_text, net_status_time_get_rank_please);
    } else if (command == 'b' && type == 2) {
        network_socket_read(net_lobby_socket, &net_profile_rank, 1);
        answer[0] = 'r';
        answer[1] = 9;
        answer[2] = 4;
        memcpy(answer + 3, net_profile_code, 6);
        network_socket_write(net_lobby_socket, answer, answer[1]);
        strcpy(net_lobby_status_text, net_status_rank_get_ranking_please);
    } else if (command == 'b' && type == 4) {
        network_socket_read(net_lobby_socket, (char *)&net_ranking_position, 1);
        network_socket_read(net_lobby_socket, (char *)&net_ranking_position + 1, 1);
        network_socket_read(net_lobby_socket, (char *)&net_ranking_position + 2, 1);
        network_socket_read(net_lobby_socket, (char *)&net_ranking_position + 3, 1);
        answer[0] = 'r';
        answer[1] = 9;
        answer[2] = 3;
        memcpy(answer + 3, net_profile_code, 6);
        network_socket_write(net_lobby_socket, answer, answer[1]);
        strcpy(net_lobby_status_text, net_status_ranking_get_win_lose_please);
    } else if (command == 'b' && type == 3) {
        network_socket_read(net_lobby_socket, (char *)&net_profile_wins, 1);
        network_socket_read(net_lobby_socket, (char *)&net_profile_wins + 1, 1);
        network_socket_read(net_lobby_socket, (char *)&net_profile_wins + 2, 1);
        network_socket_read(net_lobby_socket, (char *)&net_profile_wins + 3, 1);
        network_socket_read(net_lobby_socket, (char *)&net_profile_wins + 4, 1);
        network_socket_read(net_lobby_socket, (char *)&net_profile_wins + 5, 1);
        answer[0] = 'r';
        answer[1] = 9;
        answer[2] = 5;
        memcpy(answer + 3, net_profile_code, 6);
        network_socket_write(net_lobby_socket, answer, answer[1]);
        strcpy(net_lobby_status_text, net_status_win_lose_get_message_please);
    } else if (command == 'b' && type == 5) {
        network_socket_read(net_lobby_socket, &length, 1);
        p = net_lobby_message_text;
        for (i = 0; i < length; i++)
            network_socket_read(net_lobby_socket, p + i, 1);
        net_lobby_message_text[i] = 0;
        net_lobby_phase = 4;
        if (!net_boot_entry_mode)
            net_lobby_wait_frames = 600;
        else
            net_lobby_wait_frames = 300;
        menu_choice_panel_active = 0;
        menu_choice_panel_result = 0;
        net_lobby_menu_ready = 1;
        net_lobby_challenge_accept = 1;
        data_0c30985f = 0;
        play_time_frames = 0;
        play_time_counting = 1;
        strcpy(net_lobby_status_text, net_status_message_get);
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

/* run the link layer: consume one pending command if any */
#define SERVICE_LINK()                                                \
    do {                                                              \
        if (net_control_socket_poll_ready()) {                        \
            net_control_packet_dispatch(&command, &length, &type);    \
            network_profile_command_handle(&command, &length, &type); \
        }                                                             \
    } while (0)

void net_lobby_notice_message_tick(void)
{
    signed char command, type;
    u8 length;

    switch (net_lobby_step) {
    case 0:
        net_lobby_step++;
        screen_fade_out_start(0xff000000, 0, 20);
        net_menu_timers.words[4] = 20;
        break;
    case 1:
        if (--net_menu_timers.words[4] > 0)
            break;
        game_reset_flags_and_state();
        if (net_lobby_notice_text[0] == 0 && net_lobby_message_text[0] == 0) {
            net_lobby_phase++;
            net_lobby_step = 0;
            break;
        }
        menu_spawn_diagonal_sprites();
        screen_fade_in_start(0xff000000, 0, 20);
        if (net_lobby_notice_text[0]) {
            text_entry_spawn_notice_overlay();
            net_lobby_step = 2;
            net_menu_timers.words[4] = 620;
        } else {
            lobby_message_overlay_spawn();
            net_lobby_step = 3;
            net_menu_timers.words[4] = 320;
        }
        break;
    case 2:
        if ((--net_menu_timers.words[4] < 360 && menu_buttons_pressed(256)) ||
            net_menu_timers.words[4] < 0) {
            if (net_lobby_message_text[0]) {
                ufExitSystem();
                net_lobby_step = 4;
                net_menu_timers.words[4] = 12;
                break;
            }
            goto fade;
        }
        break;
    case 3:
        if ((--net_menu_timers.words[4] < 180 && menu_buttons_pressed(256)) ||
            net_menu_timers.words[4] < 0)
            goto fade;
        break;
    case 4:
        if (--net_menu_timers.words[4] > 0)
            break;
        net_menu_timers.words[4] = 300;
        lobby_message_overlay_spawn();
        net_lobby_step = 5;
        break;
    case 5:
        if ((--net_menu_timers.words[4] < 180 && menu_buttons_pressed(256)) ||
            net_menu_timers.words[4] < 0) {
        fade:
            screen_fade_out_start(0xff000000, 0, 20);
            net_menu_timers.words[4] = 20;
            net_lobby_step = 6;
        }
        break;
    case 6:
        if (--net_menu_timers.words[4] > 0)
            break;
        game_reset_flags_and_state();
        net_lobby_phase++;
        net_lobby_step = 0;
        break;
    }
    SERVICE_LINK();
}

void net_lobby_notice_screen_tick(void)
{
    signed char command, type;
    u8 length;
    switch (net_lobby_step) {
    case 0:
        net_lobby_step++;
        screen_fade_out_start(0xff000000, 0, 20);
        net_menu_timers.words[4] = 20;
        break;
    case 1:
        if (--net_menu_timers.words[4] > 0)
            break;
        game_reset_flags_and_state();
        menu_spawn_diagonal_sprites();
        screen_fade_in_start(0xff000000, 0, 20);
        text_entry_spawn_notice_overlay();
        net_lobby_step = 2;
        net_menu_timers.words[4] = 620;
        break;
    case 2:
        if ((--net_menu_timers.words[4] < 360 && menu_buttons_pressed(256)) ||
            net_menu_timers.words[4] < 0) {
            net_lobby_phase++;
            net_lobby_step = 0;
        }
        break;
    }
    SERVICE_LINK();
}

void net_lobby_rank_result_tick(void)
{
    signed char command, type;
    u8 length;
    switch (net_lobby_step) {
    case 0:
        if (net_profile_rank != net_profile_prev_rank && net_boot_entry_mode == 3) {
            net_lobby_step++;
            game_reset_flags_and_state();
            rank_result_banner_trigger(net_profile_prev_rank);
            screen_fade_in_start(0xff000000, 0, 20);
            net_menu_timers.words[4] = 0;
        } else {
            net_lobby_phase++;
            net_lobby_step = 0;
        }
        net_lobby_wait_frames = 172;
        net_profile_prev_rank = net_profile_rank;
        memset(net_peer_name, 0, 18);
        memset(net_opponent_message, 0, 128);
        net_report_wins = net_report_losses = net_report_matches = 0;
        if (net_boot_entry_mode != 3) {
            net_session_wins = net_session_losses = net_session_draws = net_session_matches = 0;
        }
        net_profile_matches = net_profile_wins + net_profile_losses + net_profile_draws;
        configuration_defaults_reset();
        break;
    case 1:
        net_lobby_wait_frames--;
        if (net_lobby_wait_frames < 0) {
            net_lobby_wait_frames = 540;
            net_lobby_step++;
        }
        break;
    case 2:
        net_lobby_wait_frames--;
        if (net_lobby_wait_frames < 0 || pad_confirm_pressed()) {
            net_lobby_step++;
            net_lobby_wait_frames = 16;
            rank_result_banner_mark_done();
        }
        break;
    case 3:
        net_lobby_wait_frames--;
        if (net_lobby_wait_frames < 0 || pad_confirm_pressed()) {
            net_lobby_phase++;
            net_lobby_step = 0;
        }
        break;
    }
    SERVICE_LINK();
}
