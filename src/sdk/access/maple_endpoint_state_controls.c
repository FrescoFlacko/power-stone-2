/* @unit 0c18ecb4-0c18ede8 @fill 00 */
typedef struct { short state; char pad2[18]; } EndpointSlot;
typedef struct { char pad0[14]; short pending; char pad16[12]; } EndpointQueue;
typedef struct { char pad0[28]; int owner; } EndpointPipe;
typedef struct { char pad0[16]; int handle; } EndpointLink;
typedef struct { char pad0[8]; unsigned int mask; char pad12[8]; unsigned int value; } Endpoint;
extern short net_ipv4_ident;
extern unsigned char net_ipv4_listener_count;
extern EndpointSlot *net_ipv4_listeners;
extern EndpointQueue access_ip_route_table[32];
extern int net_ipv4_fragment_list_tail, net_ipv4_fragment_list;
extern EndpointPipe net_ipv4_fragment_assemblies[4];
extern EndpointLink net_ipv4_fragment_nodes[32];
extern Endpoint *network_channel_get_open_slot(int id);
extern int access_ip_route_add(unsigned int bits, unsigned int value, unsigned int mask, int a, int b, int c);
extern int access_ip_route_del(unsigned int bits, unsigned int value, unsigned int mask, int a);
int maple_endpoint_tables_reset(void);
int maple_endpoint_queues_clear(void);
int maple_endpoint_enable_mask(int id);
int maple_endpoint_disable_mask(int id);

int maple_endpoint_tables_reset(void) {
    int i;
    EndpointQueue *q;
    EndpointPipe *p;
    EndpointLink *l;
    net_ipv4_ident = 1;
    for (i = 0; i < net_ipv4_listener_count; i++)
        net_ipv4_listeners[i].state = 0;
    q = access_ip_route_table;
    do { q->pending = 0; } while ((++q) < (access_ip_route_table + 32));
    net_ipv4_fragment_list_tail = 0;
    net_ipv4_fragment_list = 0;
    p = net_ipv4_fragment_assemblies;
    do { p->owner = 0; } while ((++p) < (net_ipv4_fragment_assemblies + 4));
    l = net_ipv4_fragment_nodes;
    do { l->handle = 0; } while ((++l) < (net_ipv4_fragment_nodes + 32));
    return 0;
}

int maple_endpoint_queues_clear(void) {
    EndpointQueue *q;
    q = access_ip_route_table;
    do { q->pending = 0; } while ((++q) < (access_ip_route_table + 32));
    return 0;
}

int maple_endpoint_enable_mask(int id) {
    Endpoint *e;
    if ((e = network_channel_get_open_slot(id)) == 0)
        return -1;
    if (access_ip_route_add(e->mask & e->value, e->value, e->mask, 0, 1, 0))
        return -1;
    return 0;
}

int maple_endpoint_disable_mask(int id) {
    Endpoint *e;
    if ((e = network_channel_get_open_slot(id)) == 0)
        return -1;
    access_ip_route_del(e->mask & e->value, e->value, e->mask, 1);
    maple_endpoint_queues_clear();
    return 0;
}
