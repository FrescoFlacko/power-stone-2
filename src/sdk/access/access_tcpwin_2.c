/* @unit 0c19b9bc-0c19bd58 @fill 00 */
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
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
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
struct tcb;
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
extern Uint16 access_tcp_window_size;
extern void access_os_vmemcpy(AT_Vptr *destination, AT_Vptr *source, Uint16 size);
extern void access_os_inc_vptr(AT_Vptr *pointer, Sint32 size);
extern Sint32 net_service_complete_callback(Sint32 socket, Sint32 request, Uint32 result,
                      Sint32 available);
int access_tcp_put_recv_window(AT_MaxBuffs *bufs, unsigned short offset, struct tcb *connection);

int access_tcp_put_recv_window(AT_MaxBuffs *bufs, unsigned short offset, struct tcb *connection)
{
    AT_Vptr dst;
    AT_Vptr src;
    Uint32 skip;
    Uint32 n;
    int i;
    if (!connection->receive_disabled) {
        skip = 0;
        for (i = 0; i < bufs->bufnum; i++) {
            if ((Uint16)bufs->buffers[i].len > offset) {
                skip = offset;
                break;
            }
            offset -= bufs->buffers[i].len;
        }
        if (i == bufs->bufnum) {
            return 0;
        }
        if (connection->receive_buffer.type) {
            memcpy(&dst, &connection->receive_buffer, sizeof(AT_Vptr));
            while (i < bufs->bufnum) {
            copy_chunk:
                memcpy(&src, &bufs->buffers[i].vptr, sizeof(AT_Vptr));
                if (skip) {
                    access_os_inc_vptr(&src, skip);
                }
                if (connection->receive_size - connection->receive_done >=
                    (Uint32)(bufs->buffers[i].len - skip)) {
                    n = bufs->buffers[i].len - skip;
                    access_os_vmemcpy(&dst, &src, n);
                    connection->receive_done += n;
                    access_os_inc_vptr(&dst, n);
                    skip = 0;
                    i++;
                } else {
                    n = connection->receive_size - connection->receive_done;
                    access_os_vmemcpy(&dst, &src, n);
                    connection->receive_done += n;
                    skip += n;
                }
                if (connection->receive_size ==
                    (Uint32)connection->receive_done) {
                    connection->receive_buffer.type = 0;
                    net_service_complete_callback(connection - channel_data_0c8a73c0,
                                   connection->read_request,
                                   connection->receive_done,
                                   connection->rcv_up - connection->rcv_nxt +
                                       connection->receive_done);
                    if (!connection->receive_buffer.type) {
                        goto buffer_window;
                    }
                    memcpy(&dst, &connection->receive_buffer, sizeof(AT_Vptr));
                    goto next_chunk;
                next_chunk:
                    if (i < bufs->bufnum) {
                        goto copy_chunk;
                    }
                    switch (connection->state) {
                    case TCPS_CLOSE_WAIT:
                    case TCPS_CLOSING:
                    case TCPS_TIME_WAIT:
                    case TCPS_CLOSED:
                    case TCPS_LAST_ACK:
                        connection->receive_buffer.type = 0;
                        net_service_complete_callback(
                            connection - channel_data_0c8a73c0, connection->read_request, 0,
                            connection->rcv_up - connection->rcv_nxt);
                        break;
                    default:
                        break;
                    }
                    return 0;
                }
            }
            connection->receive_buffer.type = 0;
            net_service_complete_callback(connection - channel_data_0c8a73c0, connection->read_request,
                           connection->receive_done,
                           connection->rcv_up - connection->rcv_nxt +
                               connection->receive_done);
            while (connection->receive_buffer.type) {
                switch (connection->state) {
                case TCPS_CLOSE_WAIT:
                case TCPS_CLOSING:
                case TCPS_TIME_WAIT:
                case TCPS_CLOSED:
                case TCPS_LAST_ACK:
                    connection->receive_buffer.type = 0;
                    net_service_complete_callback(connection - channel_data_0c8a73c0,
                                   connection->read_request, 0,
                                   connection->rcv_up - connection->rcv_nxt);
                    break;
                default:
                    break;
                }
                return 0;
            }
            return 0;
        }
    buffer_window:
        memcpy(&dst, &connection->receive_window, sizeof(AT_Vptr));
        access_os_inc_vptr(&dst, connection->receive_tail);
        while (i < bufs->bufnum) {
            memcpy(&src, &bufs->buffers[i].vptr, sizeof(AT_Vptr));
            if (skip) {
                access_os_inc_vptr(&src, skip);
            }
            n = bufs->buffers[i].len - skip;
            if (n > access_tcp_window_size - connection->receive_count) {
                n = access_tcp_window_size - connection->receive_count;
            }
            connection->receive_count += n;
            if (connection->receive_tail + n >= access_tcp_window_size) {
                access_os_vmemcpy(&dst, &src, access_tcp_window_size - connection->receive_tail);
                memcpy(&dst, &connection->receive_window, sizeof(AT_Vptr));
                access_os_inc_vptr(&src, access_tcp_window_size - connection->receive_tail);
                n -= access_tcp_window_size - connection->receive_tail;
                connection->receive_tail = 0;
            }
            if (n > 0) {
                access_os_vmemcpy(&dst, &src, n);
                connection->receive_tail += n;
                access_os_inc_vptr(&dst, n);
            }
            skip = 0;
            i++;
        }
        return 0;
    }
    return -1;
}
