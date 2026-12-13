/* @unit 0c198f00-0c19a2d0 @fill 00 */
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
struct tcp_pseudo {
    Uint32 src;
    Uint32 dst;
    Uint8 zero;
    Uint8 proto;
    Uint16 len;
};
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
extern Sint32 net_iface_match_address_mask(Uint32 address, Sint32 interface_number);
extern Uint16 access_udp_checksum(struct tcp_pseudo *pseudo, AT_MaxBuffs *buffers,
                  Sint32 reverse);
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
extern Sint32 access_tcp_maxidle;
extern Uint32 access_tcp_iss;
extern Sint32 access_tcp_dropsocket;
extern Sint32 access_tcp_nodelack;
extern Uint32 access_tcp_rexmt_thresh;
extern Sint32 net_channel_accept_callback(Sint32 socket, Sint32 request, Sint32 child,
                        Uint32 peer, Uint16 local_port, Uint16 peer_port);
extern void network_socket_event_notify(int socket, Sint32 asr, int protocol, int event);
extern Uint32 access_os_htonl(Uint32 value);
extern Uint16 access_os_htons(Uint16 value);
extern void *access_os_get_vptr_local(AT_Vptr *pointer);
extern void access_os_inc_vptr(AT_Vptr *pointer, Sint32 size);
extern int access_tcp_free_send_window(int len, struct tcb *connection);
extern int access_tcp_put_recv_window(AT_MaxBuffs *bufs, Uint16 offset, struct tcb *connection);
extern int stream_flush_pending_requests(struct tcb *connection);
extern Uint32 stream_ring_free_capacity_for_flags(struct tcb *connection);
extern Uint32 stream_ring_available_space(struct tcb *connection);
extern int stream_get_total_queued_bytes(struct tcb *connection);
extern int stream_get_buffered_bytes(struct tcb *connection);
extern Uint32 stream_get_ring_capacity(struct tcb *connection);
extern int stream_ring_desc_free(struct tcb *connection);
extern int stream_free_ring_buffer(struct tcb *connection);
extern int access_tcp_parse_options(struct tcb *connection, Uint8 *options, int length,
                  struct tcphdr *header);
extern struct tcb *access_tcp_accept_syn_listen(struct tcb *listener, const Uint16 *peer_port,
                              Uint32 faddr);
extern Uint16 access_tcp_default_mss(struct tcb *connection);
extern int access_tcp_tcb_delete(struct tcb *connection);
extern int tcp_send_control_segment(Uint32 dst, Uint16 sport, Uint16 dport, Uint32 seq,
                   Uint32 ack, Uint8 flags);
extern int access_tcp_output(struct tcb *connection);
extern void access_tcp_cancel_all_timers(struct tcb *connection);
extern void access_tcp_drop(struct tcb *connection, int err);
extern int channel_stop(int socket);
extern int channel_abort(int socket);
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
extern Sint32 access_tcp_input_flags;
int access_tcp_recv(AT_MaxBuffs *packet, unsigned short ip_header_length, unsigned int src,
                unsigned int dst);

int access_tcp_recv(AT_MaxBuffs *packet, unsigned short ip_header_length, unsigned int src,
                unsigned int dst)
{
    struct tcb *connection;
    struct tcphdr *header;
    int flags;
    Uint16 payload_length;
    Uint32 sequence;
    Uint16 header_length;
    int option_length;
    int dropped;
    int rst;
    int need_output;
    int syn;
    Uint32 offset;
    Uint8 *segment;
    Uint8 *header_bytes;
    Uint8 *options;
    Uint32 iss;
    int index;
    struct tcb *child;
    int trim;
    int acknowledged;
    register int fin_acknowledged;
    register int send_count;
    Uint16 win;
    Uint32 saved_next;
    register Sint16 delta;
    register Uint16 incr;
    int cwnd;
    Uint16 len;
    struct tcp_pseudo pseudo;
    struct tcphdr decoded;
    need_output = 0;
    iss = 0;
    dropped = 0;
    packet->total_len -= ip_header_length;
    packet->buffers[0].len -= ip_header_length;
    access_os_inc_vptr(&packet->buffers[0].vptr, ip_header_length);
    segment = access_os_get_vptr_local(&packet->buffers[0].vptr);
    header_bytes = (Uint8 *)&decoded;
    memcpy(header_bytes, segment, 2);
    memcpy(header_bytes + 2, segment + 2, 2);
    memcpy(header_bytes + 4, segment + 4, 4);
    memcpy(header_bytes + 8, segment + 8, 4);
    memcpy(header_bytes + 12, segment + 12, 1);
    memcpy(header_bytes + 13, segment + 13, 1);
    memcpy(header_bytes + 14, segment + 14, 2);
    memcpy(header_bytes + 16, segment + 16, 2);
    memcpy(header_bytes + 18, segment + 18, 2);
    header = (struct tcphdr *)header_bytes;
    access_tcp_input_flags = flags = header->th_flags;
    header_length = ((header->th_off) >> 2);
    if ((Uint32)packet->total_len <
        (Uint32)(header_bytes + sizeof(struct tcphdr)) - (Uint32)header_bytes) {
        return -1;
    }
    if (0) {
        header += flags + header_length;
    }
    pseudo.src = src;
    pseudo.dst = dst;
    pseudo.zero = 0;
    pseudo.proto = 6;
    pseudo.len = access_os_htons(packet->total_len);
    if (access_udp_checksum(&pseudo, packet, 0) != 0) {
        return 0;
    }
    option_length = header_length - sizeof(struct tcphdr);
    if (option_length != 0) {
        options = (Uint8 *)access_os_get_vptr_local(&packet->buffers[0].vptr) +
                  sizeof(struct tcphdr);
    } else {
        options = 0;
    }
    if (2.0F && header_length < sizeof(struct tcphdr)) {
        goto drop;
    }
    if ((Uint16)packet->total_len < header_length) {
        return 0;
    }
    memcpy(&sequence, &header->th_seq, sizeof(sequence));
    sequence = access_os_htonl(sequence);
    memcpy(&header->th_seq, &sequence, sizeof(sequence));
    memcpy(&sequence, &header->th_ack, sizeof(sequence));
    sequence = access_os_htonl(sequence);
    memcpy(&header->th_ack, &sequence, sizeof(sequence));
    header->th_win = access_os_htons(header->th_win);
    header->th_urp = access_os_htons(header->th_urp);
    payload_length = packet->total_len - header_length;
findpcb:
    connection = 0;
    for (index = 0; index < access_channel_count; index++) {
        if (channel_data_0c8a73c0[index].in_use == 0) {
            continue;
        }
        if (channel_data_0c8a73c0[index].state != TCPS_LISTEN &&
            channel_data_0c8a73c0[index].faddr == src &&
            channel_data_0c8a73c0[index].t_template.th_dport == header->th_sport &&
            channel_data_0c8a73c0[index].t_template.th_sport == header->th_dport) {
            connection = &channel_data_0c8a73c0[index];
            break;
        }
    }
    if (connection == 0) {
        for (index = 0; index < access_channel_count; index++) {
            if (channel_data_0c8a73c0[index].in_use == 0) {
                continue;
            }
            if (channel_data_0c8a73c0[index].state == TCPS_LISTEN &&
                channel_data_0c8a73c0[index].t_template.th_sport == header->th_dport &&
                (channel_data_0c8a73c0[index].faddr == src ||
                 channel_data_0c8a73c0[index].faddr == 0) &&
                (channel_data_0c8a73c0[index].t_template.th_dport == header->th_sport ||
                 channel_data_0c8a73c0[index].t_template.th_dport == 0)) {
                connection = &channel_data_0c8a73c0[index];
                break;
            }
        }
    }
    rst = flags & 0x04;
    syn = flags & 0x02;
    if (connection == 0) {
        goto dropwithreset;
    }
    if (connection->state == TCPS_CLOSED) {
        if (connection->flags & 0x80) {
            goto drop;
        } else if (connection->shut & 0x04) {
            goto drop;
        }
    }
    if (connection->state != TCPS_LISTEN) {
        connection->t_idle = 0;
        connection->t_timer[2] = connection->keepidle;
    }
    if (options && connection->state != TCPS_LISTEN) {
        access_tcp_parse_options(connection, options, option_length, header);
    }
    connection->rcv_wnd = connection->rcv_adv - connection->rcv_nxt;
    switch (connection->state) {
    case TCPS_LISTEN:
        if (rst) {
            network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                        10);
            goto drop;
        }
        if (flags & 0x10) {
            goto dropwithreset;
        }
        if (!syn) {
            goto drop;
        }
        if (net_iface_match_address_mask(dst, 0) == 1) {
            goto drop;
        }
        if ((child = access_tcp_accept_syn_listen(connection, &header->th_sport, src)) ==
            0) {
            goto drop;
        }
        if (options) {
            access_tcp_parse_options(child, options, option_length, header);
        }
        if (iss) {
            child->iss = iss;
        } else {
            child->iss = access_tcp_iss;
        }
        access_tcp_iss += ((125 * 1024) / 2);
        child->irs = header->th_seq;
        child->snd_una = child->snd_nxt = child->snd_max = child->snd_up =
            child->iss;
        child->rcv_adv = child->rcv_nxt = child->irs + 1;
        child->flags |= 0x01;
        child->state = TCPS_SYN_RECEIVED;
        child->t_timer[2] = 450;
        child->snd_cwnd = stream_ring_free_capacity_for_flags(child);
        access_tcp_dropsocket = 0;
        net_channel_accept_callback(connection - channel_data_0c8a73c0, connection->accept_req,
                         child - channel_data_0c8a73c0, child->faddr,
                         child->t_template.th_sport,
                         child->t_template.th_dport);
        connection = child;
        goto trimthenstep6;
    case TCPS_SYN_SENT:
        if (((flags & 0x10) && connection->iss >= header->th_ack) ||
            header->th_ack > connection->snd_max) {
            network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                        14);
            goto dropwithreset;
        }
        if (rst) {
            network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                        10);
            if (flags & 0x10) {
                access_tcp_drop(connection, 1);
            }
            goto drop;
        }
        if (!syn) {
            goto drop;
        }
        if (flags & 0x10) {
            connection->snd_una = header->th_ack;
            if (connection->snd_nxt < connection->snd_una) {
                connection->snd_nxt = connection->snd_una;
            }
        }
        connection->t_timer[0] = 0;
        connection->irs = header->th_seq;
        connection->rcv_adv = connection->rcv_nxt = connection->irs + 1;
        connection->flags |= 0x01;
        if ((flags & 0x10) && connection->snd_una > connection->iss) {
            network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                        1);
            connection->state = TCPS_ESTABLISHED;
            connection->t_maxseg =
                ((connection->t_maxseg) < (access_tcp_default_mss(connection)) ? (connection->t_maxseg) : (access_tcp_default_mss(connection)));
            if (connection->t_rtt) {
                connection->t_srtt = connection->t_rtt << 3;
                connection->t_rttvar = connection->t_rtt
                                       << (2 - 1);
                connection->t_rxtcur = ((((connection)->t_srtt >> (3 - 2 + 1)) + (connection)->t_rttvar) >> (2 - 1));
                if (connection->t_rxtcur < 2) {
                    connection->t_rxtcur = 2;
                } else if (connection->t_rxtcur > 128) {
                    connection->t_rxtcur = 128;
                }
                connection->t_rtt = 0;
            }
        } else {
            connection->state = TCPS_SYN_RECEIVED;
        }
    trimthenstep6:
        header->th_seq++;
        if (payload_length > connection->rcv_wnd) {
            trim = payload_length - connection->rcv_wnd;
            payload_length = connection->rcv_wnd;
            flags &= ~0x01;
        }
        connection->snd_wl1 = header->th_seq - 1;
        connection->rcv_up = header->th_seq;
        goto step6;
    }
    trim = connection->rcv_nxt - header->th_seq;
    if (trim > 0) {
        if (syn) {
            flags &= ~0x02;
            header->th_seq++;
            if (header->th_urp > 1) {
                header->th_urp--;
            } else {
                flags &= ~0x20;
            }
            trim--;
        }
        if (trim > payload_length ||
            (trim == payload_length && (flags & 0x01) == 0)) {
            if ((flags & 0x01) && trim == payload_length + 1) {
                trim = payload_length;
                flags &= ~0x01;
                connection->flags |= 0x01;
            } else {
                goto dropafterack;
            }
        }
        else {
        }
        dropped += trim;
        header->th_seq += trim;
        payload_length -= trim;
        if (header->th_urp > (Uint16)trim) {
            header->th_urp -= trim;
        } else {
            flags &= ~0x20;
            header->th_urp = 0;
        }
    }
    trim = header->th_seq + payload_length - connection->rcv_nxt -
           connection->rcv_wnd;
    if (trim > 0) {
        if (trim >= payload_length) {
            if ((flags & 0x02) && connection->state == TCPS_TIME_WAIT &&
                header->th_seq > connection->rcv_nxt) {
                iss = connection->rcv_nxt + (125 * 1024);
                network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                            4);
                connection->flags |= 0x80;
                access_tcp_tcb_delete(connection);
                goto findpcb;
            }
            if (connection->rcv_wnd == 0 &&
                header->th_seq == connection->rcv_nxt) {
                connection->flags |= 0x01;
            } else {
                goto dropafterack;
            }
        }
        payload_length -= trim;
        flags &= ~(0x08 | 0x01);
    }
    if (flags & 0x04) {
        network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                    10);
        switch (connection->state) {
        case TCPS_SYN_RECEIVED:
        case TCPS_ESTABLISHED:
        case TCPS_FIN_WAIT_1:
        case TCPS_FIN_WAIT_2:
        case TCPS_CLOSE_WAIT:
            network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                        4);
            access_tcp_drop(connection, 1);
            goto drop;
        case TCPS_CLOSING:
        case TCPS_LAST_ACK:
        case TCPS_TIME_WAIT:
            network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                        4);
            connection->flags |= 0x80;
            access_tcp_tcb_delete(connection);
            goto drop;
        }
    }
    if (flags & 0x02) {
        access_tcp_drop(connection, 2);
        goto dropwithreset;
    }
    if ((flags & 0x10) == 0) {
        goto drop;
    }
    switch (connection->state) {
    case TCPS_SYN_RECEIVED:
        if (connection->snd_una > header->th_ack ||
            header->th_ack > connection->snd_max) {
            goto dropwithreset;
        }
        network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                    1);
        connection->state = TCPS_ESTABLISHED;
        connection->t_maxseg =
            ((connection->t_maxseg) < (access_tcp_default_mss(connection)) ? (connection->t_maxseg) : (access_tcp_default_mss(connection)));
        connection->snd_wl1 = header->th_seq - 1;
    case TCPS_ESTABLISHED:
    case TCPS_FIN_WAIT_1:
    case TCPS_FIN_WAIT_2:
    case TCPS_CLOSE_WAIT:
    case TCPS_CLOSING:
    case TCPS_LAST_ACK:
    case TCPS_TIME_WAIT:
        if (((int)((header->th_ack) - (connection->snd_una)) <= 0)) {
            if (payload_length == 0 && header->th_win == connection->snd_wnd) {
                if (connection->t_timer[0] == 0 ||
                    header->th_ack != connection->snd_una) {
                    connection->t_dupacks = 0;
                } else if (++connection->t_dupacks == (Uint8)access_tcp_rexmt_thresh) {
                    saved_next = connection->snd_nxt;
                    win = ((connection->snd_wnd) < (connection->snd_cwnd) ? (connection->snd_wnd) : (connection->snd_cwnd)) /
                          2 / connection->t_maxseg;
                    if (win < 2) {
                        win = 2;
                    }
                    connection->snd_ssthresh = win * connection->t_maxseg;
                    connection->t_timer[0] = 0;
                    connection->t_rtt = 0;
                    connection->snd_nxt = header->th_ack;
                    connection->snd_cwnd = connection->t_maxseg;
                    access_tcp_output(connection);
                    if (saved_next > connection->snd_nxt) {
                        connection->snd_nxt = saved_next;
                    }
                    goto drop;
                }
            } else {
                connection->t_dupacks = 0;
            }
            break;
        }
        connection->t_dupacks = 0;
        if (header->th_ack > connection->snd_max) {
            goto dropafterack;
        }
        acknowledged = header->th_ack - connection->snd_una;
        if (connection->t_rtt && ((int)((header->th_ack) - (connection->t_rtseq)) > 0)) {
            if (connection->t_srtt != 0) {
                delta = connection->t_rtt - 1 -
                        (connection->t_srtt >> 3);
                if ((connection->t_srtt += delta) <= 0) {
                    connection->t_srtt = 1;
                }
                if (delta < 0) {
                    delta = -delta;
                }
                delta -= connection->t_rttvar >> 2;
                if ((connection->t_rttvar += delta) <= 0) {
                    connection->t_rttvar = 1;
                }
            } else {
                connection->t_srtt = connection->t_rtt << 3;
                connection->t_rttvar = connection->t_rtt
                                       << (2 - 1);
            }
            connection->t_rtt = 0;
            connection->t_rxtshift = 0;
            connection->t_rxtcur = ((((connection)->t_srtt >> (3 - 2 + 1)) + (connection)->t_rttvar) >> (2 - 1));
            if (connection->t_rxtcur < 2) {
                connection->t_rxtcur = 2;
            } else if (connection->t_rxtcur > 128) {
                connection->t_rxtcur = 128;
            }
        }
        if (header->th_ack == connection->snd_max) {
            connection->t_timer[0] = 0;
            need_output = 1;
        } else if (connection->t_timer[1] == 0) {
            connection->t_timer[0] = connection->t_rxtcur;
        }
        incr = connection->t_maxseg;
        if (connection->snd_cwnd > connection->snd_ssthresh) {
            incr = ((incr * incr / connection->snd_cwnd) > (1) ? (incr * incr / connection->snd_cwnd) : (1));
        }
        connection->snd_cwnd = (cwnd = connection->snd_cwnd + incr) < 65535
                                   ? cwnd
                                   : 65535;
        if (acknowledged > stream_get_total_queued_bytes(connection)) {
            send_count = stream_get_total_queued_bytes(connection);
            connection->snd_wnd -= send_count;
            connection->snd_wnd -= acknowledged;
            access_tcp_free_send_window(send_count, connection);
            fin_acknowledged = 1;
        } else {
            access_tcp_free_send_window(acknowledged, connection);
            connection->snd_wnd -= acknowledged;
            fin_acknowledged = 0;
        }
        connection->snd_una = header->th_ack;
        if (connection->snd_nxt < connection->snd_una) {
            connection->snd_nxt = connection->snd_una;
        }
        switch (connection->state) {
        case TCPS_FIN_WAIT_1:
            if (fin_acknowledged) {
                connection->t_timer[3] = access_tcp_maxidle;
                connection->state = TCPS_FIN_WAIT_2;
            }
            break;
        case TCPS_CLOSING:
            if (fin_acknowledged) {
                connection->state = TCPS_TIME_WAIT;
                if (stream_get_total_queued_bytes(connection) == 0) {
                    stream_ring_desc_free(connection);
                }
                if (stream_get_buffered_bytes(connection) == 0) {
                    stream_free_ring_buffer(connection);
                }
                access_tcp_cancel_all_timers(connection);
                connection->t_timer[3] = 2 * 60;
            }
            break;
        case TCPS_LAST_ACK:
            if (fin_acknowledged) {
                network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                            4);
                access_tcp_tcb_delete(connection);
                goto drop;
            }
            break;
        case TCPS_TIME_WAIT:
            connection->t_timer[3] = 2 * 60;
            goto dropafterack;
        }
    }
step6:
    if ((flags & 0x10) && (((int)((connection->snd_wl1) - (header->th_seq)) < 0) ||
                             (connection->snd_wl1 == header->th_seq &&
                              (((int)((connection->snd_wl2) - (header->th_ack)) < 0) ||
                               (connection->snd_wl2 == header->th_ack &&
                                header->th_win > connection->snd_wnd))))) {
        if (payload_length == 0 && connection->snd_wl2 == header->th_ack &&
            header->th_win > connection->snd_wnd) {
        }
        connection->snd_wnd = header->th_win;
        connection->snd_wl1 = header->th_seq;
        connection->snd_wl2 = header->th_ack;
        if (connection->snd_wnd > connection->max_sndwnd) {
            connection->max_sndwnd = connection->snd_wnd;
        }
        need_output = 1;
    }
    if ((flags & 0x20) && header->th_urp &&
        connection->state < TCPS_TIME_WAIT) {
        if (header->th_urp + (Sint32)stream_ring_available_space(connection) > 0x10000) {
            header->th_urp = 0;
            flags &= ~0x20;
            goto dodata;
        }
        if (header->th_seq + header->th_urp > connection->rcv_up) {
            network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3,
                        3);
            connection->rcv_up = header->th_seq + header->th_urp;
        }
    } else if (connection->rcv_nxt != connection->rcv_up) {
        connection->rcv_up = connection->rcv_nxt;
    }
dodata:
    if ((payload_length || (flags & 0x01)) &&
        connection->state < TCPS_TIME_WAIT) {
        if (header->th_seq == connection->rcv_nxt &&
            (connection->state == TCPS_ESTABLISHED ||
             (connection->shut & 0x0c))) {
            connection->rcv_nxt += payload_length;
            flags = access_tcp_input_flags & 0x01;
            offset = header_length + dropped;
            if ((connection->shut & 0x04) == 0) {
                access_tcp_put_recv_window(packet, offset, connection);
            }
        } else {
            flags &= ~0x01;
        }
        if (access_tcp_nodelack == 0) {
            connection->flags |= 0x02;
        } else {
            connection->flags |= 0x01;
        }
        len = (int)stream_get_ring_capacity(connection) -
              (int)(connection->rcv_adv - connection->rcv_nxt);
        if (len > connection->max_rcvd) {
            connection->max_rcvd = len;
        }
    } else {
        flags &= ~0x01;
    }
    if (flags & 0x01) {
        network_socket_event_notify(connection - channel_data_0c8a73c0, connection->asr, 3, 2);
        if (connection->state < TCPS_TIME_WAIT) {
            stream_flush_pending_requests(connection);
            connection->flags |= 0x01;
            connection->rcv_nxt++;
        }
        switch (connection->state) {
        case TCPS_SYN_RECEIVED:
        case TCPS_ESTABLISHED:
            connection->state = TCPS_CLOSE_WAIT;
            break;
        case TCPS_FIN_WAIT_1:
            connection->state = TCPS_CLOSING;
            break;
        case TCPS_FIN_WAIT_2:
            connection->state = TCPS_TIME_WAIT;
            if (stream_get_total_queued_bytes(connection) == 0) {
                stream_ring_desc_free(connection);
            }
            if (stream_get_buffered_bytes(connection) == 0) {
                stream_free_ring_buffer(connection);
            }
            access_tcp_cancel_all_timers(connection);
            connection->t_timer[3] = 2 * 60;
            break;
        case TCPS_TIME_WAIT:
            connection->t_timer[3] = 2 * 60;
            break;
        }
    }
    switch (connection->write_end) {
    case 1:
        connection->shut |= 0x80;
        connection->read_request = 0;
    case 2:
        connection->shut |= 0x0c;
        channel_stop(connection - channel_data_0c8a73c0);
        connection->write_end = 0;
        return 0;
    case 3:
        channel_abort(connection - channel_data_0c8a73c0);
        goto drop;
    }
    switch (connection->read_end) {
    case 1:
        connection->shut |= 0x80;
    case 2:
        connection->shut |= 0x0c;
        connection->read_end = 0;
        if (connection->write_request != 0) {
            break;
        }
        channel_stop(connection - channel_data_0c8a73c0);
        goto drop;
    case 3:
        channel_abort(connection - channel_data_0c8a73c0);
        goto drop;
    }
    if (need_output || (connection->flags & 0x01)) {
        access_tcp_output(connection);
    }
    goto drop;
dropafterack:
    if (flags & 0x04) {
        goto drop;
    }
    connection->flags |= 0x01;
    access_tcp_output(connection);
    goto drop;
dropwithreset:
    if (flags & 0x04) {
        return 0;
    }
    if (net_iface_match_address_mask(dst, 0) == 1) {
        return 0;
    }
    if (flags & 0x10) {
        if (tcp_send_control_segment(src, header->th_dport, header->th_sport,
                           access_os_htonl(header->th_ack), 0, 0x04)) {
            return -1;
        }
    } else {
        if (flags & 0x02) {
            payload_length++;
        }
        offset = header->th_seq + payload_length;
        if (tcp_send_control_segment(src, header->th_dport, header->th_sport, 0,
                           access_os_htonl(offset), 0x04 | 0x10)) {
            return -1;
        }
    }
drop:
    return 0;
}
