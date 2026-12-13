/* @unit 0c185dc0-0c186380 @fill 00:00:0900 @shc 5.1r01 -extra=a=800 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    short handle, device, position, state, readable, queued, writable;
    short kind, mode, argument;
    u8 reserved[30];
    short immediate;
} Channel;
typedef struct { int seconds, micros; } Timeout;
typedef u32 fd_mask;
#define NFDBITS (sizeof(fd_mask) * 8)
typedef struct { fd_mask fds_bits[256 / 32]; } fd_set;
#define FD_ISSET(n, p) ((p)->fds_bits[(n) / NFDBITS] & (1 << ((n) % NFDBITS)))
#define FD_SET(n, p) ((p)->fds_bits[(n) / NFDBITS] |= (1 << ((n) % NFDBITS)))

extern Channel network_socket_channels[];
extern Channel *network_current_channel;
extern volatile int network_socket_errno;

extern int network_descriptor_index_by_id(int handle);
extern void *memset(void *buffer, int byte, unsigned int size);
extern void *memcpy(void *dest, const void *source, unsigned int size);
extern int tcp_channel_query_status(int, unsigned short *, unsigned short *, unsigned short *, unsigned short *);
extern int network_check_peer_slot_available(int port, short slot);
extern u32 syTmrGetCount(void);
extern u32 syTmrDiffCount(u32 start, u32 end);
extern int syTmrCountToMicro(u32 count);
extern void network_vs_wait_v_sync(int frames);

int network_socket_select_poll(int limit, fd_set *readset, fd_set *writeset, fd_set *exceptset, Timeout *timeout)
{
    fd_set reads, writes, exceptions;
    int fd, index, ready, elapsed, micros;
    unsigned count;
    u32 start, end, diff;
    short device;
    short slot;
    unsigned short status, error, send, receive;

    network_socket_errno = 0;
    (void)network_socket_errno;
    if (limit > 256)
        limit = 256;
    if (limit < 0)
        limit = 256;
    if (timeout != 0) {
        if (timeout->seconds < 0 || timeout->seconds > 100000000) {
            network_socket_errno = 22;
            return -1;
        }
        if (timeout->micros < 0 || timeout->micros >= 1000000) {
            network_socket_errno = 22;
            return -1;
        }
    }
    for (fd = 0; fd < limit; fd++) {
        if (readset)
            if (FD_ISSET(fd, readset)) {
                slot = network_descriptor_index_by_id(fd);
                if (slot < 0)
                    { network_socket_errno = 9; return -1; }
            }
        if (writeset)
            if (FD_ISSET(fd, writeset)) {
                slot = network_descriptor_index_by_id(fd);
                if (slot < 0)
                    { network_socket_errno = 9; return -1; }
            }
        if (exceptset)
            if (FD_ISSET(fd, exceptset)) {
                slot = network_descriptor_index_by_id(fd);
                if (slot < 0)
                    { network_socket_errno = 9; return -1; }
            }
    }
    memcpy(&reads, readset, 32);
    memcpy(&writes, writeset, 32);
    memcpy(&exceptions, exceptset, 32);
    memset(&reads, 0, 32);
    memset(&writes, 0, 32);
    memset(&exceptions, 0, 32);
    elapsed = count = ready = 0;
    for (;;) {
        start = syTmrGetCount();
        for (fd = 0; fd < limit; fd++) {
            if (readset && FD_ISSET(fd, readset)) {
                index = network_descriptor_index_by_id(fd);
                if ((short)index < 0)
                    { network_socket_errno = 9; return -1; }
                network_current_channel = network_socket_channels + (short)index;
                switch (network_current_channel->mode) {
                case 1:
                    device = network_current_channel->device;
                    slot = tcp_channel_query_status(device, &status, &error, &send, &receive);
                    if (slot == 0) {
                        if (status == 1) {
                            index = network_check_peer_slot_available(fd, device);
                            if (index == 0) {
                            FD_SET(fd, &reads);
                            ready = 1;
                            count++;
                        }
                        }
                        if (status == 4 && receive > 0) {
                            FD_SET(fd, &reads);
                            ready = 1;
                            count++;
                        }
                        if (status == 0) {
                            FD_SET(fd, &reads);
                            ready = 1;
                            count++;
                        }
                    }
                    break;
                default:
                    break;
                case 2:
                    if (network_current_channel->readable == 1 && network_current_channel->queued > 0) {
                        FD_SET(fd, &reads);
                        ready = 1;
                        count++;
                    }
                }
            }
            if (writeset && FD_ISSET(fd, writeset)) {
                index = network_descriptor_index_by_id(fd);
                if ((short)index < 0) {
                    network_socket_errno = 9;
                    return -1;
                }
                network_current_channel = network_socket_channels + (short)index;
                switch (network_current_channel->mode) {
                case 1:
                    index = network_current_channel->device;
                    slot = tcp_channel_query_status(index, &status, &error, &send, &receive);
                    if (slot == 0 && status == 4) {
                        FD_SET(fd, &reads);
                        ready = 1;
                        count++;
                    }
                    break;
                case 2:
                    if (network_current_channel->writable == 1) {
                        FD_SET(fd, &reads);
                        ready = 1;
                        count++;
                    }
                    break;
                default:
                    break;
                }
            }
            if (exceptset && FD_ISSET(fd, exceptset)) {
                /* ROM-proven empty check (0c186166-0c186182) */
            }
        }
        if (ready == 1) {
            if (readset)
                memcpy(readset, &reads, 32);
            if (writeset)
                memcpy(writeset, &writes, 32);
            if (exceptset)
                memcpy(exceptset, &exceptions, 32);
            return count;
        }
        if (timeout) {
            end = syTmrGetCount();
            diff = syTmrDiffCount(start, end);
            micros = syTmrCountToMicro(diff);
            elapsed += micros;
            if (timeout->micros > 0) {
                timeout->micros -= micros;
                if (timeout->micros <= 0)
                    timeout->micros = 0;
            }
            if (elapsed >= 1000000) {
                elapsed = 0;
                timeout->seconds--;
            }
            if (timeout->seconds == 0 && timeout->micros == 0)
                return 0;
        }
        network_vs_wait_v_sync(1);
    }
}

extern int tcp_request_channel_info(int, short *, int *, short *);
extern int network_descriptor_index_by_handle(int);

int network_check_peer_slot_available(int port, short slot)
{
    unsigned short type;
    short otherKind, selectedKind;
    int status;
    short name;
    unsigned short detail, flags, extra;
    int i, result;
    int (*const info)(int, short *, int *, short *) = tcp_request_channel_info;
    short chosen = slot;

    result = (short)info(chosen, &selectedKind, &status, &name);
    if (result == 0) {
        int (*const peerQuery)(int, unsigned short *, unsigned short *, unsigned short *, unsigned short *) = tcp_channel_query_status;
        int (*const peer)(int, unsigned short *, unsigned short *, unsigned short *, unsigned short *) = peerQuery;
        int (*slotLookup)(int) = network_descriptor_index_by_handle;
        int (*testSlot)(int) = slotLookup;
        i = 0;
        do {
            result = (short)info((short)i, &otherKind, &status, &name);
            if (result == 0 && chosen != (short)i && selectedKind == otherKind) {
                result = (short)peer(i, &type, &detail, &flags, &extra);
                if (result == 0 && type == 4) {
                    result = (short)testSlot(i);
                    if (result == -1)
                        return 0;
                }
            }
            ++i;
        } while ((short)i < 16);
    }
    return -1;
}
