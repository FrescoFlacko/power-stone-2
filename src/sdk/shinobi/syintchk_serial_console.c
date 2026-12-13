/* @unit 0c2fb6a4-0c2fb924 @fill 00 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;

#define STANDBY_CONTROL (*(volatile Uint8 *)0xffc00004)
#define SCI_CLOCK_STOP 1
#define CLOCK_SETTLE 0x50000
#define BAUD_SETTLE 0x80000
#define INIT_BAUD 40
#define SCI_SCK_HIGH 4
#define SCI_TX_EMPTY 0x80
#define SCI_TX_END 4
#define SCIF_TX_EMPTY 0x20
#define SCIF_TX_END 0x40
#define SCIF_RESET_FIFOS 6
#define SCIF_FIFO_TRIGGER 0x308
#define SCIF_RX_COUNT 0xff
#define BAUD_RESET 0xff
#define SERIAL_TX_RX 0x30

#define CHANNEL_SCIF 0
#define CHANNEL_SCI 1

extern Uint32 syintchk_sci_base;
extern Uint32 syintchk_scif_base;
extern int syintchk_console_channel;

#define SCI8(offset) (*(volatile Uint8 *)(syintchk_sci_base + (offset)))
#define SCIF8(offset) (*(volatile Uint8 *)(syintchk_scif_base + (offset)))
#define SCIF16(offset) (*(volatile Uint16 *)(syintchk_scif_base + (offset)))
#define MODE 0
#define BAUD 4
#define CONTROL 8
#define TX 12
#define STATUS 16
#define RX 20
#define FIFO_CONTROL 24
#define FIFO_COUNT 28
#define SCI_PORT 28
#define SCIF_PORT 32
#define SCIF_LINE_STATUS 36

void syintchk_serial_putchar(char character);

int syintchk_serial_init(void)
{
    volatile int clock_wait;

    STANDBY_CONTROL &= ~SCI_CLOCK_STOP;
    clock_wait = STANDBY_CONTROL;
    for (clock_wait = 0; clock_wait < CLOCK_SETTLE; clock_wait++) {
    }
    if (SCI8(SCI_PORT) & SCI_SCK_HIGH) {
        syintchk_console_channel = CHANNEL_SCIF;
    } else {
        syintchk_console_channel = CHANNEL_SCI;
    }
    switch (syintchk_console_channel) {
    case CHANNEL_SCIF: {
        volatile int baud_wait;

        syintchk_scif_base = 0xffe80000;
        SCIF16(CONTROL) = 0;
        SCIF16(FIFO_CONTROL) = SCIF_RESET_FIFOS;
        SCIF16(CONTROL) = 0;
        SCIF16(MODE) = 0;
        SCIF8(BAUD) = INIT_BAUD;
        for (baud_wait = 0; baud_wait < BAUD_SETTLE; baud_wait++) {
        }
        SCIF16(FIFO_CONTROL) = SCIF_FIFO_TRIGGER;
        SCIF16(CONTROL) = SERIAL_TX_RX;
        break;
    }
    case CHANNEL_SCI:
    default: {
        volatile int baud_wait;

        syintchk_sci_base = 0xffe00000;
        SCI8(CONTROL) = 0;
        SCI8(CONTROL) = 0;
        SCI8(MODE) = 0;
        SCI8(BAUD) = INIT_BAUD;
        for (baud_wait = 0; baud_wait < BAUD_SETTLE; baud_wait++) {
        }
        SCI8(CONTROL) = SERIAL_TX_RX;
        break;
    }
    }
    return syintchk_console_channel;
}

void syintchk_serial_putchar(char character)
{
    Uint8 byte = character;

    switch (syintchk_console_channel) {
    case CHANNEL_SCIF:
        while ((SCIF16(STATUS) & SCIF_TX_EMPTY) != SCIF_TX_EMPTY) {
        }
        SCIF8(TX) = byte;
        SCIF16(STATUS) &= ~SCIF_TX_EMPTY;
        SCIF16(STATUS) &= ~SCIF_TX_END;
        while ((SCIF16(STATUS) & SCIF_TX_END) != SCIF_TX_END) {
        }
        break;
    case CHANNEL_SCI:
        while ((SCI8(STATUS) & SCI_TX_EMPTY) != SCI_TX_EMPTY) {
        }
        SCI8(TX) = byte;
        SCI8(STATUS) &= ~SCI_TX_EMPTY;
        while ((SCI8(STATUS) & SCI_TX_END) != SCI_TX_END) {
        }
        break;
    }
}

/* the SCI path with SCK low stores nothing: the original returns r5 as the
 * caller left it, so that register is spelled as a parameter here */
char syintchk_serial_getchar(int unused, char character)
{

    switch (syintchk_console_channel) {
    case CHANNEL_SCIF:
        while ((SCIF16(FIFO_COUNT) & SCIF_RX_COUNT) == 0) {
        }
        character = SCIF8(RX);
        break;
    case CHANNEL_SCI:
        if ((SCI8(SCI_PORT) & SCI_SCK_HIGH) == SCI_SCK_HIGH) {
            character = '\r';
        }
        break;
    }
    return character;
}

void syintchk_serial_finish(void)
{
    switch (syintchk_console_channel) {
    case CHANNEL_SCIF:
        SCIF16(CONTROL) = 0;
        SCIF16(FIFO_CONTROL) = SCIF_RESET_FIFOS;
        SCIF16(MODE) = 0;
        SCIF8(BAUD) = BAUD_RESET;
        SCIF16(CONTROL) = 0;
        SCIF16(STATUS) = 0;
        SCIF16(FIFO_CONTROL) = 0;
        SCIF16(SCIF_PORT) = 0;
        SCIF16(SCIF_LINE_STATUS) = 0;
        break;
    case CHANNEL_SCI:
    default:
        break;
    }
    STANDBY_CONTROL |= SCI_CLOCK_STOP;
}

void syintchk_serial_print_string(const char *text)
{
    while (*text) {
        syintchk_serial_putchar(*text++);
    }
}

void syintchk_serial_print_hex(unsigned int number)
{
    int shift;
    Uint8 digit;

    for (shift = 28; shift >= 0; shift -= 4) {
        digit = (number >> shift) & 15;
        if (digit >= 10) {
            digit += 'A' - 10;
        } else {
            digit += '0';
        }
        syintchk_serial_putchar(digit);
    }
}
