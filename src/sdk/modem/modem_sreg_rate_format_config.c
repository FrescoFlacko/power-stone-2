/* @unit 0c2cef80-0c2cf040 @fill 00 @shc 5.0r26 -extra=a=400 */
extern const signed char modem_s23_rate_codes[];
extern unsigned char modem_at_speed;
extern unsigned char modem_at_format;
extern unsigned char modem_s_registers[80];
#define SREG(n) (*(unsigned char *)(modem_s_registers + (n)))

void modem_configure_rate_and_format(unsigned char option, unsigned char rate)
{
    unsigned char code;
    modem_at_format = rate;
    modem_at_speed = option;
    SREG(20) = option;
    code = (unsigned char)modem_s23_rate_codes[option];
    if (code == 255) {
        code = 6;
        SREG(39) = SREG(39) & 0xf3;
    } else if (code == 254) {
        code = 6;
        switch (option) {
        case 51: SREG(39) = (SREG(39) & 0xf7) | 4; break;
        case 53: SREG(39) = (SREG(39) & 0xfb) | 8; break;
        case 54: SREG(39) |= 12; break;
        default: SREG(39) &= 0xf3; break;
        }
    } else {
        SREG(39) &= 0xf3;
    }
    code |= SREG(23) & 0xc1;
    if (rate == 13)
        code |= 32;
    else if (rate == 40)
        code |= 48;
    else if (rate != 12)
        code |= 16;
    SREG(23) = code;
}
