/* @unit 0c19b0e8-0c19b6cc @fill 00 */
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
struct sendf_entry {
    AT_Vptr vptr;
    Sint16 len;
    Sint16 acked;
    Sint32 request;
};
int access_tcp_get_send_window(int offset, int len, AT_MaxBuffs *buffs,
                      struct tcb *connection);

int access_tcp_get_send_window(int offset, int len, AT_MaxBuffs *buffs,
                      struct tcb *connection)
{
    if (connection->external_send == 1) {
        struct sendf_entry entry;
        AT_Vptr window;
        AT_Vptr data;
        AT_Vptr local;
        AT_Vptr temp;
        int skip = offset;
        int rest = len;
        int index;
        int count;
        int left;
        int right;
        Sint16 n;
        AT_VptrArray *segment;
        window.type = 1;
        data.type = 1;
        local.type = 1;
        if (len == 0 || connection->send_count == 0) {
            return -1;
        }
        access_os_set_vptr_local(&local, &entry);
        index = connection->send_head;
        memcpy(&window, &connection->send_window, sizeof(AT_Vptr));
        if (index) {
            access_os_inc_vptr(&window, index * sizeof(struct sendf_entry));
        }
        access_os_vmemcpy(&local, &window, sizeof(struct sendf_entry));
        if (skip) {
            while (entry.len <= skip) {
                skip -= entry.len;
                if (index < 8) {
                    index++;
                } else {
                    index = 0;
                }
                memcpy(&window, &connection->send_window, sizeof(AT_Vptr));
                if (index) {
                    access_os_inc_vptr(&window, index * sizeof(struct sendf_entry));
                }
                access_os_vmemcpy(&local, &window, sizeof(struct sendf_entry));
            }
            memcpy(&data, &entry.vptr, sizeof(AT_Vptr));
            entry.len = entry.len - skip;
            access_os_inc_vptr(&data, entry.acked);
            access_os_inc_vptr(&data, skip);
        } else {
            memcpy(&data, &entry.vptr, sizeof(AT_Vptr));
            access_os_inc_vptr(&data, entry.acked);
        }
        offset = buffs->bufnum;
        while (rest) {
            segment = &buffs->buffers[buffs->bufnum];
            if (rest >= entry.len) {
                buffs->total_len += (segment->len = entry.len);
                rest = rest - entry.len;
            } else {
                segment->len = rest;
                buffs->total_len += rest;
                rest = 0;
            }
            memcpy(&segment->vptr, &data, sizeof(AT_Vptr));
            buffs->bufnum++;
            if (rest) {
                if (index < 8) {
                    index++;
                } else {
                    index = 0;
                }
                memcpy(&window, &connection->send_window, sizeof(AT_Vptr));
                if (index) {
                    access_os_inc_vptr(&window, index * sizeof(struct sendf_entry));
                }
                access_os_vmemcpy(&local, &window, sizeof(struct sendf_entry));
                memcpy(&data, &entry.vptr, sizeof(AT_Vptr));
            }
        }
        count = buffs->bufnum - offset;
        for (left = (count - 2) / 2, right = (count + 1) / 2;
             left >= 0 && right < count; left--, right++) {
            memcpy(&temp, &buffs->buffers[right].vptr, sizeof(AT_Vptr));
            memcpy(&buffs->buffers[right].vptr, &buffs->buffers[left].vptr,
                   sizeof(AT_Vptr));
            memcpy(&buffs->buffers[left].vptr, &temp, sizeof(Uint32));
            n = buffs->buffers[right].len;
            buffs->buffers[right].len = buffs->buffers[left].len;
            buffs->buffers[left].len = n;
        }
    } else {
        AT_VptrArray *segment;
        int i;
        Uint16 start = offset;
        int first = -1;
        int out = 0;
        Uint16 pos = connection->send_head + start;
        Uint16 skip;
        int j;
        if (offset >=
            connection->send_count + connection->pending_send.total_len) {
            return -1;
        }
        if (offset < connection->send_count) {
            int bound = access_tcp_window_size;
            if (offset + len <= connection->send_count) {
                if ((Sint32)connection->send_head + offset < bound) {
                    if ((Sint32)connection->send_head + offset + len <= bound) {
                        buffs->bufnum = 1;
                        memcpy(&buffs->buffers[0].vptr,
                               &connection->send_window, sizeof(AT_Vptr));
                        access_os_inc_vptr(&buffs->buffers[0].vptr, pos);
                        buffs->buffers[0].len = len;
                    } else {
                        buffs->bufnum = 2;
                        memcpy(&buffs->buffers[0].vptr,
                               &connection->send_window, sizeof(AT_Vptr));
                        memcpy(&buffs->buffers[1].vptr,
                               &connection->send_window, sizeof(AT_Vptr));
                        access_os_inc_vptr(&buffs->buffers[1].vptr, pos);
                        buffs->buffers[0].len =
                            len - (buffs->buffers[1].len = access_tcp_window_size - pos);
                    }
                } else {
                    buffs->bufnum = 1;
                    memcpy(&buffs->buffers[0].vptr, &connection->send_window,
                           sizeof(AT_Vptr));
                    access_os_inc_vptr(&buffs->buffers[0].vptr, pos - access_tcp_window_size);
                    buffs->buffers[0].len = len;
                }
                buffs->total_len = len;
                goto done;
            }
            len -= connection->send_count - start;
        } else {
            offset -= connection->send_count;
            segment = connection->pending_send.buffers;
            for (i = 0; i < connection->pending_send.bufnum; segment++, i++) {
                if (offset < segment->len) {
                    first = i;
                    skip = offset;
                    buffs->bufnum = 1;
                    memcpy(&buffs->buffers[0].vptr, &segment->vptr,
                           sizeof(AT_Vptr));
                    access_os_inc_vptr(&buffs->buffers[0].vptr, skip);
                    buffs->total_len = len;
                    buffs->buffers[0].len = len;
                    if (offset + len <= segment->len) {
                        buffs->total_len = len;
                        buffs->buffers[0].len = len;
                        goto done;
                    } else {
                        segment->len -= skip;
                        buffs->buffers[0].len = buffs->total_len = segment->len;
                    }
                    i++;
                    while (i < connection->pending_send.bufnum) {
                        for (j = i - first, offset = i - skip - 1; j > 0;
                             j--, offset--) {
                            memcpy(&buffs->buffers[j].vptr,
                                   &buffs->buffers[offset].vptr,
                                   sizeof(AT_Vptr));
                            buffs->buffers[j].len = buffs->buffers[offset].len;
                        }
                        len = len - segment->len;
                        buffs->bufnum++;
                        memcpy(&buffs->buffers[0].vptr, &(++segment)->vptr,
                               sizeof(AT_Vptr));
                        if (len <= segment->len) {
                            buffs->buffers[0].len = len;
                            buffs->total_len += len;
                            goto done;
                        }
                        buffs->buffers[0].len = segment->len;
                        buffs->total_len += segment->len;
                        i++;
                    }
                    buffs->buffers[0].len = buffs->buffers[1].len =
                        buffs->total_len = 0;
                    goto done;
                }
                offset -= segment->len;
            }
            goto done;
        }
        for (segment = &connection->pending_send.buffers[i = 0];
             i < connection->pending_send.bufnum; segment++, i++) {
            if (len <= segment->len) {
                buffs->bufnum = 1;
                memcpy(&buffs->buffers[0].vptr, &segment->vptr,
                       sizeof(AT_Vptr));
                buffs->total_len = len;
                buffs->buffers[0].len = len;
                out = 1;
                break;
            }
            len -= segment->len;
        }
        segment--;
        i--;
        while (i > first) {
            AT_VptrArray *source;
            buffs->bufnum++;
            memcpy(&buffs->buffers[out].vptr, &(source = segment)->vptr,
                   sizeof(AT_Vptr));
            buffs->total_len += (buffs->buffers[out].len = source->len);
            out++;
            segment--;
            i = i - 1;
        }
        segment = &buffs->buffers[out];
        pos = connection->send_head + start;
        if (pos < access_tcp_window_size) {
        window:
            if ((Uint32)(connection->send_head + connection->send_count) <=
                access_tcp_window_size) {
                buffs->bufnum++;
                memcpy(&segment->vptr, &connection->send_window,
                       sizeof(AT_Vptr));
                access_os_inc_vptr(&segment->vptr, pos);
                segment->len = connection->send_count - start;
            } else {
                buffs->bufnum += 2;
                memcpy(&segment->vptr, &connection->send_window,
                       sizeof(AT_Vptr));
                memcpy(&segment[1].vptr, &connection->send_window,
                       sizeof(AT_Vptr));
                access_os_inc_vptr(&segment[1].vptr, pos);
                segment->len = connection->send_count - start -
                               (segment[1].len = access_tcp_window_size - pos);
            }
        } else {
            buffs->bufnum++;
            memcpy(&segment->vptr, &connection->send_window, sizeof(AT_Vptr));
            access_os_inc_vptr(&segment->vptr, pos - access_tcp_window_size);
            segment->len = connection->send_count - start;
        }
        buffs->total_len += connection->send_count - start;
    }
done:
    return 0;
}
