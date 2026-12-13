/* @unit 0c2e6978-0c2e73b4 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
#define NULL ((void *)0)

typedef unsigned long size_t;
extern size_t strlen(const char *s);
extern int runtime_sprintf(char *s, const char *format, ...);
#define SS22_EXTENDED 0x40
#define FORMAT_EVEN_PARITY 12
#define FORMAT_ODD_PARITY 13
#define FORMAT_MARK_PARITY 40
#define S14_QUIET 0x04
#define S14_VERBOSE 0x08
#define S14_QUIET_ANSWER 0x10
#define S14_ORIGINATE 0x80
#define S24_W1 0x20
#define S24_W2 0x40
#define S24_FIXED_DTE 0x80
#define BMR6_ON_LINE 0x08
#define BMR8_SENDING_RESULT 0x01
#define BMR10_DIRECT_MODE 0x10
#define BMR10_ANSWERING 0x40
#define BMR27_LAPM 0x80
#define BMR29_V42BIS 0x01
#define BMR29_MNP 0x20
#define BMR29_COMPRESSION 0x80
#define PARITY_BIT 0x80

#define RESULT_CONNECT 1
#define RESULT_CONNECT_38400 15
#define RESULT_CONNECT_57600 16
#define RESULT_CONNECT_115200 17
#define RESULT_CONNECT_230400 19
#define RESULT_CONNECT_64000 21
#define RESULT_CONNECT_460800 24
#define RESULT_CONNECT_691200 25
#define RESULT_CONNECT_921600 26
#define RESULT_CARRIER_300 40
#define RESULT_CARRIER_2400 47
#define RESULT_CONNECT_75TX_1200RX 62
#define RESULT_CONNECT_1200TX_75RX 63
#define RESULT_CARRIER_75TX_1200RX 64
#define RESULT_CARRIER_1200TX_75RX 65
#define RESULT_PROTOCOL_NONE 70
#define RESULT_PROTOCOL_V42 77
#define RESULT_PROTOCOL_MNP_REL 79
#define RESULT_CONNECT_128000 96

/* TCI speed code, CONNECT result number, CARRIER result number. */
#define MESSAGE_RATES                                                          \
    LINE_RESULT(2, 5, 46)                                                      \
    LINE_RESULT(3, 10, 47)                                                     \
    LINE_RESULT(4, 11, 48)                                                     \
    LINE_RESULT(5, 60, 49)                                                     \
    LINE_RESULT(6, 12, 50)                                                     \
    LINE_RESULT(7, 61, 51)                                                     \
    LINE_RESULT(8, 13, 52)                                                     \
    LINE_RESULT(9, 59, 53)                                                     \
    LINE_RESULT(10, 14, 54)                                                    \
    LINE_RESULT(11, 66, 55)                                                    \
    LINE_RESULT(12, 67, 56)                                                    \
    LINE_RESULT(13, 68, 57)                                                    \
    LINE_RESULT(14, 104, 119)                                                  \
    LINE_RESULT(15, 69, 58)                                                    \
    LINE_RESULT(16, 105, 120)                                                  \
    LINE_RESULT(17, 106, 121)                                                  \
    LINE_RESULT(18, 73, 85)                                                    \
    LINE_RESULT(19, 71, 35)                                                    \
    LINE_RESULT(20, 107, 122)                                                  \
    LINE_RESULT(21, 74, 86)                                                    \
    LINE_RESULT(22, 72, 36)                                                    \
    LINE_RESULT(23, 108, 123)                                                  \
    LINE_RESULT(24, 75, 37)                                                    \
    LINE_RESULT(25, 109, 124)                                                  \
    LINE_RESULT(26, 76, 38)                                                    \
    TERMINAL_38400                                                             \
    LINE_RESULT(28, 110, 125)                                                  \
    LINE_RESULT(29, 78, 39)                                                    \
    LINE_RESULT(30, 111, 126)                                                  \
    LINE_RESULT(31, 80, 43)                                                    \
    LINE_RESULT(32, 112, 127)                                                  \
    LINE_RESULT(33, 81, 44)                                                    \
    LINE_RESULT(34, 113, 128)                                                  \
    LINE_RESULT(35, 89, 45)                                                    \
    LINE_RESULT(36, 114, 129)                                                  \
    LINE_RESULT(37, 20, 31)                                                    \
    LINE_RESULT(38, 115, 130)                                                  \
    LINE_RESULT(39, 93, 23)                                                    \
    LINE_RESULT(40, 116, 131)                                                  \
    LINE_RESULT(41, 94, 28)                                                    \
    LINE_RESULT(42, 117, 132)                                                  \
    LINE_RESULT(43, 95, 29)                                                    \
    LINE_RESULT(44, 118, 133)                                                  \
    LINE_RESULT(45, 27, 32)

/* the modem's S registers, ATS options and bit-mapped registers */
extern Uint8 modem_s_registers[80];
extern Uint8 modem_sreg_4_mask, modem_sreg_22;
extern Uint8 modem_reported_tx_rate_code;
extern Uint8 modem_at_speed, modem_at_format;
extern Uint8 modem_bmr_registers[33];
#define Sregisters modem_s_registers
#define S4_MASK modem_sreg_4_mask
#define SS22 modem_sreg_22
#define speed_of_dce modem_reported_tx_rate_code
#define speed_of_AT modem_at_speed
#define format_of_AT modem_at_format
#define BMRregisters modem_bmr_registers
#define SREG(number) (*(Uint8 *)(Sregisters + (number)))
#define BMR(number) (*(volatile Uint8 *)(BMRregisters + (number)))

/* messages.c's tables, in the image's constant data */
extern const char *const modem_coded_messages[134];
extern const Uint32 modem_tci_speed_bps[60];
extern const char modem_bps_format[4];
extern const char modem_bps_suffix[];
#define CodedMessages modem_coded_messages
#define tci_speed_bps modem_tci_speed_bps
#define bps_format modem_bps_format
#define bps_suffix modem_bps_suffix

extern Uint8 modem_dp_get_tx_bit_rate(void);
extern Uint8 modem_dte_speed_restriction(Uint8 speed);
extern char modem_dte_queue_command_byte(Uint8 c);
extern void modem_set_dte_for_message(void);
extern void modem_format_unsigned_radix(Uint32 value, Uint8 base, Uint8 width, char *buffer);
void modem_send_connect_message(void);
void modem_add_bis_secur(char **cursor);
void modem_append_reliable_suffix(char **cursor);
Uint8 modem_get_dte_speed_message(void);
void modem_send_carrier_message(void);
void modem_message_byte_to_dte(unsigned char value);
void modem_parity_adjust(Uint8 *byte);
void modem_send_message(const char *text);
void modem_send_message_current_mode(const char *text);
void modem_send_coded_message(unsigned char code, const char *text);
void modem_send_cr_lf(void);
void modem_send_bps_message(unsigned char speed);
Uint32 modem_tci_speed_to_bps(unsigned char speed);
void modem_send_connect_message(void)
{
    Uint8 code;
    char text[60];
    char number[12];
    char *cursor;
    const char *source;
    Uint8 speed;

    if (!(SS22 & SS22_EXTENDED)) {
        modem_send_coded_message(RESULT_CONNECT, NULL);
        return;
    }
    switch (speed_of_dce) {
    case 0:
        if (SREG(14) & S14_ORIGINATE) {
            code = RESULT_CONNECT_75TX_1200RX;
        } else {
            code = RESULT_CONNECT_1200TX_75RX;
        }
        break;
    case 1:
        code = RESULT_CONNECT;
        break;
#define TERMINAL_38400
#define LINE_RESULT(rate, connection, carrier)                                 \
    case rate:                                                                 \
        code = connection;                                                     \
        break;
        MESSAGE_RATES
#undef LINE_RESULT
#undef TERMINAL_38400
    default:
        code = RESULT_CONNECT;
    }
    if ((BMR(32) & 0x40) || (BMR(10) & BMR10_DIRECT_MODE)) {
        modem_send_coded_message(code, NULL);
        return;
    }
    cursor = text;
    if (!(SREG(24) & S24_W2)) {
        if (SREG(24) & S24_W1) {
            if (BMR(27) & BMR27_LAPM) {
                source = CodedMessages[RESULT_PROTOCOL_V42];
                while (*source != 0) {
                    *cursor++ = *source++;
                }
                modem_add_bis_secur(&cursor);
                *cursor = 0;
                modem_send_coded_message(RESULT_PROTOCOL_V42, text);
            } else if (BMR(29) & BMR29_MNP) {
                source = CodedMessages[RESULT_PROTOCOL_MNP_REL];
                while (*source != 0) {
                    *cursor++ = *source++;
                }
                modem_append_reliable_suffix(&cursor);
                *cursor = 0;
                modem_send_coded_message(RESULT_PROTOCOL_MNP_REL, text);
            } else {
                modem_send_coded_message(RESULT_PROTOCOL_NONE, NULL);
            }
        }
        modem_send_coded_message(modem_get_dte_speed_message(), NULL);
    } else {
        source = CodedMessages[code];
        while (*source != 0) {
            *cursor++ = *source++;
        }
        if (SREG(24) & S24_W1) {
            speed = modem_dp_get_tx_bit_rate();
            if (speed) {
                *cursor++ = '/';
                runtime_sprintf(number, bps_format, (int)modem_tci_speed_to_bps(speed));
                _builtin_strcpy(cursor, number);
                cursor += strlen(number);
            }
        }
        if ((BMR(27) & BMR27_LAPM) || (BMR(29) & BMR29_MNP)) {
            *cursor++ = '/';
            if (BMR(27) & BMR27_LAPM) {
                *cursor++ = 'V';
                *cursor++ = '4';
                *cursor++ = '2';
                modem_add_bis_secur(&cursor);
            } else {
                *cursor++ = 'R';
                *cursor++ = 'E';
                *cursor++ = 'L';
                *cursor++ = ' ';
                modem_append_reliable_suffix(&cursor);
            }
        }
        *cursor = 0;
        modem_send_coded_message(code, text);
    }
}

void modem_add_bis_secur(char **cursor)
{
    if (BMR(29) & BMR29_COMPRESSION) {
        *(*cursor)++ = 'B';
        *(*cursor)++ = 'I';
        *(*cursor)++ = 'S';
    }
}

void modem_append_reliable_suffix(char **cursor)
{
    if (!(BMR(29) & BMR29_V42BIS)) {
        *(*cursor)++ = ' ';
        *(*cursor)++ = SREG(44) + '0';
    }
    if (BMR(29) & BMR29_V42BIS) {
        *(*cursor)++ = ' ';
        *(*cursor)++ = '-';
        *(*cursor)++ = ' ';
        *(*cursor)++ = 'V';
        *(*cursor)++ = '4';
        *(*cursor)++ = '2';
        *(*cursor)++ = 'B';
        *(*cursor)++ = 'I';
        *(*cursor)++ = 'S';
    }
}

Uint8 modem_get_dte_speed_message(void)
{
    Uint8 speed;
    if ((SREG(24) & S24_FIXED_DTE) && !(BMR(10) & BMR10_DIRECT_MODE)) {
        speed = speed_of_AT;
    } else {
        speed = modem_dte_speed_restriction(speed_of_dce);
    }
    switch (speed) {
    case 1:
        break;
#define TERMINAL_38400                                                         \
    case 27:                                                                   \
        return RESULT_CONNECT_38400;
#define LINE_RESULT(rate, connection, carrier)                                 \
    case rate:                                                                 \
        return connection;
        MESSAGE_RATES
#undef LINE_RESULT
#undef TERMINAL_38400
    case 46:
        return RESULT_CONNECT_57600;
    case 47:
        return RESULT_CONNECT_64000;
    case 51:
        return RESULT_CONNECT_115200;
    case 52:
        return RESULT_CONNECT_128000;
    case 53:
        return RESULT_CONNECT_230400;
    case 54:
        return RESULT_CONNECT_460800;
    case 56:
        return RESULT_CONNECT_691200;
    case 59:
        return RESULT_CONNECT_921600;
    default:
        break;
    }
    return RESULT_CONNECT;
}

void modem_send_carrier_message(void)
{
    Uint8 code;
    if (!(SS22 & SS22_EXTENDED) || !(SREG(24) & S24_W1) ||
        (SREG(24) & S24_W2) || (BMR(32) & 0x40) ||
        (BMR(10) & BMR10_DIRECT_MODE)) {
        return;
    }
    switch (speed_of_dce) {
    case 0:
        if (SREG(14) & S14_ORIGINATE) {
            code = RESULT_CARRIER_75TX_1200RX;
        } else {
            code = RESULT_CARRIER_1200TX_75RX;
        }
        break;
    case 1:
        code = RESULT_CARRIER_300;
        break;
#define TERMINAL_38400
#define LINE_RESULT(rate, connection, carrier)                                 \
    case rate:                                                                 \
        code = carrier;                                                        \
        break;
        MESSAGE_RATES
#undef LINE_RESULT
#undef TERMINAL_38400
    default:
        code = RESULT_CARRIER_2400;
        break;
    }
    modem_send_coded_message(code, NULL);
}

void modem_message_byte_to_dte(unsigned char value)
{
    modem_parity_adjust(&value);
    modem_dte_queue_command_byte(value);
}

void modem_parity_adjust(Uint8 *byte)
{
    Uint8 data = *byte;
    Uint8 count = 0;
    if (data & 1) {
        count++;
    }
    if (data & 2) {
        count++;
    }
    if (data & 4) {
        count++;
    }
    if (data & 8) {
        count++;
    }
    if (data & 16) {
        count++;
    }
    if (data & 32) {
        count++;
    }
    if (data & 64) {
        count++;
    }
    if (data & 128) {
        count++;
    }
    count &= 1;
    switch (format_of_AT) {
    case FORMAT_EVEN_PARITY:
        if (count) {
            *byte |= PARITY_BIT;
        }
        break;
    case FORMAT_ODD_PARITY:
        if (!count) {
            *byte |= PARITY_BIT;
        }
        break;
    case FORMAT_MARK_PARITY:
        *byte |= PARITY_BIT;
        break;
    default:
        break;
    }
}

void modem_send_message(const char *text)
{
    modem_set_dte_for_message();
    while (*text) {
        modem_message_byte_to_dte(*text++);
    }
}

void modem_send_message_current_mode(const char *text)
{
    while (*text) {
        modem_message_byte_to_dte(*text++);
    }
}

void modem_send_coded_message(unsigned char code, const char *text)
{
    char number[4];
    Uint8 width;
    if (SREG(14) & S14_QUIET) {
        return;
    }
    if ((SREG(14) & S14_QUIET_ANSWER) &&
        ((BMR(10) & BMR10_ANSWERING) ||
         (!(SREG(14) & S14_ORIGINATE) && (BMR(6) & BMR6_ON_LINE)))) {
        BMR(10) &= ~BMR10_ANSWERING;
        return;
    }
    modem_set_dte_for_message();
    if (!text) {
        text = CodedMessages[code];
    }
    BMR(8) |= BMR8_SENDING_RESULT;
    if (!(SREG(14) & S14_VERBOSE)) {
        width = 1;

        if (code > 9) {
            width = 2;
        } else if (code > 99) {
            width = 3;
        }
        modem_format_unsigned_radix(code, 10, width, number);
        modem_send_message(number);
        modem_message_byte_to_dte(SREG(3));
    } else {
        modem_send_cr_lf();
        while (*text) {
            modem_message_byte_to_dte(*text++);
        }
        modem_send_cr_lf();
    }
    BMR(8) &= ~BMR8_SENDING_RESULT;
}

void modem_send_cr_lf(void)
{
    if (!(SREG(14) & S14_QUIET)) {
        modem_message_byte_to_dte(SREG(3));
        modem_message_byte_to_dte(S4_MASK);
    }
}

void modem_send_bps_message(unsigned char speed)
{
    char number[8];
    runtime_sprintf(number, bps_format, (int)modem_tci_speed_to_bps(speed));
    modem_send_message(number);
    modem_send_message_current_mode(bps_suffix);
}

Uint32 modem_tci_speed_to_bps(unsigned char speed)
{
    if (speed < sizeof(tci_speed_bps)) {
        return tci_speed_bps[speed];
    }
    return 115200;
}
