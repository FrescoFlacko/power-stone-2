/* @unit 0c02917c-0c0298c8 @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_net.h"
/* Online lobby: reply handlers that read a packet header (command, length, kind) and its payload from the
   link channel and acknowledge with their own packets, the lobby screen entry by menu mode, and the
   entry-confirmation screen that finally sends the 0x75/10 entry packet. */
extern int net_lobby_socket; /* link channel */
extern signed char net_local_player_index; /* replies outstanding */
extern int net_match_phase; /* lobby link state */
extern signed char net_menu_choice[];
extern signed char data_0c30541e[1];
extern signed char net_local_option_flag;
extern signed char net_remote_entry_kind;
typedef NetMenuTimers LobbyScreen;
extern LobbyScreen
    net_menu_timers; /* lobby screen state; frames is also bound as net_menu_countdown */
extern signed char net_link_error; /* link error */
extern signed char net_lobby_mode, net_lobby_phase;
extern signed char net_lobby_step, net_lobby_substep;
extern signed char net_profile_title[];
extern u8 net_lobby_rooms[]; /* player records, 134 bytes each */
extern signed char net_peer_id[];
extern signed char net_lobby_confirm_phase; /* confirmation phase */
extern signed char net_lobby_confirm_choice; /* confirmation choice */
extern short net_lobby_confirm_timer; /* confirmation timer */
extern short net_lobby_wait_frames;
#define WAIT_FRAMES net_lobby_wait_frames
extern signed char net_entry_kind;
#define ENTRY_KIND net_entry_kind
extern NetTextBuffer net_text_buffer;
#define NAME net_text_buffer.bytes
extern signed char net_profile_rank;
#define LOBBY_SLOT net_profile_rank
extern char net_chat_entry_text[];
#define ENTRY_BUFFER net_chat_entry_text
extern signed char net_remote_option_flag;
#define LOBBY_FLAG net_remote_option_flag
extern signed char net_lobby_selected_room;
#define PLAYER_INDEX net_lobby_selected_room
extern u8 net_receive_buffer[];
#define ROOM_LIST net_receive_buffer
int net_control_socket_poll_ready(void);
void net_control_packet_dispatch(signed char *command, u8 *length, signed char *kind);
void network_profile_command_handle(signed char *command, u8 *length, signed char *kind);
void net_lobby_save_and_reset_mode(void);
int network_socket_read(int channel, void *dst, int n);
int network_socket_write(int channel, void *packet, int n);
int pad_confirm_pressed_alt(void);
int pad_cancel_pressed_alt(void);
void game_reset_flags_and_state(void);
void result_screen_spawn(void);
void screen_fade_in_start(int colour, int a, int frames);
void screen_fade_clear(void);
void adxt_ramp_preset_zero_to_one(int, int);
void menu_currency_secondary_sprites_init(void);
void lobby_room_list_init(void);
void lobby_room_list_dispatch(void);
void lobby_select_sprites_spawn(void);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void name_entry_reset_editor(void);
void name_entry_update(void);
void *menu_sprite_spawn_with_callback(int, void (*)(void));
void lobby_player_record_draw(void);
void lobby_player_record_panel_update(void);
void menu_spawn_glyph_pair(signed char, float, float);
void play_time_overlay_spawn(void);
void menu_currency_primary_sprites_init(void);
void menu_dialog_open_with_cursor(int, void *);
void menu_spawn_diagonal_sprites(void);
signed char menu_adjust_value_silently(u8 *, int, int);
int menu_input_slot_is_active(int);
void audio_play_player_sound(int, int);

void lobby_entry_reply_poll(void)
{
    u8 length[388];
    signed char kind;
    signed char command;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, length, &kind);
        if (command == 103 && kind == 1) {
            network_socket_read(net_lobby_socket, &net_local_player_index, 1);
            net_local_player_index--;
            net_match_phase++;
            net_menu_choice[0] = data_0c30541e[0] = 0;
            WAIT_FRAMES = 0;
            ENTRY_KIND = net_remote_entry_kind;
            game_reset_flags_and_state();
            result_screen_spawn();
            net_menu_timers.timer = 0;
            screen_fade_in_start(0xff000000, 0, 20);
        } else if (net_link_error) {
            net_lobby_save_and_reset_mode();
        } else {
            network_profile_command_handle(&command, length, &kind);
        }
    }
}

void lobby_entry_request_poll(void)
{
    char packet[384];
    signed char kind;
    u8 length;
    signed char command;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &kind);
        if (net_link_error) {
            net_lobby_save_and_reset_mode();
            return;
        } else {
            network_profile_command_handle(&command, &length, &kind);
        }
    }
    if (WAIT_FRAMES++ >= 300 ||
        (WAIT_FRAMES >= 60 && (pad_confirm_pressed_alt() || pad_cancel_pressed_alt()))) {
        packet[0] = 117;
        packet[1] = 6;
        packet[2] = 9;
        packet[3] = 1;
        packet[4] = 1;
        packet[5] = net_local_option_flag;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_match_phase++;
    }
}

void lobby_reply_packet_poll(void)
{
    char packet[384];
    u8 *name_cursor;
    signed char command;
    u8 count;
    signed char kind;
    u8 length;
    u8 flag;
    int i;

    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &kind);

    if (command == 101 && kind == 8) {
        network_socket_read(net_lobby_socket, &flag, 1);
        network_socket_read(net_lobby_socket, &length, 1);
        if ((signed char)flag == 1) {
            network_socket_read(net_lobby_socket, &LOBBY_FLAG, 1);
            packet[0] = 119;
            packet[1] = 3;
            packet[2] = 2;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else {
            net_match_phase = 0;
            return;
        }
    } else if (command == 103 && kind == 2) {
        for (i = 0; i < 14; i++)
            network_socket_read(net_lobby_socket, (void *)((unsigned int)net_profile_title + i), 1);
        packet[0] = 118;
        packet[1] = 3;
        packet[2] = 6;
        network_socket_write(net_lobby_socket, packet, packet[1]);
    } else if (command == 102 && kind == 6) {
        network_socket_read(net_lobby_socket, &count, 1);
        for (i = 0; i < count; i++)
            network_socket_read(net_lobby_socket, &ROOM_LIST[i], 1);
        if (!net_local_player_index) {
            packet[0] = 119;
            packet[1] = 3;
            packet[2] = 3;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        } else {
            net_match_phase = 7;
        }
    } else if (command == 103 && kind == 3) {
        network_socket_read(net_lobby_socket, &length, 1);
        name_cursor = NAME;
        for (i = 0; i < length; i++)
            network_socket_read(net_lobby_socket, name_cursor + i, 1);
        NAME[i] = 0;
        net_match_phase = 7;
        return;
    } else {
        if (net_link_error)
            net_lobby_save_and_reset_mode();
        else
            network_profile_command_handle(&command, &length, &kind);
        return;
    }
}

void lobby_screen_enter_by_mode(void)
{
    char packet[128];

    net_match_phase = 0;
    screen_fade_clear();
    adxt_ramp_preset_zero_to_one(1, 0);
    switch (net_lobby_mode) {
    case 1:
        menu_currency_secondary_sprites_init();
        break;
    case 2:
        if (net_lobby_phase != 6) {
            lobby_room_list_init();
            lobby_room_list_dispatch();
        } else {
            lobby_select_sprites_spawn();
            net_lobby_step = net_lobby_substep = 0;
            memset(ENTRY_BUFFER, 0, 128);
            packet[0] = 116;
            packet[1] = 5;
            packet[2] = 3;
            packet[3] = net_lobby_rooms[PLAYER_INDEX * 134];
            packet[4] = (*(short *)&net_lobby_rooms[PLAYER_INDEX * 134] & 0xff00) >> 8;
            network_socket_write(net_lobby_socket, packet, packet[1]);
        }
        break;
    case 3:
        break;
    case 4:
    case 7:
        name_entry_reset_editor();
        name_entry_update();
        break;
    case 5:
        break;
    case 6:
        break;
    case 8:
        menu_sprite_spawn_with_callback(19, lobby_player_record_draw);
        menu_sprite_spawn_with_callback(26, lobby_player_record_panel_update);
        menu_spawn_glyph_pair(LOBBY_SLOT, 200.0f, 45.0f);
        play_time_overlay_spawn();
        break;
    case 13:
        menu_currency_primary_sprites_init();
        break;
    }
}

void lobby_confirm_screen_update(void)
{
    char packet[128];
    signed char kind;
    u8 length;
    signed char command;

    short *frames = &net_menu_timers.timer;

    switch (net_lobby_confirm_phase) {
    case 0:
        net_lobby_confirm_phase++;
        net_lobby_confirm_timer = 46;
        break;
    case 1:
        if (--net_lobby_confirm_timer > 0)
            break;
        net_lobby_confirm_phase++;
        net_lobby_confirm_timer = 0;
        net_lobby_confirm_choice = 0;
        net_menu_timers.timer = 0;
        menu_dialog_open_with_cursor(28, &net_lobby_confirm_choice);
        menu_spawn_diagonal_sprites();
        break;
    case 2:
        if (++*frames < 32)
            return;
        net_lobby_confirm_phase++;
        break;
    case 3:
        if (menu_adjust_value_silently((u8 *)&net_lobby_confirm_choice, 1, 2)) {
            if (!menu_input_slot_is_active(0) || !menu_input_slot_is_active(1))
                net_lobby_confirm_choice = 0;
            else
                audio_play_player_sound(0, 5);
        } else {
            if (!menu_input_slot_is_active(0) || !menu_input_slot_is_active(1))
                net_lobby_confirm_choice = 0;
        }
        if (++net_lobby_confirm_timer > 600 || pad_confirm_pressed_alt()) {
            net_lobby_confirm_phase++;
            net_local_option_flag = net_lobby_confirm_choice;
            net_menu_timers.timer = 0;
            audio_play_player_sound(0, 3);
        }
        break;
    case 4:
        if (++*frames == 16)
            net_lobby_confirm_phase++;
        break;
    case 5:
        net_match_phase = 3;
        net_menu_timers.timer = 0;
        packet[0] = 117;
        packet[1] = 10;
        packet[2] = 6;
        memcpy(packet + 3, net_peer_id, 6);
        packet[9] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        break;
    default:
        break;
    }
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &kind);
        if (net_link_error)
            net_lobby_save_and_reset_mode();
        else
            network_profile_command_handle(&command, &length, &kind);
    }
}
