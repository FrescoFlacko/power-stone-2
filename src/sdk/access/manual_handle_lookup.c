/* @unit 0c1a0cb4-0c1a0e90 @fill 00 */
/* Network handle setup: two sockets opened on a configured address, with their callbacks. */
typedef struct {
    char pad[4];
    unsigned char addr0, addr1, addr2;
} NetConfig;

#define NET_CONFIG ((NetConfig *)0x0c8b8520)
#define NET_HANDLE (*(int *)0x0c8b8530)
#define NET_MODE (*(int *)0x0c8b8534)
#define NET_SOCKET_A (*(int *)0x0c8b8538)
#define NET_SOCKET_B (*(int *)0x0c8b853c)

extern int channel_rx_free;
extern char packet_driver_type_arp[];
extern char packet_driver_type_ip[];
short packet_driver_query_info(int, NetConfig *);
int packet_driver_send_frame(int, unsigned int);
int packet_driver_register_slot(int, int, int, char *, int, int (*)(int, int, int));
short packet_driver_release_slot(int);
int packet_driver_get_mac_address(int, int, int *);
int request_ring_has_space(int);
int request_ring_producer_slot(int);
int net_packet_enqueue_outbound(int, int);
int net_socket_a_event(int, int, int);
int net_socket_b_event(int, int, int);
int manual_handle_entry_offset(int a4, int a5);
int manual_handle_release_call(int a4, int a5);

int net_handle_apply_config(int handle)
{
    NET_HANDLE = handle;
    packet_driver_query_info(handle, NET_CONFIG);
    return 0;
}

int net_socket_send_checked(int socket, int length)
{
    int result;

    if (channel_rx_free < length + 16) return -1;
    result = packet_driver_send_frame(socket, length);
    if (result < 0) return -1;
    return 0;
}

int net_open_socket_pair(void)
{
    NetConfig *config = NET_CONFIG;
    int result;

    NET_SOCKET_A = result = packet_driver_register_slot(config->addr0, config->addr1, config->addr2, packet_driver_type_arp, 2, net_socket_a_event);
    if (result < 0) return -1;
    NET_SOCKET_B = result = packet_driver_register_slot(config->addr0, config->addr1, config->addr2, packet_driver_type_ip, 2, net_socket_b_event);
    if (result < 0) {
        packet_driver_release_slot(NET_SOCKET_A);
        return -1;
    }
    return 0;
}

int net_close_socket_pair(void)
{
    packet_driver_release_slot(NET_SOCKET_B);
    packet_driver_release_slot(NET_SOCKET_A);
    return 0;
}

int net_socket_send_mode6(int data)
{
    int result;

    NET_MODE = 6;
    result = packet_driver_get_mac_address(NET_SOCKET_A, data, &NET_MODE);
    if (result < 0) return -1;
    return 0;
}

int net_socket_a_event(int socket, int closing, int length)
{
    int result = 0;

    if (closing == 0)
        result = manual_handle_entry_offset(socket, length);
    else
        manual_handle_release_call(socket, length);
    return result;
}

int net_socket_b_event(int socket, int closing, int length)
{
    int result = 0;

    if (closing == 0)
        result = manual_handle_entry_offset(socket, length);
    else
        manual_handle_release_call(socket, length);
    return result;
}

int manual_handle_entry_offset(int a4, int a5)
{
    if (!request_ring_has_space(0xC8A73E0) || a5 > 0x5EA)
        return 0;
    return request_ring_producer_slot(0xC8A73E0) + 0xC;
}

int manual_handle_release_call(int a4, int a5)
{
    if (net_packet_enqueue_outbound(a5, (*(int *)0xC8B8530))) {
    }
    return 0x0;
}
