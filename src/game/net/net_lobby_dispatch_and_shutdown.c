/* @unit 0c02a6b8-0c02ab74 @fill 00 -extra=a=400 */
typedef struct {
    int unknown[2];
    short timer;
} NetModeTimer;
extern NetModeTimer net_menu_timers;
extern short menu_choice_panel_result;
extern char net_lobby_message_text[];
#define net_lobby_message_text ((unsigned char *)net_lobby_message_text) /* this unit's view */
typedef void (*Handler)(void);
extern signed char net_lobby_phase, net_lobby_step, net_lobby_state, net_lobby_mode;
extern signed char net_lobby_substep, net_lobby_result_code;
extern int net_match_phase;
extern int net_session_active;
extern short net_lobby_wait_frames;
extern short net_menu_countdown[1];
extern int net_lobby_socket;
extern signed char net_lobby_saved_state, net_lobby_saved_mode, net_lobby_saved_phase,
    net_lobby_saved_step;
extern signed char net_link_error;
extern Handler net_mode_0_handlers[], net_mode_1_handlers[], net_mode_2_handlers[],
    net_mode_3_handlers[];
extern Handler net_mode_4_handlers[], net_mode_5_handlers[], net_mode_6_handlers[],
    net_mode_7_handlers[];
extern Handler net_mode_8_handlers[], net_mode_9_handlers[];
void net_lobby_notice_screen_tick(void);
int network_socket_write(int, char *, int);
int network_socket_close(int);
int network_menu_teardown_session_step(void);
void screen_fade_out_start(int, int, int);
void screen_fade_in_start(int, int, int);
void game_reset_flags_and_state(void);
void menu_spawn_diagonal_sprites(void);
void menu_dialog_open_message(int);

extern Handler net_lobby_phase_handlers[];
int net_control_socket_poll_ready(void);
void net_control_packet_dispatch(signed char *, unsigned char *, signed char *);
void network_profile_command_handle(signed char *, unsigned char *, signed char *);
void network_profile_payload_read(void);
int network_socket_read(int, unsigned char *, int);
void opponent_message_scene_start(void);
int menu_apply_pending_mode(void);
short menu_buttons_pressed(int);
void audio_play_player_sound(int, int);
void net_match_phase_dispatch(void);

typedef struct {
    short h;
} HW;
void net_lobby_message_wait_tick(void)
{
    unsigned char length;
    signed char type;
    signed char command;
    int i;
    unsigned char *name;
    if (!net_lobby_step) {
        if (net_match_phase) {
            net_match_phase_dispatch();
            return;
        }
        if (net_control_socket_poll_ready()) {
            net_control_packet_dispatch(&command, &length, &type);
            if (command == 98 && type == 5) {
                network_socket_read(net_lobby_socket, &length, 1);
                i = 0;
                name = net_lobby_message_text;
                for (; i < length; i++)
                    network_socket_read(net_lobby_socket, name + i, 1);
                net_lobby_message_text[i] = 0;
                if (0U)
                    net_lobby_phase = 0;
            } else if (command == 101 && type == 6) {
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
        if (menu_buttons_pressed(0x101) && !menu_choice_panel_result) {
            net_lobby_step++;
            net_menu_timers.timer = 16;
            audio_play_player_sound(0, 3);
            return;
        } else if (!menu_buttons_pressed(64) && menu_choice_panel_result != 2)
            return;
        net_lobby_phase++;
        if (menu_choice_panel_result != 2)
            audio_play_player_sound(0, 4);
        menu_choice_panel_result = 0;
    } else {
        if (--net_menu_timers.timer != 0)
            return;
        net_lobby_phase++;
    }
    net_menu_timers.timer = 20;
    screen_fade_out_start(0xff000000, 0, 20);
}

void net_lobby_timeout_wait_tick(void)
{
    signed char command;
    unsigned char length;
    signed char type;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        network_profile_command_handle(&command, &length, &type);
    }
    if (--net_menu_timers.timer) {
    } else {
        net_lobby_mode = 13;
        net_lobby_phase = 0;
        net_lobby_step = 0;
    }
}

void net_lobby_phase_table_dispatch(void)
{
    net_lobby_phase_handlers[net_lobby_phase]();
}

void net_lobby_connect_phase_dispatch(void)
{
    net_mode_0_handlers[net_lobby_phase]();
}
void net_lobby_mode_one_dispatch(void)
{
    net_mode_1_handlers[net_lobby_phase]();
}
void net_profile_initial_exchange_dispatch(void)
{
    net_mode_2_handlers[net_lobby_phase]();
}
void net_profile_join_exchange_dispatch(void)
{
    net_mode_3_handlers[net_lobby_phase]();
}
void net_lobby_join_ack_dispatch(void)
{
    net_mode_4_handlers[net_lobby_phase]();
}
void net_lobby_ready_phase_dispatch(void)
{
    net_mode_5_handlers[net_lobby_phase]();
}
void net_mode_six_profile_dispatch(void)
{
    net_mode_6_handlers[net_lobby_phase]();
}
void net_lobby_session_choice_dispatch(void)
{
    net_mode_7_handlers[net_lobby_phase]();
}
void net_lobby_mode_eight_dispatch(void)
{
    net_mode_8_handlers[net_lobby_phase]();
}
void net_match_phase_dispatch(void)
{
    net_mode_9_handlers[net_match_phase]();
}

void net_shutdown_handshake_tick(void)
{
    char packet[128];
    net_session_active = 1;
    switch (net_lobby_phase) {
    case 0:
        net_lobby_notice_screen_tick();
        break;
    case 1:
        net_lobby_phase++;
        packet[0] = 127;
        packet[1] = 3;
        packet[2] = 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        break;
    case 2:
        net_lobby_phase++;
        net_lobby_wait_frames = 60;
        network_socket_close(net_lobby_socket);
        break;
    case 3:
        if (--net_lobby_wait_frames < 0) {
            net_lobby_phase++;
            net_lobby_step = 0;
            net_lobby_wait_frames = 0;
        }
        break;
    case 4:
        if (network_menu_teardown_session_step()) {
            net_lobby_phase++;
            *(unsigned short *)&net_menu_countdown = 0;
            screen_fade_out_start(-1, 0, 20);
        }
        break;
    case 5:
        if (((short)++*(unsigned short *)&net_menu_countdown >= 20) ? 1 : 0) {
            game_reset_flags_and_state();
            net_lobby_state = 15;
            net_lobby_mode = 0;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            net_lobby_substep = 0;
            net_lobby_result_code = -9;
        }
        break;
    }
}

void net_lobby_save_and_reset_mode(void)
{
    net_lobby_saved_state = net_lobby_state;
    net_lobby_saved_mode = net_lobby_mode;
    net_lobby_saved_phase = net_lobby_phase;
    net_lobby_saved_step = net_lobby_step;
    net_lobby_mode = 14;
    net_lobby_phase = 0;
    net_lobby_step = 0;
    net_match_phase = 0;
    net_link_error = 0;
}

void net_exit_start_short_fade(void)
{
    net_lobby_phase++;
    screen_fade_out_start(0xff000000, 0, 1);
}

void net_exit_reset_and_fade(void)
{
    net_lobby_phase++;
    net_lobby_wait_frames = 0;
    game_reset_flags_and_state();
    menu_spawn_diagonal_sprites();
    menu_dialog_open_message(74);
    ((HW *)&net_menu_countdown)->h = 20;
    screen_fade_in_start(0xff000000, 0, 20);
}
