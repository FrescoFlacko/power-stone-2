/* @unit 0c185560-0c185940 @fill 00:00:0900 -extra=a=800 */
typedef struct { short id, handle, a, b, c, d, e; char pad14[32]; short f2e, f30, f32; } Descriptor;
extern Descriptor network_socket_channels[10];

short network_descriptor_index_by_id(short id) {
    short i;
    for (i = 0; i < 10; i++)
        if ((*(Descriptor *)((char *)network_socket_channels + (short)(i * 52))).id == id)
        return i;
    return -1;
}

short network_descriptor_index_by_handle(short handle) {
    short i;
    for (i = 0; i < 10; i++)
        if ((*(Descriptor *)((char *)network_socket_channels + (short)(i * 52))).handle == handle)
        return i;
    return -1;
}

int network_descriptor_reset_fields(Descriptor *d) {
    d->id = -1;
    d->handle = -1;
    d->a = 0;
    d->b = 0;
    d->c = 0;
    d->d = 0;
    d->e = 0;
    d->f2e = 0;
    d->f30 = 0;
    d->f32 = 0;
    return 0;
}

typedef struct NetConn {
    short state;
    short id;
    short pending;
    char body[1546];
    struct NetConn *prev;
    struct NetConn *next;
} NetConn;
extern NetConn network_connection_pool[10];
extern NetConn *network_connection_active_head;
extern NetConn *network_connection_active_tail;
extern short network_descriptor_reset_pending;

short network_descriptor_find_available_index(void)
{
    short i;
    if (network_descriptor_reset_pending != 0) {
        for (i = 0; i < 10; i++)
            network_descriptor_reset_fields(&network_socket_channels[i]);
        for (i = 0; i < 10; i++) {
            network_connection_pool[i].state = 0;
            network_connection_pool[i].id = -1;
            network_connection_pool[i].prev = 0;
            network_connection_pool[i].next = 0;
        }
        network_connection_active_head = 0;
        network_connection_active_tail = 0;
        network_descriptor_reset_pending = 0;
    }
    for (i = 0; i < 10; i++)
        if ((*(Descriptor *)((char *)network_socket_channels + (short)(i * 52))).id == -1)
            return i;
    return -1;
}

NetConn *network_connection_find_active_by_id(short id)
{
    NetConn *c;
    for (c = network_connection_active_head; c != 0; c = c->next) {
        if (c->id == id && c->state == 2) {
            if (c->pending == 0) {
                if (c->id == id && c->state == 2)
                    return c;
            } else {
                if (c->id == id && c->state == 2)
                    return c;
            }
        }
    }
    return 0;
}

void network_connection_remove_active_by_id(short id)
{
    NetConn *c = network_connection_active_head;
    while (c != 0) {
        if (c->id == id && c->state == 2) {
            if (c->prev != 0) {
                NetConn *neighbor = c->prev;
                neighbor->next = c->next;
            } else
                network_connection_active_head = c->next;
            if (c->next != 0) {
                NetConn *neighbor = c->next;
                neighbor->prev = c->prev;
            } else
                network_connection_active_tail = c->prev;
            c->state = 0;
            c->id = -1;
        } else {
            c = c->next;
        }
    }
}

void network_connection_unlink_entry(NetConn *c)
{
    if (c->prev != 0) {
        NetConn * neighbor = c->prev;
        neighbor->next = c->next;
    } else
        network_connection_active_head = c->next;
    if (c->next != 0) {
        NetConn * neighbor = c->next;
        neighbor->prev = c->prev;
    } else
        network_connection_active_tail = c->prev;
    c->state = 0;
    c->id = -1;
}

NetConn *network_connection_append_unused_slot(short id)
{
    short i;
    NetConn *c;
    for (i = 0; i < 10; i++) {
        if (network_connection_pool[i].state == 0) {
            c = &network_connection_pool[i];
            c->state = 1;
            c->id = id;
            if (network_connection_active_tail == 0) {
                network_connection_active_head = c;
                network_connection_active_tail = c;
                c->prev = 0;
                c->next = 0;
            } else {
                network_connection_active_tail->next = c;
                c->prev = network_connection_active_tail;
                c->next = 0;
                network_connection_active_tail = c;
            }
            return c;
        }
    }
    return 0;
}

NetConn *network_connection_find_pending_by_id(short id)
{
    NetConn *slot = network_connection_active_head;
    while (slot != 0) {
        if (slot->id == id && slot->state == 1)
            return slot;
        slot = slot->next;
    }
    return 0;
}

void network_buffer_zero_bytes(char *dst, int count)
{
    char *p;
    int i;
    p = dst;
    i = 0;
    if (count > i) {
        do {
            i++;
            *p++ = 0;
        } while (i < count);
    }
}

void network_buffer_copy_or_zero_bits(char *dst, const char *src, int bits)
{
    char *p;
    const char *q;
    int i, n;
    if (src == 0) {
        network_buffer_zero_bytes(dst, bits);
        return;
    }
    n = (bits + 7) / (i = 8, i);
    p = dst;
    q = src;
    for (i = 0; i < n; i++) *p++ = *q++;
}
