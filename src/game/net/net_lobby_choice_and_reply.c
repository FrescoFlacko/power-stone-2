/* @unit 0c023e9c-0c024208 @fill 00 -extra=a=400 */
#include "ps2_net.h"
/* Network lobby screens: each frame polls the link for a command reply (net_control_socket_poll_ready /
   net_control_packet_dispatch / network_profile_command_handle), then steps a menu sub-state byte (0x0c30985b) with a frame
   timer (0x0c30ef6c); confirmed choices go out as a 4-byte 'p' packet on the handle at
   0x0c309994 and set the next screen (0x0c309859 / 0x0c30985a). RAM names are not yet known. */
typedef unsigned char u8;
#define B(a) (*(signed char *)(a))
#define W(a) (*(short *)(a))
#define L(a) (*(int *)(a))

extern void net_match_phase_dispatch(void);
extern void menu_currency_summary_draw(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern int network_socket_read(int handle, void *buffer, int size);
extern int network_socket_write(int handle, void *buffer, int size);
extern void network_profile_payload_read(void);
extern void opponent_message_scene_start(void);
extern int menu_apply_pending_mode(void);
extern short menu_buttons_pressed(int mask);
extern void audio_play_player_sound(int bank, int sound);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
extern void screen_fade_in_start(int colour, int value, int frames);
extern void screen_fade_out_start(int colour, int value, int frames);
extern void game_reset_flags_and_state(void);
extern void play_time_overlay_spawn(void);
extern int menu_input_slot_is_active(int player);
extern void menu_dialog_open_message(int id);
extern void menu_dialog_open_with_cursor(int id, void *value);
extern void menu_spawn_diagonal_sprites(void);
extern int pad_confirm_pressed_alt(void);
extern int pad_cancel_pressed_alt(void);
extern signed char menu_adjust_value_silently(u8 *value, u8 limit, u8 mode);
extern char *strcpy(char *destination, const char *source);
extern void menu_dialog_open_horizontal_prompt(void *selection);
extern void lobby_room_list_init(void);
extern void name_entry_reset_editor(void);

/* 0x0c30ef64 is the menu record. This function's original pool holds that base
   and uses mov.w at +8. Bytes +1..+5 are used elsewhere; +6 and +7 are not. */
extern NetMenuTimers net_menu_timers;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;


/* manual: lobby menu reading the server's message text and taking a 4-way choice. */
void net_lobby_handle_message_selection(void);

/* manual: fade out after 36 frames, then send or apply the choice made on the menu above. */
void net_lobby_result_wait_and_advance(void);

/* manual: two-controller check, a timed prompt, then confirm (send choice) or cancel (back). */
void net_profile_lobby_update(void);

/* manual: two-entry selection menu (0x0c30985c) that needs both controllers for entry 1. */
extern signed char net_local_option_flag;
extern signed char net_entry_kind;
extern int net_lobby_socket;
extern signed char net_lobby_mode, net_lobby_phase;
extern char net_lobby_status_text[];

void net_lobby_choose_session(void)
{
    signed char command, type;
    u8 length;
    signed char packet[128];

    short *timer;

    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
    timer = &net_menu_timers.timer;
    switch (net_lobby_step) {
    case 0:
        ++net_lobby_step;
        net_lobby_substep = 0;
        menu_dialog_open_with_cursor(28, (void *)&net_lobby_substep);
        menu_spawn_diagonal_sprites();
        net_menu_timers.timer = 0;
        screen_fade_in_start(0xff000000, 0, 20);
        break;
    case 1: {
        if (++*timer >= 32)
            ++net_lobby_step;
        break;
    }
    case 2: {
        int (*controller_ready)(int) = menu_input_slot_is_active;
        if (menu_adjust_value_silently((u8 *)&net_lobby_substep, 1, 2)) {
            if (controller_ready(0) && controller_ready(1))
                audio_play_player_sound(0, 5);
            else
                net_lobby_substep = 0;
        } else if (!controller_ready(0) || !controller_ready(1)) {
            net_lobby_substep = 0;
        }
        /* Retain the choice and sound address weights in SHC without emitting code. */
        if (0U) {
            net_lobby_substep = (signed char)(unsigned int)audio_play_player_sound;
        }
        if (pad_confirm_pressed_alt()) {
            ++net_lobby_step;
            net_menu_timers.timer = 0;
            net_local_option_flag = net_lobby_substep;
            audio_play_player_sound(0, 3);
        } else if (pad_cancel_pressed_alt()) {
            net_lobby_step = 5;
            net_menu_timers.timer = 20;
            audio_play_player_sound(0, 4);
            screen_fade_out_start(0xff000000, 0, 20);
        }
        break;
    }
    case 3:
        if (++*timer == 16)
            screen_fade_out_start(0xff000000, 0, 20);
        if (net_menu_timers.timer >= 36)
            game_reset_flags_and_state();
        else
            break;
    case 4:
        packet[0] = 'p';
        packet[1] = 4;
        packet[2] = 5;
        packet[3] = net_entry_kind + 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_lobby_phase = 6;
        net_lobby_step = 0;
        break;
    case 5:
        if (--*timer > 0)
            break;
        net_lobby_mode = 13;
        net_lobby_phase = 0;
        net_lobby_step = 0;
        break;
    }
}

/* manual: wait for the server's '`' answer to request 5 or 6 and leave with its message. */
extern int net_lobby_socket;
extern signed char net_lobby_mode, net_lobby_phase, net_lobby_step, net_lobby_substep;
extern signed char net_menu_choice[1];
extern signed char net_menu_prev_choice;
#define LOBBY_STATUS_BUF net_lobby_status_text
extern const char net_status_enter_plaza[], net_status_exit_plaza[];

void net_lobby_handle_choice_reply(void)
{
    signed char command, type;
    u8 length[132];
    signed char status;
    register int opcode;

    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, length, &type);
    if ((opcode = command) == '`' && type == 5) {
        network_socket_read(net_lobby_socket, &status, 1);
        network_socket_read(net_lobby_socket, &status, 1);
        if (status) {
            net_lobby_mode = 1;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            net_lobby_substep = 0;
            strcpy(LOBBY_STATUS_BUF, net_status_enter_plaza);
        } else {
            net_lobby_mode = 13;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            net_lobby_substep = 0;
            net_menu_choice[0] = net_menu_prev_choice = 0;
        }
    } else if (opcode == '`' && type == 6) {
        network_socket_read(net_lobby_socket, &status, 1);
        network_socket_read(net_lobby_socket, &status, 1);
        if (status) {
            net_lobby_mode = 13;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            net_lobby_substep = 0;
            net_menu_choice[0] = net_menu_prev_choice = 0;
            strcpy(LOBBY_STATUS_BUF, net_status_exit_plaza);
        } else {
            net_lobby_mode = 1;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            net_lobby_substep = 0;
        }
    } else {
        network_profile_command_handle(&command, length, &type);
    }
}


/* manual: timed prompt screen 77: confirm sends the choice after 20 frames, cancel backs out. */
void net_lobby_confirm_prompt_tick(void);

/* manual: lobby menu with a 3-way choice that is limited while the counters below are high. */
void net_lobby_profile_menu_update(void);

/* manual: fade out after 36 frames, then act on the 3-way choice of the menu above. */
void net_lobby_profile_transition_tick(void);
