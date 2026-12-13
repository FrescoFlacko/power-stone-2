/* @unit 0c18ede8-0c18ff14 @fill 00 */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* IPv4 header and Access buffer descriptors, as in access_icmp.c. */
typedef struct {
    u8 version_ihl, tos;
    u16 length, ident, fragment;
    u8 ttl, protocol;
    u16 checksum;
    u32 src, dst;
    u8 options[4];
} IpHeader;

typedef struct {
    u32 buff;
    u8 type;
} AT_Vptr;

typedef struct {
    short len;
    AT_Vptr vptr;
} AT_VptrArray;

typedef struct {
    int bufnum, total_len;
    AT_VptrArray buffers[12];
} AT_MaxBuffs;

/* Endpoint slot layout from the canonical net dossier and endpoint reset. */
typedef struct {
    unsigned short state;
    unsigned short reserved;
    unsigned int address;
    int callback;
    unsigned int flags;
    signed char protocol;
} IpListener;

typedef struct OutputPacket OutputPacket;
extern IpListener *net_ipv4_listeners;
extern unsigned char net_ipv4_listener_count;
extern void *network_channel_get_open_slot(int);
extern int network_channel_find_by_id(int);
extern void *memcpy(void *, const void *, unsigned int);
extern unsigned short access_os_htons(unsigned short);
extern void *access_os_alloc_buffs(void);
extern void access_os_set_vptr_local(void *, const void *);
extern void access_os_free_buffs(void *);
extern int access_icmp_recv(void *, unsigned short, unsigned int);
extern int access_tcp_recv(void *, unsigned short, unsigned int, unsigned int);
extern int access_udp_receive(void *, unsigned short, unsigned int, unsigned int);
extern int access_icmp_send(unsigned char, unsigned char, unsigned int, void *);
extern int net_packet_deliver_callback(void *, int, int, int);
int net_inet_checksum_fold(unsigned int, int);
int net_iface_match_address_mask(int, int);
int net_iface_is_loopback_address(int, int);
void *net_ipv4_fragment_receive(void *, short, int, int, signed char, unsigned short, int, short, signed char);
int net_ipv4_fragment_packet_queue(OutputPacket *);

typedef struct {
    u32 dst;
    u32 mask;
    u32 gateway;
    u16 metric;
    u16 flags;
    int refcnt;
    int ifno;
    u8 redirect;
    u8 kind;
} RtEntry;

typedef struct {
    u8 kind;
    u8 state;
    u8 pad2[2];
    int mtu;
    u32 addr;
} NetIface;

typedef struct {
    u8 version_ihl, tos;
    u16 length, ident, fragment;
    u8 ttl, protocol;
    u16 checksum;
    u8 src[4];
    u8 dst[4];
} SendHeader;

extern SendHeader net_ipv4_send_header;
extern unsigned short net_ipv4_ident;
extern RtEntry *access_ip_route_search(u32);
extern void access_os_inc_vptr(AT_Vptr *, int);
extern void access_os_vmemcpy(void *, void *, short);
extern int runtime_zero_query(void);
extern void network_socket_event_notify(int, int, int, int);
extern int net_arp_send_peer_packet(AT_MaxBuffs *, u32, int);
int net_ipv4_send_datagram();

int net_ipv4_listener_open(unsigned int address, unsigned char protocol, int asr, int receiver)
{
    int found = 0;
    int slot;
    int index;

    if (protocol == 6 || protocol == 17) {
        return -3;
    }
    for (index = 0; index < net_ipv4_listener_count; index++) {
        if (net_ipv4_listeners[index].state == 0) {
            slot = index;
            found = 1;
        } else if ((u8)net_ipv4_listeners[index].protocol == protocol &&
                   (net_ipv4_listeners[index].address == address || address == 0 ||
                    net_ipv4_listeners[index].address == 0)) {
            return -3;
        }
    }
    if (found == 1) {
        net_ipv4_listeners[slot].state = 1;
        net_ipv4_listeners[slot].address = address;
        net_ipv4_listeners[slot].protocol = protocol;
        net_ipv4_listeners[slot].callback = receiver;
        net_ipv4_listeners[slot].flags = asr;
        return slot;
    }
    return -2;
}

int net_ipv4_listener_set_flags(int socket, int asr)
{
    if (socket >= net_ipv4_listener_count || socket < 0 ||
        net_ipv4_listeners[socket].state == 0) {
        return -4;
    }
    net_ipv4_listeners[socket].flags = asr;
    return 0;
}

int net_ipv4_listener_close(int socket)
{
    if (socket >= net_ipv4_listener_count || socket < 0 ||
        net_ipv4_listeners[socket].state == 0) {
        return -4;
    }
    network_socket_event_notify(socket, net_ipv4_listeners[socket].flags, 1, 255);
    net_ipv4_listeners[socket].state = 0;
    return 0;
}

int net_ipv4_listener_send(AT_MaxBuffs *packet, short socket, signed char raw, signed char ttl,
                 signed char service, signed char dont_fragment, short options_size, void *options)
{
    if (socket >= net_ipv4_listener_count || socket < 0 ||
        net_ipv4_listeners[socket].state == 0) {
        return -4;
    }
    if (runtime_zero_query() == -1) {
        return -1;
    }
    if (net_ipv4_send_datagram(packet, net_ipv4_listeners[socket].address, raw, ttl, service,
                     dont_fragment, options_size, options,
                     net_ipv4_listeners[socket].protocol, 0)) {
        return -1;
    }
    return 0;
}

int net_ipv4_send_datagram(AT_MaxBuffs *buffers, unsigned int destination, unsigned char raw, unsigned char ttl,
                 unsigned char service, unsigned char dont_fragment, unsigned short options_size,
                 void *options, unsigned char protocol)
{
    short length;
    u8 header_words;
    u16 header_size;
    RtEntry *route;
    NetIface *iface;
    SendHeader *header;
    u32 next_hop;
    int index;
    int segment;

    header_words = 5;
    length = 0;
    if (network_channel_find_by_id(destination) != -1) {
        return -1;
    }
    if (net_iface_is_loopback_address(destination, 0) == 1) {
        return -1;
    }
    if ((route = access_ip_route_search(destination)) == 0) {
        return -1;
    }
    header = &net_ipv4_send_header;
    if ((iface = (NetIface *)network_channel_get_open_slot(route->ifno)) == 0) {
        return -1;
    }
    if (raw == 1) {
        AT_Vptr pointer;
        access_os_inc_vptr(&buffers->buffers[buffers->bufnum - 1].vptr, 14);
        access_os_set_vptr_local(&pointer, header);
        access_os_vmemcpy(&pointer, &buffers->buffers[buffers->bufnum - 1].vptr, 20);
        access_os_inc_vptr(&buffers->buffers[buffers->bufnum - 1].vptr, 20);
        buffers->buffers[buffers->bufnum - 1].len -= 14 + 20;
        buffers->total_len -= 14 + 20;
    }
    header->version_ihl = 4 << 4;
    if (options_size && options != 0) {
        header_words += (u8)(options_size + 3) / 4U;
    }
    header->version_ihl |= header_words;
    if (raw == 0) {
        if (service) {
            header->tos = service;
        } else {
            header->tos = 0;
        }
    }
    if (raw == 0) {
        if (ttl) {
            header->ttl = ttl;
        } else {
            header->ttl = 30;
        }
    }
    for (index = 0; index < buffers->bufnum; index++) {
        length = length + buffers->buffers[index].len;
    }
    if (length == 0) {
        return -1;
    }
    header_size = header_words * 4;
    length += header_size;
    header->length = access_os_htons(length);
    header->protocol = protocol;
    header->ident = access_os_htons(net_ipv4_ident++);
    memcpy(header->dst, &destination, sizeof(header->dst));
    memcpy(header->src, &iface->addr, sizeof(header->src));
    if (iface->addr == route->gateway) {
        next_hop = destination;
    } else {
        next_hop = route->gateway;
    }
    if (length > iface->mtu) {
        int offset;
        int header_bytes;
        int fragment_size;
        int fragment_units;
        AT_MaxBuffs part;
        AT_MaxBuffs *fragment;
        int last;
        if (dont_fragment) {
            return -1;
        }
        header->fragment = 0;
        offset = 0;
        fragment_size = (iface->mtu - (header_words * 4)) / 8;
        header_bytes = header_words * 4;
        fragment_size *= 8;
        fragment_units = fragment_size / 8;
        for (;;) {
            int k;
            int available;
            int count;
            int remaining;
            int advance;
            u16 sum;
            u8 *checksum;
            fragment = &part;
            fragment->bufnum = 0;
            fragment->total_len = 0;
            available = fragment_size;
            index = buffers->bufnum - 1;
            count = 0;
            while (available > 0 && index >= 0) {
                available = available - buffers->buffers[index].len;
                index--;
                count++;
            }
            remaining = fragment_size;
            segment = count - 1;
            k = buffers->bufnum - 1;
            last = 0;
            while (remaining > 0 && segment >= 0) {
                memcpy(&fragment->buffers[segment].vptr,
                       &buffers->buffers[k].vptr, sizeof(AT_Vptr));
                if (buffers->buffers[k].len > remaining) {
                    fragment->buffers[segment].len = remaining;
                    fragment->total_len += remaining;
                    buffers->buffers[k].len -= remaining;
                    buffers->total_len -= remaining;
                    advance = remaining;
                    access_os_inc_vptr(&buffers->buffers[k].vptr, advance);
                    remaining = 0;
                } else {
                    fragment->buffers[segment].len = buffers->buffers[k].len;
                    fragment->total_len += buffers->buffers[k].len;
                    buffers->total_len -= buffers->buffers[k].len;
                    remaining -= buffers->buffers[k].len;
                    if (k == 0) {
                        remaining = buffers->buffers[k].len;
                        last = 1;
                        segment--;
                        k = k - 1;
                    } else {
                        buffers->bufnum--;
                        segment--;
                        k = k - 1;
                    }
                }
                fragment->bufnum++;
            }
            if (last == 1) {
                header->fragment = 0;
            } else {
                header->fragment = access_os_htons(0x2000);
            }
            header->fragment |= access_os_htons(offset);
            length = fragment->total_len + header_bytes;
            header->length = access_os_htons(length);
            header->checksum = 0;
            checksum = (u8 *)&header->checksum;
            sum = net_inet_checksum_fold((unsigned int)header, 10);
            *checksum = sum >> 8;
            checksum++;
            *checksum = sum;
            index = fragment->bufnum;
            access_os_set_vptr_local(&fragment->buffers[index].vptr, header);
            fragment->buffers[index].len = header_size;
            fragment->bufnum++;
            if (net_arp_send_peer_packet(fragment, next_hop, route->ifno)) {
                return -1;
            }
            offset += fragment_units;
            if (last == 1) {
                break;
            }
        }
    } else {
        u16 sum;
        u8 *checksum;
        header->fragment = 0;
        if (dont_fragment) {
            header->fragment = access_os_htons(0x4000);
        }
        for (segment = 0, length = 0; segment < buffers->bufnum; segment = segment + 1) {
            length = length + buffers->buffers[segment].len;
        }
        length += header_size;
        header->length = access_os_htons(length);
        header->checksum = 0;
        checksum = (u8 *)&header->checksum;
        sum = net_inet_checksum_fold((unsigned int)header, 10);
        *checksum = sum >> 8;
        checksum++;
        *checksum = sum;
        index = buffers->bufnum;
        access_os_set_vptr_local(&buffers->buffers[index].vptr, header);
        buffers->buffers[index].len = header_size;
        buffers->bufnum++;
        if (net_arp_send_peer_packet(buffers, next_hop, route->ifno)) {
            return -1;
        }
    }
    return 0;
}

int net_ipv4_receive_datagram(void *data, int unused, short offset, int interface_id)
{
    IpHeader *ip;
    u8 *payload;
    AT_MaxBuffs *packet, *reply;
    IpListener *listener;
    u32 source, destination;
    unsigned short hdrlen, total;
    int header_size, owned, result, i;
    int handled;
    unsigned short frag;

    if (!network_channel_get_open_slot(interface_id))
        return -1;
    ip = (IpHeader *)((u8 *)data + (u16)offset);
    memcpy(&destination, (u8 *)ip + 16, sizeof(destination));
    memcpy(&source, &ip->src, 4);
    hdrlen = (ip->version_ihl & 15) * 4;
    total = access_os_htons(ip->length);
    payload = (u8 *)ip + (u16)hdrlen;
    header_size = (u16)hdrlen;
    if (header_size < 20)
        return -1;
    if ((ip->version_ihl >> 4) != 4)
        return -1;
    if ((u16)net_inet_checksum_fold((unsigned int)ip, header_size >> 1))
        return -1;
    if (total < header_size)
        return -1;
    if (network_channel_find_by_id(destination) == -1 &&
        !net_iface_match_address_mask(destination, interface_id))
        return -1;
    if (net_iface_is_loopback_address(source, interface_id) == 1)
        return -1;

    frag = access_os_htons(ip->fragment);
    if (frag & ~0x4000) {
        signed char more;
        if (frag & 0x4000)
            return -1;
        total -= hdrlen;
        offset += hdrlen;
        if (frag & 0x2000)
            more = 1;
        else
            more = 0;
        frag &= 0x1fff;
        if ((packet = net_ipv4_fragment_receive(data, offset, total, interface_id,
                    ip->ttl, access_os_htons(ip->ident), source, frag, more)) == 0)
            return 0;
        owned = 1;
    } else {
        if ((packet = access_os_alloc_buffs()) == 0)
            return -1;
        packet->bufnum = 1;
        packet->total_len = packet->buffers[0].len = total + offset;
        offset += hdrlen;
        access_os_set_vptr_local(&packet->buffers[0].vptr, data);
        owned = 0;
    }
    switch (ip->protocol) {
    case 1:
        handled = 1;
        if (access_icmp_recv(packet, offset, source)) {
            if (owned == 1)
                net_ipv4_fragment_packet_queue((OutputPacket *)packet);
            access_os_free_buffs(packet);
            return -1;
        }
        if (owned == 1)
            net_ipv4_fragment_packet_queue((OutputPacket *)packet);
        access_os_free_buffs(packet);
        break;
    case 6:
        if (access_tcp_recv(packet, offset, source, destination)) {
            if (owned == 1)
                net_ipv4_fragment_packet_queue((OutputPacket *)packet);
            access_os_free_buffs(packet);
            return -1;
        }
        if (owned == 1)
            net_ipv4_fragment_packet_queue((OutputPacket *)packet);
        access_os_free_buffs(packet);
        return 0;
    case 17:
        if ((result = access_udp_receive(packet, offset, source, destination)) != 0) {
            if (result == -2) {
                if ((reply = access_os_alloc_buffs()) == 0)
                    return -1;
                reply->bufnum = 1;
                reply->total_len = 8;
                reply->buffers[0].len = 8;
                access_os_set_vptr_local(&reply->buffers[0].vptr, payload);
                reply->bufnum++;
                reply->total_len += header_size;
                reply->buffers[1].len = hdrlen;
                access_os_set_vptr_local(&reply->buffers[1].vptr, ip);
                if (access_icmp_send(3, 3, source, reply) == -1) {
                    if (owned == 1)
                        net_ipv4_fragment_packet_queue((OutputPacket *)packet);
                    access_os_free_buffs(packet);
                    access_os_free_buffs(reply);
                    return -1;
                } else {
                    if (owned == 1)
                        net_ipv4_fragment_packet_queue((OutputPacket *)packet);
                    access_os_free_buffs(packet);
                    access_os_free_buffs(reply);
                    return 0;
                }
            }
            if (owned == 1) {
                net_ipv4_fragment_packet_queue((OutputPacket *)packet);
            } else {
            }
            access_os_free_buffs(packet);
            return -1;
        }
        if (owned == 1)
            net_ipv4_fragment_packet_queue((OutputPacket *)packet);
        access_os_free_buffs(packet);
        return 0;
    default:
        handled = 0;
        break;
    }

    for (i = 0; i < net_ipv4_listener_count; ++i) {
        listener = &net_ipv4_listeners[i];
        if (listener->state == 1 && (listener->address == 0 || listener->address == source) &&
            listener->protocol == (signed char)ip->protocol && listener->callback != 0) {
            net_packet_deliver_callback(packet, source, listener->callback, i);
            handled = 1;
        }
    }
    if (handled == 1)
        return 0;
    if ((reply = access_os_alloc_buffs()) == 0)
        return -1;
    reply->bufnum = 1;
    reply->total_len = 8;
    reply->buffers[0].len = 8;
    access_os_set_vptr_local(&reply->buffers[0].vptr, payload);
    ++reply->bufnum;
    reply->total_len += header_size;
    reply->buffers[1].len = hdrlen;
    access_os_set_vptr_local(&reply->buffers[1].vptr, ip);
    if (access_icmp_send(3, 2, source, reply) == -1) {
        if (owned == 1)
            net_ipv4_fragment_packet_queue((OutputPacket *)packet);
        access_os_free_buffs(packet);
        access_os_free_buffs(reply);
        return -1;
    }
    if (owned == 1) {
        net_ipv4_fragment_packet_queue((OutputPacket *)packet);
    } else {
    }
    access_os_free_buffs(packet);
    access_os_free_buffs(reply);
    return -1;
}

/* Sum big-endian 16-bit words and fold the carry into the checksum. */
int net_inet_checksum_fold(unsigned int input, int count)
{
    int remaining;
    register const unsigned char *data;
    unsigned char high;

    remaining = count;
    data = (const unsigned char *)input;
    input = 0;
    if (remaining > 0) {
        do {
            high = data[0];
            input += (unsigned short)((high << 8) + data[1]);
            --remaining;
            data += 2;
        } while (remaining > 0);
    }
    input = (input >> 16) + (unsigned short)input;
    input += input >> 16;
    return ~input;
}


typedef struct { char packet[16]; int in_use; } PacketSlot;
typedef struct { char packet[28]; int in_use; } AssemblySlot;
extern PacketSlot net_ipv4_fragment_nodes[32];
extern AssemblySlot net_ipv4_fragment_assemblies[4];

typedef struct FragmentLink {
    u8 header[8];
    u16 number, length;
    struct FragmentLink *next;
    int in_use;
} FragmentLink;

typedef struct FragmentAssembly {
    int source, destination;
    u16 id, offset;
    u8 age;
    signed char complete;
    char pad14[2];
    struct FragmentAssembly *next;
    FragmentLink *head, *tail;
    int in_use;
} FragmentAssembly;

typedef struct {
    u16 length;
    u16 pad;
    u8 header[8];
} OutputEntry;

struct OutputPacket {
    int count;
    int total_length;
    OutputEntry entries[1];
};

extern FragmentAssembly *net_ipv4_fragment_list, *net_ipv4_fragment_list_tail;
extern volatile int access_icmp_mask_request_state;

extern int access_os_htonl(int);
extern void access_os_vmemcpy(void *, void *, short);
extern int access_os_free_mempool(void *);
extern int access_mp_alloc(void *, unsigned int, int);

void *net_ipv4_fragment_insert(FragmentAssembly *assembly, u8 *data, int offset, int number, short length, signed char defer);
int net_ipv4_fragment_chain_complete(FragmentAssembly *assembly);
void *net_ipv4_frag_find_or_alloc(int a4, int a5, unsigned short a6, signed char a7);
int net_ipv4_fragment_assembly_unlink(int a4, int a5, unsigned short a6);
void *net_fragment_node_alloc(void);
void *net_fragment_assembly_alloc(void);
int net_fragment_node_free(void *a4);
int net_fragment_assembly_free(void *a4);
void net_ipv4_fragment_expire_tick(void);
int net_ipv4_fragment_pools_reset(void);
int net_ipv4_fragment_evict_inactive(FragmentAssembly *keep);

int net_iface_match_address_mask(int a4, int a5)
{
    struct InterfaceAddress { int prefix[2]; int state; unsigned int address; };
    const struct InterfaceAddress *entry;
    if ((entry = (const struct InterfaceAddress *)network_channel_get_open_slot(a5)) == 0)
        return 0;
    if (entry->state == 0 || a4 == -1 || (unsigned int)a4 == entry->address)
        return 1;
    if ((entry->address & 1) == 0 && a4 == 0)
        return 1;
    return 0;
}

int net_iface_is_loopback_address(int a4, int a5)
{
    if (network_channel_get_open_slot(a5) == 0)
        return 0;
    if ((access_os_htonl(a4) & 0xff000000) == 0x7f000000)
        return 1;
    return 0;
}

void *net_ipv4_fragment_receive(void *a4, short a5, int a6, int a7, signed char a8, unsigned short a9, int a10, short a11, signed char a12)
{
    FragmentAssembly *entry;
    void *result;
    for (entry = net_ipv4_fragment_list; entry != 0; entry = entry->next) {
        if (entry->source == a10 && entry->id == a9)
            goto found;
    }
    if ((entry = (FragmentAssembly *)net_ipv4_frag_find_or_alloc(a10, a7, a9, a8)) == 0)
        return 0;
found:
    if ((result = net_ipv4_fragment_insert(entry, (u8 *)a4, a5, a11, (short)a6, a12)) == 0)
        return 0;
    net_ipv4_fragment_assembly_unlink(a10, a7, a9);
    return result;
}

void *net_ipv4_fragment_insert(FragmentAssembly *assembly, u8 *data, int offset, int number, short length, signed char defer)
{
    u8 descriptor[8];
    FragmentLink *fragment, *previous, *next;
    OutputPacket *output;
    int i;
    int ulen;
    FragmentLink *zero;
    if ((u16)number == 0)
        assembly->offset = (u16)offset;
    else
        data += (u16)offset;
    if ((fragment = (FragmentLink *)net_fragment_node_alloc()) == 0) {
        net_ipv4_fragment_evict_inactive(assembly);
        if ((fragment = (FragmentLink *)net_fragment_node_alloc()) == 0)
            return 0;
    }
    fragment->number = (u16)number;
    fragment->length = (u16)length;
    access_os_set_vptr_local(descriptor, data);
    ulen = (u16)length;
    if ((u16)number == 0) {
        if (access_mp_alloc(fragment, (u16)offset + ulen, 2)) {
            net_ipv4_fragment_evict_inactive(assembly);
            if (access_mp_alloc(fragment, (u16)offset + ulen, 2))
                return 0;
        }
        access_os_vmemcpy(fragment, descriptor, (short)(offset + length));
    } else {
        if (access_mp_alloc(fragment, ulen, 2)) {
            net_ipv4_fragment_evict_inactive(assembly);
            if (access_mp_alloc(fragment, ulen, 2))
                return 0;
        }
        access_os_vmemcpy(fragment, descriptor, length);
    }
    fragment->next = zero = 0;
    if (assembly->head == 0) {
        assembly->tail = fragment;
        assembly->head = fragment;
    } else if ((unsigned int)(short)fragment->number > (unsigned int)(short)assembly->tail->number) {
        assembly->tail->next = fragment;
        assembly->tail = fragment;
    } else if ((unsigned int)(short)fragment->number < (unsigned int)(short)assembly->head->number) {
        fragment->next = assembly->head;
        assembly->head = fragment;
    } else {
        previous = assembly->head;
        next = previous->next;
        while (next != 0) {
            if (fragment->number > previous->number && fragment->number < next->number) {
                fragment->next = next;
                previous->next = fragment;
                break;
            }
            if (fragment->number == previous->number) {
                access_os_free_mempool(fragment);
                net_fragment_node_free(fragment);
                break;
            }
            previous = previous->next;
            next = next->next;
        }
    }
    if (assembly->complete == 0) {
        if (defer != 0)
            return 0;
        assembly->complete = 1;
    }
    if (net_ipv4_fragment_chain_complete(assembly) != 0)
        return 0;
    if ((output = access_os_alloc_buffs()) == 0) {
        net_ipv4_fragment_pools_reset();
        return 0;
    }
    output->count = (int)zero;
    output->total_length = (int)zero;
    fragment = assembly->head;
    for (i = (int)zero; fragment != 0; i++) {
        output->count++;
        output->total_length += fragment->length;
        output->entries[i].length = fragment->length;
        memcpy(output->entries[i].header, fragment, 8);
        if (i == 0) {
            output->total_length += assembly->offset;
            output->entries[i].length += assembly->offset;
        }
        previous = fragment;
        fragment = fragment->next;
        net_fragment_node_free(previous);
    }
    return output;
}

int net_ipv4_fragment_chain_complete(FragmentAssembly *assembly)
{
    int offset = 0;
    FragmentLink *fragment = assembly->head;
    while (fragment != 0) {
        if (fragment->number != (unsigned short)offset)
            return -1;
        offset += (int)fragment->length / 8;
        fragment = fragment->next;
    }
    return 0;
}

void *net_ipv4_frag_find_or_alloc(int a4, int a5, unsigned short a6, signed char a7)
{
    FragmentAssembly *entry;
    if ((entry = (FragmentAssembly *)net_fragment_assembly_alloc()) == 0) {
        net_ipv4_fragment_pools_reset();
        if ((entry = (FragmentAssembly *)net_fragment_assembly_alloc()) == 0)
            return 0;
    }
    entry->source = a4;
    entry->id = a6;
    entry->destination = a5;
    entry->complete = 0;
    entry->age = a7;
    if (net_ipv4_fragment_list == 0) {
        entry->next = 0;
        net_ipv4_fragment_list_tail = entry;
        net_ipv4_fragment_list = entry;
    } else {
        entry->next = 0;
        net_ipv4_fragment_list_tail->next = entry;
        net_ipv4_fragment_list_tail = entry;
    }
    entry->tail = 0;
    entry->head = 0;
    return entry;
}

int net_ipv4_fragment_assembly_unlink(int a4, int a5, unsigned short a6)
{
    FragmentAssembly *cur, *prev, *del;
    if ((cur = net_ipv4_fragment_list) == 0)
        return -1;
    del = cur;
    if (cur->source == a4 && cur->destination == a5 && cur->id == a6) {
        if (net_ipv4_fragment_list_tail == del) {
            net_ipv4_fragment_list = net_ipv4_fragment_list_tail = (FragmentAssembly *)0;
        } else {
            net_ipv4_fragment_list = del->next;
        }
        net_fragment_assembly_free(del);
        return 0;
    } else {
        prev = cur;
        for (cur = del->next; cur != 0; cur = cur->next, prev = prev->next) {
            if (cur->source == a4 && cur->destination == a5 && cur->id == a6) {
                del = cur->next;
                net_fragment_assembly_free(del);
                return 0;
            }
        }
    }
    return -1;
}

int net_ipv4_fragment_packet_queue(OutputPacket *pkt)
{
    int i;
    for (i = 0; i < pkt->count; i++) {
        access_os_free_mempool(pkt->entries[i].header);
    }
    return 0;
}

void *net_fragment_node_alloc(void)
{
    int i;
    for (i = 0; i < 32; i++) {
        if (net_ipv4_fragment_nodes[i].in_use == 0) {
            net_ipv4_fragment_nodes[i].in_use = 1;
            return &net_ipv4_fragment_nodes[i];
        }
    }
    return 0;
}

void *net_fragment_assembly_alloc(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (net_ipv4_fragment_assemblies[i].in_use == 0) {
            net_ipv4_fragment_assemblies[i].in_use = 1;
            return &net_ipv4_fragment_assemblies[i];
        }
    }
    return 0;
}

int net_fragment_node_free(void *a4)
{
    int i;
    for (i = 0; i < 32; i++) {
        if ((void *)&net_ipv4_fragment_nodes[i] == a4) {
            net_ipv4_fragment_nodes[i].in_use = 0;
            return 0;
        }
    }
    return -1;
}

int net_fragment_assembly_free(void *a4)
{
    int i;
    for (i = 0; i < 4; i++) {
        if ((void *)&net_ipv4_fragment_assemblies[i] == a4) {
            net_ipv4_fragment_assemblies[i].in_use = 0;
            return 0;
        }
    }
    return -1;
}

void net_ipv4_fragment_expire_tick(void)
{
    FragmentAssembly *cur, *prev, *del;
    FragmentLink *frag, *fdel;
    access_icmp_mask_request_state = 0;
    if (net_ipv4_fragment_list == 0)
        return;
    cur = net_ipv4_fragment_list;
    if (--cur->age == 0) {
        FragmentAssembly *nxt = cur->next;
        del = cur;
        for (frag = del->head; frag != 0; ) {
            fdel = frag;
            frag = frag->next;
            access_os_free_mempool(fdel);
            net_fragment_node_free(fdel);
        }
        net_fragment_assembly_free(del);
        net_ipv4_fragment_list = nxt;
        return;
    }
    for (prev = net_ipv4_fragment_list; cur != 0; ) {
        if (cur->age == 0) {
            del = cur;
            cur = cur->next;
            for (frag = del->head; frag != 0; ) {
                fdel = frag;
                frag = frag->next;
                access_os_free_mempool(fdel);
                net_fragment_node_free(fdel);
            }
            net_fragment_assembly_free(del);
            prev->next = cur;
        } else {
            cur = cur->next;
        }
    }
}

int net_ipv4_fragment_pools_reset(void)
{
    FragmentAssembly *cur, *del;
    FragmentLink *frag, *fdel;
    for (cur = net_ipv4_fragment_list; cur != 0; ) {
        del = cur;
        cur = cur->next;
        for (frag = del->head; frag != 0; ) {
            fdel = frag;
            frag = frag->next;
            access_os_free_mempool(fdel);
            net_fragment_node_free(fdel);
        }
        net_fragment_assembly_free(del);
    }
    net_ipv4_fragment_list = (FragmentAssembly *)0;
    return (int)net_ipv4_fragment_list;
}

int net_ipv4_fragment_evict_inactive(FragmentAssembly *keep)
{
    FragmentAssembly *cur, *del;
    FragmentLink *frag, *fdel;
    if (net_ipv4_fragment_list == 0)
        return -1;
    for (cur = net_ipv4_fragment_list; cur != 0; ) {
        if (cur == keep) {
            net_ipv4_fragment_list = cur;
            cur = cur->next;
        } else {
            for (frag = cur->head; frag != 0; ) {
                fdel = frag;
                frag = frag->next;
                access_os_free_mempool(fdel);
                net_fragment_node_free(fdel);
            }
            del = cur;
            cur = cur->next;
            net_fragment_assembly_free(del);
        }
    }
    net_ipv4_fragment_list->next = (FragmentAssembly *)0;
    return (int)((FragmentAssembly *)0);
}
