/* @unit 0c197eb4-0c198478 @fill 00 */
typedef unsigned char Uint8;
typedef signed char Sint8;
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
struct net_iface {
    Uint8 kind;
    Uint8 state;
    Uint8 pad2[2];
    Sint32 mtu;
    Uint32 addr;
    Uint32 broadcast;
    Uint32 network;
    Uint32 mask;
    Uint16 htype;
    Uint8 hlen;
    Uint8 pad_1b;
    Uint8 haddr[6];
    Sint8 bcast[6];
    Uint8 pad_28[4];
    void *statistics;
};
extern struct net_iface *network_channel_get_open_slot(Sint32 index);
extern volatile Sint32 access_icmp_mask_request_state;
struct tcp_pseudo {
    Uint32 src;
    Uint32 dst;
    Uint8 zero;
    Uint8 proto;
    Uint16 len;
};
extern Sint32 access_udp_icmp_unreachable(Uint16 port, Uint32 address, Uint8 code);
extern int access_ip_come_icmp_redirect(Uint32 destination, Uint32 gateway, Uint16 flags,
                        Uint32 source);
extern Sint32 net_ipv4_send_datagram(AT_MaxBuffs *buffers, Uint32 destination, Uint8 raw, Uint8 ttl,
               Uint8 service, Uint8 dont_fragment, Uint16 options_size,
               void *options, Uint8 protocol, Sint32 flags);
extern Uint16 access_udp_checksum(struct tcp_pseudo *pseudo, AT_MaxBuffs *buffers,
                  Sint32 reverse);
extern Uint32 ip_addr, netmask, broadcast;
struct udp_hdr {
    Uint16 sport, dport, len, sum;
};
extern AT_MaxBuffs *access_os_alloc_buffs(void);
extern void access_os_free_buffs(AT_MaxBuffs *buffs);
extern Uint32 access_os_htonl(Uint32 value);
extern void *access_os_get_vptr_local(AT_Vptr *pointer);
extern void sync_save_counter_value(void);
extern void sync_restore_counter_value(void);
extern void sync_pump_every_sixteen(Sint32 delay);
extern void access_os_vmemcpy(AT_Vptr *destination, AT_Vptr *source, Uint16 size);
extern void access_os_set_vptr_local(AT_Vptr *pointer, void *address);
extern void access_os_inc_vptr(AT_Vptr *pointer, Sint32 size);
typedef unsigned long size_t;
extern void *memcpy(void *s1, const void *s2, size_t n);
struct icmp_header {
    Uint8 type;
    Uint8 code;
    Uint16 cksum;
    union {
        Uint8 gateway[4];
        Uint32 unused;
        struct {
            Uint16 id;
            Uint16 seq;
        } echo;
    } un;
    Uint32 mask;
};
struct ip_header {
    Uint8 version_ihl;
    Uint8 tos;
    Uint16 length;
    Uint16 ident;
    Uint16 fragment;
    Uint8 ttl;
    Uint8 protocol;
    Uint16 checksum;
    Uint32 src;
    Uint32 dst;
    Uint8 options[4];
};
struct icmp_mask_reply {
    Uint16 id;
    Uint16 seq;
    Uint32 mask;
};
extern struct icmp_mask_reply access_icmp_mask_reply;
int access_icmp_recv(AT_MaxBuffs *buffers, unsigned short offset, unsigned int source);
int access_icmp_send(unsigned char type, unsigned char code, unsigned int destination,
                 AT_MaxBuffs *buffers);
unsigned int access_icmp_network(unsigned int addr);
int access_icmp_get_subnet_mask(unsigned int *mask, unsigned int destination);

int access_icmp_recv(AT_MaxBuffs *buffers, unsigned short offset, unsigned int source)
{
    struct icmp_header *icmp;
    void *data;
    Uint8 header[8];
    AT_MaxBuffs *reply;
    Sint32 i;
    Sint32 j;
    buffers->total_len -= offset;
    buffers->buffers[0].len -= offset;
    access_os_inc_vptr(&buffers->buffers[0].vptr, offset);
    if ((Sint8)buffers->buffers[0].vptr.type == 1) {
        data = access_os_get_vptr_local(&buffers->buffers[0].vptr);
    } else {
        AT_Vptr vp;
        access_os_set_vptr_local(&vp, header);
        access_os_vmemcpy(&vp, &buffers->buffers[0].vptr, 8);
        data = header;
    }
    icmp = data;
    if (access_udp_checksum(0, buffers, 0) != 0) {
    }
    switch (icmp->type) {
    case 0:
        break;
    case 8:
        if ((reply = access_os_alloc_buffs()) == ((void *)0)) {
            return -1;
        }
        reply->bufnum = buffers->bufnum;
        reply->total_len = buffers->total_len;
        for (i = 0, j = buffers->bufnum; i < buffers->bufnum; i++) {
            j--;
            reply->buffers[i].len = buffers->buffers[j].len;
            memcpy(&reply->buffers[i].vptr, &buffers->buffers[j].vptr,
                   sizeof(AT_Vptr));
        }
        if (access_icmp_send(0, 0, source, reply) == -1) {
            access_os_free_buffs(reply);
            return -1;
        }
        access_os_free_buffs(reply);
        return 0;
    case 3: {
        struct ip_header ip;
        struct udp_hdr udp;
        AT_Vptr vp;
        access_os_inc_vptr(&buffers->buffers[0].vptr, 8);
        access_os_set_vptr_local(&vp, &ip);
        access_os_vmemcpy(&vp, &buffers->buffers[0].vptr, 20);
        offset = (ip.version_ihl & 0x0f) * 4;
        access_os_inc_vptr(&buffers->buffers[0].vptr, offset);
        switch (ip.protocol) {
        case 17:
            access_os_set_vptr_local(&vp, &udp);
            access_os_vmemcpy(&vp, &buffers->buffers[0].vptr, sizeof(struct udp_hdr));
            access_udp_icmp_unreachable(udp.dport, ip.dst, icmp->code);
            break;
        case 6:
            break;
        }
        return 0;
    }
    case 4:
        break;
    case 5: {
        struct ip_header ip;
        AT_Vptr vp;
        Uint32 gateway;
        Uint32 host;
        Uint32 net;
        access_os_inc_vptr(&buffers->buffers[0].vptr, 8);
        access_os_set_vptr_local(&vp, &ip);
        access_os_vmemcpy(&vp, &buffers->buffers[0].vptr, 20);
        if (icmp->code == 0 ||
            icmp->code == 2) {
            memcpy(&gateway, icmp->un.gateway, sizeof(gateway));
            net = access_icmp_network(ip.dst);
            access_ip_come_icmp_redirect(net, gateway, 0x02, source);
        } else {
            memcpy(&host, icmp->un.gateway, sizeof(host));
            access_ip_come_icmp_redirect(ip.dst, host, 0x02 | 0x04, source);
        }
        return 0;
    }
    case 14:
        break;
    case 18:
        if (access_icmp_mask_reply.id == 0) {
            access_icmp_mask_reply.seq = icmp->un.echo.seq;
            access_icmp_mask_reply.id = icmp->un.echo.id;
            access_icmp_mask_reply.mask = icmp->mask;
        }
        return 0;
    case 13:
        break;
    case 17:
        break;
    case 11:
        break;
    case 12:
        break;
    default:
        return -1;
    }
    return 0;
}

int access_icmp_send(unsigned char type, unsigned char code, unsigned int destination,
                 AT_MaxBuffs *buffers)
{
    struct icmp_header *icmp;
    Uint8 *p;
    struct icmp_header header;
    AT_Vptr vp;
    Uint8 *mask;
    Uint16 cksum;
    icmp = &header;
    switch (type) {
    case 0:
        if ((Sint8)buffers->buffers[buffers->bufnum - 1].vptr.type ==
            1) {
            icmp = access_os_get_vptr_local(&buffers->buffers[buffers->bufnum - 1].vptr);
        } else {
            access_os_set_vptr_local(&vp, &header);
            access_os_vmemcpy(&vp, &buffers->buffers[buffers->bufnum - 1].vptr,
                       8);
            access_os_inc_vptr(&buffers->buffers[buffers->bufnum - 1].vptr,
                       8);
            buffers->buffers[buffers->bufnum - 1].len -=
                (buffers->buffers[buffers->bufnum].len = 8);
            access_os_set_vptr_local(&buffers->buffers[buffers->bufnum].vptr, &header);
            buffers->bufnum++;
        }
        break;
    case 3:
        header.un.unused = 0;
        access_os_set_vptr_local(&buffers->buffers[buffers->bufnum].vptr, &header);
        buffers->buffers[buffers->bufnum].len = 8;
        buffers->total_len += 8;
        buffers->bufnum++;
        break;
    case 17:
        header.un.echo.id = 0x123;
        header.un.echo.seq = 1;
        mask = (Uint8 *)&header.mask;
        mask[0] = mask[1] = mask[2] = mask[3] = 0;
        access_os_set_vptr_local(&buffers->buffers[buffers->bufnum].vptr, &header);
        buffers->buffers[buffers->bufnum].len = 12;
        buffers->total_len += 12;
        buffers->bufnum++;
        break;
    default:
        return -1;
    }
    icmp->type = type;
    icmp->code = code;
    icmp->cksum = 0;
    p = (Uint8 *)&icmp->cksum;
    cksum = access_udp_checksum(0, buffers, 1);
    *p = cksum >> 8;
    p++;
    *p = cksum;
    if (net_ipv4_send_datagram(buffers, destination, 0, 0, 0, 0, 0, 0, 1, 0) != 0) {
        return -1;
    }
    return 0;
}

unsigned int access_icmp_network(unsigned int addr)
{
    Uint32 host;
    Uint32 local;
    Uint32 net;
    struct net_iface *entry;
    host = access_os_htonl(addr);
    entry = network_channel_get_open_slot(0);
    if (entry == ((void *)0)) {
        return 0;
    }
    local = access_os_htonl(entry->addr);
    if ((((local) & 0x80000000) == 0)) {
        local &= 0xff000000;
    } else if ((((host) & 0xc0000000) == 0x80000000)) {
        local &= 0xffff0000;
    } else if ((((host) & 0xe0000000) == 0xc0000000)) {
        local &= 0xffffff00;
    } else {
        local = 0;
    }
    if ((((host) & 0x80000000) == 0)) {
        net = host & 0xff000000;
    } else if ((((host) & 0xc0000000) == 0x80000000)) {
        net = host & 0xffff0000;
    } else if ((((host) & 0xe0000000) == 0xc0000000)) {
        net = host & 0xffffff00;
    } else {
        return 0;
    }
    if (net == local) {
        host &= entry->mask;
        net = host;
    }
    return access_os_htonl(net);
}

int access_icmp_get_subnet_mask(unsigned int *mask, unsigned int destination)
{
    AT_MaxBuffs packet;
    Sint32 tries;
    access_icmp_mask_reply.id = 0;
    access_icmp_mask_reply.seq = 0;
    access_icmp_mask_reply.mask = 0;
    for (tries = 0; tries < 3; tries++) {
        access_icmp_mask_request_state = -1;
        packet.total_len = 0;
        packet.bufnum = 0;
        access_icmp_send(17, 0, destination, &packet);
        access_icmp_mask_reply.id = 0;
        if (access_icmp_mask_reply.id != 0) {
            *mask = access_icmp_mask_reply.mask;
            return 0;
        }
        sync_restore_counter_value();
        while (access_icmp_mask_request_state == -1) {
            sync_pump_every_sixteen(1);
        }
        sync_save_counter_value();
        if (access_icmp_mask_reply.id == 0x123 && access_icmp_mask_reply.seq == 1) {
            *mask = access_icmp_mask_reply.mask;
            return 0;
        }
    }
    return -1;
}
