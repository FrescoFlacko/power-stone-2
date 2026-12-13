/* @unit 0c19ed24-0c19f98c @fill 00 */
typedef struct ppp_buffer *sa2_ppp_buffer_ptr;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
extern Uint8 network_ipcp_option_bytes[4], packet_option_byte;
struct ppp_buffer;
struct ppp_compression;
enum {
    PPP_IPV4 = 0x21,
    PPP_VJ_COMPRESSED = 0x2d,
    PPP_VJ_UNCOMPRESSED = 0x2f,
    PPP_IPCP_PROTOCOL = 0x8021,
    PPP_LCP_PROTOCOL = 0xc021,
    PPP_PAP_PROTOCOL = 0xc023,
    PPP_CHAP_PROTOCOL = 0xc223
};
enum { VJ_SLOTS = 16 };
extern struct ppp_compression *network_pp_slhc_init(short receive_count, short send_count);
extern void ppp_vj_test_handle(struct ppp_compression *state);
struct ppp_buffer {
    Uint8 *data;
    Uint16 length;
    Uint16 reserved;
};
extern struct ppp_buffer *net_buffer_acquire_reset(Uint16 index);
extern short net_buffer_get_length(const struct ppp_buffer *packet);
extern short net_buffer_read_bytes(struct ppp_buffer **cursor, Uint8 *destination, Uint16 length);
extern Uint8 *net_put_be16(Uint8 *destination, Uint16 value);
extern Uint8 *net_put_be32(Uint8 *destination, Uint32 value);
extern Uint16 net_get_be16(const Uint8 *source);
extern Uint32 net_get_be32(const Uint8 *source);
struct ppp_timer {
    struct ppp_timer *next;
    Uint32 interval, timeout, started;
    void (*callback)(void *);
    void *argument;
    Uint8 state;
};
extern void handshake_store_slot(void);
extern void handshake_jump_slot(void);
extern void handshake_jump_step(void);
extern void retry_timer_disarm(struct ppp_timer *timer);
extern void network_pp_timerproc(void);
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
enum ppp_phase { PPP_DEAD, PPP_LINK, PPP_AUTH, PPP_READY, PPP_TERMINATING };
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
extern short stream_packet_decode_two_byte(struct ppp_option_header *option, struct ppp_buffer **packet);
extern short network_pp_fsm_send(struct ppp_fsm *fsm, Uint8 code, Uint8 id,
                  struct ppp_buffer *data);
extern void network_pp_fsm_start(struct ppp_fsm *fsm);
extern void network_pp_fsm_init(struct ppp_fsm *fsm);
extern short network_pp_channel_mark_up(struct ppp_fsm *fsm);
struct ipcp_options {
    Sint16 negotiate;
    Sint32 address, peer_address;
    Sint16 compression, slots;
    Uint8 slot_compression;
    Sint32 dns1, dns2, peer_dns1, peer_dns2;
};
struct ipcp_side {
    Sint16 will_negotiate;
    struct ipcp_options want, work;
};
struct ppp_ipcp {
    struct ipcp_side local, remote;
    struct ppp_compression *compression;
};
extern struct ppp_ipcp network_ipcp_context;
extern int network_ppp_is_abort(void);
enum {
    IPCP_ADDRESSES = 1,
    IPCP_COMPRESS = 2,
    IPCP_ADDRESS = 3,
    IPCP_DNS1 = 0x81,
    IPCP_DNS2 = 0x83,
    IPCP_OWN_TYPES = 8,
    IPCP_HIGH_TYPES = 0x80,
    IPCP_HIGH_END = 0x90
};
enum { IPCP_OPTION_BITS = 16 };
enum {
    IPCP_ADDRESS_BIT = (1 << ((IPCP_ADDRESS) < IPCP_OWN_TYPES ? (IPCP_ADDRESS) : (IPCP_ADDRESS) >= IPCP_HIGH_TYPES && (IPCP_ADDRESS) < IPCP_HIGH_END ? (IPCP_ADDRESS) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)),
    IPCP_COMPRESS_BIT = (1 << ((IPCP_COMPRESS) < IPCP_OWN_TYPES ? (IPCP_COMPRESS) : (IPCP_COMPRESS) >= IPCP_HIGH_TYPES && (IPCP_COMPRESS) < IPCP_HIGH_END ? (IPCP_COMPRESS) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)),
    IPCP_DNS1_BIT = (1 << ((IPCP_DNS1) < IPCP_OWN_TYPES ? (IPCP_DNS1) : (IPCP_DNS1) >= IPCP_HIGH_TYPES && (IPCP_DNS1) < IPCP_HIGH_END ? (IPCP_DNS1) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)),
    IPCP_DNS2_BIT = (1 << ((IPCP_DNS2) < IPCP_OWN_TYPES ? (IPCP_DNS2) : (IPCP_DNS2) >= IPCP_HIGH_TYPES && (IPCP_DNS2) < IPCP_HIGH_END ? (IPCP_DNS2) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0))
};
extern struct ppp_protocol ppp_ipcp_protocol;
extern struct ipcp_options ppp_ipcp_default_options;
extern Sint16 ppp_ipcp_default_negotiate;
extern Uint8 ppp_ipcp_option_sizes[IPCP_OPTION_BITS];
struct ipcp_side;
extern ppp_event ppp_vj_free_state, network_ipcp_reset, ppp_clear_option_bytes, ppp_vj_setup_on_open,
    ppp_vj_release_state, ppp_cancel_link_timer;
extern ppp_check network_ipcp_request, network_ipcp_ack, network_ipcp_nak, network_ipcp_reject;
enum { IPCP_OPTION_HEADER_BYTES = 2, IPCP_OPTION_LIMIT = 32 };
void ppp_serialize_option(struct ppp_buffer **packet,
                             const struct ipcp_options *settings, unsigned char type,
                             unsigned char length, struct ppp_buffer **parameters);
void network_ipcp_write_options(struct ppp_buffer **packet,
                               const struct ipcp_options *settings, short mask);
sa2_ppp_buffer_ptr network_ipcp_make_request(struct ppp_fsm *fsm);
short network_ipcp_check(struct ppp_buffer **packet, struct ppp_ipcp *ipcp,
                        struct ipcp_side *side,
                        struct ppp_option_header *option, short request);
short network_ipcp_request(struct ppp_fsm *fsm, struct ppp_control_header *header,
                   struct ppp_buffer *data);
short network_ipcp_ack(struct ppp_fsm *fsm, struct ppp_control_header *header,
               struct ppp_buffer *data);
short network_ipcp_nak(struct ppp_fsm *fsm, struct ppp_control_header *header,
               struct ppp_buffer *data);
short network_ipcp_reject(struct ppp_fsm *fsm, struct ppp_control_header *header,
                  struct ppp_buffer *data);
void network_ipcp_reset(struct ppp_fsm *fsm);
void ppp_cancel_link_timer(struct ppp_fsm *fsm);
void ppp_vj_release_state(struct ppp_fsm *fsm);
void ppp_vj_setup_on_open(struct ppp_fsm *fsm);
void ppp_clear_option_bytes(struct ppp_fsm *fsm);
void ppp_vj_free_state(struct ppp_fsm *fsm);
short ppp_fsm_reset_then_reopen(struct ppp_fsm *fsm);
short ppp_set_option_word8(struct ipcp_side *side, long address);
short ppp_set_option_word8_alt(struct ipcp_side *side, long address);
short ppp_set_option_word24(struct ipcp_side *side, long address);
short network_pp_doipcp_dns2_address(struct ipcp_side *side, long address);
short network_pp_doipcp_remote_dns1_address(struct ipcp_side *side, long address);
short network_pp_doipcp_remote_dns2_address(struct ipcp_side *side, long address);
short network_pp_doipcp_compress(short disable, struct ipcp_side *side);
void network_pp_ipcp_init(struct ppp_session *session);
short network_pp_ipcp_monitor(struct ppp_fsm *fsm);

void ppp_serialize_option(struct ppp_buffer **packet,
                             const struct ipcp_options *settings, unsigned char type,
                             unsigned char length, struct ppp_buffer **parameters)
{
    struct ppp_buffer *output;
    Uint8 *bytes;
    short remaining = length - IPCP_OPTION_HEADER_BYTES;
    if (*packet != ((void *)0)) {
        output = *packet;
    } else {
        output = net_buffer_acquire_reset(0);
        if (output == ((void *)0)) {
            return;
        }
        *packet = output;
    }
    bytes = output->data + output->length;
    *bytes++ = type;
    *bytes++ = length;
    switch (type) {
    case IPCP_ADDRESSES:
        bytes = net_put_be32(bytes, settings->address);
        bytes = net_put_be32(bytes, settings->peer_address);
        remaining -= 8;
        break;
    case IPCP_COMPRESS:
        bytes = net_put_be16(bytes, settings->compression);
        remaining -= 2;
        if (settings->compression == PPP_VJ_COMPRESSED) {
            *bytes++ = settings->slots - 1;
            *bytes++ = settings->slot_compression;
            remaining -= 2;
        }
        break;
    case IPCP_ADDRESS:
        bytes = net_put_be32(bytes, settings->address);
        remaining -= 4;
        break;
    case IPCP_DNS1:
        bytes = net_put_be32(bytes, settings->dns1);
        remaining -= 4;
        break;
    case IPCP_DNS2:
        bytes = net_put_be32(bytes, settings->dns2);
        remaining -= 4;
        break;
    default:
        break;
    }
    while (remaining-- > 0) {
        *bytes++ = (net_buffer_read_bytes((parameters), &packet_option_byte, 1) != 1 ? -1 : packet_option_byte);
    }
    output->length += length;
}

void network_ipcp_write_options(struct ppp_buffer **packet,
                               const struct ipcp_options *settings, short mask)
{
    short index;
    if (*packet == ((void *)0)) {
        *packet = net_buffer_acquire_reset(0);
        if (*packet == ((void *)0)) {
            return;
        }
    }
    for (index = 1; index < (short)IPCP_OPTION_LIMIT; index++) {
        if (mask & (1 << index)) {
            ppp_serialize_option(packet, settings,
                             index < IPCP_OWN_TYPES ? index
                             : index < IPCP_OPTION_LIMIT
                                 ? index + (IPCP_HIGH_TYPES - IPCP_OWN_TYPES)
                                 : 0,
                             ppp_ipcp_option_sizes[index], 0);
        }
    }
}

sa2_ppp_buffer_ptr network_ipcp_make_request(struct ppp_fsm *fsm)
{
    struct ppp_ipcp *ipcp = fsm->context;
    struct ppp_buffer *packet = ((void *)0);
    packet = net_buffer_acquire_reset(0);
    if (!packet) {
        return ((void *)0);
    }
    network_ipcp_write_options(&packet, &ipcp->local.work, ipcp->local.work.negotiate);
    return packet;
}

short network_ipcp_check(struct ppp_buffer **packet, struct ppp_ipcp *ipcp,
                        struct ipcp_side *side,
                        struct ppp_option_header *option, short request)
{
    short remaining = option->length - IPCP_OPTION_HEADER_BYTES;
    int option_result = PPP_CONFIG_ACK;
    short value;
    switch (option->type) {
    case IPCP_ADDRESSES:
        side->work.address = (net_buffer_read_bytes((packet), network_ipcp_option_bytes, 4) != 4 ? 0 : net_get_be32(network_ipcp_option_bytes));
        side->work.peer_address = (net_buffer_read_bytes((packet), network_ipcp_option_bytes, 4) != 4 ? 0 : net_get_be32(network_ipcp_option_bytes));
        remaining -= 8;
        if (!request) {
            if (ipcp->remote.want.address != 0) {
                ipcp->local.work.peer_address = ipcp->remote.want.address;
            }
            if (ipcp->local.want.address != 0) {
                ipcp->local.work.address = ipcp->local.want.address;
            }
            break;
        }
        if (ipcp->remote.work.address == ipcp->remote.want.address) {
            if (ipcp->remote.want.address == 0) {
                option_result = PPP_CONFIG_REJ;
            }
        } else if (ipcp->remote.want.address == 0) {
            ipcp->local.work.peer_address = ipcp->remote.work.address;
        } else {
            ipcp->remote.work.address = ipcp->remote.want.address;
            option_result = PPP_CONFIG_NAK;
        }
        if (ipcp->remote.work.peer_address == ipcp->local.want.address) {
            if (ipcp->local.want.address == 0) {
                option_result = PPP_CONFIG_REJ;
            }
        } else if (ipcp->local.want.address == 0) {
            ipcp->local.work.address = ipcp->remote.work.peer_address;
        } else {
            option_result = PPP_CONFIG_NAK;
            ipcp->remote.work.peer_address = ipcp->local.want.address;
        }
        break;
    case IPCP_COMPRESS:
        side->work.compression = (net_buffer_read_bytes((packet), network_ipcp_option_bytes, 2) != 2 ? -1 : net_get_be16(network_ipcp_option_bytes));
        remaining -= 2;
        switch (side->work.compression) {
        case PPP_VJ_COMPRESSED:
            value = (net_buffer_read_bytes((packet), &packet_option_byte, 1) != 1 ? -1 : packet_option_byte);
            if (value == -1) {
                return -1;
            }
            if ((side->work.slots = value + 1) < 1) {
                side->work.slots = 1;
                option_result = PPP_CONFIG_NAK;
            } else if (side->work.slots > VJ_SLOTS) {
                side->work.slots = VJ_SLOTS;
                option_result = PPP_CONFIG_NAK;
            }
            value = (net_buffer_read_bytes((packet), &packet_option_byte, 1) != 1 ? -1 : packet_option_byte);
            if (value == -1) {
                return -1;
            }
            if ((side->work.slot_compression = value) > 1) {
                side->work.slot_compression = 1;
                option_result = PPP_CONFIG_NAK;
            }
            remaining -= 2;
            break;
        default:
            if (side->want.negotiate & IPCP_COMPRESS_BIT) {
                side->work.compression = side->want.compression;
                side->work.slots = side->want.slots;
                side->work.slot_compression = side->want.slot_compression;
            } else {
                side->work.compression = PPP_VJ_COMPRESSED;
                side->work.slots = VJ_SLOTS;
                side->work.slot_compression = 1;
            }
            option_result = PPP_CONFIG_NAK;
            break;
        }
        break;
    case IPCP_ADDRESS:
        side->work.address = (net_buffer_read_bytes((packet), network_ipcp_option_bytes, 4) != 4 ? 0 : net_get_be32(network_ipcp_option_bytes));
        remaining -= 4;
        if (!request) {
            ipcp->local.want.address = side->work.address;
            ipcp->remote.want.peer_address = side->work.address;
            break;
        }
        if (side->work.address != 0) {
            ipcp->remote.want.address = side->work.address;
            ipcp->local.want.peer_address = side->work.address;
            break;
        }
        ipcp->remote.work.address = ipcp->remote.want.address;
        option_result = PPP_CONFIG_NAK;
        break;
    case IPCP_DNS1:
        side->work.dns1 = (net_buffer_read_bytes((packet), network_ipcp_option_bytes, 4) != 4 ? 0 : net_get_be32(network_ipcp_option_bytes));
        remaining -= 4;
        if (!request) {
            ipcp->local.want.dns1 = side->work.dns1;
            ipcp->remote.want.peer_dns1 = side->work.dns1;
            break;
        }
        if (side->work.dns1 != 0) {
            ipcp->remote.want.dns1 = side->work.dns1;
            ipcp->local.want.peer_dns1 = side->work.dns1;
            break;
        }
        ipcp->remote.work.dns1 = ipcp->remote.want.dns1;
        option_result = PPP_CONFIG_NAK;
        break;
    case IPCP_DNS2:
        side->work.dns2 = (net_buffer_read_bytes((packet), network_ipcp_option_bytes, 4) != 4 ? 0 : net_get_be32(network_ipcp_option_bytes));
        remaining -= 4;
        if (!request) {
            ipcp->local.want.dns2 = side->work.dns2;
            ipcp->remote.want.peer_dns2 = side->work.dns2;
            break;
        }
        if (side->work.dns1 != 0) {
            ipcp->remote.want.dns2 = side->work.dns2;
            ipcp->local.want.peer_dns2 = side->work.dns2;
            break;
        }
        ipcp->remote.work.dns2 = ipcp->remote.want.dns2;
        option_result = PPP_CONFIG_NAK;
        break;
    default:
        option_result = PPP_CONFIG_REJ;
        break;
    }
    if (!(side->will_negotiate & (1 << ((option->type) < IPCP_OWN_TYPES ? (option->type) : (option->type) >= IPCP_HIGH_TYPES && (option->type) < IPCP_HIGH_END ? (option->type) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)))) {
        option_result = PPP_CONFIG_REJ;
    }
    if (remaining < 0) {
        return -1;
    }
    if (!request && remaining > 0) {
        while (remaining-- > 0) {
            if ((net_buffer_read_bytes((packet), &packet_option_byte, 1) != 1 ? -1 : packet_option_byte) == -1) {
                return -1;
            }
        }
    }
    return option_result;
}

short network_ipcp_request(struct ppp_fsm *fsm, struct ppp_control_header *header,
                   struct ppp_buffer *data)
{
    struct ppp_ipcp *ipcp = fsm->context;
    long left = (short)header->length;
    struct ppp_buffer *reply = ((void *)0);
    short reply_result = PPP_CONFIG_ACK;
    short suggested;
    struct ppp_option_header option;
    short option_result;
    ipcp->remote.work.negotiate = 0;
    while (left > 0 && stream_packet_decode_two_byte(&option, &data) != -1) {
        if ((left -= option.length) < 0) {
            return -1;
        }
        option_result = network_ipcp_check(&data, ipcp, &ipcp->remote, &option, 1);
        if (option_result == -1) {
            return -1;
        }
        if (option_result < reply_result) {
            continue;
        } else if (option_result > reply_result) {
            reply = ((void *)0);
            reply_result = option_result;
        }
        if (option_result != PPP_CONFIG_REJ) {
            ipcp->remote.work.negotiate |= (1 << ((option.type) < IPCP_OWN_TYPES ? (option.type) : (option.type) >= IPCP_HIGH_TYPES && (option.type) < IPCP_HIGH_END ? (option.type) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0));
        }
        ppp_serialize_option(&reply, &ipcp->remote.work, option.type, option.length,
                         &data);
    }
    suggested = ipcp->remote.want.negotiate & ~ipcp->remote.work.negotiate;
    if (reply_result == PPP_CONFIG_NAK) {
        if (fsm->nak_retries > 0) {
            network_ipcp_write_options(&reply, &ipcp->remote.work, suggested);
            fsm->nak_retries--;
        } else {
            reply_result = PPP_CONFIG_REJ;
        }
    }
    network_pp_fsm_send(fsm, reply_result, header->id, reply);
    return reply_result != PPP_CONFIG_ACK;
}

short network_ipcp_ack(struct ppp_fsm *fsm, struct ppp_control_header *header,
               struct ppp_buffer *data)
{
    struct ppp_buffer *request_packet;
    short error = 0;
    if (header->id != fsm->last_id) {
        return -1;
    }
    request_packet = network_ipcp_make_request(fsm);
    if ((short)header->length != net_buffer_get_length(request_packet)) {
        error = 1;
    } else {
        short requested_byte;
        short acknowledged_byte;
        while ((requested_byte = (net_buffer_read_bytes((&request_packet), &packet_option_byte, 1) != 1 ? -1 : packet_option_byte)) != -1) {
            acknowledged_byte = (net_buffer_read_bytes((&data), &packet_option_byte, 1) != 1 ? -1 : packet_option_byte);
            if (acknowledged_byte == -1 ||
                acknowledged_byte != requested_byte) {
                error = 1;
                break;
            }
        }
    }
    if (error) {
        return -1;
    }
    fsm->ack_count++;
    return 0;
}

short network_ipcp_nak(struct ppp_fsm *fsm, struct ppp_control_header *header,
               struct ppp_buffer *data)
{
    struct ppp_ipcp *ipcp = fsm->context;
    struct ipcp_side *local = &ipcp->local;
    long left = (short)header->length;
    struct ppp_option_header option;
    short result;
    if (header->id != fsm->last_id) {
        return -1;
    }
    while (left > 0 && stream_packet_decode_two_byte(&option, &data) != -1) {
        if ((left -= option.length) < 0) {
            return -1;
        }
        if (!(local->work.negotiate & (1 << ((option.type) < IPCP_OWN_TYPES ? (option.type) : (option.type) >= IPCP_HIGH_TYPES && (option.type) < IPCP_HIGH_END ? (option.type) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)))) {
            local->work.negotiate |= (1 << ((option.type) < IPCP_OWN_TYPES ? (option.type) : (option.type) >= IPCP_HIGH_TYPES && (option.type) < IPCP_HIGH_END ? (option.type) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0));
        }
        if ((result = network_ipcp_check(&data, ipcp, local, &option, 0)) == -1) {
            return -1;
        }
        if (result == PPP_CONFIG_REJ) {
            local->work.negotiate &= ~(1 << ((option.type) < IPCP_OWN_TYPES ? (option.type) : (option.type) >= IPCP_HIGH_TYPES && (option.type) < IPCP_HIGH_END ? (option.type) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0));
        }
    }
    return 0;
}

short network_ipcp_reject(struct ppp_fsm *fsm, struct ppp_control_header *header,
                  struct ppp_buffer *data)
{
    struct ppp_ipcp *ipcp = fsm->context;
    struct ipcp_side *local = &ipcp->local;
    long left = (short)header->length;
    struct ppp_option_header option;
    if (header->id != fsm->last_id) {
        return -1;
    }
    while (left > 0 && stream_packet_decode_two_byte(&option, &data) != -1) {
        short remaining;
        if ((left -= option.length) < 0) {
            return -1;
        }
        if (!(local->work.negotiate & (1 << ((option.type) < IPCP_OWN_TYPES ? (option.type) : (option.type) >= IPCP_HIGH_TYPES && (option.type) < IPCP_HIGH_END ? (option.type) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0)))) {
            return -1;
        }
        for (remaining = option.length - IPCP_OPTION_HEADER_BYTES;
             remaining-- > 0;) {
            if ((net_buffer_read_bytes((&data), &packet_option_byte, 1) != 1 ? -1 : packet_option_byte) == -1) {
                return -1;
            }
        }
        local->work.negotiate &= ~(1 << ((option.type) < IPCP_OWN_TYPES ? (option.type) : (option.type) >= IPCP_HIGH_TYPES && (option.type) < IPCP_HIGH_END ? (option.type) - (IPCP_HIGH_TYPES - IPCP_OWN_TYPES) : 0));
    }
    return 0;
}

void network_ipcp_reset(struct ppp_fsm *fsm)
{
    struct ppp_ipcp *ipcp = fsm->context;
    ipcp->local.work = ipcp->local.want;
    ipcp->local.work.peer_address = ipcp->remote.want.address;
    ipcp->local.will_negotiate |= ipcp->local.want.negotiate;
    ipcp->remote.work.negotiate = 0;
    ipcp->remote.will_negotiate |= ipcp->remote.want.negotiate;
}

void ppp_cancel_link_timer(struct ppp_fsm *fsm)
{
    retry_timer_disarm(&fsm->timer);
}

void ppp_vj_release_state(struct ppp_fsm *fsm)
{
    struct ppp_ipcp *ipcp = fsm->context;
    ppp_vj_test_handle(ipcp->compression);
    ipcp->compression = ((void *)0);
}

void ppp_vj_setup_on_open(struct ppp_fsm *fsm)
{
    struct ppp_ipcp *ipcp = fsm->context;
    short receive_slots = 0;
    short send_slots = 0;
    ppp_vj_test_handle(ipcp->compression);
    ipcp->compression = ((void *)0);
    if (ipcp->local.work.negotiate & IPCP_COMPRESS_BIT) {
        receive_slots = ipcp->local.work.slots;
    }
    if (ipcp->remote.work.negotiate & IPCP_COMPRESS_BIT) {
        send_slots = ipcp->remote.work.slots;
    }
    if (receive_slots != 0 || send_slots != 0) {
        ipcp->compression = network_pp_slhc_init(receive_slots, send_slots);
    }
    retry_timer_disarm(&fsm->timer);
    fsm->state = PPP_OPENED;
}

void ppp_clear_option_bytes(struct ppp_fsm *fsm)
{
    fsm->reserved = 0;
    fsm->ack_count = 0;
}

void ppp_vj_free_state(struct ppp_fsm *fsm)
{
    struct ppp_ipcp *ipcp = fsm->context;
    ppp_vj_test_handle(ipcp->compression);
}

short ppp_fsm_reset_then_reopen(struct ppp_fsm *fsm)
{
    network_pp_channel_mark_up(fsm);
    if (fsm->session->phase == PPP_READY) {
        network_pp_fsm_start(fsm);
    }
    return 0;
}

short ppp_set_option_word8(struct ipcp_side *side, long address)
{
    if (address == (-1)) {
        side->want.address = 0;
        side->want.negotiate &= ~IPCP_ADDRESS_BIT;
    } else {
        side->want.address = address;
        side->want.negotiate |= IPCP_ADDRESS_BIT;
    }
    return 0;
}

short ppp_set_option_word8_alt(struct ipcp_side *side, long address)
{
    if (address == (-1)) {
        side->want.address = 0;
        side->want.negotiate &= ~IPCP_ADDRESS_BIT;
    } else {
        side->want.address = address;
        side->want.negotiate |= IPCP_ADDRESS_BIT;
    }
    return 0;
}

short ppp_set_option_word24(struct ipcp_side *side, long address)
{
    if (address == (-1)) {
        side->want.dns1 = 0;
        side->want.negotiate &= ~IPCP_DNS1_BIT;
    } else {
        side->want.dns1 = address;
        side->want.negotiate |= IPCP_DNS1_BIT;
    }
    return 0;
}

short network_pp_doipcp_dns2_address(struct ipcp_side *side, long address)
{
    if (address == (-1)) {
        side->want.dns2 = 0;
        side->want.negotiate &= ~IPCP_DNS2_BIT;
    } else {
        side->want.dns2 = address;
        side->want.negotiate |= IPCP_DNS2_BIT;
    }
    return 0;
}

short network_pp_doipcp_remote_dns1_address(struct ipcp_side *side, long address)
{
    if (address == (-1)) {
        side->want.dns1 = 0;
        side->want.negotiate &= ~IPCP_DNS1_BIT;
    } else {
        side->want.dns1 = address;
        side->want.negotiate |= IPCP_DNS1_BIT;
    }
    return 0;
}

short network_pp_doipcp_remote_dns2_address(struct ipcp_side *side, long address)
{
    if (address == (-1)) {
        side->want.dns2 = 0;
        side->want.negotiate &= ~IPCP_DNS2_BIT;
    } else {
        side->want.dns2 = address;
        side->want.negotiate |= IPCP_DNS2_BIT;
    }
    return 0;
}

short network_pp_doipcp_compress(short disable, struct ipcp_side *side)
{
    if (disable == 0) {
        side->want.compression = PPP_VJ_COMPRESSED;
        side->want.slots = VJ_SLOTS;
        side->want.slot_compression = 1;
        side->want.negotiate |= IPCP_COMPRESS_BIT;
    } else if (disable != 0) {
        side->want.negotiate &= ~IPCP_COMPRESS_BIT;
    }
    return 0;
}

void network_pp_ipcp_init(struct ppp_session *session)
{
    struct ppp_fsm *fsm = &session->fsm[PPP_IPCP];
    struct ppp_ipcp *ipcp;
    fsm->session = session;
    fsm->protocol = &ppp_ipcp_protocol;
    fsm->context = ipcp = &network_ipcp_context;
    ipcp->local.want = ppp_ipcp_default_options;
    ipcp->local.will_negotiate = ppp_ipcp_default_negotiate;
    ipcp->remote.want = ppp_ipcp_default_options;
    ipcp->remote.work = ppp_ipcp_default_options;
    ipcp->remote.will_negotiate = ppp_ipcp_default_negotiate;
    network_pp_fsm_init(fsm);
}

short network_pp_ipcp_monitor(struct ppp_fsm *fsm)
{
    struct ppp_session *session = fsm->session;
    fsm->fault = PPP_FAULT_NONE;
    while (fsm->state != PPP_OPENED) {
        if (network_ppp_is_abort() || fsm->fault != PPP_FAULT_NONE ||
            session->phase == PPP_TERMINATING) {
            fsm->fault = PPP_FAULT_NONE;
            return -1;
        }
        handshake_jump_slot();
        handshake_jump_step();
        network_pp_timerproc();
        handshake_store_slot();
    }
    fsm->fault = PPP_FAULT_NONE;
    return 0;
}
