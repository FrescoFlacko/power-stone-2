/* @unit 0c18d914-0c18da38 @fill 00 */
typedef struct {
    int socket;
    int result;
    int length;
    int request_socket;
} ReceiveWait;
typedef struct {
    int socket;
    int result;
    int request_socket;
} SendWait;
typedef struct {
    char pad[0x13a];
    unsigned short state;
    char tail[0x174 - 0x13c];
} Tcb;
extern volatile ReceiveWait net_service_status[];
extern volatile SendWait net_channel_read_status[];
extern Tcb *channel_data_0c8a73c0;
extern int access_ip_addr;
extern int net_channel_configured;
extern void network_dispatch_socket_event(int socket, int asr, int event);
extern int access_init_protocol_stack(void);
extern void network_initialize_configuration(void);
extern void network_channel_table_close_all(void);

void network_socket_event_notify(int socket, int asr, int protocol, int event)
{
    if (protocol == 2) {
        socket |= 0x80;
    } else if (protocol == 1) {
        socket |= 0xc0;
    } else if (event == 10 || event == 11 || event == 4) {
        if (0U) access_init_protocol_stack();
        if (net_service_status[socket].request_socket == socket &&
            channel_data_0c8a73c0[net_service_status[socket].request_socket].state == 4) {
            net_service_status[socket].socket = socket;
            net_service_status[socket].result = -6;
        } else if (net_channel_read_status[socket].request_socket == socket &&
                   channel_data_0c8a73c0[net_channel_read_status[socket].request_socket].state == 4) {
            net_channel_read_status[socket].socket = socket;
            net_channel_read_status[socket].result = -6;
        }
    }
    if (asr) {
        network_dispatch_socket_event(socket, asr, event);
    }
}

int network_subsystem_initialize(void)
{
    if (access_init_protocol_stack() != 0) {
        return 1;
    }
    if (access_ip_addr != 0) {
        network_initialize_configuration();
        net_channel_configured = 1;
    }
    return 0;
}

void network_subsystem_shutdown(void)
{
    if (net_channel_configured != 0) {
        network_channel_table_close_all();
    }
}
