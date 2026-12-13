/* @unit 0c194a80-0c194d80 @fill 00:00:0900 -extra=a=800 */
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
struct SixBytes { char bytes[6]; };

extern Channel network_socket_channels[];
extern Channel *network_current_channel;
extern volatile int network_socket_errno;

extern void network_trace_enable(void);
extern void network_trace_disable(void);
extern short network_descriptor_index_by_id(int handle);
extern short network_descriptor_index_by_handle(short handle);
extern short network_descriptor_find_available_index(void);
extern int tcp_channel_accept_peer_notify(int device, u32 *address, u16 *port);
extern int tcp_channel_accept_peer(int device, u32 *address, u16 *port);
extern short network_reverse_halfword_bytes(short value);
extern int network_reverse_word_bytes(int value);
extern void net_copy_bytes_return_end(void *destination, void *source, int size);

int network_socket_accept(int s, Endpoint *addr, int *addrlen)
{
    int fd;
    int index;
    int result;
    short device;
    int found;
    Channel *peer;
    Endpoint *sin;
    u32 address;
    u16 port;

    network_trace_enable();
    network_socket_errno = 0;
    { int s0 = s; s = s0; }
    fd = s;
    if ((index = network_descriptor_index_by_id(fd)) < 0) {
        network_socket_errno = 38;
        goto fail;
    }
    network_current_channel = network_socket_channels + index;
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
        break;
    case 2:
        goto unsupported;
    case 3:
        goto unsupported;
    case 4:
        goto unsupported;
    case 5:
        goto unsupported;
    default:
        goto unsupported;
    }
    if (network_current_channel->state != 4) {
        network_socket_errno = 38;
        goto fail;
    }
    device = network_current_channel->device;
    if (network_current_channel->immediate == 1) {
        if (network_current_channel->position == -1) {
            network_current_channel->position = -2;
            result = tcp_channel_accept_peer_notify(device, &address, &port);
            if ((short)result == -1) {
                if (network_current_channel->position >= 0) {
                    *addrlen = 16;
                    sin = addr;
                    goto Lp1; Lp1:;
                    device = network_current_channel->position;
                    if ((found = network_descriptor_index_by_handle(device)) >= 0)
                        goto opened;
                }
            } else if ((short)result >= 0) {
                if ((found = network_descriptor_find_available_index()) < 0)
                {
                    network_socket_errno = 23;
                    goto fail;
                }
                peer = network_socket_channels + found;
                index = found + 1; index -= 1;
                { int t = index; t += 1; t -= 1; index = t + 1; }
                peer->state = 5;
                peer->writable = peer->readable = 1;
                peer->handle = index;
                peer->device = result;
                peer->kind = network_current_channel->kind;
                peer->mode = network_current_channel->mode;
                peer->argument = network_current_channel->argument;
                *addrlen = 16;
                sin->family = 2;
                sin = addr;
                sin->port = port;
                sin->address = address;
                net_copy_bytes_return_end(&peer->reserved[8], &network_current_channel->reserved[8], 16);
                *(struct SixBytes *)&peer->reserved[26] = *(struct SixBytes *)&network_current_channel->reserved[26];
                network_current_channel->position = -1;
                goto accepted;
            }
            goto refused;
        }
        if (network_current_channel->position >= 0) {
            *addrlen = 16;
            sin = addr;
            device = network_current_channel->position;
            if ((found = network_descriptor_index_by_handle(device)) >= 0) {
            opened:
                sin->family = 2;
                sin->port = *(u16 *)&network_socket_channels[found].reserved[0];
                sin->address = *(u32 *)&network_socket_channels[found].reserved[4];
                network_current_channel->position = -1;
                network_trace_disable();
                return network_socket_channels[found].handle;
            }
            goto refused;
        }
    refused:
        network_socket_errno = 35;
        goto fail;
    }
    { int d = device; d += 1; d -= 1; goto Lc1; Lc1:; result = tcp_channel_accept_peer(d, &address, &port); }
    fd = (short)result;
    if (fd < 0) {
        switch (fd) {
        case -4:
            network_socket_errno = 38;
            goto fail;
        case -1:
            fd += 1; fd -= 1; (void)((Endpoint *)fd)->family; goto Ld1; Ld1:;
            network_socket_errno = 42;
            goto fail;
        default:
            goto Le1; Le1:; goto Le2; Le2:;
            network_socket_errno = -1;
            goto fail;
        }
    }
    if ((found = network_descriptor_find_available_index()) < 0) {
        network_socket_errno = 23;
        goto fail;
    }
    peer = network_socket_channels + found;
    index = found + 1;
    peer->state = 5;
    peer->writable = peer->readable = 1;
    peer->handle = index;
    peer->device = result;
    peer->kind = network_current_channel->kind;
    peer->mode = network_current_channel->mode;
    peer->argument = network_current_channel->argument;
    *addrlen = 16;
    sin = addr;
    sin->family = 2;
    sin->port = network_reverse_halfword_bytes(port);
    sin->address = network_reverse_word_bytes(address);
    net_copy_bytes_return_end(&peer->reserved[8], &network_current_channel->reserved[8], 16);
    *(struct SixBytes *)&peer->reserved[26] = *(struct SixBytes *)&network_current_channel->reserved[26];
accepted:
    network_trace_disable();
    return (short)index;
fail:
    network_trace_disable();
    return -1;
unsupported:
    *(int *)&network_socket_errno = 45;
    network_trace_disable();
    return -1;
}
