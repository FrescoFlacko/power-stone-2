/* @unit 0c2e89f4-0c2e9354 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
struct Slimit {
    Uint8 reg;
    Uint8 initial;
    Uint8 minimum;
    Uint8 maximum;
};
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
extern struct Slimit *modem_country_cur_slimits;
extern Uint8 calling_tone_on, previous_filter_state, modem_rate_reset_status;
extern void modem_target_set_country(Uint8 code);
extern char modem_target_is_valid_country(Uint8 code);
extern void modem_target_get_country_info(Uint8 code, struct country_st **record,
                          struct Slimit **limits);
extern Uint8 modem_country_code;
extern Uint8 modem_dialtone_cp_flags;
extern Uint8 modem_dialtone_cp_state;
extern Uint8 modem_dialtone_cp_count;
extern Uint8 modem_cp_tone_flags;
extern Uint8 modem_busy_cp_state;
extern Uint8 modem_ringback_cp_state;
extern Uint8 modem_ringback_cp_count;
extern Uint8 modem_congested_cp_state;
extern Uint8 modem_congested_cp_count;
extern Uint8 modem_unobtainable_cp_state;
extern Uint8 modem_unobtainable_cp_count;
extern const Uint8 modem_country_pulse_digits_shifted[10];
extern const Uint8 modem_country_pulse_digits_reversed[10];
void modem_country_init_country(unsigned char code);
char modem_country_check_country(unsigned char code);
void modem_country_check_sreg_limits(unsigned char reg, unsigned char *value);
void modem_country_check_all_sreg_limits(unsigned char *registers);
void modem_country_check_sreg_default(unsigned char reg, unsigned char *value);
void modem_country_check_all_sreg_defaults(unsigned char *registers);
void modem_country_init_dialtone_detection(void);
void modem_country_init_call_progress(void);
char modem_country_busy_test(unsigned char tone, unsigned int length);
char modem_country_ringback_test(unsigned char tone, unsigned int length);
char modem_country_congested_test(unsigned char tone, unsigned int length);
char modem_country_unobtainable_test(unsigned char tone, unsigned int length);
char modem_country_dialtone_test(unsigned char tone, unsigned int length);
unsigned char modem_country_convert_pulse_format(unsigned char digit);

void modem_country_init_country(unsigned char code)
{
    modem_country_code = code;
    modem_target_set_country(code);
    modem_target_get_country_info(code, &modem_current_country, &modem_country_cur_slimits);
}

char modem_country_check_country(unsigned char code)
{
    if (!modem_target_is_valid_country(code)) {
        return 0;
    }
    return 1;
}

void modem_country_check_sreg_limits(unsigned char reg, unsigned char *value)
{
    struct Slimit *limit;
    int current;
    int bound;
    for (limit = modem_country_cur_slimits; limit->reg != 0xff; limit++) {
        if (limit->reg == reg) {
            bound = (Sint8)limit->minimum;
            current = (Sint8)*value;
            *value = (Uint8)current > (Uint8)bound ? current : bound;
            bound = (Sint8)limit->maximum;
            current = (Sint8)*value;
            if (0) {
                if (limit) {
                }
            }
            *value = (Uint8)current < (Uint8)bound ? current : bound;
            return;
        }
    }
}

void modem_country_check_all_sreg_limits(unsigned char *registers)
{
    struct Slimit *limit;
    Uint8 *reg;
    Uint8 value;
    Uint8 bound;
    for (limit = modem_country_cur_slimits; limit->reg != 0xff; limit++) {
        reg = registers + limit->reg;
        bound = limit->minimum;
        value = *reg;
        if (value <= bound) {
            value = bound;
        }
        if (0) {
            if (bound) {
            }
        }
        if (0) {
            if (limit->reg == 0xff) {
            }
        }
        if (value >= (bound = limit->maximum)) {
            value = bound;
        }
        *reg = value;
        continue;
    }
}

void modem_country_check_sreg_default(unsigned char reg, unsigned char *value)
{
    struct Slimit *limit;
    for (limit = modem_country_cur_slimits; limit->reg != 0xff; limit++) {
        if (limit->reg == reg) {
            *value = limit->initial;
            return;
        }
    }
}

void modem_country_check_all_sreg_defaults(unsigned char *registers)
{
    struct Slimit *limit;
    registers[35] = modem_current_country->s35_default;
    registers[57] = modem_current_country->s35_default;
    for (limit = modem_country_cur_slimits; limit->reg != 0xff; limit++) {
        registers[limit->reg] = limit->initial;
    }
}

void modem_country_init_dialtone_detection(void)
{
    modem_dialtone_cp_flags = 0;
    modem_dialtone_cp_state = 0;
    modem_dialtone_cp_count = 0;
}

void modem_country_init_call_progress(void)
{
    modem_cp_tone_flags = 0;
    modem_busy_cp_state = 0;
    modem_ringback_cp_state = 0;
    modem_ringback_cp_count = 0;
    modem_congested_cp_state = 0;
    modem_congested_cp_count = 0;
    modem_unobtainable_cp_state = 0;
    modem_unobtainable_cp_count = 0;
}

char modem_country_busy_test(unsigned char tone, unsigned int length)
{
    if (modem_current_country->options & 0x0800) {
        if (!(tone)) { switch (modem_busy_cp_state) { case 0: if (((length) <= ((modem_current_country->busy).on1).maximum && (length) >= ((modem_current_country->busy).on1).minimum)) { (modem_cp_tone_flags) |= (0x01); (modem_busy_cp_state) = 1; } else if (((length) <= ((modem_current_country->busy).on2).maximum && (length) >= ((modem_current_country->busy).on2).minimum)) { (modem_cp_tone_flags) |= (0x02); (modem_busy_cp_state) = 3; } break; case 2: if (((length) <= ((modem_current_country->busy).on2).maximum && (length) >= ((modem_current_country->busy).on2).minimum)) { (modem_cp_tone_flags) |= (0x02); (modem_busy_cp_state) = 3; } else { (modem_cp_tone_flags) &= ~((0x01) | (0x02)); (modem_rate_reset_status) = 0; (modem_busy_cp_state) = 0; } break; case 4: if (((length) <= ((modem_current_country->busy).on1).maximum && (length) >= ((modem_current_country->busy).on1).minimum)) { (modem_cp_tone_flags) |= (0x01); (modem_busy_cp_state) = 1; } else { (modem_cp_tone_flags) &= ~((0x01) | (0x02)); (modem_rate_reset_status) = 0; (modem_busy_cp_state) = 0; } break; default: (modem_cp_tone_flags) &= ~((0x01) | (0x02)); (modem_rate_reset_status) = 0; (modem_busy_cp_state) = 0; } } else { switch (modem_busy_cp_state) { case 1: if (((length) <= ((modem_current_country->busy).off1).maximum && (length) >= ((modem_current_country->busy).off1).minimum)) { if ((modem_cp_tone_flags & 0x02) && (modem_cp_tone_flags & 0x01)) { (modem_rate_reset_status)++; (modem_cp_tone_flags) &= ~((0x01) | (0x02)); } (modem_busy_cp_state) = 2; } else { (modem_cp_tone_flags) &= ~((0x01) | (0x02)); (modem_rate_reset_status) = 0; (modem_busy_cp_state) = 4; } break; case 3: if (((length) <= ((modem_current_country->busy).off2).maximum && (length) >= ((modem_current_country->busy).off2).minimum)) { if ((modem_cp_tone_flags & 0x02) && (modem_cp_tone_flags & 0x01)) { (modem_rate_reset_status)++; (modem_cp_tone_flags) &= ~((0x01) | (0x02)); } (modem_busy_cp_state) = 4; } else { (modem_cp_tone_flags) &= ~((0x01) | (0x02)); (modem_rate_reset_status) = 0; (modem_busy_cp_state) = 2; } } };
        if (modem_rate_reset_status == 3) {
            return 1;
        }
    }
    return 0;
}

char modem_country_ringback_test(unsigned char tone, unsigned int length)
{
    if (modem_current_country->options & 0x1000) {
        if (!(tone)) { switch (modem_ringback_cp_state) { case 0: if (((length) <= ((modem_current_country->ringback).on1).maximum && (length) >= ((modem_current_country->ringback).on1).minimum)) { (modem_cp_tone_flags) |= (0x10); (modem_ringback_cp_state) = 1; } else if (((length) <= ((modem_current_country->ringback).on2).maximum && (length) >= ((modem_current_country->ringback).on2).minimum)) { (modem_cp_tone_flags) |= (0x20); (modem_ringback_cp_state) = 3; } break; case 2: if (((length) <= ((modem_current_country->ringback).on2).maximum && (length) >= ((modem_current_country->ringback).on2).minimum)) { (modem_cp_tone_flags) |= (0x20); (modem_ringback_cp_state) = 3; } else { (modem_cp_tone_flags) &= ~((0x10) | (0x20)); (modem_ringback_cp_count) = 0; (modem_ringback_cp_state) = 0; } break; case 4: if (((length) <= ((modem_current_country->ringback).on1).maximum && (length) >= ((modem_current_country->ringback).on1).minimum)) { (modem_cp_tone_flags) |= (0x10); (modem_ringback_cp_state) = 1; } else { (modem_cp_tone_flags) &= ~((0x10) | (0x20)); (modem_ringback_cp_count) = 0; (modem_ringback_cp_state) = 0; } break; default: (modem_cp_tone_flags) &= ~((0x10) | (0x20)); (modem_ringback_cp_count) = 0; (modem_ringback_cp_state) = 0; } } else { switch (modem_ringback_cp_state) { case 1: if (((length) <= ((modem_current_country->ringback).off1).maximum && (length) >= ((modem_current_country->ringback).off1).minimum)) { if (((modem_cp_tone_flags & 0x10) && (modem_cp_tone_flags & 0x20)) || (modem_current_country->ringback.off1.maximum == modem_current_country->ringback.off2.maximum && modem_current_country->ringback.off1.minimum == modem_current_country->ringback.off2.minimum)) { (modem_ringback_cp_count)++; (modem_cp_tone_flags) &= ~((0x10) | (0x20)); } (modem_ringback_cp_state) = 2; } else { (modem_cp_tone_flags) &= ~((0x10) | (0x20)); (modem_ringback_cp_count) = 0; (modem_ringback_cp_state) = 4; } break; case 3: if (((length) <= ((modem_current_country->ringback).off2).maximum && (length) >= ((modem_current_country->ringback).off2).minimum)) { if (((modem_cp_tone_flags & 0x10) && (modem_cp_tone_flags & 0x20)) || (modem_current_country->ringback.off1.maximum == modem_current_country->ringback.off2.maximum && modem_current_country->ringback.off1.minimum == modem_current_country->ringback.off2.minimum)) { (modem_ringback_cp_count)++; (modem_cp_tone_flags) &= ~((0x10) | (0x20)); } (modem_ringback_cp_state) = 4; } else { (modem_cp_tone_flags) &= ~((0x10) | (0x20)); (modem_ringback_cp_count) = 0; (modem_ringback_cp_state) = 2; } } };
        if (modem_ringback_cp_count >= 1) {
            modem_ringback_cp_count = 0;
            return 1;
        }
    }
    return 0;
}

char modem_country_congested_test(unsigned char tone, unsigned int length)
{
    if (modem_current_country->options & 0x2000) {
        if (!(tone)) { switch (modem_congested_cp_state) { case 0: if (((length) <= ((modem_current_country->congested).on1).maximum && (length) >= ((modem_current_country->congested).on1).minimum)) { (modem_cp_tone_flags) |= (0x04); (modem_congested_cp_state) = 1; } else if (((length) <= ((modem_current_country->congested).on2).maximum && (length) >= ((modem_current_country->congested).on2).minimum)) { (modem_cp_tone_flags) |= (0x08); (modem_congested_cp_state) = 3; } break; case 2: if (((length) <= ((modem_current_country->congested).on2).maximum && (length) >= ((modem_current_country->congested).on2).minimum)) { (modem_cp_tone_flags) |= (0x08); (modem_congested_cp_state) = 3; } else { (modem_cp_tone_flags) &= ~((0x04) | (0x08)); (modem_congested_cp_count) = 0; (modem_congested_cp_state) = 0; } break; case 4: if (((length) <= ((modem_current_country->congested).on1).maximum && (length) >= ((modem_current_country->congested).on1).minimum)) { (modem_cp_tone_flags) |= (0x04); (modem_congested_cp_state) = 1; } else { (modem_cp_tone_flags) &= ~((0x04) | (0x08)); (modem_congested_cp_count) = 0; (modem_congested_cp_state) = 0; } break; default: (modem_cp_tone_flags) &= ~((0x04) | (0x08)); (modem_congested_cp_count) = 0; (modem_congested_cp_state) = 0; } } else { switch (modem_congested_cp_state) { case 1: if (((length) <= ((modem_current_country->congested).off1).maximum && (length) >= ((modem_current_country->congested).off1).minimum)) { if ((modem_cp_tone_flags & 0x04) && (modem_cp_tone_flags & 0x08)) { (modem_congested_cp_count)++; (modem_cp_tone_flags) &= ~((0x04) | (0x08)); } (modem_congested_cp_state) = 2; } else { (modem_cp_tone_flags) &= ~((0x04) | (0x08)); (modem_congested_cp_count) = 0; (modem_congested_cp_state) = 4; } break; case 3: if (((length) <= ((modem_current_country->congested).off2).maximum && (length) >= ((modem_current_country->congested).off2).minimum)) { if ((modem_cp_tone_flags & 0x04) && (modem_cp_tone_flags & 0x08)) { (modem_congested_cp_count)++; (modem_cp_tone_flags) &= ~((0x04) | (0x08)); } (modem_congested_cp_state) = 4; } else { (modem_cp_tone_flags) &= ~((0x04) | (0x08)); (modem_congested_cp_count) = 0; (modem_congested_cp_state) = 2; } } };
        if (modem_congested_cp_count == 3) {
            return 1;
        }
    }
    return 0;
}

char modem_country_unobtainable_test(unsigned char tone, unsigned int length)
{
    if (modem_current_country->options & 0x4000) {
        if (!(tone)) { switch (modem_unobtainable_cp_state) { case 0: if (((length) <= ((modem_current_country->unobtainable).on1).maximum && (length) >= ((modem_current_country->unobtainable).on1).minimum)) { (modem_cp_tone_flags) |= (0x40); (modem_unobtainable_cp_state) = 1; } else if (((length) <= ((modem_current_country->unobtainable).on2).maximum && (length) >= ((modem_current_country->unobtainable).on2).minimum)) { (modem_cp_tone_flags) |= (0x80); (modem_unobtainable_cp_state) = 3; } break; case 2: if (((length) <= ((modem_current_country->unobtainable).on2).maximum && (length) >= ((modem_current_country->unobtainable).on2).minimum)) { (modem_cp_tone_flags) |= (0x80); (modem_unobtainable_cp_state) = 3; } else { (modem_cp_tone_flags) &= ~((0x40) | (0x80)); (modem_unobtainable_cp_count) = 0; (modem_unobtainable_cp_state) = 0; } break; case 4: if (((length) <= ((modem_current_country->unobtainable).on1).maximum && (length) >= ((modem_current_country->unobtainable).on1).minimum)) { (modem_cp_tone_flags) |= (0x40); (modem_unobtainable_cp_state) = 1; } else { (modem_cp_tone_flags) &= ~((0x40) | (0x80)); (modem_unobtainable_cp_count) = 0; (modem_unobtainable_cp_state) = 0; } break; default: (modem_cp_tone_flags) &= ~((0x40) | (0x80)); (modem_unobtainable_cp_count) = 0; (modem_unobtainable_cp_state) = 0; } } else { switch (modem_unobtainable_cp_state) { case 1: if (((length) <= ((modem_current_country->unobtainable).off1).maximum && (length) >= ((modem_current_country->unobtainable).off1).minimum)) { if ((modem_cp_tone_flags & 0x80) && (modem_cp_tone_flags & 0x40)) { (modem_unobtainable_cp_count)++; (modem_cp_tone_flags) &= ~((0x40) | (0x80)); } (modem_unobtainable_cp_state) = 2; } else { (modem_cp_tone_flags) &= ~((0x40) | (0x80)); (modem_unobtainable_cp_count) = 0; (modem_unobtainable_cp_state) = 4; } break; case 3: if (((length) <= ((modem_current_country->unobtainable).off2).maximum && (length) >= ((modem_current_country->unobtainable).off2).minimum)) { if ((modem_cp_tone_flags & 0x80) && (modem_cp_tone_flags & 0x40)) { (modem_unobtainable_cp_count)++; (modem_cp_tone_flags) &= ~((0x40) | (0x80)); } (modem_unobtainable_cp_state) = 4; } else { (modem_cp_tone_flags) &= ~((0x40) | (0x80)); (modem_unobtainable_cp_count) = 0; (modem_unobtainable_cp_state) = 2; } } };
        if (modem_unobtainable_cp_count == 3) {
            return 1;
        }
    }
    return 0;
}

char modem_country_dialtone_test(unsigned char tone, unsigned int length)
{
    if (modem_current_country->dialtone.on1.maximum > 0) {
        if (!(tone)) { switch (modem_dialtone_cp_state) { case 0: if (((length) <= ((modem_current_country->dialtone).on1).maximum && (length) >= ((modem_current_country->dialtone).on1).minimum)) { (modem_dialtone_cp_flags) |= (0x01); (modem_dialtone_cp_state) = 1; } else if (((length) <= ((modem_current_country->dialtone).on2).maximum && (length) >= ((modem_current_country->dialtone).on2).minimum)) { (modem_dialtone_cp_flags) |= (0x02); (modem_dialtone_cp_state) = 3; } break; case 2: if (((length) <= ((modem_current_country->dialtone).on2).maximum && (length) >= ((modem_current_country->dialtone).on2).minimum)) { (modem_dialtone_cp_flags) |= (0x02); (modem_dialtone_cp_state) = 3; } else { (modem_dialtone_cp_flags) &= ~((0x01) | (0x02)); (modem_dialtone_cp_count) = 0; (modem_dialtone_cp_state) = 0; } break; case 4: if (((length) <= ((modem_current_country->dialtone).on1).maximum && (length) >= ((modem_current_country->dialtone).on1).minimum)) { (modem_dialtone_cp_flags) |= (0x01); (modem_dialtone_cp_state) = 1; } else { (modem_dialtone_cp_flags) &= ~((0x01) | (0x02)); (modem_dialtone_cp_count) = 0; (modem_dialtone_cp_state) = 0; } break; default: (modem_dialtone_cp_flags) &= ~((0x01) | (0x02)); (modem_dialtone_cp_count) = 0; (modem_dialtone_cp_state) = 0; } } else { switch (modem_dialtone_cp_state) { case 1: if (((length) <= ((modem_current_country->dialtone).off1).maximum && (length) >= ((modem_current_country->dialtone).off1).minimum)) { if ((modem_dialtone_cp_flags & 0x01) && (modem_dialtone_cp_flags & 0x02)) { (modem_dialtone_cp_count)++; (modem_dialtone_cp_flags) &= ~((0x01) | (0x02)); } (modem_dialtone_cp_state) = 2; } else { (modem_dialtone_cp_flags) &= ~((0x01) | (0x02)); (modem_dialtone_cp_count) = 0; (modem_dialtone_cp_state) = 4; } break; case 3: if (((length) <= ((modem_current_country->dialtone).off2).maximum && (length) >= ((modem_current_country->dialtone).off2).minimum)) { if ((modem_dialtone_cp_flags & 0x01) && (modem_dialtone_cp_flags & 0x02)) { (modem_dialtone_cp_count)++; (modem_dialtone_cp_flags) &= ~((0x01) | (0x02)); } (modem_dialtone_cp_state) = 4; } else { (modem_dialtone_cp_flags) &= ~((0x01) | (0x02)); (modem_dialtone_cp_count) = 0; (modem_dialtone_cp_state) = 2; } } };
        if (modem_dialtone_cp_count == 1) {
            return 1;
        }
    }
    return 0;
}

unsigned char modem_country_convert_pulse_format(unsigned char digit)
{
    switch (modem_current_country->pulse_format) {
    case 0:
        break;
    case 1:
        return modem_country_pulse_digits_shifted[digit];
    case 2:
        return modem_country_pulse_digits_reversed[digit];
    }
    return digit;
}
