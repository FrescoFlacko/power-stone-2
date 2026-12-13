/* @unit 0c2e9354-0c2eadd8 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
union dp_byte {
    Uint8 byte;
    Uint8 stride[4];
};
union dp_volume {
    Uint8 byte;
    struct {
        Uint8 level : 2;
        Uint8 : 6;
    } bit;
    Uint8 stride[4];
};
union dp_r02 {
    Uint8 byte;
    struct {
        Uint8 : 1;
        Uint8 tone_c : 1;
        Uint8 self_test : 1;
        Uint8 : 2;
        Uint8 rdl_far_looped : 1;
        Uint8 rdl_asked : 1;
        Uint8 v54pe : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r03 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 : 3;
        Uint8 unk_bit3 : 1;
        Uint8 : 1;
        Uint8 guard : 1;
        Uint8 guard_select : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r04 {
    Uint8 byte;
    struct {
        Uint8 : 3;
        Uint8 fifo : 1;
        Uint8 : 3;
        Uint8 short_train : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r05 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 : 2;
        Uint8 unk_bit4 : 1;
        Uint8 ceq : 1;
        Uint8 : 3;
    } bit;
    Uint8 stride[4];
};
union dp_format {
    Uint8 byte;
    struct {
        Uint8 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 unk_low : 2;
    } bit;
    Uint8 stride[4];
};
union dp_r07 {
    Uint8 byte;
    struct {
        Uint8 rdl_enable : 1;
        Uint8 rdl : 1;
        Uint8 digital_loop : 1;
        Uint8 : 1;
        Uint8 analog_loop : 1;
        Uint8 : 1;
        Uint8 off_hook : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r08 {
    Uint8 byte;
    struct {
        Uint8 async : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 rdl_release : 1;
        Uint8 rdl_grant : 1;
        Uint8 rdl_request : 1;
        Uint8 retrain : 1;
        Uint8 rts : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r09 {
    Uint8 byte;
    struct {
        Uint8 no_answer_tone : 1;
        Uint8 : 1;
        Uint8 dtmf : 1;
        Uint8 originate : 1;
        Uint8 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r0a {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 flag : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 : 2;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_tones {
    Uint8 byte;
    struct {
        Uint8 tone_a : 1;
        Uint8 tone_b : 1;
        Uint8 tone_c : 1;
        Uint8 answer_2100 : 1;
        Uint8 answer_2225 : 1;
        Uint8 : 1;
        Uint8 unk_bit1 : 1;
        Uint8 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r0c {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 rx_waiting : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_r0d {
    Uint8 byte;
    struct {
        Uint8 : 2;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 : 1;
        Uint8 tx_room : 1;
        Uint8 : 1;
    } bit;
    Uint8 stride[4];
};
union dp_speed {
    Uint8 byte;
    struct {
        Uint8 retrain : 1;
        Uint8 : 1;
        Uint8 renegotiation : 1;
        Uint8 rate : 5;
    } bit;
    struct {
        Uint8 : 4;
        Uint8 rate : 4;
    } old;
    Uint8 stride[4];
};
union dp_status {
    Uint8 byte;
    struct {
        Uint8 dcd : 1;
        Uint8 unk_bit6 : 1;
        Uint8 cts : 1;
        Uint8 dsr : 1;
        Uint8 ring : 1;
        Uint8 looping : 1;
        Uint8 : 1;
        Uint8 rdl_signal : 1;
    } bit;
    Uint8 stride[4];
};
union dp_tx_level {
    Uint8 byte;
    struct {
        Uint8 attenuation : 4;
        Uint8 : 2;
        Uint8 clock : 2;
    } bit;
    Uint8 stride[4];
};
union dp_r15 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 auto_mode : 1;
        Uint8 renegotiate : 1;
        Uint8 unk_bit1 : 1;
        Uint8 rate_range : 1;
    } bit;
    Uint8 stride[4];
};
union dp_dtmf {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 tone_on : 1;
        Uint8 : 1;
        Uint8 digit_ready : 1;
        Uint8 digit : 4;
    } bit;
    Uint8 stride[4];
};
union dp_ram_control {
    Uint8 byte;
    struct {
        Uint8 busy : 1;
        Uint8 high : 1;
        Uint8 write : 1;
        Uint8 : 1;
        Uint8 address : 4;
    } bit;
    Uint8 stride[4];
};
union dp_irq {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 tx_irq : 1;
        Uint8 : 1;
        Uint8 tx_empty : 1;
        Uint8 rx_irq : 1;
        Uint8 : 1;
        Uint8 rx_full : 1;
    } bit;
    Uint8 stride[4];
};
union dp_control {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 status_irq : 1;
        Uint8 new_status : 1;
        Uint8 unk_bit2 : 1;
        Uint8 : 1;
        Uint8 newc : 1;
    } bit;
    Uint8 stride[4];
};
struct dp_registers {
    union dp_byte rx_data;
    union dp_volume volume;
    union dp_r02 r02;
    union dp_r03 r03;
    union dp_r04 r04;
    union dp_r05 r05;
    union dp_format format;
    union dp_r07 r07;
    union dp_r08 r08;
    union dp_r09 r09;
    union dp_r0a r0a;
    union dp_tones tones;
    union dp_r0c r0c;
    union dp_r0d r0d;
    union dp_speed speed;
    union dp_status status;
    union dp_byte tx_data;
    union dp_byte r11;
    union dp_byte conf;
    union dp_tx_level tx_level;
    union dp_byte abcode;
    union dp_r15 r15;
    union dp_byte r16;
    union dp_byte r17;
    union dp_byte ram_data;
    union dp_byte ram_data_high;
    union dp_byte r1a;
    union dp_dtmf dtmf;
    union dp_byte ram_addr;
    union dp_ram_control ram_control;
    union dp_irq irq;
    union dp_control control;
};
struct rc_flags {
    Uint8 unk_0_7 : 1;
    Uint8 retraining : 1;
    Uint8 renegotiating : 1;
    Uint8 retrain_started : 1;
    Uint8 renegotiation_started : 1;
    Uint8 renegotiation_retrained : 1;
    Uint8 training_progressed : 1;
    Uint8 : 1;
    Uint8 rdl_enabled : 1;
    Uint8 training_table_written : 1;
    Uint8 v34_measurement_configured : 1;
    Uint8 saved_rate_range : 1;
    Uint8 unk_1_3 : 1;
    Uint8 v32bis_fallback_checked : 1;
    Uint8 ceq_checked : 1;
    Uint8 unk_1_0 : 1;
    Uint8 unk_2_7 : 1;
    Uint8 unk_2_6 : 1;
    Uint8 unk_2_5 : 1;
    Uint8 unk_2_4 : 1;
    Uint8 tx_irq_deferred : 1;
    Uint8 saved_tx_irq : 1;
    Uint8 saved_rx_irq : 1;
    Uint8 saved_status_irq : 1;
    Uint8 : 1;
    Uint8 unk_3_6 : 1;
    Uint8 saved_fifo : 1;
    Uint8 in_interrupt : 1;
    Uint8 rx_only : 1;
    Uint8 tx_only : 1;
    Uint8 interrupt_on_carrier_loss : 1;
    Uint8 carrier_seen : 1;
    Uint8 : 8;
};
struct k56_flags {
    Uint8 auto_conf : 1;
    Uint8 keep_v34_rate_limits : 1;
    Uint8 v90_download : 1;
    Uint8 unk_0_4 : 1;
    Uint8 v34_download : 1;
    Uint8 fallback_limits_set : 1;
    Uint8 unk_0_1 : 1;
    Uint8 unk_0_0 : 1;
    Uint8 unk_1_7 : 1;
    Uint8 k56_as_v34 : 1;
    Uint8 v90_as_v34 : 1;
    Uint8 v90_modulation_checked : 1;
    Uint8 in_k56_training_window : 1;
    Uint8 k56_equalizer_checked : 1;
    Uint8 post_v8_download : 1;
    Uint8 unk_1_0 : 1;
    Uint8 training_control_cleared : 1;
    Uint8 receive_limit_adjusted : 1;
    Uint8 v34_retrain_counted : 1;
    Uint8 measure_eqm : 1;
    Uint8 fallback_requested : 1;
    Uint8 training_rate_programmed : 1;
    Uint8 : 2;
    Uint8 unk_3_7 : 1;
    Uint8 v90_state72_adjusted : 1;
    Uint8 b11_timing : 1;
    Uint8 k56_capabilities_checked : 1;
    Uint8 v8_parameter_checked : 1;
    Uint8 v8_workaround_enabled : 1;
    Uint8 renegotiation_timer_set : 1;
    Uint8 v34_progress_timer_set : 1;
    Uint8 v34_stall_recovery_started : 1;
    Uint8 v34_stall_command_sent : 1;
    Uint8 : 6;
};
extern volatile struct dp_registers *modem_dp_registers;
extern struct rc_flags modem_rc_flags;
extern struct k56_flags modem_k56_flags;
extern Uint8 modem_dp_handshake_status;
extern Uint8 modem_dp_wa5_state;
extern Uint8 modem_dp_max_v34_transmit_speed;
extern Uint8 modem_dp_max_v34_receive_speed;
extern Uint8 modem_dp_agressivity_level;
extern Uint16 modem_dp_rate_seq_r1;
extern Uint16 modem_dp_k56_training_cnt;
extern Uint16 modem_read_dp_ram(Uint16 address, Uint8 width);
extern void modem_write_dp_ram(Uint16 address, Uint16 value, Uint8 width);
extern void modem_dp_apply_new_config(void);
extern void modem_data_pump_error(Uint32 code);
extern const Uint8 modem_wa_training_coefficients[6][15];
extern Uint8 modem_wa_remote_bit_count;
extern Uint8 modem_wa_half_remote_bit_count;
extern Uint8 modem_wa_high_level_ratio;
extern Uint8 modem_wa_v34_status;
extern Uint32 modem_v34_level_accum;
extern Uint32 modem_wa_k56_eqm_sum;
extern Uint32 modem_v90_level_accum;
extern Uint32 modem_wa_k56_fallback_deadline;
extern Uint32 modem_v90_line_caps;
extern Uint32 modem_signal_ratio;
extern Uint8 modem_wa_rate_backoff;
extern Uint8 modem_wa_renegotiation_state;
extern Uint8 modem_wa_last_v34_tx_state;
extern Uint8 modem_wa_last_v34_rx_state;
extern Uint8 modem_wa_last_abcode;
extern Uint16 modem_wa_wa5_coefficient;
extern Uint16 modem_wa_baud_index;
extern Uint16 modem_wa_v34_retrains;
extern Uint32 modem_wa_abcode_change_count;
extern Uint32 modem_wa_renegotiation_deadline;
extern Uint32 modem_wa_v34_progress_deadline;
void modem_write_training_table(void);
void modem_init_wa_variables(void);
void modem_update_line_flags(void);
unsigned int modem_read_line_capabilities(void);
void modem_count_low_status_bits(void);
unsigned char modem_measure_signal_ratio(void);
void modem_monitor_v90_train(void);
void modem_monitor_k56_train(void);
char modem_select_wa5_coefficient(unsigned char tx_rate, unsigned char baud);
void modem_monitor_v34_train(void);
void modem_monitor_v32_train(void);
void modem_monitor_v34_rr(void);
void modem_monitor_v90_rr(void);
void modem_wa_v34_disc(void);
void modem_monitor_a_bcode(void);

void modem_write_training_table(void)
{
    Uint8 coefficient;
    Uint16 address = 0x3b0;
    modem_wa_baud_index = modem_read_dp_ram(0x2e3, 1);
    for (coefficient = 0; coefficient < 15; coefficient++) {
        modem_write_dp_ram(address++, modem_wa_training_coefficients[modem_wa_baud_index][coefficient],
                     1);
    }
}

void modem_init_wa_variables(void)
{
    modem_k56_flags.unk_1_7 = 0;
    modem_k56_flags.unk_0_0 = 0;
    modem_k56_flags.keep_v34_rate_limits = 0;
    modem_k56_flags.fallback_limits_set = 0;
    modem_k56_flags.v90_modulation_checked = 0;
    modem_k56_flags.k56_as_v34 = 0;
    modem_k56_flags.v90_as_v34 = 0;
    modem_k56_flags.in_k56_training_window = 0;
    modem_k56_flags.k56_equalizer_checked = 0;
    modem_k56_flags.v34_retrain_counted = 0;
    modem_k56_flags.receive_limit_adjusted = 0;
    modem_k56_flags.training_control_cleared = 0;
    modem_k56_flags.v90_state72_adjusted = 0;
    modem_k56_flags.b11_timing = 0;
    modem_k56_flags.k56_capabilities_checked = 0;
    modem_k56_flags.v8_parameter_checked = 0;
    modem_dp_k56_training_cnt = 0;
    modem_k56_flags.measure_eqm = 0;
    modem_k56_flags.fallback_requested = 0;
    modem_k56_flags.training_rate_programmed = 0;
    modem_rc_flags.training_table_written = 0;
    modem_rc_flags.v34_measurement_configured = 0;
    modem_rc_flags.training_progressed = 0;
    modem_rc_flags.ceq_checked = 0;
    modem_rc_flags.renegotiation_retrained = 0;
    modem_wa_v34_retrains = 0;
    modem_k56_flags.v34_progress_timer_set = 0;
    modem_k56_flags.v34_stall_recovery_started = 0;
    modem_k56_flags.v34_stall_command_sent = 0;
    modem_wa_last_abcode = 0;
    if (modem_dp_registers->r09.bit.originate && (modem_read_dp_ram(0x304, 1) & 0x10)) {
        modem_k56_flags.v8_workaround_enabled = 1;
    } else {
        modem_k56_flags.v8_workaround_enabled = 0;
    }
}

void modem_update_line_flags(void)
{
    Uint8 value;
    if (modem_k56_flags.v8_workaround_enabled) {
        if ((value = modem_read_dp_ram(0x303, 1)) & 2) {
            modem_write_dp_ram(0x303, value & 0xfffd, 1);
        }
        if (!modem_k56_flags.v8_parameter_checked && modem_dp_registers->r17.byte == 2) {
            modem_k56_flags.v8_parameter_checked = 1;
            if (modem_read_dp_ram(0x305, 1) & 1) {
                modem_write_dp_ram(0x335, 126, 1);
            }
        }
    }
}

unsigned int modem_read_line_capabilities(void)
{
    Uint32 caps = 0;
    Uint32 part;
    part = modem_read_dp_ram(0x6c1, 1);
    caps |= part;
    part = modem_read_dp_ram(0x6c2, 1);
    caps |= part << 8;
    part = modem_read_dp_ram(0x6c3, 1);
    caps |= part << 16;
    return caps;
}

void modem_count_low_status_bits(void)
{
    Uint8 bits;
    Uint8 mask;
    modem_wa_remote_bit_count = 0;
    bits = modem_read_dp_ram(0x6ea, 1);
    for (mask = 1; mask < 64; mask = mask << 1) {
        if (bits & mask) {
            modem_wa_remote_bit_count++;
        }
    }
}

unsigned char modem_measure_signal_ratio(void)
{
    Uint32 reference_level = 0;
    reference_level += modem_read_dp_ram(0xa62, 2);
    reference_level += modem_read_dp_ram(0xa61, 2);
    reference_level += modem_read_dp_ram(0xa60, 2);
    reference_level /= 3;
    modem_signal_ratio = modem_read_dp_ram(0xa63, 2) / reference_level;
    return modem_signal_ratio > 6 ? 1 : 0;
}

void modem_monitor_v90_train(void)
{
    Uint16 sample_high;
    Uint32 deadline;
    Uint8 receive_limit;
    Uint8 value;
    Uint16 code;
    Uint16 level;
    Uint16 sample;
    Uint8 rate;
    if (modem_dp_registers->r17.byte == 0xff) {
        return;
    }
    if (modem_dp_registers->r16.byte == 0xff) {
        return;
    }
    if ((!modem_k56_flags.measure_eqm && modem_dp_registers->r15.bit.rate_range == 1) ||
        modem_rc_flags.renegotiation_retrained) {
        modem_k56_flags.measure_eqm = 1;
        modem_dp_registers->r15.bit.rate_range = 0;
    }
    if (modem_dp_registers->r17.byte > 0x21 && modem_dp_registers->r16.byte > 0x22 &&
        modem_dp_registers->r17.byte < 0x60) {
        modem_rc_flags.training_progressed = 1;
    }
    if (!modem_k56_flags.training_control_cleared && modem_dp_registers->r17.byte >= 0x21 &&
        ((value = modem_read_dp_ram(0x3a5, 1)) & 4)) {
        modem_k56_flags.training_control_cleared = 1;
        modem_write_dp_ram(0x3a5, value & 0xfffb, 1);
    }
    if (modem_dp_registers->r17.byte > 0x2f && !modem_k56_flags.v90_modulation_checked) {
        modem_k56_flags.v90_modulation_checked = 1;
        if (!(modem_read_dp_ram(0x401, 1) & 1)) {
            modem_dp_registers->r15.bit.rate_range = modem_rc_flags.saved_rate_range;
            modem_k56_flags.v90_as_v34 = 1;
            return;
        }
    }
    if (modem_dp_registers->r17.byte > 0x30 && !modem_k56_flags.receive_limit_adjusted) {
        modem_k56_flags.receive_limit_adjusted = 1;
        receive_limit = modem_read_dp_ram(0x406, 1);
        modem_write_dp_ram(0x406, receive_limit & 0xff7f, 1);
    }
    if (!modem_k56_flags.v90_state72_adjusted && modem_dp_registers->r17.byte == 0x48) {
        modem_k56_flags.v90_state72_adjusted = 1;
        modem_write_dp_ram(0x49, 0xd0, 1);
    }
    if (modem_dp_registers->r16.byte != 0x62 || (modem_read_dp_ram(0x275, 2) & 0xff00) != 0x0e00) {
        return;
    }
    if (!modem_k56_flags.measure_eqm) {
        return;
    }
    if (modem_k56_flags.training_rate_programmed) {
        return;
    }
    modem_v90_level_accum = 0;
    modem_dp_registers->ram_control.bit.address = 0x20c >> 8;
    modem_dp_registers->ram_addr.byte = 0x20c & 0xff;
    for (sample = 0; sample < 400; sample++) {
        modem_dp_registers->ram_control.bit.busy = 1;
        modem_setup_timer(&deadline, 50);
        while (modem_dp_registers->ram_control.bit.busy) {
            if (modem_timer_expired(deadline)) {
                modem_data_pump_error(4100);
                return;
            }
        }
        sample_high = modem_dp_registers->ram_data_high.byte << 8;
        modem_v90_level_accum += (Uint16)(sample_high | modem_dp_registers->ram_data.byte);
    }
    modem_v90_level_accum >>= 11;
    receive_limit = modem_read_dp_ram(0x604, 1);
    if (modem_v90_line_caps = modem_read_line_capabilities(),
        modem_v90_level_accum < 81 && (modem_v90_line_caps & (1 << ((22) - 1)))) {
        rate = 22;
    } else if (modem_v90_level_accum < 113 && (modem_v90_line_caps & (1 << ((21) - 1)))) {
        rate = 21;
    } else if (modem_v90_level_accum < 129 && (modem_v90_line_caps & (1 << ((20) - 1)))) {
        rate = 20;
    } else if (modem_v90_level_accum < 145 && (modem_v90_line_caps & (1 << ((19) - 1)))) {
        rate = 19;
    } else if (modem_v90_level_accum < 177 && (modem_v90_line_caps & (1 << ((18) - 1)))) {
        rate = 18;
    } else if (modem_v90_level_accum < 189 && (modem_v90_line_caps & (1 << ((17) - 1)))) {
        rate = 17;
    } else if (modem_v90_level_accum < 208 && (modem_v90_line_caps & (1 << ((16) - 1)))) {
        rate = 16;
    } else if (modem_v90_level_accum < 216 && (modem_v90_line_caps & (1 << ((15) - 1)))) {
        rate = 15;
    } else if (modem_v90_level_accum < 232 && (modem_v90_line_caps & (1 << ((14) - 1)))) {
        rate = 14;
    } else if (modem_v90_level_accum < 246 && (modem_v90_line_caps & (1 << ((13) - 1)))) {
        rate = 13;
    } else if (modem_v90_level_accum < 251 && (modem_v90_line_caps & (1 << ((12) - 1)))) {
        rate = 12;
    } else if (modem_v90_level_accum < 262 && (modem_v90_line_caps & (1 << ((11) - 1)))) {
        rate = 11;
    } else if (modem_v90_level_accum < 282 && (modem_v90_line_caps & (1 << ((10) - 1)))) {
        rate = 10;
    } else if (modem_v90_level_accum < 288 && (modem_v90_line_caps & (1 << ((9) - 1)))) {
        rate = 9;
    } else if (modem_v90_level_accum < 298 && (modem_v90_line_caps & (1 << ((8) - 1)))) {
        rate = 8;
    } else if (modem_v90_level_accum < 309 && (modem_v90_line_caps & (1 << ((7) - 1)))) {
        rate = 7;
    } else if (modem_v90_level_accum < 313 && (modem_v90_line_caps & (1 << ((6) - 1)))) {
        rate = 6;
    } else if (modem_v90_level_accum < 317 && (modem_v90_line_caps & (1 << ((5) - 1)))) {
        rate = 5;
    } else if (modem_v90_level_accum < 325 && (modem_v90_line_caps & (1 << ((4) - 1)))) {
        rate = 4;
    } else if (modem_v90_level_accum < 335 && (modem_v90_line_caps & (1 << ((3) - 1)))) {
        rate = 3;
    } else if (modem_v90_level_accum < 337 && (modem_v90_line_caps & (1 << ((2) - 1)))) {
        rate = 2;
    } else if (modem_v90_level_accum < 341 && (modem_v90_line_caps & (1 << ((1) - 1)))) {
        rate = 1;
    } else {
        modem_k56_flags.fallback_requested = 1;
    }
    modem_count_low_status_bits();
    modem_wa_half_remote_bit_count = modem_wa_remote_bit_count >> 1;
    modem_wa_high_level_ratio = modem_measure_signal_ratio();
    modem_wa_rate_backoff = 0;
    code = modem_read_dp_ram(0x6c9, 2);
    level = modem_read_dp_ram(0xa63, 2);
    if (code == 0x2000) {
        if (level > 0x600 && rate > 5) {
            if (modem_wa_remote_bit_count <= 1) {
                rate -= 1;
            } else if (rate > 6) {
                rate -= 2;
            }
        }
    } else if ((code & 0xf000) == 0x2000) {
        if (level > 1000 || modem_signal_ratio >= 4) {
            modem_wa_rate_backoff = modem_wa_remote_bit_count <= 1 ? 1 : 2;
        }
    } else if ((code & 0xf000) == 0x3000 || (code & 0xf000) == 0x4000) {
        if (level > 0x200 && modem_wa_remote_bit_count >= 2) {
            modem_wa_rate_backoff = modem_wa_remote_bit_count > 1 ? 2 : 0;
        }
    }
    if (rate > modem_wa_rate_backoff) {
        rate -= modem_wa_rate_backoff;
    } else {
        modem_k56_flags.fallback_requested = 1;
    }
    if (rate > modem_wa_half_remote_bit_count) {
        rate -= modem_wa_half_remote_bit_count;
    } else {
        modem_k56_flags.fallback_requested = 1;
    }
    if (rate > modem_wa_high_level_ratio) {
        rate -= modem_wa_high_level_ratio;
    } else {
        modem_k56_flags.fallback_requested = 1;
    }
    if (rate > 2 && modem_dp_agressivity_level == 0) {
        rate -= 2;
    } else if (rate > 1 && modem_dp_agressivity_level == 1) {
        rate -= 1;
    }
    if (rate > 1) {
        rate -= 1;
    } else {
        modem_k56_flags.fallback_requested = 1;
    }
    if (rate > receive_limit) {
        rate = receive_limit;
    }
    if (rate == 1) {
        modem_k56_flags.fallback_requested = 1;
    }
    if (modem_k56_flags.fallback_requested) {
        modem_k56_flags.v90_as_v34 = 1;
        modem_write_dp_ram(0x401,
                     modem_read_dp_ram(0x401, 1) & 0xfffe, 1);
        modem_write_dp_ram(0x6c0, modem_read_dp_ram(0x6c0, 1) & 0xfffe, 1);
        modem_dp_registers->r15.bit.rate_range = 1;
    } else {
        modem_write_dp_ram(0x2e4, rate, 1);
    }
    modem_k56_flags.training_rate_programmed = 1;
}

void modem_monitor_k56_train(void)
{
    Uint16 sample_high;
    Uint16 receive_limit;
    Uint32 deadline;
    Uint8 value;
    Uint8 sample;
    Uint8 rate_limit;
    Uint16 near_level;
    Uint16 far_level;
    char low_rate;
    if (modem_dp_registers->r17.byte == 0xff) {
        return;
    }
    if (modem_dp_registers->r16.byte == 0xff) {
        return;
    }
    if (modem_k56_flags.fallback_requested) {
        if (modem_timer_expired(modem_wa_k56_fallback_deadline)) {
            modem_write_dp_ram(0x53, 0xff, 1);
            modem_k56_flags.in_k56_training_window = 0;
        } else {
            return;
        }
    }
    if (modem_dp_registers->r17.byte > 0x21 && modem_dp_registers->r16.byte > 0x22 &&
        modem_dp_registers->r17.byte < 0x60) {
        modem_rc_flags.training_progressed = 1;
    }
    if (!modem_k56_flags.training_control_cleared && modem_dp_registers->r17.byte >= 0x21 &&
        ((value = modem_read_dp_ram(0x3a5, 1)) & 4)) {
        modem_k56_flags.training_control_cleared = 1;
        modem_write_dp_ram(0x3a5, value & 0xfffb, 1);
    }
    if (!modem_k56_flags.in_k56_training_window && modem_dp_registers->r17.byte >= 0x20 &&
        modem_dp_registers->r17.byte <= 0x2f) {
        modem_k56_flags.in_k56_training_window = 1;
        if (modem_k56_flags.fallback_requested) {
            modem_k56_flags.fallback_limits_set = 1;
            modem_write_dp_ram(0xafb, 0x7fff, 2);
            modem_write_dp_ram(0xbfb, 0, 2);
            modem_k56_flags.k56_as_v34 = 1;
            modem_write_dp_ram(0x2e4, 14, 1);
            modem_dp_registers->r15.bit.rate_range = 1;
            return;
        }
    }
    if (modem_dp_registers->r17.byte > 0x2f) {
        if (modem_k56_flags.in_k56_training_window) {
            modem_k56_flags.in_k56_training_window = 0;
            if (!(modem_read_dp_ram(0x401, 1) & 1)) {
                modem_k56_flags.k56_as_v34 = 1;
                return;
            }
            if (modem_dp_registers->r15.bit.rate_range == 1) {
                modem_k56_flags.measure_eqm = 1;
                modem_dp_registers->r15.bit.rate_range = 0;
            }
        }
    }
    if (modem_dp_registers->r17.byte > 0x30 && !modem_k56_flags.receive_limit_adjusted) {
        modem_k56_flags.receive_limit_adjusted = 1;
        receive_limit = modem_read_dp_ram(0x406, 1);
        modem_write_dp_ram(0x406, receive_limit & 0xff7f, 1);
    }
    if (!modem_k56_flags.k56_capabilities_checked && modem_dp_registers->r17.byte >= 0x47) {
        modem_k56_flags.k56_capabilities_checked = 1;
        if ((modem_read_dp_ram(0x6ea, 1) & 0x3f) &&
            (modem_read_dp_ram(0x368, 1) & 0x40)) {
            modem_write_dp_ram(0x401,
                         modem_read_dp_ram(0x401, 1) & 0xfffe, 1);
            modem_write_dp_ram(0x276, 0, 1);
            modem_setup_timer(&modem_wa_k56_fallback_deadline, 10);
            modem_k56_flags.fallback_requested = 1;
            return;
        }
    }
    if (!modem_k56_flags.k56_equalizer_checked && modem_dp_registers->r17.byte >= 0x40 &&
        modem_dp_registers->r17.byte <= 0x4f) {
        if (modem_dp_registers->r15.bit.rate_range == 1) {
            modem_write_dp_ram(0xa29, modem_read_dp_ram(0xa29, 2), 2);
        }
        modem_k56_flags.k56_equalizer_checked = 1;
    }
    if (modem_dp_registers->r17.byte != 0x63 || modem_read_dp_ram(0x4d, 1) != 2) {
        return;
    }
    if (!modem_k56_flags.measure_eqm) {
        return;
    }
    if (!modem_k56_flags.training_rate_programmed) {
        modem_wa_k56_eqm_sum = 0;
        modem_dp_registers->ram_control.bit.address = 0x20c >> 8;
        modem_dp_registers->ram_addr.byte = 0x20c & 0xff;
        for (sample = 0; sample < 50; sample++) {
            modem_dp_registers->ram_control.bit.busy = 1;
            modem_setup_timer(&deadline, 50);
            while (modem_dp_registers->ram_control.bit.busy) {
                if (modem_timer_expired(deadline)) {
                    modem_data_pump_error(4120);
                    return;
                }
            }
            sample_high = modem_dp_registers->ram_data_high.byte << 8;
            modem_wa_k56_eqm_sum += (Uint16)(sample_high | modem_dp_registers->ram_data.byte);
        }
        modem_wa_k56_eqm_sum >>= 8;
        if (0) {
            modem_wa_k56_eqm_sum = 0x2e4;
        }
        if (rate_limit = modem_read_dp_ram(0x604, 1),
            modem_wa_k56_eqm_sum < 80 && rate_limit == 13) {
            modem_write_dp_ram(0x2e4, 11, 1);
        } else if (modem_wa_k56_eqm_sum < 144 && rate_limit >= 12) {
            modem_write_dp_ram(0x2e4, 11, 1);
        } else if (modem_wa_k56_eqm_sum < 149 && rate_limit >= 11) {
            modem_write_dp_ram(0x2e4, 11, 1);
        } else if (modem_wa_k56_eqm_sum < 166 && rate_limit >= 10) {
            modem_write_dp_ram(0x2e4, 10, 1);
        } else if (modem_wa_k56_eqm_sum < 176 && rate_limit >= 9) {
            modem_write_dp_ram(0x2e4, 9, 1);
        } else if (modem_wa_k56_eqm_sum < 192 && rate_limit >= 8) {
            modem_write_dp_ram(0x2e4, 8, 1);
        } else if (modem_wa_k56_eqm_sum < 208 && rate_limit >= 7) {
            modem_write_dp_ram(0x2e4, 7, 1);
        } else if (modem_wa_k56_eqm_sum < 224 && rate_limit >= 6) {
            modem_write_dp_ram(0x2e4, 6, 1);
        } else if (modem_wa_k56_eqm_sum < 229 && rate_limit >= 5) {
            modem_write_dp_ram(0x2e4, 5, 1);
        } else if (modem_wa_k56_eqm_sum < 240 && rate_limit >= 4) {
            modem_write_dp_ram(0x2e4, 4, 1);
        } else if (modem_wa_k56_eqm_sum < 256 && rate_limit >= 3) {
            modem_write_dp_ram(0x2e4, 3, 1);
            low_rate = 1;
        } else if (modem_wa_k56_eqm_sum < 261 && rate_limit >= 2) {
            modem_write_dp_ram(0x2e4, 2, 1);
            low_rate = 1;
        } else if (modem_wa_k56_eqm_sum < 272 && rate_limit >= 1) {
            modem_write_dp_ram(0x2e4, 1, 1);
            low_rate = 1;
        } else {
            modem_k56_flags.fallback_requested = 1;
            modem_write_dp_ram(0x401,
                         modem_read_dp_ram(0x401, 1) & 0xfffe, 1);
            modem_write_dp_ram(0x276, 0, 1);
        }
        if (low_rate) {
            near_level = modem_read_dp_ram(0x6a5, 2);
            far_level = modem_read_dp_ram(0x6a7, 2);
            if (near_level - far_level <= 10) {
                modem_k56_flags.fallback_requested = 1;
            }
        }
        if (modem_k56_flags.fallback_requested) {
            modem_write_dp_ram(0x401,
                         modem_read_dp_ram(0x401, 1) & 0xfffe, 1);
            modem_write_dp_ram(0x276, 0, 1);
            modem_setup_timer(&modem_wa_k56_fallback_deadline, 10);
        }
        modem_k56_flags.training_rate_programmed = 1;
    }
}

char modem_select_wa5_coefficient(unsigned char tx_rate, unsigned char baud)
{
    char found;
    switch (tx_rate) {
    case 11:
        switch (baud) {
        case 5:
            modem_wa_wa5_coefficient = 0x5f2;
            found = 1;
            break;
        case 4:
            modem_wa_wa5_coefficient = 0x2c8;
            found = 1;
            break;
        case 3:
            modem_wa_wa5_coefficient = 0x4f5;
            found = 1;
            break;
        default:
            found = 0;
            break;
        }
        break;
    case 12:
        switch (baud) {
        case 5:
            modem_wa_wa5_coefficient = 0x54d;
            found = 1;
            break;
        case 4:
            modem_wa_wa5_coefficient = 0x3ff;
            found = 1;
            break;
        default:
            found = 0;
            break;
        }
        break;
    default:
        found = 0;
        break;
    }
    return found;
}

void modem_monitor_v34_train(void)
{
    Uint16 sample_high;
    Uint8 value;
    Uint32 deadline;
    Uint8 mask;
    Uint8 sample;
    Uint8 rate_limit;
    Uint8 rate;
    if (0) {
        modem_rc_flags.saved_rate_range = modem_read_dp_ram(0x3a5, 1);
    }
    if ((modem_dp_registers->r17.byte & 0xf0) == 0x20) {
        if (!modem_k56_flags.v34_progress_timer_set) {
            modem_setup_timer(&modem_wa_v34_progress_deadline, 800);
            modem_k56_flags.v34_progress_timer_set = 1;
            modem_wa_last_v34_tx_state = modem_dp_registers->r17.byte;
            modem_wa_last_v34_rx_state = modem_dp_registers->r16.byte;
        } else if (modem_wa_last_v34_tx_state != modem_dp_registers->r17.byte ||
                   modem_wa_last_v34_rx_state != modem_dp_registers->r16.byte) {
            modem_setup_timer(&modem_wa_v34_progress_deadline, 800);
            modem_wa_last_v34_tx_state = modem_dp_registers->r17.byte;
            modem_wa_last_v34_rx_state = modem_dp_registers->r16.byte;
        } else if (modem_wa_last_v34_tx_state == modem_dp_registers->r17.byte ||
                   modem_wa_last_v34_tx_state == modem_dp_registers->r16.byte) {
            if (modem_timer_expired(modem_wa_v34_progress_deadline)) {
                if (!modem_k56_flags.v34_stall_recovery_started) {
                    value = modem_read_dp_ram(0x52, 1);
                    modem_write_dp_ram(0x52, value & 0xffdf, 1);
                    modem_write_dp_ram(0x2ad, 0, 1);
                    modem_k56_flags.v34_stall_recovery_started = 1;
                    modem_setup_timer(&modem_wa_v34_progress_deadline, 400);
                } else if (!modem_k56_flags.v34_stall_command_sent) {
                    modem_dp_apply_new_config();
                    modem_k56_flags.v34_stall_command_sent = 1;
                }
            }
        }
    } else {
        modem_k56_flags.v34_progress_timer_set = 0;
        modem_k56_flags.v34_stall_recovery_started = 0;
        modem_k56_flags.v34_stall_command_sent = 0;
    }
    if (!modem_k56_flags.fallback_limits_set &&
        (modem_k56_flags.unk_1_7 || modem_k56_flags.unk_0_0)) {
        modem_k56_flags.fallback_limits_set = 1;
        modem_write_dp_ram(0xafb, 0x7fff, 2);
        modem_write_dp_ram(0xbfb, 0, 2);
        modem_dp_registers->r15.bit.rate_range = 1;
    }
    if (modem_dp_registers->r17.byte > 0x21 && modem_dp_registers->r16.byte > 0x22 &&
        modem_dp_registers->r17.byte < 0x60) {
        modem_rc_flags.training_progressed = 1;
    }
    if (!modem_k56_flags.training_control_cleared && !modem_k56_flags.unk_1_7 &&
        !modem_k56_flags.unk_0_0 && modem_dp_registers->r17.byte >= 0x21 &&
        ((mask = modem_read_dp_ram(0x3a5, 1)) & 4)) {
        modem_k56_flags.training_control_cleared = 1;
        modem_write_dp_ram(0x3a5, mask & 0xfffb, 1);
    }
    if (!modem_k56_flags.v34_retrain_counted && modem_dp_registers->r17.byte > 0x22 &&
        modem_dp_registers->r17.byte < 0x2a) {
        modem_k56_flags.v34_retrain_counted = 1;
        modem_wa_v34_retrains++;
        if (modem_wa_v34_retrains > 1) {
            modem_dp_registers->r15.bit.rate_range = modem_rc_flags.saved_rate_range;
        }
        modem_rc_flags.v34_measurement_configured = 0;
        modem_k56_flags.training_rate_programmed = 0;
        if (!(modem_read_dp_ram(0x11b, 1) & 0x20) && !(modem_read_dp_ram(0x11a, 1) & 1)) {
            modem_dp_wa5_state = 0;
            if (!modem_dp_registers->r09.bit.originate) {
                modem_write_dp_ram(0x101, 31, 1);
            }
        } else {
            modem_dp_wa5_state = 3;
        }
    }
    if (!modem_k56_flags.keep_v34_rate_limits && modem_dp_registers->r17.byte >= 0x30) {
        modem_write_dp_ram(0x604, modem_dp_max_v34_receive_speed, 1);
        modem_write_dp_ram(0x605, modem_dp_max_v34_transmit_speed, 1);
    }
    if (modem_rc_flags.training_table_written == 0 && modem_dp_registers->r15.bit.rate_range == 1 &&
        modem_dp_registers->r17.byte == 0x40) {
        value = modem_read_dp_ram(0x3a5, 1);
        modem_write_dp_ram(0x3a5, value | 0x10, 1);
        modem_write_training_table();
        modem_rc_flags.training_table_written = 1;
    }
    if (modem_dp_registers->r17.byte == 0x63) {
        modem_k56_flags.v34_retrain_counted = 0;
        if (!modem_rc_flags.v34_measurement_configured) {
            if ((modem_wa_v34_status = modem_read_dp_ram(0x39a, 1)) <= 4 || modem_wa_baud_index < 3 ||
                !(modem_read_dp_ram(0x382, 2) & 0x3ff0) ||
                !modem_dp_registers->r15.bit.rate_range) {
                modem_k56_flags.measure_eqm = 0;
            } else {
                modem_write_dp_ram(0xa29, 0x7800, 2);
                modem_write_dp_ram(0xb29, 0x7f00, 2);
                modem_dp_registers->r15.bit.rate_range = 0;
                modem_k56_flags.measure_eqm = 1;
            }
            modem_rc_flags.v34_measurement_configured = 1;
        }
        if (modem_read_dp_ram(0x4d, 1) == 2 && modem_k56_flags.measure_eqm &&
            !modem_k56_flags.training_rate_programmed) {
            modem_v34_level_accum = 0;
            modem_dp_registers->ram_control.bit.address = 0x20c >> 8;
            modem_dp_registers->ram_addr.byte = 0x20c & 0xff;
            for (sample = 0; sample < 50; sample++) {
                modem_dp_registers->ram_control.bit.busy = 1;
                modem_setup_timer(&deadline, 50);
                while (modem_dp_registers->ram_control.bit.busy) {
                    if (modem_timer_expired(deadline)) {
                        modem_data_pump_error(4140);
                        return;
                    }
                }
                sample_high = modem_dp_registers->ram_data_high.byte << 8;
                modem_v34_level_accum += (Uint16)(sample_high | modem_dp_registers->ram_data.byte);
            }
            modem_v34_level_accum >>= 8;
            rate_limit = modem_read_dp_ram(0x604, 1);
            if (modem_wa_baud_index == 5) {
                if (modem_v34_level_accum <= 42 && rate_limit == 14) {
                    rate = 14;
                } else if (modem_v34_level_accum <= 64 && rate_limit >= 13) {
                    rate = 13;
                } else if (modem_v34_level_accum <= 106 && rate_limit >= 12) {
                    rate = 12;
                } else if (modem_v34_level_accum <= 175 && rate_limit >= 11) {
                    rate = 11;
                } else if (modem_v34_level_accum <= 293 && rate_limit >= 10) {
                    rate = 10;
                } else if (modem_v34_level_accum <= 500 && rate_limit >= 9) {
                    rate = 9;
                } else if (modem_v34_level_accum <= 731 && rate_limit >= 8) {
                    rate = 8;
                } else if (modem_v34_level_accum <= 1150 && rate_limit >= 7) {
                    rate = 7;
                } else if (modem_v34_level_accum <= 1800 && rate_limit >= 6) {
                    rate = 6;
                } else {
                    rate = 5;
                }
            } else if (modem_wa_baud_index == 4 || modem_wa_baud_index == 3) {
                if (modem_v34_level_accum <= 46 && rate_limit >= 13 && modem_wa_baud_index == 4) {
                    rate = 13;
                } else if (modem_v34_level_accum <= 64 && rate_limit >= 12) {
                    rate = 12;
                } else if (modem_v34_level_accum <= 146 && rate_limit >= 11) {
                    rate = 11;
                } else if (modem_v34_level_accum <= 265 && rate_limit >= 10) {
                    rate = 10;
                } else if (modem_v34_level_accum <= 450 && rate_limit >= 9) {
                    rate = 9;
                } else if (modem_v34_level_accum <= 750 && rate_limit >= 8) {
                    rate = 8;
                } else if (modem_v34_level_accum <= 1200 && rate_limit >= 7) {
                    rate = 7;
                } else if (modem_v34_level_accum <= 1850 && rate_limit >= 6) {
                    rate = 6;
                } else {
                    rate = 5;
                }
            }
            modem_write_dp_ram(0x2e4, rate, 1);
            modem_k56_flags.training_rate_programmed = 1;
        }
    }
    switch (modem_dp_wa5_state) {
    case 0:
        if (modem_dp_registers->r17.byte == 0x65) {
            if (modem_select_wa5_coefficient(modem_read_dp_ram(0x2e5, 1),
                                       modem_read_dp_ram(0x2e3, 1)) == 1) {
                modem_dp_wa5_state = 1;
            } else {
                modem_dp_wa5_state = 2;
            }
        }
        break;
    case 1:
        if (modem_dp_registers->r17.byte == 0x67) {
            modem_write_dp_ram(0x840, modem_wa_wa5_coefficient, 2);
            modem_dp_wa5_state = 2;
        }
        break;
    case 2:
        if (modem_dp_registers->r17.byte != 0x65) {
            modem_dp_wa5_state = 0;
        }
        break;
    case 3:
        break;
    }
}

void modem_monitor_v32_train(void)
{
    if (modem_dp_registers->r0c.bit.unk_bit3 || modem_dp_registers->r0c.bit.unk_bit2) {
        modem_rc_flags.training_progressed = 1;
        modem_dp_handshake_status = 1;
        if (modem_dp_registers->r09.bit.originate == 1) {
            modem_dp_rate_seq_r1 = modem_read_dp_ram(0x208, 2);
        } else {
            modem_dp_rate_seq_r1 = modem_read_dp_ram(0x204, 2);
        }
    } else if (modem_dp_registers->r0c.bit.unk_bit0) {
        modem_dp_handshake_status = 3;
        if (modem_read_dp_ram(0x208, 2) == 0x111) {
            modem_dp_handshake_status = 7;
        }
        modem_dp_registers->r0c.bit.unk_bit0 = 0;
    } else if (modem_dp_registers->r0d.bit.unk_bit5) {
        modem_dp_handshake_status = 8;
    } else if (modem_dp_registers->r0d.bit.unk_bit4) {
        modem_dp_handshake_status = 9;
    } else if (modem_dp_registers->r0d.bit.unk_bit3) {
        modem_dp_handshake_status = 10;
    } else if (modem_dp_registers->r0c.bit.unk_bit7 || modem_dp_registers->r0c.bit.unk_bit6 ||
               modem_dp_registers->r0c.bit.unk_bit5 || modem_dp_registers->r0c.bit.unk_bit4) {
        modem_dp_handshake_status = 11;
    } else if (modem_dp_registers->r0a.bit.unk_bit7) {
        modem_dp_handshake_status = 12;
    }
}

void modem_monitor_v34_rr(void)
{
    char restarted = 0;
    Uint8 value;
    switch (modem_dp_wa5_state) {
    case 0:
        if (modem_dp_registers->r17.byte == 0x85) {
            if (modem_select_wa5_coefficient(modem_read_dp_ram(0x2e5, 1),
                                       modem_read_dp_ram(0x2e3, 1)) == 1) {
                modem_dp_wa5_state = 1;
            } else {
                modem_dp_wa5_state = 2;
            }
        }
        break;
    case 1:
        if (modem_dp_registers->r17.byte == 0x87) {
            modem_write_dp_ram(0x840, modem_wa_wa5_coefficient, 2);
            modem_dp_wa5_state = 2;
        }
        break;
    case 2:
        if (modem_dp_registers->r17.byte != 0x85) {
            modem_dp_wa5_state = 0;
        }
        break;
    case 3:
        break;
    }
    if ((modem_dp_registers->r17.byte & 0xf0) == 0x80) {
        if (!modem_k56_flags.renegotiation_timer_set) {
            modem_setup_timer(&modem_wa_renegotiation_deadline, 500);
            modem_k56_flags.renegotiation_timer_set = 1;
            modem_wa_renegotiation_state = modem_dp_registers->r17.byte;
        } else if (modem_wa_renegotiation_state == modem_dp_registers->r17.byte &&
                   modem_timer_expired(modem_wa_renegotiation_deadline)) {
            value = modem_read_dp_ram(0x45, 1);
            modem_write_dp_ram(0x45, value | 0x20, 1);
            restarted = 1;
        } else if (modem_wa_renegotiation_state != modem_dp_registers->r17.byte) {
            modem_setup_timer(&modem_wa_renegotiation_deadline, 500);
            modem_wa_renegotiation_state = modem_dp_registers->r17.byte;
        }
    }
    if (restarted == 1 || (modem_dp_registers->r17.byte & 0xf0) == 0x20) {
        modem_init_wa_variables();
        modem_rc_flags.renegotiation_retrained = 1;
        modem_rc_flags.retraining = 1;
        modem_rc_flags.renegotiating = 0;
        if (modem_rc_flags.renegotiation_started) {
            modem_rc_flags.retrain_started = 1;
        }
    }
}

void modem_monitor_v90_rr(void)
{
    char restarted = 0;
    Uint8 value;
    if (modem_dp_registers->r17.byte == 0x84 || modem_dp_registers->r17.byte == 0x85) {
        if (!modem_k56_flags.renegotiation_timer_set) {
            modem_setup_timer(&modem_wa_renegotiation_deadline, 200);
            modem_k56_flags.renegotiation_timer_set = 1;
            modem_wa_renegotiation_state = modem_dp_registers->r17.byte;
        } else if (modem_wa_renegotiation_state == modem_dp_registers->r17.byte &&
                   modem_timer_expired(modem_wa_renegotiation_deadline)) {
            value = modem_read_dp_ram(0x45, 1);
            modem_write_dp_ram(0x45, value | 0x20, 1);
            restarted = 1;
        } else if (modem_wa_renegotiation_state != modem_dp_registers->r17.byte) {
            modem_setup_timer(&modem_wa_renegotiation_deadline, 200);
            modem_wa_renegotiation_state = modem_dp_registers->r17.byte;
        }
    }
    if (restarted == 1 || (modem_dp_registers->r17.byte & 0xf0) == 0x20) {
        modem_init_wa_variables();
        modem_rc_flags.renegotiation_retrained = 1;
        modem_rc_flags.retraining = 1;
        modem_rc_flags.renegotiating = 0;
        modem_k56_flags.renegotiation_timer_set = 0;
        if (modem_rc_flags.renegotiation_started) {
            modem_rc_flags.retrain_started = 1;
        }
    }
}

void modem_wa_v34_disc(void)
{
}

void modem_monitor_a_bcode(void)
{
    if (modem_dp_registers->abcode.byte != modem_wa_last_abcode) {
        modem_wa_last_abcode = modem_dp_registers->abcode.byte;
        modem_wa_abcode_change_count++;
    }
}
