/* @unit 0c2ed188-0c2ee56c @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef unsigned long size_t;
extern int strncmp(const char *s1, const char *s2, size_t n);
extern int runtime_sprintf(char *s, const char *format, ...);

#define ANY_RATE 0xff
#define NO_RATE 0xff
#define NAME_WIDTH 8
#define BUFFER_LENGTH 70
#define V25TER_OK 1
#define V25TER_ERROR 3
#define AT_FIELD_VALUE 0
#define AT_FIELD_EMPTY 1
#define AT_FIELD_MISSING 2
#define S14_VERBOSE 0x08
#define S24_N2 0x08
#define S24_N1 0x10
#define S31_EXTENDED 0x40
#define S66_NO_AUTOMODE 0x80
#define MOD_BELL 0x01
#define MOD_V21 0x02
#define MOD_V23 0x04
#define MOD_V22 0x08
#define MOD_V22BIS 0x10
#define MOD_V32 0x20
#define MOD_V32BIS 0x40
#define MOD_V34 0x80
#define MOD_K56 0x100
#define MOD_V90 0x200
#define RATE_75 1
#define RATE_300 2
#define RATE_600 3
#define RATE_1200 4
#define RATE_2400 5
#define RATE_4800 6
#define RATE_9600 8
#define RATE_14400 12
#define RATE_32000 30
#define RATE_56000 56
#define RATE_V34_MIN 5
#define RATE_V34_MAX 32
#define RATE_V90_RX_MIN 24
#define RATE_V90_RX_MAX 56

struct v25ter_config {
    Uint16 reserved : 8;
    Uint16 bit7 : 1;
    Uint16 bit6 : 1;
    Uint16 bit4 : 1;
    Uint16 bit5 : 1;
    Uint16 bit3 : 1;
    Uint16 bit2 : 1;
    Uint16 bit1 : 1;
    Uint16 bit0 : 1;
};
typedef struct v25ter_config v25ter_config;
struct v25ter_message {
    Uint8 direct;
    Uint8 *write;
    Uint16 used;
    Uint16 room;
};

extern Uint8 modem_s_registers[80];
extern Uint8 modem_sreg_4_mask;
extern Uint8 modem_dp_max_rate;
extern Uint32 modem_capability_mask;
#define Sregisters modem_s_registers
#define SREG(number) (*(Uint8 *)(Sregisters + (number)))
#define S4_MASK modem_sreg_4_mask
#define dp_max_rate modem_dp_max_rate
#define dp_mod_types modem_capability_mask
#define MS_MODULATIONS (SREG(61) << 8 | SREG(60))
#define MS_MIN_TX SREG(62)
#define MS_MAX_TX SREG(63)
#define MS_MIN_RX SREG(64)
#define MS_MAX_RX SREG(65)

/* v25ter.c's own bss, defined outside the unit */
extern Uint8 modem_v25ter_result;
extern struct v25ter_message modem_v25ter_message;
extern char *modem_v25ter_cursor;
extern char modem_v25ter_buffer[BUFFER_LENGTH];
extern char modem_v25ter_cr_lf[3];
#define v25ter_result modem_v25ter_result
#define v25ter_message modem_v25ter_message
#define v25ter_cursor modem_v25ter_cursor
#define v25ter_buffer modem_v25ter_buffer
#define v25ter_cr_lf modem_v25ter_cr_lf

extern void modem_send_message(const char *text);
extern void modem_send_cr_lf(void);
extern Uint32 modem_tci_speed_to_bps(Uint8 speed);
extern void modem_set_dte_for_message(void);
extern Uint16 modem_dte_provide_tx_buffer(Uint8 **data);
extern void modem_dte_finish_tx_data(Uint16 length);
extern Uint8 text_read_padded_token(char *buffer, char **cursor, Uint8 width);
extern Uint8 text_read_numeric_field(Uint32 *value, char **cursor, char kind);
extern Uint8 modem_decode_line_rate(Uint8 rate);

void modem_send_message_to_dte(char *text);
Uint8 modem_v25ter_read_command(Uint8 **command);
void modem_filter_modulation_mask(Uint32 *modulations, unsigned char min_tx,
                                  unsigned char max_tx, unsigned char min_rx, unsigned char max_rx);
void modem_v25ter_update_parameters(void);
Uint32 modem_v25ter_find_max_bit(unsigned long mask);
v25ter_config modem_v25ter_report_conf(void);
char modem_v25ter_is_extended(void);
char modem_v25ter_is_allowed(void);
Uint8 modem_v25ter_execute(void);
char modem_v25ter_is_fclass(void);
Uint8 modem_v25ter_fclass(void);
void modem_v25ter_execute_m(void);
void modem_v25ter_ma(void);
void modem_v25ter_report_ma(unsigned long modulations);
void modem_v25ter_set_ma(void);
void modem_v25ter_ms(void);
void modem_v25ter_report_ms_range(void);
void modem_v25ter_put_ms_modulations(void);
void modem_v25ter_report_ms(void);
char modem_v25ter_put_modulation(unsigned long modulations);
void modem_v25ter_put_rate(unsigned char rate);
void modem_v25ter_set_ms(void);
Uint32 modem_v25ter_modulation_by_name(char *name);
Uint8 modem_v25ter_rate_at_least(unsigned long bps);
Uint8 modem_v25ter_rate_at_most(unsigned long bps);
char modem_v25ter_start_message(char direct);
char modem_v25ter_put(char *text);
void modem_v25ter_put_cr_lf(void);
void modem_v25ter_flush(void);

extern char modem_v25ter_text_gci[];
extern char modem_v25ter_text_ms[];
extern char modem_v25ter_text_ma[];
extern char modem_v25ter_text_fclass[];
extern char modem_v25ter_text_ma_reply[];
extern char modem_v25ter_text_lparen[];
extern char modem_v25ter_text_comma[];
extern char modem_v25ter_text_rparen[];
extern char modem_v25ter_text_ms_reply[];
extern char modem_v25ter_text_ms_automode_range[];
extern char modem_v25ter_text_ms_rate_ranges[];
extern char modem_v25ter_text_v21[];
extern char modem_v25ter_text_list_v22[];
extern char modem_v25ter_text_list_v22b[];
extern char modem_v25ter_text_list_v23c[];
extern char modem_v25ter_text_list_v32[];
extern char modem_v25ter_text_list_v32b[];
extern char modem_v25ter_text_list_v34[];
extern char modem_v25ter_text_list_k56[];
extern char modem_v25ter_text_list_v90[];
extern char modem_v25ter_text_unknown_modulation[];
extern char modem_v25ter_text_one_comma[];
extern char modem_v25ter_text_zero_comma[];
extern char modem_v25ter_text_v90[];
extern char modem_v25ter_text_k56[];
extern char modem_v25ter_text_v34[];
extern char modem_v25ter_text_v32b[];
extern char modem_v25ter_text_v32[];
extern char modem_v25ter_text_v22b[];
extern char modem_v25ter_text_v22[];
extern char modem_v25ter_text_v23c[];
extern char modem_v25ter_text_bell[];
extern char modem_v25ter_text_zero[];
extern char modem_v25ter_text_decimal_format[];
extern char modem_v25ter_name_v21[];
extern char modem_v25ter_name_v22[];
extern char modem_v25ter_name_v22b[];
extern char modem_v25ter_name_v23c[];
extern char modem_v25ter_name_v32[];
extern char modem_v25ter_name_v32b[];
extern char modem_v25ter_name_v34[];
extern char modem_v25ter_name_k56[];
extern char modem_v25ter_name_v90[];

void modem_send_message_to_dte(char *text)
{
    modem_send_message(text);
    modem_send_cr_lf();
}

Uint8 modem_v25ter_read_command(Uint8 **command)
{
    Uint8 result;

    if (!modem_v25ter_start_message(0)) {
        return V25TER_ERROR;
    }

    v25ter_cursor = (char *)*command;
    v25ter_cursor++;
    if (modem_v25ter_is_extended()) {
        if (modem_v25ter_is_allowed()) {
            result = modem_v25ter_execute();
        } else {
            result = V25TER_ERROR;
        }
    } else if (modem_v25ter_is_fclass()) {
        result = modem_v25ter_fclass();
    } else {
        result = V25TER_ERROR;
    }
    if (result == 0) {
        result = V25TER_ERROR;
    }
    *command = (Uint8 *)v25ter_cursor;
    modem_v25ter_flush();
    return result;
}

void modem_filter_modulation_mask(Uint32 *modulations, unsigned char min_tx,
                                  unsigned char max_tx, unsigned char min_rx, unsigned char max_rx)
{
    if (max_tx == 0) {
        max_tx = ANY_RATE;
    }
    if (max_rx == 0) {
        max_rx = ANY_RATE;
    }
    *modulations &= dp_mod_types;
    if (*modulations & MOD_V90) {
        if (max_tx < RATE_V34_MIN || max_rx < RATE_V90_RX_MIN ||
            min_tx > RATE_V34_MAX || min_rx > RATE_V90_RX_MAX) {
            *modulations &= ~MOD_V90;
        }
    }
    if (*modulations & MOD_K56) {
        if (max_tx < RATE_V34_MIN || max_rx < RATE_32000 ||
            min_tx > RATE_V34_MAX || min_rx > RATE_56000) {
            *modulations &= ~MOD_K56;
        }
    }
    if ((*modulations & MOD_V34) &&
        (max_tx < RATE_V34_MIN || max_rx < RATE_V34_MIN ||
         min_tx > RATE_V34_MAX || min_rx > RATE_V34_MAX)) {
        *modulations &= ~MOD_V34;
    }
    if ((*modulations & MOD_V32BIS) &&
        (max_tx < RATE_4800 || min_tx > RATE_14400 || max_rx < RATE_4800 ||
         min_rx > RATE_14400)) {
        *modulations &= ~MOD_V32BIS;
    }
    if ((*modulations & MOD_V32) &&
        (max_tx < RATE_4800 || min_tx > RATE_9600 || max_rx < RATE_4800 ||
         min_rx > RATE_9600)) {
        *modulations &= ~MOD_V32;
    }
    if ((*modulations & MOD_V22BIS) &&
        (max_tx < RATE_1200 || min_tx > RATE_2400 || max_rx < RATE_1200 ||
         min_rx > RATE_2400)) {
        *modulations &= ~MOD_V22BIS;
    }
    if ((*modulations & MOD_V22) &&
        (max_tx < RATE_1200 || min_tx > RATE_1200 || max_rx < RATE_1200 ||
         min_rx > RATE_1200)) {
        *modulations &= ~MOD_V22;
    }
    if ((*modulations & MOD_V23) &&
        ((max_tx < RATE_1200 && max_rx < RATE_1200) ||
         (min_tx > RATE_75 && min_rx > RATE_75) || min_tx > RATE_1200 ||
         min_rx > RATE_1200 || (min_tx > RATE_75 && max_tx < RATE_1200) ||
         (min_rx > RATE_75 && max_rx < RATE_1200))) {
        *modulations &= ~MOD_V23;
    }
    if ((*modulations & MOD_V21) && (max_tx < RATE_300 || min_tx > RATE_300 ||
                                     max_rx < RATE_300 || min_rx > RATE_300)) {
        *modulations &= ~MOD_V21;
    }
    /* @bug logic: a receive range of 600 bit/s alone keeps MOD_BELL, which
     * has no 600 bit/s mode. the test at 0x0caf5cba reads only the transmit
     * range */
    if ((*modulations & MOD_BELL) &&
        (max_tx < RATE_300 || min_tx > RATE_1200 || max_rx < RATE_300 ||
         min_rx > RATE_1200 || (max_tx == RATE_600 && min_tx == RATE_600))) {
        *modulations &= ~MOD_BELL;
    }
}

void modem_v25ter_update_parameters(void)
{
}

Uint32 modem_v25ter_find_max_bit(unsigned long mask)
{
    Uint32 bit = 0x80000000UL;
    Uint8 count = 31;

    while (!(mask & bit)) {
        if (count-- == 0) {
            return 1;
        }
        bit >>= 1;
    }
    return bit;
}

v25ter_config modem_v25ter_report_conf(void)
{
    struct v25ter_config conf;
    struct v25ter_config copy;
    struct v25ter_config *to;
    struct v25ter_config *from;

    /* @bug uninitialized: the result's reserved bits are as the stack left
     * them. nothing writes conf.reserved before the copy reads it at
     * 0x0caf5de6 */
#ifdef NONMATCHING
    /* this side repairs the bug tagged above: the reserved bits are 0 */
    conf.reserved = 0;
#endif
    conf.bit0 = (SREG(36) & 1) ? 1 : 0;
    conf.bit1 = (SREG(36) & 2) ? 1 : 0;
    conf.bit2 = (SREG(36) & 4) ? 1 : 0;
    conf.bit3 = (SREG(36) & 8) ? 1 : 0;
    conf.bit4 = (SREG(36) & 0x10) ? 1 : 0;
    conf.bit5 = (SREG(36) & 0x20) ? 1 : 0;
    conf.bit6 = (SREG(36) & 0x40) ? 1 : 0;
    conf.bit7 = (SREG(36) & 0x80) ? 1 : 0;

    /* @hack spelling: the field-by-field copy of conf through from and to,
     * where return conf would do */
    from = &conf;
    to = &copy;

    to->reserved = from->reserved;
    to->bit7 = from->bit7;
    to->bit6 = from->bit6;
    to->bit4 = from->bit4;
    to->bit5 = from->bit5;
    to->bit3 = from->bit3;
    to->bit2 = from->bit2;
    to->bit1 = from->bit1;
    to->bit0 = from->bit0;
    return copy;
}

char modem_v25ter_is_extended(void)
{
    switch (*v25ter_cursor) {
    case 'A':
    case 'D':
    case 'E':
    case 'G':
    case 'I':
    case 'M':
    case 'T':
        return 1;
    }
    return 0;
}

char modem_v25ter_is_allowed(void)
{
    char allowed = 0;

    if (!strncmp(v25ter_cursor, modem_v25ter_text_gci, 3)) {
        allowed = 1;
    } else if (SREG(31) & S31_EXTENDED) {
        allowed = 1;
    } else if ((SREG(24) & S24_N2) && (SREG(24) & S24_N1)) {
        if (*v25ter_cursor == 'A' || !strncmp(v25ter_cursor, modem_v25ter_text_ms, 2) ||
            !strncmp(v25ter_cursor, modem_v25ter_text_ma, 2)) {
            allowed = 1;
        }
    }
    return allowed;
}

Uint8 modem_v25ter_execute(void)
{
    v25ter_result = V25TER_OK;
    switch (*v25ter_cursor++) {
    case 'M':
        modem_v25ter_execute_m();
        break;
    default:
        return 0;
    }
    return v25ter_result;
}

char modem_v25ter_is_fclass(void)
{
    char found = 0;

    if (!strncmp(v25ter_cursor, modem_v25ter_text_fclass, 6)) {
        found = 1;
    }
    return found;
}

Uint8 modem_v25ter_fclass(void)
{
    /* @bug uninitialized: +FCLASS returns result, which nothing sets. at
     * 0x0caf5fb8 the result is the stack pointer's low byte */
#ifdef NONMATCHING
    /* this side repairs the bug tagged above: +FCLASS returns V25TER_ERROR */
    return V25TER_ERROR;
#else
    Uint8 result;
    return result; /* NOLINT(clang-diagnostic-uninitialized) */
#endif
}

void modem_v25ter_execute_m(void)
{
    if (*v25ter_cursor == 'S') {
        v25ter_cursor++;
        modem_v25ter_ms();
    } else if (*v25ter_cursor == 'A') {
        v25ter_cursor++;
        modem_v25ter_ma();
    } else {
        v25ter_result = V25TER_ERROR;
    }
}

void modem_v25ter_ma(void)
{
    switch (*v25ter_cursor++) {
    case '=':
        if (*v25ter_cursor == '?') {
            v25ter_cursor++;
            if (SREG(14) & S14_VERBOSE) {
                modem_v25ter_put_cr_lf();
            }
            /* dp_mod_types holds other bits above its low 16, which
             * modem_v25ter_find_max_bit would take for the carrier */
            modem_v25ter_report_ma((Uint16)dp_mod_types);
        } else {
            modem_v25ter_set_ma();
        }
        break;
    case '?':
        if (SREG(14) & S14_VERBOSE) {
            modem_v25ter_put_cr_lf();
        }
        modem_v25ter_report_ma(MS_MODULATIONS);
        break;
    }
}

void modem_v25ter_report_ma(unsigned long modulations)
{
    Uint32 rest;

    modem_v25ter_put(modem_v25ter_text_ma_reply);
    rest = (modulations - modem_v25ter_find_max_bit(modulations)) & dp_mod_types &
           ~MOD_BELL;
    modem_v25ter_put(modem_v25ter_text_lparen);
    while (modem_v25ter_put_modulation(rest)) {
        rest -= modem_v25ter_find_max_bit(rest);
        if (rest) {
            modem_v25ter_put(modem_v25ter_text_comma);
        }
    }
    modem_v25ter_put(modem_v25ter_text_rparen);
    modem_v25ter_put_cr_lf();
}

void modem_v25ter_set_ma(void)
{
    Uint32 modulations = 0;
    Uint32 requested;
    Uint32 modulation;
    Uint8 field;

    do {
        field = text_read_padded_token(v25ter_buffer, &v25ter_cursor, NAME_WIDTH);
        /* @hack spelling: !field, where field == AT_FIELD_VALUE would do */
        if (!field) {
            modulation = modem_v25ter_modulation_by_name(v25ter_buffer);
            if (!modulation) {
                v25ter_result = V25TER_ERROR;
                break;
            }
            modulations |= modulation;
        }
    } while (field != AT_FIELD_MISSING);
    requested = modulations;
    modem_filter_modulation_mask(&modulations, MS_MIN_TX, MS_MAX_TX, MS_MIN_RX,
                                 MS_MAX_RX);
    if (modulations >= modem_v25ter_find_max_bit(MS_MODULATIONS) ||
        requested != modulations) {
        v25ter_result = V25TER_ERROR;
    } else {
        SREG(60) = modem_v25ter_find_max_bit(MS_MODULATIONS) | modulations;
        SREG(61) =
            ((modem_v25ter_find_max_bit(MS_MODULATIONS) | modulations) & 0xff00) >> 8;
    }
}

void modem_v25ter_ms(void)
{
    switch (*v25ter_cursor++) {
    case '=':
        if (*v25ter_cursor == '?') {
            v25ter_cursor++;
            if (SREG(14) & S14_VERBOSE) {
                modem_v25ter_put_cr_lf();
            }
            modem_v25ter_put(modem_v25ter_text_ms_reply);
            modem_v25ter_report_ms_range();
            modem_v25ter_put_cr_lf();
        } else {
            modem_v25ter_set_ms();
        }
        break;
    case '?':
        if (SREG(14) & S14_VERBOSE) {
            modem_v25ter_put_cr_lf();
        }
        modem_v25ter_put(modem_v25ter_text_ms_reply);
        modem_v25ter_report_ms();
        modem_v25ter_put_cr_lf();
        break;
    }
}

void modem_v25ter_report_ms_range(void)
{
    Uint32 rate;
    Uint32 tx_rate;

    modem_v25ter_put_ms_modulations();
    modem_v25ter_put(modem_v25ter_text_ms_automode_range);
    rate = modem_tci_speed_to_bps(modem_decode_line_rate(dp_max_rate));
    tx_rate = (dp_mod_types & (MOD_K56 | MOD_V90)) ? 33600 : rate;
    if (runtime_sprintf(v25ter_buffer, modem_v25ter_text_ms_rate_ranges,
                (int)tx_rate, (int)tx_rate, (int)rate,
                (int)rate) > BUFFER_LENGTH) {
        v25ter_result = V25TER_ERROR;
        return;
    }
    modem_v25ter_put(v25ter_buffer);
}

void modem_v25ter_put_ms_modulations(void)
{
    modem_v25ter_put(modem_v25ter_text_lparen);
    if (dp_mod_types & MOD_V21) {
        modem_v25ter_put(modem_v25ter_text_v21);
    }
    if (dp_mod_types & MOD_V22) {
        modem_v25ter_put(modem_v25ter_text_list_v22);
    }
    if (dp_mod_types & MOD_V22BIS) {
        modem_v25ter_put(modem_v25ter_text_list_v22b);
    }
    if (dp_mod_types & MOD_V23) {
        modem_v25ter_put(modem_v25ter_text_list_v23c);
    }
    if (dp_mod_types & MOD_V32) {
        modem_v25ter_put(modem_v25ter_text_list_v32);
    }
    if (dp_mod_types & MOD_V32BIS) {
        modem_v25ter_put(modem_v25ter_text_list_v32b);
    }
    if (dp_mod_types & MOD_V34) {
        modem_v25ter_put(modem_v25ter_text_list_v34);
    }
    if (dp_mod_types & MOD_K56) {
        modem_v25ter_put(modem_v25ter_text_list_k56);
    }
    if (dp_mod_types & MOD_V90) {
        modem_v25ter_put(modem_v25ter_text_list_v90);
    }
    modem_v25ter_put(modem_v25ter_text_rparen);
}

void modem_v25ter_report_ms(void)
{
    if (!modem_v25ter_put_modulation(MS_MODULATIONS)) {
        modem_v25ter_put(modem_v25ter_text_unknown_modulation);
    }
    modem_v25ter_put(modem_v25ter_text_comma);
    if (!(SREG(66) & S66_NO_AUTOMODE)) {
        modem_v25ter_put(modem_v25ter_text_one_comma);
    } else {
        modem_v25ter_put(modem_v25ter_text_zero_comma);
    }
    modem_v25ter_put_rate(MS_MIN_TX);
    modem_v25ter_put(modem_v25ter_text_comma);
    modem_v25ter_put_rate(MS_MAX_TX);
    modem_v25ter_put(modem_v25ter_text_comma);
    modem_v25ter_put_rate(MS_MIN_RX);
    modem_v25ter_put(modem_v25ter_text_comma);
    modem_v25ter_put_rate(MS_MAX_RX);
}

char modem_v25ter_put_modulation(unsigned long modulations)
{
    if (modulations & MOD_V90) {
        modem_v25ter_put(modem_v25ter_text_v90);
    } else if (modulations & MOD_K56) {
        modem_v25ter_put(modem_v25ter_text_k56);
    } else if (modulations & MOD_V34) {
        modem_v25ter_put(modem_v25ter_text_v34);
    } else if (modulations & MOD_V32BIS) {
        modem_v25ter_put(modem_v25ter_text_v32b);
    } else if (modulations & MOD_V32) {
        modem_v25ter_put(modem_v25ter_text_v32);
    } else if (modulations & MOD_V22BIS) {
        modem_v25ter_put(modem_v25ter_text_v22b);
    } else if (modulations & MOD_V22) {
        modem_v25ter_put(modem_v25ter_text_v22);
    } else if (modulations & MOD_V23) {
        modem_v25ter_put(modem_v25ter_text_v23c);
    } else if (modulations & MOD_V21) {
        modem_v25ter_put(modem_v25ter_text_v21);
    } else if (modulations & MOD_BELL) {
        modem_v25ter_put(modem_v25ter_text_bell);
    } else {
        return 0;
    }
    return 1;
}

void modem_v25ter_put_rate(unsigned char rate)
{
    char text[12];

    if (!rate) {
        modem_v25ter_put(modem_v25ter_text_zero);
    } else {
        runtime_sprintf(text, modem_v25ter_text_decimal_format, (int)modem_tci_speed_to_bps(modem_decode_line_rate(rate)));
        modem_v25ter_put(text);
    }
}

void modem_v25ter_set_ms(void)
{
    Uint32 modulations;
    Uint32 value;
    Uint8 automode;
    Uint32 requested;
    Uint8 min_tx;
    Uint8 max_tx;
    Uint8 min_rx;
    Uint8 max_rx;
    Uint8 field;

    field = text_read_padded_token(v25ter_buffer, &v25ter_cursor, NAME_WIDTH);
    if (field == AT_FIELD_VALUE) {
        modulations = modem_v25ter_modulation_by_name(v25ter_buffer) & dp_mod_types;
        if (modulations) {
            requested = modulations;
        } else {
            v25ter_result = V25TER_ERROR;
            return;
        }
    } else if (field == AT_FIELD_EMPTY) {
        modulations = modem_v25ter_find_max_bit(MS_MODULATIONS);
        requested = 0;
    } else if (field == AT_FIELD_MISSING) {
        v25ter_result = V25TER_ERROR;
        return;
    }
#ifdef NONMATCHING
    /* this side fails a field of any other kind, for which the matching side
     * goes on with modulations and requested unset */
    else {
        v25ter_result = V25TER_ERROR;
        return;
    }
#endif
    field = text_read_numeric_field(&value, &v25ter_cursor, 'd');
    if (field == AT_FIELD_VALUE) {
        /* @hack spelling: the else after a return, where the statement after
         * the if would do */
        if (value > 1) {
            v25ter_result = V25TER_ERROR;
            return;
        } else {
            automode = value ? 1 : 0;
        }
    } else {
        /* @hack redundant: the ? 1 : 0 after the !, which gives 1 or 0
         * itself */
        automode = !(SREG(66) & S66_NO_AUTOMODE) ? 1 : 0;
    }
    field = text_read_numeric_field(&value, &v25ter_cursor, 'n');
    if (field == AT_FIELD_VALUE) {
        min_tx = modem_v25ter_rate_at_least(value);
        if (min_tx == NO_RATE) {
            v25ter_result = V25TER_ERROR;
            return;
        }
    } else {
        min_tx = MS_MIN_TX;
    }
    field = text_read_numeric_field(&value, &v25ter_cursor, 'n');
    if (field == AT_FIELD_VALUE) {
        max_tx = modem_v25ter_rate_at_most(value);
        if (max_tx == NO_RATE || (max_tx != 0 && min_tx > max_tx) ||
            max_tx > dp_max_rate) {
            v25ter_result = V25TER_ERROR;
            return;
        }
    } else {
        max_tx = MS_MAX_TX;
    }
    field = text_read_numeric_field(&value, &v25ter_cursor, 'n');
    if (field == AT_FIELD_VALUE) {
        min_rx = modem_v25ter_rate_at_least(value);
        if (min_rx == NO_RATE) {
            v25ter_result = V25TER_ERROR;
            return;
        }
    } else {
        min_rx = MS_MIN_RX;
    }
    field = text_read_numeric_field(&value, &v25ter_cursor, 'n');
    if (field == AT_FIELD_VALUE) {
        max_rx = modem_v25ter_rate_at_most(value);
        if (max_rx == NO_RATE || (max_rx != 0 && min_rx > max_rx) ||
            max_rx > dp_max_rate) {
            v25ter_result = V25TER_ERROR;
            return;
        }
    } else {
        max_rx = MS_MAX_RX;
    }
    /* modulations is one bit, the carrier. add each modulation below it that
     * the pump runs */
    modulations = (modulations + modulations - 1) & dp_mod_types;
    modem_filter_modulation_mask(&modulations, min_tx, max_tx, min_rx, max_rx);
    if ((requested > 0 && !(modulations & requested)) || !modulations ||
        modulations == MOD_BELL || (max_tx < min_tx && max_tx != 0)) {
        v25ter_result = V25TER_ERROR;
    } else {
        SREG(60) = modulations;
        SREG(61) = (modulations & 0xff00) >> 8;
        if (!automode) {
            SREG(66) |= S66_NO_AUTOMODE;
        } else {
            SREG(66) &= ~S66_NO_AUTOMODE;
        }
        MS_MIN_TX = min_tx;
        MS_MAX_TX = max_tx;
        MS_MIN_RX = min_rx;
        MS_MAX_RX = max_rx;
    }
}

Uint32 modem_v25ter_modulation_by_name(char *name)
{
    if (!strncmp(name, modem_v25ter_name_v21, NAME_WIDTH)) {
        return MOD_V21;
    }
    if (!strncmp(name, modem_v25ter_name_v22, NAME_WIDTH)) {
        return MOD_V22;
    }
    if (!strncmp(name, modem_v25ter_name_v22b, NAME_WIDTH)) {
        return MOD_V22BIS;
    }
    if (!strncmp(name, modem_v25ter_name_v23c, NAME_WIDTH)) {
        return MOD_V23;
    }
    if (!strncmp(name, modem_v25ter_name_v32, NAME_WIDTH)) {
        return MOD_V32;
    }
    if (!strncmp(name, modem_v25ter_name_v32b, NAME_WIDTH)) {
        return MOD_V32BIS;
    }
    if (!strncmp(name, modem_v25ter_name_v34, NAME_WIDTH)) {
        return MOD_V34;
    }
    if (!strncmp(name, modem_v25ter_name_k56, NAME_WIDTH)) {
        return MOD_K56;
    }
    if (!strncmp(name, modem_v25ter_name_v90, NAME_WIDTH)) {
        return MOD_V90;
    }
    return 0;
}

Uint8 modem_v25ter_rate_at_least(unsigned long bps)
{
    if (!bps) {
        return 0;
    }
    if (bps <= 75) {
        return 1;
    }
    if (bps <= 300) {
        return 2;
    }
    if (bps <= 600) {
        return 3;
    }
    if (bps <= 1200) {
        return 4;
    }
    if (bps <= 2400) {
        return 5;
    }
    if (bps <= 4800) {
        return 6;
    }
    if (bps <= 7200) {
        return 7;
    }
    if (bps <= 9600) {
        return 8;
    }
    if (bps <= 12000) {
        return 11;
    }
    if (bps <= 14400) {
        return 12;
    }
    if (bps <= 16800) {
        return 13;
    }
    if (bps <= 19200) {
        return 14;
    }
    if (bps <= 21600) {
        return 21;
    }
    if (bps <= 24000) {
        return 22;
    }
    if (bps <= 26400) {
        return 23;
    }
    if (bps <= 28000) {
        return 24;
    }
    if (bps <= 28800) {
        return 25;
    }
    if (bps <= 29333) {
        return 26;
    }
    if (bps <= 30667) {
        return 28;
    }
    if (bps <= 31200) {
        return 29;
    }
    if (bps <= 32000) {
        return 30;
    }
    if (bps <= 33333) {
        return 31;
    }
    if (bps <= 33600) {
        return 32;
    }
    if (bps <= 34000) {
        return 33;
    }
    if (bps <= 34667) {
        return 34;
    }
    if (bps <= 36000) {
        return 35;
    }
    if (bps <= 37333) {
        return 36;
    }
    if (bps <= 38000) {
        return 37;
    }
    if (bps <= 38667) {
        return 39;
    }
    if (bps <= 40000) {
        return 40;
    }
    if (bps <= 41333) {
        return 41;
    }
    if (bps <= 42000) {
        return 42;
    }
    if (bps <= 42667) {
        return 43;
    }
    if (bps <= 44000) {
        return 44;
    }
    if (bps <= 45333) {
        return 45;
    }
    if (bps <= 46000) {
        return 46;
    }
    if (bps <= 46667) {
        return 47;
    }
    if (bps <= 48000) {
        return 48;
    }
    if (bps <= 49333) {
        return 49;
    }
    if (bps <= 50000) {
        return 50;
    }
    if (bps <= 50667) {
        return 51;
    }
    if (bps <= 52000) {
        return 52;
    }
    if (bps <= 53333) {
        return 53;
    }
    if (bps <= 54000) {
        return 54;
    }
    if (bps <= 54667) {
        return 55;
    }
    if (bps <= 56000) {
        return 56;
    }
    return NO_RATE;
}

Uint8 modem_v25ter_rate_at_most(unsigned long bps)
{
    if (!bps) {
        return 0;
    }
    /* @bug logic: a maximum above 56000 bit/s takes 54667's code, 55. the
     * test at 0x0caf6ac2 holds for 56000 alone */
    if (bps == 56000) {
        return 56;
    }
    if (bps >= 54666) {
        return 55;
    }
    if (bps >= 54000) {
        return 54;
    }
    if (bps >= 53333) {
        return 53;
    }
    if (bps >= 52000) {
        return 52;
    }
    if (bps >= 50666) {
        return 51;
    }
    if (bps >= 50000) {
        return 50;
    }
    if (bps >= 49333) {
        return 49;
    }
    if (bps >= 48000) {
        return 48;
    }
    if (bps >= 46666) {
        return 47;
    }
    if (bps >= 46000) {
        return 46;
    }
    if (bps >= 45333) {
        return 45;
    }
    if (bps >= 44000) {
        return 44;
    }
    if (bps >= 42666) {
        return 43;
    }
    if (bps >= 42000) {
        return 42;
    }
    if (bps >= 41333) {
        return 41;
    }
    if (bps >= 40000) {
        return 40;
    }
    if (bps >= 38666) {
        return 39;
    }
    if (bps >= 38000) {
        return 37;
    }
    if (bps >= 37333) {
        return 36;
    }
    if (bps >= 36000) {
        return 35;
    }
    if (bps >= 34666) {
        return 34;
    }
    if (bps >= 34000) {
        return 33;
    }
    if (bps >= 33600) {
        return 32;
    }
    if (bps >= 33333) {
        return 31;
    }
    if (bps >= 32000) {
        return 30;
    }
    if (bps >= 31200) {
        return 29;
    }
    if (bps >= 30666) {
        return 28;
    }
    if (bps >= 29333) {
        return 26;
    }
    if (bps >= 28800) {
        return 25;
    }
    if (bps >= 28000) {
        return 24;
    }
    if (bps >= 26400) {
        return 23;
    }
    if (bps >= 24000) {
        return 22;
    }
    if (bps >= 21600) {
        return 21;
    }
    if (bps >= 19200) {
        return 14;
    }
    if (bps >= 16800) {
        return 13;
    }
    if (bps >= 14400) {
        return 12;
    }
    if (bps >= 12000) {
        return 11;
    }
    if (bps >= 9600) {
        return 8;
    }
    if (bps >= 7200) {
        return 7;
    }
    if (bps >= 4800) {
        return 6;
    }
    if (bps >= 2400) {
        return 5;
    }
    if (bps >= 1200) {
        return 4;
    }
    if (bps >= 600) {
        return 3;
    }
    if (bps >= 300) {
        return 2;
    }
    if (bps >= 75) {
        return 1;
    }
    return NO_RATE;
}

char modem_v25ter_start_message(char direct)
{
    v25ter_message.direct = direct;
    /* @hack spelling: the else after a return, where the statements after
     * the if would do */
    if (direct) {
        v25ter_message.used = 0;
        v25ter_message.room = modem_dte_provide_tx_buffer(&v25ter_message.write);
        if (!v25ter_message.room) {
            return 0;
        }
        return 1;
    } else {
        modem_set_dte_for_message();
        return 1;
    }
}

char modem_v25ter_put(char *text)
{
    /* @hack spelling: the else after a return, where the statements after
     * the if would do */
    if (v25ter_message.direct) {
        while (*text) {
            if (v25ter_message.used < v25ter_message.room) {
                *v25ter_message.write++ = *text++;
                v25ter_message.used++;
            } else {
                modem_v25ter_flush();
                if (!modem_v25ter_start_message(1)) {
                    return 0;
                }
            }
        }
        return 1;
    } else {
        modem_send_message(text);
        return 1;
    }
}

void modem_v25ter_put_cr_lf(void)
{
    v25ter_cr_lf[0] = SREG(3);
    v25ter_cr_lf[1] = S4_MASK;
    v25ter_cr_lf[2] = 0;
    modem_v25ter_put(v25ter_cr_lf);
}

void modem_v25ter_flush(void)
{
    if (v25ter_message.direct) {
        modem_dte_finish_tx_data(v25ter_message.used);
    }
}
