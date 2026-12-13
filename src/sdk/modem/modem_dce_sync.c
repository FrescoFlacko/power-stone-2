/* @unit 0c2fae08-0c2fb6a4 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;

#define DCE_FRAMES 8
#define DCE_FRAME_BYTES 280
#define DCE_FRAME_BREAKS 4
#define DCE_FRAME_BAD_CRC 0x01
#define DCE_FRAME_ABORT 0x02
#define DCE_FRAME_TOO_LONG 0x08
#define HDLC_DATA 2
#define HDLC_ABORT 4
#define HDLC_FLAG 5
#define HDLC_FCS 6
#define HDLC_OPEN 7
#define HDLC_IDLE 8
#define FCS16_BYTES 2
#define FCS32_BYTES 4
#define TX_NO_FRAME 0
#define TCI_SPEED_300 1
#define TCI_SPEED_2400 3
#define TCI_SPEED_4800 4
#define TCI_SPEED_7200 5
#define TCI_SPEED_9600 6
#define TCI_SPEED_12000 7
#define TCI_SPEED_14400 8

struct dce_frame {
    Uint8 status;
    Uint16 length;
    Uint8 data[DCE_FRAME_BYTES];
    Uint16 breaks[DCE_FRAME_BREAKS];
};

#define FLAG_OCTET 0x7e
#define STUFF_AFTER 5
#define FLAG_ONES 6
#define ABORT_ONES 7
#define FLAG_HALF 4
#define FCS16_POLYNOMIAL 0x8408
#define FCS32_POLYNOMIAL 0xedb88320UL
#define FCS16_RESIDUE 0xf0b8
#define FCS32_RESIDUE 0xdebb20e3UL
#define FIFO_BUDGET 500
#define SYNC_ERR_RX 5140
#define SYNC_ERR_TX 5160
#define TENTH_SECOND_BYTES(bps) ((bps) / 80)

struct hdlc_stream {
    Uint8 phase;
    Uint8 bits;
    Uint8 ones;
    Uint16 crc16;
    Uint32 crc32;
    Uint32 shift;
};

/* dce_sync.c's own data, defined outside the unit */
extern Uint16 modem_dce_sync_block_size;
extern Uint16 modem_hdlc_crc16_table[256];
extern Uint32 modem_hdlc_crc32_table[256];
extern struct hdlc_stream modem_dce_sync_tx;
extern struct hdlc_stream modem_hdlc_rx_stream;
extern Uint8 modem_hdlc_crc16_ready;
extern Uint8 modem_hdlc_crc32_ready;
extern Uint32 modem_dce_sync_rx_overruns;
#define block_size modem_dce_sync_block_size
#define crc_table modem_hdlc_crc16_table
#define crc32_table modem_hdlc_crc32_table
#define tx modem_dce_sync_tx
#define rx modem_hdlc_rx_stream
#define crc16_ready modem_hdlc_crc16_ready
#define crc32_ready modem_hdlc_crc32_ready
#define rx_overruns modem_dce_sync_rx_overruns

/* the DCE frame rings and the target's buffer cursors */
extern Uint16 modem_dce_inactivity_timer;
extern Uint8 modem_tx_phase;
extern Uint16 modem_tx_dce_buffer_wcnt;
extern Uint8 *modem_tx_dce_buffer_wptr;
extern Uint8 modem_tx_buffer_flag;
extern Uint8 modem_rx_phase;
extern Uint16 modem_rx_dce_buffer_wcnt;
extern Uint8 *modem_rx_dce_buffer_wptr;
extern Uint8 modem_dce_rx_buffer_available;
extern Uint8 modem_dce_rx_write;
extern Uint8 modem_dce_crc_length;
extern struct dce_frame modem_dce_rx_buffer[DCE_FRAMES];
#define DCE_INAC_TIM modem_dce_inactivity_timer
#define tx_phase modem_tx_phase
#define tx_dce_buffer_wcnt modem_tx_dce_buffer_wcnt
#define tx_dce_buffer_wptr modem_tx_dce_buffer_wptr
#define tx_buffer_flag modem_tx_buffer_flag
#define rx_phase modem_rx_phase
#define rx_dce_buffer_wcnt modem_rx_dce_buffer_wcnt
#define rx_dce_buffer_wptr modem_rx_dce_buffer_wptr
#define dce_rx_buffer_available modem_dce_rx_buffer_available
#define dce_rx_write modem_dce_rx_write
#define crc_length modem_dce_crc_length
#define dce_rx_buffer modem_dce_rx_buffer

extern void modem_reset_first_tx_queue(void);
extern void modem_reset_second_tx_queue(void);
extern void modem_dce_open_tx_buffer(void);
extern void modem_dce_close_tx_buffer(void);
extern void modem_dce_open_rx_buffer(void);
extern void modem_dce_close_rx_buffer(void);
extern Uint16 modem_second_queue_delta(void);
extern void modem_dp_enable_tx_irqs(void);
extern void modem_dp_disable_tx_irqs(void);
extern char modem_dp_tx_irqs_enabled(void);
extern char modem_dp_get_rx_data_byte(Uint8 *byte);
extern char modem_dp_ready_to_tx_data(void);
extern void modem_dp_tx_data_byte(Uint8 byte);
extern void modem_data_pump_error(Uint32 code);
#define dce_clr_rx_buff modem_reset_first_tx_queue
#define dce_clr_tx_buff modem_reset_second_tx_queue
#define open_tx_buffer modem_dce_open_tx_buffer
#define close_tx_buffer modem_dce_close_tx_buffer
#define open_rx_buffer modem_dce_open_rx_buffer
#define close_rx_buffer modem_dce_close_rx_buffer
#define dce_transmit_count modem_second_queue_delta
#define dp_enable_tx_irqs modem_dp_enable_tx_irqs
#define dp_disable_tx_irqs modem_dp_disable_tx_irqs
#define dp_tx_irqs_enabled modem_dp_tx_irqs_enabled
#define dp_get_rx_data_byte modem_dp_get_rx_data_byte
#define dp_ready_to_tx_data modem_dp_ready_to_tx_data
#define dp_tx_data_byte modem_dp_tx_data_byte
#define data_pump_error modem_data_pump_error

void modem_make_crc16_table(void);
void modem_make_crc32_table(void);
Uint32 modem_soft_hdlc_transmit(unsigned char count);
void modem_soft_hdlc_receive(unsigned long data, unsigned char length);
void modem_init_dce_hdlc_rx(void);
void modem_init_dce_hdlc_tx(void);
void modem_init_dce_hdlc(void);
void modem_init_dce_sync(unsigned char speed);
void modem_sync_receive(void);
void modem_async_sync_transmit(void);
void modem_dce_set_tx_phase(unsigned char phase);

#define MAKE_TABLE(table, polynomial, ready)                                   \
    if (!(ready)) {                                                            \
        for (i = 0; i <= 255; i++) {                                           \
            data = i;                                                          \
            (table)[i] = 0;                                                    \
            for (bit = 0; bit <= 7; bit++) {                                   \
                low = (table)[i] & 1;                                          \
                (table)[i] >>= 1;                                              \
                if ((data & 1) != low)                                         \
                    (table)[i] ^= (polynomial);                                \
                data >>= 1;                                                    \
            }                                                                  \
        }                                                                      \
        (ready) = 1;                                                           \
    }
void modem_make_crc16_table(void)
{
    Uint16 i;
    Uint16 bit;
    Uint8 data;
    Uint8 low;
    MAKE_TABLE(crc_table, FCS16_POLYNOMIAL, crc16_ready);
}
void modem_make_crc32_table(void)
{
    Uint16 i;
    Uint16 bit;
    Uint8 data;
    Uint8 low;
    MAKE_TABLE(crc32_table, FCS32_POLYNOMIAL, crc32_ready);
}

#define UPDATE_FCS(stream, octet)                                              \
    if (crc_length == FCS16_BYTES) {                                           \
        index = (stream).crc16 ^ (octet);                                      \
        (stream).crc16 >>= 8;                                                  \
        (stream).crc16 ^= crc_table[index];                                    \
    } else {                                                                   \
        index = (stream).crc32 ^ (octet);                                      \
        (stream).crc32 >>= 8;                                                  \
        (stream).crc32 ^= crc32_table[index];                                  \
    }
#define BEGIN_FCS(stream)                                                      \
    (stream).crc16 = 0xffff;                                                   \
    (stream).crc32 = 0xffffffffUL

Uint32 modem_soft_hdlc_transmit(register unsigned char count)
{
    register Uint8 phase = tx.phase;
    register Uint8 bits = tx.bits;
    register Uint8 ones = tx.ones;
    register Uint32 shift = tx.shift;
    register Uint32 result;
    Uint8 index;
    while (count--) {
        result >>= 1;
        if (ones == 0) {
            ones = STUFF_AFTER;
        } else {
            if (shift & 1) {
                ones--;
                result |= 0x80000000UL;
            } else {
                ones = STUFF_AFTER;
            }
            shift >>= 1;
            bits--;
        }
        if (bits) {
            continue;
        }
        switch (phase) {
        case HDLC_DATA:
        next_octet:
            if (tx_dce_buffer_wcnt) {
                shift = *tx_dce_buffer_wptr++;
                tx_dce_buffer_wcnt--;
                bits = 8;
                UPDATE_FCS(tx, shift);
            } else {
                if (crc_length == FCS16_BYTES) {
                    shift = ~tx.crc16;
                    bits = 16;
                } else {
                    shift = ~tx.crc32;
                    bits = 32;
                }
                phase = HDLC_FCS;
            }
            break;
        case HDLC_FCS:
            close_tx_buffer();
            shift = FLAG_OCTET;
            bits = FLAG_HALF;
            phase = HDLC_FLAG;
            break;
        case HDLC_FLAG:
            if (ones != STUFF_AFTER) {
                bits = FLAG_HALF;
                ones = STUFF_AFTER;
                break;
            }
            tx_dce_buffer_wcnt = 0;
            while (dce_transmit_count() && !tx_dce_buffer_wcnt) {
                open_tx_buffer();
                if (!tx_dce_buffer_wcnt) {
                    close_tx_buffer();
                }
            }
            if (tx_dce_buffer_wcnt) {
                BEGIN_FCS(tx);
                phase = HDLC_DATA;
                goto next_octet;
            } else {
                while (count > 8) {
                    result >>= 8;
                    result |= (Uint32)FLAG_OCTET << 24;
                    count -= 8;
                }
                shift = FLAG_OCTET;
                bits = FLAG_HALF;
            }
            break;
        case HDLC_ABORT:
            count = 0;
            result = 0xffffffffUL;
            shift = FLAG_OCTET;
            bits = FLAG_HALF;
            phase = HDLC_FLAG;
            if (tx_buffer_flag != TX_NO_FRAME) {
                close_tx_buffer();
            }
            break;
        }
    }
    tx.phase = phase;
    tx.bits = bits;
    tx.ones = ones;
    tx.shift = shift;
    return result;
}

#define SKIP_FLAGS()                                                           \
    while (count >= 8 && (Uint8)word == FLAG_OCTET) {                          \
        word >>= 8;                                                            \
        count -= 8;                                                            \
    }
void modem_soft_hdlc_receive(unsigned long data, unsigned char length)
{
    register Uint8 count = length;
    register Uint32 word = data;
    register Uint8 phase = rx.phase;
    Uint8 bits = rx.bits;
    register Uint8 ones = rx.ones;
    register Uint32 shift = rx.shift;
    Uint8 index;
    if (phase == HDLC_FLAG) {
        SKIP_FLAGS();
    }
    while (count--) {
        if (word & 1) {
            shift = (shift >> 1) | 0x80;
            ones++;
            bits--;
            if (ones == ABORT_ONES) {
                bits = 0;
                phase = HDLC_ABORT;
            }
        } else {
            if (ones < STUFF_AFTER) {
                shift >>= 1;
                bits--;
            } else if (ones == FLAG_ONES) {
                DCE_INAC_TIM = 0;
                bits = 0;
                phase = HDLC_FLAG;
            }
            ones = 0;
        }
        word >>= 1;
        if (bits) {
            continue;
        }
        switch (phase) {
        case HDLC_DATA:
        store_octet:
            UPDATE_FCS(rx, shift);
            *rx_dce_buffer_wptr++ = shift;
            if (++rx_dce_buffer_wcnt > DCE_FRAME_BYTES - 4) {
                dce_rx_buffer[dce_rx_write].status |= DCE_FRAME_TOO_LONG;
                close_rx_buffer();
                phase = HDLC_IDLE;
            }
            break;
        case HDLC_FLAG:
            phase = HDLC_OPEN;
            if (rx_dce_buffer_wcnt > 0) {
                if (rx_dce_buffer_wcnt <= crc_length ||
                    (crc_length == FCS16_BYTES && rx.crc16 != FCS16_RESIDUE) ||
                    (crc_length == FCS32_BYTES && rx.crc32 != FCS32_RESIDUE)) {
                    dce_rx_buffer[dce_rx_write].status |= DCE_FRAME_BAD_CRC;
                    close_rx_buffer();
                    phase = HDLC_IDLE;
                } else {
                    rx_dce_buffer_wcnt -= crc_length;
                    close_rx_buffer();
                }
            }
            SKIP_FLAGS();
            break;
        case HDLC_OPEN:
            open_rx_buffer();
            if (dce_rx_buffer_available) {
                BEGIN_FCS(rx);
                phase = HDLC_DATA;
                goto store_octet;
            }
            break;
        case HDLC_ABORT:
            if (rx.phase != HDLC_IDLE) {
                open_rx_buffer();
                if (dce_rx_buffer_available) {
                    dce_rx_buffer[dce_rx_write].status |= DCE_FRAME_ABORT;
                    close_rx_buffer();
                }
                rx.phase = HDLC_IDLE;
            }
            phase = HDLC_IDLE;
            ones = 0;
            break;
        case HDLC_IDLE:
            break;
        default:
            break;
        }
        shift = 0;
        bits = 8;
    }
    rx.phase = phase;
    rx.bits = bits;
    rx.ones = ones;
    rx.shift = shift;
}

void modem_init_dce_hdlc_rx(void)
{
    rx_dce_buffer_wcnt = 0;
    rx.shift = 0;
    rx.bits = 8;
    rx.ones = 0;
    rx.phase = HDLC_IDLE;
}
void modem_init_dce_hdlc_tx(void)
{
    tx.phase = HDLC_FLAG;
    tx.bits = FLAG_HALF;
    tx.ones = STUFF_AFTER;
    tx.shift = FLAG_OCTET;
    tx_dce_buffer_wcnt = 0;
}
void modem_init_dce_hdlc(void)
{
    dce_clr_tx_buff();
    dce_clr_rx_buff();
    modem_init_dce_hdlc_rx();
    modem_init_dce_hdlc_tx();
    modem_make_crc32_table();
    modem_make_crc16_table();
}

void modem_init_dce_sync(unsigned char speed)
{
    dce_clr_tx_buff();
    dce_clr_rx_buff();
    tx_phase = HDLC_IDLE;
    rx_phase = HDLC_IDLE;
    switch (speed) {
    case TCI_SPEED_14400:
        block_size = TENTH_SECOND_BYTES(14400);
        break;
    case TCI_SPEED_12000:
        block_size = TENTH_SECOND_BYTES(12000);
        break;
    case TCI_SPEED_9600:
        block_size = TENTH_SECOND_BYTES(9600);
        break;
    case TCI_SPEED_7200:
        block_size = TENTH_SECOND_BYTES(7200);
        break;
    case TCI_SPEED_4800:
        block_size = TENTH_SECOND_BYTES(4800);
        break;
    case TCI_SPEED_2400:
        block_size = TENTH_SECOND_BYTES(2400);
        break;
    case TCI_SPEED_300:
        block_size = 20;
        break;
    default:
        block_size = DCE_FRAME_BYTES;
    }
}

void modem_sync_receive(void)
{
    Uint8 byte;
    register Uint16 budget = FIFO_BUDGET;
    while (dp_get_rx_data_byte(&byte)) {
        if (budget-- == 0) {
            data_pump_error(SYNC_ERR_RX);
            return;
        }
        switch (rx_phase) {
        case HDLC_IDLE:
            open_rx_buffer();
            if (dce_rx_buffer_available == 1) {
                *rx_dce_buffer_wptr++ = byte;
                rx_dce_buffer_wcnt++;
                rx_phase = HDLC_DATA;
            } else {
                rx_overruns++;
            }
            break;
        case HDLC_DATA:
            DCE_INAC_TIM = 0;
            *rx_dce_buffer_wptr++ = byte;
            rx_dce_buffer_wcnt++;
            if (rx_dce_buffer_wcnt == block_size) {
                close_rx_buffer();
                rx_phase = HDLC_IDLE;
            }
            break;
        }
    }
}
void modem_async_sync_transmit(void)
{
    register Uint16 budget = FIFO_BUDGET;
    char done = 0;
    while (!done) {
        if (budget-- == 0) {
            data_pump_error(SYNC_ERR_TX);
            return;
        }
        switch (tx_phase) {
        case HDLC_IDLE:
            if (dce_transmit_count()) {
                open_tx_buffer();
                if (tx_dce_buffer_wcnt) {
                    tx_phase = HDLC_DATA;
                } else {
                    close_tx_buffer();
                }
            } else {
                if (dp_tx_irqs_enabled()) {
                    dp_disable_tx_irqs();
                }
                done = 1;
            }
            break;
        case HDLC_DATA:
            if (dp_ready_to_tx_data()) {
                dp_tx_data_byte(*tx_dce_buffer_wptr++);
                tx_dce_buffer_wcnt--;
                if (!tx_dce_buffer_wcnt) {
                    close_tx_buffer();
                    tx_phase = HDLC_IDLE;
                }
            } else {
                if (!dp_tx_irqs_enabled()) {
                    dp_enable_tx_irqs();
                }
                done = 1;
            }
            break;
        default:
            done = 1;
        }
    }
}
void modem_dce_set_tx_phase(unsigned char phase)
{
    tx.phase = phase;
    tx_phase = phase;
}
