/* @unit 0c024484-0c024688 @fill 00 -extra=a=400 */
#include "ps2_net.h"
typedef unsigned char u8;

extern int net_match_phase_dispatch(void);
extern void menu_currency_summary_draw(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern int network_socket_read(int handle, void *buffer, int size);
extern void network_profile_payload_read(void);
extern void opponent_message_scene_start(void);
extern int menu_apply_pending_mode(void);
extern short menu_buttons_pressed(int mask);
extern void audio_play_player_sound(int bank, int sound);
extern int menu_adjust_value_with_sound(signed char *, unsigned char, unsigned char);
extern void screen_fade_out_start(int colour, int value, int frames);

typedef NetMenuTimers LinkClock;

typedef struct {
    signed char pending;
    signed char previous;
} SelectionHistory;

typedef struct {
    short c6c;
    short c6e;
    short c70;
    short c72;
} LobbyLimits;

extern LinkClock net_menu_timers;
extern int net_match_phase;
extern int net_lobby_socket;
extern char net_lobby_message_text[];
extern signed char net_lobby_phase;
extern signed char net_menu_secondary_choice[1];
extern SelectionHistory net_menu_prev_choice;
extern signed char net_profile_rank;
extern LobbyLimits net_profile_wins;
extern short menu_choice_panel_result;

void net_lobby_profile_menu_update(void)
{
    signed char command;
    signed char type;
    int old;
    u8 length;
    int i;

    if (net_match_phase) {
        net_match_phase_dispatch();
        return;
    }
    net_menu_timers.timer = 0;
    menu_currency_summary_draw();
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        if (command == 'b' && type == 5) {
            int (*receive)(int, void *, int) = network_socket_read;
            int *sock = &net_lobby_socket;
            char *text;
            receive(*sock, &length, 1);
            text = net_lobby_message_text;
            for (i = 0; i < length; i++) {
                receive(*sock, text + i, 1);
            }
            net_lobby_message_text[i] = 0;
        } else if (command == 'e' && type == 6) {
            network_profile_payload_read();
            net_match_phase = 1;
            opponent_message_scene_start();
            return;
        } else {
            network_profile_command_handle(&command, &length, &type);
        }
    }
    if (menu_apply_pending_mode())
        return;
    if (menu_buttons_pressed(0x101)) {
        net_lobby_phase += 2;
        net_menu_timers.timer = 0;
        audio_play_player_sound(0, 3);
        return;
    } else {
        {
            signed char *sel = net_menu_secondary_choice;
            old = *sel;
            menu_adjust_value_with_sound(sel, 3, 2);
            if (old != *sel) {
                net_menu_prev_choice.previous = old;
            }
        }
        if ((net_profile_rank > 14 || net_profile_wins.c72 > 20 || net_profile_wins.c6c > 12) &&
            net_menu_secondary_choice[0] == 2) {
            if (net_menu_prev_choice.previous < 2)
                net_menu_secondary_choice[0] = 3;
            else
                net_menu_secondary_choice[0] = 1;
        }
        if (menu_buttons_pressed(0x40) || menu_choice_panel_result == 2) {
            if (menu_choice_panel_result != 2)
                audio_play_player_sound(0, 4);
            ++net_lobby_phase;
            menu_choice_panel_result = net_menu_timers.timer = 0;
            screen_fade_out_start(0xff000000, 0, 20);
        }
    }
}
