/* @unit 0c028370-0c028494 @fill 00 -extra=a=400 */
extern signed char net_lobby_phase;
extern signed char net_lobby_step;
extern int net_lobby_socket;
extern signed char net_link_error;
extern short net_menu_countdown[1];

extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *, unsigned char *, signed char *);
extern void network_profile_command_handle(signed char *, unsigned char *, signed char *);
extern int network_socket_read(int, void *, int);
extern int network_socket_write(int, const void *, int);
extern void screen_fade_out_start(unsigned int, int, int);
extern void net_lobby_save_and_reset_mode(void);

void net_handle_event_ack_packet(void)
{
    signed char command, type, status;
    unsigned char length;
    signed char packet[128];
    int handle;
    int code;

    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    if ((code = command, handle = net_lobby_socket, code == 'e') && type == 2) {
        network_socket_read(handle, &status, 1);
        if (status == 1) {
            packet[0] = 'v';
            packet[1] = 3;
            packet[2] = 1;
            network_socket_write(net_lobby_socket, packet, packet[1]);
            net_lobby_phase = 2;
            net_lobby_step = 0;
            net_menu_countdown[0] = 0;
            screen_fade_out_start(0xff000000, 0, 20);
        }
    } else if (code == 'e' && type == 4) {
        network_socket_read(handle, &status, 1);
        if (status == 1) {
            net_lobby_phase = 7;
            net_menu_countdown[0] = 0;
        } else {
            --net_lobby_phase;
        }
    } else if (net_link_error) {
        net_lobby_save_and_reset_mode();
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}
