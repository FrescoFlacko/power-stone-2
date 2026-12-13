/* @unit 0c2d8734-0c2d8cfc @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned long size_t;
void *memcpy(void *s1, const void *s2, size_t n);
struct com_buffer {
    union {
        volatile unsigned short all;
        struct {
            volatile unsigned short : 15;
            volatile unsigned short empty : 1;
        } bit;
    } status;
    volatile unsigned short length;
    volatile unsigned char data[128];
    union {
        volatile unsigned short slot[4];
        struct {
            volatile unsigned short first;
            volatile unsigned short second;
            volatile unsigned short third;
            volatile unsigned short fourth;
        } queue;
    } breaks;
};
struct com_memory {
    volatile unsigned char unk_0[60];
    volatile unsigned short mrblr;
    volatile unsigned char unk_3e;
    volatile unsigned char rx_index;
    volatile unsigned char tx_index;
    volatile unsigned char event_mask_lo;
    volatile unsigned char event_mask_hi;
    volatile unsigned char event_lo;
    volatile unsigned char event_hi;
    volatile unsigned char md_mask;
    volatile unsigned char md_ier;
    volatile unsigned char unk_47;
    volatile unsigned char unk_48;
    volatile unsigned char prio_char;
    union {
        volatile unsigned char byte[2 * 3];
        struct {
            volatile unsigned char stop_flags;
            volatile unsigned char stop_char;
            volatile unsigned char start_flags;
            volatile unsigned char start_char;
            volatile unsigned char escape_flags;
            volatile unsigned char escape_char;
        } entry;
    } cchar;
    volatile unsigned char prio_count;
    volatile unsigned char prio[16];
    volatile unsigned char cmd_count;
    volatile unsigned char cmd[16];
    volatile unsigned char baud;
    volatile unsigned char lcr;
    volatile unsigned char mcr;
    volatile unsigned char msr;
    volatile unsigned char mode;
    struct com_buffer rx[8];
    struct com_buffer tx[8];
    volatile unsigned char speed;
    volatile unsigned char command_tx[128];
    volatile unsigned char command_rx[128];
};
struct Md {
    union {
        unsigned char byte;
        struct {
            unsigned char lcr : 1;
            unsigned char mcr : 1;
            unsigned char cmd : 1;
            unsigned char prio_sent : 1;
            unsigned char cchar : 1;
            unsigned char : 1;
            unsigned char tx : 1;
            unsigned char rx : 1;
        } bits;
    } value;
    unsigned char *ref;
};
struct cmi_mode {
    union {
        unsigned char byte;
        struct {
            unsigned char : 3;
            unsigned char int_off : 1;
            unsigned char unk_bit3 : 1;
            unsigned char hold_out : 1;
            unsigned char command : 1;
            unsigned char hold_in : 1;
        } bits;
    } value;
    unsigned char *ref;
};
struct SCC_Status {
    union {
        unsigned char byte;
        struct {
            unsigned char : 1;
            unsigned char idle : 1;
            unsigned char : 6;
        } bits;
    } value;
    unsigned char *ref;
};
struct cmi_cchar {
    union {
        struct {
            unsigned char ch;
            unsigned char flags;
        } bytes;
        struct {
            unsigned short end : 1;
            unsigned short reject : 1;
            unsigned short : 6;
            unsigned short ch : 8;
        } bits;
    } value;
    unsigned char *ref_0;
    unsigned char *ref_1;
};
union cmi_lcr {
    unsigned char byte;
    struct {
        unsigned char : 2;
        unsigned char parity : 3;
        unsigned char : 3;
    } bits;
};
struct Buffer_Descriptor_Pointer {
    unsigned char rx_index;
    unsigned char tx_index;
    unsigned short rx_count;
    unsigned short unk_4;
    unsigned char unk_6;
    unsigned char unk_7;
};
struct CommonMemoryInformation {
    unsigned short unk_0;
    unsigned char unk_2;
    unsigned char unk_3;
    struct com_memory *mem;
    unsigned int mrblr;
    struct cmi_cchar cchar[3];
    struct cmi_mode mode;
    struct Md md_mask;
    union cmi_lcr lcr;
    unsigned char cchar_on;
    struct Buffer_Descriptor_Pointer descriptor;
    struct Buffer_Descriptor_Pointer *bd;
    struct SCC_Status status;
    unsigned char flush_out;
    unsigned char flush_in;
};
struct SCC_PC {
    volatile unsigned char entering_command;
    volatile unsigned long speed;
    struct CommonMemoryInformation *cmi;
    volatile struct com_memory *mem;
};
void modem_scc_fill_rx_buffer(struct SCC_PC *scc, unsigned char *data, unsigned int length,
                          unsigned int *written);
void modem_scc_tx_prio_char_buffer(struct SCC_PC *scc);
void modem_scc_close_buffer_timeout(struct SCC_PC *scc);
void modem_scc_close_tx_buffer(struct SCC_PC *scc, unsigned char unused);
void modem_scc_rx_in_cmd_mode(struct SCC_PC *scc);
unsigned short modem_scc_swap_byte(struct SCC_PC *scc, unsigned short value);
struct ddalDataTransfer {
    unsigned char *data;
    unsigned int length;
};
typedef struct ddal_result ddal_result_t;
struct ddal_result {
    unsigned int length;
    unsigned int remaining;
};
extern struct SCC_PC *modem_scc_pc;
ddal_result_t *modem_dte_get_tx_transfer(struct ddalDataTransfer *transfer);
ddal_result_t *modem_dte_set_rx_transfer(struct ddalDataTransfer *transfer);
void modem_pacing_bind_queues(void);
void modem_pacing_service_output(void);
void modem_pacing_service_input(void);
typedef struct PacingInQ PacingInQ_t;
struct PacingInQ {
    unsigned char buffer[0x100];
    unsigned char queue[0x400];
    unsigned short left;
    unsigned short next;
    unsigned char *read;
    unsigned char *write;
    unsigned int remainder;
};
typedef struct PacingOutQ PacingOutQ_t;
struct PacingOutQ {
    unsigned char queue[0x400];
    unsigned char *head;
    unsigned char *tail;
    unsigned int held;
};
void modem_pacing_clear_queue_bindings(void);
PacingInQ_t *modem_pacing_reset_input_queue(struct PacingInQ *in);
void modem_pacing_destroy_input_queue();
unsigned char modem_pacing_tick_input_queue(struct PacingInQ *in);
unsigned char modem_pacing_stage_scc_tx_buffer(struct PacingInQ *in);
unsigned char modem_pacing_fill_host_queue(struct PacingInQ *in);
PacingOutQ_t *modem_pacing_reset_output_queue(struct PacingOutQ *out);
void modem_pacing_destroy_output_queue();
unsigned char modem_pacing_tick_output_queue(struct PacingOutQ *out);
unsigned char modem_pacing_move_output_queue(struct PacingOutQ *out);
unsigned int modem_pacing_count_receive_space();
void modem_pacing_set_event(unsigned char event);
unsigned char modem_pacing_get_event(void);
void modem_pacing_main_event_pending(void);
void modem_pacing_init_static_queues(void);
void modem_pacing_finish_static_queues(void);
extern struct PacingInQ Static_PacingInQ;
extern struct PacingOutQ Static_PacingOutQ;
extern const unsigned int modem_pacing_rates[];
extern volatile unsigned char modem_pacing_event;
extern unsigned int modem_pacing_ms;
extern struct PacingInQ *pacing_in;
extern struct PacingOutQ *pacing_out;

void modem_pacing_bind_queues(void)
{
    pacing_in = &Static_PacingInQ;
    pacing_out = &Static_PacingOutQ;
}

void modem_pacing_clear_queue_bindings(void)
{
    pacing_in = ((void *)0);
    pacing_out = ((void *)0);
}

void modem_pacing_service_output(void)
{
    modem_pacing_ms = 9;
    if (modem_scc_pc->cmi->mode.value.bits.command == 0) {
        modem_pacing_tick_output_queue(pacing_out);
    } else {
        modem_scc_rx_in_cmd_mode(modem_scc_pc);
    }
}

void modem_pacing_service_input(void)
{
    if (modem_scc_pc->cmi->mode.value.bits.command == 0) {
        modem_pacing_tick_input_queue(pacing_in);
    } else {
        modem_scc_tx_prio_char_buffer(modem_scc_pc);
    }
}

PacingInQ_t *modem_pacing_reset_input_queue(struct PacingInQ *in)
{
    in->left = 0;
    in->next = 0;
    in->remainder = 0;
    in->read = in->write = in->queue;
    return in;
}

void modem_pacing_destroy_input_queue()
{
}

unsigned char modem_pacing_tick_input_queue(struct PacingInQ *in)
{
    if (modem_scc_pc->cmi->mode.value.bits.hold_in) {
        return 0;
    }
    if (modem_scc_pc->cmi->flush_in) {
        in->read = in->write = in->queue;
        in->next = in->left = 0;
        in->remainder = 0;
    }
    modem_scc_pc->cmi->flush_in = 0;
    modem_pacing_fill_host_queue(in);
    return 1;
}

unsigned char modem_pacing_stage_scc_tx_buffer(struct PacingInQ *in)
{
    unsigned char moved;
    if (!modem_scc_pc->mem->tx[modem_scc_pc->cmi->bd->tx_index].status.bit.empty) {
        in->left = modem_scc_swap_byte(
            modem_scc_pc, modem_scc_pc->mem->tx[modem_scc_pc->cmi->bd->tx_index].length);
        memcpy(in->buffer,
               (unsigned char *)modem_scc_pc->mem->tx[modem_scc_pc->cmi->bd->tx_index].data,
               in->left);
        in->next = 0;
        modem_scc_close_tx_buffer(modem_scc_pc, 1);
        moved = 1;
    } else {
        moved = 0;
    }
    return moved;
}

unsigned char modem_pacing_fill_host_queue(struct PacingInQ *in)
{
    struct ddalDataTransfer transfer;
    struct ddal_result *result;
    unsigned int queued = 0;
    unsigned int budget;
    unsigned int scaled;
    unsigned int i;
    unsigned char *to;
    unsigned short from;
    if (in->read != in->write) {
        queued = in->write - in->read;
    }
    scaled = modem_pacing_ms * modem_pacing_rates[modem_scc_pc->speed];
    budget = scaled / 1000;
    in->remainder += scaled % 1000;
    if (in->remainder >= 1000) {
        budget++;
        in->remainder -= 1000;
    }
    if (modem_scc_pc->entering_command) {
        budget = 0x80;
    }
    while (queued != budget) {
        if (in->left == 0) {
            if (modem_scc_pc->entering_command) {
                break;
            }
            if (!modem_pacing_stage_scc_tx_buffer(in)) {
                break;
            }
        }
        from = in->next;
        while (in->left != 0) {
            if (in->write - in->queue == 0x400 - 1) {
                break;
            }
            if (modem_scc_pc->cmi->mode.value.bits.hold_in) {
                return 1;
            }
            *in->write++ = in->buffer[from];
            queued++;
            in->next++;
            in->left--;
            if (queued == budget) {
                break;
            }
            from++;
        }
        if (in->write - in->queue == 0x400 - 1) {
            break;
        }
    }
    if (queued > 0) {
        transfer.data = in->read;
        transfer.length = queued;
        result = modem_dte_set_rx_transfer(&transfer);
        if (result->length != queued) {
            to = in->queue;
            in->read += result->length;
            i = result->length;
            while (i < queued) {
                *to++ = *in->read++;
                i++;
            }
            in->read = in->queue;
            in->write = in->queue + queued - result->length;
        } else {
            in->read = in->write = in->queue;
        }
    }
    return 0;
}

PacingOutQ_t *modem_pacing_reset_output_queue(struct PacingOutQ *out)
{
    out->head = out->tail = out->queue;
    out->held = 0;
    return out;
}

void modem_pacing_destroy_output_queue()
{
}

unsigned char modem_pacing_tick_output_queue(struct PacingOutQ *out)
{
    if (modem_scc_pc->cmi->mode.value.bits.hold_out) {
        return 0;
    }
    if (modem_scc_pc->cmi->flush_out) {
        out->head = out->tail = out->queue;
        out->held = 0;
    }
    modem_pacing_move_output_queue(out);
    modem_scc_pc->cmi->flush_out = 0;
    return 1;
}

unsigned char modem_pacing_move_output_queue(struct PacingOutQ *out)
{
    struct ddal_result none;
    struct ddalDataTransfer transfer;
    struct ddal_result *result;
    unsigned int written;
    unsigned int budget;
    unsigned int room;
    unsigned int total;
    unsigned int scaled;
    struct SCC_PC *scc;
    written = 0, scc = modem_scc_pc;
    if (*scc->cmi->mode.ref && !scc->cmi->mode.value.bits.unk_bit3) {
        return 1;
    }
    scaled = modem_pacing_ms * modem_pacing_rates[scc->speed];
    budget = scaled / 1000;
    room = modem_pacing_count_receive_space(out);
    if (out->held + budget > room) {
        if (out->held > room) {
            budget = 0;
        } else {
            budget = room - out->held;
        }
    }
    if (budget != 0) {
        transfer.data = out->tail;
        if (out->held + budget >= 0x400) {
            budget = 0x400 - out->held;
        }
        transfer.length = budget;
        result = modem_dte_get_tx_transfer(&transfer);
    } else {
        result = &none;
        result->remaining = 1;
        result->length = 0;
    }
    total = result->length + out->held;
    out->held = 0;
    modem_scc_fill_rx_buffer(modem_scc_pc, out->head, total, &written);
    out->head += written;
    if (written != total) {
        out->held = total - written;
        out->tail = out->queue + out->held;
        memcpy(out->queue, out->head, out->held);
        out->head = out->queue;
        return 4;
    }
    out->head = out->tail = out->queue;
    modem_scc_close_buffer_timeout(modem_scc_pc);
    return 0;
}

unsigned int modem_pacing_count_receive_space()
{
    unsigned char i;
    unsigned int total = 0;
    i = modem_scc_pc->cmi->bd->rx_index;
    while (modem_scc_pc->mem->rx[i].status.bit.empty) {
        if (i == modem_scc_pc->cmi->bd->rx_index) {
            total += modem_scc_pc->cmi->mrblr - modem_scc_pc->cmi->bd->rx_count - 1;
        } else {
            total += modem_scc_pc->cmi->mrblr;
        }
        i++;
        if (i == 8) {
            i = 0;
        }
        if (i == modem_scc_pc->cmi->bd->rx_index) {
            break;
        }
    }
    return total;
}

void modem_pacing_set_event(unsigned char event)
{
    modem_pacing_event = event;
}

unsigned char modem_pacing_get_event(void)
{
    return modem_pacing_event;
}

/* This adjacent original entry is not in the frozen function inventory. */
void modem_pacing_main_event_pending(void)
{
    if (modem_pacing_event == 1) {
    }
}

void modem_pacing_init_static_queues(void)
{
    modem_pacing_reset_input_queue(&Static_PacingInQ);
    modem_pacing_reset_output_queue(&Static_PacingOutQ);
}

/* The original teardown calls stage the queue pointer even though the
 * empty callees do not consume it. */
void modem_pacing_finish_static_queues(void)
{
    modem_pacing_destroy_output_queue(&Static_PacingOutQ);
    modem_pacing_destroy_input_queue(&Static_PacingInQ);
}
