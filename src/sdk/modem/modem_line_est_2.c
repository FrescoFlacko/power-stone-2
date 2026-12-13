/* @unit 0c2f8530-0c2f9af8 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern void modem_blacklist_handle_event(Uint8 event);
extern void modem_cmd_make_link(void);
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
extern void modem_country_init_call_progress(void);
extern char modem_country_busy_test(Uint8 tone, Uint32 length);
extern char modem_country_ringback_test(Uint8 tone, Uint32 length);
extern char modem_country_congested_test(Uint8 tone, Uint32 length);
extern char modem_country_unobtainable_test(Uint8 tone, Uint32 length);
extern void modem_dce_ignore_rx_async(char ignore);
extern char modem_dial_line_est_abort(void);
extern void modem_dte_set_cts(char on);
extern void modem_dte_set_dsr(char on);
extern Uint32 modem_ec_invalid_data_timer;
extern Uint8 modem_bmr_registers[33];
extern Uint32 modem_rate_reset_source;
extern Uint8 modem_cmd_response_buffer[8];
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
enum maintain_state {
    MAINTAIN_IDLE = 0,
    MAINTAIN_DIAL = 1,
    MAINTAIN_ESTABLISH = 2,
    MAINTAIN_WAIT_CONNECT = 3,
    MAINTAIN_ONLINE = 4,
    MAINTAIN_DRAIN = 6,
    MAINTAIN_CLEAR_DOWN = 8
};
extern void modem_send_coded_message(Uint8 code, const char *text);
extern void modem_send_carrier_message(void);
extern Uint8 modem_s_registers[80];
extern Uint8 S3_THEN, S4_MASK, Z_COMMAND, modem_sreg_22, modem_sreg_41, s27_copy, s31_copy;
extern Uint32 modem_line_estab_timer, auto_fax_timer;
extern Uint32 modem_base_deadline, modem_delay_deadline, modem_report_deadline, cng_timer;
extern Uint8 modem_dp_max_rate;
extern Uint32 modem_capability_mask;
extern Uint8 modem_no_connection_yet, modem_peak_rx_rate_code,
    modem_peak_tx_rate_code;
extern Uint8 modem_current_rx_rate_code, modem_current_tx_rate_code;
extern Uint8 modem_line_estab_phase, modem_reported_tx_rate_code;
extern Uint32 modem_ct_timer;
extern Uint8 modem_calling_tone_on, modem_previous_filter_state, modem_rate_reset_status;
extern Uint32 modem_rate_reset_snapshot, rts_to_cts_timer, dtr_timer, ring_timer,
    lease_line_timer;
extern Uint8 modem_maintain_phase, ring_monitor_phase, v24_anl_previous,
    v24_rdl_previous;
extern Uint8 modem_at_speed, format_of_AT, prsc_100;
extern Uint8 modem_timer_at_4k8;
extern Uint32 modem_dial_timer, dial_timer2, last_digit_timer;
extern Uint8 modem_mute_is_on, NoSilenceFor210ms;
extern void modem_dp_set_handshake_tone_detector(Uint16 profile, Uint8 handshake);
extern Uint8 modem_dp_filter_test(void);
extern void modem_dp_set_originate(void);
extern void modem_dp_set_answer(void);
extern void modem_dp_set_ceq(Uint8 on);
extern void modem_dp_set_v13(void);
extern void modem_dp_disable_v25_answer_tone(void);
extern void modem_dp_set_tx_level(Uint8 level);
extern void modem_dp_set_guard_tone(Uint8 tone);
extern Uint8 modem_dp_answer_tone_filter_test(void);
extern void modem_dp_start_tone_generator(Uint16 frequency);
extern void modem_dp_stop_tone_generator(void);
extern void modem_dp_set_modulation_type(Uint32 mask, Uint8 min_rate, Uint8 max_rate,
                            Uint8 min_rx_rate, Uint8 max_rx_rate);
extern void modem_dp_init_handshake(void);
extern Uint8 modem_dp_monitor_handshake(void);
extern void modem_dp_get_modulation_type(Uint32 *mask, Uint8 *tx_rate, Uint8 *rx_rate);
extern void modem_dp_set_v8_ci(char ci);
extern void modem_dp_set_v8_parameters(Uint8 parameters);
extern void modem_dp_set_v34_parameters(Uint32 parameters);
extern void modem_dp_set_sync_mode(Uint8 mode);
extern char sound_device_read_status_bit_four(void);
extern void modem_dp_enable_rdl(void);
extern void modem_dp_disable_rdl(void);
extern void modem_dp_start_sending_clear_down(void);
extern char modem_dp_is_clear_down_sent(void);
extern void modem_dp_get_avail_mod_type(Uint32 *mask, Uint8 *rate);
extern void modem_line_set_mute(char on);
extern void modem_target_set_tci_timer(Uint16 ticks);
extern void modem_target_set_volume(Uint8 level);
extern void modem_update_ois(void);
extern void modem_release_active_link(void);
extern void modem_set_command_mode(void);
extern void modem_adj_spk_level(void);
extern void modem_filter_modulation_mask(Uint32 *modem_line_modulations, Uint8 min_tx,
                                  Uint8 max_tx, Uint8 min_rx, Uint8 max_rx);
extern Uint32 modem_v25ter_find_max_bit(Uint32 mask);
extern Uint32 modem_line_modulations;
extern Uint8 modem_line_minimum_tx;
extern Uint8 modem_line_maximum_tx;
extern Uint8 modem_line_minimum_rx;
extern Uint8 modem_line_maximum_rx;
void modem_line_estab(void);
void modem_abort_call(unsigned char result);
void modem_set_fax_is_on(void);
void modem_begin_handshake(void);
void modem_select_dce_speed(char update);
unsigned char modem_lest_get_min_rate(void);
unsigned char modem_lest_get_max_rate(void);
unsigned char modem_lest_get_min_rx_rate(void);
unsigned char modem_lest_get_max_rx_rate(void);
unsigned int modem_lest_get_modulation_mask(void);
void modem_lest_update_mod_rates(void);
char modem_rates_allowed(void);
void modem_get_rates(unsigned int *mask, unsigned char *min_tx, unsigned char *max_tx, unsigned char *min_rx,
                      unsigned char *max_rx, char update);
void modem_select_modulation(unsigned int *mask, unsigned char *max_tx, unsigned char *max_rx,
                              char update);
unsigned char modem_rate_code_clamp(unsigned char speed);
unsigned int modem_decode_event_mask(unsigned char setting);
unsigned char modem_report_rate_from_code(unsigned char setting);
unsigned char modem_decode_line_rate(unsigned char rate);
void modem_refresh_rate_codes(void);
void modem_reset_rate_monitor(void);
unsigned char modem_detect_busy_ringback(void);
void modem_init_answer_tone_detector(void);
char modem_refresh_mode_deadlines(void);
void modem_start_calling_tone(void);
void modem_advance_calling_tone(void);
void modem_set_sync_mode(void);
void modem_prepare_link(void);

void modem_line_estab(void)
{
    Uint16 status;
    if (modem_dial_line_est_abort()) {
        modem_sreg_41 = 0;
        modem_abort_call(3);
        if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
            modem_blacklist_handle_event(0x01);
        }
        return;
    }
    switch (modem_line_estab_phase) {
    case 0:
        modem_get_rates(&modem_line_modulations, &modem_line_minimum_tx, &modem_line_maximum_tx, &modem_line_minimum_rx, &modem_line_maximum_rx, 0);
        if ((*(Uint8 *)(modem_s_registers + (22))) & 0x0c) {
            modem_adj_spk_level();
        }
        (*(volatile Uint8 *)(modem_bmr_registers + (7))) &= ~0x80;
        (*(volatile Uint8 *)(modem_bmr_registers + (10))) &= 0x6b;
        (*(volatile Uint8 *)(modem_bmr_registers + (11))) &= 0xf6;
        (*(volatile Uint8 *)(modem_bmr_registers + (12))) &= 0xfe;
        (*(volatile Uint8 *)(modem_bmr_registers + (14))) &= 0xef;
        (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= 0x04 | 0x08;
        modem_dce_ignore_rx_async(1);
        (*(volatile Uint8 *)(modem_bmr_registers + (6))) = ((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0xf8) | 9;
        if (!((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
            modem_setup_timer(&modem_line_estab_timer, (2 * 100));
            if ((*(Uint8 *)(modem_s_registers + (27))) & 0x04) {
                modem_begin_handshake();
            } else {
                modem_line_estab_phase = 2;
            }
        } else if ((*(Uint8 *)(modem_s_registers + (27))) & 0x04) {
            modem_begin_handshake();
        } else {
            modem_reset_rate_monitor();
            modem_init_answer_tone_detector();
            modem_line_estab_phase = 3;
            modem_setup_timer(&modem_line_estab_timer, (*(Uint8 *)(modem_s_registers + (7))) * 100);
        }
        break;
    case 3:
        if (modem_timer_expired(modem_dial_timer)) {
            modem_line_estab_phase = 4;
            modem_start_calling_tone();
            if (modem_mute_is_on) {
                modem_line_set_mute(0);
                modem_mute_is_on = 0;
            }
        }
    case 4:
        status = modem_detect_busy_ringback();
        if (status == 2) {
            modem_abort_call(7);
            if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
                modem_blacklist_handle_event(0x08);
            }
            return;
        } else if (status == 3) {
            modem_abort_call(99);
            return;
        } else if (status == 4) {
            modem_abort_call(7);
            return;
        } else if (status == 1) {
            modem_send_coded_message(18, ((void *)0));
        } else if (modem_refresh_mode_deadlines()) {
            modem_begin_handshake();
            if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
                modem_blacklist_handle_event(0x40);
            }
            return;
        }
        if (modem_line_estab_phase == 4) {
            modem_advance_calling_tone();
        }
        if (modem_timer_expired(modem_line_estab_timer)) {
            (*(Uint8 *)(modem_s_registers + (45))) = 2;
            modem_abort_call(3);
            if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
                modem_blacklist_handle_event(0x10);
            }
        }
        break;
    case 2:
        if (modem_timer_expired(modem_line_estab_timer)) {
            modem_begin_handshake();
        }
        break;
    case 5:
        if (modem_timer_expired(modem_line_estab_timer)) {
            (*(Uint8 *)(modem_s_registers + (45))) = 2;
            modem_abort_call(3);
            if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
                modem_blacklist_handle_event(0x04);
            }
            else {
            }
            break;
        }
        status = modem_dp_monitor_handshake();
        if (status == 5) {
            modem_abort_call(3);
            return;
            break;
        } else if (status == 1) {
        } else if (status == 3) {
            if (modem_rates_allowed()) {
                modem_line_estab_phase = 6;
            } else {
                modem_dp_start_sending_clear_down();
                modem_line_estab_phase = 9;
                return;
            }
        }
        if (sound_device_read_status_bit_four()) {
            modem_dte_set_dsr(0);
        }
        break;
    case 9:
        if (modem_dp_is_clear_down_sent()) {
            modem_abort_call(3);
        }
        break;
    case 6:
        modem_peak_rx_rate_code = 0;
        modem_peak_tx_rate_code = 0;
        modem_no_connection_yet = 0;
        modem_refresh_rate_codes();
        if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
            modem_blacklist_handle_event(0x80);
        }
        modem_setup_timer(&modem_ec_invalid_data_timer, 0);
        if (((*(Uint8 *)(modem_s_registers + (22))) & 0x0c) != 0x08) {
            modem_target_set_volume(0);
        }
        if (((!((*(Uint8 *)(modem_s_registers + (27))) & 0x03) && ((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) && ((*(Uint8 *)(modem_s_registers + (36))) & 0x0c)) ||
            (!((*(Uint8 *)(modem_s_registers + (14))) & 0x80) && ((*(Uint8 *)(modem_s_registers + (36))) & 0xc0))) {
            modem_dce_ignore_rx_async(0);
            modem_prepare_link();
        } else {
            modem_line_estab_phase = 7;
        }
        break;
    case 7:
        if (modem_timer_expired(modem_ec_invalid_data_timer)) {
            modem_dce_ignore_rx_async(0);
            modem_prepare_link();
        }
        break;
    }
}

void modem_abort_call(unsigned char result)
{
    modem_release_active_link();
    modem_send_coded_message(result, ((void *)0));
    modem_set_command_mode();
}

void modem_set_fax_is_on(void)
{
    modem_target_set_tci_timer(100);
    modem_timer_at_4k8 = 0;
}

void modem_begin_handshake(void)
{
    Uint8 level;
    modem_dp_set_v8_ci(0);
    if ((*(Uint8 *)(modem_s_registers + (27))) & 0x04) {
        (*(volatile Uint8 *)(modem_bmr_registers + (11))) |= 0x10;
        modem_dp_disable_v25_answer_tone();
    }
    if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
        modem_dp_set_originate();
    } else {
        modem_dp_set_answer();
    }
    modem_select_dce_speed(0);
    if ((*(Uint8 *)(modem_s_registers + (27))) & 0x04) {
        level = (*(Uint8 *)(modem_s_registers + (58)));
    } else {
        level = ((*(Uint8 *)(modem_s_registers + (32))) & 0x10) ? (Sint8)(*(Uint8 *)(modem_s_registers + (33))) : (Sint8)(*(Uint8 *)(modem_s_registers + (35)));
    }
    modem_dp_set_tx_level(level);
    modem_dp_set_ceq(!((*(Uint8 *)(modem_s_registers + (49))) & 0x80));
    if ((*(Uint8 *)(modem_s_registers + (23))) & 0x01) {
        modem_dp_enable_rdl();
    } else {
        modem_dp_disable_rdl();
    }
    if (!(modem_current_country->options & 0x0200)) {
        if ((*(Uint8 *)(modem_s_registers + (23))) & 0x80) {
            modem_dp_set_guard_tone(2);
        } else if ((*(Uint8 *)(modem_s_registers + (23))) & 0x40) {
            modem_dp_set_guard_tone(1);
        } else {
            modem_dp_set_guard_tone(0);
        }
    } else if (modem_current_country->options & 0x0400) {
        modem_dp_set_guard_tone(2);
    } else {
        modem_dp_set_guard_tone(1);
    }
    if ((*(Uint8 *)(modem_s_registers + (27))) & 0x03) {
        modem_set_sync_mode();
        if ((*(Uint8 *)(modem_s_registers + (31))) & 4) {
            modem_dp_set_v13();
        }
    }
    modem_dp_init_handshake();
    modem_line_estab_phase = 5;
    modem_setup_timer(&modem_line_estab_timer, (60 * 100));
}

void modem_select_dce_speed(char update)
{
    Uint32 v34;
    Uint8 v8;
    if (modem_capability_mask & 0x80) {
        v8 = (*(Uint8 *)(modem_s_registers + (55)));
        v34 = ((*(Uint8 *)(modem_s_registers + (53))) << 8) + ((*(Uint8 *)(modem_s_registers + (54))) << 16) + ((Uint32)(*(Uint8 *)(modem_s_registers + (50))) << 24) +
              (*(Uint8 *)(modem_s_registers + (52)));
        if (((!((*(Uint8 *)(modem_s_registers + (27))) & 0x03) && ((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) && ((*(Uint8 *)(modem_s_registers + (36))) & 8)) ||
            (!((*(Uint8 *)(modem_s_registers + (14))) & 0x80) && ((*(Uint8 *)(modem_s_registers + (36))) & 0x80))) {
            v8 |= 8;
        } else {
            v8 &= 0xf7;
        }
        if ((((!((*(Uint8 *)(modem_s_registers + (27))) & 0x03) && ((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) && ((*(Uint8 *)(modem_s_registers + (36))) & 0x0f) == 1) || (!((*(Uint8 *)(modem_s_registers + (14))) & 0x80) && ((*(Uint8 *)(modem_s_registers + (36))) & 0xf0) == 0x10))) {
            v34 &= ~0x01;
        }
        modem_dp_set_v8_parameters(v8);
        modem_dp_set_v34_parameters(v34);
    }
    if (update) {
        modem_get_rates(&modem_line_modulations, &modem_line_minimum_tx, &modem_line_maximum_tx, &modem_line_minimum_rx, &modem_line_maximum_rx, 1);
    }
    modem_reported_tx_rate_code = modem_decode_line_rate(modem_line_maximum_tx);
    modem_dp_set_modulation_type(modem_line_modulations, modem_line_minimum_tx, modem_line_maximum_tx, modem_line_minimum_rx,
                           modem_line_maximum_rx);
}

unsigned char modem_lest_get_min_rate(void)
{
    return modem_line_minimum_tx;
}

unsigned char modem_lest_get_max_rate(void)
{
    return modem_line_maximum_tx;
}

unsigned char modem_lest_get_min_rx_rate(void)
{
    return modem_line_minimum_rx;
}

unsigned char modem_lest_get_max_rx_rate(void)
{
    return modem_line_maximum_rx;
}

unsigned int modem_lest_get_modulation_mask(void)
{
    return modem_line_modulations;
}

void modem_lest_update_mod_rates(void)
{
    modem_get_rates(&modem_line_modulations, &modem_line_minimum_tx, &modem_line_maximum_tx, &modem_line_minimum_rx, &modem_line_maximum_rx, 0);
}

char modem_rates_allowed(void)
{
    Uint32 negotiated;
    Uint8 available_rate;
    Uint8 tx;
    Uint8 rx;
    Uint32 available;
    Uint8 max_rx;
    Uint8 max_tx;
    modem_dp_get_modulation_type(&negotiated, &tx, &rx);
    modem_dp_get_avail_mod_type(&available, &available_rate);
    max_tx = modem_line_maximum_tx ? (Sint8)modem_line_maximum_tx : (Sint8)available_rate;
    max_rx = modem_line_maximum_rx ? (Sint8)modem_line_maximum_rx : (Sint8)available_rate;
    if (!(negotiated & modem_line_modulations)) {
        if (negotiated != modem_line_modulations || negotiated) {
            return 0;
        }
    }
    if (max_tx < tx || modem_line_minimum_tx > tx) {
        return 0;
    }
    if (negotiated & (0x80 | 0x100 | 0x200)) {
        if (max_rx < rx || modem_line_minimum_rx > rx) {
            return 0;
        }
    }
    return 1;
}

void modem_get_rates(unsigned int *mask, unsigned char *min_tx, unsigned char *max_tx, unsigned char *min_rx,
                      unsigned char *max_rx, char update)
{
    Uint32 available;
    if (((*(Uint8 *)(modem_s_registers + (24))) & 0x08) && ((*(Uint8 *)(modem_s_registers + (24))) & 0x10)) {
        *mask = ((*(Uint8 *)(modem_s_registers + (61))) << 8 | (*(Uint8 *)(modem_s_registers + (60))));
        *min_tx = (*(Uint8 *)(modem_s_registers + (62)));
        *min_rx = (*(Uint8 *)(modem_s_registers + (64)));
        if ((*(Uint8 *)(modem_s_registers + (37))) == 0xff) {
            *max_tx = modem_rate_code_clamp(modem_at_speed);
            *max_rx = *max_tx;
            if (*max_tx > (*(Uint8 *)(modem_s_registers + (63))) && (*(Uint8 *)(modem_s_registers + (63))) > 0) {
                *max_tx = (*(Uint8 *)(modem_s_registers + (63)));
            }
            if (*max_rx > (*(Uint8 *)(modem_s_registers + (65))) && (*(Uint8 *)(modem_s_registers + (65))) > 0) {
                *max_rx = (*(Uint8 *)(modem_s_registers + (65)));
            }
        } else {
            *max_tx = (*(Uint8 *)(modem_s_registers + (63)));
            *max_rx = (*(Uint8 *)(modem_s_registers + (65)));
        }
        if (update || *mask <= (0x01 | 0x02 | 0x04)) {
            modem_filter_modulation_mask(mask, *min_tx, *max_tx, *min_rx,
                                         *max_rx);
            modem_select_modulation(mask, max_tx, max_rx, update);
            *min_tx = *max_tx;
            *min_rx = *max_rx;
        } else {
            if ((*(Uint8 *)(modem_s_registers + (66))) & 0x80) {
                *mask = modem_v25ter_find_max_bit(*mask);
            }
            modem_filter_modulation_mask(mask, *min_tx, *max_tx, *min_rx,
                                         *max_rx);
            if (*min_tx > *max_tx) {
                *min_tx = *max_tx;
            }
            if (*min_rx > *max_rx) {
                *min_rx = *max_rx;
            }
        }
    } else {
        available = modem_capability_mask & 0x3ff;
        if (((*(Uint8 *)(modem_s_registers + (24))) & 0x10) && !((*(Uint8 *)(modem_s_registers + (27))) & 0x04) && !update) {
            *mask = available;
            if ((*(Uint8 *)(modem_s_registers + (37))) == 0xff) {
                *max_tx = modem_rate_code_clamp(modem_at_speed);
            } else {
                *max_tx = 0;
            }
            *min_tx = 0;
            *min_rx = 0;
            *max_rx = *max_tx;
            modem_filter_modulation_mask(mask, *min_tx, *max_tx, *min_rx,
                                         *max_rx);
        } else {
            if ((*(Uint8 *)(modem_s_registers + (37))) == 0 || (*(Uint8 *)(modem_s_registers + (37))) == 0xff) {
                *mask = available;
                *max_tx = modem_rate_code_clamp(modem_at_speed);
            } else {
                *mask = modem_decode_event_mask((*(Uint8 *)(modem_s_registers + (37))));
                *max_tx = modem_report_rate_from_code((*(Uint8 *)(modem_s_registers + (37))));
            }
            *max_rx = *max_tx;
            modem_select_modulation(mask, max_tx, max_rx, update);
            if (((*(Uint8 *)(modem_s_registers + (24))) & 0x08) && !update) {
                if (*mask) {
                    *mask += (*mask - 1) & modem_capability_mask;
                }
                *min_tx = 0;
                *min_rx = 0;
            } else {
                *min_tx = *max_tx;
                *min_rx = *max_rx;
            }
            modem_filter_modulation_mask(mask, *min_tx, *max_tx, *min_rx,
                                         *max_rx);
        }
    }
}

void modem_select_modulation(unsigned int *mask, unsigned char *max_tx, unsigned char *max_rx,
                              char update)
{
    Uint32 options = *mask & ~0x3ff;
    if (*max_tx == 0) {
        *max_tx = 0xff;
    }
    if (*max_rx == 0) {
        *max_rx = 0xff;
    }
    if ((*mask & 0x200) && *max_rx >= 24 && !update) {
        do { if (*(max_tx) > (32)) { *(max_tx) = (32); } } while (0);
        do { if (*(max_rx) > (56)) { *(max_rx) = (56); } } while (0);
        *mask = 0x200;
    } else if ((*mask & 0x100) && *max_rx >= 30 && !update) {
        do { if (*(max_tx) > (32)) { *(max_tx) = (32); } } while (0);
        do { if (*(max_rx) > (56)) { *(max_rx) = (56); } } while (0);
        *mask = 0x100;
    } else if ((*mask & 0x80) && *max_tx >= 5) {
        do { if (*(max_tx) > (32)) { *(max_tx) = (32); } } while (0);
        do { if (*(max_rx) > (32)) { *(max_rx) = (32); } } while (0);
        *mask = 0x80;
    } else if ((*mask & 0x40) && *max_tx >= 6) {
        do { if (*(max_tx) > (12)) { *(max_tx) = (12); } } while (0);
        *mask = 0x40;
    } else if ((*mask & 0x20) && *max_tx >= 6) {
        do { if (*(max_tx) > (8)) { *(max_tx) = (8); } } while (0);
        *mask = 0x20;
    } else if ((*mask & 0x10) && *max_tx >= 4) {
        do { if (*(max_tx) > (5)) { *(max_tx) = (5); } } while (0);
        *mask = 0x10;
    } else if ((*mask & 0x08) && *max_tx >= 4) {
        do { if (*(max_tx) > (4)) { *(max_tx) = (4); } } while (0);
        *mask = 0x08;
    } else if ((*mask & 0x04) && !update) {
        *mask = 0x04;
        if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
            *max_tx = 1;
            *max_rx = 4;
        } else {
            *max_tx = 4;
            *max_rx = 1;
        }
    } else if (*mask & 0x02) {
        *max_tx = 2;
        *mask = 0x02;
    } else {
        if (*max_tx > 2) {
            *max_tx = 4;
        } else {
            *max_tx = 2;
        }
        *mask = 0x01;
    }
    *mask |= options;
}

unsigned char modem_rate_code_clamp(unsigned char speed)
{
    switch (speed) {
    case 0:
        speed = 1;
        break;
    case 1:
        speed = 2;
        break;
    case 2:
        speed = 4;
        break;
    case 3:
        speed = 5;
        break;
    case 4:
        speed = 6;
        break;
    case 5:
        speed = 7;
        break;
    case 6:
        speed = 8;
        break;
    case 7:
        speed = 11;
        break;
    case 8:
        speed = 12;
        break;
    case 9:
        speed = 13;
        break;
    case 10:
        speed = 14;
        break;
    case 11:
        speed = 21;
        break;
    case 12:
        speed = 22;
        break;
    case 13:
        speed = 23;
        break;
    case 14:
        speed = 24;
        break;
    case 15:
        speed = 25;
        break;
    case 16:
        speed = 26;
        break;
    case 17:
        speed = 28;
        break;
    case 18:
        speed = 29;
        break;
    case 19:
        speed = 30;
        break;
    case 20:
        speed = 31;
        break;
    case 21:
        speed = 32;
        break;
    case 22:
        speed = 33;
        break;
    case 23:
        speed = 34;
        break;
    case 24:
        speed = 35;
        break;
    case 25:
        speed = 36;
        break;
    case 26:
        speed = 37;
        break;
    case 27:
        speed = 37;
        break;
    case 28:
        speed = 39;
        break;
    case 29:
        speed = 40;
        break;
    case 30:
        speed = 41;
        break;
    case 31:
        speed = 42;
        break;
    case 32:
        speed = 43;
        break;
    case 33:
        speed = 44;
        break;
    case 34:
        speed = 45;
        break;
    case 35:
        speed = 46;
        break;
    case 36:
        speed = 47;
        break;
    case 37:
        speed = 48;
        break;
    case 38:
        speed = 49;
        break;
    case 39:
        speed = 50;
        break;
    case 40:
        speed = 51;
        break;
    case 41:
        speed = 52;
        break;
    case 42:
        speed = 53;
        break;
    case 43:
        speed = 54;
        break;
    case 44:
        speed = 55;
        break;
    case 45:
    case 46:
    case 47:
    case 48:
    case 49:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
        speed = 56;
        break;
    }
    if (speed > modem_dp_max_rate) {
        return modem_dp_max_rate;
    }
    return speed;
}

unsigned int modem_decode_event_mask(unsigned char setting)
{
    if (setting >= 47) {
        return 0x200;
    } else if (setting >= 34) {
        return 0x100;
    } else if (setting >= 20) {
        return 0x80;
    } else if (setting >= 13) {
        return 0x40;
    }
    switch (setting) {
    case 9:
        return 0x800000UL | 0x20;
    case 7:
    case 10:
        return 0x20;
    case 12:
        (*(volatile Uint8 *)(modem_bmr_registers + (8))) |= 0x40;
        return 0x04;
        break;
    case 5:
        if ((*(Uint8 *)(modem_s_registers + (27))) & 0x40) {
            return 0x01;
        }
    case 6:
        return 0x10;
    default:
        if ((*(Uint8 *)(modem_s_registers + (27))) & 0x40) {
            return 0x01;
        }
    case 11:
        return 0x02;
    }
}

unsigned char modem_report_rate_from_code(unsigned char setting)
{
    Uint8 rate;
    switch (setting) {
    case 1:
    case 2:
    case 3:
    case 11:
        rate = 2;
        break;
    case 12:
        if (((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) {
            rate = 1;
        } else {
            rate = 4;
        }
        break;
    case 5:
        rate = 4;
        break;
    case 6:
    case 20:
        rate = 5;
        break;
    case 7:
    case 15:
    case 21:
        rate = 6;
        break;
    case 16:
    case 22:
        rate = 7;
        break;
    case 9:
    case 10:
    case 17:
    case 23:
        rate = 8;
        break;
    case 18:
    case 24:
        rate = 11;
        break;
    case 19:
    case 25:
        rate = 12;
        break;
    case 26:
        rate = 13;
        break;
    case 27:
        rate = 14;
        break;
    case 28:
        rate = 21;
        break;
    case 29:
        rate = 22;
        break;
    case 30:
        rate = 23;
        break;
    case 31:
        rate = 25;
        break;
    case 32:
        rate = 29;
        break;
    case 33:
        rate = 32;
        break;
    case 34:
    case 50:
        rate = 30;
        break;
    case 35:
        rate = 33;
        break;
    case 36:
    case 53:
        rate = 35;
        break;
    case 37:
        rate = 37;
        break;
    case 38:
    case 56:
        rate = 40;
        break;
    case 39:
        rate = 42;
        break;
    case 40:
    case 59:
        rate = 44;
        break;
    case 41:
        rate = 46;
        break;
    case 42:
    case 62:
        rate = 48;
        break;
    case 43:
        rate = 50;
        break;
    case 44:
    case 65:
        rate = 52;
        break;
    case 45:
        rate = 54;
        break;
    case 46:
    case 68:
        rate = 56;
        break;
    case 47:
        rate = 24;
        break;
    case 48:
        rate = 26;
        break;
    case 49:
        rate = 28;
        break;
    case 51:
        rate = 31;
        break;
    case 52:
        rate = 34;
        break;
    case 54:
        rate = 36;
        break;
    case 55:
        rate = 39;
        break;
    case 57:
        rate = 41;
        break;
    case 58:
        rate = 43;
        break;
    case 60:
        rate = 45;
        break;
    case 61:
        rate = 47;
        break;
    case 63:
        rate = 49;
        break;
    case 64:
        rate = 51;
        break;
    case 66:
        rate = 53;
        break;
    case 67:
        rate = 55;
        break;
    default:
        rate = 0xff;
        break;
    }
    return rate;
}

unsigned char modem_decode_line_rate(unsigned char rate)
{
    switch (rate) {
    case 56:
        return 45;
    case 55:
        return 44;
    case 54:
        return 43;
    case 53:
        return 42;
    case 52:
        return 41;
    case 51:
        return 40;
    case 50:
        return 39;
    case 49:
        return 38;
    case 48:
        return 37;
    case 47:
        return 36;
    case 46:
        return 35;
    case 45:
        return 34;
    case 44:
        return 33;
    case 43:
        return 32;
    case 42:
        return 31;
    case 41:
        return 30;
    case 40:
        return 29;
    case 39:
        return 28;
    case 37:
        return 26;
    case 36:
        return 25;
    case 35:
        return 24;
    case 34:
        return 23;
    case 33:
        return 22;
    case 32:
        return 21;
    case 31:
        return 20;
    case 30:
        return 19;
    case 29:
        return 18;
    case 28:
        return 17;
    case 26:
        return 16;
    case 25:
        return 15;
    case 24:
        return 14;
    case 23:
        return 13;
    case 22:
        return 12;
    case 21:
        return 11;
    case 14:
        return 10;
    case 13:
        return 9;
    case 12:
        return 8;
    case 11:
        return 7;
    case 8:
        return 6;
    case 7:
        return 5;
    case 6:
        return 4;
    case 5:
        return 3;
    case 4:
        return 2;
    case 2:
        return 1;
    }
    return 0;
}

void modem_refresh_rate_codes(void)
{
    Uint32 mask;
    Uint8 tx;
    Uint8 rx;
    modem_dp_get_modulation_type(&mask, &tx, &rx);
    modem_current_rx_rate_code = modem_decode_line_rate(tx);
    modem_reported_tx_rate_code = modem_current_tx_rate_code = modem_decode_line_rate(rx);
    if (modem_current_rx_rate_code > modem_peak_rx_rate_code) {
        modem_peak_rx_rate_code = modem_current_rx_rate_code;
    }
    if (modem_current_tx_rate_code > modem_peak_tx_rate_code) {
        modem_peak_tx_rate_code = modem_current_tx_rate_code;
    }
    if (mask & 0x04) {
        modem_reported_tx_rate_code = 0;
    }
}

void modem_reset_rate_monitor(void)
{
    modem_dp_set_handshake_tone_detector(modem_current_country->handshake_tones,
                                   1);
    modem_country_init_call_progress();
    modem_rate_reset_status = 0;
    (*(volatile Uint8 *)(modem_bmr_registers + (2))) &= 0x7f;
    modem_rate_reset_snapshot = modem_rate_reset_source;
}

unsigned char modem_detect_busy_ringback(void)
{
    Uint8 state = modem_dp_filter_test();
    Uint32 elapsed;
    if (state != modem_previous_filter_state) {
        elapsed = modem_rate_reset_source - modem_rate_reset_snapshot;
        modem_rate_reset_snapshot = modem_rate_reset_source;
        modem_previous_filter_state = state;
        if ((modem_sreg_22 & 0x20) && modem_country_busy_test(state, elapsed)) {
            return 2;
        }
        if ((modem_sreg_22 & 0x08) &&
            modem_country_ringback_test(state, elapsed)) {
            return 1;
        }
        if (modem_country_congested_test(state, elapsed)) {
            return 3;
        }
        if (modem_current_country->unobtainable.off1.maximum != 0 &&
            modem_country_unobtainable_test(state, elapsed)) {
            return 4;
        }
    } else if (state && (modem_current_country->options & 0x4000) &&
               !modem_current_country->unobtainable.off1.maximum) {
        if (modem_rate_reset_source - modem_rate_reset_snapshot >= modem_current_country->unobtainable.on1.maximum) {
            return 4;
        }
    }
    return 0;
}

void modem_init_answer_tone_detector(void)
{
    modem_setup_timer(&modem_base_deadline, 30);
    modem_setup_timer(&modem_delay_deadline, 25);
    modem_setup_timer(&modem_report_deadline, 30);
}

char modem_refresh_mode_deadlines(void)
{
    Uint16 tone = modem_dp_answer_tone_filter_test();
    if (tone == 1) {
        if (modem_timer_expired(modem_delay_deadline)) {
            return 1;
        }
        else {
        }
        modem_setup_timer(&modem_base_deadline, 30);
        modem_setup_timer(&modem_report_deadline, 30);
    } else if (tone == 2) {
        if (modem_timer_expired(modem_report_deadline)) {
            return 1;
        }
        modem_setup_timer(&modem_base_deadline, 30);
        modem_setup_timer(&modem_delay_deadline, modem_current_country->answer_tone_time);
    } else if (!modem_reported_tx_rate_code && tone == 3) {
        if (modem_timer_expired(modem_base_deadline)) {
            return 1;
        }
        modem_setup_timer(&modem_delay_deadline, modem_current_country->answer_tone_time);
        modem_setup_timer(&modem_report_deadline, 30);
    } else {
        modem_setup_timer(&modem_delay_deadline, modem_current_country->answer_tone_time);
        modem_setup_timer(&modem_base_deadline, 30);
        modem_setup_timer(&modem_report_deadline, 30);
    }
    return 0;
}

void modem_start_calling_tone(void)
{
    if ((modem_current_country->options & 0x0020) &&
        !((*(volatile Uint8 *)(modem_bmr_registers + (8))) & 0x40)) {
        modem_dp_set_tx_level((*(Uint8 *)(modem_s_registers + (35))));
        modem_dp_start_tone_generator(1300);
        modem_setup_timer(&modem_ct_timer, 60);
        modem_calling_tone_on = 1;
    }
    if (((*(Uint8 *)(modem_s_registers + (55))) & 0x20) && (modem_capability_mask & 0x80) && !modem_calling_tone_on) {
        modem_dp_set_v8_ci(2);
    } else {
        modem_dp_set_v8_ci(0);
    }
}

void modem_advance_calling_tone(void)
{
    if ((modem_current_country->options & 0x0020) &&
        !((*(volatile Uint8 *)(modem_bmr_registers + (8))) & 0x40) && modem_timer_expired(modem_ct_timer)) {
        if (!modem_calling_tone_on) {
            modem_calling_tone_on = 1;
            modem_dp_start_tone_generator(1300);
            modem_setup_timer(&modem_ct_timer, 60);
        } else {
            modem_calling_tone_on = 0;
            modem_dp_stop_tone_generator();
            modem_setup_timer(&modem_ct_timer, 175);
        }
    }
}

void modem_set_sync_mode(void)
{
    if ((*(Uint8 *)(modem_s_registers + (27))) & 0x20) {
        modem_dp_set_sync_mode(2);
    } else if ((*(Uint8 *)(modem_s_registers + (27))) & 0x10) {
        modem_dp_set_sync_mode(1);
    } else {
        modem_dp_set_sync_mode(0);
    }
}

void modem_prepare_link(void)
{
    (*(volatile Uint8 *)(modem_bmr_registers + (10))) &= 0xfb;
    (*(volatile Uint8 *)(modem_bmr_registers + (10))) &= ~0x10;
    if ((*(Uint8 *)(modem_s_registers + (27))) & 0x03) {
        (*(volatile Uint8 *)(modem_bmr_registers + (10))) |= 4;
        (*(volatile Uint8 *)(modem_bmr_registers + (10))) |= 0x10;
        (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x10;
        if ((*(Uint8 *)(modem_s_registers + (21))) & 4) {
            modem_dte_set_cts(0);
        } else {
            modem_dte_set_cts(1);
        }
    } else if ((((!((*(Uint8 *)(modem_s_registers + (27))) & 0x03) && ((*(Uint8 *)(modem_s_registers + (14))) & 0x80)) && ((*(Uint8 *)(modem_s_registers + (36))) & 0x0f) == 1) || (!((*(Uint8 *)(modem_s_registers + (14))) & 0x80) && ((*(Uint8 *)(modem_s_registers + (36))) & 0xf0) == 0x10))) {
        (*(volatile Uint8 *)(modem_bmr_registers + (10))) |= 0x10;
    } else {
        modem_dte_set_cts(0);
    }
    modem_send_carrier_message();
    modem_cmd_response_buffer[0] = 0xff;
    modem_update_ois();
    modem_cmd_make_link();
    modem_maintain_phase = MAINTAIN_WAIT_CONNECT;
    modem_target_set_tci_timer(100);
    modem_timer_at_4k8 = 0;
}
