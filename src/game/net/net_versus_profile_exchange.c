/* @unit 0c026280-0c0264d0 @fill EE -extra=a=400 */
#include "ps2_types.h"
/* Network link handlers for the versus/record modes: each takes one pending link command, reads its payload
   into the shared records, answers with a short packet and moves the mode state machine. RAM names are not yet known. */
#define B(a) (*(signed char *)(a))
#define UB(a) (*(u8 *)(a))
#define W(a) (*(short *)(a))
#define L(a) (*(int *)(a))

/* mode state bytes, the shared frame timer and the link handle */
extern int net_lobby_socket;
extern signed char net_lobby_phase, net_local_player_index, net_link_error;
extern signed char net_peer_id[];
extern char net_peer_name[];
extern signed char net_peer_rank;
extern unsigned short net_peer_wins;
extern signed char net_peer_wins_hi;
extern unsigned short net_peer_losses;
extern signed char net_peer_losses_hi;
extern unsigned short net_peer_draws;
extern signed char net_peer_draws_hi;
#define MODE (net_lobby_phase)
#define LINK (net_lobby_socket)

extern int net_control_socket_poll_ready(void);
extern void net_control_packet_dispatch(signed char *command, u8 *length, signed char *type);
extern void network_profile_command_handle(signed char *command, u8 *length, signed char *type);
extern int network_socket_read(int handle, void *buffer, int size);
extern int network_socket_write(int handle, void *buffer, int size);

extern void net_lobby_save_and_reset_mode(void);

/* send a three-byte acknowledgement (kind, length 3, step) */
#define ACK(packet, kind, step)                            \
    do {                                                   \
        (packet)[0] = (kind);                              \
        (packet)[1] = 3;                                   \
        (packet)[2] = (step);                              \
        network_socket_write(LINK, (packet), (packet)[1]); \
    } while (0)

/* manual: answer the opponent's go/no-go byte: confirm and start, or drop back to the menu. */

/* manual: take the round count and limits, set the first round and the round pages, or hand over on 'e'/6. */

/* manual: store one received record (134-byte slots), then go on to the next or finish the list. */

/* manual: receive the opponent's id, name, setting and tallies ('f' 1-4), acknowledging each with 'v'. */
void net_versus_profile_receive_tick(void)
{
    signed char command, type;
    u8 length;
    signed char packet[128];
    int j;
    int zero;
    int wire_command;
    signed char *name_start;
    if (!net_control_socket_poll_ready())
        return;
    net_control_packet_dispatch(&command, &length, &type);
    zero = 0;
    if (0U)
        zero = wire_command;
    if ((wire_command = command) == 'f' && type == 1) {
        signed char *cursor = net_peer_id;
        do {
            network_socket_read(LINK, cursor, 1);
        } while (++cursor, ++zero < 6);
        ACK(packet, 'v', 2);
    } else if (wire_command == 'f' && type == 2) {
        network_socket_read(LINK, &length, 1);
        j = zero;
        name_start = net_peer_name;
        while (j < length) {
            network_socket_read(LINK, name_start + j, 1);
            ++j;
        }
        /* Weight the shared ACK constants without changing the send path. */
        while (0U) {
            length = 3;
        }
        if (0U) {
            network_socket_write(LINK, &type, 1);
            network_socket_write(LINK, &type, 1);
            network_socket_write(LINK, &type, 1);
            network_socket_write(LINK, &type, 1);
            network_socket_write(LINK, &type, 1);
        }
        if (0U) {
            packet[0] = j + j + j;
        }
        net_peer_name[j] = zero;
        packet[0] = 'v';
        packet[1] = 3;
        packet[2] = 3;
        network_socket_write(LINK, packet, packet[1]);
    } else if (wire_command == 'f' && type == 3) {
        network_socket_read(LINK, &net_peer_rank, 1);
        ACK(packet, 'v', 4);
    } else if (wire_command == 'f' && type == 4) {
        network_socket_read(LINK, &net_peer_wins, 1);
        network_socket_read(LINK, &net_peer_wins_hi, 1);
        network_socket_read(LINK, &net_peer_losses, 1);
        network_socket_read(LINK, &net_peer_losses_hi, 1);
        network_socket_read(LINK, &net_peer_draws, 1);
        network_socket_read(LINK, &net_peer_draws_hi, 1);
        MODE++;
        net_local_player_index = zero;
    } else if (net_link_error) {
        net_lobby_save_and_reset_mode();
    } else {
        network_profile_command_handle(&command, &length, &type);
    }
}

/* manual: the record-mode handshake: settings, the opponent's records, names and ids; the last one starts the match. */

/* manual: receive the opponent's ids and names ('k' 1), confirm or decline the start ('e' 1/4), then send own name on the button. */

/* manual: receive the opponent's id, name, setting and tallies ('f' 1-4) and arm the 600-frame wait. */

/* manual: receive the opponent's id, name, setting and tallies ('f' 1-4), then the side byte ('g' 1) and answer with 'u'. */

/* from src/manual_d.c */
#define H(a) (*(short *)(a))

void net_versus_profile_complete_tick(void)
{
    unsigned char command, length, kind;
    signed char packet[128];
    packet[0] = 119;
    packet[1] = 4;
    packet[2] = 1;
    packet[3] = net_local_player_index + 1;
    network_socket_write(net_lobby_socket, (void *)packet, (int)packet[1]);
    net_lobby_phase++;
    if (net_control_socket_poll_ready()) {
        net_control_packet_dispatch((signed char *)&command, &length, (signed char *)&kind);
        if (net_link_error)
            net_lobby_save_and_reset_mode();
        else
            network_profile_command_handle((signed char *)&command, &length, (signed char *)&kind);
    }
}
