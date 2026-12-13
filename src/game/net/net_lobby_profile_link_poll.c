/* @unit 0c026b8c-0c026df0 @fill 00 -extra=a=400 */
#include "ps2_types.h"

#define B(a) (*(signed char *)(a))
#define W(a) (*(short *)(a))
#define L(a) (*(int *)(a))
extern signed char net_lobby_mode, net_lobby_phase, net_lobby_step, net_link_error;
extern short net_menu_countdown[1];
#define net_menu_countdown (*(short *)&net_menu_countdown) /* this unit's view */
extern int net_lobby_socket;
extern signed char net_chat_sender_id[], net_chat_sender_name[], net_chat_message[];
extern char net_profile_name[], net_chat_entry_text[];
extern char modem_vs_net_info_pads[];
#define MODE net_lobby_phase
#define STEP net_lobby_step
#define TIMER net_menu_countdown
#define LINK net_lobby_socket
extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern int network_socket_read(int handle, void *buffer, int size);
extern int network_socket_write(int handle, void *buffer, int size);
extern void *memcpy(void *destination, const void *source, unsigned int size);
extern unsigned int strlen(const char *s);
extern void net_lobby_save_and_reset_mode(void);
extern void screen_fade_out_start(int color, int value, int frames);
extern void net_lobby_room_header_draw(void);
extern void menu_message_log_draw(void);
extern short menu_buttons_pressed(int mask);
#define ACK(packet, kind, step)                            \
    do {                                                   \
        (packet)[0] = (kind);                              \
        (packet)[1] = 3;                                   \
        (packet)[2] = (step);                              \
        network_socket_write(LINK, (packet), (packet)[1]); \
    } while (0)

void net_lobby_profile_link_poll(void)
{
    signed char command, type, flag;
    u8 length;
    signed char packet[384];
    signed char port;
    int i, n;
    net_lobby_room_header_draw();
    menu_message_log_draw();
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch(&command, &length, &type);
        if (command == 'k' && type == 1) {
            {
                signed char *buffer_1 = net_chat_sender_id;
                for (i = 0; i < 6; i++)
                    network_socket_read(LINK, (void *)(buffer_1 + i), 1);
            }
            net_chat_sender_id[i] = 0;
            network_socket_read(LINK, &length, 1);
            {
                signed char *buffer_2 = net_chat_sender_name;
                for (i = 0; i < length; i++)
                    network_socket_read(LINK, (void *)(buffer_2 + i), 1);
            }
            B(net_chat_sender_name + i) = 0;
            network_socket_read(LINK, &length, 1);
            {
                signed char *buffer_3 = net_chat_message;
                for (i = 0; i < length; i++) {
                    network_socket_read(LINK, (void *)(buffer_3 + i), 1);
                    continue;
                }
            }
            net_chat_message[i] = 0;
        } else {
            int handle = LINK;
            if (command == 'e' && type == 1) {
                network_socket_read(handle, &flag, 1);
                if (flag == 1) {
                    ACK(packet, 'v', 1);
                    MODE = 9;
                    TIMER = 0;
                    screen_fade_out_start(0xff000000, 0, 20);
                }
            } else if (command == 'e' && type == 4) {
                network_socket_read(handle, &flag, 1);
                if (flag) {
                    net_lobby_mode = 2;
                    MODE = 6;
                    STEP = 0;
                } else {
                    MODE--;
                }
            } else if (net_link_error) {
                net_lobby_save_and_reset_mode();
                return;
            } else {
                network_profile_command_handle(&command, &length, &type);
            }
        }
    }
    if (!menu_buttons_pressed(128))
        return;
    /* the original indexes the pad table with an uninitialised char; SHC reads it from r15 (exts.b r15) */
    if (!(*(unsigned short *)(modem_vs_net_info_pads + port * 40) & 0x80))
        return;
    packet[0] = '{';
    packet[2] = 1;
    packet[3] = strlen(net_profile_name);
    memcpy(packet + 4, net_profile_name, packet[3]);
    n = packet[3] + 4;
    packet[n] = strlen(net_chat_entry_text);
    memcpy(packet + n + 1, net_chat_entry_text, packet[n]);
    packet[1] = n + packet[n] + 1;
    network_socket_write(LINK, packet, packet[1]);
}
