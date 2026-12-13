/* @unit 0c02396c-0c023b60 @fill 00 -extra=a=400 */
#include "ps2_types.h"
typedef signed char LobbyChoiceView[1];

extern void net_match_phase_dispatch(void);
extern void menu_currency_summary_draw(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern short net_menu_countdown[];
extern signed char net_lobby_phase;
extern int net_match_phase;
extern int net_lobby_socket;
extern char net_lobby_message_text[];
extern short menu_choice_panel_result;
extern signed char net_menu_choice[1];
extern signed char net_menu_prev_choice;
extern int data_0c5426ec[];
extern int network_socket_read(int handle, void *buffer, int size);
extern void network_profile_payload_read(void);
extern void opponent_message_scene_start(void);
extern int menu_apply_pending_mode(void);
extern short menu_buttons_pressed(int mask);
extern void audio_play_player_sound(int bank, int sound);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
void net_lobby_wait_before_advancing(void)
{
    int command;
    int length;
    int type;

    menu_currency_summary_draw();
    if (--net_menu_countdown[0] < 2)
        ++net_lobby_phase;
    if (net_control_socket_poll_ready() != 0) {
        net_control_packet_dispatch((signed char *)&command, (u8 *)&length, (signed char *)&type);
        network_profile_command_handle((signed char *)&command, (u8 *)&length,
                                       (signed char *)&type);
    }
}

void net_lobby_handle_message_selection(void)
{
    unsigned char length;
    signed char type;
    signed char command;
    int i;

    if (net_match_phase != 0) {
        net_match_phase_dispatch();
        return;
    }
    net_menu_countdown[0] = 0;
    menu_currency_summary_draw();
    if (net_control_socket_poll_ready() != 0) {
        net_control_packet_dispatch(&command, &length, &type);
        if (command == 'b' && type == 5) {
            int *handle = &net_lobby_socket;
            char *message;
            network_socket_read(*handle, &length, 1);
            message = net_lobby_message_text;
            i = 0;
            while (i < length) {
                network_socket_read(*handle, message + i, 1);
                i = i + 1;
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
    if (menu_apply_pending_mode() != 0)
        return;
    if (menu_choice_panel_result == 2)
        menu_choice_panel_result = 0;
    if (menu_buttons_pressed(0x101) && !menu_choice_panel_result) {
        net_lobby_phase = net_lobby_phase + 1;
        net_menu_countdown[0] = 0;
        audio_play_player_sound(0, 3);
    } else {
        {
            signed char *choice = &net_menu_choice[0];
            int prior = *choice;
            menu_adjust_value_with_sound((unsigned char *)choice, 4, 2);
            if (prior != *choice)
                net_menu_prev_choice = prior;
        }
        if (data_0c5426ec[0] != 1 && (*(LobbyChoiceView *)&net_menu_choice[0])[0] == 2) {
            signed char *choice = &net_menu_choice[0];
            if (net_menu_prev_choice < 2)
                *choice = 3;
            else
                *choice = 1;
        }
    }
}
