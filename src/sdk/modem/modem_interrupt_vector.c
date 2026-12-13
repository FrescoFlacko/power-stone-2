/* @unit 0c2efc2c-0c2efdec @fill 00 @shc 5.0r26 -extra=a=400 */
struct com_memory {
    volatile unsigned char unk_0[65];
    volatile unsigned char event_mask_lo;
    volatile unsigned char event_mask_hi;
    volatile unsigned char event_lo;
    volatile unsigned char event_hi;
};
struct SCC_PC {
    volatile unsigned char entering_command;
    volatile unsigned long speed;
    struct CommonMemoryInformation *cmi;
    volatile struct com_memory *mem;
};
struct interrupt_bits {
    unsigned short : 4;
    unsigned short speed : 1;
    unsigned short reset_buffers : 1;
    unsigned short restart : 1;
    unsigned short receive_break : 1;
    unsigned short control_chars : 1;
    unsigned short receive_length : 1;
    unsigned short modem_status : 1;
    unsigned short mode : 1;
    unsigned short command_done : 1;
    unsigned short priority : 1;
    unsigned short : 2;
    unsigned short idle : 1;
};
struct interrupt_register {
    struct interrupt_bits bits;
    unsigned char *low;
    unsigned char *high;
    unsigned short *word;
};

extern struct SCC_PC *modem_scc_pc;
void modem_scc_delta_md(struct SCC_PC *scc);
void modem_scc_rx_cmd_buffer_done(struct SCC_PC *scc);
void modem_scc_delta_msr(struct SCC_PC *scc);
void modem_scc_delta_mrblr(struct SCC_PC *scc);
void modem_scc_delta_cchar(struct SCC_PC *scc);
void modem_scc_rx_break(struct SCC_PC *scc);
void modem_scc_reset_bd(struct SCC_PC *scc);
void modem_scc_restart_device(struct SCC_PC *scc);
void modem_scc_delta_device_rate(struct SCC_PC *scc);
void modem_scc_signal_idle_state(struct SCC_PC *scc);

#pragma inline(interrupt_register_init)
static struct interrupt_register *
interrupt_register_init(struct interrupt_register *reg)
{
    reg->word = (unsigned short *)&reg->bits;
    reg->high = (unsigned char *)reg->word;
    reg->low = reg->high++;
    return reg;
}

#define UNMASKED(field) (event.bits.field && !mask.bits.field)

void modem_comm_interrupt_dispatch(void)
{
    struct interrupt_register event;
    struct interrupt_register mask;

    interrupt_register_init(&event);
    interrupt_register_init(&mask);
    *event.low = modem_scc_pc->mem->event_lo;
    *event.high = modem_scc_pc->mem->event_hi;
    modem_scc_pc->mem->event_lo = 0;
    modem_scc_pc->mem->event_hi = 0;
    *mask.low = modem_scc_pc->mem->event_mask_lo;
    *mask.high = modem_scc_pc->mem->event_mask_hi;
    if (UNMASKED(mode)) {
        modem_scc_delta_md(modem_scc_pc);
    }
    if (UNMASKED(priority)) {
        /* SA2 int_vect.c authentic empty priority block */
    }
    if (UNMASKED(command_done)) {
        modem_scc_rx_cmd_buffer_done(modem_scc_pc);
    }
    if (UNMASKED(modem_status)) {
        modem_scc_delta_msr(modem_scc_pc);
    }
    if (UNMASKED(receive_length)) {
        modem_scc_delta_mrblr(modem_scc_pc);
    }
    if (UNMASKED(control_chars)) {
        modem_scc_delta_cchar(modem_scc_pc);
    }
    if (UNMASKED(receive_break)) {
        modem_scc_rx_break(modem_scc_pc);
    }
    if (UNMASKED(reset_buffers)) {
        modem_scc_reset_bd(modem_scc_pc);
    }
    if (UNMASKED(restart)) {
        modem_scc_restart_device(modem_scc_pc);
    }
    if (UNMASKED(speed)) {
        modem_scc_delta_device_rate(modem_scc_pc);
    }
    if (event.bits.idle && !mask.bits.idle) {
        modem_scc_signal_idle_state(modem_scc_pc);
    }
}
