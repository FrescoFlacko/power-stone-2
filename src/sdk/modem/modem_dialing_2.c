/* @unit 0c2fc748-0c2fd598 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern void modem_blacklist_handle_event(Uint8 event);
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
extern void modem_country_init_dialtone_detection(void);
extern char modem_country_dialtone_test(Uint8 tone, Uint32 length);
extern Uint8 modem_country_convert_pulse_format(Uint8 digit);
extern Uint8 modem_bmr_registers[33];
extern Uint32 modem_rate_reset_source;
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
extern void modem_reset_rate_monitor(void);
extern Uint8 modem_detect_busy_ringback(void);
extern void modem_send_coded_message(Uint8 code, const char *text);
extern Uint8 modem_s_registers[80];
extern Uint8 modem_sreg_3, S4_MASK, Z_COMMAND, modem_sreg_22, modem_sreg_41, s27_copy, s31_copy;
extern Uint32 modem_off_hook_timer, WAIT_TIM, ON_LI_TIM;
extern Uint32 modem_dial_timer, modem_dial_timer2, modem_last_digit_timer;
extern Uint8 *modem_dial_string_ptr;
extern Uint8 modem_dial_phase, modem_dial_state, lcs_previous_state;
extern Uint8 modem_mute_is_on, modem_no_silence_for_210ms;
extern Uint32 modem_dt_timer, modem_wfdt_timer, modem_dt_valid_timer;
extern void modem_dp_set_handshake_tone_detector(Uint16 profile, Uint8 handshake);
extern Uint8 modem_dp_filter_test(void);
extern void modem_dp_set_dtmf(Uint8 level, Uint8 table);
extern void modem_dp_set_pulse(void);
extern void modem_dp_set_dtmf_duration(Uint16 on_time, Uint16 off_time);
extern void modem_dp_set_make_break_ratio(Uint16 make, Uint16 brk, Uint16 pause);
extern void modem_dp_set_dial_mode(void);
extern char modem_dp_ready_to_dial(void);
extern void modem_dp_dial_number(Uint8 digit);
extern Uint8 modem_dp_energy_on_line(Uint8 level);
extern void modem_dp_off_hook(void);
extern void modem_dp_on_hook(void);
extern void modem_li_set_hook(Uint8 on);
extern void modem_line_set_mute(char on);
extern char modem_target_get_td(void);
extern void modem_target_set_earth_relay(Uint8 on);
extern void modem_init_on_line(void);
extern void modem_adj_spk_level(void);
extern Uint8 modem_dial_filtered_tone;
extern Uint8 modem_dial_previous_tone;
extern Uint32 modem_dial_interval_length;
extern Uint32 modem_dial_last_transition;
extern Uint8 modem_dial_previous_filter;
extern char modem_dial_holding_silence;
extern Uint32 modem_dial_hold_deadline;
extern Uint32 modem_dial_transition_correction;
unsigned char modem_dialing_3(void);
unsigned char modem_execute_dial_string(void);
void modem_dialing_send_digit(unsigned char number);
char modem_dial_line_est_abort(void);
void modem_dialing_error(unsigned char result);
void modem_setup_in_pulse(void);
void modem_setup_in_dtmf(void);
void modem_stop_mute(void);
void modem_init_dial_tone_detector(unsigned char seconds, unsigned int duration);
unsigned char modem_detect_dialtone(void);

unsigned char modem_dialing_3(void)
{
    Uint8 result = 0;
    Uint16 status;
    if (modem_dial_line_est_abort()) {
        modem_sreg_41 = 0;
        modem_blacklist_handle_event(0);
        return 3;
    }
    switch (modem_dial_phase) {
    case 0:
        if (!(modem_current_country->options & 0x0001)) {
            (*(Uint8 *)(modem_s_registers + (14))) |= 0x20;
        }
        if (!(modem_current_country->options & 0x0002)) {
            (*(Uint8 *)(modem_s_registers + (14))) &= ~0x20;
            modem_sreg_22 &= ~0x04;
        }
        if (!(modem_current_country->options & 0x0004)) {
            modem_sreg_22 |= 0x10;
        }
        if (!(modem_current_country->options & 0x0008)) {
            modem_sreg_22 &= ~0x04;
        }
        if (!modem_timer_expired(modem_off_hook_timer)) {
            break;
        }
        modem_init_on_line();
        modem_mute_is_on = 0;
        status = (*(Uint8 *)(modem_s_registers + (22))) & 0x0c;
        if (status == 0x04 ||
            status == 0x08) {
            modem_adj_spk_level();
        }
        modem_setup_timer(&modem_last_digit_timer, 0);
        (*(volatile Uint8 *)(modem_bmr_registers + (7))) &= ~0x08;
        (*(volatile Uint8 *)(modem_bmr_registers + (7))) &= ~0x20;
        (*(volatile Uint8 *)(modem_bmr_registers + (8))) &= ~0x40;
        (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= ~0x80;
        if ((*(volatile Uint8 *)(modem_bmr_registers + (1))) & 1) {
            (*(volatile Uint8 *)(modem_bmr_registers + (1))) &= ~1;
        } else {
            modem_sreg_41 = (*(Uint8 *)(modem_s_registers + (41)));
        }
        modem_init_dial_tone_detector((*(Uint8 *)(modem_s_registers + (6))), modem_current_country->initial_dialtone);
        modem_dial_phase = 1;
        modem_dial_state = 7;
        break;
    case 1:
        status = modem_detect_dialtone();
        if (status == 1) {
            if (((*(Uint8 *)(modem_s_registers + (14))) & 0x20) && !(modem_sreg_22 & 0x04)) {
                modem_setup_in_pulse();
            } else {
                modem_setup_in_dtmf();
            }
            modem_dp_set_dial_mode();
            modem_dial_phase = 2;
            modem_dial_state = 7;
        } else if (status == 2) {
            result = 5;
        }
        if (!(((*(Uint8 *)(modem_s_registers + (22))) & 0x40) && ((*(Uint8 *)(modem_s_registers + (22))) & 0x20) && !((*(Uint8 *)(modem_s_registers + (22))) & 0x10))) {
            if (modem_detect_busy_ringback() == 2) {
                modem_sreg_41 = 0;
                result = 6;
            }
        }
        break;
    case 2:
        if (!modem_dp_ready_to_dial()) {
            if ((*(volatile Uint8 *)(modem_bmr_registers + (18))) & 0x04) {
                modem_setup_timer(&modem_last_digit_timer, 75);
            } else if (modem_current_country->tone_on > 0) {
                modem_setup_timer(&modem_last_digit_timer, modem_current_country->tone_off / 8U);
            } else {
                modem_setup_timer(&modem_last_digit_timer, (*(Uint8 *)(modem_s_registers + (11))) / 8U);
            }
            return 0;
        }
        switch (modem_dial_state) {
        case 0:
            if (!((*(volatile Uint8 *)(modem_bmr_registers + (7))) & 0x20)) {
                (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x20;
                modem_init_dial_tone_detector(1, modem_current_country->initial_dialtone);
            } else {
                status = modem_detect_dialtone();
                if (status == 1) {
                    modem_setup_in_pulse();
                    modem_dial_string_ptr--;
                    modem_dial_state = 7;
                } else if (status == 2) {
                    modem_dial_state = 7;
                }
            }
            break;
        case 1:
            if (modem_timer_expired(modem_dial_timer)) {
                modem_dial_state = 7;
            }
            break;
        case 8:
            if (modem_timer_expired(modem_dial_timer)) {
                modem_target_set_earth_relay(0);
                modem_dial_state = 7;
            }
            break;
        case 2:
            if (modem_mute_is_on) {
                if (modem_timer_expired(modem_dial_timer)) {
                    modem_stop_mute();
                    do { modem_setup_timer(&modem_dial_timer, 22); modem_no_silence_for_210ms = 0; modem_setup_timer(&modem_dial_timer2, (*(Uint8 *)(modem_s_registers + (7))) * 100); modem_reset_rate_monitor(); } while (0);
                }
            } else {
                if (modem_no_silence_for_210ms == 1) {
                    if ((char)modem_dp_energy_on_line(25)) {
                        modem_setup_timer(&modem_dial_timer, 500);
                    } else if (modem_timer_expired(modem_dial_timer)) {
                        modem_dial_state = 7;
                        break;
                    }
                    if (modem_detect_busy_ringback() == 2) {
                        modem_sreg_41 = 0;
                        result = 6;
                        break;
                    }
                } else {
                    if (!(char)modem_dp_energy_on_line(25)) {
                        modem_setup_timer(&modem_dial_timer, 22);
                    } else if (modem_timer_expired(modem_dial_timer)) {
                        modem_no_silence_for_210ms = 1;
                        modem_setup_timer(&modem_dial_timer, 500);
                    }
                }
                if (modem_timer_expired(modem_dial_timer2)) {
                    if (modem_sreg_22 & 0x40) {
                        result = 7;
                    } else {
                        result = 4;
                    }
                }
            }
            break;
        case 3:
            if (modem_timer_expired(modem_last_digit_timer)) {
                if (!modem_timer_expired(modem_dial_timer)) {
                    break;
                }
                if ((*(volatile Uint8 *)(modem_bmr_registers + (9))) & 0x80) {
                    if ((*(volatile Uint8 *)(modem_bmr_registers + (2))) & 0x40) {
                        modem_dial_state = 7;
                        break;
                    }
                    (*(volatile Uint8 *)(modem_bmr_registers + (9))) &= ~0x80;
                    modem_li_set_hook(1);
                    modem_dp_on_hook();
                    (*(volatile Uint8 *)(modem_bmr_registers + (2))) |= 0x40;
                } else {
                    (*(volatile Uint8 *)(modem_bmr_registers + (9))) |= 0x80;
                    modem_li_set_hook(0);
                    modem_dp_off_hook();
                }
            }
            modem_setup_timer(&modem_dial_timer, modem_current_country->hook_flash_time);
            break;
        case 4:
            if (modem_mute_is_on) {
                if (modem_timer_expired(modem_dial_timer)) {
                    modem_stop_mute();
                    if (modem_current_country->reset_flags & 0x0008) {
                        modem_init_dial_tone_detector((*(Uint8 *)(modem_s_registers + (6))),
                                                modem_current_country->subsequent_dialtone);
                    } else {
                        modem_init_dial_tone_detector((*(Uint8 *)(modem_s_registers + (7))),
                                                modem_current_country->subsequent_dialtone);
                    }
                }
            } else {
                status = modem_detect_dialtone();
                if (status == 1) {
                    modem_dial_state = 7;
                } else if (status == 2) {
                    if (modem_sreg_22 & 0x40) {
                        result = 5;
                    } else {
                        result = 4;
                    }
                }
                if (modem_detect_busy_ringback() == 2) {
                    modem_sreg_41 = 0;
                    result = 6;
                }
            }
            break;
        case 9:
            if (modem_timer_expired(modem_dial_timer)) {
                modem_dial_state = 7;
            }
            break;
        case 10:
            if (modem_timer_expired(modem_dial_timer)) {
                modem_dial_state = 7;
            }
            modem_stop_mute();
            break;
        case 6:
            if (!modem_timer_expired(modem_last_digit_timer)) {
                modem_dial_state = 7;
            }
            break;
        case 7:
            switch (modem_execute_dial_string()) {
            case 1:
                modem_dial_phase = 3;
                break;
            case 2:
                result = 2;
                break;
            }
            break;
        }
        break;
    case 3:
        result = 1;
        break;
    }
    return result;
}

unsigned char modem_execute_dial_string(void)
{
    Uint8 result = 0;
    Uint8 digit;
    switch (*modem_dial_string_ptr) {
    case ' ':
    case '-':
    case '.':
        break;
    case 'T':
        if (((*(volatile Uint8 *)(modem_bmr_registers + (7))) & 0x20) && ((*(Uint8 *)(modem_s_registers + (14))) & 0x20) &&
            !modem_timer_expired(modem_last_digit_timer)) {
            modem_dial_state = 6;
        }
        if (!(modem_current_country->options & 0x0001)) {
            break;
        }
        modem_setup_in_dtmf();
        (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x20;
        (*(Uint8 *)(modem_s_registers + (14))) &= ~0x20;
        break;
    case 'P':
        if (!(modem_current_country->options & 0x0002)) {
            break;
        }
        modem_setup_in_pulse();
        (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x20;
        (*(Uint8 *)(modem_s_registers + (14))) |= 0x20;
        break;
    case 'R':
        (*(Uint8 *)(modem_s_registers + (14))) &= ~0x80;
        break;
    case ',':
        modem_setup_timer(&modem_dial_timer, (*(Uint8 *)(modem_s_registers + (8))) * 100);
        modem_dial_state = 1;
        break;
    case '>':
        if (modem_current_country->reset_flags & 0x0002) {
            modem_setup_timer(&modem_dial_timer, (*(Uint8 *)(modem_s_registers + (59))));
            modem_target_set_earth_relay(1);
            modem_dial_state = 8;
        } else {
            modem_dial_state = 7;
        }
        break;
    case '=':
        modem_setup_timer(&modem_dial_timer, (*(Uint8 *)(modem_s_registers + (8))) * (2 * 100));
        modem_dial_state = 1;
        break;
    case ';':
        (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x80;
        (*(volatile Uint8 *)(modem_bmr_registers + (16))) |= 0x01;
        modem_sreg_41 = 0;
        result = 2;
        break;
    case '@':
        if (modem_mute_is_on) {
            modem_setup_timer(&modem_dial_timer, modem_current_country->unmute_delay);
        } else {
            do { modem_setup_timer(&modem_dial_timer, 22); modem_no_silence_for_210ms = 0; modem_setup_timer(&modem_dial_timer2, (*(Uint8 *)(modem_s_registers + (7))) * 100); modem_reset_rate_monitor(); } while (0);
        }
        modem_dial_state = 2;
        break;
    case '!':
        if (modem_current_country->reset_flags & 0x0800) {
            break;
        }
        (*(volatile Uint8 *)(modem_bmr_registers + (2))) &= ~0x40;
        modem_setup_timer(&modem_dial_timer, modem_current_country->hook_flash_time);
        modem_dial_state = 3;
        break;
    case 'W':
        if (modem_mute_is_on) {
            modem_setup_timer(&modem_dial_timer, modem_current_country->unmute_delay);
        } else if (modem_current_country->reset_flags & 0x0008) {
            modem_init_dial_tone_detector((*(Uint8 *)(modem_s_registers + (6))), modem_current_country->subsequent_dialtone);
        } else {
            modem_init_dial_tone_detector((*(Uint8 *)(modem_s_registers + (7))), modem_current_country->subsequent_dialtone);
        }
        modem_dial_state = 4;
        break;
    case '^':
        if (!(modem_current_country->options & 0x0040)) {
            (*(volatile Uint8 *)(modem_bmr_registers + (8))) |= 0x40;
        }
        break;
    case '$':
        modem_setup_timer(&modem_dial_timer, 50);
        if (((*(volatile Uint8 *)(modem_bmr_registers + (7))) & 0x20) && ((*(Uint8 *)(modem_s_registers + (14))) & 0x20) &&
            !modem_timer_expired(modem_last_digit_timer)) {
            modem_dial_state = 6;
        }
        modem_setup_in_dtmf();
        (*(volatile Uint8 *)(modem_bmr_registers + (7))) |= 0x20;
        (*(Uint8 *)(modem_s_registers + (14))) &= ~0x20;
        modem_dial_state = 1;
        break;
    default:
        if (*modem_dial_string_ptr == modem_sreg_3) {
            if (modem_mute_is_on) {
                modem_setup_timer(&modem_dial_timer, modem_current_country->unmute_delay);
            } else {
                modem_setup_timer(&modem_dial_timer, 75);
            }
            result = 1;
        } else {
            digit = *modem_dial_string_ptr;
            if (digit >= '0' && digit <= '9') {
                digit -= '0';
            } else if (!((*(volatile Uint8 *)(modem_bmr_registers + (18))) & 0x04)) {
                if (digit >= 'A' && digit <= 'D') {
                    digit -= 'A' - 10;
                } else if (digit == '*') {
                    digit = 14;
                } else if (digit == '#') {
                    digit = 15;
                } else {
                    digit = 255;
                }
            } else {
                digit = 255;
            }
            if (digit != 255) {
                modem_dialing_send_digit(digit);
            }
        }
        break;
    }
    modem_dial_string_ptr++;
    return result;
}

void modem_dialing_send_digit(unsigned char number)
{
    volatile Uint8 *status;
    Uint8 digit;
    const int pulse = 0x04;
    if ((digit = number), (modem_current_country->options & 0x0100)) {
        if ((*(volatile Uint8 *)(modem_bmr_registers + (18))) & pulse) {
            if (!modem_mute_is_on) {
                modem_line_set_mute(1);
                modem_mute_is_on = 1;
                modem_setup_timer(&modem_dial_timer, modem_current_country->mute_delay);
                modem_dial_state = 9;
            }
        } else if (modem_mute_is_on) {
            modem_setup_timer(&modem_dial_timer, modem_current_country->unmute_delay);
            modem_dial_state = 10;
        }
    }
    else {
        if (0) {
            if (modem_current_country && modem_current_country) {
            }
        }
    }
    if ((*(volatile Uint8 *)(modem_bmr_registers + (18))) & pulse) {
        digit = modem_country_convert_pulse_format(digit);
    }
    modem_dp_dial_number(digit);
    status = &modem_bmr_registers[7];
    if (!(*status & 0x20)) {
        if (modem_sreg_22 & pulse) {
            modem_dial_state = 0;
        } else {
            *status |= 0x20;
        }
    }
}

char modem_dial_line_est_abort(void)
{
    if (!modem_target_get_td()) {
        return 1;
    }
    if (((*(volatile Uint8 *)(modem_bmr_registers + (7))) & 0x08) && !((*(volatile Uint8 *)(modem_bmr_registers + (11))) & 0x10) &&
        !((*(volatile Uint8 *)(modem_bmr_registers + (4))) & 0x10) && !((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0x02)) {
        if ((*(Uint8 *)(modem_s_registers + (14))) & 0x80) {
            return 1;
        } else if (!(((const Uint8 *)&modem_s_registers)[31] & 8)) {
            return 1;
        }
    }
    return 0;
}

void modem_dialing_error(unsigned char result)
{
    switch (result) {
    case 3:
        result = 0;
        break;
    case 4:
        result = 3;
        break;
    case 5:
        result = 6;
        break;
    case 6:
        result = 7;
        break;
    case 7:
        result = 8;
        break;
    case 8:
        result = 99;
        break;
    }
    modem_send_coded_message(result, ((void *)0));
}

void modem_setup_in_pulse(void)
{
    Uint16 pause;
    Uint16 on;
    Uint16 off = 100;
    if ((*(Uint8 *)(modem_s_registers + (22))) & 0x80) {
        on = modem_current_country->fast_pulse_break;
        off -= modem_current_country->fast_pulse_break;
        on /= 2;
        off /= 2;
        pause = modem_current_country->fast_pulse_pause;
        pause =
            pause / 2 < 600 ? 600 : pause / 2;
    } else {
        on = modem_current_country->pulse_break;
        off -= modem_current_country->pulse_break;
        pause = modem_current_country->pulse_pause;
    }
    if (modem_current_country->reset_flags & 0x1000) {
        on = on + (((on * 6 / 10) + 5) / 10);
        off = off + (((off * 6 / 10) + 5) / 10);
    }
    modem_dp_set_make_break_ratio(on, off, pause);
    modem_dp_set_pulse();
    (*(volatile Uint8 *)(modem_bmr_registers + (18))) |= 0x04;
}

void modem_setup_in_dtmf(void)
{
    (*(volatile Uint8 *)(modem_bmr_registers + (18))) &= ~0x04;
    modem_dp_set_dtmf(modem_current_country->tone_level, modem_current_country->tone_table);
    if (modem_current_country->tone_on > 0) {
        modem_dp_set_dtmf_duration(modem_current_country->tone_on, modem_current_country->tone_off);
    } else {
        modem_dp_set_dtmf_duration((*(Uint8 *)(modem_s_registers + (11))), (*(Uint8 *)(modem_s_registers + (11))));
    }
}

void modem_stop_mute(void)
{
    modem_line_set_mute(0);
    modem_mute_is_on = 0;
}

void modem_init_dial_tone_detector(unsigned char seconds, unsigned int duration)
{
    modem_dp_set_handshake_tone_detector(modem_current_country->handshake_tones, 0);
    if (modem_current_country->dialtone.on1.maximum > 0) {
        modem_country_init_dialtone_detection();
    }
    modem_dt_valid_timer = duration;
    modem_setup_timer(&modem_dt_timer, modem_dt_valid_timer);
    if (!(modem_sreg_22 & 0x10) &&
        (modem_current_country->reset_flags & 0x0004)) {
        modem_setup_timer(&modem_wfdt_timer, modem_current_country->blind_dial_delay);
    } else {
        modem_setup_timer(&modem_wfdt_timer, seconds * 100);
    }
}

unsigned char modem_detect_dialtone(void)
{
    if ((*(volatile Uint8 *)(modem_bmr_registers + (16))) & 2) {
        (*(volatile Uint8 *)(modem_bmr_registers + (16))) &= ~2;
        return 1;
    }
    if (modem_dial_state != 4) {
        if (((*(Uint8 *)(modem_s_registers + (27))) & 0x04) || ((*(Uint8 *)(modem_s_registers + (27))) & 0x03) == 3) {
            return 1;
        }
        if (!(modem_sreg_22 & 0x10) ||
            (modem_dt_valid_timer == 0 && !(modem_current_country->dialtone.on1.maximum > 0))) {
            if (modem_timer_expired(modem_wfdt_timer)) {
                return 1;
            } else {
                return 0;
            }
        }
    }
    modem_dial_filtered_tone = modem_dp_filter_test();
    if (modem_dial_filtered_tone == 0 && modem_dial_previous_filter == 1) {
        modem_setup_timer(&modem_dial_hold_deadline, 7);
        modem_dial_filtered_tone = 1;
        modem_dial_previous_filter = 0;
        modem_dial_holding_silence = 1;
        modem_dial_transition_correction = 0;
    } else if (modem_dial_filtered_tone == 0 && modem_dial_previous_filter == 0 && modem_dial_holding_silence) {
        if (modem_timer_expired(modem_dial_hold_deadline)) {
            modem_dial_filtered_tone = 0;
            modem_dial_previous_filter = 0;
            modem_dial_holding_silence = 0;
            modem_dial_transition_correction = 7;
        } else {
            modem_dial_filtered_tone = 1;
            modem_dial_transition_correction = 0;
        }
    } else {
        modem_dial_previous_filter = modem_dial_filtered_tone;
        modem_dial_holding_silence = 0;
        modem_dial_transition_correction = 0;
    }
    if (modem_current_country->dialtone.on1.maximum > 0) {
        if (modem_dial_filtered_tone != modem_dial_previous_tone) {
            modem_dial_interval_length =
                modem_rate_reset_source - modem_dial_last_transition - modem_dial_transition_correction;
            modem_dial_last_transition = modem_rate_reset_source - modem_dial_transition_correction;
            modem_dial_previous_tone = modem_dial_filtered_tone;
            if (modem_country_dialtone_test(modem_dial_filtered_tone, modem_dial_interval_length)) {
                return 1;
            }
        }
    }
    if (modem_dt_valid_timer > 0) {
        if (!modem_dial_holding_silence) {
            if (modem_dial_filtered_tone) {
                if (modem_timer_expired(modem_dt_timer)) {
                    return 1;
                }
            } else {
                modem_setup_timer(&modem_dt_timer, modem_dt_valid_timer);
            }
        }
    }
    if (modem_timer_expired(modem_wfdt_timer)) {
        return 2;
    }
    return 0;
}
