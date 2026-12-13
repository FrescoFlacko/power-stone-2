/* @unit 0c2e73b4-0c2e89f0 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern Uint8 modem_s_registers[80];
extern Uint8 modem_fixed_dte_speed, modem_fixed_dte_format, line_length;
extern Uint8 modem_cmd_buffer[128 + 1];
extern Uint16 modem_cmd_buf_pos;
extern Uint8 modem_sreg_3, modem_sreg_4_mask, modem_z_command, modem_sreg_22, SS41, modem_sreg_27_copy, modem_sreg_31_copy;
extern Uint8 modem_dp_max_rate;
extern Uint32 modem_capability_mask;
extern Uint8 modem_at_speed, modem_at_format, prsc_100;
extern Uint8 modem_timer_at_4k8;
extern Uint8 modem_dial_buffer[70 + 2];
extern Uint8 v25_bis_com_result, modem_pwr_up_with_speed;
extern const Uint8 modem_sreg_factory_defaults[80];
extern char modem_dte_test_dtr_low(void);
extern void modem_dte_set_cts(char on);
extern void modem_dte_set_dcd(char on);
extern void modem_dte_set_dsr(char on);
extern void modem_dte_set_ri(char on);
extern void modem_dte_set_tst(char on);
struct tone_interval {
    Uint16 maximum;
    Uint16 minimum;
};
struct tone_cadence {
    struct tone_interval on1;
    struct tone_interval off1;
    struct tone_interval on2;
    struct tone_interval off2;
};
struct country_st {
    Uint8 country_name[32];
    Uint16 unk_20;
    Uint8 tone_level;
    Uint8 tone_table;
    Uint8 tone_on;
    Uint8 tone_off;
    Uint16 pulse_break;
    Uint16 fast_pulse_break;
    Uint16 pulse_pause;
    Uint16 fast_pulse_pause;
    Uint8 pulse_format;
    struct tone_cadence busy;
    struct tone_cadence ringback;
    struct tone_cadence unobtainable;
    struct tone_cadence congested;
    struct tone_cadence dialtone;
    Uint32 initial_dialtone;
    Uint32 subsequent_dialtone;
    Uint8 pump_option_1;
    Uint8 pump_option_2;
    Uint8 s35_default;
    Uint16 ring_off;
    Uint16 ring_on;
    Uint16 blacklist_options;
    Uint16 delay_after_failures;
    Uint16 delay_seconds;
    Uint16 bar_after_failures;
    Uint16 bar_after_minutes;
    Uint16 expire_after_minutes;
    Uint16 count_failure_events;
    Uint16 reserved_failure_events;
    Uint16 clear_number_events;
    Uint16 clear_all_events;
    Uint16 redial_delay;
    Uint16 answer_tone_time;
    Uint16 blind_dial_delay;
    Uint16 mute_delay;
    Uint16 unmute_delay;
    Uint16 hook_flash_time;
    Uint16 options;
    Uint16 reset_flags;
    Uint16 handshake_tones;
};
extern struct country_st *modem_current_country;
extern Uint8 modem_bmr_registers[33];
extern void modem_flash_test_eeprom(Uint8 *registers);
extern void modem_flash_save_s49(void);
extern void modem_dp_reset_data_pump(void);
extern void modem_dp_get_avail_mod_type(Uint32 *mask, Uint8 *rate);
extern void modem_li_set_hook(Uint8 on);
extern void modem_line_set_mute(char on);
extern void modem_li_set_rj11(char on);
extern void modem_target_dip_switch(Uint8 *registers);
extern void modem_target_set_tci_timer(Uint16 ticks);
extern void modem_target_set_volume(Uint8 level);
extern void modem_target_read_sregisters_file(void);
extern void modem_configure_rate_and_format(Uint8 speed, Uint8 format);
extern const Uint8 modem_s23_to_fmt[4];
extern const Uint8 modem_ss22_map[8];
extern Uint8 type;
extern Uint8 modem_s_registers[80];
extern Uint8 modem_cmd_buffer[128 + 1];
extern Uint16 modem_cmd_buf_pos;
extern Uint8 modem_sreg_3, S4_MASK, Z_COMMAND, SS22, modem_sreg_41, s27_copy, modem_sreg_31_copy;
extern Uint32 busy_rb_timer, rts_to_cts_timer, modem_dtr_timer, ring_timer,
    lease_line_timer;
extern Uint32 modem_off_hook_timer, WAIT_TIM, ON_LI_TIM;
extern Uint8 modem_at_speed, modem_at_format, prsc_100;
extern Uint8 ties_cmd_buff[41], ties_cmd_ptr, modem_ties_phase, ties_s_reg,
    ties_upper_range;
extern void modem_dte_set_interface(Uint8 type, Uint8 speed, Uint8 format, Uint8 flow,
                           Uint8 esc, Uint8 guard_time, Uint8 xon, Uint8 xoff,
                           Uint8 rx_break_type);
extern char modem_dte_test_dtr_low(void);
extern void modem_dte_set_dcd(char on);
extern void modem_dte_set_dsr(char on);
extern void modem_cmd_stop_data(void);
extern Uint8 modem_bmr_registers[33];
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
extern void modem_send_coded_message(Uint8 code, const char *text);
extern void modem_message_byte_to_dte(Uint8 value);
extern char modem_li_get_lcs(void);
extern void modem_target_set_volume(Uint8 level);
#define SREG(number) (*(Uint8 *)(modem_s_registers + (number)))
#define BMR(number) (*(volatile Uint8 *)(modem_bmr_registers + (number)))
#define S14_ORIGINATE 0x80
#define S21_LONG_SPACE_DISCONNECT 0x80
#define S24_N1 0x10
#define S24_FIXED_DTE 0x80
#define S27_Q 0x03
#define S39_BREAK_EXPEDITED 0x10
#define S39_BREAK_DESTRUCTIVE 0x20
#define S39_LINE_QUALITY 0x80
#define BMR3_PATTERN 0x20
#define BMR6_DATA 0x02
#define BMR6_COMMAND 0x04
#define BMR6_ON_LINE 0x08
#define BMR7_COMMAND_LINE 0x01
#define BMR9_OFF_HOOK 0x80
#define BMR10_DIRECT_MODE 0x10
#define BMR21_TEXT 0x10
#define BMR21_UNK_40 0x40
#define BMR27_LAPM 0x80
#define BMR29_V42BIS 0x01
#define BMR29_MNP 0x20
#define BMR29_COMPRESSION 0x80
#define OIS1_SEND_BREAK 0x01
#define OIS1_BREAK_EXPEDITED 0x02
#define OIS1_BREAK_IN_SEQUENCE 0x04
#define OIS1_KEEP_LENGTH 0x08
#define OIS1_FALLBACK_SEND 0x40
#define OIS1_FALLBACK_TERMINATOR 0x80
#define OIS2_V42BIS 0x80
#define OIS7_ORIGINATE 0x80
#define OIS9_WINDOW 0x1f
#define OIS9_SEND_ODP 0x40
#define OIS10_FALLBACK_RAW 0x08
#define OIS11_ENCRYPTION 0x10
#define OIS11_BREAK_LENGTH 0x20
#define OIS11_XON_XOFF 0x40
#define OIS11_KEEP_XON_XOFF 0x80
#define OIS_BREAK_LENGTH 24
#define BREAK_DEFAULT_TICKS 30
#define OIS25_FOLLOW_LINE 0x10
#define OIS25_LONG_SPACE_DISCONNECT 0x40
#define LINK_MODE 0x0f
#define OIS_REGISTERS 29
#define BL_EVENT_CONNECTED 0x80
#define MAINTAIN_ONLINE 4
#define MAINTAIN_DRAIN 6
#define HALT_AFTER_TERMINAL 0
#define ECDC_RESPONSE_NONE 0xff
#define DCE_HELD 7
#define TCI_SPEED_14400 8
#define FORMAT_8_BITS 16

extern Uint8 modem_mnp_bit_oriented_mode;
extern Uint8 modem_mnp_max_info_field;
#define bit_oriented_mode modem_mnp_bit_oriented_mode
#define max_info_field modem_mnp_max_info_field
extern Uint8 modem_cmd_parameter_buffer[30];
extern Uint8 modem_cmd_response_buffer[8];
#define cmd_parameter_buffer modem_cmd_parameter_buffer
#define cmd_response_buffer modem_cmd_response_buffer
extern Uint8 modem_reported_tx_rate_code;
#define speed_of_dce modem_reported_tx_rate_code
extern Uint32 modem_rate_reset_source;
extern Uint32 modem_on_line_timer;
extern char modem_carrier_off;
extern Uint8 modem_maintain_phase;
#define TIM_10MS modem_rate_reset_source
#define ON_LI_TIM_ modem_on_line_timer
#define OFF_HOOK_TIM_ modem_off_hook_timer
#define maintain_phase modem_maintain_phase
extern const Uint8 modem_ois_map[16];
#define ois_map modem_ois_map

extern Uint32 modem_dp_get_v8_status(void);
extern Uint16 modem_dp_read_round_trip_delay(void);
extern void modem_dp_init_data_pump(Uint8 unused_1, Uint8 unused_2);
extern void modem_dp_off_hook(void);
extern void modem_dp_on_hook(void);
extern void modem_blacklist_handle_event(Uint8 event);
extern void modem_ties_restart_parser(void);
extern void modem_cmd_start_data(void);
extern void modem_cmd_halt(void);
extern char modem_dp_test(void);
extern void modem_send_connect_message(void);
extern void modem_send_carrier_message(void);
extern void modem_dce_set_interface(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow,
                                    unsigned char esc, unsigned char guard_time, unsigned char xon_xoff);
extern void modem_maintain(unsigned char run);

void modem_reset(unsigned char mode);
void modem_format_unsigned_radix(unsigned int value, unsigned char base, unsigned char width, char *buffer);
unsigned char ascii_is_upper_hex_digit(unsigned char character);
void modem_update_config_flags(void);
void modem_update_s44(void);
void modem_update_ois(void);
void modem_init_on_line(void);
void modem_carrier_detected(void);
void modem_connect_established(void);
void modem_start_data_phase(void);
void modem_carrier_lost(void);
void modem_release_active_link(void);
void modem_force_h0_cmd(void);
void modem_force_a_cmd(void);
void modem_force_d_cmd(void);
void modem_force_z_cmd(void);
void modem_force_ds_cmd(unsigned char number);
void modem_force_o_cmd(void);
void modem_enter_escape_mode(void);
void modem_set_on_line_cmd(void);
void modem_set_command_mode(void);
void modem_set_dte_for_message(void);
void modem_adj_spk_level(void);
void modem_redial_monitor(void);
void modem_get_xon_xoff_values(unsigned char *xon, unsigned char *xoff);
void modem_hang_up_if_on_line(void);
unsigned char modem_dtr_monitor(void);
void modem_escape_seq_monitor(void);


void modem_reset(unsigned char mode)
{
    Uint8 i;
    Uint8 *to;
    const Uint8 *from;
    modem_target_set_tci_timer(100);
    modem_timer_at_4k8 = 0;
    modem_dte_set_ri(1);
    modem_dte_set_cts(0);
    modem_dte_set_tst(1);
    modem_li_set_hook(1);
    if (((*(volatile Uint8 *)(modem_bmr_registers + (8))) & 0x04) || modem_pwr_up_with_speed) {
        mode = 0xfe;
        modem_pwr_up_with_speed = 0;
    }
    to = modem_bmr_registers;
    for (i = 0; i < (Uint8)sizeof modem_bmr_registers; i++) {
        *to++ = 0;
    }
    from = modem_sreg_factory_defaults;
    to = modem_s_registers;
    for (i = 0; i < 80; i++) {
        *to++ = *from++;
    }
    if (mode < 4) {
        (*(volatile Uint8 *)(modem_bmr_registers + (4))) |= 0x20;
        modem_z_command = mode;
    }
    modem_flash_test_eeprom(modem_s_registers);
    modem_target_dip_switch(modem_s_registers);
    modem_target_read_sregisters_file();
    if (modem_current_country->options & 0x0100) {
        modem_line_set_mute(0);
    }
    modem_flash_save_s49();
    modem_sreg_4_mask = (*(Uint8 *)(modem_s_registers + (4))) & 0x7f;
    modem_sreg_3 = (*(Uint8 *)(modem_s_registers + (3)));
    modem_sreg_27_copy = (*(Uint8 *)(modem_s_registers + (27)));
    modem_sreg_31_copy = (*(Uint8 *)(modem_s_registers + (31)));
    if ((*(Uint8 *)(modem_s_registers + (0))) == 1 && (modem_current_country->reset_flags & 0x0001)) {
        (*(Uint8 *)(modem_s_registers + (0)))++;
    }
    if ((*(Uint8 *)(modem_s_registers + (0))) == 2 && (modem_current_country->reset_flags & 0x2000)) {
        (*(Uint8 *)(modem_s_registers + (0)))++;
    }
    if (!((*(Uint8 *)(modem_s_registers + (21))) & 0x10) && (modem_current_country->reset_flags & 0x0010)) {
        (*(Uint8 *)(modem_s_registers + (21))) &= ~0x18;
        (*(Uint8 *)(modem_s_registers + (21))) |= 0x10;
    }
    if (mode >= 4) {
        modem_at_speed = (*(Uint8 *)(modem_s_registers + (20)));
        modem_at_format = modem_s23_to_fmt[((*(Uint8 *)(modem_s_registers + (23))) & 0x30) >> 4];
    } else {
        modem_configure_rate_and_format(modem_at_speed, modem_at_format);
    }
    modem_fixed_dte_speed = modem_at_speed;
    modem_fixed_dte_format = modem_at_format;
    modem_cmd_buffer[0] = 'A';
    modem_cmd_buffer[1] = 'T';
    modem_cmd_buffer[2] = (*(Uint8 *)(modem_s_registers + (3)));
    modem_cmd_buf_pos = 0;
    if (mode != 0xfd) {
        modem_dp_reset_data_pump();
        modem_dp_get_avail_mod_type(&modem_capability_mask, &modem_dp_max_rate);
        modem_target_set_volume(0);
    }
    modem_dp_get_avail_mod_type(&modem_capability_mask, &modem_dp_max_rate);
    modem_update_config_flags();
    modem_li_set_rj11(1);
    if (!modem_dte_test_dtr_low()) {
        (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x08;
    }
    if (!((*(Uint8 *)(modem_s_registers + (21))) & 0x20)) {
        modem_dte_set_dcd(0);
    } else {
        modem_dte_set_dcd(1);
    }
    if ((*(Uint8 *)(modem_s_registers + (21))) & 2) {
        if (!((*(Uint8 *)(modem_s_registers + (21))) & 0x20)) {
            modem_dte_set_dsr(0);
        } else {
            modem_dte_set_dsr(1);
        }
    } else {
        if (!((*(Uint8 *)(modem_s_registers + (21))) & 0x40)) {
            modem_dte_set_dsr(0);
        } else {
            modem_dte_set_dsr(1);
        }
    }
    if ((*(Uint8 *)(modem_s_registers + (49))) & 0x40) {
        (*(Uint8 *)(modem_s_registers + (14))) |= 0x04;
    }
    modem_dial_buffer[0] = (*(Uint8 *)(modem_s_registers + (3)));
    if (mode == 0xff && ((*(Uint8 *)(modem_s_registers + (27))) & 0x04)) {
        (*(volatile Uint8 *)(modem_bmr_registers + (11))) |= 0x10;
    }
}

void modem_format_unsigned_radix(unsigned int value, unsigned char base, unsigned char width, char *buffer)
{
    Uint8 count = 1;
    Uint32 power = 1;
    char digit;
    while (value / power > base - 1) {
        power = power * base;
        count++;
    }
    while (count++ < width) {
        *buffer++ = '0';
    }
    count = 1;
    do {
        digit = value / power;
        value -= digit * power;
        power /= base;
        if (digit >= 10) {
            digit += 'A' - 10;
        } else {
            digit += '0';
        }
        *buffer = digit;
        buffer++;
    } while (((power) > 0 && (count)++ <= 8));
    *buffer = 0;
}

unsigned char ascii_is_upper_hex_digit(unsigned char character)
{
    if ((character >= '0' && character <= '9') ||
        (character >= 'A' && character <= 'F')) {
        return 1;
    }
    return 0;
}

void modem_update_config_flags(void)
{
    modem_sreg_22 = modem_ss22_map[((*(Uint8 *)(modem_s_registers + (22))) & 0x70) >> 4] | (modem_sreg_22 & 0x81);
}

void modem_update_s44(void)
{
    if (BMR(29) & BMR29_MNP) {
        if (BMR(29) & BMR29_COMPRESSION) {
            if (BMR(29) & BMR29_V42BIS) {
                SREG(44) = 8;
            } else {
                SREG(44) = 5;
            }
        } else if (max_info_field) {
            SREG(44) = 4;
        } else if (bit_oriented_mode) {
            SREG(44) = 3;
        } else {
            SREG(44) = 2;
        }
    } else if (BMR(27) & BMR27_LAPM) {
        if (!(BMR(29) & BMR29_COMPRESSION)) {
            SREG(44) = 6;
        } else {
            SREG(44) = 7;
        }
    } else {
        SREG(44) = 0;
    }
}

void modem_update_ois(void)
{
    Uint8 value;
    Uint8 other;
    Uint16 detection;
    Uint32 v8;
    Uint8 *parameter;

    v8 = modem_dp_get_v8_status() & 1;
    value = 0xc0;
    if (SREG(27) & S27_Q) {
        value |= 1;
    } else {
        other = SREG(36);
        if (v8 && ((SREG(36) & 8) || (SREG(36) & 0x80))) {
            other &= 0x88;
        }
        if (SREG(14) & S14_ORIGINATE) {
            value |= ois_map[other & 0xf];
        } else {
            value |= ois_map[(other & 0xf0) >> 4];
        }
    }
    cmd_parameter_buffer[0] = value;
    value = 0;
    value = (SREG(28) & 3) << 4;
    if (SREG(24) & 2) {
        value |= OIS1_FALLBACK_SEND;
    }
    if (SREG(24) & 1) {
        value |= OIS1_FALLBACK_TERMINATOR;
    }
    value |= OIS1_KEEP_LENGTH;
    if (!(SREG(39) & S39_BREAK_DESTRUCTIVE)) {
        if (SREG(39) & S39_BREAK_EXPEDITED) {
            value |= OIS1_BREAK_EXPEDITED;
        } else {
            value |= OIS1_BREAK_IN_SEQUENCE;
        }
    }
    if (SREG(42) & 2) {
        value |= OIS1_SEND_BREAK;
    }
    cmd_parameter_buffer[1] = value;
    value = SREG(46) & 0x7f;
    if (SREG(24) & 4) {
        value |= OIS2_V42BIS;
    }
    cmd_parameter_buffer[2] = value;
    detection = (SREG(28) & 0x7c) >> 2;
    if (BMR(6) & 1) {
        detection += modem_dp_read_round_trip_delay() / 50;
        if (detection > 31) {
            detection = 31;
        }
    }
    cmd_parameter_buffer[3] = detection << 3;
    value = SREG(40);
    if (value > 127) {
        value = 127;
    }
    value |= 0x80;
    cmd_parameter_buffer[4] = value;
    value = 0;
    if (!(BMR(10) & BMR10_DIRECT_MODE) && (SREG(49) & 0xf)) {
        if (SREG(49) & 4) {
            value = 0x20;
        } else if ((SREG(49) & 3) == 3) {
            value = 0x60;
        } else if (SREG(49) & 1) {
            value = 0x40;
        } else {
            value = 0x80;
        }
    }
    cmd_parameter_buffer[5] = value;
    value = 0x80;
    if (BMR(10) & 4) {
        value |= 0x40;
    }
    value |= 0x10;
    cmd_parameter_buffer[6] = value;
    value = 0;
    if (SREG(14) & S14_ORIGINATE) {
        value |= OIS7_ORIGINATE;
    }
    if (!speed_of_dce) {
        if (SREG(14) & S14_ORIGINATE) {
            value |= 0x20;
        } else {
            value |= 0x40;
        }
    }
    cmd_parameter_buffer[7] = value;
    cmd_parameter_buffer[8] = SREG(29);
    value = SREG(30) & ~OIS9_SEND_ODP;
    if ((value & OIS9_WINDOW) > 15) {
        value = (value & ~OIS9_WINDOW) | 0xf;
    }
    if ((SREG(28) & 0x80) && !v8) {
        value |= OIS9_SEND_ODP;
    }
    cmd_parameter_buffer[9] = value;
    value = 0;
    if ((SREG(32) & 0x80) || SREG(16)) {
        value |= 0x40;
    }
    value |= (SREG(32) & 0xc) << 2;
    if (!(SREG(27) & S27_Q)) {
        if (((SREG(14) & S14_ORIGINATE) && (SREG(36) & 1) && !(SREG(36) & 2)) ||
            (!(SREG(14) & S14_ORIGINATE) && (SREG(36) & 0x10) &&
             !(SREG(36) & 0x20))) {
            value |= OIS10_FALLBACK_RAW;
        }
    }
    if (SREG(30) & 0x40) {
        value |= 4;
    }
    cmd_parameter_buffer[10] = value;
    value = 0;
    if (SREG(49) & 8) {
        value |= OIS11_KEEP_XON_XOFF;
    }
    if (SREG(49) & 0x10) {
        value |= OIS11_XON_XOFF;
    }
    if (SREG(42) & 1) {
        value |= OIS11_BREAK_LENGTH;
    }
    if (SREG(32) & 1) {
        value |= OIS11_ENCRYPTION;
    }
    value |= (SREG(42) & 0xc0) >> 4;
    cmd_parameter_buffer[11] = value;
    modem_get_xon_xoff_values(&value, &other);
    cmd_parameter_buffer[12] = value;
    cmd_parameter_buffer[13] = other;
    value = 0;
    value = SREG(47) & 0x7f;
    cmd_parameter_buffer[14] = value;
    value = 0;
    value = SREG(48) & 0x7f;
    cmd_parameter_buffer[15] = value;
    if (SREG(49) & 0x40) {
        cmd_parameter_buffer[16] = 0x80;
    } else {
        cmd_parameter_buffer[16] = SREG(2);
    }
    cmd_parameter_buffer[17] = SREG(12);
    cmd_parameter_buffer[18] = SREG(38);
    cmd_parameter_buffer[19] = SREG(67);
    cmd_parameter_buffer[20] = SREG(10);
    cmd_parameter_buffer[21] = SREG(33);
    cmd_parameter_buffer[22] = SREG(37);
    value = 0;
    value |= SREG(39) & S39_LINE_QUALITY;
    value |= (SREG(32) & 0x10) << 2;
    value |= (BMR(26) & 0x80) >> 1;
    value |= (SREG(24) & S24_N1) << 1;
    cmd_parameter_buffer[23] = value;
    cmd_parameter_buffer[OIS_BREAK_LENGTH] = BREAK_DEFAULT_TICKS;
    value = 0;
    if (SREG(21) & S21_LONG_SPACE_DISCONNECT) {
        value |= OIS25_LONG_SPACE_DISCONNECT;
    }
    value |= (SREG(42) & 0x3c) >> 2;
    if (!(SREG(24) & S24_FIXED_DTE)) {
        value |= OIS25_FOLLOW_LINE;
    }
    if (SREG(72) & 3) {
        value |= 0x20;
    }
    cmd_parameter_buffer[25] = value;
    cmd_parameter_buffer[26] = SREG(74);
    cmd_parameter_buffer[27] = modem_at_speed;
    cmd_parameter_buffer[28] = speed_of_dce;
    if ((cmd_parameter_buffer[0] & LINK_MODE) == 1) {
        cmd_parameter_buffer[0] &= ~LINK_MODE;
        cmd_parameter_buffer[5] &= 0x1f;
        cmd_parameter_buffer[25] |= OIS25_FOLLOW_LINE;
    }
    value = 0;
    other = OIS_REGISTERS;
    parameter = cmd_parameter_buffer;
    while (other--) {
        value += *parameter++;
    }
    cmd_parameter_buffer[OIS_REGISTERS] = -value;
}

void modem_init_on_line(void)
{
    SREG(45) = 0;
    modem_on_line_timer = TIM_10MS;
    if (SREG(21) & 1) {
        modem_li_set_rj11(0);
    } else {
        modem_li_set_rj11(1);
    }
    if (!(BMR(9) & BMR9_OFF_HOOK)) {
        modem_dp_init_data_pump(modem_current_country->pump_option_1, modem_current_country->pump_option_2);
    }
    BMR(9) |= BMR9_OFF_HOOK;
    modem_li_set_hook(0);
    modem_dp_off_hook();
    BMR(4) &= 0xef;
    if ((SREG(27) & 0xc) > 2) {
        BMR(4) |= 0x10;
    }
}

void modem_carrier_detected(void)
{
    modem_send_carrier_message();
}

void modem_connect_established(void)
{
    modem_sreg_41 = 0;
    if (SREG(14) & S14_ORIGINATE) {
        modem_blacklist_handle_event(BL_EVENT_CONNECTED);
    }
    modem_update_s44();
    BMR(10) |= 0x20;
    modem_setup_timer(&modem_dtr_timer, SREG(25) * 100);
    modem_send_connect_message();
    modem_start_data_phase();
}

void modem_start_data_phase(void)
{
    modem_ties_restart_parser();
    BMR(7) &= ~BMR7_COMMAND_LINE;
    maintain_phase = MAINTAIN_ONLINE;
    if (BMR(3) & BMR3_PATTERN) {
        BMR(6) = (BMR(6) & 0xb8) | BMR6_ON_LINE | BMR6_COMMAND;
        modem_set_command_mode();
    } else {
        BMR(6) = (BMR(6) & 0xb8) | BMR6_ON_LINE | BMR6_DATA;
        modem_cmd_start_data();
    }
}

void modem_carrier_lost(void)
{
    modem_carrier_off = 1;
    cmd_parameter_buffer[0] = HALT_AFTER_TERMINAL;
    cmd_response_buffer[0] = ECDC_RESPONSE_NONE;
    modem_cmd_halt();
    maintain_phase = MAINTAIN_DRAIN;
}

void modem_release_active_link(void)
{
    if (BMR(9) & BMR9_OFF_HOOK) {
        if (BMR(6) & BMR6_ON_LINE) {
            modem_on_line_timer = TIM_10MS - modem_on_line_timer;
        }
        modem_configure_rate_and_format(modem_at_speed, modem_at_format);
        modem_li_set_hook(1);
        BMR(9) &= ~BMR9_OFF_HOOK;
        modem_dce_set_interface(DCE_HELD, TCI_SPEED_14400, FORMAT_8_BITS, 0, 0, 0, 1);
        modem_dp_on_hook();
        modem_target_set_volume(0);
        BMR(3) &= ~0xe8;
        BMR(6) &= 0xf0;
        BMR(10) &= 0xfb;
        BMR(12) &= 0xde;
        BMR(16) &= 0x7f;
        BMR(16) &= 0xfd;
        BMR(20) &= 0x7f;
        BMR(21) &= (Uint8) ~(BMR21_UNK_40 | BMR21_TEXT);
        BMR(26) &= 0x1f;
        BMR(27) &= ~BMR27_LAPM;
        BMR(29) &= ~BMR29_MNP;
        SREG(16) &= 2;
        SREG(1) = 0;
        if (SREG(21) & 0x20) {
            modem_dte_set_dcd(1);
        }
        if (SREG(21) & 0x40) {
            modem_dte_set_dsr(1);
        }
        modem_dte_set_cts(0);
        modem_dte_set_tst(1);
        modem_setup_timer(&modem_off_hook_timer, modem_current_country->redial_delay);
        modem_dp_test();
        BMR(11) &= 0xdf;
    }
    modem_maintain(0);
}


void modem_force_h0_cmd(void)
{
    if ((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0x08) {
        modem_set_on_line_cmd();
    }
    modem_ties_phase = 0;
    (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
    (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x01;
    (*(volatile Uint8 *)(modem_bmr_registers + (6))) |= 0x40;
    (*(volatile Uint8 *)(modem_bmr_registers + (5))) |= 5;
}

void modem_force_a_cmd(void)
{
    modem_set_dte_for_message();
    (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
    (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x01;
    (*(volatile Uint8 *)(modem_bmr_registers + (6))) |= 0x40;
    (*(volatile Uint8 *)(modem_bmr_registers + (5))) |= 3;
}

void modem_force_d_cmd(void)
{
    modem_set_dte_for_message();
    modem_ties_phase = 0;
    (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
    (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x01;
    (*(volatile Uint8 *)(modem_bmr_registers + (6))) |= 0x40;
    (*(volatile Uint8 *)(modem_bmr_registers + (5))) |= 9;
}

void modem_force_z_cmd(void)
{
    modem_set_dte_for_message();
    (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
    (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x01;
    (*(volatile Uint8 *)(modem_bmr_registers + (6))) |= 0x40;
    modem_cmd_buf_pos = 4;
    modem_cmd_buffer[0] = 'A';
    modem_cmd_buffer[1] = 'T';
    modem_cmd_buffer[2] = 'Z';
    modem_cmd_buffer[3] = modem_sreg_3;
}

void modem_force_ds_cmd(unsigned char number)
{
    modem_set_dte_for_message();
    (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
    (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x01;
    (*(volatile Uint8 *)(modem_bmr_registers + (6))) |= 0x40;
    modem_cmd_buf_pos = 6;
    modem_cmd_buffer[0] = 'A';
    modem_cmd_buffer[1] = 'T';
    modem_cmd_buffer[2] = 'D';
    modem_cmd_buffer[3] = 'S';
    modem_cmd_buffer[4] = '=';
    modem_cmd_buffer[5] = number + '0';
    modem_cmd_buffer[6] = modem_sreg_3;
}

void modem_force_o_cmd(void)
{
    modem_set_dte_for_message();
    (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
    (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x01;
    (*(volatile Uint8 *)(modem_bmr_registers + (6))) |= 0x40;
    modem_cmd_buf_pos = 4;
    modem_cmd_buffer[0] = 'A';
    modem_cmd_buffer[1] = 'T';
    modem_cmd_buffer[2] = 'O';
    modem_cmd_buffer[3] = modem_sreg_3;
}

void modem_enter_escape_mode(void)
{
    modem_set_on_line_cmd();
    modem_message_byte_to_dte((*(Uint8 *)(modem_s_registers + (3))));
    modem_send_coded_message(0, ((void *)0));
    modem_cmd_buf_pos = 0;
    modem_set_command_mode();
}

void modem_set_on_line_cmd(void)
{
    if (!((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0x04)) {
        (*(volatile Uint8 *)(modem_bmr_registers + (6))) = ((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0xf8) | 0x08 | 0x04;
        (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
        modem_cmd_stop_data();
        modem_set_dte_for_message();
    }
}

void modem_set_command_mode(void)
{
    Uint8 xon;
    Uint8 xoff;
    Uint8 flow;
    Uint8 mode;
    (*(volatile Uint8 *)(modem_bmr_registers + (6))) &= ~0x40;
    if ((*(Uint8 *)(modem_s_registers + (49))) & 0x40) {
        modem_dte_set_interface(7, modem_at_speed, modem_at_format, 0, (*(Uint8 *)(modem_s_registers + (2))),
                              (*(Uint8 *)(modem_s_registers + (12))), (*(Uint8 *)(modem_s_registers + (47))), (*(Uint8 *)(modem_s_registers + (48))), 0);
        (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
    } else {
        (*(volatile Uint8 *)(modem_bmr_registers + (31))) &= 0xfd;
        (*(volatile Uint8 *)(modem_bmr_registers + (32))) &= 0xbf;
        if (((*(Uint8 *)(modem_s_registers + (49))) & 3) == 3) {
            flow = 1;
        } else if ((*(Uint8 *)(modem_s_registers + (49))) & 1) {
            flow = 5;
        } else if ((*(Uint8 *)(modem_s_registers + (49))) & 4) {
            flow = 2;
        } else {
            flow = 0;
        }
        modem_get_xon_xoff_values(&xon, &xoff);
        mode = (modem_sreg_31_copy & 0x10) ? 6 : 11;
        modem_dte_set_interface(mode, modem_at_speed, modem_at_format, flow, (*(Uint8 *)(modem_s_registers + (2))),
                              (*(Uint8 *)(modem_s_registers + (12))), xon, xoff, 0);
        (*(volatile Uint8 *)(modem_bmr_registers + (22))) |= 0x80;
    }
}

void modem_set_dte_for_message(void)
{
    Uint8 xon;
    Uint8 xoff;
    Uint8 flow;
    if ((*(Uint8 *)(modem_s_registers + (49))) & 0x40) {
        modem_dte_set_interface(7, modem_at_speed, modem_at_format, 0, (*(Uint8 *)(modem_s_registers + (2))),
                              (*(Uint8 *)(modem_s_registers + (12))), (*(Uint8 *)(modem_s_registers + (47))), (*(Uint8 *)(modem_s_registers + (48))), 0);
    }
    (*(volatile Uint8 *)(modem_bmr_registers + (32))) &= 0xbf;
    (*(volatile Uint8 *)(modem_bmr_registers + (22))) &= 0x7f;
    (*(volatile Uint8 *)(modem_bmr_registers + (31))) &= 0xfd;
    if (((*(Uint8 *)(modem_s_registers + (49))) & 3) == 3) {
        flow = 1;
    } else if ((*(Uint8 *)(modem_s_registers + (49))) & 1) {
        flow = 5;
    } else if ((*(Uint8 *)(modem_s_registers + (49))) & 4) {
        flow = 2;
    } else {
        flow = 0;
    }
    modem_get_xon_xoff_values(&xon, &xoff);
    modem_dte_set_interface(6, modem_at_speed, modem_at_format, flow,
                          (*(Uint8 *)(modem_s_registers + (2))), (*(Uint8 *)(modem_s_registers + (12))), xon, xoff, 0);
}

void modem_adj_spk_level(void)
{
    if (((*(Uint8 *)(modem_s_registers + (22))) & 0x03) <= 1) {
        modem_target_set_volume(1);
    } else if (((*(Uint8 *)(modem_s_registers + (22))) & 0x03) == 2) {
        modem_target_set_volume(2);
    } else {
        modem_target_set_volume(3);
    }
}

void modem_redial_monitor(void)
{
    if ((*(volatile Uint8 *)(modem_bmr_registers + (7))) & 0x08) {
        modem_sreg_41 = 0;
        (*(volatile Uint8 *)(modem_bmr_registers + (1))) &= 0xfe;
        return;
    }
    if (modem_sreg_41) {
        if (!(*(Uint8 *)(modem_s_registers + (1))) && !((*(volatile Uint8 *)(modem_bmr_registers + (1))) & 1)) {
            if (modem_timer_expired(modem_off_hook_timer)) {
                if (!((*(volatile Uint8 *)(modem_bmr_registers + (9))) & 0x80) && modem_li_get_lcs()) {
                    modem_sreg_41 = 0;
                    (*(volatile Uint8 *)(modem_bmr_registers + (1))) &= 0xfe;
                    return;
                }
                modem_sreg_41--;
                (*(volatile Uint8 *)(modem_bmr_registers + (1))) |= 1;
                modem_force_d_cmd();
            }
        }
    }
}

void modem_get_xon_xoff_values(unsigned char *xon, unsigned char *xoff)
{
    Uint8 xon_parity;
    Uint8 xoff_parity;
    Uint8 xon_byte;
    Uint8 xoff_byte;
    xon_parity = 0;
    if ((*(Uint8 *)(modem_s_registers + (47))) & 1) {
        xon_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (47))) & 2) {
        xon_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (47))) & 4) {
        xon_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (47))) & 8) {
        xon_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (47))) & 0x10) {
        xon_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (47))) & 0x20) {
        xon_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (47))) & 0x40) {
        xon_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (47))) & 0x80) {
        xon_parity++;
    }
    xon_parity &= 1;
    xoff_parity = 0;
    if ((*(Uint8 *)(modem_s_registers + (48))) & 1) {
        xoff_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (48))) & 2) {
        xoff_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (48))) & 4) {
        xoff_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (48))) & 8) {
        xoff_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (48))) & 0x10) {
        xoff_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (48))) & 0x20) {
        xoff_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (48))) & 0x40) {
        xoff_parity++;
    }
    if ((*(Uint8 *)(modem_s_registers + (48))) & 0x80) {
        xoff_parity++;
    }
    xoff_parity &= 1;
    if (!((*(Uint8 *)(modem_s_registers + (23))) & 0x30)) {
        if (xon_parity == 0) {
            xon_byte = (*(Uint8 *)(modem_s_registers + (47)));
        } else {
            xon_byte = (*(Uint8 *)(modem_s_registers + (47))) | 0x80;
        }
        if (xoff_parity == 0) {
            xoff_byte = (*(Uint8 *)(modem_s_registers + (48)));
        } else {
            xoff_byte = (*(Uint8 *)(modem_s_registers + (48))) | 0x80;
        }
    } else if (((*(Uint8 *)(modem_s_registers + (23))) & 0x30) == 0x10) {
        xon_byte = (*(Uint8 *)(modem_s_registers + (47)));
        xoff_byte = (*(Uint8 *)(modem_s_registers + (48)));
    } else if (((*(Uint8 *)(modem_s_registers + (23))) & 0x30) == 0x20) {
        if (xon_parity) {
            xon_byte = (*(Uint8 *)(modem_s_registers + (47)));
        } else {
            xon_byte = (*(Uint8 *)(modem_s_registers + (47))) | 0x80;
        }
        if (xoff_parity) {
            xoff_byte = (*(Uint8 *)(modem_s_registers + (48)));
        } else {
            xoff_byte = (*(Uint8 *)(modem_s_registers + (48))) | 0x80;
        }
    } else {
        xon_byte = (*(Uint8 *)(modem_s_registers + (47))) | 0x80;
        xoff_byte = (*(Uint8 *)(modem_s_registers + (48))) | 0x80;
    }
    *xon = xon_byte;
    *xoff = xoff_byte;
}

void modem_hang_up_if_on_line(void)
{
    if ((*(volatile Uint8 *)(modem_bmr_registers + (9))) & 0x80) {
        modem_force_h0_cmd();
    }
}

unsigned char modem_dtr_monitor(void)
{
    char dtr_off = modem_dte_test_dtr_low();
    char expired = modem_timer_expired(modem_dtr_timer);
    Uint8 mode;
    if ((*(Uint8 *)(modem_s_registers + (21))) & 0x18) {
        if ((*(Uint8 *)(modem_s_registers + (21))) & 2) {
            if (!((*(Uint8 *)(modem_s_registers + (21))) & 0x20)) {
                if (dtr_off) {
                    if (((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x04) &&
                        !((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x08) && expired) {
                        modem_dte_set_dcd(1);
                    }
                } else {
                    modem_dte_set_dcd(0);
                }
            }
            if (!((*(Uint8 *)(modem_s_registers + (21))) & 0x40)) {
                if (dtr_off) {
                    if (((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x04) &&
                        !((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x08) && expired) {
                        modem_dte_set_dsr(1);
                    }
                } else {
                    modem_dte_set_dsr(0);
                }
            }
        }
    }
    mode = (*(Uint8 *)(modem_s_registers + (27))) & 0x03;
    if (mode == 0 || (!((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0x08) && mode == 1)) {
        if ((*(Uint8 *)(modem_s_registers + (21))) & 0x18) {
            if (dtr_off) {
                if ((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x08) {
                    (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= ~0x08;
                    (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x04;
                    modem_setup_timer(&modem_dtr_timer, (*(Uint8 *)(modem_s_registers + (25))));
                    return 0;
                } else if (((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x04) && expired) {
                    (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= ~0x04;
                    switch ((*(Uint8 *)(modem_s_registers + (21))) & 0x18) {
                    case 0x08:
                        if (((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0x02) && !((*(volatile Uint8 *)(modem_bmr_registers + (3))) & 0x20)) {
                            modem_enter_escape_mode();
                        }
                        return 1;
                    case 0x10:
                        modem_hang_up_if_on_line();
                        return 2;
                    case 0x18:
                        modem_force_z_cmd();
                        (*(volatile Uint8 *)(modem_bmr_registers + (8))) |= 0x04;
                        return 3;
                    }
                }
            } else {
                (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x08;
            }
        }
    } else if ((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0x08) {
        if ((*(volatile Uint8 *)(modem_bmr_registers + (10))) & 0x20) {
            if (mode != 1 || expired) {
                (*(volatile Uint8 *)(modem_bmr_registers + (10))) &= 0xdf;
                if (dtr_off) {
                    (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= ~0x08;
                } else {
                    (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x08;
                }
            }
        } else if (!dtr_off) {
            (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x08;
        } else {
            if ((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x08) {
                (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= ~0x08;
                (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x04;
                modem_setup_timer(&modem_dtr_timer, (*(Uint8 *)(modem_s_registers + (25))));
                return 0;
            }
            if (((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x04) && expired) {
                (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= ~0x04;
                if (((*(Uint8 *)(modem_s_registers + (21))) & 0x18) == 0x08 && mode == 1) {
                    if (((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0x02) && !((*(volatile Uint8 *)(modem_bmr_registers + (3))) & 0x20)) {
                        modem_enter_escape_mode();
                    }
                    return 1;
                }
                modem_hang_up_if_on_line();
                return 2;
            }
            return 0;
        }
    } else if (!dtr_off) {
        if (!((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 0x08)) {
            (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x08;
            if (!((*(volatile Uint8 *)(modem_bmr_registers + (31))) & 2)) {
                (*(volatile Uint8 *)(modem_bmr_registers + (2))) |= 0x04;
                modem_force_d_cmd();
                return 4;
            }
        }
    } else {
        (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= ~0x08;
    }
    return 0;
}

void modem_escape_seq_monitor(void)
{
    if ((*(volatile Uint8 *)(modem_bmr_registers + (14))) & 0x10) {
        (*(volatile Uint8 *)(modem_bmr_registers + (14))) &= 0xef;
        modem_enter_escape_mode();
    } else if ((*(volatile Uint8 *)(modem_bmr_registers + (21))) & 0x20) {
        (*(volatile Uint8 *)(modem_bmr_registers + (21))) &= 0xdf;
        modem_set_on_line_cmd();
        (*(volatile Uint8 *)(modem_bmr_registers + (6))) |= 0x40;
        (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x01;
    }
}
