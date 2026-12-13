/* @unit 0c185940-0c185d00 @fill 00:00:0900 -extra=a=800 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    short handle, device, position, state, readable, queued, writable;
    short kind, mode, argument;
    u8 reserved[30];
    short immediate;
} Channel;
typedef struct { u16 family, port; u32 address; u8 zero[8]; } Endpoint;

extern Channel network_socket_channels[];
extern Channel *network_current_channel;
extern volatile int network_socket_errno;

extern void network_trace_enable(void);
extern void network_trace_disable(void);
extern int network_descriptor_index_by_id(int handle);
extern int tcp_request_channel_info(int device, unsigned short *port, u32 *address, unsigned short *other);
extern int tcp_request_channel_close(int device);
extern int tcp_request_channel_close_dup(int device);
extern int tcp_open_channel_event_callback(int port, u32 address, int other);
extern int tcp_open_channel_default(int port, u32 address, int other);
extern int tcp_open_channel_listener(int port, u32 address, int other, int listen);
extern int tcp_request_open_channel(int port, u32 address, int other, int listen);
extern int network_serial_wait_channel_state_four(int device);

int network_socket_connect(int s, Endpoint *name, int namelen)
{
    int index;
    int device;
    int result;
    unsigned short port, other;
    u32 address;
    unsigned short oldPort, oldOther;
    u32 oldAddress;
    short channel;
    unsigned short prevPort, prevOther;
    u32 prevAddress;

    network_trace_enable();
    network_socket_errno = 0;
    if (namelen != 16) {
        network_socket_errno = 22;
        network_trace_disable();
        return -1;
    } else {
        int fd = s;
        if ((short)(index = network_descriptor_index_by_id(fd)) < 0) {
        network_socket_errno = 38;
        network_trace_disable();
        return -1;
        } else {
    network_current_channel = network_socket_channels + (short)index;
    if (network_current_channel->state >= 3 && network_current_channel->state != 6 && network_current_channel->state != 7) {
        if (network_current_channel->state == 8) {
            network_socket_errno = 61;
            network_trace_disable();
            return -1;
        }
        network_socket_errno = 56;
        network_trace_disable();
            return -1;
    }
    switch (network_current_channel->kind) {
    case 1:
        goto unsupported;
    case 2:
        break;
    case 3:
        goto unsupported;
    default:
        goto unsupported;
    }
    switch (network_current_channel->mode) {
    case 1:
        if (network_current_channel->state == 6) {
            network_socket_errno = 36;
            network_trace_disable();
            return -1;
        }
        if (network_current_channel->state == 7) {
            network_current_channel->state = 3;
            goto done;
        }
        channel = network_current_channel->device;
        { unsigned short *pOther = &other;
        tcp_request_channel_info(channel, &port, &address, pOther); }
        tcp_request_channel_close(channel);
        oldPort = port;
        oldAddress = address;
        oldOther = other;
        {
            Endpoint *sin = name;
            other = sin->port;
            address = sin->address;
        }
        if (network_current_channel->immediate == 1) {
            result = tcp_open_channel_event_callback(port, address, other);
            if ((short)result < 0) {
                switch ((short)result) {
                case -3: network_socket_errno = 48; break;
                case -2: network_socket_errno = 49; break;
                case -1: network_socket_errno = 42; break;
                default: network_socket_errno = -1; break;
                }
                device = tcp_open_channel_listener(oldPort, oldAddress, oldOther, 1);
                network_current_channel->device = device;
                network_trace_disable();
                return -1;
            }
            network_current_channel->device = result;
            network_current_channel->state = 6;
            network_current_channel->readable = 0;
            network_current_channel->writable = 0;
            network_trace_disable();
            network_socket_errno = 36;
            return -1;
        } else {
        result = tcp_open_channel_default(port, address, other);
        if ((short)result < 0) {
            switch ((short)result) {
            case -3: network_socket_errno = 48; break;
            case -2: network_socket_errno = 49; break;
            case -1: network_socket_errno = 42; break;
            default: network_socket_errno = -1; break;
            }
            device = tcp_open_channel_listener(oldPort, oldAddress, oldOther, 1);
            network_current_channel->device = device;
            network_trace_disable();
            return -1;
        } else {
        device = result;
        result = network_serial_wait_channel_state_four(device);
        if ((short)result != 0) {
            switch ((short)result) {
            case -11: goto w60;
            case -7: goto w51;
            case -6: goto w61;
            case -4:
            w61:
                network_socket_errno = 61;
                break;
            w60:
                network_socket_errno = 60;
                break;
            w51:
                network_socket_errno = 51;
                break;
            default:
                network_socket_errno = -1;
                break;
            }
            device = tcp_open_channel_listener(oldPort, oldAddress, oldOther, 1);
            network_current_channel->device = device;
            network_trace_disable();
            return -1;
        }
        network_current_channel->device = device;
        network_current_channel->state = 3;
        goto ready;
        }
        }
    case 2:
        channel = network_current_channel->device;
        tcp_request_channel_info(channel, &port, &address, &other);
        tcp_request_channel_close_dup(channel);
        prevPort = port;
        prevAddress = address;
        prevOther = other;
        if (name == 0) {
            other = 0;
            address = 0;
        } else {
            Endpoint *sin = name;
            other = sin->port;
            address = sin->address;
        }
        result = tcp_request_open_channel(port, address, other, 0);
        if ((short)result < 0) {
            switch ((short)result) {
            case -3: network_socket_errno = 48; break;
            case -2: network_socket_errno = 49; break;
            case -1: network_socket_errno = 42; break;
            default: network_socket_errno = -1; break;
            }
            device = tcp_request_open_channel(prevPort, prevAddress, prevOther, 0);
            network_current_channel->device = device;
            network_trace_disable();
            return -1;
        } else {
        network_current_channel->device = result;
        if (name == 0)
            network_current_channel->state = 2;
        else
            network_current_channel->state = 3;
        }
        break;
    case 3:
    case 4:
    case 5:
    default:
        goto unsupported;
    }
    }
    }
ready:
    network_current_channel->readable = 1;
    network_current_channel->writable = 1;
done:
    network_trace_disable();
    return 0;
unsupported:
    network_socket_errno = 43;
    network_trace_disable();
    return -1;
}
