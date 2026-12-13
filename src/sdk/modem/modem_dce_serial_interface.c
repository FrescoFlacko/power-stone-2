/* @unit 0c2ee708-0c2ef3e4 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
struct dce_frame {
    Uint8 status;
    Uint16 length;
    Uint8 data[280];
    Uint16 breaks[4];
};
struct dce_pump_buffer {
    union {
        Uint32 word;
        Uint8 byte[4];
    } data;
    Uint16 count;
};
extern Uint8 modem_dce_rx_read;
extern Uint8 modem_dce_tx_read;
extern Uint8 modem_dce_rx_write;
extern Uint8 modem_dce_tx_write;
extern struct dce_pump_buffer modem_dce_tx_pump;
extern struct dce_pump_buffer modem_dce_rx_pump;
extern Uint8 modem_dce_drx_break_type;
extern Uint8 modem_dce_crc_length;
extern struct dce_frame modem_dce_rx_buffer[8];
extern struct dce_frame modem_dce_tx_frames[8];
extern Uint32 modem_soft_hdlc_transmit(Uint8 count);
extern void modem_soft_hdlc_receive(Uint32 data, Uint8 length);
extern void modem_init_dce_hdlc(void);
extern void modem_init_dce_sync(Uint8 speed);
extern void modem_sync_receive(void);
extern void modem_async_sync_transmit(void);
extern void modem_dce_set_tx_phase(Uint8 phase);
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
extern void modem_dp_set_sync_mode(Uint8 mode);
extern void sound_device_configure_mode(void);
extern void modem_dp_enable_data_mode(Uint8 mode, Uint8 option, Uint8 speed);
extern void modem_dp_disable_data_mode(void);
extern void modem_dp_enable_tx_irqs(void);
extern char modem_dp_tx_irqs_enabled(void);
extern char modem_dp_get_rx_data_byte(Uint8 *byte);
extern char modem_dp_ready_to_tx_data(void);
extern void modem_dp_tx_data_byte(Uint8 byte);
extern void modem_dp_fill_tx_fifo(void);
extern Uint32 modem_dp_tx_fifo_empty_time(void);
extern void modem_dp_interrupt(void);
extern Uint8 modem_dce_type;
extern Uint8 modem_dce_speed;
extern Uint8 modem_dce_format;
extern Uint8 modem_dce_xon;
extern Uint8 modem_dce_xoff;
extern Uint8 modem_dce_rx_break_type;
struct dce_sync_marker {
    Sint8 frames;
    Uint16 length;
};
extern struct dce_sync_marker modem_dce_rx_sync_marker;
extern Uint8 modem_dce_flwctl;
extern Uint16 modem_tx_dce_buffer_wcnt;
extern Uint8 *modem_tx_dce_buffer_wptr;
extern Uint8 modem_tx_buffer_flag;
extern Uint8 modem_tx_break_flag;
extern Uint32 modem_tx_break_timer;
extern Uint16 modem_rx_dce_buffer_wcnt;
extern Uint8 *modem_rx_dce_buffer_wptr;
extern Uint8 modem_rx_dce_flow;
extern Uint8 modem_rx_dce_flow_flag;
extern Uint8 modem_dce_rx_buffer_available;
extern void modem_data_pump_error(Uint32 code);
extern char modem_target_is_dp_irq_installed(void);
extern Uint32 modem_v14_transmit(Uint8 bits);
extern void modem_v14_receive(Uint32 input, Uint8 bits);
extern void modem_v14_initialize(Uint8 type, Uint8 speed, Uint8 format, Uint8 flow);
extern void modem_async_receive(void);
extern Uint16 modem_first_queue_head;
extern Uint16 modem_first_queue_tail;
extern Uint16 modem_second_queue_head;
extern Uint16 modem_second_queue_tail;
extern Uint32 modem_dce_tx_idle_since;
extern char modem_dce_ignore_async;
extern Uint16 modem_dce_hdlc_errors;
extern Uint8 modem_dce_rx_overrun;
extern Uint8 modem_dce_tx_irq_driven;
unsigned short modem_dce_get_hdlc_errors(void);
void modem_dce_rx_data_done(void);
void modem_dce_set_interface(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow,
                       unsigned char xon, unsigned char xoff, unsigned char rx_break_type);
unsigned short modem_dce_set_tx_data(unsigned char **data);
unsigned char modem_dce_tx_break(unsigned short length, unsigned char queued);
unsigned char modem_dce_tx_buffer_empty(void);
void modem_dce_tx_data_done(unsigned short length);
void modem_dce_mark_rx_state(void);
void modem_dce_get_marked_rx_data(unsigned char **data, unsigned short *length);
void modem_dce_send_next_break_nop(void);
void modem_dce_sync_tx_direct_nop(void);
void modem_dce_sync_rx_direct_nop(void);
void modem_dce_end_of_brk_rx_nop(unsigned short length);
void modem_dce_ignore_rx_async(char ignore);
void modem_dce_open_tx_buffer(void);
void modem_dce_close_tx_buffer(void);
void modem_dce_open_rx_buffer(void);
void modem_dce_close_rx_buffer(void);
void modem_dce_interrupt_handler(void);
void modem_dce_open_stub(void);
void modem_dce_close_stub(void);
void modem_dce_record_overrun(void);
void modem_dce_underrun_stub(void);
unsigned char modem_first_queue_within_threshold(void);
unsigned short modem_first_queue_delta(void);
unsigned short modem_second_queue_delta(void);

extern void modem_async_receive_idle_timeout(void);
extern void modem_tci_dce_break_rx(Uint16);
#define DCE_ASYNC 0
#define DCE_DIRECT_1 1
#define DCE_DIRECT_2 2
#define DCE_LOOPBACK 18
#define DCE_RAW 26
#define DCE_RAW_ASYNC 27
#define HDLC_ABORT 4
#define SHORT_FRAME_BYTES 64
#define DCE_FRAMES 8
#define DCE_FRAME_BREAKS 4
#define DCE_FRAME_DEFER_BREAK 4
#define DCE_FRAME_BAD_CRC 1
#define DCE_FRAME_ABORT 2
#define DCE_FRAME_TOO_LONG 8
#define DCE_FRAME_ERRORS (DCE_FRAME_BAD_CRC | DCE_FRAME_ABORT | DCE_FRAME_TOO_LONG)
#define TCI_SPEED_300 1
#define RX_FRONT modem_dce_rx_buffer[modem_dce_rx_read]

void modem_dce_discard_long_frames(void)
{
    Uint8 slot;
    switch (modem_dce_type) {
    case DCE_RAW:
    case DCE_RAW_ASYNC:
        break;
    default:
        if (modem_tx_dce_buffer_wcnt > SHORT_FRAME_BYTES) {
            modem_dce_set_tx_phase(HDLC_ABORT);
        }
        break;
    }
    /* @hack spelling: slot <= DCE_FRAMES - 1, where slot < DCE_FRAMES
     * would do */
    for (slot = 0; slot <= DCE_FRAMES - 1; slot++) {
        if (modem_dce_tx_frames[slot].length > SHORT_FRAME_BYTES) {
            modem_dce_tx_frames[slot].status = 0;
            modem_dce_tx_frames[slot].length = 0;
        }
    }
}
Uint8 modem_dce_count_tx_frames(void)
{
    return modem_second_queue_delta();
}

/* @hack spelling: i <= DCE_FRAME_BREAKS - 1, where i < DCE_FRAME_BREAKS
 * would do */
#define SHIFT_BREAKS(frame, i)                                                 \
    for ((i) = 1; (i) <= DCE_FRAME_BREAKS - 1; (i)++)                          \
        (frame).breaks[(i) - 1] = (frame).breaks[i];                           \
    (frame).breaks[DCE_FRAME_BREAKS - 1] = 0

unsigned char modem_dce_get_rx_data(Uint8 **data, Uint16 *length)
{
    Uint8 slot;
    Uint8 status;
    switch (modem_dce_type) {
    case DCE_ASYNC:
    case DCE_DIRECT_1:
    case DCE_DIRECT_2:
    case DCE_LOOPBACK:
        if (modem_dce_speed <= TCI_SPEED_300) {
            modem_async_receive_idle_timeout();
        }
        break;
    }
    if (!(RX_FRONT.status & DCE_FRAME_DEFER_BREAK)) {
        while (RX_FRONT.breaks[0]) {
            modem_tci_dce_break_rx(RX_FRONT.breaks[0]);
            SHIFT_BREAKS(RX_FRONT, slot);
        }
    }
    *length = 0;
    /* @hack spelling: each return of 0 inside an if-else, where an early
     * return would do */
    if (modem_first_queue_delta()) {
        *data = RX_FRONT.data;
        *length = RX_FRONT.length;
    } else {
        return 0;
    }
    status = RX_FRONT.status;
    if (!(status & DCE_FRAME_ERRORS)) {
        return 0;
    } else {
        if (modem_dce_type != DCE_RAW) {
            *length = 0;
            modem_dce_rx_data_done();
            modem_dce_hdlc_errors++;
        }
        /* @hack redundant: the chain's tests of 0x10 and 0x20, bits
         * DCE_FRAME_ERRORS leaves out, so neither holds here */
        if (status & DCE_FRAME_BAD_CRC) {
            status = 1;
        } else if (status & DCE_FRAME_ABORT) {
            status = 2;
        } else if (status & DCE_FRAME_TOO_LONG) {
            status = 3;
        } else if (status & 0x10) {
            status = 4;
        } else if (status & 0x20) {
            status = 5;
        }
        return status;
    }
}


unsigned short modem_dce_get_hdlc_errors(void)
{
    Uint16 count;
    if (modem_dce_type != 8 && modem_dce_type != 9) {
        return 0;
    }
    count = modem_dce_hdlc_errors;
    modem_dce_hdlc_errors = 0;
    return count;
}

void modem_dce_rx_data_done(void)
{
    if (modem_first_queue_delta()) {
        modem_dce_rx_buffer[modem_dce_rx_read].status = 0;
        modem_dce_rx_buffer[modem_dce_rx_read].length = 0;
        modem_dce_rx_read = (((modem_dce_rx_read) + 1) & (8 - 1));
        modem_first_queue_tail++;
    }
}

void modem_dce_set_interface(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow,
                       unsigned char xon, unsigned char xoff, unsigned char rx_break_type)
{
    if (type == 0 || type == 27) {
        modem_dce_flwctl = flow;
    } else {
        modem_dce_flwctl = 0;
    }
    modem_dce_drx_break_type = rx_break_type;
    modem_dp_disable_data_mode();
    modem_dce_tx_irq_driven = 0;
    switch (modem_dce_type = type) {
    case 0:
    case 1:
    case 2:
    case 18:
    case 101:
        modem_dce_speed = speed;
        if (speed <= 1) {
            sound_device_configure_mode();
            modem_v14_initialize(type, speed, format, modem_dce_flwctl);
            modem_dce_set_tx_phase(8);
            modem_dp_enable_data_mode(1, 0, speed);
            modem_dce_tx_irq_driven = 1;
        } else {
            modem_dce_rx_pump.count = 0;
            modem_dce_tx_pump.count = sizeof modem_dce_tx_pump.data;
            modem_v14_initialize(type, speed, format, modem_dce_flwctl);
            modem_dp_enable_data_mode(0, 0, speed);
        }
        break;
    case 8:
    case 9:
    case 29:
        modem_dce_hdlc_errors = 0;
        if (type == 8) {
            modem_dce_crc_length = 2;
        } else {
            modem_dce_crc_length = 4;
        }
        modem_dce_tx_pump.count = sizeof modem_dce_tx_pump.data;
        modem_dce_rx_pump.count = 0;
        modem_init_dce_hdlc();
        modem_dp_enable_data_mode(0, 0, speed);
        break;
    case 3:
    case 7:
        break;
    case 12:
        modem_dp_set_sync_mode(0);
        modem_init_dce_sync(speed);
        modem_dp_enable_data_mode(3, 0, speed);
        modem_dce_tx_irq_driven = 1;
        break;
    case 26:
    case 27:
        break;
    default:
        modem_data_pump_error(3100);
        break;
    }
    modem_dce_format = format;
    modem_dce_speed = speed;
    modem_dce_rx_break_type = rx_break_type;
    modem_dce_xon = xon;
    modem_dce_xoff = xoff;
}

unsigned short modem_dce_set_tx_data(unsigned char **data)
{
    if (modem_second_queue_delta() <= 8 - 1) {
        *data = modem_dce_tx_frames[modem_dce_tx_write].data;
        return sizeof modem_dce_tx_frames[modem_dce_tx_write].data;
    }
    return 0;
}

unsigned char modem_dce_tx_break(unsigned short length, unsigned char queued)
{
    Uint8 slot;
    if (!queued) {
        modem_setup_timer(&modem_tx_break_timer, length);
        modem_tx_break_flag = 0;
        return 1;
    }
    for (slot = 0; slot <= 4 - 1; slot++) {
        if (modem_dce_tx_frames[modem_dce_tx_write].breaks[slot] == 0) {
            modem_dce_tx_frames[modem_dce_tx_write].breaks[slot] = length;
            if (modem_second_queue_delta() == 8) {
                modem_dce_tx_frames[modem_dce_tx_write].status |= 4;
            }
            return 1;
        }
    }
    return 0;
}

unsigned char modem_dce_tx_buffer_empty(void)
{
    if (modem_second_queue_delta()) {
        return 0;
    }
    if (modem_timer_expired(modem_dce_tx_idle_since + modem_dp_tx_fifo_empty_time())) {
        return 1;
    }
    return 0;
}

void modem_dce_tx_data_done(unsigned short length)
{
    if (length != 0) {
        modem_dce_tx_frames[modem_dce_tx_write].length = length;
        modem_dce_tx_write = (((modem_dce_tx_write) + 1) & (8 - 1));
        modem_second_queue_head++;
        switch (modem_dce_type) {
        case 26:
        case 27:
            break;
        default:
            if (modem_dce_tx_irq_driven && !modem_dp_tx_irqs_enabled()) {
                modem_dp_enable_tx_irqs();
            }
            break;
        }
    }
}

void modem_dce_mark_rx_state(void)
{
    char installed;
    if (modem_dce_type != 12) {
        return;
    }
    if ((installed = modem_target_is_dp_irq_installed()) != 0) {
        modem_target_install_dp_irq(((void *)0));
    }
    modem_dce_rx_sync_marker.frames = modem_first_queue_delta();
    modem_dce_rx_sync_marker.length = modem_rx_dce_buffer_wcnt;
    if (installed) {
        modem_target_install_dp_irq(modem_dp_interrupt);
    }
}

void modem_dce_get_marked_rx_data(unsigned char **data, unsigned short *length)
{
    if (modem_dce_type != 12 || modem_dce_rx_sync_marker.frames < 0) {
        *length = 0;
        return;
    }
    *data = modem_dce_rx_buffer[modem_dce_rx_read].data;
    if (modem_dce_rx_sync_marker.frames-- == 0) {
        *length = modem_dce_rx_sync_marker.length;
    } else {
        *length = modem_dce_rx_buffer[modem_dce_rx_read].length;
    }
}

void modem_dce_send_next_break_nop(void)
{
}

void modem_dce_sync_tx_direct_nop(void)
{
}

void modem_dce_sync_rx_direct_nop(void)
{
}

void modem_dce_end_of_brk_rx_nop(unsigned short length)
{
}

void modem_dce_ignore_rx_async(char ignore)
{
    modem_dce_ignore_async = ignore;
}

void modem_dce_open_tx_buffer(void)
{
    Uint8 slot;
    switch (modem_dce_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        if ((modem_dce_tx_frames[modem_dce_tx_read].status | 4) == 0) {
            if (modem_dce_tx_frames[modem_dce_tx_read].breaks[0]) {
                modem_tx_buffer_flag = 2;
                modem_tx_break_flag = 1;
                modem_setup_timer(&modem_tx_break_timer, modem_dce_tx_frames[modem_dce_tx_read].breaks[0]);
                for ((slot) = 1; (slot) <= 4 - 1; (slot)++) (modem_dce_tx_frames[modem_dce_tx_read]).breaks[(slot) - 1] = (modem_dce_tx_frames[modem_dce_tx_read]).breaks[slot]; (modem_dce_tx_frames[modem_dce_tx_read]).breaks[4 - 1] = 0;
            }
        } else if (modem_second_queue_delta()) {
            modem_tx_buffer_flag = 1;
            modem_dce_tx_frames[modem_dce_tx_read].status = 0;
            modem_tx_dce_buffer_wptr = modem_dce_tx_frames[modem_dce_tx_read].data;
            modem_tx_dce_buffer_wcnt = modem_dce_tx_frames[modem_dce_tx_read].length;
        } else {
            modem_tx_buffer_flag = 0;
            modem_tx_dce_buffer_wcnt = 0;
        }
        break;
    }
}

void modem_dce_close_tx_buffer(void)
{
    switch (modem_dce_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        modem_dce_tx_frames[modem_dce_tx_read].status = 0;
        modem_dce_tx_frames[modem_dce_tx_read].length = 0;
        modem_dce_tx_read = (((modem_dce_tx_read) + 1) & (8 - 1));
        modem_second_queue_tail++;
        modem_setup_timer(&modem_dce_tx_idle_since, 0);
        break;
    }
}

void modem_dce_open_rx_buffer(void)
{
    switch (modem_dce_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        modem_dce_rx_buffer_available = 0;
        if (modem_dce_ignore_async == 1) {
            switch (modem_dce_type) {
            case 0:
            case 1:
            case 2:
                return;
            }
        }
        switch (modem_dce_type) {
        case 18:
            if (modem_second_queue_delta() < 8) {
                modem_rx_dce_buffer_wcnt = 0;
                modem_rx_dce_buffer_wptr = modem_dce_tx_frames[modem_dce_tx_write].data;
                modem_dce_tx_frames[modem_dce_tx_write].status &= 4;
                modem_dce_rx_buffer_available = 1;
                modem_dce_rx_overrun = 0;
            } else {
                modem_dce_record_overrun();
            }
            break;
        default:
            if (modem_first_queue_delta() < 8) {
                modem_rx_dce_buffer_wcnt = 0;
                modem_rx_dce_buffer_wptr = modem_dce_rx_buffer[modem_dce_rx_write].data;
                modem_dce_rx_buffer[modem_dce_rx_write].status &= 4;
                modem_dce_rx_buffer_available = 1;
                modem_dce_rx_overrun = 0;
            } else {
                modem_dce_record_overrun();
            }
            break;
        }
        break;
    }
}

void modem_dce_close_rx_buffer(void)
{
    switch (modem_dce_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        if (modem_dce_type == 18) {
            modem_dce_tx_frames[modem_dce_tx_write].length = modem_rx_dce_buffer_wcnt;
            modem_rx_dce_buffer_wcnt = 0;
            modem_dce_tx_write = (((modem_dce_tx_write) + 1) & (8 - 1));
            modem_second_queue_head++;
        } else {
            modem_dce_rx_buffer[modem_dce_rx_write].length = modem_rx_dce_buffer_wcnt;
            modem_rx_dce_buffer_wcnt = 0;
            modem_dce_rx_write = (((modem_dce_rx_write) + 1) & (8 - 1));
            modem_first_queue_head++;
        }
        if (modem_dce_flwctl != 0) {
            if (modem_rx_dce_flow == 1) {
                if (modem_first_queue_delta() >= 6) {
                    modem_rx_dce_flow = 0;
                    modem_rx_dce_flow_flag = 1;
                }
            }
        }
        break;
    }
}

void modem_dce_interrupt_handler(void)
{
    register Uint16 budget = 500;
    register Uint16 count;
    switch (modem_dce_type) {
    case 0:
    case 18:
        if (modem_dce_speed <= 1) {
            modem_async_receive();
            modem_async_sync_transmit();
        } else {
            count = modem_dce_rx_pump.count;
            while (modem_dp_get_rx_data_byte(&modem_dce_rx_pump.data.byte[count])) {
                if (budget-- == 0) {
                    modem_data_pump_error(3120);
                    return;
                }
                if (++count == sizeof modem_dce_rx_pump.data) {
                    modem_v14_receive(modem_dce_rx_pump.data.word, 32);
                    count = 0;
                }
            }
            modem_dce_rx_pump.count = count;
            count = modem_dce_tx_pump.count;
            while (modem_dp_ready_to_tx_data()) {
                if (budget-- == 0) {
                    modem_data_pump_error(3140);
                    return;
                }
                if (count == sizeof modem_dce_tx_pump.data) {
                    if (modem_second_queue_delta()) {
                        modem_dce_tx_pump.data.word = modem_v14_transmit(32);
                        count = 0;
                    } else {
                        modem_dp_fill_tx_fifo();
                        break;
                    }
                }
                modem_dp_tx_data_byte(modem_dce_tx_pump.data.byte[count++]);
            }
            modem_dce_tx_pump.count = count;
        }
        break;
    case 8:
    case 9:
    case 29:
        if (modem_dce_speed == 1) {
            while (modem_dp_get_rx_data_byte(modem_dce_rx_pump.data.byte)) {
                if (budget-- == 0) {
                    modem_data_pump_error(3160);
                    return;
                }
                modem_soft_hdlc_receive(modem_dce_rx_pump.data.word, 8);
            }
        } else {
            count = modem_dce_rx_pump.count;
            while (modem_dp_get_rx_data_byte(&modem_dce_rx_pump.data.byte[count])) {
                if (budget-- == 0) {
                    modem_data_pump_error(3180);
                    return;
                }
                if (++count == sizeof modem_dce_rx_pump.data) {
                    modem_soft_hdlc_receive(modem_dce_rx_pump.data.word, 32);
                    count = 0;
                }
            }
            modem_dce_rx_pump.count = count;
        }
        if (modem_dce_speed == 1) {
            while (modem_dp_ready_to_tx_data()) {
                if (budget-- == 0) {
                    modem_data_pump_error(3200);
                    return;
                }
                modem_dce_tx_pump.data.word = modem_soft_hdlc_transmit(8);
                modem_dp_tx_data_byte(modem_dce_tx_pump.data.byte[3]);
            }
        } else {
            count = modem_dce_tx_pump.count;
            while (modem_dp_ready_to_tx_data()) {
                if (budget-- == 0) {
                    modem_data_pump_error(3220);
                    return;
                }
                if (count == sizeof modem_dce_tx_pump.data) {
                    modem_dce_tx_pump.data.word = modem_soft_hdlc_transmit(32);
                    count = 0;
                }
                modem_dp_tx_data_byte(modem_dce_tx_pump.data.byte[count++]);
            }
            modem_dce_tx_pump.count = count;
        }
        break;
    case 12:
        modem_sync_receive();
        modem_async_sync_transmit();
        break;
    }
}

void modem_dce_open_stub(void)
{
}

void modem_dce_close_stub(void)
{
}

void modem_dce_record_overrun(void)
{
    if (!modem_dce_rx_overrun) {
        modem_dce_rx_overrun = 1;
    }
}

void modem_dce_underrun_stub(void)
{
}

unsigned char modem_first_queue_within_threshold(void)
{
    Uint8 low = 0;
    if (modem_first_queue_delta() <= 8 / 2) {
        low = 1;
    }
    return low;
}

unsigned short modem_first_queue_delta(void)
{
    return modem_first_queue_head - modem_first_queue_tail;
}

unsigned short modem_second_queue_delta(void)
{
    return modem_second_queue_head - modem_second_queue_tail;
}
