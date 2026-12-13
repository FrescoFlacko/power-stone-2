/* @unit 0c2ef3e4-0c2efc2c @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
struct com_buffer {
    union {
        volatile Uint16 all;
        struct {
            volatile Uint16 : 15;
            volatile Uint16 empty : 1;
        } bit;
    } status;
    volatile Uint16 length;
    volatile Uint8 data[128];
    union {
        volatile Uint16 slot[4];
        struct {
            volatile Uint16 first;
            volatile Uint16 second;
            volatile Uint16 third;
            volatile Uint16 fourth;
        } queue;
    } breaks;
};
struct com_memory {
    volatile Uint8 unk_0[60];
    volatile Uint16 mrblr;
    volatile Uint8 unk_3e;
    volatile Uint8 rx_index;
    volatile Uint8 tx_index;
    volatile Uint8 event_mask_lo;
    volatile Uint8 event_mask_hi;
    volatile Uint8 event_lo;
    volatile Uint8 event_hi;
    volatile Uint8 md_mask;
    volatile Uint8 md_ier;
    volatile Uint8 unk_47;
    volatile Uint8 unk_48;
    volatile Uint8 prio_char;
    union {
        volatile Uint8 byte[2 * 3];
        struct {
            volatile Uint8 stop_flags;
            volatile Uint8 stop_char;
            volatile Uint8 start_flags;
            volatile Uint8 start_char;
            volatile Uint8 escape_flags;
            volatile Uint8 escape_char;
        } entry;
    } cchar;
    volatile Uint8 prio_count;
    volatile Uint8 prio[16];
    volatile Uint8 cmd_count;
    volatile Uint8 cmd[16];
    volatile Uint8 baud;
    volatile Uint8 lcr;
    volatile Uint8 mcr;
    volatile Uint8 msr;
    volatile Uint8 mode;
    struct com_buffer rx[8];
    struct com_buffer tx[8];
    volatile Uint8 speed;
    volatile Uint8 command_tx[128];
    volatile Uint8 command_rx[128];
};
extern struct com_memory modem_com_memory;
extern void modem_dte_set_interface(Uint8 type, Uint8 speed, Uint8 format, Uint8 flow,
                           Uint8 esc, Uint8 guard_time, Uint8 xon, Uint8 xoff,
                           Uint8 rx_break_type);
extern void modem_dte_program_escape(void);
extern void modem_dte_stop_escape(void);
extern void modem_dte_send_next_break(void);
extern void modem_dte_generate_irq(Uint16 event);
extern void modem_dte_invoke_tx_callback(void);
extern void modem_dte_invoke_rx_callback(void);
extern Uint8 modem_bmr_registers[33];
extern Uint32 modem_rate_reset_source;
extern Uint16 modem_dte_inactivity_timer;
extern void modem_parity_adjust(Uint8 *byte);
extern Uint8 speed_of_AT, modem_at_format, prsc_100;
extern Uint8 modem_next_dte_type;
extern Uint8 modem_speed_bak;
extern Uint8 modem_format_bak;
extern Uint8 modem_flwctl_bak;
extern Uint8 modem_sreg_2_bak;
extern Uint8 modem_sreg_12_bak;
extern Uint8 modem_xon_bak;
extern Uint8 modem_xoff_bak;
extern Uint8 modem_rx_break_type_bak;
extern Uint8 modem_dte_sreg_2;
extern Uint8 modem_dte_sreg_12;
extern Uint16 modem_dte_brk_len;
extern Uint16 modem_mess_cnt;
extern Uint8 modem_mess_buffer[2000];
extern Uint8 *modem_mess_topp;
extern Uint8 *modem_mess_read;
extern Uint8 *modem_mess_write;
extern Uint32 modem_esc_tout;
extern Uint8 modem_break_flags;
extern Uint8 modem_dte_tx_cnt;
extern Uint8 modem_dte_rx_cnt;
extern Uint8 modem_dte_rx_read;
extern Uint8 modem_dte_tx_read;
extern Uint8 modem_dte_tx_write;
extern Uint8 modem_dte_rx_write;
extern Uint8 modem_md_int_mask_mcr;
extern Uint8 modem_init_mem;
extern Uint8 modem_close_port;
extern void modem_break_check(void);
extern char modem_ties_validate_byte(Uint8 byte);
extern void modem_configure_rate_and_format(Uint8 speed, Uint8 format);
extern void modem_tci_receive_command_byte(Uint8 byte);
extern Uint8 modem_vxd_md_ier_shaddow;
extern Uint8 modem_vxd_rate_shaddow;
extern Uint8 modem_vxd_lcr_shaddow;
extern Uint8 modem_vxd_mcr_shaddow;
void modem_com_memory_interrupt(void);
void modem_init_com_memory(void);
void modem_empty_messg_buffer(void);
void modem_update_pc_rx_cnt(void);
void modem_update_pc_tx_cnt(void);
void modem_rx_cmd_buff_rdy(void);
void modem_save_rate(unsigned char baud);
void modem_save_lcr(void);
void modem_update_rate_select(void);
void modem_poll_carrier_timers(void);
void modem_poll_signal_edge(void);
void modem_escape_code(void);
void modem_reset_esc_seq(void);

void modem_com_memory_interrupt(void)
{
    Uint8 *pending = &modem_vxd_md_ier_shaddow;
    volatile struct com_memory *port = &modem_com_memory;
    *pending = port->md_ier;
    if (*pending == 0xff) {
        modem_init_mem = 0;
        modem_init_com_memory();
        port->md_ier = 0;
        return;
    }
    port->md_ier = 0;
    if (!(port->md_mask & 0x40) && (*pending & 0x40)) {
        if (modem_vxd_rate_shaddow != port->baud) {
            modem_save_rate(port->baud);
        }
        if (modem_vxd_mcr_shaddow != port->mcr) {
            modem_poll_signal_edge();
        }
    }
    if (!(port->md_mask & 0x01) && (*pending & 0x01)) {
        modem_update_pc_rx_cnt();
    }
    if (!(port->md_mask & 0x02) && (*pending & 0x02)) {
        modem_update_pc_tx_cnt();
    }
    if (!(port->md_mask & 0x08) && (*pending & 0x08)) {
        modem_dte_stop_escape();
    }
    if (!(port->md_mask & 0x10) && (*pending & 0x10)) {
        modem_empty_messg_buffer();
    }
    if (!(port->md_mask & 0x20) && (*pending & 0x20)) {
        modem_rx_cmd_buff_rdy();
    }
    if (!(port->md_mask & 0x80) && (*pending & 0x80)) {
        modem_save_lcr();
    }
}

void modem_init_com_memory(void)
{
    Uint8 i;
    modem_close_port = 0;
    modem_com_memory.mrblr = 128;
    modem_com_memory.unk_3e = 0;
    modem_com_memory.md_mask = 0;
    modem_com_memory.unk_48 = 0;
    modem_com_memory.cchar.entry.stop_char = 0xff;
    modem_com_memory.cchar.entry.stop_flags = (Uint8)~0x40;
    modem_com_memory.cchar.entry.start_char = 0xff;
    modem_com_memory.cchar.entry.start_flags = (Uint8)~0x40;
    modem_com_memory.cchar.entry.escape_char = 0xff;
    modem_com_memory.cchar.entry.escape_flags = (Uint8)~0x40;
    modem_com_memory.prio_count = 0;
    modem_com_memory.msr = 0x10;
    modem_com_memory.mode = 0x02;
    for (i = 0; i < 16; ++i) {
        modem_com_memory.prio[i] = 0;
    }
    modem_mess_read = modem_mess_buffer;
    modem_mess_write = modem_mess_buffer;
    modem_mess_topp = modem_mess_buffer + 2000 - 1;
    modem_mess_cnt = 0;
    for (i = 0; i < 8; ++i) {
        modem_com_memory.tx[i].status.all = (Uint8)~0x04;
        modem_com_memory.tx[i].length = 0;
    }
    modem_dte_rx_cnt = 0;
    modem_dte_rx_read = 0;
    modem_dte_rx_write = 0;
    modem_dte_tx_cnt = 0;
    modem_dte_tx_read = 0;
    modem_dte_tx_write = 0;
    modem_vxd_rate_shaddow = 23;
    modem_vxd_lcr_shaddow = 0x01 | 0x02;
    modem_vxd_mcr_shaddow = 0;
    modem_com_memory.event_lo = 0;
    modem_com_memory.event_hi = 0;
    modem_init_mem = 1;
}

void modem_empty_messg_buffer(void)
{
    volatile struct com_memory *port;
    Uint8 i;
    modem_dte_inactivity_timer = 0;
    port = &modem_com_memory;
    port->prio_count = 0;
    if (modem_mess_cnt == 0) {
        if (modem_next_dte_type == 11) {
            modem_dte_set_interface(modem_next_dte_type, modem_speed_bak, modem_format_bak,
                                  modem_flwctl_bak, modem_sreg_2_bak, modem_sreg_12_bak, modem_xon_bak,
                                  modem_xoff_bak, modem_rx_break_type_bak);
        }
    } else {
        i = 0;
        while (i < 16 && modem_mess_cnt != 0) {
            port->prio[i++] = *modem_mess_read;
            modem_mess_read++;
            if (modem_mess_read > modem_mess_topp) {
                modem_mess_read = modem_mess_buffer;
            }
            --modem_mess_cnt;
        }
        port->prio_count = i;
        modem_dte_generate_irq(0x0004);
    }
}

void modem_update_pc_rx_cnt(void)
{
    Uint8 last;
    register Uint16 length;
    volatile struct com_memory *port;
    register volatile struct com_buffer *packet;
    port = &modem_com_memory;
    packet = &port->rx[modem_dte_rx_write];
    length = packet->length;
        last = packet->data[length - 1];
        modem_dte_inactivity_timer = 0;
        if ((port->rx[modem_dte_rx_write].status.all & 0x04) &&
            (last & 0x7f) == modem_dte_sreg_2) {
            modem_escape_code();
        } else {
            modem_dte_stop_escape();
        }
        if (!((*(volatile Uint8 *)(modem_bmr_registers + (21))) & 0x01) &&
            (((*(volatile Uint8 *)(modem_bmr_registers + (14))) & 0x20) || !(modem_md_int_mask_mcr & 0x80)) &&
            (last & 0x7f) == modem_dte_sreg_2) {
            (*(volatile Uint8 *)(modem_bmr_registers + (14))) |= 0x01;
        }
        if ((((*(volatile Uint8 *)(modem_bmr_registers + (14))) & 0x01) || ((*(volatile Uint8 *)(modem_bmr_registers + (14))) & 0x02)) &&
            (last & 0x7f) != modem_dte_sreg_2 && ((*(volatile Uint8 *)(modem_bmr_registers + (21))) & 0x04)) {
            (*(volatile Uint8 *)(modem_bmr_registers + (14))) &= (Uint8)~(0x01 | 0x02);
            (*(volatile Uint8 *)(modem_bmr_registers + (21))) &= (Uint8)~(0x01 | 0x02 | 0x04 | 0x08 | 0x10);
        }
    modem_dte_rx_write = (modem_dte_rx_write + 1) & (8 - 1);
    ++modem_dte_rx_cnt;
    modem_dte_invoke_rx_callback();
}

void modem_update_pc_tx_cnt(void)
{
    modem_com_memory.tx[modem_dte_tx_read].length = 0;
    modem_dte_inactivity_timer = 0;
    modem_dte_tx_read = (modem_dte_tx_read + 1) & (8 - 1);
    if (modem_dte_tx_cnt) {
        --modem_dte_tx_cnt;
    }
    if (modem_com_memory.tx[modem_dte_tx_read].breaks.queue.first != 0) {
        modem_dte_send_next_break();
    }
    modem_dte_invoke_tx_callback();
}

void modem_rx_cmd_buff_rdy(void)
{
    Uint8 command[16 + 1];
    Uint8 i;
    if (modem_com_memory.cmd_count ? 1 : 0) {
        modem_dte_inactivity_timer = 0;
        for (i = 0; i < modem_com_memory.cmd_count; ++i) {
            command[i + 1] = modem_com_memory.cmd[i];
        }
        command[0] = modem_com_memory.cmd_count;
        for (i = 1; i <= command[0]; ++i) {
            modem_parity_adjust(&command[i]);
            modem_tci_receive_command_byte(command[i]);
        }
        modem_dte_generate_irq(0x0008);
    }
}

void modem_save_rate(unsigned char baud)
{
    Uint8 *shadow;
    volatile struct com_memory *port;
    modem_configure_rate_and_format(baud, modem_at_format);
    port = &modem_com_memory;
    shadow = &modem_vxd_rate_shaddow;
    *shadow = port->baud;
    port->speed = *shadow;
    modem_dte_generate_irq(0x0800);
}

void modem_save_lcr(void)
{
    volatile struct com_memory *port = &modem_com_memory;
    if ((port->lcr & 0x40) == (modem_vxd_lcr_shaddow & 0x40)) {
        modem_update_rate_select();
    } else if (!(port->mode & 0x02)) {
        modem_poll_carrier_timers();
    }
    modem_vxd_lcr_shaddow = port->lcr;
}

void modem_update_rate_select(void)
{
    Uint8 format = 16;
    Uint8 lcr = modem_com_memory.lcr;
    if (!(lcr & 0x01) && (lcr & 0x02)) {
        if (!(lcr & 0x20) && (lcr & 0x08)) {
            if (lcr & 0x10) {
                format = 12;
            } else {
                format = 13;
            }
        } else if (!(lcr & 0x08) || !(lcr & 0x10)) {
            format = 8;
        }
    }
    if (format != modem_at_format) {
        modem_configure_rate_and_format(modem_com_memory.baud, format);
    }
}

void modem_poll_carrier_timers(void)
{
    if (modem_com_memory.lcr & 0x40) {
        modem_dte_stop_escape();
        modem_dte_inactivity_timer = 0;
        if (!(modem_break_flags & 0x01)) {
            modem_break_flags |= 0x01;
            modem_dte_brk_len = 0;
            modem_break_flags &= (Uint8)~0x10;
        }
    } else if ((modem_break_flags & 0x01) == 0x01) {
        modem_break_flags |= 0x10;
        modem_break_check();
    }
}

void modem_poll_signal_edge(void)
{
    volatile struct com_memory *port = &modem_com_memory;
    if ((port->mcr & 0x80) != (modem_vxd_mcr_shaddow & 0x80) &&
        (port->mcr & 0x80) && !(modem_md_int_mask_mcr & 0x80)) {
        modem_dte_program_escape();
    }
    modem_vxd_mcr_shaddow = port->mcr;
}

void modem_escape_code(void)
{
    Uint32 now;
    Uint8 deadline;
    Uint8 last;
    if (now = modem_rate_reset_source, (*(volatile Uint8 *)(modem_bmr_registers + (21))) & 0x01) {
        deadline = modem_esc_tout + (modem_dte_sreg_12 * 2);
        if (deadline > now) {
            modem_esc_tout = now;
            return;
        }
        if (deadline <= now) {
            (*(volatile Uint8 *)(modem_bmr_registers + (21))) &= (Uint8)~0x01;
        }
    }
    if ((*(volatile Uint8 *)(modem_bmr_registers + (21))) & 0x02) {
        volatile struct com_buffer *packet;
        Uint16 length = (packet = &modem_com_memory.rx[modem_dte_rx_write])->length;
        last = packet->data[length - 1];
        if (modem_ties_validate_byte(last)) {
            return;
        }
        if (!modem_ties_validate_byte(last)) {
            (*(volatile Uint8 *)(modem_bmr_registers + (14))) &= (Uint8)~(0x01 | 0x02);
            (*(volatile Uint8 *)(modem_bmr_registers + (21))) &= (Uint8)~(0x01 | 0x02 | 0x04 | 0x08 | 0x10);
            (*(volatile Uint8 *)(modem_bmr_registers + (14))) |= 0x01;
            return;
        }
    }
    if ((*(volatile Uint8 *)(modem_bmr_registers + (14))) & 0x02) {
        if ((*(volatile Uint8 *)(modem_bmr_registers + (21))) & 0x08) {
            modem_reset_esc_seq();
            return;
        }
        modem_esc_tout = modem_rate_reset_source;
        (*(volatile Uint8 *)(modem_bmr_registers + (21))) |= 0x10 | 0x08 | 0x04;
    } else if ((*(volatile Uint8 *)(modem_bmr_registers + (14))) & 0x01) {
        (*(volatile Uint8 *)(modem_bmr_registers + (14))) |= 0x02;
    } else {
        (*(volatile Uint8 *)(modem_bmr_registers + (14))) |= 0x01;
    }
}

void modem_reset_esc_seq(void)
{
    (*(volatile Uint8 *)(modem_bmr_registers + (21))) &= (Uint8)~0x10;
    modem_dte_stop_escape();
    (*(volatile Uint8 *)(modem_bmr_registers + (21))) |= 0x01;
    modem_esc_tout = modem_rate_reset_source;
}
