/* @unit 0c19c19c-0c19c8e4 @fill 00 */
/* Access udp.c (older revision of SA2's sdk/access/udp.c: UDP_Send has no
 * loopback source test): UDP_Init, UDP_Open, UDP_Close, UDP_Send, UDP_Recv,
 * UDP_Chksum, udp_new_port, udp_port_used, UDP_ComeIcmpUnreach,
 * UDP_ApiGetaddr and UDP_SetASR. */
typedef struct {
    void *pointer;
    unsigned char type;
    char pad[3];
} AT_Vptr;

typedef struct {
    short len;
    short pad;
    AT_Vptr vptr;
} AT_Buffer;

typedef struct {
    int bufnum;
    int total_len;
    AT_Buffer buffers[1];
} AT_MaxBuffs;

typedef struct {
    unsigned short sport;
    unsigned short dport;
    unsigned short len;
    unsigned short sum;
} UdpHeader;

typedef struct {
    unsigned int src;
    unsigned int dst;
    unsigned char zero;
    unsigned char proto;
    unsigned short len;
} TcpPseudo;

typedef struct {
    void *rt;
    int pad04;
} RtCache;

typedef struct {
    RtCache route;
    short in_use;
    unsigned char reserved;
    char raw;
    UdpHeader hdr;
    unsigned char has_faddr;
    unsigned char has_fport;
    char pad16[2];
    unsigned int faddr;
    short options_size;
    char pad1e[2];
    void *options;
    void *receiver;
    int asr;
    char svctype;
    char df_flag;
    char ttl;
    char pad2f;
} Ucb;

typedef struct {
    unsigned int addr;
    unsigned short local_port;
    unsigned short peer_port;
} SockAddr;

extern Ucb *access_udp_ucbs;
extern unsigned char access_udp_socket_count;
extern unsigned short udp_port_num;

int runtime_zero_query(void);
void access_os_inc_vptr(AT_Vptr *pointer, int amount);
void *access_ip_route_search(unsigned int destination);
unsigned short access_os_htons(unsigned short value);
void access_os_set_vptr_local(AT_Vptr *pointer, void *local);
unsigned int access_ip_get_myaddr_route(void *route);
int net_ipv4_send_datagram(AT_MaxBuffs *packet, unsigned int destination, int raw, int ttl,
                 int service, int dont_fragment, int options_size, void *options,
                 int protocol, int flags);
void *access_os_get_vptr_local(AT_Vptr *pointer);
void access_os_vmemcpy(AT_Vptr *destination, AT_Vptr *source, unsigned short size);
void *memcpy(void *, const void *, unsigned int);
int net_packet_deliver_counted(AT_MaxBuffs *packet, unsigned int src, unsigned short port,
                               void *receiver, int socket);
int net_iface_match_address_mask(unsigned int address, int ifno);
unsigned int access_os_checksum_buffs(unsigned int sum, AT_MaxBuffs *buffers, int reverse);
unsigned int sync_get_scaled_count(void);
void access_ip_free_route(RtCache *route);
void network_socket_event_notify(int socket, int asr, int protocol, int event);

unsigned short access_udp_new_port(void);
int access_udp_port_used(unsigned short port);
unsigned short access_udp_checksum(TcpPseudo *pseudo, AT_MaxBuffs *buffers, int reverse);

int access_udp_init(void)
{
    int index;
    Ucb *control;

    for (index = 0; index < access_udp_socket_count; index++) {
        control = &access_udp_ucbs[index];
        control->in_use = 0;
    }
    udp_port_num = 0;
    return 0;
}

int access_udp_open(unsigned int destination, unsigned short peer_port, unsigned short local_port,
                 char raw, unsigned char ttl, unsigned char service, unsigned char dont_fragment,
                 short options_size, void *options, int asr, void *receiver)
{
    Ucb *entry;
    Ucb *slot;
    Ucb *control;
    int found;
    int free_index;
    int index;

    found = 0;
    slot = 0;
    for (index = 0; index < access_udp_socket_count; index++) {
        entry = &access_udp_ucbs[index];
        if (entry->in_use == 0) {
            if (found == 0) {
                slot = entry;
                free_index = index;
                found = 1;
            }
        } else if (local_port && entry->hdr.sport == local_port) {
            return -3;
        }
    }
    if (slot != 0) {
        control = &access_udp_ucbs[free_index];
        control->in_use = 1;
        control->reserved = 0;
        control->raw = raw;
        if (local_port != 0) {
            control->hdr.sport = local_port;
        } else {
            control->hdr.sport = access_udp_new_port();
        }
        if (destination != 0) {
            control->has_faddr = 1;
            control->faddr = destination;
        } else {
            control->has_faddr = 0;
            control->faddr = destination;
        }
        if (peer_port != 0) {
            control->has_fport = 1;
            control->hdr.dport = peer_port;
        } else {
            control->has_fport = 0;
            control->hdr.dport = peer_port;
        }
        control->options_size = options_size;
        control->options = options;
        control->receiver = receiver;
        control->asr = asr;
        control->ttl = ttl;
        control->svctype = service;
        control->df_flag = dont_fragment;
        control->route.rt = 0;
        return free_index;
    }
    return -2;
}

int access_udp_close(int socket)
{
    Ucb *control;

    if (socket >= access_udp_socket_count || socket < 0 ||
        access_udp_ucbs[socket].in_use == 0) {
        return -4;
    }
    control = &access_udp_ucbs[socket];
    access_ip_free_route(&control->route);
    network_socket_event_notify(socket, control->asr, 2, 255);
    control->in_use = 0;
    return 0;
}

int access_udp_send(AT_MaxBuffs *packet, unsigned int destination, unsigned short port,
                 int socket)
{
    Ucb *control;
    void *route;
    unsigned int dst;
    TcpPseudo pseudo;
    unsigned short sum;
    unsigned char *p;
    int n;

    if (runtime_zero_query() == -1) {
        return -1;
    }
    control = &access_udp_ucbs[socket];
    if (control->raw) {
        packet->total_len -= 42;
        packet->buffers[packet->bufnum - 1].len -= 42;
        access_os_inc_vptr(&packet->buffers[packet->bufnum - 1].vptr, 42);
    }
    if (socket >= access_udp_socket_count || socket < 0 ||
        access_udp_ucbs[socket].in_use == 0) {
        return -1;
    }
    control = &access_udp_ucbs[socket];
    if (control->has_faddr == 0) {
        control->faddr = destination;
    }
    dst = control->faddr;
    if (control->has_fport == 0) {
        control->hdr.dport = port;
    }
    if ((route = access_ip_route_search(dst)) == 0) {
        return -1;
    }
    control->hdr.len = access_os_htons(packet->total_len + sizeof(UdpHeader));
    n = packet->bufnum;
    packet->buffers[n].len = sizeof(UdpHeader);
    packet->total_len += sizeof(UdpHeader);
    access_os_set_vptr_local(&packet->buffers[n].vptr, &control->hdr);
    packet->bufnum++;
    pseudo.src = access_ip_get_myaddr_route(route);
    pseudo.dst = dst;
    pseudo.zero = 0;
    pseudo.proto = 17;
    pseudo.len = access_os_htons(packet->total_len);
    control->hdr.sum = 0;
    p = (unsigned char *)&control->hdr.sum;
    sum = access_udp_checksum(&pseudo, packet, 1);
    *p = sum >> 8;
    p++;
    *p = sum;
    if (net_ipv4_send_datagram(packet, dst, control->raw, control->ttl, control->svctype,
                     control->df_flag, 0, 0, 17, 0)) {
        return -1;
    }
    return 0;
}

int access_udp_receive(AT_MaxBuffs *packet, unsigned short ip_header_size, unsigned int src,
                 unsigned int dst)
{
    UdpHeader hdr;
    TcpPseudo pseudo;
    AT_Vptr local;
    AT_Vptr saved;
    UdpHeader *header;
    Ucb *control;
    int index;

    packet->total_len -= ip_header_size;
    packet->buffers[0].len -= ip_header_size;
    memcpy(&saved, &packet->buffers[0].vptr, sizeof(AT_Vptr));
    access_os_inc_vptr(&packet->buffers[0].vptr, ip_header_size);
    if ((char)packet->buffers[0].vptr.type == 1) {
        header = access_os_get_vptr_local(&packet->buffers[0].vptr);
    } else {
        access_os_set_vptr_local(&local, &hdr);
        access_os_vmemcpy(&local, &packet->buffers[0].vptr, sizeof(UdpHeader));
        header = &hdr;
    }
    if (header->sum != 0) {
        pseudo.src = src;
        pseudo.dst = dst;
        pseudo.zero = 0;
        pseudo.proto = 17;
        pseudo.len = access_os_htons(packet->total_len);
        if (access_udp_checksum(&pseudo, packet, 0) != 0) {
            return -1;
        }
    }
    for (index = 0; index < access_udp_socket_count; index++) {
        control = &access_udp_ucbs[index];
        if (control->in_use != 0 && control->hdr.sport == header->dport &&
            (control->has_faddr == 0 || control->faddr == src) &&
            (control->has_fport == 0 || control->hdr.dport == header->sport)) {
            if (control->raw) {
                packet->total_len += ip_header_size;
                packet->buffers[0].len += ip_header_size;
                memcpy(&packet->buffers[0].vptr, &saved, sizeof(AT_Vptr));
            } else {
                packet->total_len -= sizeof(UdpHeader);
                packet->buffers[0].len -= sizeof(UdpHeader);
                access_os_inc_vptr(&packet->buffers[0].vptr, sizeof(UdpHeader));
            }
            if (net_packet_deliver_counted(packet, src, header->sport, control->receiver,
                                           index)) {
                return -1;
            }
            return 0;
        }
    }
    if (net_iface_match_address_mask(dst, 0) == 1) {
        return 0;
    }
    return -2;
}

unsigned short access_udp_checksum(TcpPseudo *pseudo, AT_MaxBuffs *buffers, int reverse)
{
    unsigned int sum;
    unsigned char *p;
    int n;
    unsigned short w;

    sum = 0;
    if (pseudo != 0) {
        p = (unsigned char *)pseudo;

        for (n = 0; n < (int)(sizeof(TcpPseudo) / 2); n++) {
            w = (p[0] << 8) + p[1];
            sum += w;
            p += 2;
        }
    }
    sum = access_os_checksum_buffs(sum, buffers, reverse);
    sum = (sum >> 16) + (sum & 0xffff);
    sum += sum >> 16;
    return ~sum;
}

unsigned short access_udp_new_port(void)
{
    if (udp_port_num == 0) {
        udp_port_num = (sync_get_scaled_count() & (0x400 - 1)) | 0x400;
    }
    while (access_udp_port_used(access_os_htons(++udp_port_num)) == 1) {
        if (udp_port_num >= 0x7ff) {
            udp_port_num = 0x400;
        }
    }
    return access_os_htons(udp_port_num);
}

int access_udp_port_used(unsigned short port)
{
    Ucb *control;
    int index;

    for (index = 0; index < access_udp_socket_count; index++) {
        control = &access_udp_ucbs[index];
        if (control->in_use && port == control->hdr.sport) {
            return 1;
        }
    }
    return 0;
}

int access_udp_icmp_unreachable(unsigned short port, unsigned int address, unsigned char code)
{
    Ucb *control;
    int index;

    for (index = 0; index < access_udp_socket_count; index++) {
        control = &access_udp_ucbs[index];
        if (control->in_use == 0) {
            continue;
        }
        if (control->has_faddr && address == control->faddr) {
            if (control->has_fport != 0) {
                if (port == control->hdr.dport) {
                    if (code == 3 || code == 0) {
                        network_socket_event_notify(index, control->asr, 2, 129);
                    }
                }
            } else if (code == 1 || code == 2) {
                network_socket_event_notify(index, control->asr, 2, 128);
            }
        }
    }
    return 0;
}

int access_udp_get_address(int socket, SockAddr *address)
{
    Ucb *control;

    if (socket >= access_udp_socket_count || socket < 0 ||
        access_udp_ucbs[socket].in_use == 0) {
        return -4;
    }
    control = &access_udp_ucbs[socket];
    address->addr = control->has_faddr ? control->faddr : 0;
    address->local_port = control->hdr.sport;
    address->peer_port = control->has_fport ? control->hdr.dport : 0;
    return 0;
}

int access_udp_set_asr(int socket, int asr)
{
    if (socket >= access_udp_socket_count || socket < 0 ||
        access_udp_ucbs[socket].in_use == 0) {
        return -4;
    }
    access_udp_ucbs[socket].asr = asr;
    return 0;
}
