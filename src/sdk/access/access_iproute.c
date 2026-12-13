/* @unit 0c198540-0c198bb0 @fill 00 */
typedef struct Entry {
    unsigned int address;
    unsigned int mask;
    char pad8[6];
    unsigned short flags;
    char pad10[9];
    unsigned char state;
    char pad1a[2];
} Entry;
#define ENTRIES ((Entry *)0x0c8a8fdc)


typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
typedef int Sint32;
typedef struct _AT_Vptr {
    Uint32 buff;
    Uint8 type;
} AT_Vptr;
typedef union at_nint32 {
    Uint32 u32;
    Uint8 b[4];
} AT_NINT32;
typedef struct _AT_delrtparam {
    AT_NINT32 dstaddr, gtwayaddr;
} AT_delrtparam;
typedef struct _AT_RouteEntry {
    AT_NINT32 dstaddr, gtwayaddr;
    Uint16 reserve1, reserve2, reserve3;
} AT_RouteEntry;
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
struct route_info {
    Uint32 gateway;
    Uint32 addr;
    Sint32 ifno;
    Uint32 mtu;
};
extern RtEntry access_ip_route_table[32];
extern Uint32 access_ip_addr, access_ip_netmask, broadcast;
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
extern Uint32 access_os_htonl(Uint32 value);
extern void access_os_vmemcpy(AT_Vptr *destination, AT_Vptr *source, Uint16 size);
extern void access_os_set_vptr_local(AT_Vptr *pointer, void *address);
extern void access_os_inc_vptr(AT_Vptr *pointer, Sint32 size);
int access_ip_route_add(unsigned int destination, unsigned int mask, unsigned int gateway, unsigned short metric,
                unsigned char kind, unsigned short flags);
int access_ip_route_del(unsigned int destination, unsigned int mask, unsigned int gateway, unsigned char kind);
void access_ip_free_route(RtCache *route);
unsigned short access_ip_route_list(unsigned short size, AT_Vptr *destination, unsigned char remove);
int access_ip_come_icmp_redirect(unsigned int destination, unsigned int gateway, unsigned short flags,
                        unsigned int source);
RtEntry *access_ip_route_search(unsigned int destination);
RtEntry *access_ip_get_route_entry(unsigned int destination);
unsigned int access_ip_get_myaddr_route(RtEntry *route);
int access_ip_get_route_addr(unsigned int destination, RtCache *route, struct route_info *info);
unsigned int access_ip_set_netmask(unsigned int mask, unsigned int address);
unsigned int access_ip_set_netmask_route(unsigned int destination, unsigned int mask,
                          unsigned int interface_address);
int net_route_lookup_index(unsigned int dst);

int access_ip_route_add(unsigned int destination, unsigned int mask, unsigned int gateway, unsigned short metric,
                unsigned char kind, unsigned short flags)
{
    int index;
    int found;
    RtEntry *rt;
    RtEntry *entry;
    int slot;
    found = 0;
    for (index = 0; index < 32; index++) {
        rt = &access_ip_route_table[index];
        if (rt->dst == destination && (rt->flags & 0x01)) {
            if (destination == 0 && mask == 0 && gateway == 0 &&
                kind == 1) {
                continue;
            }
            goto error;
        }
        if (!found && rt->flags == 0) {
            slot = index;
            entry = &access_ip_route_table[slot];
            found = 1;
        }
    }
    if (found != 1) {
        goto error;
    }
    entry->mask = mask;
    if (kind == 2) {
        entry->flags = flags | 0x01;
        if (flags & 0x04) {
            entry->mask = 0xffffffff;
        }
    } else if (kind == 1) {
        entry->flags = 0x01 | 0x08;
    } else if (kind != 3 && (destination & ~mask) != 0) {
        entry->flags = 0x01 | 0x02 | 0x04 | 0x08;
        entry->mask = 0xffffffff;
    } else {
        entry->flags = 0x01 | 0x02 | 0x08;
    }
    entry->ifno = 0;
    entry->refcnt = 0;
    entry->redirect = 0;
    entry->kind = kind;
    entry->dst = destination;
    entry->metric = metric;
    entry->gateway = gateway;
    return 0;
error:
    return -1;
}

int access_ip_route_del(unsigned int destination, unsigned int mask, unsigned int gateway, unsigned char kind)
{
    int index;
    RtEntry *rt;
    RtEntry *entry;
    int slot;
    for (index = 0; index < 32; index++) {
        rt = &access_ip_route_table[index];
        if (rt->dst == destination && rt->gateway == gateway &&
            ((kind != 1 && rt->kind != 1) ||
             (kind == 1 && rt->kind == 1)) &&
            (rt->flags & 0x01)) {
            slot = index;
            entry = &access_ip_route_table[slot];
            break;
        }
    }
    if (index >= 32) {
        return -1;
    }
    entry->flags = 0;
    return 0;
}

void access_ip_free_route(RtCache *route)
{
    RtEntry *entry;
    entry = route->rt;
    if (entry) {
        entry->refcnt--;
        if (entry->refcnt == 0 && !(entry->flags & 0x01)) {
            entry->flags = 0;
        }
        route->rt = 0;
    }
}

unsigned short access_ip_route_list(unsigned short size, AT_Vptr *destination, unsigned char remove)
{
    AT_RouteEntry route;
    AT_delrtparam deletion;
    AT_Vptr pointer;
    void *record;
    Uint16 record_size;
    int index;
    int count;
    Uint16 rest;
    rest = size;
    if (!remove) {
        record_size = 14;
    } else {
        record_size = sizeof(AT_delrtparam);
    }
    count = 0;
    index = 0;
    while (rest != 0 && rest >= record_size) {
        while (index < 32 &&
               !(access_ip_route_table[index].flags & 0x01)) {
            index++;
        }
        if (index >= 32) {
            break;
        }
        if (!remove) {
            route.dstaddr.u32 = access_ip_route_table[index].dst;
            route.gtwayaddr.u32 = access_ip_route_table[index].gateway;
            route.reserve1 = access_ip_route_table[index].metric;
            route.reserve2 = access_ip_route_table[index].flags;
            route.reserve3 = 1;
            record = &route;
        } else {
            deletion.dstaddr.u32 = access_ip_route_table[index].dst;
            deletion.gtwayaddr.u32 = access_ip_route_table[index].gateway;
            record = &deletion;
        }
        access_os_set_vptr_local(&pointer, record);
        access_os_vmemcpy(destination, &pointer, record_size);
        access_os_inc_vptr(destination, record_size);
        count++;
        index++;
        rest -= record_size;
    }
    return count;
}

int access_ip_come_icmp_redirect(unsigned int destination, unsigned int gateway, unsigned short flags,
                        unsigned int source)
{
    int index;
    RtEntry *entry;
    Uint32 mask;
    mask =
        access_ip_set_netmask_route(destination, access_ip_netmask, access_ip_addr);
    for (index = 0; index < 32; index++) {
        entry = &access_ip_route_table[index];
        if (!(entry->flags & 0x01) || entry->gateway != source) {
            continue;
        }
        entry->redirect = 1;
        if (entry->dst == 0) {
            flags = (flags & 0x04) | 0x02;
            break;
        } else if ((entry->dst & entry->mask) != (destination & entry->mask)) {
            if (!(!(flags & 0x04) &&
                  (entry->dst & mask) == (entry->mask & destination))) {
                continue;
            }
        }
        if ((entry->flags & 0x04) ||
            (!(entry->flags & 0x04) && !(flags & 0x04))) {
            entry->flags = flags | 0x01 | 0x02 | 0x20;
            entry->gateway = gateway;
            return 0;
        }
    }
    flags |= 0x10;
    if (access_ip_route_add(destination, mask, gateway, 1,
                    2, flags)) {
        return -1;
    }
    return 0;
}

RtEntry *access_ip_route_search(unsigned int destination)
{
    int index;
    if ((index = net_route_lookup_index(destination)) == -1) {
        return 0;
    }
    return &access_ip_route_table[index];
}

RtEntry *access_ip_get_route_entry(unsigned int destination)
{
    int index;
    RtEntry *entry;
    for (index = 0; index < 32; index++) {
        entry = &access_ip_route_table[index];
        if ((entry->flags & 0x01) && (entry->flags & 0x08) &&
            entry->dst == destination) {
            return entry;
        }
    }
    return 0;
}

unsigned int access_ip_get_myaddr_route(RtEntry *route)
{
    struct net_iface *ifp;
    if ((ifp = network_channel_get_open_slot(route->ifno)) == 0) {
        return 0;
    }
    return ifp->addr;
}

int access_ip_get_route_addr(unsigned int destination, RtCache *route, struct route_info *info)
{
    int index;
    struct net_iface *ifp;
    Uint32 gateway;
    if (route && route->rt && !route->rt->redirect) {
        if (route->rt->flags & 0x01) {
            if (info) {
                if ((ifp = network_channel_get_open_slot(route->rt->ifno)) == 0) {
                    return -1;
                }
                info->gateway = route->gateway;
                info->addr = ifp->addr;
                info->mtu = ifp->mtu;
                info->ifno = route->rt->ifno;
            }
            return 0;
        }
        access_ip_free_route(route);
    }
    if ((index = net_route_lookup_index(destination)) == -1) {
        return -1;
    }
    if ((ifp = network_channel_get_open_slot(access_ip_route_table[index].ifno)) == 0) {
        return -1;
    }
    if (ifp->addr == access_ip_route_table[index].gateway) {
        gateway = destination;
    } else {
        gateway = access_ip_route_table[index].gateway;
    }
    if (route) {
        route->rt = &access_ip_route_table[index];
        access_ip_route_table[index].refcnt++;
        route->gateway = gateway;
    }
    if (info) {
        info->gateway = gateway;
        info->addr = ifp->addr;
        info->mtu = ifp->mtu;
        info->ifno = access_ip_route_table[index].ifno;
    }
    return 0;
}

unsigned int access_ip_set_netmask(unsigned int mask, unsigned int address)
{
    Uint32 widened;
    Uint32 host;
    widened = access_os_htonl(mask);
    host = access_os_htonl(address);
    if (host == 0) {
        return 0;
    } else if ((((host) & 0x80000000) == 0)) {
        widened |= 0xff000000;
    } else if ((((host) & 0xc0000000) == 0x80000000)) {
        widened |= 0xffff0000;
    } else if ((((host) & 0xe0000000) == 0xc0000000)) {
        widened |= 0xffffff00;
    }
    return access_os_htonl(widened);
}

unsigned int access_ip_set_netmask_route(unsigned int destination, unsigned int mask,
                          unsigned int interface_address)
{
    Uint32 host;
    Uint32 network_mask;
    host = access_os_htonl(destination);
    if ((((host) & 0x80000000) == 0)) {
        network_mask = 0xff000000;
    } else if (!(host & 0x40000000)) {
        network_mask = 0xffff0000;
    } else {
        network_mask = 0xffffff00;
    }
    if ((host & network_mask) == (access_os_htonl(interface_address) & network_mask)) {
        network_mask = access_os_htonl(mask);
    }
    return access_os_htonl(network_mask);
}

int net_route_lookup_index(unsigned int key)
{
    int i;
    int any = key == 0;
    Entry *table = ENTRIES;

    for (i = 0; i < 32; i++) {
        Entry *e = &table[i];
        if ((e->flags & 1) && (e->flags & 8)) {
            if (e->address == (e->mask & key) || key == -1 || any) {
                if (e->state == 1)
                    return i;
            }
        }
    }
    for (i = 0; i < 32; i++) {
        Entry *e = &table[i];
        if ((e->flags & 1) && (e->flags & 4) && e->address == (e->mask & key)) { int r = i; return r; }
    }
    for (i = 0; i < 32; i++) {
        Entry *e = &table[i];
        if ((e->flags & 1) && (e->flags & 2) && e->address == (e->mask & key))
            return i;
    }
    for (i = 0; i < 32; i++) {
        Entry *e = &table[i];
        if ((e->flags & 1) && (e->flags & 2) && e->address == 0)
            return i;
    }
    return -1;
}
