/* @unit 0c1864e0-0c186730 @fill 00:00:0900 -extra=a=800 */
typedef unsigned char u8;

typedef struct {
    short handle, device, position, state, readable, queued, writable;
    short kind, mode, argument;
    u8 reserved[30];
    short immediate;
} Channel;

typedef struct {
    u8 header[4];
    short length;
    u8 reserved[8];
    u8 data[1];
} Packet;

extern Channel network_socket_channels[];
extern Channel *network_current_channel;
extern volatile int network_socket_errno;
extern Packet *network_socket_current_packet;

extern int network_trace_enable(void);
extern int network_trace_disable(void);
extern int network_descriptor_index_by_id(int handle);
extern Packet *network_connection_find_active_by_id(int handle);
extern void network_connection_unlink_entry(Packet *packet);
extern void delay_noop_repeat(int delay);
extern int tcp_channel_receive_when_pending(int device, u8 *buffer, int size, int flags);
extern int tcp_channel_receive_check_state(int device, u8 *buffer, int size, int flags);

int network_socket_read(int s, u8 *buffer, int size)
{
    int fd;
    int index;
    short result, i, device;
    u8 *dst;

    network_trace_enable();
    network_socket_errno = 0;
    fd = s;
    if ((short)(index = network_descriptor_index_by_id(fd)) >= 0) {
        network_current_channel = network_socket_channels + (short)index;
    if (network_current_channel->readable == 0) {
        *buffer = 0;
        network_socket_errno = 14;
        network_trace_disable(); return -1;
    }
    if (network_current_channel->state == 4) {
        *buffer = 0;
        network_socket_errno = 57;
        network_trace_disable(); return -1;
    }
    if (network_current_channel->kind != 2)
        goto bad_kind;
    switch (network_current_channel->mode) {
    case 1:
        device = network_current_channel->device;
        if (network_current_channel->immediate == 1) {
            result = tcp_channel_receive_when_pending(device, buffer, (short)size, 0);
            if (result < 0) {
                network_socket_errno = 35;
            } else {
                network_trace_disable();
                return result;
            }
        } else {
            result = tcp_channel_receive_check_state(device, buffer, (short)size, 0);
            if (result >= 0) {
                network_trace_disable();
                return result;
                break;
            }
            network_socket_errno = 14;
        }
        if (result == 0xfff8) {
            network_trace_disable();
            return 0;
            break;
        }
        if (result == 0xfffa) {
            network_socket_errno = 54;
            network_trace_disable(); return -1;
            break;
        }
        if (result == 0xfffc)
            network_socket_errno = 57;
        network_trace_disable(); return -1;
    case 2:
        if (network_current_channel->immediate == 1) {
            network_socket_current_packet = network_connection_find_active_by_id(fd);
            if (network_socket_current_packet == 0) {
                network_socket_errno = 35;
                network_trace_disable(); return -1;
            }
        } else {
            while ((network_socket_current_packet = network_connection_find_active_by_id(fd)) == 0)
                delay_noop_repeat(1000);
        }
        dst = buffer;
        if (network_socket_current_packet->length > size)
            result = size;
        else
            result = network_socket_current_packet->length;
        for (i = 0; i < result; i++)
            *dst++ = network_socket_current_packet->data[i];
        network_connection_unlink_entry(network_socket_current_packet);
        network_current_channel->queued--;
        break;
    default:
        goto bad_kind;
    }
    network_trace_disable();
    return result;
bad_kind:
    network_socket_errno = 43;
    network_trace_disable(); return -1;
    } else {
    network_socket_errno = 38;
    network_trace_disable(); return -1;
    }
    return 0;
}
