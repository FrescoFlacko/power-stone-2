/* @unit 0c2d69a4-0c2d7940 @fill 00 @shc 5.0r26 -extra=a=400 */
/* Adapted from the SA2 SDK dte_vxd.c reference. */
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
extern struct com_memory modem_com_memory;
extern unsigned char modem_bmr_registers[33];
extern unsigned int modem_transfer_tick;
extern void modem_setup_timer(unsigned int *deadline, unsigned int ticks);
extern char modem_timer_expired(unsigned int deadline);
extern void modem_comm_interrupt_dispatch(void);
extern unsigned char modem_next_dte_type;
extern unsigned char modem_speed_bak;
extern unsigned char modem_format_bak;
extern unsigned char modem_flwctl_bak;
extern unsigned char modem_sreg_2_bak;
extern unsigned char modem_sreg_12_bak;
extern unsigned char modem_xon_bak;
extern unsigned char modem_xoff_bak;
extern unsigned char modem_rx_break_type_bak;
extern unsigned char dte_type;
extern unsigned char dte_speed;
extern unsigned char dte_format;
extern unsigned char dte_flwctl;
extern unsigned char modem_dte_sreg_2;
extern unsigned char modem_dte_sreg_12;
extern unsigned char dte_xon;
extern unsigned char dte_xoff;
extern unsigned char dte_rx_break_type;
extern unsigned char remote_dialog_rx_ctr;
extern unsigned char remote_dialog_tx_ctr;
extern unsigned int dte_timer;
extern unsigned int dte_delay_timer;
extern unsigned short dte_char_length;
extern unsigned short modem_dte_bk_time;
extern unsigned short modem_mess_cnt;
extern unsigned char modem_mess_buffer[2000];
extern unsigned char *modem_mess_topp;
extern unsigned char *modem_mess_read;
extern unsigned char *modem_mess_write;
extern unsigned int modem_esc_tout;
extern unsigned char SCC_FLAGS;
extern unsigned char modem_break_flags;
extern unsigned char modem_dte_tx_cnt;
extern unsigned char modem_dte_rx_cnt;
extern unsigned char modem_dte_rx_read;
extern unsigned char modem_dte_tx_read;
extern unsigned char modem_dte_tx_write;
extern unsigned char modem_dte_rx_write;
extern unsigned char modem_md_int_mask_mcr;
extern volatile unsigned char *status_esc_code_ptr;
extern unsigned char FORGET_BREAKS;
extern unsigned char modem_init_mem;
extern unsigned char CC_FLAGS;
extern unsigned char modem_close_port;
extern void modem_tci_dte_break_rx(unsigned short length);
extern void modem_tci_dte_escape_found(void);
extern char modem_ties_validate_byte(unsigned char byte);
extern void modem_save_rate(unsigned char baud);
struct dte_counts {
    unsigned char tx;
    unsigned char rx;
};
extern void modem_dte_set_callbacks(void (*tx)(void), void (*rx)(void));
extern void (*modem_dte_callback_tx)(void);
extern void (*modem_dte_callback_rx)(void);
extern unsigned char modem_dte_callbacks_on;
void modem_dte_clear_rx_buffer(void);
void modem_dte_clear_tx_buffer(void);
char modem_dte_get_rx_data(unsigned char **data, unsigned short *length);
void modem_dte_finish_rx_data(void);
void modem_dte_set_interface(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow,
                           unsigned char esc, unsigned char guard_time, unsigned char xon, unsigned char xoff,
                           unsigned char rx_break_type);
void modem_dte_enter_command_mode(void);
void modem_dte_enter_data_mode(unsigned char speed, unsigned char format, unsigned char flow, unsigned char esc,
                        unsigned char guard_time, unsigned char xon, unsigned char xoff);
void modem_dte_set_flow_control(unsigned char format, unsigned char flow, unsigned char esc, unsigned char guard_time,
                         unsigned char xon, unsigned char xoff);
void modem_dte_set_escape_character(volatile unsigned char *control, unsigned char esc);
void modem_dte_tick_escape_timer(void);
void modem_dte_program_escape(void);
void modem_dte_stop_escape(void);
unsigned short modem_dte_provide_tx_buffer(unsigned char **data);
void modem_dte_finish_tx_data(unsigned short length);
unsigned short modem_dte_provide_remote_buffer(unsigned char **data);
void modem_dte_commit_remote_count(unsigned short length);
char modem_dte_get_remote_data(unsigned char **data, unsigned short *length);
void dte_data_from_remote_done(void);
void modem_dte_break_command_noop(void);
unsigned char modem_dte_speed_restriction(unsigned char speed);
char modem_dte_queue_tx_break(unsigned short length, unsigned char queued);
void modem_dte_send_next_break(void);
void modem_dte_send_break(unsigned short length);
void modem_dte_finish_break_rx(unsigned short length);
char modem_dte_test_tx_empty(char wait);
char modem_dte_test_message_empty(void);
char modem_dte_queue_command_byte(unsigned char c);
char modem_dte_test_local_loop_low(void);
char modem_dte_test_dtr_low(void);
char modem_dte_test_remote_loop_low(void);
char modem_dte_test_rts_low(void);
void modem_dte_set_cts(char on);
void modem_dte_set_dcd(char on);
void modem_dte_set_dsr(char on);
void modem_dte_set_ri(char on);
void modem_dte_set_tst(char on);
void modem_dte_generate_irq(unsigned short event);
static char dte_record_interrupt(unsigned short event);
void modem_dte_send_interrupt(void);
void modem_dte_v14_rx_break(void);
int modem_dte_v14_get_tx_char(void);
void modem_dte_v14_put_rx_char(void);
void modem_dte_set_callbacks(void (*tx)(void), void (*rx)(void));
void modem_dte_invoke_tx_callback(void);
void modem_dte_invoke_rx_callback(void);
void modem_dte_disable_callbacks(void);
typedef struct dte_counts DteCounts;
DteCounts modem_dte_get_queue_counts(void);

void modem_dte_clear_rx_buffer(void)
{
    unsigned char i;
    unsigned char j;
    for (i = 8; i > 0; i--) {
        for (j = 0; j < 4; j++) {
            modem_com_memory.rx[i - 1].breaks.slot[j] = 0;
        }
    }
    while (modem_dte_rx_cnt) {
        modem_dte_finish_rx_data();
    }
}

void modem_dte_clear_tx_buffer(void)
{
    unsigned char i;
    unsigned char j;
    for (i = 8; i > 0; i--) {
        modem_com_memory.tx[i - 1].status.all |=
            0x01 | 0x02;
        modem_com_memory.tx[i - 1].length = 0;
        for (j = 0; j < 4; j++) {
            modem_com_memory.tx[i - 1].breaks.slot[j] = 0;
        }
    }
    modem_dte_generate_irq(0x0400);
    modem_dte_tx_write = 0;
    modem_dte_tx_read = 0;
    modem_dte_tx_cnt = 0;
}

char modem_dte_get_rx_data(unsigned char **data, unsigned short *length)
{
    unsigned char i;
    if (dte_type == 13) {
        if (remote_dialog_rx_ctr) {
            *length = remote_dialog_rx_ctr;
            *data = (unsigned char *)modem_com_memory.command_rx;
            return 1;
        }
        *length = 0;
        return 0;
    }
    if (modem_com_memory.rx[modem_dte_rx_read].breaks.slot[0] &&
        !(modem_com_memory.rx[modem_dte_rx_read].status.all & 0x02)) {
        for (i = 0;
             i != 4 && modem_com_memory.rx[modem_dte_rx_read].breaks.slot[i];) {
            modem_tci_dte_break_rx(modem_com_memory.rx[modem_dte_rx_read].breaks.slot[i]);
            modem_com_memory.rx[modem_dte_rx_read].breaks.slot[i++] = 0;
        }
        *length = 0;
        return 0;
    }
    if (!modem_dte_rx_cnt) {
        *length = 0;
        if (!(modem_com_memory.mcr & 0x80) &&
            !(modem_com_memory.mode & 0x02)) {
            return 1;
        }
    } else {
        *data = (unsigned char *)modem_com_memory.rx[modem_dte_rx_read].data;
        *length = modem_com_memory.rx[modem_dte_rx_read].length;
    }
    if (!*length) {
        return 0;
    }
    return 1;
}

void modem_dte_finish_rx_data(void)
{
    if (dte_type == 13) {
        remote_dialog_rx_ctr = 0;
        return;
    }
    if (!modem_dte_rx_cnt) {
        return;
    }
    modem_com_memory.rx[modem_dte_rx_read].status.all &=
        (unsigned char) ~(0x02 | 0x04);
    modem_dte_rx_cnt--;
    modem_com_memory.rx[modem_dte_rx_read].status.all |= 0x01;
    modem_dte_rx_read = (modem_dte_rx_read + 1) & (8 - 1);
    modem_dte_generate_irq(0x0002);
}

void modem_dte_set_interface(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow,
                           unsigned char esc, unsigned char guard_time, unsigned char xon, unsigned char xoff,
                           unsigned char rx_break_type)
{
    if (type == 0xfe) {
        return;
    }
    modem_next_dte_type = type;
    if (!modem_dte_test_message_empty()) {
        modem_speed_bak = speed;
        modem_format_bak = format;
        modem_flwctl_bak = flow;
        modem_sreg_2_bak = esc;
        modem_sreg_12_bak = guard_time;
        modem_xon_bak = xon;
        modem_xoff_bak = xoff;
        modem_rx_break_type_bak = rx_break_type;
        return;
    }
    if (modem_com_memory.speed != speed) {
        modem_com_memory.speed = speed;
        modem_dte_generate_irq(0x0800);
    }
    switch (type) {
    case 0:
        modem_dte_enter_data_mode(speed, format, flow, esc, guard_time, xon, xoff);
        break;
    case 7:
        modem_com_memory.mode |= 0x04 | 0x01;
        modem_dte_generate_irq(0x0010);
        modem_dte_set_cts(0);
        dte_type = type;
        modem_next_dte_type = 0xfe;
        return;
    case 11:
        modem_save_rate(modem_com_memory.baud);
    case 6:
        modem_dte_enter_command_mode();
        break;
    case 13:
        modem_dte_enter_command_mode();
        remote_dialog_tx_ctr = 0;
        remote_dialog_rx_ctr = 0;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 10:
        break;
    default:
        return;
    }
    dte_type = type;
    dte_speed = speed;
    dte_format = format;
    dte_flwctl = flow;
    modem_dte_sreg_2 = esc;
    modem_dte_sreg_12 = guard_time;
    dte_xon = xon;
    dte_xoff = xoff;
    dte_rx_break_type = rx_break_type;
    modem_next_dte_type = 0xfe;
}

void modem_dte_enter_command_mode(void)
{
    if (modem_com_memory.mode & 0x02) {
        return;
    }
    modem_com_memory.mode |= 0x04 | 0x01;
    modem_dte_generate_irq(0x0010);
    modem_com_memory.mode |= 0x02;
    modem_dte_generate_irq(0x0010);
    modem_com_memory.mode &= (unsigned char)~0x04;
    modem_com_memory.mode &= (unsigned char)~0x01;
    modem_dte_generate_irq(0x0010);
}

void modem_dte_enter_data_mode(unsigned char speed, unsigned char format, unsigned char flow, unsigned char esc,
                        unsigned char guard_time, unsigned char xon, unsigned char xoff)
{
    unsigned short bits;
    if (dte_type == 0) {
        if (dte_speed != speed) {
            dte_speed = speed;
        }
        if (dte_flwctl != flow) {
            modem_dte_set_flow_control(format, flow, esc, guard_time, xon, xoff);
        }
        dte_speed = speed;
        dte_flwctl = flow;
        modem_dte_sreg_2 = esc;
        modem_dte_sreg_12 = guard_time;
        dte_xon = xon;
        dte_xoff = xoff;
        modem_next_dte_type = 0xfe;
        return;
    }
    modem_com_memory.mode |= 0x04 | 0x01;
    modem_dte_generate_irq(0x0010);
    dte_speed = speed;
    bits = 9;
    if (format & 0x04) {
        bits = 9 + 1;
    }
    if ((format & 0x18) == 0x10) {
        bits++;
    }
    if (format & 0x20) {
        bits++;
    }
    dte_char_length = bits;
    modem_dte_set_flow_control(format, flow, esc, guard_time, xon, xoff);
    if (modem_com_memory.mode & 0x02) {
        modem_com_memory.mode &= (unsigned char)~0x02;
        modem_dte_generate_irq(0x0010);
    }
    modem_com_memory.mode &= (unsigned char)~0x04;
    modem_com_memory.mode &= (unsigned char)~0x01;
    modem_dte_generate_irq(0x0010);
}

void modem_dte_set_flow_control(unsigned char format, unsigned char flow, unsigned char esc, unsigned char guard_time,
                         unsigned char xon, unsigned char xoff)
{
    volatile unsigned char *control;
    (void)modem_com_memory.cchar.entry.stop_flags;
    CC_FLAGS = 0;
    if (flow == 2) {
        modem_com_memory.cchar.entry.stop_flags &= (unsigned char)~0x80;
        modem_com_memory.cchar.entry.stop_flags |= 0x40;
        modem_com_memory.cchar.entry.stop_char = xoff;
        modem_com_memory.cchar.entry.start_flags &= (unsigned char)~0x80;
        modem_com_memory.cchar.entry.start_flags |= 0x40;
        modem_com_memory.cchar.entry.start_char = xon;
        modem_com_memory.cchar.entry.escape_flags &= (unsigned char)~0x40;
        control = &modem_com_memory.cchar.entry.escape_flags;
        CC_FLAGS &= (unsigned char)~0x01;
        CC_FLAGS |= 0x02;
    } else if (flow == 4 || flow == 7) {
        modem_com_memory.cchar.entry.stop_flags &= (unsigned char)~0x80;
        modem_com_memory.cchar.entry.stop_flags &= (unsigned char)~0x40;
        modem_com_memory.cchar.entry.stop_char = xoff;
        modem_com_memory.cchar.entry.start_flags &= (unsigned char)~0x80;
        modem_com_memory.cchar.entry.start_flags &= (unsigned char)~0x40;
        modem_com_memory.cchar.entry.start_char = xon;
        modem_com_memory.cchar.entry.escape_flags &= (unsigned char)~0x40;
        control = &modem_com_memory.cchar.entry.escape_flags;
        CC_FLAGS &= (unsigned char)~0x01;
        CC_FLAGS |= 0x02;
    } else {
        control = &modem_com_memory.cchar.entry.stop_flags;
        modem_com_memory.cchar.entry.stop_flags &= (unsigned char)~0x40;
        modem_com_memory.cchar.entry.start_flags |= 0x80;
        modem_com_memory.cchar.entry.escape_flags |= 0x80;
        CC_FLAGS |= 0x01;
        CC_FLAGS &= (unsigned char)~0x02;
    }
    modem_dte_set_escape_character(control, esc);
    modem_dte_generate_irq(0x0080);
    modem_dte_sreg_12 = guard_time;
}

void modem_dte_set_escape_character(volatile unsigned char *control, unsigned char esc)
{
    status_esc_code_ptr = control;
    if (esc <= 127) {
        control++;
        *control = esc;
        (*(volatile unsigned char *)(modem_bmr_registers + (14))) |= 0x20;
        *status_esc_code_ptr &= (unsigned char)~0x80;
    } else {
        *status_esc_code_ptr |= 0x80;
    }
    (*(volatile unsigned char *)(modem_bmr_registers + (21))) &= (unsigned char)~(0x01 | 0x02 | 0x04 | 0x08 | 0x10);
    (*(volatile unsigned char *)(modem_bmr_registers + (14))) &= (unsigned char)~(0x01 | 0x02);
    modem_esc_tout = modem_transfer_tick;
}

void modem_dte_tick_escape_timer(void)
{
    if (!((*(volatile unsigned char *)(modem_bmr_registers + (21))) & 0x04)) {
        return;
    }
    if ((SCC_FLAGS & 0x08) != 0 ||
        (modem_com_memory.mcr & 0x80) == 0) {
    } else {
        if (modem_transfer_tick < modem_esc_tout + (modem_dte_sreg_12 * 2U)) {
            return;
        }
        (*(volatile unsigned char *)(modem_bmr_registers + (21))) &= (unsigned char)~0x04;
        modem_tci_dte_escape_found();
        (*(volatile unsigned char *)(modem_bmr_registers + (21))) &= (unsigned char) ~((0x01 | 0x02 | 0x04 | 0x08 | 0x10) & ~0x10);
        modem_bmr_registers[14] &= (unsigned char) ~(0x20 | (0x01 | 0x02));
    }
    modem_esc_tout = modem_transfer_tick;
}

void modem_dte_program_escape(void)
{
    if ((dte_type == 0 || dte_type == 1 ||
         dte_type == 2) &&
        modem_dte_sreg_2 <= 127 && !(SCC_FLAGS & 0x08)) {
        if (!(modem_bmr_registers[14] & 0x20)) {
            modem_bmr_registers[14] |= 0x20;
            modem_md_int_mask_mcr |= 0x80;
            *status_esc_code_ptr &= (unsigned char)~0x80;
            modem_dte_generate_irq(0x0080);
        }
    } else {
        modem_bmr_registers[14] &= (unsigned char) ~(0x20 | (0x01 | 0x02));
        modem_esc_tout = modem_transfer_tick;
    }
}

void modem_dte_stop_escape(void)
{
    unsigned short count;
    unsigned char *data;
    if (!((*(volatile unsigned char *)(modem_bmr_registers + (21))) & 0x10)) {
        (*(volatile unsigned char *)(modem_bmr_registers + (14))) &= (unsigned char)~(0x01 | 0x02);
        (*(volatile unsigned char *)(modem_bmr_registers + (21))) &= (unsigned char)~(0x01 | 0x02 | 0x04 | 0x08 | 0x10);
        if (modem_com_memory.mcr & 0x80) {
            modem_dte_program_escape();
        } else if ((*(volatile unsigned char *)(modem_bmr_registers + (14))) & 0x20) {
            (*(volatile unsigned char *)(modem_bmr_registers + (14))) &= (unsigned char)~0x20;
            *status_esc_code_ptr |= 0x80;
            modem_dte_generate_irq(0x0080);
            modem_md_int_mask_mcr &= (unsigned char)~0x80;
        }
    } else {
        count = modem_com_memory.rx[modem_dte_rx_write].length;
        data = (unsigned char *)modem_com_memory.rx[modem_dte_rx_write].data;
        (*(volatile unsigned char *)(modem_bmr_registers + (21))) &= (unsigned char)~0x04;
        if (count <= 40) {
            while (count--) {
                if (!modem_ties_validate_byte(*data++)) {
                    goto invalid;
                }
            }
            (*(volatile unsigned char *)(modem_bmr_registers + (21))) |= 0x02;
        } else {
        invalid:
            (*(volatile unsigned char *)(modem_bmr_registers + (14))) &= (unsigned char)~(0x01 | 0x02);
            (*(volatile unsigned char *)(modem_bmr_registers + (21))) &= (unsigned char)~(0x01 | 0x02 | 0x04 | 0x08 | 0x10);
        }
    }
}

unsigned short modem_dte_provide_tx_buffer(unsigned char **data)
{
    if (dte_type == 13) {
        if (remote_dialog_tx_ctr) {
            return 0;
        } else {
            *data = (unsigned char *)modem_com_memory.command_tx;
            return 128;
        }
    }
    if (modem_dte_tx_cnt >= 8) {
        return 0;
    }
    *data = (unsigned char *)modem_com_memory.tx[modem_dte_tx_write].data;
    return 128;
}

void modem_dte_finish_tx_data(unsigned short length)
{
    if (length != 0) {
        if (dte_type == 13) {
            remote_dialog_tx_ctr = length;
            return;
        }
        modem_com_memory.tx[modem_dte_tx_write].length = length;
        if (modem_com_memory.tx[modem_dte_tx_write].breaks.slot[0] == 0) {
            modem_dte_tx_cnt++;
            modem_com_memory.tx[modem_dte_tx_write].status.all &=
                (unsigned short)~0x01;
            modem_dte_tx_write = (modem_dte_tx_write + 1) & (8 - 1);
            modem_dte_generate_irq(0x0001);
        } else {
            modem_dte_tx_write = (modem_dte_tx_write + 1) & (8 - 1);
            modem_dte_tx_cnt++;
        }
    }
}

unsigned short modem_dte_provide_remote_buffer(unsigned char **data)
{
    if (!remote_dialog_rx_ctr) {
        *data = (unsigned char *)modem_com_memory.command_rx;
        return 128;
    }
    return 0;
}

void modem_dte_commit_remote_count(unsigned short length)
{
    remote_dialog_rx_ctr = length;
}

char modem_dte_get_remote_data(unsigned char **data, unsigned short *length)
{
    if (remote_dialog_tx_ctr) {
        *length = remote_dialog_tx_ctr;
        *data = (unsigned char *)modem_com_memory.command_tx;
        return 1;
    } else {
        *length = 0;
        return 0;
    }
}

void dte_data_from_remote_done(void)
{
    remote_dialog_tx_ctr = 0;
}

void modem_dte_break_command_noop(void)
{
}

unsigned char modem_dte_speed_restriction(unsigned char speed)
{
    return speed;
}

char modem_dte_queue_tx_break(unsigned short length, unsigned char queued)
{
    unsigned char i;
    volatile struct com_buffer *buffer;
    if (!queued) {
        modem_dte_send_break(length);
        return 1;
    }
    for (i = 0; i != 4;) {
        if ((buffer = &modem_com_memory.tx[modem_dte_tx_write])->breaks.slot[i++] == 0) {
            buffer->breaks.slot[i - 1] = length;
            if (modem_dte_tx_cnt == 0 && (modem_break_flags & 0x02) == 0) {
                modem_dte_send_next_break();
            }
            return 1;
        }
    }
    return 0;
}

void modem_dte_send_next_break(void)
{
    if (modem_com_memory.tx[modem_dte_tx_read].breaks.queue.first) {
        modem_dte_send_break(modem_com_memory.tx[modem_dte_tx_read].breaks.queue.first);
        modem_com_memory.tx[modem_dte_tx_read].breaks.queue.first =
            modem_com_memory.tx[modem_dte_tx_read].breaks.queue.second;
        modem_com_memory.tx[modem_dte_tx_read].breaks.queue.second =
            modem_com_memory.tx[modem_dte_tx_read].breaks.queue.third;
        modem_com_memory.tx[modem_dte_tx_read].breaks.queue.third =
            modem_com_memory.tx[modem_dte_tx_read].breaks.queue.fourth;
        modem_com_memory.tx[modem_dte_tx_read].breaks.queue.fourth = 0;
    } else if (modem_com_memory.tx[modem_dte_tx_read].length) {
        modem_com_memory.tx[modem_dte_tx_read].status.all &= (unsigned short)~0x01;
        modem_dte_generate_irq(0x0001);
    }
}

void modem_dte_send_break(unsigned short length)
{
    if (modem_break_flags & 0x02) {
        return;
    }
    if (length > 500U) {
        length = 500U;
    }
    modem_dte_bk_time = length;
    modem_break_flags |= 0x02;
    modem_dte_generate_irq(0x0100);
}

void modem_dte_finish_break_rx(unsigned short length)
{
    unsigned char i;
    if (dte_rx_break_type == 0) {
        modem_tci_dte_break_rx(length);
        return;
    }
    i = 0;
    do {
        if (!modem_com_memory.rx[modem_dte_rx_write].breaks.slot[i++]) {
            modem_com_memory.rx[modem_dte_rx_write].breaks.slot[i - 1] = length;
            break;
        }
    } while (i != 4);
    if (modem_dte_rx_cnt == 8) {
        FORGET_BREAKS = 0xff;
    }
}

char modem_dte_test_tx_empty(char wait)
{
    if (wait) {
        if (modem_dte_tx_cnt) {
            modem_setup_timer(&dte_timer, 10);
        } else if (modem_timer_expired(dte_timer)) {
            return 1;
        }
    } else {
        if (modem_next_dte_type != 11 && modem_dte_test_message_empty()) {
            return 1;
        }
    }
    return 0;
}

char modem_dte_test_message_empty(void)
{
    if (!modem_mess_cnt && !modem_com_memory.prio_count &&
        modem_timer_expired(dte_delay_timer)) {
        return 1;
    }
    return 0;
}

char modem_dte_queue_command_byte(unsigned char c)
{
    int limit;
    if (modem_close_port) {
        return 1;
    }
    if (modem_mess_cnt == 2000) {
        limit = 1000;
        while (--limit && modem_mess_cnt == 2000) {
        }
        if (!limit) {
            return 0;
        }
    }
    *modem_mess_write = c;
    modem_mess_write++;
    if (modem_mess_write > modem_mess_topp) {
        modem_mess_write = modem_mess_buffer;
    }
    modem_mess_cnt++;
    if (modem_com_memory.prio_count == 0) {
        modem_com_memory.prio[0] = *modem_mess_read;
        modem_mess_read++;
        if (modem_mess_read > modem_mess_topp) {
            modem_mess_read = modem_mess_buffer;
        }
        modem_mess_cnt--;
        modem_com_memory.prio_count = 1;
        modem_dte_generate_irq(0x0004);
    }
    return 1;
}

char modem_dte_test_local_loop_low(void)
{
    return 1;
}

char modem_dte_test_dtr_low(void)
{
    int value = modem_com_memory.mcr & 0x01;
    value = !value;
    return value;
}

char modem_dte_test_remote_loop_low(void)
{
    return 1;
}

char modem_dte_test_rts_low(void)
{
    int value = modem_com_memory.mcr & 0x02;
    value = !value;
    return value;
}

void modem_dte_set_cts(char on)
{
    if (!on) {
        modem_com_memory.msr |= 0x10;
    } else {
        modem_com_memory.msr &= (unsigned char)~0x10;
    }
    modem_dte_generate_irq(0x0020);
}

void modem_dte_set_dcd(char on)
{
    if (!on) {
        modem_com_memory.msr |= 0x80;
    } else {
        modem_com_memory.msr &= (unsigned char)~0x80;
    }
    modem_dte_generate_irq(0x0020);
}

void modem_dte_set_dsr(char on)
{
    if (!on) {
        modem_com_memory.msr |= 0x20;
    } else {
        modem_com_memory.msr &= (unsigned char)~0x20;
    }
    modem_dte_generate_irq(0x0020);
}

void modem_dte_set_ri(char on)
{
    if (!on) {
        modem_com_memory.msr |= 0x40;
    } else {
        modem_com_memory.msr &= (unsigned char)~0x40;
    }
    modem_dte_generate_irq(0x0020);
}

void modem_dte_set_tst(char on)
{
    if (on) {
    }
}

void modem_dte_generate_irq(unsigned short event)
{
    if (!modem_init_mem)
        return;
    if (modem_close_port)
        return;
    dte_record_interrupt(event);
}

static char dte_record_interrupt(unsigned short event)
{
    if (event > 128) {
        unsigned char shifted = event >> 8;
        modem_com_memory.event_hi |= shifted;
        if (shifted & modem_com_memory.event_mask_hi) return 1;
        else modem_dte_send_interrupt();
    } else if (event <= 128) {
        modem_com_memory.event_lo |= event;
        if (!((unsigned char)event & modem_com_memory.event_mask_lo)) {
            modem_dte_send_interrupt();
        }
    }
    return 1;
}

void modem_dte_send_interrupt(void)
{
    modem_comm_interrupt_dispatch();
}

void modem_dte_v14_rx_break(void)
{
}

int modem_dte_v14_get_tx_char(void)
{
    return 0;
}

void modem_dte_v14_put_rx_char(void)
{
}

void modem_dte_set_callbacks(void (*tx)(void), void (*rx)(void))
{
    modem_dte_callback_tx = tx;
    modem_dte_callback_rx = rx;
    modem_dte_callbacks_on = 1;
}

void modem_dte_invoke_tx_callback(void)
{
    if (modem_dte_callbacks_on == 1 && modem_dte_callback_tx) {
        modem_dte_callback_tx();
    }
}

void modem_dte_invoke_rx_callback(void)
{
    if (modem_dte_callbacks_on == 1 && modem_dte_callback_rx) {
        modem_dte_callback_rx();
    }
}

void modem_dte_disable_callbacks(void)
{
    modem_dte_callbacks_on = 0;
}

DteCounts modem_dte_get_queue_counts(void)
{
    struct dte_counts counts;
    struct dte_counts result;
    struct dte_counts *dst;
    struct dte_counts *src;
    counts.rx = modem_dte_rx_cnt;
    counts.tx = modem_dte_tx_cnt;
    src = &counts;
    dst = &result;
    dst->tx = src->tx;
    dst->rx = src->rx;
    return result;
}
