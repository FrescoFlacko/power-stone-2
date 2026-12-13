/* @unit 0c184ddc-0c185498 @fill 00 */
typedef struct {
    short in_use;
    unsigned short endpoint;
    int state;
    int host;
    short port;
    unsigned char buffer[0x810 - 14];
    int size, read_offset;
    char reserved[0xc18 - 0x818];
    int head, tail, generation;
} Endpoint;

typedef struct {
    short endpoint;
    char reserved[6];
    short pending;
    char pad[2];
    int host;
    short port;
    char pad2[2];
    unsigned char *buffer;
} Notification;

typedef struct {
    int host;
    short port, flags;
    char reserved[16];
    int (*notify)(int, Notification *);
} OpenRequest;

typedef struct {
    short endpoint;
} CloseRequest;

typedef struct {
    short endpoint;
    int server;
    short port;
    unsigned char count;
    short length;
    void *data;
} SendPacket;

extern int network_vs_get_tick_count(void);
extern int net_service_open_channel(OpenRequest *);
extern void *memset(void *, int, unsigned int);
extern int net_channel_dispatch_close(short *);
extern int net_service_send_batch(SendPacket *);
extern unsigned char dns_resolver_endpoints[];
extern int dns_preferred_server;
extern unsigned char dns_outgoing_packet[2048];
extern char dns_default_domain[1024];
extern unsigned int dns_server_addresses[2];
extern int dns_server_count;
extern int dns_retry_delay_ms[];
extern char *strcpy(char *, const char *);
extern void *memcpy(void *, const void *, unsigned int);
#define endpoint_at(index) ((Endpoint *)(dns_resolver_endpoints + (short)((short)(index) * (short)sizeof(Endpoint))))

int net_udp_clear_endpoint_table(void)
{
    return network_vs_get_tick_count() * 16;
}

void *net_udp_find_endpoint_by_id(unsigned short endpoint)
{
    int i;
    Endpoint *slot;
    for (i = 0; i < 8; i++) {
        slot = endpoint_at(i);
        if (slot->in_use && slot->endpoint == endpoint)
            break;
    }
    if (i == 8)
        return 0;
    return endpoint_at(i);
}

int net_udp_alloc_endpoint_slot(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (!endpoint_at(i)->in_use)
            break;
    }
    if (i == 8)
        return -1;
    endpoint_at(i)->in_use = 1;
    return i;
}

void net_udp_release_endpoint_slot(int slot)
{
    endpoint_at(slot)->in_use = 0;
}

int net_udp_endpoint_notify_cb(int event, Notification *notification)
{
    Endpoint *slot;
    slot = (Endpoint *)net_udp_find_endpoint_by_id(notification->endpoint);
    if (slot == 0)
        return 1;
    if (event == 0) {
        if (slot->state != 1 ||
            (slot->host && slot->host != notification->host) ||
            (slot->port && slot->port != notification->port))
            return 1;
        else {
            notification->buffer = slot->buffer;
            return 0;
        }
    } else {
        slot->state = 2;
        slot->size = notification->pending;
        return 0;
    }
}

int net_udp_open_endpoint(int host, short port, short flags)
{
    OpenRequest request;
    Endpoint *slot;
    int endpoint, i;

    memset(&request, 0, sizeof(request));
    request.host = host;
    request.port = port;
    request.flags = flags;
    request.notify = net_udp_endpoint_notify_cb;
    endpoint = net_service_open_channel(&request);
    if (endpoint & 0x8000)
        return -1;
    i = net_udp_alloc_endpoint_slot();
    if (i == -1)
        return -1;
    slot = endpoint_at(i);
    slot->endpoint = endpoint;
    slot->state = 0;
    slot->host = host;
    slot->port = port;
    slot->read_offset = 0;
    slot->head = 0;
    slot->tail = 0;
    slot->generation = dns_preferred_server;
    return i;
}

void net_udp_close_endpoint(int slot)
{
    CloseRequest req;
    req.endpoint = endpoint_at(slot)->endpoint;
    net_channel_dispatch_close(&req.endpoint);
    net_udp_release_endpoint_slot(slot);
}

int net_udp_send_packet(int slot, int server, short port, void *data, short length)
{
    SendPacket packet;
    Endpoint *record = endpoint_at(slot);
    packet.endpoint = record->endpoint;
    packet.server = server;
    packet.port = port;
    packet.count = 1;
    packet.length = length;
    packet.data = data;
    slot = net_service_send_batch(&packet);
    return slot == 0;
}

int net_dns_encode_label(unsigned char **output, const unsigned char **input)
{
    unsigned char *out = *output + 1;
    const unsigned char *in = *input;
    int count = 0;
    int ret;

    for (;;) {
        int c = *in;
        if (c == 0) {
            ret = 0;
            break;
        }
        if (c == '.') {
            ++in;
            ret = 1;
            if (count == 0) {
                *out++ = '.';
                count = 1;
            }
            break;
        }
        *out = c;
        ++in;
        ++out;
        ++count;
    }
    if (count)
        **output = count;
    *input = in;
    *output = out;
    return ret;
}

#define PUT16(cursor, value) \
    (*(cursor)++ = ((value) & 0xff00) >> 8, *(cursor)++ = (value) & 0xff)
#define GET16(value, cursor) \
    ((value) = *(cursor)++ << 8, (value) |= *(cursor)++)

unsigned char *net_dns_skip_name(unsigned char *name)
{
    while (*name) {
        if ((*name & 0xc0) == 0xc0)
            return name + 2;
        name += *name + 1;
    }
    return name + 1;
}

int net_dns_send_query(int index, int server, int timeout)
{
    Endpoint *ticket = endpoint_at(index);
    unsigned char *to = dns_outgoing_packet;
    const unsigned char *from;
    int suffix;
    memset(dns_outgoing_packet, 0, sizeof(dns_outgoing_packet));
    PUT16(to, ticket->head);
    PUT16(to, 0x100);
    PUT16(to, 1);
    to += 6;
    suffix = 1;
    from = (const unsigned char *)ticket->reserved;
    while (net_dns_encode_label(&to, &from))
        suffix = 0;
    if (suffix) {
        from = (const unsigned char *)dns_default_domain;
        while (net_dns_encode_label(&to, &from))
            ;
    }
    *to++ = 0;
    PUT16(to, 1);
    PUT16(to, 1);
    memset(ticket->buffer, 0, 2048);
    ticket->state = 1;
    ticket->read_offset = net_udp_clear_endpoint_table() + timeout;
    return net_udp_send_packet(index, server, 0x3500, dns_outgoing_packet, to - dns_outgoing_packet);
}

void net_dns_initialize(const char *suffix, unsigned int primary, unsigned int secondary)
{
    int i;
    for (i = 0; i < 8; i++)
        endpoint_at(i)->in_use = 0;
    dns_default_domain[0] = 0;
    if (suffix)
        strcpy(dns_default_domain, suffix);
    dns_server_count = 0;
    if (primary) {
        dns_server_addresses[0] = primary;
        dns_server_count++;
        if (secondary) {
            dns_server_addresses[1] = secondary;
            dns_server_count++;
        }
    }
    dns_preferred_server = 0;
}

void system_noop(void)
{
}

int net_dns_get_ticket(const char *host)
{
    int index;
    Endpoint *ticket;
    index = net_udp_open_endpoint(0, 0x3500, 0);
    if (index == -1)
        return -1;
    ticket = endpoint_at(index);
    strcpy(ticket->reserved, host);
    return index;
}

void net_dns_release_ticket(int ticket)
{
    if (ticket != -1)
        net_udp_close_endpoint(ticket);
}

int net_dns_lookup(int ticket, unsigned char *address)
{
    Endpoint *work;
    unsigned char *read;
    unsigned int id, flags, type, class_id, length;
    int answers, i, n;
    work = endpoint_at(ticket);
    if (work->state != 2) {
        if (work->read_offset < net_udp_clear_endpoint_table()) {
            if (work->tail == 3) {
                if (dns_server_count == 1)
                    return -6;
                work->generation = 1 - work->generation;
                work->tail++;
                return -2;
            } else if (work->tail == 6) {
                return -6;
            }
            if (!net_dns_send_query(ticket, dns_server_addresses[work->generation], dns_retry_delay_ms[work->tail++]))
                return -1;
        } else {
            return -2;
        }
        if (work->state != 2)
            return -2;
        return -2;
    }
    read = work->buffer;
    GET16(id, read);
    GET16(flags, read);
    if (id != (unsigned int)work->head || (flags & 0xf800) != 0x8000) {
        memset(work->buffer, 0, 2048);
        work->state = 1;
        return -2;
    }
    if (flags & 15)
        return -1;
    read += 2;
    GET16(answers, read);
    if (!answers)
        return -1;
    read += 4;
    read = net_dns_skip_name(read);
    read += 4;
    for (i = 0; i < answers; i++) {
        read = net_dns_skip_name(read);
        GET16(type, read);
        GET16(class_id, read);
        read += 4;
        GET16(length, read);
        if (type == 1 && class_id == 1) {
            for (n = 4; n; n--)
                *address++ = *read++;
            dns_preferred_server = work->generation;
            return 0;
        }
        read += length;
    }
    return -1;
}

void net_dns_get_ticket_host(int ticket, char **host)
{
    Endpoint *work;
    work = endpoint_at(ticket);
    *host = work->reserved;
}

unsigned int net_dns_get_address(const char *host)
{
    unsigned int address;
    unsigned char bytes[4];
    int index = net_dns_get_ticket(host);
    int result;
    if (index == -1)
        return -1;
    while ((result = net_dns_lookup(index, bytes)) == -2)
        ;
    if (result == 0)
        memcpy(&address, bytes, 4);
    else
        address = 0;
    net_dns_release_ticket(index);
    return address;
}
