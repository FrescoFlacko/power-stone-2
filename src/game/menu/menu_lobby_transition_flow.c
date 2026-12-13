/* @unit 0c0298c8-0c029fac @fill 00 -extra=a=400 */
#include "ps2_types.h"
#include "ps2_net.h"

extern int net_session_active;
extern short net_lobby_wait_frames;
extern short profile_state_0c30540e;
extern signed char profile_flag_0c30efa5;
extern int net_lobby_socket;
extern short menu_choice_panel_result;
extern signed char net_lobby_state;
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern signed char menu_lobby_exit_step;
extern signed char net_lobby_result_code;
extern signed char net_lobby_saved_state;
extern signed char net_lobby_saved_mode;
extern signed char net_lobby_saved_phase;
extern signed char net_lobby_saved_step;
extern signed char net_lobby_disconnect_reason;
extern NetMenuTimers net_menu_timers;

extern int network_socket_write(int, void *, int);
extern int network_socket_close(int);
extern int network_menu_teardown_session_step(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(void *, void *, void *);
extern void network_profile_command_handle(void *, void *, void *);
extern void screen_fade_out_start(int, int, int);
extern void game_reset_flags_and_state(void);
extern void screen_fade_clear(void);
extern void menu_dialog_open_with_cursor(int, void *);
extern void menu_spawn_diagonal_sprites(void);
extern void audio_play_player_sound(int, int);
extern void menu_currency_summary_draw(void);
extern int pad_confirm_pressed(void);
extern int pad_cancel_pressed(void);
extern void menu_dialog_request_close(int);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
extern void adxt_ramp_current_to_preset_zero(int, int);
extern void screen_fade_in_start(int, int, int);
extern void net_lobby_emit_choice_event(int);
void menu_lobby_transition_tick(void);
void menu_lobby_exit_state_reset(void);
int menu_lobby_exit_handshake_tick(void);

void menu_lobby_transition_tick(void)
{
    int command, payload, reply, mode;

    signed char packet[128];
    net_session_active = 1;
    switch (net_lobby_substep) {
    case 0:
        net_lobby_substep++;
        net_lobby_step = 0;
        net_lobby_wait_frames = 1;
        screen_fade_clear();
        menu_dialog_open_with_cursor(33, (void *)&net_lobby_wait_frames);
        ((NetMenuTimers *)&net_menu_timers)->timer = 0;
    case 1:
        mode = *(signed char *)((char *)&net_lobby_saved_mode + 0);
        if (mode == 1 || mode == 13 || net_lobby_disconnect_reason)
            menu_currency_summary_draw();
        if (((NetMenuTimers *)&net_menu_timers)->timer++ < 32)
            break;
        net_lobby_substep++;
    case 2:
        mode = *(signed char *)((char *)&net_lobby_saved_mode + 0);
        if (mode == 1 || mode == 13 || net_lobby_disconnect_reason)
            menu_currency_summary_draw();
        if (net_control_socket_poll_ready()) {
            net_control_packet_dispatch(&command, &payload, &reply);
            network_profile_command_handle(&command, &payload, &reply);
        }
        if (pad_confirm_pressed()) {
            if (!net_lobby_wait_frames) {
                net_lobby_substep++;
                audio_play_player_sound(0, 3);
                return;
            }
        } else if (pad_cancel_pressed()) {
        } else
            goto adjust_value;
        net_lobby_state = net_lobby_saved_state;
        net_lobby_mode = (unsigned char)net_lobby_saved_mode;
        net_lobby_phase = net_lobby_saved_phase;
        net_lobby_step = net_lobby_saved_step;
        net_lobby_substep = 0;
        menu_choice_panel_result = 0;
        net_lobby_wait_frames = -1;
        menu_dialog_request_close(33);
        audio_play_player_sound(0, 4);
        break;
    adjust_value:
        menu_adjust_value_with_sound((u8 *)&net_lobby_wait_frames, 1, 2);
        break;
    case 3:
        net_lobby_substep++;
        ((NetMenuTimers *)&net_menu_timers)->timer = 0;
    case 4:
        mode = *(signed char *)((char *)&net_lobby_saved_mode + 0);
        if (mode == 1 || mode == 13 || (net_lobby_disconnect_reason && (mode == 1 || mode == 13)))
            menu_currency_summary_draw();
        if (net_lobby_disconnect_reason)
            screen_fade_out_start(0xff000000, 0, 1);
        else {
            if (++((NetMenuTimers *)&net_menu_timers)->timer == 16)
                screen_fade_out_start(-1, 0, 20);
            if (((NetMenuTimers *)&net_menu_timers)->timer < 36)
                return;
        }
        net_lobby_substep++;
        game_reset_flags_and_state();
        break;
    case 5:
        net_lobby_substep++;
        adxt_ramp_current_to_preset_zero(30, 0);
        profile_flag_0c30efa5 = 0;
        if (net_lobby_disconnect_reason) {
            profile_state_0c30540e = 600;
            screen_fade_in_start(0xff000000, 0, 20);
            menu_spawn_diagonal_sprites();
            net_lobby_emit_choice_event(net_lobby_disconnect_reason);
        } else
            profile_state_0c30540e = 10;
    case 6:
        net_lobby_substep++;
        packet[0] = 127;
        packet[1] = 3;
        packet[2] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        break;
    case 7:
        net_lobby_substep++;
        net_lobby_wait_frames = 60;
        network_socket_close(net_lobby_socket);
        break;
    case 8:
        if (--net_lobby_wait_frames < 0)
            net_lobby_substep++;
        break;
    case 9:
        if (network_menu_teardown_session_step())
            net_lobby_substep++;
        break;
    case 10:
        if (!net_lobby_disconnect_reason) {
            if (--net_lobby_wait_frames < 1) {
                net_lobby_state = 15;
                net_lobby_mode = 0;
                net_lobby_phase = 0;
                net_lobby_step = 0;
                net_lobby_substep = 0;
                net_lobby_result_code = -11;
            }
        } else if (pad_confirm_pressed()) {
            net_lobby_substep++;
            ((NetMenuTimers *)&net_menu_timers)->timer = 0;
            screen_fade_out_start(-1, 0, 20);
        }
        break;
    case 11:
        if (++((NetMenuTimers *)&net_menu_timers)->timer < 20)
            break;
        net_lobby_state = 15;
        net_lobby_mode = 0;
        net_lobby_phase = 0;
        net_lobby_step = 0;
        net_lobby_substep = 0;
        net_lobby_result_code = -9;
        net_lobby_disconnect_reason = 0;
        break;
    }
}

void menu_lobby_exit_state_reset(void)
{
    menu_lobby_exit_step = 0x0;
    net_lobby_step = 0x0;
}

int menu_lobby_exit_handshake_tick(void)
{
    signed char command[128];
    int result = 0;
    net_session_active = 1;
    switch (menu_lobby_exit_step) {
    case 0:
        menu_lobby_exit_step++;
        command[0] = 127;
        command[1] = 3;
        command[2] = 1;
        network_socket_write(net_lobby_socket, command, command[1]);
        break;
    case 1:
        menu_lobby_exit_step++;
        net_lobby_wait_frames = 60;
        network_socket_close(net_lobby_socket);
        break;
    case 2:
        if (--net_lobby_wait_frames < 0)
            menu_lobby_exit_step++;
        break;
    case 3:
        if (network_menu_teardown_session_step())
            result = 1;
        break;
    }
    return result;
}

extern char lobby_record_number_format[];
/* Menu state machines and status display. */
#define B(a) (*(u8 *)(a))
#define S(a) (*(signed char *)(a))
#define H(a) (*(short *)(a))
#define W(a) (*(int *)(a))
#define F(a) (*(float *)(a))
#define CHANNEL net_lobby_socket
extern int network_socket_write(int, void *, int);
extern int network_socket_close(int);
extern int network_socket_read(int, void *, int);
extern int network_menu_teardown_session_step(void);
/* Keep the two preloaded registers used by the existing generated callee ABI. */
extern void modem_serial_close_session(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(void *, void *, void *);
extern void network_profile_command_handle(void *, void *, void *);
extern void menu_sprite_idle_color_pulse(void *);
extern short menu_buttons_pressed(int);
extern signed char menu_tick_sprite_scale_pulse(void *);
extern void net_lobby_notice_screen_tick(void);
extern void screen_fade_out_start(int, int, int);
extern void game_reset_flags_and_state(void);

/* manual: preserve the six shutdown phases and signed short countdown. */
extern signed char menu_shutdown_phase;
extern signed char net_service_threads_active;

int menu_shutdown_phase_tick(void)
{
    signed char packet[128];
    switch (menu_shutdown_phase) {
    case 0:
        menu_shutdown_phase++;
        if (net_service_threads_active) {
            packet[0] = 127;
            packet[1] = 3;
            packet[2] = 1;
            network_socket_write(CHANNEL, packet, packet[1]);
        }
        break;
    case 1:
        menu_shutdown_phase++;
        net_lobby_wait_frames = 60;
        if (net_service_threads_active)
            network_socket_close(CHANNEL);
        break;
    case 2:
        if (--net_lobby_wait_frames < 0) {
            menu_shutdown_phase++;
            net_lobby_step = 0;
        }
        break;
    case 3:
        if (net_service_threads_active) {
            if (network_menu_teardown_session_step())
                menu_shutdown_phase++;
        } else {
            menu_shutdown_phase++;
        }
        break;
    case 4:
        menu_shutdown_phase++;
        modem_serial_close_session();
        break;
    case 5:
        return 1;
    }
    return 0;
}

extern signed char net_menu_prev_choice;
#define net_menu_prev_choice ((unsigned char *)&net_menu_prev_choice) /* this unit's view */
extern signed char net_menu_choice[];
#define net_menu_choice ((unsigned char *)net_menu_choice) /* this unit's view */

void menu_profile_request_tick(void)
{
    signed char command, payload, reply;
    int result;
    signed char packet[384];
    if (!net_lobby_step) {
        if (net_control_socket_poll_ready()) {
            net_control_packet_dispatch(&command, &payload, &reply);
            network_profile_command_handle(&command, &payload, &reply);
        }
        net_lobby_step++;
        packet[0] = 112;
        packet[1] = 3;
        packet[2] = 7;
        network_socket_write(CHANNEL, packet, packet[1]);
    } else if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &payload, &reply);
        if (command == 96 && reply == 7) {
            unsigned char *a, *b;
            network_socket_read(CHANNEL, &result, 1);
            net_lobby_mode = 13;
            net_lobby_step = 0;
            net_lobby_phase = 0;
            a = net_menu_prev_choice;
            b = net_menu_choice;
            a[1] = 0;
            a[0] = 0;
            b[1] = 0;
            b[0] = 0;
            menu_choice_panel_result = 0;
        } else
            network_profile_command_handle(&command, &payload, &reply);
    }
}
extern void (*menu_secondary_mode_handlers[])(void);
void menu_secondary_mode_dispatch(void)
{
    menu_secondary_mode_handlers[net_lobby_saved_mode]();
}
void menu_lobby_transition_dispatch(void)
{
    if (!net_lobby_phase)
        menu_lobby_transition_tick();
    else
        menu_secondary_mode_dispatch();
}
