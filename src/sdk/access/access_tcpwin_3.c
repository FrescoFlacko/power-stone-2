/* @unit 0c19b6cc-0c19b9bc @fill 00 */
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
extern void access_os_set_vptr_local(AT_Vptr *pointer, void *address);
extern void access_os_inc_vptr(AT_Vptr *pointer, Sint32 size);
extern Sint32 net_channel_read_callback(Sint32 socket, Sint32 request, Sint32 result);
extern Sint32 net_channel_send_callback(Sint32 socket, Sint32 request, Sint32 result,
                       AT_Vptr *buffer);
struct sendf_entry {
    AT_Vptr vptr;
    Sint16 len;
    Sint16 acked;
    Sint32 request;
};
int access_tcp_free_send_window(int len, struct tcb *connection);

int access_tcp_free_send_window(int len, struct tcb *connection)
{
    if (connection->external_send == 1) {
        struct sendf_entry entry;
        AT_Vptr window;
        AT_Vptr spare;
        AT_Vptr local;
        int rest;
        Uint32 index;
        rest = len;
        window.type = 1;
        spare.type = 1;
        local.type = 1;
        if (len != 0 && connection->send_count != 0) {
            access_os_set_vptr_local(&local, &entry);
            memcpy(&window, &connection->send_window, sizeof(AT_Vptr));
            index = connection->send_head;
            if (index) {
                access_os_inc_vptr(&window, index * sizeof(struct sendf_entry));
            }
            while (access_os_vmemcpy(&local, &window, sizeof(struct sendf_entry)),
                   entry.len <= rest && connection->send_count != 0) {
                connection->send_count--;
                rest -= entry.len;
                connection->pending_send.total_len -= entry.len;
                if (connection->send_head < 8) {
                    connection->send_head++;
                } else {
                    connection->send_head = 0;
                }
                if (connection->send_count == 0) {
                    connection->send_tail = 0;
                    connection->send_head = 0;
                    connection->external_send = 0;
                }
                net_channel_send_callback(connection - channel_data_0c8a73c0, entry.request, 0,
                                &entry.vptr);
                index = connection->send_head;
                memcpy(&window, &connection->send_window, sizeof(AT_Vptr));
                if (index) {
                    access_os_inc_vptr(&window, index * sizeof(struct sendf_entry));
                }
            }
            if (rest == 0 || connection->send_count == 0) {
                return 0;
            }
            connection->pending_send.total_len -= rest;
            entry.len -= rest;
            entry.acked += rest;
            access_os_vmemcpy(&window, &local, sizeof(struct sendf_entry));
        }
    } else {
        AT_VptrArray *segment;
        int i;
        if (len != 0) {
            if (len <= connection->send_count) {
                connection->send_count -= len;
                if (connection->send_head += len,
                    connection->send_head >= access_tcp_window_size) {
                    connection->send_head -= access_tcp_window_size;
                }
            } else {
                len -= connection->send_count;
                connection->send_count = 0;
                connection->send_head = connection->send_tail;
                connection->pending_send.total_len -= len;
                segment = connection->pending_send.buffers;
                for (i = 0; i < connection->pending_send.bufnum && len > 0;
                     segment++, i++) {
                    if (len >= segment->len) {
                        len -= segment->len;
                        segment->len = 0;
                    } else {
                        segment->len -= len;
                        access_os_inc_vptr(&segment->vptr, len);
                        len = 0;
                    }
                }
            }
        }
        if (connection->pending_send.total_len != 0 &&
            connection->pending_send.total_len <=
                access_tcp_window_size - connection->send_count) {
            AT_Vptr window;
            memcpy(&window, &connection->send_window, sizeof(AT_Vptr));
            access_os_inc_vptr(&window, connection->send_tail);
            segment = connection->pending_send.buffers;
            for (i = 0; i < connection->pending_send.bufnum; segment++, i++) {
                if (segment->len > 0) {
                    Uint16 room;
                    Sint16 n;
                    connection->send_count += segment->len;
                    if (segment->len >
                        (room = access_tcp_window_size - connection->send_tail)) {
                        access_os_vmemcpy(&window, &segment->vptr, room);
                        access_os_inc_vptr(&segment->vptr, room);
                        segment->len -= room;
                        connection->pending_send.total_len -= room;
                        connection->send_tail = 0;
                        memcpy(&window, &connection->send_window,
                               sizeof(AT_Vptr));
                    }
                    n = segment->len;
                    access_os_vmemcpy(&window, &segment->vptr, n);
                    connection->send_tail += n;
                    access_os_inc_vptr(&window, n);
                    connection->pending_send.total_len -= n;
                    segment->len = 0;
                }
            }
            if (connection->pending_send.total_len > 0) {
                return 0;
            }
            connection->pending_send.total_len = 0;
            connection->pending_send.bufnum = 0;
        } else if (connection->pending_send.total_len != 0) {
            return 0;
        }
        net_channel_read_callback(connection - channel_data_0c8a73c0, connection->write_request, 0);
        return 0;
    }
    return 0;
}
