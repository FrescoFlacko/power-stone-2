/* @unit 0c186380-0c1864c4 @fill 00:00:0900 @poolalign 32 @shc 5.1r01 */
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
extern int network_descriptor_index_by_id(int handle);
extern int network_descriptor_reset_fields(Channel *channel);
extern void tcp_request_channel_close(int device);
extern void tcp_request_channel_close_dup(int device);

int network_socket_close(int handle)
{
    int fd;
    int index;
    short device;

    network_trace_enable();
    network_socket_errno = 0;
    fd = handle;
    if ((short)(index = network_descriptor_index_by_id(fd)) >= 0) {
        network_current_channel = network_socket_channels + (short)index;
        device = network_current_channel->device;
        if (network_current_channel->kind == 2) {
            switch (network_current_channel->mode) {
            case 2:
                tcp_request_channel_close_dup(device);
                break;
            case 1:
                tcp_request_channel_close(device);
                goto reset;
            default:
                goto bad;
            }
reset:
            network_descriptor_reset_fields(network_current_channel);
            network_trace_disable();
            goto done;
        }
bad:
        network_socket_errno = 43;
        network_trace_disable();
        return -1;
    } else {
        network_socket_errno = 38;
        network_trace_disable();
        return -1;
    }
done:
    return 0;
}

int network_socket_close_all(void)
{
    short i;
    short device;
    Channel *entry;
    Channel *channel;

    network_trace_enable();
    network_socket_errno = 0;
    i = 0;
    channel = network_socket_channels;
    entry = network_socket_channels;
    do {
        if (entry->handle != -1) {
            network_current_channel = channel;
            device = network_current_channel->device;
            if (network_current_channel->kind == 2) {
                switch (network_current_channel->mode) {
                case 2:
                    tcp_request_channel_close_dup(device);
                    break;
                case 1:
                    tcp_request_channel_close(device);
                    break;
                default:
                    goto next;
                }
                network_descriptor_reset_fields(network_current_channel);
            }
        }
next:
        i++;
        channel = channel + 1;
        entry++;
    } while (i < 10);
    network_trace_disable();
    return 0;
}
