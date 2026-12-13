/* @unit 0c024688-0c0247a0 @fill 00 -extra=a=400 */
extern int menu_currency_summary_draw(void);
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *, void *, signed char *);
extern void network_profile_command_handle(signed char *, void *, signed char *);
extern int network_socket_write(int, void *, int);
extern void game_reset_flags_and_state(void);
extern short net_menu_countdown[1];
extern signed char net_menu_choice[1];
extern signed char net_menu_secondary_choice[1];
extern signed char net_menu_prev_choice;
#define net_menu_prev_choice ((signed char *)&net_menu_prev_choice) /* this unit's view */
extern signed char net_lobby_mode;
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern int net_lobby_socket;

void net_lobby_timeout_disconnect_tick(void)
{
    signed char packet[128];
    signed char type;
    unsigned char len;
    signed char cmd;

    menu_currency_summary_draw();
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, &len, &type);
        network_profile_command_handle(&cmd, &len, &type);
    }
    if (++net_menu_countdown[0] >= 20) {
        packet[0] = 112;
        packet[1] = 4;
        packet[2] = 6;
        packet[3] = net_menu_choice[0] + 1;
        network_socket_write(net_lobby_socket, packet, packet[1]);
        net_lobby_mode = 13;
        net_lobby_phase = 6;
        net_lobby_step = 0;
        {
            signed char *p = net_menu_prev_choice;
            net_menu_secondary_choice[0] = p[0] = p[1] = 0;
        }
        game_reset_flags_and_state();
    }
}

void net_lobby_advance_wait_state_tick(void)
{
    signed char type;
    unsigned char len;
    signed char cmd;

    menu_currency_summary_draw();
    net_lobby_phase++;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&cmd, &len, &type);
        network_profile_command_handle(&cmd, &len, &type);
    }
}
