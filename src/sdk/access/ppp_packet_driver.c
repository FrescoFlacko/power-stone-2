/* @unit 0c1912dc-0c191c60 @fill 00:00:0900 */
typedef struct { char pad0[76]; char line[1]; } ModemDevice;
typedef struct { char pad0[48]; ModemDevice *device; } ModemChannel;
typedef struct { int words[4]; } ModemDescriptor;
typedef struct {
    char pad0[104];
    ModemChannel channel;
    ModemDescriptor descriptor;
} ModemState;
typedef struct {
    int id;
    ModemState state;
    char pad176[44];
    int dns0;
    int dns1;
    short mtu[4];
    short mru;
    short flags;
    int timeout0;
    int timeout1;
    short retry[4];
    short counter0;
    short counter1;
    short counter2;
    short counter3;
    short counter4;
} ModemContext;
typedef struct { char pad0[36]; unsigned short auth; } LcpOptions;
typedef struct { char pad0[6]; unsigned short type; } AuthRequest;
typedef struct { char pad0[8]; int addr0; int addr1; char pad16[8]; int addr2; int addr3; char pad32[68]; int addr4; int addr5; } AddrOpts;
typedef struct {
    AddrOpts opts; char pad16[8]; int addr2; int addr3;
    char pad32[68]; int addr4; int addr5;
} PppDevice;
typedef struct {
    unsigned char ip[4];
    unsigned char peer[4];
    unsigned char mask[4];
    unsigned char gateway[4];
    unsigned char dns_primary[4];
    unsigned char dns_secondary[4];
    int dns0;
    int dns1;
    int mtu[4];
    int mru;
    short flags;
    int timeout0;
    int timeout1;
    short retry[4];
    short counter0;
    short counter1;
    short counter2;
    short counter3;
    short counter4;
} NetStatus;
typedef struct {
    unsigned char used;
    signed char key;
    char pad2[2];
    unsigned char channel;
    unsigned char data[9];
    unsigned short size;
    int context;
} PacketSlot;
typedef struct {
    short id;
    signed char key[2];
    short version;
    signed char kind[2];
    char flag;
    char pad9;
    char name[1];
} PacketConfig;
typedef struct {
    int version;
    char key;
    char version_byte;
    char kind;
    char pad7;
    char *name;
    char flag;
} PacketInfo;
typedef struct { int pad0; int frames; int pad8; int bytes; int pad16[3]; } PacketStats;
typedef struct { void *buffer; short length; } PacketBuffer;
typedef struct { int link; int parity; int stop; int rate; int flow; int detect; short end; } LinkOptions;

extern ModemContext network_ppp_session;
extern PacketSlot ppp_packet_driver_slots[8];
extern PacketStats packet_driver_statistics;
extern char packet_driver_receive_mode[];
extern PacketBuffer packet_driver_transmit_desc;
extern char packet_driver_transmit_buffer[];
extern short packet_driver_info_version;
extern signed char packet_driver_channel_keys[2];
extern short packet_driver_version;
extern signed char packet_driver_channel_kinds[2];
extern char packet_driver_info_flag;
extern char packet_driver_name[];
extern char ppp_pseudo_mac_addresses[];
extern int access_ppp_session_state;
extern int access_ppp_modem_link_open;
extern char ppp_packet_driver_debug_format[];
extern char ppp_packet_driver_source_file[];

extern void access_debug_trace_noop(int level, const char *format, ...);
extern short network_ppp_serial_status(short status);
extern void network_auth_prepare_noop(void);
extern short network_pp_dolcp_open(void *fsm, AuthRequest *request);
extern short network_pp_lcp_monitor(void *fsm);
extern short ppp_pap_store_credentials(int first, int second, void *fsm);
extern void network_pp_fsm_sendreq(void *fsm);
extern short ppp_pap_wait_result(void *fsm);
extern short network_pp_dochap_user(int first, int second, ModemDescriptor *descriptor);
extern short network_pp_chap_monitor(ModemDescriptor *descriptor);
extern void network_pp_channel_mark_up(ModemChannel *channel);
extern short network_pp_doipcp_compress(short port, ModemDevice *device);
extern short ppp_set_option_word8(ModemDevice *device, int rate);
extern short ppp_set_option_word24(ModemDevice *device, int format);
extern short network_pp_doipcp_dns2_address(ModemDevice *device, int flow);
extern short ppp_set_option_word8_alt(void *line, int timeout);
extern short network_pp_doipcp_remote_dns1_address(void *line, int retries);
extern short network_pp_doipcp_remote_dns2_address(void *line, int delay);
extern short ppp_fsm_reset_then_reopen(ModemChannel *channel);
extern short network_pp_ipcp_monitor(ModemChannel *channel);
extern void network_pp_fsm_down(void *fsm);
extern int network_initialize_main(void);
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern int runtime_memory_compare(const void *a, const void *b, int n);
extern void handshake_store_slot(void);
extern void handshake_jump_slot(void);
extern short network_ppp_send(PacketBuffer *packet);
extern int modem_link_open(LinkOptions *options);
extern int modem_link_read_all(unsigned short size, void *buffer);
extern int modem_link_read_block(unsigned short count, char *buffer, unsigned short *status);
extern int modem_link_query_received(unsigned short *received);

short modem_link_configure_and_open(short link, short parity, short stop, short rate, short flow);
short packet_driver_validate_slot(short slot);
short packet_driver_transmit_ppp(void *frame, short length);

short ppp_packet_driver_init(int unused, short link, short parity, short stop, short rate, short flow)
{
    short result;
    int i;
    access_debug_trace_noop(1, ppp_packet_driver_debug_format, ppp_packet_driver_source_file, 165);
    for (i = 0; i < 8; i++) ppp_packet_driver_slots[i].used = 0;
    result = modem_link_configure_and_open(link, parity, stop, rate, flow);
    network_ppp_serial_status(130);
    return result;
}

short ppp_lcp_open_and_negotiate(AuthRequest *request)
{
    ModemContext *c;
    ModemChannel *lcp;
    LcpOptions *o;
    network_auth_prepare_noop();
    c = &network_ppp_session;
    lcp = (ModemChannel *) c->state.pad0;
    if (network_pp_dolcp_open(lcp, request)) return -17;
    if (network_pp_lcp_monitor(lcp)) return -17;
    if (request->type == 4) {
        o = (LcpOptions *) ((char *) lcp->device + 52);
        if (o->auth == 0xc023) request->type = 128;
        if (o->auth == 0xc223) request->type = 130;
    }
    return 0;
}

short ppp_pap_authenticate(int first, int second)
{
    ModemContext *c = &network_ppp_session;
    ModemChannel *pap = (ModemChannel *) (c->state.pad0 + 52);
    ppp_pap_store_credentials(first, second, pap);
    network_pp_fsm_sendreq(pap);
    if (ppp_pap_wait_result(pap)) return -17;
    network_pp_channel_mark_up(&c->state.channel);
    return 0;
}

short modem_descriptor_setup(int first, int second)
{
    ModemContext *c = &network_ppp_session;
    ModemDescriptor *d = (ModemDescriptor *) (c->state.pad0 + 156);
    network_pp_dochap_user(first, second, d);
    if (network_pp_chap_monitor(d)) return -17;
    network_pp_channel_mark_up(&c->state.channel);
    return 0;
}

short modem_line_configure(short port, int rate, int timeout, int format, int flow, int retries, int delay)
{
    ModemContext *c = &network_ppp_session;
    ModemChannel *ch = &c->state.channel;
    ModemDevice *device = ch->device;
    network_pp_channel_mark_up(ch);
    if (network_pp_doipcp_compress(port, device)
        || ppp_set_option_word8(device, rate)
        || ppp_set_option_word24(device, format)
        || network_pp_doipcp_dns2_address(device, flow)
        || ppp_set_option_word8_alt(device->line, timeout)
        || network_pp_doipcp_remote_dns1_address(device->line, retries)
        || network_pp_doipcp_remote_dns2_address(device->line, delay))
        return -17;
    return 0;
}

short modem_channel_check(void)
{
    ModemContext *c = &network_ppp_session;
    ModemChannel *ch = &c->state.channel;
    if (ppp_fsm_reset_then_reopen(ch)) return -17;
    if (network_pp_ipcp_monitor(ch)) return -17;
    return 0;
}

short ppp_driver_shutdown(void)
{
    ModemContext *c = &network_ppp_session;
    network_pp_fsm_down(&c->state.channel);
    network_pp_fsm_down(c->state.pad0 + 52);
    network_pp_fsm_down(c->state.pad0 + 156);
    network_pp_fsm_down(c->state.pad0);
    *(char *) &c->id = 0;
    network_initialize_main();
    return 0;
}

short packet_driver_query_info(int channel, PacketInfo *info)
{
    info->key = packet_driver_channel_keys[channel];
    info->version_byte = packet_driver_version;
    info->kind = packet_driver_channel_kinds[channel];
    info->name = packet_driver_name;
    info->flag = packet_driver_info_flag;
    info->version = packet_driver_info_version;
    return 0;
}

int packet_driver_register_slot(int key, int version, int channel, const void *data, unsigned int size, int context)
{
    unsigned char copy[20];
    PacketSlot *p;
    short free_slot = -1;
    short i;
    short n;
    if (key != packet_driver_channel_keys[channel]) return -2;
    if (version != packet_driver_version && version != -1) return -3;
    if (channel != 0 && channel != 1) return -4;
    if (size > 8) return -10;
    memcpy(copy, data, size);
    for (i = 0; i < 8; i++) {
        if (ppp_packet_driver_slots[i].used) {
            n = size < ppp_packet_driver_slots[i].size ? size : ppp_packet_driver_slots[i].size;
            if (!runtime_memory_compare(copy, ppp_packet_driver_slots[i].data, n)) return -10;
        } else if (free_slot == -1) {
            free_slot = i;
        }
    }
    if (free_slot == -1) return -1;
    p = &ppp_packet_driver_slots[free_slot];
    p->used++;
    p->channel = channel;
    p->key = key;
    memcpy(p->data, copy, size);
    p->size = size;
    p->context = context;
    return free_slot;
}

short packet_driver_release_slot(int slot)
{
    PacketSlot *p;
    if (packet_driver_validate_slot(slot) == 0) {
        p = &ppp_packet_driver_slots[slot];
        if (p->used) p->used = 0;
    }
    return 0;
}

int packet_driver_send_frame(void *frame, unsigned int length)
{
    PacketStats *s;
    if (length > 1514) return -9;
    s = &packet_driver_statistics;
    s->frames++;
    s->bytes += length;
    if (length < 60) length = 60;
    return packet_driver_transmit_ppp(frame, length);
}

short packet_driver_check_slot(int slot)
{
    if (packet_driver_validate_slot(slot)) return -1;
    return 0;
}

short packet_driver_get_mac_address(int slot, void *address, int *length)
{
    if (packet_driver_validate_slot(slot)) return -1;
    if (*length < 6) return -9;
    memcpy(address, ppp_pseudo_mac_addresses, 6);
    return 0;
}

short packet_driver_check_channel_idle(int slot)
{
    short i;
    short count;
    if (packet_driver_validate_slot(slot)) return -1;
    count = 0;
    for (i = 0; i < 8; i++) {
        if (ppp_packet_driver_slots[slot].used && ppp_packet_driver_slots[slot].channel == 0) count++;
    }
    if (count) return -15;
    return 0;
}

void packet_driver_get_parameters(unsigned char *p)
{
    p[0] = 1;
    p[1] = 9;
    p[2] = 14;
    p[3] = 6;
    *(short *) (p + 4) = 1512;
    *(short *) (p + 6) = 64;
    *(short *) (p + 8) = 9;
    *(short *) (p + 10) = 3;
    *(short *) (p + 12) = 0;
}

int packet_status_minus_eleven(void)
{
    return -11;
}

short packet_driver_validate_slot(short slot)
{
    if (slot >= 8) return -1;
    if (ppp_packet_driver_slots[slot].used == 0) return -1;
    return 0;
}

short packet_driver_set_receive_mode(int slot, int mode)
{
    if (packet_driver_validate_slot(slot)) return -1;
    if (mode < 1 || mode > 6) return -8;
    packet_driver_receive_mode[0] = mode;
    return 0;
}

short packet_driver_get_receive_mode(int slot, int *mode)
{
    if (packet_driver_validate_slot(slot)) return -1;
    *mode = packet_driver_receive_mode[0];
    return 0;
}

short packet_driver_get_statistics(PacketStats *stats)
{
    PacketStats *s = &packet_driver_statistics;
    *stats = *s;
    return 0;
}

short packet_driver_transmit_ppp(void *frame, short length)
{
    PacketBuffer *b = &packet_driver_transmit_desc;
    handshake_store_slot();
    if (access_ppp_session_state == 4) {
        b->buffer = packet_driver_transmit_buffer;
        memcpy(packet_driver_transmit_buffer, (char *) frame + 14, length - 14);
        b->length = (unsigned short)(length - 14);
        network_ppp_send(b);
    }
    handshake_jump_slot();
    return 0;
}

short modem_link_configure_and_open(short link, short parity, short stop, short rate, short flow)
{
    LinkOptions o;
    access_debug_trace_noop(1, ppp_packet_driver_debug_format, ppp_packet_driver_source_file, 1167);
    o.link = link == 0 ? 0 : link == 1 ? 1 : 0;
    o.parity = parity == 0 ? 2 : parity == 1 ? 1 : parity == 2 ? 0 : 2;
    o.stop = stop == 0 ? 0 : stop == 1 ? 2 : 0;
    o.rate = 1;
    o.flow = rate == 0 ? 0 : rate == 1 ? 1 : rate == 2 ? 2 : rate == 3 ? 3
           : rate == 4 ? 4 : rate == 5 ? 5 : rate == 6 ? 6 : 2;
    o.detect = flow == 2 ? 0 : flow == 3 ? 1 : 1;
    o.end = 0;
    if (modem_link_open(&o)) return -1;
    access_ppp_modem_link_open = 1;
    return 0;
}

short modem_link_read_buffer(void *buffer, short size)
{
    if (modem_link_read_all(size, buffer)) return -1;
    return 0;
}

short modem_link_read_bytes(char *buffer, short size)
{
    char c;
    unsigned short status;
    while (size) {
        if (modem_link_read_block(1, &c, &status) && status != 1) return -1;
        *buffer++ = c;
        size--;
    }
    return 0;
}

short modem_link_get_received_count(unsigned short *received)
{
    if (modem_link_query_received(received)) return -1;
    return 0;
}

short ppp_driver_get_net_status(NetStatus *out)
{
    ModemContext *c = &network_ppp_session;
    ModemChannel *ch = &c->state.channel;
    PppDevice *d = (PppDevice *) ch->device;
    AddrOpts * o;
    int a0, a1, a2, a3, a4, a5;
    short j;
    short i;
    if (*(unsigned char *) ch != 5) return -16;
    o = &d->opts;
    a0 = o->addr0;
    a1 = o->addr1;
    a2 = d->opts.addr2;
    a3 = d->opts.addr3;
    a4 = d->opts.addr4;
    a5 = d->opts.addr5;
    for (j = 3; j >= 0; j--) {
        out->ip[j] = a0;
        a0 >>= 8;
    }
    for (j = 3; j >= 0; j--) {
        out->peer[j] = a1;
        a1 >>= 8;
    }
    for (j = 3; j >= 0; j--) {
        out->mask[j] = a2;
        a2 >>= 8;
        out->gateway[j] = a3;
        a3 >>= 8;
        out->dns_primary[j] = a4;
        a4 >>= 8;
        out->dns_secondary[j] = a5;
        a5 >>= 8;
    }
    out->dns0 = c->dns0;
    out->dns1 = c->dns1;
    for (i = 0; i < 4; i++) out->mtu[i] = c->mtu[i];
    out->mru = c->mru;
    out->flags = c->flags;
    out->timeout0 = c->timeout0;
    out->timeout1 = c->timeout1;
    for (i = 0; i < 4; i++) out->retry[i] = c->retry[i];
    out->counter0 = c->counter0;
    out->counter1 = c->counter1;
    out->counter2 = c->counter2;
    out->counter3 = c->counter3;
    out->counter4 = c->counter4;
    return 0;
}
