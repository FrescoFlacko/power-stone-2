/* @unit 0c186740-0c1868c4 @fill 00:00:0900 -extra=a=800 */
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
extern int tcp_channel_read_if_available(int device, u8 *buffer, int size, int flags);
extern int tcp_channel_read_wait_ready(int device, u8 *buffer, int size, int flags);
extern int tcp_request_send_batch(int device, int a, int b, u8 *buffer, int size);
int network_socket_write(int s, u8 *buffer, int size)
{
    int fd;
    int index;
    short result, device;
    network_trace_enable();
    network_socket_errno = 0;
    fd = s;
    if ((short)(index = network_descriptor_index_by_id(fd)) >= 0) {
        network_current_channel = network_socket_channels + (short)index;
        if (network_current_channel->writable == 0) {
            network_socket_errno = 14;
            network_trace_disable();
            return -1;
        }
        if (network_current_channel->kind == 2) {
            switch (network_current_channel->mode) {
            case 1:
                device = network_current_channel->device;
                if (network_current_channel->immediate == 1) {
                    result = tcp_channel_read_if_available(device, buffer, (short)size, 0);
                    if (result < 0)
                        network_socket_errno = 35;
                    else
                        goto done;
                } else {
                    result = tcp_channel_read_wait_ready(device, buffer, (short)size, 0);
                    if (result < 0)
                        network_socket_errno = 14;
                    else
                        goto done;
                }
                if (result == 0xfff6) {
                    network_socket_errno = 58;
                    goto fail;
                }
                if (result == 0xfffa) {
                    network_socket_errno = 54;
                    goto fail;
                }
                if (result == 0xfffc)
                    network_socket_errno = 57;
                goto fail;
            done:
                network_trace_disable();
                return result;
            case 2:
                device = network_current_channel->device;
                tcp_request_send_batch(device, 0, 0, buffer, (short)size);
                network_trace_disable();
                return size;
            }
            network_socket_errno = 43;
        } else
            network_socket_errno = 43;
        network_trace_disable();
        return -1;
    } else
        network_socket_errno = 38;
fail:
    ;
    network_trace_disable();
    return -1;
}
