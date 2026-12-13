/* @unit 0c19e78e-0c19ed24 @fill 00 */
extern char ppp_pap_protocol[];
extern char ppp_pap_welcome_message[];
extern char ppp_pap_invalid_message[];
extern char ppp_pap_timeout_message[];
extern char ppp_pap_retry_exceeded_message[];
/* PPP PAP: the blocking wait for the authentication result, the request builder (length-prefixed
   user name and password), the stop/finish helpers, the authenticate-request check, the ack/nak
   reader, the packet input dispatcher, the retry timeout, lower-down, init and the two open calls.
   The PAP state lives at +56 of the link object. */
typedef unsigned char Byte;
typedef struct Buffer {
    Byte *data;
    unsigned short length;
} Buffer;
typedef struct { Byte code; signed char id; short length; } Header;
typedef struct { char pad[9]; signed char retries, wait, timeout_retries; int timeout; } PapConfig;
typedef struct { Byte *user, *password; const char *message; } PapCreds;
struct Pap;
typedef struct { int w[4]; void (*fn)(struct Pap *); void *arg; } Timer;
typedef struct Pap {
    Byte state;
    signed char id;
    Byte flags;
    Byte retries;
    signed char max_retries, timeout_retries;
    Byte naks;
    signed char max_naks;
    short result;
    char pad10[2];
    struct Link *link;
    Timer timer;
    char pad40[4];
    PapConfig *config;
    PapCreds *creds;
} Pap;
typedef struct Link {
    Byte state;
    char pad1;
    Byte flags;
    char pad3;
    int lower;
    char pad8[48];
    Pap pap;
    char pad108[216 - 108];
    Byte *peer_name;
} Link;

extern Byte ppp_pap_pull_byte;
#define AUTH_BYTE (&ppp_pap_pull_byte)
#define AUTH_CREDS ((PapCreds *)0x0c8b5fcc)
#define AUTH_NAME ((Byte *)0x0c8b5fd8)
#define AUTH_PASSWORD ((Byte *)0x0c8b5ff9)
#define AUTH_MESSAGE ((Byte *)0x0c8b601a)
#define PAP_CONFIG ((PapConfig *)ppp_pap_protocol)
#define MSG_WELCOME ((const char *)ppp_pap_welcome_message)
#define MSG_INVALID ((const char *)ppp_pap_invalid_message)
#define MSG_TIMEOUT ((const char *)ppp_pap_timeout_message)
#define MSG_RETRY_EXCEEDED ((const char *)ppp_pap_retry_exceeded_message)

/* Next input byte: from the buffer while it holds more than one, else through net_buffer_read_bytes (-1 at the end). */
#define GET_BYTE(pp) ((pp) && *(pp) && (*(pp))->length > 1 ? (--(*(pp))->length, *(*(pp))->data++) \
    : READ_BYTE(pp))
#define READ_BYTE(pp) ((short)net_buffer_read_bytes((pp), AUTH_BYTE, 1) != 1 ? -1 : *AUTH_BYTE)

extern int network_ppp_is_abort(void);
extern void *memcpy(void *, const void *, unsigned int);
extern int strlen(const char *);
extern void retry_timer_disarm(Timer *);
extern void network_pp_set_timer(Timer *, int);
extern void network_pp_timerproc(void);
extern void handshake_store_slot(void);
extern void handshake_jump_slot(void);
extern void handshake_jump_step(void);
extern int stream_packet_decode_four_byte(Header *, Buffer **);
extern int network_pp_fsm_send(Pap *, int, int, Buffer *);
extern int network_pp_fsm_sendreq(Pap *);
extern void network_pp_fsm_close(void *);
extern void network_ppp_ready(Link *);
extern Buffer *net_buffer_acquire_reset(int);
extern int net_buffer_get_length(Buffer *);
extern void net_buffer_trim_length(Buffer **, int);
extern int net_buffer_read_bytes(Buffer **, void *, int);
extern Buffer *net_buffer_create_from_copy(const void *, int);
extern int net_buffer_peek_bytes(Buffer *, void *, int);
void ppp_pap_close_link(Pap *p);
void ppp_pap_retry_timeout(Pap *p);

short ppp_pap_wait_result(Pap *p)
{
    Link *link = p->link;
    p->result = 0;
    while (p->state != 5) {
        if (network_ppp_is_abort() || p->result || link->state == 4) {
            network_pp_fsm_close(p);
            ppp_pap_close_link(p);
            p->result = 0;
            return -1;
        }
        handshake_jump_slot();
        handshake_jump_step();
        network_pp_timerproc();
        handshake_store_slot();
    }
    return p->result = 0;
}

short ppp_pap_accept_credentials()
{
    return 0;
}

void *ppp_pap_build_request(Pap *p)
{
    PapCreds *c = p->creds;
    Buffer *b;
    Byte *d;
    int n, m;
    if (!c->user || !c->password)
        return 0;
    if (!(b = net_buffer_acquire_reset(0)))
        return 0;
    d = b->data;
    n = strlen((char *)c->user);
    *d++ = n;
    memcpy(d, c->user, n);
    d += n;
    m = strlen((char *)c->password);
    *d++ = m;
    memcpy(d, c->password, m);
    b->length += n + m + 2;
    return b;
}

void ppp_pap_close_link(Pap *p)
{
    Link *link = p->link;
    network_pp_fsm_close(&link->lower);
}

void ppp_pap_auth_done(Pap *p, int bits)
{
    Link *link = p->link;
    p->flags &= ~bits;
    if (!(p->flags & 0x30))
        p->state = 5;
    retry_timer_disarm(&p->timer);
    link->flags &= ~bits;
    network_ppp_ready(link);
}

short ppp_pap_handle_auth_request(Pap *p, Header *packet, Buffer *input)
{
    Byte *name = 0, *password = 0, *q;
    const char *message;
    Buffer *reply;
    int count, length, code, n;
    count = READ_BYTE(&input);
    if ((short)count != -1) {
        q = name = AUTH_NAME;
        n = count;
        while ((short)n-- > 0)
            *q++ = GET_BYTE(&input);
        *q = 0;
    }
    count = READ_BYTE(&input);
    if ((short)count != -1) {
        q = password = AUTH_PASSWORD;
        n = count;
        while ((short)n-- > 0)
            *q++ = GET_BYTE(&input);
        *q = 0;
    }
    if (!ppp_pap_accept_credentials(name, password)) {
        p->link->peer_name = name;
        message = MSG_WELCOME;
        code = 2;
    } else {
        message = MSG_INVALID;
        code = 3;
    }
    length = strlen(message);
    reply = net_buffer_create_from_copy(message, length);
    *(signed char *)reply->data = length - 1;
    network_pp_fsm_send(p, code, packet->id, reply);
    if ((short)code == 3) {
        if (p->naks > 0) --p->naks;
        else ppp_pap_close_link(p);
    }
    return (short)code != 2;
}

short ppp_pap_read_reply_message(Pap *p, Header *packet, Buffer *input)
{
    PapCreds *c = p->creds;
    int count;
    if (packet->id != p->id)
        return -1;
    count = READ_BYTE(&input);
    if ((short)count != -1) {
        if ((short)count) {
            short total = net_buffer_get_length(input);
            int length = net_buffer_peek_bytes(input, AUTH_MESSAGE, count);
            AUTH_MESSAGE[(short)length] = 0;
            c->message = (const char *)AUTH_MESSAGE;
            return (short)length < (short)count || (short)count < total;
        }
        return 0;
    }
    return -1;
}

void ppp_pap_input(Pap *p, Buffer *input)
{
    PapCreds *c = p->creds;
    Header h;
    stream_packet_decode_four_byte(&h, &input);
    h.length -= 4;
    net_buffer_trim_length(&input, h.length);
    switch (h.code) {
    case 1:
        if (!ppp_pap_handle_auth_request(p, &h, input))
            ppp_pap_auth_done(p, 16);
        break;
    case 2:
        if (!ppp_pap_read_reply_message(p, &h, input))
            ppp_pap_auth_done(p, 32);
        break;
    case 3:
        if (!ppp_pap_read_reply_message(p, &h, input)) {
            retry_timer_disarm(&p->timer);
            c->user = 0;
            c->password = 0;
            p->result = 1;
            p->state = 0;
        }
        break;
    }
}

void ppp_pap_retry_timeout(Pap *p)
{
    PapCreds *c = p->creds;
    if (p->retries > 0) {
        c->message = MSG_TIMEOUT;
        network_pp_fsm_sendreq(p);
    } else {
        c->message = MSG_RETRY_EXCEEDED;
        ppp_pap_close_link(p);
        p->result = 1;
    }
}

void ppp_pap_lower_down(Pap *p)
{
    PapCreds *c = p->creds;
    if (c) {
        p->flags = 0;
        switch (p->state) {
        case 2:
            retry_timer_disarm(&p->timer);
        case 5:
        case 1:
        case 6:
            p->state = 0;
            break;
        case 0:
            break;
        }
    }
}

void ppp_pap_noop_callback(void)
{
}

void ppp_pap_init(Link *link)
{
    Pap *p = &link->pap;
    Timer *t;
    if (p->creds)
        return;
    p->link = link;
    p->config = PAP_CONFIG;
    p->creds = AUTH_CREDS;
    p->max_retries = p->config->retries;
    p->max_naks = p->config->wait;
    p->timeout_retries = p->config->timeout_retries;
    p->state = 0;
    p->retries = p->max_retries;
    p->naks = p->max_naks;
    t = &p->timer;
    t->fn = ppp_pap_retry_timeout;
    t->arg = p;
    network_pp_set_timer(t, p->config->timeout);
}

void ppp_pap_auth_peer_begin(Link *link)
{
    Pap *p = &link->pap;
    p->state = 1;
    p->flags |= 16;
    link->flags |= 16;
    p->retries = p->max_retries;
}

int ppp_pap_auth_with_peer_begin(Link *link)
{
    Pap *p = &link->pap;
    p->state = 2;
    p->flags |= 32;
    link->flags |= 32;
    return 0;
}
