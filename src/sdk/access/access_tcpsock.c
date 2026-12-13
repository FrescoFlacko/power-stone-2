/* @unit 0c19a2d0-0c19afb0 @fill 00 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef struct _AT_Vptr {
    Uint32 buff;
    Uint8 type;
} AT_Vptr;
typedef struct {
    Sint16 len;
    AT_Vptr vptr;
} AT_VptrArray;
typedef struct _AT_MaxBuffs {
    Sint32 bufnum;
    Sint32 total_len;
    AT_VptrArray buffers[12];
} AT_MaxBuffs;
typedef struct tcp_route_entry {
    Uint32 dst;
    Uint32 mask;
    Uint32 gateway;
    Uint16 metric;
    Uint16 flags;
    Sint32 refcnt;
    Sint32 ifno;
    Uint8 redirect;
    Uint8 kind;
} RtEntry;
typedef struct tcp_route_cache {
    RtEntry *rt;
    Uint32 gateway;
} RtCache;
struct sock_addr {
    Uint32 addr;
    Uint16 local_port;
    Uint16 peer_port;
};
struct tcb;
extern Uint8 access_channel_count, max_ucb_entry, max_icb_entry;
extern struct tcb *channel_data_0c8a73c0;
enum {
    TCPS_CLOSED,
    TCPS_LISTEN,
    TCPS_SYN_SENT,
    TCPS_SYN_RECEIVED,
    TCPS_ESTABLISHED,
    TCPS_CLOSE_WAIT,
    TCPS_FIN_WAIT_1,
    TCPS_CLOSING,
    TCPS_LAST_ACK,
    TCPS_FIN_WAIT_2,
    TCPS_TIME_WAIT
};
struct tcphdr {
    Uint16 th_sport;
    Uint16 th_dport;
    Uint32 th_seq;
    Uint32 th_ack;
    Uint8 th_off;
    Uint8 th_flags;
    Uint16 th_win;
    Uint16 th_sum;
    Uint16 th_urp;
};
struct tcb {
    AT_Vptr send_window;
    Sint32 send_count;
    Uint32 send_head;
    Uint32 send_tail;
    AT_MaxBuffs pending_send;
    AT_Vptr receive_window;
    Uint32 receive_count;
    Uint32 receive_head;
    Uint32 receive_tail;
    AT_Vptr receive_buffer;
    Uint32 receive_size;
    Sint32 receive_done;
    Sint32 write_request;
    Sint32 read_request;
    unsigned int external_send : 1;
    unsigned int receive_disabled : 1;
    Uint32 snd_una;
    Uint32 snd_nxt;
    Uint32 snd_up;
    Uint32 snd_wl1;
    Uint32 snd_wl2;
    Uint32 iss;
    Uint16 snd_wnd;
    Uint16 rcv_wnd;
    Uint32 rcv_nxt;
    Uint32 rcv_up;
    Uint32 irs;
    Uint32 rcv_adv;
    Uint32 snd_max;
    Uint16 snd_cwnd;
    Uint16 snd_ssthresh;
    Sint16 t_idle;
    Sint16 t_rtt;
    Uint32 t_rtseq;
    Sint16 t_srtt;
    Sint16 t_rttvar;
    Uint16 max_rcvd;
    Uint16 max_sndwnd;
    Sint16 t_rxtcur;
    Sint16 t_rxtshift;
    Sint16 t_timer[4];
    Uint16 t_maxseg;
    Uint8 pad_12e[2];
    RtCache route;
    Uint16 in_use;
    Uint16 state;
    Uint16 listener;
    Uint8 shut;
    Uint8 flags;
    Uint8 t_force;
    Uint8 t_dupacks;
    Uint8 errcode;
    Uint8 pad_143;
    struct tcphdr t_template;
    Uint32 faddr;
    Sint16 ip_optlen;
    Uint8 pad_15e[2];
    void *ip_options;
    Sint32 accept_req;
    Sint32 asr;
    Sint16 keepidle;
    Uint8 ip_tos;
    Uint8 ip_df;
    Uint8 ip_ttl;
    Uint8 read_end;
    Uint8 write_end;
    Uint8 pad_173;
};
struct tcp_stat {
    Uint16 pending;
    Uint16 snd_space;
    Uint16 rcv_cc;
};
extern Uint32 access_tcp_iss;
extern Sint32 net_channel_accept_callback(Sint32 socket, Sint32 request, Sint32 child,
                        Uint32 peer, Uint16 local_port, Uint16 peer_port);
extern void network_socket_event_notify(int socket, Sint32 asr, int protocol, int event);
extern int stream_queue_install_header(AT_MaxBuffs *buffers, struct tcb *connection,
                      Sint32 request);
extern int stream_queue_append_block(const Uint32 *address, Sint16 len,
                       struct tcb *connection, Sint32 request);
extern int access_tcp_free_send_window(int len, struct tcb *connection);
extern int stream_submit_ring_read_request(struct tcb *connection, AT_Vptr *buffer, Uint32 size,
                   Sint32 request);
extern Sint16 stream_queue_deferred_request(struct tcb *connection, AT_Vptr *buffer, Uint32 size,
                         Sint32 request);
extern Uint32 stream_ring_free_capacity_for_flags(struct tcb *connection);
extern int stream_get_total_queued_bytes(struct tcb *connection);
extern int stream_get_buffered_bytes(struct tcb *connection);
extern int stream_ring_desc_alloc(struct tcb *connection);
extern int stream_alloc_ring_buffer(struct tcb *connection);
extern int access_tcp_tcb_delete(struct tcb *connection);
extern Uint16 access_tcp_generate_local_port(struct tcb *connection);
extern int access_tcp_output(struct tcb *connection);
extern void access_tcp_cancel_all_timers(struct tcb *connection);
void access_tcb_clear(char *p);
int access_tcp_socket(void);
int access_tcp_del_time_wait_tcb(void);
void access_tcb_init(int socket);
int access_tcp_bind(int socket, unsigned short local_port, unsigned int faddr, unsigned short peer_port);
int access_tcp_accept(int socket, int request, int asr);
int access_tcp_accept_now(int socket);
int access_tcp_accept_retry_notify(int socket, int request, int asr);
int access_tcp_accept_end_notify(int socket, int close);
int access_tcp_connect(int socket, unsigned int faddr, unsigned short peer_port);
int access_tcp_listen(int socket, unsigned int faddr, unsigned short peer_port);
int access_tcp_init_sockopt(int socket, unsigned char ttl, unsigned char tos, unsigned char df,
                    short options_size, void *options, int asr);
int access_tcp_set_sockopt(int socket, int opt, void *value, int value_length);
int access_tcp_get_sockopt(int socket, int opt, void *value, int *value_length);
int access_tcp_close(int socket);
int channel_stop(int socket);
int channel_request_stop(int socket, unsigned char how);
int channel_abort(int socket);
int channel_get_info(int socket, struct sock_addr *addr);
int channel_get_status(int socket, struct tcp_stat *stat);
int channel_queue_header(int socket, AT_MaxBuffs *buffers, int request, unsigned char urgent);
int channel_queue_header_unchecked(int socket, AT_MaxBuffs *buffers, int request,
                         unsigned char urgent);
short channel_set_option_d0(int socket, unsigned char end);
int channel_append_block(int socket, const unsigned int *data, short len, int request,
               unsigned char urgent);
int channel_submit(int socket, AT_Vptr *buffer, unsigned int size, int request);
int channel_forward_c018(int socket, AT_Vptr *buffer, unsigned int size,
                        int request);
short channel_set_option_d4(int socket, unsigned char end);
int channel_set_user_value(int socket, int asr);
int channel_clear_handlers(int socket, unsigned short what);
int channel_check_open(int socket);

void access_tcb_clear(char *p)
{
    int n;
    for (n = sizeof(struct tcb); n != 0; n--) {
        *p++ = 0;
    }
}

int access_tcp_socket(void)
{
    int index;
    struct tcb *connection;
    for (index = 0; index < access_channel_count; index++) {
        connection = &channel_data_0c8a73c0[index];
        if (connection->in_use == 0) {
            access_tcb_clear((char *)connection);
            access_tcb_init(index);
            return index;
        }
    }
    for (index = 0; index < access_channel_count; index++) {
        connection = &channel_data_0c8a73c0[index];
        if (connection->state == TCPS_TIME_WAIT &&
            (connection->flags & 0x80)) {
            access_tcp_tcb_delete(connection);
            access_tcb_clear((char *)connection);
            access_tcb_init(index);
            return index;
        }
    }
    return -1;
}

int access_tcp_del_time_wait_tcb(void)
{
    int index;
    struct tcb *connection;
    for (index = 0; index < access_channel_count; index++) {
        connection = &channel_data_0c8a73c0[index];
        if (connection->state == TCPS_TIME_WAIT &&
            (connection->flags & 0x80)) {
            access_tcp_tcb_delete(connection);
            access_tcb_clear((char *)connection);
            return index;
        }
    }
    return -1;
}

void access_tcb_init(int socket)
{
    struct tcb *connection = &channel_data_0c8a73c0[socket];
    connection->in_use = 1;
    connection->state = TCPS_CLOSED;
    connection->t_maxseg = 536;
    connection->ip_df = 0;
    connection->flags = 0;
    connection->shut = 0;
    connection->t_srtt = 0;
    connection->t_rttvar = 6 << 2;
    connection->t_rxtcur = 2 * 6;
    if (connection->t_rxtcur < 2) {
        connection->t_rxtcur = 2;
    } else if (connection->t_rxtcur > 128) {
        connection->t_rxtcur = 128;
    }
    connection->snd_ssthresh = 65535;
    connection->listener = 0xffff;
    access_tcp_cancel_all_timers(connection);
    connection->ip_ttl = 30;
    connection->ip_tos = 0;
    connection->ip_optlen = 0;
    connection->ip_options = 0;
    connection->asr = 0;
    connection->route.rt = 0;
}

int access_tcp_bind(int socket, unsigned short local_port, unsigned int faddr, unsigned short peer_port)
{
    struct tcb *connection;
    struct tcb *other;
    int index;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    if ((connection->t_template.th_sport = local_port) == 0) {
        connection->t_template.th_sport = access_tcp_generate_local_port(connection);
        return 0;
    }
    for (index = 0; index < access_channel_count; index++) {
        other = &channel_data_0c8a73c0[index];
        if (other->in_use && index != socket &&
            other->t_template.th_sport == local_port &&
            ((faddr == 0 && other->state == TCPS_LISTEN) || other->faddr == 0 ||
             other->faddr == faddr) &&
            ((peer_port == 0 && other->state == TCPS_LISTEN) ||
             other->t_template.th_dport == 0 ||
             other->t_template.th_dport == peer_port)) {
            if (other->state == TCPS_TIME_WAIT && (other->flags & 0x80)) {
                access_tcp_tcb_delete(other);
                break;
            }
            return (-3);
        }
    }
    return 0;
}

int access_tcp_accept(int socket, int request, int asr)
{
    struct tcb *connection;
    struct tcb *child;
    int index;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    if (connection->state != TCPS_LISTEN) {
        return (-4);
    }
    for (index = 0; index < access_channel_count; index++) {
        child = &channel_data_0c8a73c0[index];
        if (child->in_use == 0) {
            continue;
        }
        if (child->listener == (Uint16)socket &&
            child->state < TCPS_TIME_WAIT && child->state > TCPS_CLOSED) {
            net_channel_accept_callback(socket, request, index, child->faddr,
                             child->t_template.th_sport,
                             child->t_template.th_dport);
            child->asr = asr;
            child->listener = 0xffff;
            return 0;
        }
    }
    connection->accept_req = request;
    connection->asr = asr;
    return 0;
}

int access_tcp_accept_now(int socket)
{
    channel_data_0c8a73c0[socket].listener = 0xffff;
    return 0;
}

int access_tcp_accept_retry_notify(int socket, int request, int asr)
{
    struct tcb *connection = &channel_data_0c8a73c0[socket];
    connection->accept_req = request;
    connection->asr = asr;
    return 0;
}

int access_tcp_accept_end_notify(int socket, int close)
{
    struct tcb *connection = &channel_data_0c8a73c0[socket];
    connection->accept_req = 0;
    if (close) {
        network_socket_event_notify(socket, connection->asr, 3, 255);
        connection->in_use = 0;
    }
    return 0;
}

int access_tcp_connect(int socket, unsigned int faddr, unsigned short peer_port)
{
    struct tcb *connection;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    connection->faddr = faddr;
    connection->t_template.th_dport = peer_port;
    connection->state = TCPS_SYN_SENT;
    connection->t_timer[2] = 450;
    connection->keepidle = 0;
    connection->snd_una = connection->snd_nxt = connection->snd_max =
        connection->snd_up = connection->iss = access_tcp_iss;
    access_tcp_iss += ((125 * 1024) / 2);
    if (stream_ring_desc_alloc(connection) != 0) {
        return (-12);
    }
    if (stream_alloc_ring_buffer(connection) != 0) {
        return (-12);
    }
    connection->snd_cwnd = stream_ring_free_capacity_for_flags(connection);
    if (access_tcp_output(connection)) {
    }
    return 0;
}

int access_tcp_listen(int socket, unsigned int faddr, unsigned short peer_port)
{
    struct tcb *connection;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    connection->faddr = faddr;
    connection->t_template.th_dport = peer_port;
    connection->state = TCPS_LISTEN;
    return 0;
}

int access_tcp_init_sockopt(int socket, unsigned char ttl, unsigned char tos, unsigned char df,
                    short options_size, void *options, int asr)
{
    struct tcb *connection = &channel_data_0c8a73c0[socket];
    connection->ip_ttl = ttl;
    connection->ip_tos = tos;
    connection->ip_df = df;
    connection->ip_optlen = options_size;
    connection->ip_options = options;
    connection->asr = asr;
    return 0;
}

int access_tcp_set_sockopt(int socket, int opt, void *value, int value_length)
{
    struct tcb *connection;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    switch (opt) {
    case 8:
        if (value_length < ((int)sizeof(Uint16))) {
            return (-13);
        }
        connection->t_timer[2] = connection->keepidle =
            *(Uint16 *)value << 1;
        connection->t_idle = 0;
        break;
    default:
        return (-13);
    }
    return 0;
}

int access_tcp_get_sockopt(int socket, int opt, void *value, int *value_length)
{
    struct tcb *connection;
    Sint16 *keepidle;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    switch (opt) {
    case 8:
        if (*value_length < ((int)sizeof(Uint16))) {
            return (-13);
        }
        keepidle = value;
        *keepidle = connection->keepidle >> 1;
        *value_length = ((int)sizeof(Uint16));
        break;
    default:
        return (-13);
    }
    return 0;
}

int access_tcp_close(int socket)
{
    struct tcb *connection;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    connection->flags |= 0x80;
    connection->shut |= 0x0c;
    channel_stop(socket);
    return 0;
}

int channel_stop(int socket)
{
    struct tcb *connection = &channel_data_0c8a73c0[socket];
    struct tcb *child;
    struct tcb *end;
    switch (connection->state) {
    case TCPS_LISTEN:
        end = &channel_data_0c8a73c0[access_channel_count];
        for (child = channel_data_0c8a73c0; child < end; child++) {
            if (child->in_use == 0) {
                continue;
            }
            if ((Uint16)socket == child->listener) {
                child->flags |= 0x80;
                access_tcp_tcb_delete(child);
            }
        }
    case TCPS_SYN_RECEIVED:
    case TCPS_CLOSED:
    case TCPS_SYN_SENT:
        connection->state = TCPS_CLOSED;
        access_tcp_tcb_delete(connection);
        return 0;
    case TCPS_ESTABLISHED:
        connection->state = TCPS_FIN_WAIT_1;
        break;
    case TCPS_CLOSE_WAIT:
        connection->state = TCPS_LAST_ACK;
        break;
    }
    access_tcp_output(connection);
    return 0;
}

int channel_request_stop(int socket, unsigned char how)
{
    struct tcb *connection;
    int mode = how;
    if (mode > 2 || channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    if (mode == 0) {
        connection->shut |= 0x04;
        return 0;
    }
    if (mode == 2) {
        connection->shut |= 0x0c;
    }
    if (mode == 1) {
        connection->shut |= 0x08;
    }
    return channel_stop(socket);
}

int channel_abort(int socket)
{
    struct tcb *connection;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    if (connection->state < TCPS_ESTABLISHED) {
        connection->state = TCPS_CLOSED;
    } else {
        connection->state = TCPS_CLOSED;
        access_tcp_output(connection);
    }
    connection->flags |= 0x80;
    access_tcp_tcb_delete(connection);
    return 0;
}

int channel_get_info(int socket, struct sock_addr *addr)
{
    struct tcb *connection;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    addr->addr = connection->faddr;
    addr->local_port = connection->t_template.th_sport;
    addr->peer_port = connection->t_template.th_dport;
    return 0;
}

int channel_get_status(int socket, struct tcp_stat *stat)
{
    struct tcb *connection;
    struct tcb *child;
    int pending;
    int index;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    if (connection->state == TCPS_LISTEN) {
        for (index = 0, pending = 0; index < access_channel_count; index++) {
            child = &channel_data_0c8a73c0[index];
            if (child->in_use == 0) {
                continue;
            }
            if (child->listener == socket && child->state < TCPS_TIME_WAIT &&
                child->state > TCPS_CLOSED) {
                pending++;
            }
        }
        stat->pending = pending;
    } else {
        stat->pending = 0;
    }
    stat->snd_space = stream_ring_free_capacity_for_flags(connection);
    stat->rcv_cc = stream_get_buffered_bytes(connection);
    return connection->state;
}

int channel_queue_header(int socket, AT_MaxBuffs *buffers, int request, unsigned char urgent)
{
    struct tcb *connection;
    int error;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    if (connection->state <= TCPS_LISTEN) {
        return (-13);
    }
    if (connection->state > TCPS_CLOSE_WAIT && (connection->shut & 0x08)) {
        return (-10);
    }
    stream_queue_install_header(buffers, connection, request);
    if (urgent) {
        connection->snd_up = connection->snd_nxt + buffers->total_len;
    }
    if (connection->state < TCPS_ESTABLISHED) {
        error = 0;
    } else {
        error = access_tcp_output(connection);
    }
    access_tcp_free_send_window(0, connection);
    if (error) {
        return -1;
    }
    return 0;
}

int channel_queue_header_unchecked(int socket, AT_MaxBuffs *buffers, int request,
                         unsigned char urgent)
{
    struct tcb *connection = &channel_data_0c8a73c0[socket];
    if (connection->state > TCPS_CLOSE_WAIT && (connection->shut & 0x08)) {
        return (-10);
    }
    stream_queue_install_header(buffers, connection, request);
    if (urgent) {
    }
    return stream_get_total_queued_bytes(connection);
}

short channel_set_option_d0(int socket, unsigned char end)
{
    struct tcb *connection = &channel_data_0c8a73c0[socket];
    connection->write_request = 0;
    connection->write_end = end;
    return 0;
}

int channel_append_block(int socket, const unsigned int *data, short len, int request,
               unsigned char urgent)
{
    struct tcb *connection;
    int error;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    if (connection->state <= TCPS_LISTEN) {
        return (-13);
    }
    if (connection->state > TCPS_CLOSE_WAIT && (connection->shut & 0x08)) {
        return (-10);
    }
    stream_queue_append_block(data, len, connection, request);
    if (urgent) {
        connection->snd_up = connection->snd_nxt + len;
    }
    if (connection->state < TCPS_ESTABLISHED) {
        error = 0;
    } else {
        error = access_tcp_output(connection);
    }
    if (error) {
        return -1;
    }
    return 0;
}

int channel_submit(int socket, AT_Vptr *buffer, unsigned int size, int request)
{
    struct tcb *connection;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    switch (connection->state) {
    case TCPS_ESTABLISHED:
    case TCPS_FIN_WAIT_1:
    case TCPS_FIN_WAIT_2:
    case TCPS_CLOSE_WAIT:
    case TCPS_CLOSING:
    case TCPS_TIME_WAIT:
    case TCPS_CLOSED:
    case TCPS_LAST_ACK:
        if (connection->shut & 0x04) {
            if (connection->receive_window.type == 0 ||
                stream_get_buffered_bytes(connection) == 0) {
                return (-10);
            }
        }
        break;
    }
    if (stream_submit_ring_read_request(connection, buffer, size, request)) {
        return -1;
    }
    return 0;
}

int channel_forward_c018(int socket, AT_Vptr *buffer, unsigned int size,
                        int request)
{
    stream_queue_deferred_request(&channel_data_0c8a73c0[socket], buffer, size, request);
    return 0;
}

short channel_set_option_d4(int socket, unsigned char end)
{
    channel_data_0c8a73c0[socket].read_request = 0;
    channel_data_0c8a73c0[socket].read_end = end;
    return 0;
}

int channel_set_user_value(int socket, int asr)
{
    if (channel_check_open(socket)) {
        return (-4);
    }
    channel_data_0c8a73c0[socket].asr = asr;
    return 0;
}

int channel_clear_handlers(int socket, unsigned short what)
{
    struct tcb *connection;
    if (channel_check_open(socket)) {
        return (-4);
    }
    connection = &channel_data_0c8a73c0[socket];
    if (what & ~(1 | 2 | 4)) {
        return (-13);
    }
    if (connection->state == TCPS_LISTEN) {
        if (what & 4) {
            connection->accept_req = 0;
        }
    } else {
        if (what & 1) {
            connection->write_request = 0;
        }
        if (what & 2) {
            connection->read_request = 0;
        }
    }
    return 0;
}

int channel_check_open(int socket)
{
    if (socket >= access_channel_count || socket < 0 ||
        channel_data_0c8a73c0[socket].in_use != 1) {
        return (-4);
    }
    return 0;
}
