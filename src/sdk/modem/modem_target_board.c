/* @unit 0c2d63ac-0c2d66d4 @fill 00 @shc 5.0r26 */
/* Katana modem.lib target.c (SA2 sdk/modem/target.c, an older revision without
 * the real-time clock and country database helpers): the board glue between the
 * modem controller and the data pump. */

struct com_memory {
    volatile unsigned char reserved[0x73];
    volatile unsigned char lcr;
};

#define DTE_NONE 0xfe
#define COM_LCR_BREAK 0x40
#define BREAK_FROM_HOST 0x01
#define BREAK_TO_HOST 0x02
#define BREAK_FROM_LINE 0x04
#define BREAK_TO_LINE 0x08
#define BREAK_END 0x10
#define BREAK_DEFAULT_TICKS 30
#define PUMP_CONTROL (*(volatile unsigned char *)0xa0600480)
#define PUMP_RUN 0x01
#define PUMP_REGISTERS ((volatile void *)0xa0600400)

extern unsigned char modem_next_dte_type; /* next_dte_type */
extern unsigned char modem_speed_bak; /* speed_bak */
extern unsigned char modem_format_bak; /* format_bak */
extern unsigned char modem_flwctl_bak; /* flwctl_bak */
extern unsigned char modem_sreg_2_bak; /* S2_bak */
extern unsigned char modem_sreg_12_bak; /* S12_bak */
extern unsigned char modem_xon_bak; /* XON_bak */
extern unsigned char modem_xoff_bak; /* XOFF_bak */
extern unsigned char modem_rx_break_type_bak; /* rx_break_type_bak */
extern unsigned char modem_break_flags; /* BREAK_FLAGS */
extern unsigned short modem_dte_bk_time; /* DTE_BK_TIME */
extern unsigned short modem_dce_bk_time; /* DCE_BK_TIME */
extern unsigned short modem_dte_brk_len; /* DTE_BRK_LEN */
extern unsigned short modem_dce_brk_len; /* DCE_BRK_LEN */
extern struct com_memory modem_com_memory; /* Buffer_memory */
extern char modem_target_id_text[]; /* "" */
extern char sdk68_error_prefix[];
extern unsigned long sdk68_ignored_errors[];
extern unsigned char sdk68_error_pending; /* hardware_fault */
extern char modem_target_irq_installed; /* irq_installed */

extern char modem_dp_test_ring(void);
extern void modem_dp_enter_local_digital_loop(void);
extern void modem_dp_stop_local_digital_loop(void);
extern void modem_dp_set_volume(unsigned char level);
extern char modem_dp_test(void);
extern char *modem_dsp_db_getdp_ram_header(void);
extern char modem_dte_test_message_empty(void);
extern void modem_dte_set_interface(unsigned char type, unsigned char speed, unsigned char format,
                         unsigned char flwctl, unsigned char s2, unsigned char s12,
                         unsigned char xon, unsigned char xoff, unsigned char rx_break_type);
extern void modem_dte_send_next_break(void);
extern void modem_dte_finish_break_rx(unsigned short ticks);
extern void modem_format_unsigned_radix(unsigned long value, unsigned char radix,
                                        unsigned char digits, char *text);
extern void modem_send_message(char *text);
extern void modem_send_cr_lf(void);
extern void modem_osif_hook_data_pump_intr(unsigned char on, void (*handler)(void));
extern void modem_dte_dp_interrupt(void);

char modem_li_get_lcs(void)
{
    return 0;
}

char modem_li_get_ring(void)
{
    return modem_dp_test_ring();
}

void modem_li_set_hook(void)
{
}
void modem_target_dp_needs_hook_control(void)
{
}
void modem_line_set_mute(void)
{
}
void modem_line_set_pulse(unsigned char on)
{
    if (on) {
    }
}
void modem_li_set_rj11(void)
{
}
void modem_target_control(unsigned char phase)
{
    if (phase) {
    }
    if (modem_next_dte_type != DTE_NONE && modem_dte_test_message_empty()) {
        modem_dte_set_interface(modem_next_dte_type, modem_speed_bak, modem_format_bak, modem_flwctl_bak,
                     modem_sreg_2_bak, modem_sreg_12_bak, modem_xon_bak, modem_xoff_bak,
                     modem_rx_break_type_bak);
    }
}
void modem_target_dip_switch(void)
{
}
void modem_target_dp_reset(char reset)
{
    if (reset == 1) {
        PUMP_CONTROL &= ~PUMP_RUN;
    } else {
        PUMP_CONTROL |= PUMP_RUN;
    }
}
void modem_target_test_pin(void)
{
}
char modem_target_get_td(void)
{
    return 1;
}
void modem_target_local_digital_loop(char on)
{
    if (on == 1) {
        modem_dp_enter_local_digital_loop();
    } else {
        modem_dp_stop_local_digital_loop();
    }
}
void modem_target_set_tci_timer(void)
{
}
void modem_target_set_volume(unsigned char level)
{
    modem_dp_set_volume(level);
}
char modem_target_set_analog(unsigned char on)
{
    return 0;
}
void modem_target_apply_extclk(unsigned char transmit, unsigned char receive)
{
}
void modem_target_remove_extclk(void)
{
}
void modem_target_led_control(void)
{
}

void modem_break_check(void)
{
    if (modem_break_flags & BREAK_TO_HOST) {
        if (--modem_dte_bk_time == 0) {
            modem_break_flags &= ~BREAK_TO_HOST;
            modem_dte_send_next_break();
        }
    }
    if (modem_break_flags & BREAK_TO_LINE) {
        if (--modem_dce_bk_time == 0) {
            modem_break_flags &= ~BREAK_TO_LINE;
        }
    }
    if (modem_break_flags & BREAK_FROM_HOST) {
        if (modem_dte_brk_len < 0xffff) {
            modem_dte_brk_len++;
        }
        if ((modem_com_memory.lcr & COM_LCR_BREAK) != COM_LCR_BREAK ||
            (modem_break_flags & BREAK_END)) {
            if ((modem_com_memory.lcr & COM_LCR_BREAK) == 0xffff) {
                modem_dte_brk_len = BREAK_DEFAULT_TICKS;
            }
            modem_break_flags &= ~BREAK_FROM_HOST;
            modem_dte_finish_break_rx(modem_dte_brk_len);
        }
    }
    if (modem_break_flags & BREAK_FROM_LINE) {
        if (modem_dce_brk_len < 0xffff) {
            modem_dce_brk_len++;
        }
        modem_dce_brk_len = BREAK_DEFAULT_TICKS;
        modem_break_flags &= ~BREAK_FROM_LINE;
    }
}

void modem_set_direct_sync_interface(void)
{
}
void modem_set_direct_async_interface(void)
{
}
void modem_set_normal_interface(void)
{
}
void modem_set_v25bis_sync_interface(void)
{
}
void modem_disc_dce_clocks(void)
{
}
void modem_connect_dce_clocks(void)
{
}
void modem_disc_dce_tx_rx(void)
{
}
void modem_connect_dce_tx_rx(void)
{
}
void modem_set_75bps_tx(void)
{
}
void modem_set_75bps_rx(void)
{
}
void modem_restart_system(void)
{
}
char *modem_target_id(void)
{
    return modem_target_id_text;
}
char *modem_target_send_dp_version(void)
{
    return modem_dsp_db_getdp_ram_header();
}

void modem_data_pump_error(unsigned long code)
{
    char text[20];
    unsigned char i = 0;
    char expected = 0;
    modem_format_unsigned_radix(code, 16, 8, text);
    modem_send_message(sdk68_error_prefix);
    modem_send_message(text);
    modem_send_cr_lf();
    for (; sdk68_ignored_errors[i]; i++) {
        if (sdk68_ignored_errors[i] == code) {
            expected = 1;
            break;
        }
    }
    if (!expected) {
        sdk68_error_pending = 1;
    }
}
void modem_target_message(void)
{
}
char modem_target_test_dp(void)
{
    return modem_dp_test();
}
volatile void *modem_target_get_com_mem_addr(void)
{
    return PUMP_REGISTERS;
}
void modem_target_set_com_mem_addr(void)
{
}
void modem_target_read_sregisters_file(void)
{
}
void modem_target_save_sregisters_file(void)
{
}
void modem_target_read_fax_frame_file(void)
{
}
void modem_target_save_fax_frame_file(void)
{
}
char modem_target_is_dp_irq_installed(void)
{
    return modem_target_irq_installed;
}
void modem_target_install_dp_irq(void (*handler)(void))
{
    if (handler) {
        modem_target_irq_installed = 1;
        modem_osif_hook_data_pump_intr(1, modem_dte_dp_interrupt);
    } else {
        modem_target_irq_installed = 0;
        modem_osif_hook_data_pump_intr(0, modem_dte_dp_interrupt);
    }
}
unsigned char modem_target_hw_fault(void)
{
    return sdk68_error_pending;
}
void modem_target_close(void)
{
    sdk68_error_pending = 0;
    modem_target_irq_installed = 0;
    modem_target_dp_reset(1);
}
void modem_target_open(void)
{
}
void modem_target_set_country(unsigned char code)
{
    volatile unsigned char selected = code;
}
void modem_target_set_earth_relay(void)
{
}
