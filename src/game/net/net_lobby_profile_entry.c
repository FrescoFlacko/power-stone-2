/* @unit 0c0235ac-0c02396c @fill 00 -extra=a=400 */
extern signed char net_lobby_step;
extern signed char net_lobby_substep;
extern signed char net_lobby_phase;
extern signed char net_lobby_mode;
extern signed char data_0c309e08;
extern signed char net_menu_choice[];
extern signed char net_menu_prev_choice[];
extern signed char profile_flag_0c30efa5;
extern signed char net_profile_title[];
extern char save_profile_entries[];
extern short net_menu_countdown[1];
extern short net_menu_timers[];
extern int net_lobby_idle_timeout;
extern signed char net_boot_entry_mode;
extern signed char net_profile_connect_saved_step;
extern signed char net_profile_connect_saved_substep;
extern signed char net_lobby_disconnect_reason;
extern int net_lobby_idle_timeout;

extern void net_boot_request_exit(void);
extern void play_time_overlay_spawn(void);
extern void menu_dialog_open_message(int);
extern void menu_dialog_request_close(int);
extern void save_profile_pack_buffer(void);
extern void vmu_save_flow_reset_state(void);
extern int vmu_save_flow_overwrite_update(void);
extern int vmu_save_flow_verify_update(void);
extern void menu_lobby_exit_state_reset(void);
extern int menu_lobby_exit_handshake_tick(void);
extern void screen_fade_in_start(int, int, int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void game_reset_flags_and_state(void);
extern short menu_buttons_pressed(int);
extern void menu_currency_primary_sprites_init(void);
extern void menu_spawn_diagonal_sprites(void);
extern void net_control_packet_dispatch(signed char *, unsigned char *, signed char *);
extern int net_control_socket_poll_ready(void);
extern void network_profile_command_handle(signed char *, unsigned char *, signed char *);

void net_lobby_profile_connect_tick(void)
{
    int command;
    long length;
    int type;
    int result;
    int j;
    char *p;
    char *slot;
    switch (net_lobby_step) {
    case 0:
        net_lobby_step++;
        game_reset_flags_and_state();
        menu_spawn_diagonal_sprites();
        screen_fade_in_start(0xff000000, 0, 20);
        net_menu_countdown[0] = 20;
        menu_dialog_open_message(34);
        vmu_save_flow_reset_state();
        result = net_boot_entry_mode;
        if ((!result) || (((result == 1) || (result == 2)) && (!data_0c309e08))) {
            for (j = 0; j < 14; ++j)
                net_profile_title[j] = 0;
        }
        if (!net_boot_entry_mode) {
            char *first = (char *)save_profile_entries;
            char *end, *second;
            slot = first;
            second = first;
            end = first + 1300;
            while (slot < end) {
                j = 0;
                p = slot;
                for (p += 8; j < 18;) {
                    *p = 0;
                    j++;
                    p++;
                    if (0U)
                        *p = j;
                }
                if (0U)
                    p[0] = p[-1];
                for (j = 0, p = second; j < 8;) {
                    *p = 0;
                    j++;
                    p++;
                    if (0U)
                        *p = j;
                }
                if (0U)
                    p[0] = p[-1];
                if (0U) {
                    slot[0] = slot[1];
                    slot[2] = second[2];
                    second[3] = second[4];
                }
                second += 26, slot += 26;
            }
            if (0U)
                *second = *end;
            if (0U) {
                type = 18;
                length = 18;
                command = 18;
            }
            if (0U)
                command = 8;
        }
        save_profile_pack_buffer();
        break;
    case 1:
        if (net_menu_timers[4] > 0)
            net_menu_timers[4]--;
        else
            net_lobby_step++;
        break;
    case 2:
        switch (net_boot_entry_mode) {
        case 0:
            result = vmu_save_flow_overwrite_update();
            break;
        case 1:
            result = vmu_save_flow_verify_update();
            break;
        case 2:
            result = vmu_save_flow_verify_update();
            break;
        case 3:
            result = vmu_save_flow_verify_update();
            break;
        default:
            result = -3;
            break;
        }
        if (!result)
            break;
        if (result == 1) {
            goto fade;
        fade:
            adxt_ramp_preset_zero_to_one(30, 0);
            profile_flag_0c30efa5 = 1;
            net_lobby_mode = 13;
            net_lobby_phase = 0;
            net_lobby_step = 0;
            ((void)&net_menu_choice[0], net_menu_prev_choice[1] = 0, net_menu_prev_choice[0] = 0),
                (net_menu_choice[1] = 0, net_menu_choice[0] = 0);
            net_lobby_disconnect_reason = 0;
            net_lobby_idle_timeout = 0xd2f0;
            break;
        }
        net_lobby_step = net_profile_connect_saved_step;
        net_lobby_substep = net_profile_connect_saved_substep;
        menu_lobby_exit_state_reset();
        goto resume;
    case 3:
        net_lobby_step = net_profile_connect_saved_step;
        net_lobby_substep = net_profile_connect_saved_substep;
        if (menu_lobby_exit_handshake_tick()) {
            net_boot_request_exit();
            break;
        }
    resume:
        net_profile_connect_saved_step = net_lobby_step;
        net_profile_connect_saved_substep = net_lobby_substep;
        net_lobby_step = 3;
        break;
    }
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch((signed char *)(&command), (unsigned char *)(&length),
                                    (signed char *)(&type));
        network_profile_command_handle((signed char *)(&command), (unsigned char *)(&length),
                                       (signed char *)(&type));
    }
}

void net_lobby_profile_intro_tick(void)
{
    switch (net_lobby_step) {
    case 0:
        net_lobby_step++;
        menu_dialog_request_close(24);
        net_menu_timers[4] = 12;
        break;
    case 1:
        if ((--net_menu_timers[4]) > 0)
            break;
        net_lobby_step++;
        menu_dialog_open_message(23);
        net_menu_timers[4] = 152;
        break;
    case 2:
        if (!(((--net_menu_timers[4]) < 60) && (menu_buttons_pressed(256) != 0)))
            if (net_menu_countdown[0] >= 0) {
                break;
            } else {
            }
        net_lobby_phase = 3;
        net_lobby_step = 0;
        break;
    }
}

void net_lobby_profile_activate(void)
{
    long command;
    int length;
    int type;
    if (net_control_socket_poll_ready() != 0) {
        net_control_packet_dispatch((signed char *)(&command), (unsigned char *)(&length),
                                    (signed char *)(&type));
        network_profile_command_handle((signed char *)(&command), (unsigned char *)(&length),
                                       (signed char *)(&type));
    }
    net_lobby_phase++;
    net_boot_entry_mode = 3;
    game_reset_flags_and_state();
    screen_fade_in_start(0xff000000, 0, 20);
    net_menu_countdown[0] = 22;
    menu_currency_primary_sprites_init();
    play_time_overlay_spawn();
    if (net_control_socket_poll_ready() != 0) {
        net_control_packet_dispatch((signed char *)(&command), (unsigned char *)(&length),
                                    (signed char *)(&type));
        network_profile_command_handle((signed char *)(&command), (unsigned char *)(&length),
                                       (signed char *)(&type));
    }
}
