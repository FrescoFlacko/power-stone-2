/* @unit 0c2ecd24-0c2ed188 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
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
void modem_country_db_get_data(unsigned char code, unsigned char *database, struct country_st *country,
                      struct Slimit *limits);
void modem_copy_uint8(unsigned char *dest, unsigned char *source, unsigned int length);
void modem_le_to_be_copy_uint16(unsigned char *dest, unsigned char *source);
void modem_le_to_be_copy_uint32(unsigned char *dest, unsigned char *source);
unsigned char *modem_get_country_code_from_array(struct country_st *country,
                                         unsigned char *source);

void modem_country_db_get_data(unsigned char code, unsigned char *database, struct country_st *country,
                      struct Slimit *limits)
{
    volatile Uint8 countries = 0;
    volatile Uint8 record_size = 0;
    Uint32 entry = 0;
    volatile Uint8 default_code = 0xff;
    volatile Uint8 limit_size = 0;
    Uint16 i;
    Uint8 limit_count;
    Uint8 *source = database;
    struct Slimit *limit;
    if (source) {
        source += 4;
        countries = *source++;
        default_code = *source++;
        record_size = *source++;
        while (entry < countries && *source != code) {
            for (i = 0; i < record_size + 1; i++) {
                source++;
            }
            limit_size = *source;
            source++;
            source += limit_size;
            source += 2;
            entry++;
        }
        if (*source == code) {
            source++;
            modem_get_country_code_from_array(country, source);
        }
        for (i = 0; i < record_size; i++) {
            source++;
        }
        limit_size = *source;
        source++;
        limit_count = limit_size;
        limit_count = limit_count / 4;
        limit = limits;
        for (i = 0; i < limit_count; i++) {
            limit->reg = *source;
            source++;
            limit->initial = *source++;
            limit->minimum = *source++;
            limit->maximum = *source++;
            limit++;
        }
    }
}

void modem_copy_uint8(unsigned char *dest, unsigned char *source, unsigned int length)
{
    Uint32 i;
    for (i = 0; i < length; i++) {
        *dest++ = *source++;
    }
}

void modem_le_to_be_copy_uint16(unsigned char *dest, unsigned char *source)
{
    source++;
    *dest++ = *source--;
    *dest = *source;
}

void modem_le_to_be_copy_uint32(unsigned char *dest, unsigned char *source)
{
    Uint32 i;
    source += 3;
    for (i = 0; i < 4; i++) {
        *dest++ = *source--;
    }
}

unsigned char *modem_get_country_code_from_array(struct country_st *country,
                                         unsigned char *source)
{
    modem_copy_uint8(country->country_name, source, sizeof(country->country_name));
    source += sizeof(country->country_name);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->unk_20), source), source += 2);
    (modem_copy_uint8(&(country->tone_level), source, 1), source += 1);
    (modem_copy_uint8(&(country->tone_table), source, 1), source += 1);
    (modem_copy_uint8(&(country->tone_on), source, 1), source += 1);
    (modem_copy_uint8(&(country->tone_off), source, 1), source += 1);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->pulse_break), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->fast_pulse_break), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->pulse_pause), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->fast_pulse_pause), source), source += 2);
    (modem_copy_uint8(&(country->pulse_format), source, 1), source += 1);
    (((modem_le_to_be_copy_uint16((Uint8 *)&(((country->busy).on1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->busy).on1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->busy).off1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->busy).off1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->busy).on2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->busy).on2).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->busy).off2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->busy).off2).minimum), source), source += 2)));
    (((modem_le_to_be_copy_uint16((Uint8 *)&(((country->ringback).on1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->ringback).on1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->ringback).off1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->ringback).off1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->ringback).on2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->ringback).on2).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->ringback).off2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->ringback).off2).minimum), source), source += 2)));
    (((modem_le_to_be_copy_uint16((Uint8 *)&(((country->unobtainable).on1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->unobtainable).on1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->unobtainable).off1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->unobtainable).off1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->unobtainable).on2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->unobtainable).on2).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->unobtainable).off2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->unobtainable).off2).minimum), source), source += 2)));
    (((modem_le_to_be_copy_uint16((Uint8 *)&(((country->congested).on1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->congested).on1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->congested).off1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->congested).off1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->congested).on2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->congested).on2).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->congested).off2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->congested).off2).minimum), source), source += 2)));
    (((modem_le_to_be_copy_uint16((Uint8 *)&(((country->dialtone).on1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->dialtone).on1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->dialtone).off1).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->dialtone).off1).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->dialtone).on2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->dialtone).on2).minimum), source), source += 2)), ((modem_le_to_be_copy_uint16((Uint8 *)&(((country->dialtone).off2).maximum), source), source += 2), (modem_le_to_be_copy_uint16((Uint8 *)&(((country->dialtone).off2).minimum), source), source += 2)));
    (modem_le_to_be_copy_uint32((Uint8 *)&(country->initial_dialtone), source), source += 4);
    (modem_le_to_be_copy_uint32((Uint8 *)&(country->subsequent_dialtone), source), source += 4);
    (modem_copy_uint8(&(country->pump_option_1), source, 1), source += 1);
    (modem_copy_uint8(&(country->pump_option_2), source, 1), source += 1);
    (modem_copy_uint8(&(country->s35_default), source, 1), source += 1);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->ring_off), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->ring_on), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->blacklist_options), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->delay_after_failures), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->delay_seconds), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->bar_after_failures), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->bar_after_minutes), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->expire_after_minutes), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->count_failure_events), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->reserved_failure_events), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->clear_number_events), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->clear_all_events), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->redial_delay), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->answer_tone_time), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->blind_dial_delay), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->mute_delay), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->unmute_delay), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->hook_flash_time), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->options), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->reset_flags), source), source += 2);
    (modem_le_to_be_copy_uint16((Uint8 *)&(country->handshake_tones), source), source += 2);
    return source;
}
