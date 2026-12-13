/* @unit 0c19d1d0-0c19db04 @fill 00 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
extern void access_debug_trace_noop(int category, const char *format, ...);
struct ppp_buffer {
    Uint8 *data;
    Uint16 length;
    Uint16 reserved;
};
extern short net_buffer_get_length(const struct ppp_buffer *packet);
extern void net_buffer_trim_length(struct ppp_buffer **cursor, short length);
extern short net_buffer_read_bytes(struct ppp_buffer **cursor, Uint8 *destination, Uint16 length);
extern struct ppp_buffer *net_buffer_prepend_space(struct ppp_buffer *packet, short length);
extern Uint8 *net_put_be16(Uint8 *destination, Uint16 value);
extern Uint8 *net_put_be32(Uint8 *destination, Uint32 value);
extern Uint16 net_get_be16(const Uint8 *source);
struct ppp_timer {
    struct ppp_timer *next;
    Uint32 interval, timeout, started;
    void (*callback)(void *);
    void *argument;
    Uint8 state;
};
extern void network_pp_start_timer(struct ppp_timer *timer);
extern void retry_timer_disarm(struct ppp_timer *timer);
extern void network_pp_set_timer(struct ppp_timer *timer, Uint32 interval);
enum ppp_fsm_state {
    PPP_CLOSED,
    PPP_LISTEN,
    PPP_REQUEST_SENT,
    PPP_ACK_RECEIVED,
    PPP_ACK_SENT,
    PPP_OPENED,
    PPP_TERMINATE_SENT
};
enum ppp_code {
    PPP_CONFIG_REQ = 1,
    PPP_CONFIG_ACK,
    PPP_CONFIG_NAK,
    PPP_CONFIG_REJ,
    PPP_TERM_REQ,
    PPP_TERM_ACK,
    PPP_CODE_REJ,
    PPP_PROTOCOL_REJ,
    PPP_ECHO_REQ,
    PPP_ECHO_REPLY,
    PPP_DISCARD_REQ,
    PPP_QUALITY_REPORT
};
enum ppp_protocol_index { PPP_LCP, PPP_PAP, PPP_IPCP, PPP_CHAP, PPP_PROTOCOLS };
enum {
    PPP_AUTH_LOCAL = 0x10,
    PPP_AUTH_REMOTE = 0x20,
    PPP_PASSIVE = 0x40,
    PPP_ACTIVE = 0x80
};
enum { PPP_FAULT_NONE, PPP_FAULT_FAILED, PPP_FAULT_REFUSED };
struct ppp_session;
struct ppp_fsm;
struct ppp_control_header {
    Uint8 code, id;
    Uint16 length;
};
struct ppp_option_header {
    Uint8 type, length;
};
typedef void ppp_event(struct ppp_fsm *);
typedef short ppp_check(struct ppp_fsm *, struct ppp_control_header *,
                        struct ppp_buffer *);
struct ppp_protocol {
    const char *name;
    Uint16 protocol, receive_mask;
    Uint8 index, max_requests, max_naks, max_terminate;
    Uint32 timeout;
    ppp_event *release, *reset, *starting, *opening, *closing, *stopping;
    struct ppp_buffer *(*make_request)(struct ppp_fsm *);
    ppp_check *request, *ack, *nak, *reject;
};
struct ppp_fsm {
    Uint8 state, last_id, flags, retries;
    Uint8 max_requests, max_terminate, nak_retries, max_naks;
    Sint16 fault;
    Uint8 reserved, ack_count;
    struct ppp_session *session;
    struct ppp_timer timer;
    const struct ppp_protocol *protocol;
    void *context;
};
struct ppp_session {
    Uint8 phase, id, flags, trace;
    struct ppp_fsm fsm[PPP_PROTOCOLS];
    Sint32 up_since;
    char *peer_name;
    Sint32 octets_sent, packets_sent;
    Sint16 control_sent[PPP_PROTOCOLS];
    Sint16 send_status, receive_status;
    Sint32 octets_received, packets_received;
    union {
        struct {
            Uint16 lcp, pap, ipcp, chap;
        } protocol;
        Uint16 count[PPP_PROTOCOLS];
    } received;
    Uint16 unknown_protocol, discarded, overflow, receive_errors,
        allocation_errors;
};
struct ppp_lcp_options {
    Sint16 negotiate, mru;
    Uint32 accm;
    Uint16 authentication, encryption;
    Uint32 magic_number, report_period;
    Uint8 chap_algorithm, chap_any;
};
struct ppp_lcp_side {
    Sint16 will_negotiate;
    struct ppp_lcp_options want, work;
};
struct ppp_lcp {
    struct ppp_lcp_side local, remote;
};
extern short network_ppp_output(void *interface, void *destination, Uint16 protocol,
                 struct ppp_buffer *packet);
extern char ppp_code_name_config_req[12];
extern char ppp_code_name_config_ack[12];
extern char ppp_code_name_config_nak[12];
extern char ppp_code_name_config_rej[12];
extern char ppp_code_name_term_req[12];
extern char ppp_code_name_term_ack[12];
extern char ppp_code_name_code_rej[12];
extern char ppp_code_name_prot_rej[12];
extern char ppp_code_name_echo_req[12];
extern char ppp_code_name_echo_reply[12];
extern char ppp_code_name_discard_req[12];
extern char ppp_code_name_quality_report[16];
extern char ppp_unknown_name[4];
extern char ppp_state_name_closed[8];
extern char ppp_state_name_listen[8];
extern char ppp_state_name_req_sent[12];
extern char ppp_state_name_ack_rcvd[12];
extern char ppp_state_name_ack_sent[12];
extern char ppp_state_name_opened[8];
extern char ppp_state_name_term_sent[12];
extern char ppp_lcp_recv_trace_format[];
typedef struct ppp_buffer * sa2_ppp_buffer_p1;
sa2_ppp_buffer_p1 stream_packet_encode_four_byte(const struct ppp_control_header *header,
                              struct ppp_buffer *packet);
short stream_packet_decode_four_byte(struct ppp_control_header *header, struct ppp_buffer **packet);
short stream_packet_decode_two_byte(struct ppp_option_header *option, struct ppp_buffer **packet);
void stream_packet_noop_hook(void);
short stream_packet_return_zero(void);
void stream_packet_flush_substream(struct ppp_fsm *fsm);
short network_pp_fsm_send(struct ppp_fsm *fsm, unsigned char code, unsigned char id,
                  struct ppp_buffer *data);
short network_pp_fsm_sendreq(struct ppp_fsm *fsm);
short network_send_terminate_request(struct ppp_fsm *fsm);
short network_send_terminate_ack(struct ppp_fsm *fsm, unsigned char id);
void network_pp_fsm_reset(struct ppp_fsm *fsm);
void network_open_protocol(struct ppp_fsm *fsm);
const char *ppp_lcp_code_name(int code);
const char *ppp_fsm_state_name(int state);
void network_pp_fsm_proc(struct ppp_fsm *fsm, struct ppp_buffer *packet);
void network_fsm_timeout(void *argument);
void network_pp_fsm_start(struct ppp_fsm *fsm);
void network_pp_fsm_down(struct ppp_fsm *fsm);
void network_pp_fsm_close(struct ppp_fsm *fsm);
void network_pp_fsm_init(struct ppp_fsm *fsm);
void network_pp_fsm_free(struct ppp_fsm *fsm);

sa2_ppp_buffer_p1 stream_packet_encode_four_byte(const struct ppp_control_header *header,
                              struct ppp_buffer *packet)
{
    Uint8 *data;
    packet = net_buffer_prepend_space(packet, 4);
    data = packet->data;
    *data++ = header->code;
    *data++ = header->id;
    net_put_be16(data, header->length);
    return packet;
}

short stream_packet_decode_four_byte(struct ppp_control_header *header, struct ppp_buffer **packet)
{
    Uint8 data[4];
    if (header == ((void *)0)) {
        return -1;
    }
    if (net_buffer_read_bytes(packet, data, 4) < 4) {
        return -1;
    }
    header->code = data[0];
    header->id = data[1];
    header->length = net_get_be16(&data[2]);
    return 0;
}

short stream_packet_decode_two_byte(struct ppp_option_header *option, struct ppp_buffer **packet)
{
    Uint8 data[2];
    if (option == ((void *)0)) {
        return -1;
    }
    if (net_buffer_read_bytes(packet, data, 2) < 2) {
        return -1;
    }
    option->type = data[0];
    option->length = data[1];
    return 0;
}

void stream_packet_noop_hook(void)
{
}

short stream_packet_return_zero(void)
{
    return 0;
}

void stream_packet_flush_substream(struct ppp_fsm *fsm)
{
    network_pp_start_timer(&fsm->timer);
}

short network_pp_fsm_send(struct ppp_fsm *fsm, unsigned char code, unsigned char id,
                  struct ppp_buffer *data)
{
    struct ppp_session *session = fsm->session;
    struct {
        struct ppp_buffer packet;
        Uint8 headroom[144];
        Uint8 payload[128];
    } empty_frame;
    struct ppp_control_header header;
    struct ppp_buffer *packet;
    struct ppp_lcp *lcp;
    if (data == ((void *)0)) {
        packet = &empty_frame.packet;
        data = packet;
        data->data = (Uint8 *)packet + sizeof(*packet) + 144;
        data->length = 0;
    }
    header.code = code;
    switch (code) {
    case PPP_CONFIG_REQ:
    case PPP_TERM_REQ:
    case PPP_ECHO_REQ:
        fsm->last_id = session->id;
    case PPP_PROTOCOL_REJ:
    case PPP_DISCARD_REQ:
        header.id = session->id++;
        break;
    case PPP_CONFIG_ACK:
    case PPP_CONFIG_NAK:
    case PPP_CONFIG_REJ:
    case PPP_TERM_ACK:
    case PPP_CODE_REJ:
    case PPP_ECHO_REPLY:
        header.id = id;
        break;
    default:
        return -1;
    }
    switch (code) {
    case PPP_ECHO_REQ:
    case PPP_ECHO_REPLY:
    case PPP_DISCARD_REQ:
        lcp = fsm->context;
        net_put_be32(data->data, lcp->local.work.magic_number);
    }
    header.length = net_buffer_get_length(data) + 4;
    packet = stream_packet_encode_four_byte(&header, data);
    if (packet == ((void *)0)) {
        return -1;
    }
    session->control_sent[fsm->protocol->index]++;
    return network_ppp_output(((void *)0), ((void *)0), fsm->protocol->protocol, packet);
}

short network_pp_fsm_sendreq(struct ppp_fsm *fsm)
{
    struct ppp_buffer *packet;
    if (fsm->retries <= 0) {
        return -1;
    }
    fsm->retries--;
    stream_packet_flush_substream(fsm);
    packet = fsm->protocol->make_request(fsm);
    return network_pp_fsm_send(fsm, PPP_CONFIG_REQ, 0, packet);
}

short network_send_terminate_request(struct ppp_fsm *fsm)
{
    if (fsm->retries <= 0) {
        return -1;
    }
    fsm->retries--;
    stream_packet_flush_substream(fsm);
    return network_pp_fsm_send(fsm, PPP_TERM_REQ, 0, ((void *)0));
}

short network_send_terminate_ack(struct ppp_fsm *fsm, unsigned char id)
{
    return network_pp_fsm_send(fsm, PPP_TERM_ACK, id, ((void *)0));
}

void network_pp_fsm_reset(struct ppp_fsm *fsm)
{
    fsm->state =
        fsm->flags & (PPP_ACTIVE | PPP_PASSIVE) ? PPP_LISTEN : PPP_CLOSED;
    fsm->retries = fsm->max_requests;
    fsm->nak_retries = fsm->max_naks;
    fsm->protocol->reset(fsm);
}

void network_open_protocol(struct ppp_fsm *fsm)
{
    retry_timer_disarm(&fsm->timer);
    fsm->protocol->opening(fsm);
    fsm->state = PPP_OPENED;
}

const char *ppp_lcp_code_name(int code)
{
    switch (code) {
    case PPP_CONFIG_REQ:
        return ppp_code_name_config_req;
    case PPP_CONFIG_ACK:
        return ppp_code_name_config_ack;
    case PPP_CONFIG_NAK:
        return ppp_code_name_config_nak;
    case PPP_CONFIG_REJ:
        return ppp_code_name_config_rej;
    case PPP_TERM_REQ:
        return ppp_code_name_term_req;
    case PPP_TERM_ACK:
        return ppp_code_name_term_ack;
    case PPP_CODE_REJ:
        return ppp_code_name_code_rej;
    case PPP_PROTOCOL_REJ:
        return ppp_code_name_prot_rej;
    case PPP_ECHO_REQ:
        return ppp_code_name_echo_req;
    case PPP_ECHO_REPLY:
        return ppp_code_name_echo_reply;
    case PPP_DISCARD_REQ:
        return ppp_code_name_discard_req;
    case PPP_QUALITY_REPORT:
        return ppp_code_name_quality_report;
    }
    return ppp_unknown_name;
}

const char *ppp_fsm_state_name(int state)
{
    switch (state) {
    case PPP_CLOSED:
        return ppp_state_name_closed;
    case PPP_LISTEN:
        return ppp_state_name_listen;
    case PPP_REQUEST_SENT:
        return ppp_state_name_req_sent;
    case PPP_ACK_RECEIVED:
        return ppp_state_name_ack_rcvd;
    case PPP_ACK_SENT:
        return ppp_state_name_ack_sent;
    case PPP_OPENED:
        return ppp_state_name_opened;
    case PPP_TERMINATE_SENT:
        return ppp_state_name_term_sent;
    }
    return ppp_unknown_name;
}

void network_pp_fsm_proc(struct ppp_fsm *fsm, struct ppp_buffer *packet)
{
    struct ppp_control_header header;
    stream_packet_decode_four_byte(&header, &packet);
    header.length -= 4;
    net_buffer_trim_length(&packet, header.length);
    access_debug_trace_noop(4, ppp_lcp_recv_trace_format, ppp_lcp_code_name(header.code),
            ppp_fsm_state_name(fsm->state));
    switch (header.code) {
    case PPP_CONFIG_REQ:
        switch (fsm->state) {
        case PPP_OPENED:
            fsm->protocol->closing(fsm);
            network_pp_fsm_reset(fsm);
        case PPP_LISTEN:
            fsm->protocol->starting(fsm);
            network_pp_fsm_sendreq(fsm);
        case PPP_REQUEST_SENT:
        case PPP_ACK_SENT:
            if (fsm->protocol->request(fsm, &header, packet) == 0) {
                fsm->state = PPP_ACK_SENT;
            } else {
                fsm->state = PPP_REQUEST_SENT;
            }
            break;
        case PPP_ACK_RECEIVED:
            if (fsm->protocol->request(fsm, &header, packet) == 0) {
                network_open_protocol(fsm);
            } else {
                stream_packet_flush_substream(fsm);
            }
            break;
        case PPP_CLOSED:
            network_send_terminate_ack(fsm, header.id);
        case PPP_TERMINATE_SENT:
            break;
        }
        break;
    case PPP_CONFIG_ACK:
        switch (fsm->state) {
        case PPP_REQUEST_SENT:
            if (fsm->protocol->ack(fsm, &header, packet) == 0) {
                fsm->state = PPP_ACK_RECEIVED;
            }
            break;
        case PPP_ACK_SENT:
            if (fsm->protocol->ack(fsm, &header, packet) == 0) {
                network_open_protocol(fsm);
            }
            break;
            case PPP_OPENED: (fsm)->protocol->closing(fsm); (fsm)->protocol->starting(fsm); network_pp_fsm_reset(fsm); case PPP_ACK_RECEIVED: network_pp_fsm_sendreq(fsm); (fsm)->state = PPP_REQUEST_SENT; break; case PPP_CLOSED: case PPP_LISTEN: network_send_terminate_ack((fsm), (header.id)); case PPP_TERMINATE_SENT: break;
        }
        break;
    case PPP_CONFIG_NAK:
        switch (fsm->state) {
        case PPP_REQUEST_SENT:
        case PPP_ACK_SENT:
            if (fsm->protocol->nak(fsm, &header, packet) == 0) {
                network_pp_fsm_sendreq(fsm);
            }
            break;
            case PPP_OPENED: (fsm)->protocol->closing(fsm); (fsm)->protocol->starting(fsm); network_pp_fsm_reset(fsm); case PPP_ACK_RECEIVED: network_pp_fsm_sendreq(fsm); (fsm)->state = PPP_REQUEST_SENT; break; case PPP_CLOSED: case PPP_LISTEN: network_send_terminate_ack((fsm), (header.id)); case PPP_TERMINATE_SENT: break;
        }
        break;
    case PPP_CONFIG_REJ:
        switch (fsm->state) {
        case PPP_REQUEST_SENT:
        case PPP_ACK_SENT:
            if (fsm->protocol->reject(fsm, &header, packet) == 0) {
                network_pp_fsm_sendreq(fsm);
            }
            break;
            case PPP_OPENED: (fsm)->protocol->closing(fsm); (fsm)->protocol->starting(fsm); network_pp_fsm_reset(fsm); case PPP_ACK_RECEIVED: network_pp_fsm_sendreq(fsm); (fsm)->state = PPP_REQUEST_SENT; break; case PPP_CLOSED: case PPP_LISTEN: network_send_terminate_ack((fsm), (header.id)); case PPP_TERMINATE_SENT: break;
        }
        break;
    case PPP_TERM_REQ:
        switch (fsm->state) {
        case PPP_OPENED:
            network_send_terminate_ack(fsm, header.id);
            fsm->protocol->closing(fsm);
            fsm->protocol->stopping(fsm);
            network_pp_fsm_reset(fsm);
            break;
        case PPP_ACK_RECEIVED:
        case PPP_ACK_SENT:
            fsm->state = PPP_REQUEST_SENT;
        case PPP_REQUEST_SENT:
        case PPP_TERMINATE_SENT:
        case PPP_CLOSED:
        case PPP_LISTEN:
            network_send_terminate_ack(fsm, header.id);
            break;
        }
        break;
    case PPP_TERM_ACK:
        switch (fsm->state) {
        case PPP_TERMINATE_SENT:
            retry_timer_disarm(&fsm->timer);
            fsm->protocol->stopping(fsm);
            network_pp_fsm_reset(fsm);
            break;
        case PPP_OPENED:
            fsm->protocol->closing(fsm);
            network_pp_fsm_reset(fsm);
            if (network_pp_fsm_sendreq(fsm) == 0) {
                fsm->state = PPP_REQUEST_SENT;
            }
            break;
        case PPP_ACK_SENT:
        case PPP_ACK_RECEIVED:
            fsm->state = PPP_REQUEST_SENT;
            break;
        case PPP_REQUEST_SENT:
            break;
        case PPP_CLOSED:
            break;
        case PPP_LISTEN:
            break;
        default:
            break;
        }
        break;
    case PPP_CODE_REJ:
        fsm->protocol->stopping(fsm);
        network_pp_fsm_reset(fsm);
        break;
    case PPP_PROTOCOL_REJ:
        break;
    case PPP_ECHO_REQ:
        switch (fsm->state) {
        case PPP_OPENED:
            network_pp_fsm_send(fsm, PPP_ECHO_REPLY, header.id, packet);
            break;
        case PPP_CLOSED:
        case PPP_LISTEN:
            network_send_terminate_ack(fsm, header.id);
            break;
        case PPP_REQUEST_SENT:
        case PPP_ACK_RECEIVED:
        case PPP_ACK_SENT:
        case PPP_TERMINATE_SENT:
            break;
        }
        break;
    case PPP_ECHO_REPLY:
        break;
    case PPP_DISCARD_REQ:
        break;
    case PPP_QUALITY_REPORT:
        break;
    default:
        header.length += 4;
        packet = stream_packet_encode_four_byte(&header, packet);
        network_pp_fsm_send(fsm, PPP_CODE_REJ, header.id, packet);
        switch (fsm->state) {
        case PPP_REQUEST_SENT:
        case PPP_ACK_RECEIVED:
        case PPP_ACK_SENT:
        case PPP_OPENED:
            fsm->state = PPP_LISTEN;
            break;
        case PPP_CLOSED:
        case PPP_LISTEN:
        case PPP_TERMINATE_SENT:
            break;
        }
        break;
    }
}

void network_fsm_timeout(void *argument)
{
    struct ppp_fsm *fsm = argument;
    switch (fsm->state) {
    case PPP_REQUEST_SENT:
    case PPP_ACK_RECEIVED:
    case PPP_ACK_SENT:
        if (fsm->retries > 0) {
            network_pp_fsm_sendreq(fsm);
            if (fsm->state == PPP_ACK_RECEIVED) {
                fsm->state = PPP_REQUEST_SENT;
            }
        } else {
            network_pp_fsm_reset(fsm);
            fsm->fault = PPP_FAULT_FAILED;
        }
        break;
    case PPP_TERMINATE_SENT:
        if (fsm->retries > 0) {
            network_send_terminate_request(fsm);
        } else {
            fsm->protocol->stopping(fsm);
            network_pp_fsm_reset(fsm);
            fsm->fault = PPP_FAULT_FAILED;
        }
        break;
    case PPP_CLOSED:
    case PPP_LISTEN:
    case PPP_OPENED:
        break;
    }
}

void network_pp_fsm_start(struct ppp_fsm *fsm)
{
    if (fsm->context == ((void *)0)) {
        return;
    }
    if (!(fsm->flags & (PPP_ACTIVE | PPP_PASSIVE))) {
        return;
    }
    switch (fsm->state) {
    case PPP_CLOSED:
    case PPP_LISTEN:
    case PPP_TERMINATE_SENT:
        fsm->protocol->starting(fsm);
        network_pp_fsm_reset(fsm);
        if (fsm->flags & PPP_ACTIVE) {
            network_pp_fsm_sendreq(fsm);
            fsm->state = PPP_REQUEST_SENT;
        }
        break;
    default:
        break;
    }
}

void network_pp_fsm_down(struct ppp_fsm *fsm)
{
    if (fsm->context == ((void *)0)) {
        return;
    }
    switch (fsm->state) {
    case PPP_REQUEST_SENT:
    case PPP_ACK_RECEIVED:
    case PPP_ACK_SENT:
        retry_timer_disarm(&fsm->timer);
        network_pp_fsm_reset(fsm);
        break;
    case PPP_OPENED:
        fsm->protocol->closing(fsm);
    case PPP_TERMINATE_SENT:
        network_pp_fsm_reset(fsm);
        break;
    case PPP_CLOSED:
    case PPP_LISTEN:
        break;
    }
}

void network_pp_fsm_close(struct ppp_fsm *fsm)
{
    if (fsm->context == ((void *)0)) {
        return;
    }
    switch (fsm->state) {
    case PPP_OPENED:
        fsm->protocol->closing(fsm);
    case PPP_ACK_SENT:
        fsm->retries = fsm->max_terminate;
        network_send_terminate_request(fsm);
        fsm->state = PPP_TERMINATE_SENT;
        break;
    case PPP_REQUEST_SENT:
    case PPP_ACK_RECEIVED:
        fsm->retries = 0;
        fsm->state = PPP_TERMINATE_SENT;
        break;
    case PPP_LISTEN:
        fsm->state = PPP_CLOSED;
        break;
    case PPP_TERMINATE_SENT:
    case PPP_CLOSED:
        break;
    }
}

void network_pp_fsm_init(struct ppp_fsm *fsm)
{
    struct ppp_timer *timer = &fsm->timer;
    fsm->max_requests = fsm->protocol->max_requests;
    fsm->max_naks = fsm->protocol->max_naks;
    fsm->max_terminate = fsm->protocol->max_terminate;
    network_pp_fsm_reset(fsm);
    timer->callback = network_fsm_timeout;
    timer->argument = fsm;
    network_pp_set_timer(timer, fsm->protocol->timeout);
}

void network_pp_fsm_free(struct ppp_fsm *fsm)
{
    if (fsm->context != ((void *)0)) {
        fsm->protocol->release(fsm);
        fsm->context = ((void *)0);
    }
}
