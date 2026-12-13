/* @unit 0c02ab74-0c02aca0 @fill 00 */

extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern signed char net_lobby_fade_step_0c30985d;
extern signed char text_entry_session_active;
extern short net_lobby_wait_frames;
extern short net_menu_countdown[1];
extern void (*const net_lobby_step_handlers[])(void);

extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *, void *, signed char *);
extern void network_profile_command_handle(signed char *, void *, signed char *);
extern int pad_confirm_pressed_alt(void);
extern int pad_cancel_pressed_alt(void);
extern void game_reset_flags_and_state(void);
extern void resource_scene_bank_dispatch(int);
extern void screen_fade_out_start(int, int, int);

void net_lobby_wait_timeout_fade_tick(void)
{
    if (net_lobby_wait_frames++ >= 600 ||
        (net_lobby_wait_frames >= 152 && (pad_confirm_pressed_alt() || pad_cancel_pressed_alt()))) {
        net_lobby_phase++;
        net_menu_countdown[0] = 20;
        screen_fade_out_start(0xff000000, 0, 20);
    }
}

void net_lobby_fade_end_mode_nine(void)
{
    if (--net_menu_countdown[0] != 0)
        return;
    game_reset_flags_and_state();
    text_entry_session_active = 0;
    resource_scene_bank_dispatch(32);
    net_lobby_mode = 9;
    net_lobby_phase = 1;
    net_lobby_step = 0;
    net_lobby_substep = 0;
    net_lobby_fade_step_0c30985d = 0;
}

void net_lobby_step_dispatch_tick(void)
{
    signed char cmd;
    unsigned char len;
    signed char data[132];

    net_lobby_step_handlers[net_lobby_phase]();
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, &len, data);
        network_profile_command_handle(&cmd, &len, data);
    }
}
