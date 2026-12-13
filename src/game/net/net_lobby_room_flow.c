/* @unit 0c024cd4-0c026280 @data 0c1a8c30-0c1a8c74 @fill 00 -extra=a=400 */
#include "ps2_lobby.h"
#include "ps2_math.h"
#include "ps2_net.h"
typedef unsigned char u8;
typedef NetLobbyRoom LobbyRoomEntry;
typedef NetLobbyRoundInfo NetRound;

extern int net_lobby_socket;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern signed char net_lobby_fade_step_0c30985d;
extern signed char net_lobby_room_cursor;
extern signed char net_menu_choice[];
extern short net_lobby_wait_frames;
extern signed char net_lobby_room_page_max;
extern signed char net_lobby_room_page;
extern signed char net_lobby_room_first;
extern signed char net_lobby_room_count;
extern signed char net_lobby_connection_state;
extern signed char net_lobby_selected_room;
extern NetRound net_lobby_round_info;
extern int net_match_phase;
extern short menu_choice_panel_result;
extern short menu_message_log_open;
extern short net_menu_countdown[];
extern NetMenuTimers net_menu_timers;
extern signed char net_link_error;
extern LobbyRoomEntry net_lobby_rooms[];
extern char net_lobby_status_text[];

extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern void network_profile_payload_read(void);
extern int network_socket_read(int handle, void *buffer, int size);
extern int network_socket_write(int handle, void *buffer, int size);
extern void opponent_message_scene_start(void);
extern char *strcpy(char *destination, const char *source);
extern void net_match_phase_dispatch(void);
extern int menu_apply_pending_mode(void);
extern int pad_confirm_pressed(void);
extern int pad_cancel_pressed(void);
extern int pad_confirm_pressed_alt(void);
extern int pad_cancel_pressed_alt(void);
extern unsigned short request_settings_first_value(void);
extern int menu_cycle_selection_with_sound(unsigned short, int, int);
extern void menu_dialog_open_message(int id);
extern void audio_play_player_sound(int, int);
extern void screen_fade_out_start(int colour, int value, int frames);
extern void screen_fade_in_start(int colour, int value, int frames);
extern void lobby_room_list_dispatch(void);
#define MODE (net_lobby_phase)
#define STEP (net_lobby_step)
#define LINK (net_lobby_socket)
typedef Vec3 LabelPos;
extern short data_0c309bc8;
extern char net_chat_entry_text[];
extern char net_profile_name[];
extern signed char net_chat_sender_id[];
extern signed char net_chat_sender_name[];
extern signed char net_chat_message[];
extern unsigned char data_0c30efa1;
extern signed char net_menu_secondary_choice[1];
extern signed char net_lobby_chat_cursor;
extern int net_lobby_reply_timeout;
extern void screen_fade_clear(void);
extern void menu_message_queue_clear(void);
extern int game_reset_flags_and_state(void);
extern void lobby_select_sprites_spawn(void);
extern void text_entry_session_open(int, int, int, int, int);
extern int text_entry_session_tick(void);
extern unsigned int strlen(const char *);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, unsigned int);
extern void font_text_set_uniform_scale(float scale);
extern void font_text_set_palette(int);
extern void font_text_queue_append_string(float, float, float, void *);
extern int runtime_sprintf(char *, const char *, ...);
extern void lobby_room_list_init(void);
extern void menu_message_log_draw(void);
extern void menu_message_queue_append(void *, void *, void *);
extern short menu_buttons_pressed(int);
extern int text_entry_confirm_pressed(void);
extern void menu_draw_formatted_text(unsigned char, unsigned char, unsigned char, const char *,
                                     ...);
extern void menu_dialog_request_close(int);
extern void name_entry_reset_editor(void);
extern void net_lobby_save_and_reset_mode(void);
void net_lobby_chat_entry_tick(void);
void net_lobby_room_header_draw(void);

void net_lobby_room_info_receive(void)
{
    signed char command, type;
    u8 length;
    signed char unused_frame
        [128]; /* @unused-frame 128 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 37 words */
    int i;

    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 100 && type == 1) {
        network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count], 1);
        network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count] + 1, 1);
        network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count] + 2, 1);
        network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count] + 4, 1);
        network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count] + 5, 1);
        network_socket_read(LINK, &length, 1);
        for (i = 0; i < length; i++)
            network_socket_read(LINK, &net_lobby_rooms[net_lobby_room_count].name[i], 1);
        net_lobby_rooms[net_lobby_room_count].name[i] = 0;
        net_lobby_room_first++;
        net_lobby_room_count++;
        if (net_lobby_room_first > net_lobby_round_info.rounds || net_lobby_room_count > 9) {
            MODE++;
            net_lobby_room_cursor = 0;
        } else {
            MODE--;
        }
        strcpy(net_lobby_status_text, "ROOM INFO GET!\0");
    } else if (command == 101 && type == 6) {
        network_profile_payload_read();
        net_match_phase = 1;
        opponent_message_scene_start();
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_room_list_tick(void)
{
    signed char command, size, count, status;
    short id, value;
    signed char packet[128], text[128];
    signed char unused_frame
        [256]; /* @unused-frame 256 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 28 words */
    int i;
    unsigned short keys;

    if (net_match_phase) {
        net_match_phase_dispatch();
        return;
    }
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, (u8 *)&count, &size);
        if (command == 100 && size == 1) {
            network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count], 1);
            network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count] + 1, 1);
            network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count] + 2, 1);
            network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count] + 4, 1);
            network_socket_read(LINK, (char *)&net_lobby_rooms[net_lobby_room_count] + 5, 1);
            network_socket_read(LINK, &count, 1);
            for (i = 0; i < (u8)count; i++)
                network_socket_read(LINK, &net_lobby_rooms[net_lobby_room_count].name[i], 1);
            net_lobby_rooms[net_lobby_room_count].name[i] = 0;
        } else if (command == 100 && size == 2) {
            network_socket_read(LINK, &id, 1);
            network_socket_read(LINK, (char *)&id + 1, 1);
            network_socket_read(LINK, &status, 1);
            for (i = 0; i < 10; i++) {
                if (net_lobby_rooms[i].id == id) {
                    net_lobby_rooms[i].status = status;
                    break;
                }
            }
        } else if (command == 100 && size == 3) {
            network_socket_read(LINK, &id, 1);
            network_socket_read(LINK, (char *)&id + 1, 1);
            network_socket_read(LINK, &status, 1);
            network_socket_read(LINK, &value, 1);
            network_socket_read(LINK, (char *)&value + 1, 1);
            for (i = 0; i < 10; i++) {
                if (net_lobby_rooms[i].id == id) {
                    net_lobby_rooms[i].status = status;
                    net_lobby_rooms[i].value = value;
                    break;
                }
            }
        } else if (command == 100 && size == 4) {
            network_socket_read(LINK, &id, 1);
            network_socket_read(LINK, (char *)&id + 1, 1);
            network_socket_read(LINK, &count, 1);
            {
                char *p;
                i = 0;
                p = (char *)text;
                while (i < (u8)count) {
                    network_socket_read(LINK, p + i, 1);
                    i++;
                }
            }
            text[i] = 0;
            for (i = 0; i < 10; i++) {
                if (net_lobby_rooms[i].id == id) {
                    strcpy(net_lobby_rooms[i].name, (char *)text);
                    break;
                }
            }
        } else if (command == 101 && size == 6) {
            network_profile_payload_read();
            net_match_phase = 1;
            opponent_message_scene_start();
            return;
        } else {
            network_profile_command_handle(&command, (u8 *)&count, &size);
        }
    }
    if (menu_apply_pending_mode())
        return;
    if (net_lobby_connection_state) {
        if (pad_confirm_pressed_alt() || pad_cancel_pressed_alt())
            net_lobby_connection_state = 0;
        else
            return;
    }
    if (pad_confirm_pressed() && !menu_choice_panel_result) {
        if (!net_lobby_rooms[net_lobby_room_cursor].status) {
            MODE = 7;
            net_lobby_connection_state = 1;
            net_lobby_wait_frames = 0;
            menu_dialog_open_message(71);
        } else if (net_lobby_rooms[net_lobby_room_cursor].status == 2) {
            MODE = 7;
            net_lobby_connection_state = 2;
            net_lobby_wait_frames = 0;
            menu_dialog_open_message(71);
        } else {
            packet[0] = 115;
            packet[1] = 5;
            packet[2] = 1;
            packet[3] = net_lobby_rooms[net_lobby_room_cursor].id;
            packet[4] = (net_lobby_rooms[net_lobby_room_cursor].id & 0xff00) >> 8;
            network_socket_write(LINK, packet, packet[1]);
            MODE++;
            STEP = 0;
            net_lobby_substep = 0;
            net_lobby_fade_step_0c30985d = 0;
            net_lobby_connection_state = 0;
            net_lobby_selected_room = net_lobby_room_cursor;
            menu_message_log_open = 0;
            audio_play_player_sound(0, 3);
            net_menu_countdown[0] = 0;
            return;
        }
        STEP = 1;
    } else if (pad_cancel_pressed() || menu_choice_panel_result == 2) {
        if (STEP) {
            STEP = 0;
            net_lobby_connection_state = 0;
            menu_choice_panel_result = 0;
            return;
        }
        packet[0] = 112;
        packet[1] = 4;
        packet[2] = 2;
        packet[3] = 1;
        network_socket_write(LINK, packet, packet[1]);
        if (menu_choice_panel_result != 2)
            audio_play_player_sound(0, 4);
        MODE = 0;
        net_lobby_connection_state = 0;
        menu_choice_panel_result = 0;
        net_menu_countdown[0] = 0;
        screen_fade_out_start(0xff000000, 0, 20);
    } else if (!STEP) {
        keys = request_settings_first_value();
        if (keys & 0x3000) {
            net_lobby_room_cursor = menu_cycle_selection_with_sound(keys, net_lobby_room_cursor,
                                                                    net_lobby_room_count - 1);
        } else {
            if (keys & 0x800) {
                if (--net_lobby_room_page < 0) {
                    net_lobby_room_page = 0;
                } else {
                    net_lobby_room_first = net_lobby_room_page * 10 + 1;
                    net_lobby_room_count = 0;
                    MODE = 2;
                    net_lobby_room_cursor = 0;
                    audio_play_player_sound(0, 5);
                }
            } else if (keys & 0x400) {
                signed char *max_page = &net_lobby_room_page_max;
                if (++net_lobby_room_page > *max_page) {
                    net_lobby_room_page = *max_page;
                } else {
                    net_lobby_room_first = net_lobby_room_page * 10 + 1;
                    net_lobby_room_count = 0;
                    MODE = 2;
                    net_lobby_room_cursor = 0;
                    audio_play_player_sound(0, 5);
                }
            }
        }
    }
    lobby_room_list_dispatch();
}

void net_lobby_room_join_reply_tick(void)
{
    signed char command, type;
    u8 length;
    signed char packet[128];

    if (++net_menu_timers.timer == 16)
        screen_fade_out_start(0xff000000, 0, 20);
    {
        short *t = &net_menu_timers.timer;
        if (*t < 36) {
            lobby_room_list_dispatch();
            return;
        } else {
            *t = 36;
        }
    }
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 99 && type == 1) {
        network_socket_read(LINK, &data_0c309bc8, 1);
        network_socket_read(LINK, (char *)&data_0c309bc8 + 1, 1);
        network_socket_read(LINK, &command, 1);
        switch (command) {
        case 0:
            MODE = 7;
            net_lobby_connection_state = 1;
            net_lobby_wait_frames = 0;
            menu_dialog_open_message(72);
            screen_fade_clear();
            break;
        case 1:
            packet[0] = 116;
            packet[1] = 5;
            packet[2] = 3;
            packet[3] = net_lobby_rooms[net_lobby_selected_room].id;
            packet[4] = (net_lobby_rooms[net_lobby_selected_room].id & 0xff00) >> 8;
            network_socket_write(LINK, packet, packet[1]);
            MODE++;
            STEP = 0;
            net_lobby_room_cursor = 0;
            menu_message_queue_clear();
            game_reset_flags_and_state();
            lobby_select_sprites_spawn();
            net_menu_timers.timer = 0;
            screen_fade_in_start(0xff000000, 0, 20);
            break;
        case 2:
            MODE = 7;
            net_lobby_connection_state = 2;
            net_lobby_wait_frames = 0;
            menu_dialog_open_message(71);
            screen_fade_clear();
            break;
        }
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_chat_entry_tick(void)
{
    signed char packet[384];
    signed char
        unused_frame[12]; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes) */
    int result;
    int length;
    signed char *tail;

    if (!net_lobby_fade_step_0c30985d) {
        net_lobby_fade_step_0c30985d++;
        text_entry_session_open(0, 58, (int)net_chat_entry_text, 34, 0);
    } else if (net_lobby_fade_step_0c30985d == 1) {
        result = text_entry_session_tick();
        if (result == 0)
            return;
        net_lobby_fade_step_0c30985d++;
        if (result >= 0 && (int)strlen(net_chat_entry_text) >= 1) {
            packet[0] = 123;
            packet[2] = 1;
            packet[3] = strlen(net_profile_name);
            memcpy(packet + 4, net_profile_name, packet[3]);
            length = packet[3] + 4;
            tail = packet + length;
            *tail = strlen(net_chat_entry_text);
            memcpy(tail + 1, net_chat_entry_text, *tail);
            packet[1] = length + *tail + 1;
            network_socket_write(LINK, packet, packet[1]);
        }
        memset(net_chat_entry_text, 0, 128);
    } else {
        net_lobby_substep = 0;
        net_lobby_fade_step_0c30985d = 0;
    }
}

void net_lobby_room_header_draw(void)
{
    char text[16];
    LabelPos layout[3] = {
        {300.0f, 36.0f, 640.0f}, {462.0f, 36.0f, 640.0f}, {498.0f, 36.0f, 640.0f}};
    font_text_set_uniform_scale(0.75f);
    font_text_set_palette(7);
    font_text_queue_append_string(layout[0].x, layout[0].y, layout[0].z,
                                  net_lobby_rooms[net_lobby_selected_room].name);
    runtime_sprintf(text, "%3d", net_lobby_rooms[net_lobby_selected_room].value);
    font_text_queue_append_string(layout[1].x, layout[1].y, layout[1].z, text);
    font_text_queue_append_string(layout[2].x, layout[2].y, layout[2].z, (void *)"\x90\x6c\0");
    font_text_set_uniform_scale(1.0f);
}

void net_lobby_room_menu_tick(void)
{
    signed char command, type, status;
    u8 length;
    short id, value;
    signed char packet[384];
    signed char unused_frame
        [140]; /* @unused-frame 140 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 11 words */
    int i;

    if (net_match_phase) {
        net_match_phase_dispatch();
    } else {
        if (++net_menu_countdown[0] >= 20) {
            net_menu_countdown[0] = 20;
            if (STEP == 2) {
                net_lobby_mode = 2;
                MODE = 1;
                STEP = 0;
                lobby_room_list_init();
                lobby_room_list_dispatch();
                return;
            }
            menu_message_log_draw();
            net_lobby_room_header_draw();
            if (net_control_socket_poll_ready()) {
                net_control_packet_dispatch(&command, &length, &type);
                if (command == 107 && type == 1) {
                    {
                        char *p;
                        i = 0;
                        p = net_chat_sender_id;
                        while (i < 6) {
                            network_socket_read(LINK, p + i, 1);
                            i++;
                        }
                    }
                    ((char *)&net_chat_sender_id)[i] = 0;
                    network_socket_read(LINK, &length, 1);
                    {
                        char *p;
                        i = 0;
                        p = net_chat_sender_name;
                        while (i < length) {
                            network_socket_read(LINK, p + i, 1);
                            i++;
                        }
                    }
                    net_chat_sender_name[i] = 0;
                    network_socket_read(LINK, &length, 1);
                    {
                        char *p;
                        i = 0;
                        p = net_chat_message;
                        while (i < length) {
                            network_socket_read(LINK, p + i, 1);
                            i++;
                        }
                    }
                    net_chat_message[i] = 0;
                    menu_message_queue_append(&net_chat_sender_id, &net_chat_sender_name,
                                              &net_chat_message);
                } else if (command == 99 && type == 2) {
                    network_socket_read(LINK, &data_0c309bc8, 1);
                    network_socket_read(LINK, (char *)&data_0c309bc8 + 1, 1);
                    network_socket_read(LINK, &command, 1);
                    if (command) {
                        packet[0] = 112;
                        packet[1] = 4;
                        packet[2] = 4;
                        packet[3] = 1;
                        network_socket_write(LINK, packet, packet[1]);
                        net_lobby_room_first = net_lobby_room_page * 10 + 1;
                        net_lobby_room_count = 0;
                        STEP = 2;
                        net_menu_countdown[0] = 0;
                        screen_fade_out_start(0xff000000, 0, 20);
                    } else {
                        STEP = 0;
                    }
                } else if (command == 100 && type == 3) {
                    network_socket_read(LINK, &id, 1);
                    network_socket_read(LINK, (char *)&id + 1, 1);
                    network_socket_read(LINK, &status, 1);
                    network_socket_read(LINK, &value, 1);
                    network_socket_read(LINK, (char *)&value + 1, 1);
                    for (i = 0; i < 10; i++) {
                        if (net_lobby_rooms[i].id == id) {
                            net_lobby_rooms[i].status = status;
                            net_lobby_rooms[i].value = value;
                            break;
                        }
                    }
                } else if (STEP == 0 && command == 101 && type == 6) {
                    network_profile_payload_read();
                    net_match_phase = 1;
                    opponent_message_scene_start();
                    return;
                } else {
                    network_profile_command_handle(&command, &length, &type);
                }
            }
            if (STEP)
                return;
            if (menu_apply_pending_mode())
                return;
            if (!net_lobby_substep) {
                if (menu_buttons_pressed(10) || (data_0c30efa1 & 8))
                    menu_message_log_open ^= 1;
                if (menu_message_log_open) {
                    if (menu_buttons_pressed(64) || menu_choice_panel_result)
                        menu_message_log_open = 0;
                    else
                        return;
                }
                if (pad_confirm_pressed() && !menu_choice_panel_result) {
                    switch (net_lobby_room_cursor) {
                    case 2:
                        packet[0] = 117;
                        packet[1] = 3;
                        packet[2] = 1;
                        network_socket_write(LINK, packet, packet[1]);
                        net_lobby_mode = 3;
                        MODE = 0;
                        net_link_error = 0;
                        break;
                    case 1:
                        net_lobby_substep++;
                        net_lobby_fade_step_0c30985d = 0;
                        break;
                    case 0:
                        MODE = 8;
                        STEP = 0;
                        net_lobby_room_cursor = 0;
                        net_menu_countdown[0] = 0;
                        break;
                    }
                    audio_play_player_sound(0, 3);
                } else if (pad_cancel_pressed_alt() || menu_choice_panel_result == 2) {
                    packet[0] = 115;
                    packet[1] = 5;
                    packet[2] = 2;
                    packet[3] = data_0c309bc8;
                    packet[4] = (data_0c309bc8 & 0xff00) >> 8;
                    network_socket_write(LINK, packet, packet[1]);
                    if (menu_choice_panel_result != 2)
                        audio_play_player_sound(0, 4);
                    STEP = 1;
                    menu_choice_panel_result = 0;
                } else if (text_entry_confirm_pressed()) {
                    net_lobby_substep++;
                    net_lobby_fade_step_0c30985d = 0;
                } else if (menu_buttons_pressed(2048)) {
                    if (net_lobby_room_cursor == 2) {
                        net_lobby_room_cursor = 0;
                        audio_play_player_sound(0, 5);
                    }
                } else if (menu_buttons_pressed(1024)) {
                    if (!net_lobby_room_cursor) {
                        net_lobby_room_cursor = 2;
                        audio_play_player_sound(0, 5);
                    }
                }
            } else {
                net_lobby_chat_entry_tick();
            }
        }
    }
}

void net_lobby_opponent_names_wait_tick(void)
{
    signed char command, type;
    u8 length;
    signed char unused_frame
        [384]; /* @unused-frame 384 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 6 words */
    int i;

    if (net_match_phase) {
        net_match_phase_dispatch();
        return;
    }
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        if (command == 107 && type == 1) {
            for (i = 0; i < 6; i++) {
                network_socket_read(LINK, &((char(*)[8])net_chat_sender_id)[0][i], 1);
                continue;
            }
            net_chat_sender_id[i] = 0;
            network_socket_read(LINK, &length, 1);
            {
                char *p = net_chat_sender_name;
                for (i = 0; i < length; i++) {
                    network_socket_read(LINK, p + i, 1);
                    continue;
                }
            }
            network_socket_read(LINK, &length, 1);
            {
                char *p = net_chat_message;
                for (i = 0; i < length; i++)
                    network_socket_read(LINK, p + i, 1);
            }
            menu_draw_formatted_text(3, 9, 0, "%s>%s\0\0", net_chat_sender_name, net_chat_message);
        } else if (command == 101 && type == 6) {
            network_profile_payload_read();
            net_match_phase = 1;
            net_lobby_wait_frames = 600;
            net_lobby_connection_state = 0;
            opponent_message_scene_start();
            return;
        } else {
            network_profile_command_handle(&command, &length, &type);
        }
    }
    if (net_lobby_wait_frames++ >= 600 ||
        (net_lobby_wait_frames >= 60 && (pad_confirm_pressed_alt() || pad_cancel_pressed_alt()))) {
        MODE = 4;
        STEP = 0;
        if (net_lobby_connection_state == 1)
            menu_dialog_request_close(72);
        else
            menu_dialog_request_close(71);
        net_lobby_connection_state = 0;
    }
}

void net_lobby_exit_fade_tick(void)
{
    signed char command, type;
    u8 length;
    signed char unused_frame
        [384]; /* @unused-frame 384 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 15 words */

    menu_message_log_draw();
    net_lobby_room_header_draw();
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
    if (++net_menu_timers.timer == 16)
        screen_fade_out_start(0xff000000, 0, 20);
    if (net_menu_timers.timer < 36)
        return;
    net_lobby_mode = 4;
    MODE = 0;
    STEP = 0;
    net_lobby_substep = 0;
    net_lobby_room_cursor = 0;
    net_link_error = 0;
    game_reset_flags_and_state();
    name_entry_reset_editor();
    net_menu_timers.timer = 0;
}

void net_lobby_disconnect_wait_tick(void)
{
    signed char command, type;
    u8 length;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
    if (++net_menu_timers.timer < 20)
        return;
    net_lobby_mode = 1;
    MODE = 0;
    STEP = 0;
    net_menu_secondary_choice[0] = 0;
    net_menu_timers.timer = 0;
}

void net_lobby_host_names_wait_tick(void)
{
    signed char command, type, result;
    u8 length;
    signed char packet[128];
    int i;

    menu_message_log_draw();
    net_lobby_room_header_draw();
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if (command == 107 && type == 1) {
        {
            char *p = net_chat_sender_id;
            i = 0;
            while (i < 6) {
                network_socket_read(LINK, p + i, 1);
                i++;
            }
        }
        net_chat_sender_id[i] = 0;
        network_socket_read(LINK, &length, 1);
        {
            char *p = net_chat_sender_name;

            for (i = 0; i < length; i++)
                network_socket_read(LINK, p + i, 1);
        }
        net_chat_sender_name[i] = 0;
        network_socket_read(LINK, &length, 1);
        {
            char *p = net_chat_message;

            for (i = 0; i < length; i++)
                network_socket_read(LINK, p + i, 1);
        }
        net_chat_message[i] = 0;
        menu_message_queue_append(&net_chat_sender_id, &net_chat_sender_name, &net_chat_message);
    } else if (command == 101 && type == 1) {
        network_socket_read(LINK, &result, 1);
        switch (result) {
        case 0:
        case 3:
            MODE++;
            STEP = 1;
            net_lobby_reply_timeout = 60;
            break;
        case 1:
            packet[0] = 118;
            packet[1] = 3;
            packet[2] = 1;
            network_socket_write(LINK, packet, packet[1]);
            MODE = 2;
            STEP = 0;
            net_menu_countdown[0] = 0;
            screen_fade_out_start(0xff000000, 0, 20);
            break;
        case 2:
            MODE = 7;
            STEP = 0;
            net_lobby_chat_cursor = 0;
            net_lobby_room_header_draw();
            break;
        }
    } else if (net_link_error) {
        net_lobby_save_and_reset_mode();
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

void net_lobby_entry_result_tick(void)
{
    signed char command, type, result;
    u8 length;
    signed char packet[128];

    switch (STEP) {
    case 0:
        if (!net_control_socket_poll_ready())
            return;
        net_control_packet_dispatch(&command, &length, &type);
        if (command == 101 && type == 1) {
            network_socket_read(LINK, &result, 1);
            switch (result) {
            case 0:
            case 3:
                STEP = 1;
                net_lobby_reply_timeout = 60;
                break;
            case 1:
                packet[0] = 118;
                packet[1] = 3;
                packet[2] = 1;
                network_socket_write(LINK, packet, packet[1]);
                MODE++;
                STEP = 0;
                net_menu_countdown[0] = 0;
                screen_fade_out_start(0xff000000, 0, 20);
                break;
            case 2:
                STEP = 2;
                net_lobby_reply_timeout = 60;
                break;
            }
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
        } else {
            network_profile_command_handle(&command, &length, &type);
        }
        return;
    case 1:
        if (net_lobby_reply_timeout-- > 0)
            break;
        net_lobby_mode = 2;
        MODE = 6;
        STEP = 0;
        break;
    case 2:
        if (net_lobby_reply_timeout-- > 0)
            break;
        net_lobby_mode = 2;
        MODE = 6;
        STEP = 0;
        break;
    }
}
