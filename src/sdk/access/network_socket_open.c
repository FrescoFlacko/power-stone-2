/* @unit 0c1868e0-0c186af4 @fill 00:00:0900 -extra=a=800 */
typedef unsigned char u8;

typedef struct {
    short handle, device, position, state, readable, queued, writable;
    short kind, mode, argument;
    u8 reserved[30];
    short immediate;
} Channel;

extern Channel network_socket_channels[];
extern Channel *network_current_channel;
extern volatile int network_socket_errno;

extern int network_trace_enable(void);
extern int network_trace_disable(void);
extern int network_descriptor_find_available_index(void);
extern int tcp_open_channel_listener(int a, int b, int c, int d);
extern int tcp_request_open_channel(int a, int b, int c, int d);

int network_socket_open(int kind, int mode, int argument)
{
    int index;
    short handle, device;

    network_trace_enable();
    network_socket_errno = 0;
    switch (kind) {
    case 1:
        goto bad;
    case 2:
        break;
    case 3:
    default:
        goto bad;
    }
    switch (mode) {
    case 1:
        if ((short)(index = network_descriptor_find_available_index()) < 0) {
            network_socket_errno = 23;
            network_trace_disable();
            return -1;
        } else {
        network_current_channel = network_socket_channels + (short)index;
        network_current_channel->state = 1;
        network_current_channel->readable = 0;
        network_current_channel->writable = 0;
        device = tcp_open_channel_listener(0, -1, 0, 1);
        if (device < 0) {
            switch (device) {
            case -3:
                network_socket_errno = -1;
                break;
            case -2:
                network_socket_errno = 55;
                break;
            case -1:
                network_socket_errno = 42;
                break;
            default:
                network_socket_errno = -1;
                break;
            }
            network_trace_disable();
            network_socket_errno = 55;
            return -1;
        } else {
        handle = index + 1;
        network_current_channel->handle = handle;
        network_current_channel->device = device;
        network_current_channel->kind = kind;
        network_current_channel->mode = mode;
        network_current_channel->argument = argument;
        network_current_channel->position = -1;
        goto done;
        }
        }
    case 2:
        if ((short)(index = network_descriptor_find_available_index()) < 0) {
            network_socket_errno = 23;
            network_trace_disable();
            return -1;
        } else {
        network_current_channel = network_socket_channels + (short)index;
        network_current_channel->state = 1;
        network_current_channel->readable = 0;
        network_current_channel->writable = 1;
        device = tcp_request_open_channel(0, 0, 0, 0);
        if (device < 0) {
            switch (device) {
            case -3:
                network_socket_errno = -1;
                break;
            case -2:
                network_socket_errno = 55;
                break;
            case -1:
                network_socket_errno = 42;
                break;
            default:
                network_socket_errno = -1;
                break;
            }
            network_trace_disable();
            network_socket_errno = 55;
            return -1;
        } else {
        handle = index + 1;
        network_current_channel->handle = handle;
        network_current_channel->device = device;
        network_current_channel->kind = kind;
        network_current_channel->mode = mode;
        network_current_channel->argument = argument;
        network_current_channel->readable = 1;
        goto done;
        }
        }
    case 3:
    case 4:
    case 5:
    default:
        goto bad;
    }
done:
    network_trace_disable();
    return handle;
bad:
    network_socket_errno = 43;
    network_trace_disable();
    return -1;
}
