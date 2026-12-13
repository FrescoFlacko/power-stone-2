/* @unit 0c2fa4f4-0c2fae08 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern Uint16 modem_v14_mrblr;
extern void modem_dce_open_tx_buffer(void);
extern void modem_dce_close_tx_buffer(void);
extern void modem_dce_open_rx_buffer(void);
extern void modem_dce_close_rx_buffer(void);
extern Uint16 modem_second_queue_delta(void);
extern Uint8 modem_first_queue_within_threshold(void);
extern void modem_dte_v14_rx_break(void);
extern int modem_dte_v14_get_tx_char(Uint8 *data, Uint8 *control);
extern void modem_dte_v14_put_rx_char(Uint8 c);
extern Uint32 modem_rate_reset_source;
extern Uint16 modem_dce_inactivity_timer;
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
extern char modem_dp_get_rx_data_byte(Uint8 *byte);
extern void modem_dp_interrupt(void);
extern Uint8 modem_dce_xon;
extern Uint8 modem_dce_xoff;
extern Uint8 modem_tx_dce_nstop;
extern Uint8 modem_tx_phase;
extern Uint16 modem_tx_dce_buffer_wcnt;
extern Uint8 *modem_tx_dce_buffer_wptr;
extern Uint8 modem_tx_dce_flow;
extern Uint8 modem_tx_buffer_flag;
extern Uint8 modem_tx_break_flag;
extern Uint32 modem_tx_break_timer;
extern Uint16 modem_rx_dce_buffer_wcnt;
extern Uint8 *modem_rx_dce_buffer_wptr;
extern Uint8 modem_rx_n_stop_bit;
extern Uint8 modem_rx_dce_flow;
extern Uint8 modem_rx_dce_flow_flag;
extern Uint8 modem_rx_break_flag;
extern Uint32 modem_rx_break_timer;
extern Uint16 modem_n_char_tx_since_last_removing;
extern Uint8 modem_number_of_char_between_stop_deletion;
extern Uint8 modem_dce_n_bit_per_char;
extern Uint8 modem_dce_rx_buffer_available;
extern void modem_data_pump_error(Uint32 code);
extern void modem_target_install_dp_irq(void (*handler)(void));
extern char modem_target_is_dp_irq_installed(void);
struct v14_tx_state {
    Uint8 phase;
    Uint8 bits_left;
    Uint8 character;
};
struct v14_rx_state {
    Uint8 phase;
    Uint8 bits_left;
    Uint32 character;
};
extern struct v14_tx_state modem_v14_tx_state;
extern struct v14_rx_state modem_v14_rx;
extern Uint8 modem_v14_line_type;
extern Uint8 modem_v14_flow_mode;
extern Uint8 modem_v14_omit_stop;
extern Uint8 modem_v14_stops_left;
extern Uint8 modem_v14_idle_threshold;
extern void (*modem_v14_open_rx_buffer)(void);
extern void (*modem_v14_close_rx_buffer)(void);
extern void (*modem_v14_open_tx_buffer)(void);
extern void (*modem_v14_close_tx_buffer)(void);
extern Uint8 (*modem_v14_rx_buffer_low)(void);
extern Uint32 modem_v14_last_rx_tick;
unsigned int modem_v14_transmit(register unsigned char bits);
void modem_v14_receive(unsigned int input, register unsigned char bits);
void modem_v14_initialize_tx(void);
void modem_v14_initialize_rx(void);
void modem_v14_initialize(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow);
void modem_async_receive(void);
void modem_async_receive_idle_timeout(void);
void modem_sendv14_dce_break(unsigned short ticks);

unsigned int modem_v14_transmit(register unsigned char bits)
{
    register Uint32 word = 0;
    register Uint8 phase = modem_v14_tx_state.phase;
    register Uint8 remaining = modem_v14_tx_state.bits_left;
    register Uint8 character = modem_v14_tx_state.character;
    while (bits) {
        switch (phase) {
        case 0:
            word = word >> 1;
            --bits;
            remaining = modem_dce_n_bit_per_char;
            phase = 2;
            break;
        case 1:
            if (modem_v14_omit_stop == 0) {
                word = word >> 1;
                word = word | 0x80000000UL;
                --bits;
            } else {
                modem_v14_omit_stop = 0;
                modem_n_char_tx_since_last_removing = 0;
            }
            --modem_v14_stops_left;
            if (modem_v14_stops_left != 0) {
                break;
            }
            modem_v14_stops_left = modem_tx_dce_nstop;
            if (modem_tx_break_flag == 0) {
                phase = 3;
                break;
            }
            switch (modem_v14_line_type) {
            case 22:
            case 23:
            case 24:
            case 25:
                break;
            default:
                if (modem_rx_dce_flow_flag) {
                    if (modem_rx_dce_flow == 0) {
                        character = modem_dce_xoff;
                    } else {
                        character = modem_dce_xon;
                    }
                    modem_rx_dce_flow_flag = 0;
                    phase = 0;
                }
            }
            if (modem_tx_dce_flow == 1 || modem_v14_flow_mode == 0) {
                if (modem_tx_dce_buffer_wcnt) {
                    character = *modem_tx_dce_buffer_wptr++;
                    --modem_tx_dce_buffer_wcnt;
                    ++modem_n_char_tx_since_last_removing;
                    phase = 0;
                    if (modem_v14_line_type == 18) {
                        if (modem_second_queue_delta() >= 3) {
                            if (modem_n_char_tx_since_last_removing >=
                                modem_number_of_char_between_stop_deletion) {
                                modem_v14_omit_stop = 1;
                            }
                        }
                    }
                    break;
                }
                if (((modem_v14_line_type) == 1 || (modem_v14_line_type) == 2)) {
                    if ((char)modem_dte_v14_get_tx_char(&modem_v14_tx_state.character,
                                                           &modem_v14_tx_state.phase)) {
                        phase = modem_v14_tx_state.phase;
                        character = modem_v14_tx_state.character;
                        break;
                    }
                } else {
                    if (modem_tx_buffer_flag == 1) {
                        modem_v14_close_tx_buffer();
                        modem_tx_buffer_flag = 0;
                    }
                    modem_v14_open_tx_buffer();
                    if (modem_tx_buffer_flag == 2) {
                        phase = 3;
                        break;
                        break;
                    } else if (modem_tx_dce_buffer_wcnt) {
                        character = *modem_tx_dce_buffer_wptr++;
                        --modem_tx_dce_buffer_wcnt;
                        phase = 0;
                        break;
                    }
                }
                (word) >>= (bits); (word) = (word) | (0xffffffffUL << (32 - (bits)));
                bits = 0;
            } else if (modem_tx_dce_flow == 0) {
                (word) >>= (bits); (word) = (word) | (0xffffffffUL << (32 - (bits)));
                bits = 0;
            }
            break;
        case 2:
            if (bits >= remaining) {
                word >>= remaining;
                word = word | ((character) << (32 - (remaining)));
                bits -= remaining;
                phase = 1;
            } else {
                word >>= bits;
                word = word | ((character) << (32 - (bits)));
                remaining -= bits;
                character >>= bits;
                bits = 0;
            }
            break;
        case 3:
            word >>= 1;
            --bits;
            if (modem_timer_expired(modem_tx_break_timer)) {
                modem_tx_break_flag = 255;
                phase = 1;
            }
            break;
        }
    }
    modem_v14_tx_state.phase = phase;
    modem_v14_tx_state.bits_left = remaining;
    modem_v14_tx_state.character = character;
    return word;
}

void modem_v14_receive(unsigned int input, register unsigned char bits)
{
    register Uint32 word;
    register Uint8 phase = modem_v14_rx.phase;
    register Uint8 remaining = modem_v14_rx.bits_left;
    register Uint32 character = modem_v14_rx.character;
    register Uint8 skip;
    word = input;
    while (bits) {
        switch (phase) {
        case 8:
            if (!(word & 1)) {
                if (modem_rx_break_flag == 2) {
                    phase = 3;
                } else {
                    modem_dce_inactivity_timer = 0;
                    remaining = modem_dce_n_bit_per_char;
                    character = 0;
                    phase = 2;
                    modem_rx_n_stop_bit = 0;
                    if (!modem_rx_dce_buffer_wcnt) {
                        modem_v14_open_rx_buffer();
                    }
                }
                word = word >> 1;
                --bits;
            } else {
                skip = (Uint8)word == 0xff ? 8 : 1;
                modem_rx_break_flag = 0;
                modem_rx_n_stop_bit += skip;
                if (modem_rx_n_stop_bit >= modem_v14_idle_threshold) {
                    if (!modem_rx_dce_flow && (char)modem_v14_rx_buffer_low()) {
                        modem_rx_dce_flow = 1;
                        modem_rx_dce_flow_flag = 1;
                    }
                    if (((modem_v14_line_type) == 1 || (modem_v14_line_type) == 2)) {
                        modem_dte_v14_rx_break();
                    } else if (modem_rx_dce_buffer_wcnt) {
                        modem_v14_close_rx_buffer();
                    }
                    else {
                    }
                }
                word = word >> skip;
                bits -= skip;
            }
            break;
        case 2:
            if (remaining > bits) {
                character >>= bits;
                character |= word << (modem_dce_n_bit_per_char - bits);
                remaining -= bits;
                bits = 0;
            } else {
                character >>= remaining;
                character |= word << (modem_dce_n_bit_per_char - remaining);
                word >>= remaining;
                character &= 0xff;
                bits -= remaining;
                if (((modem_v14_line_type) == 1 || (modem_v14_line_type) == 2)) {
                    modem_dte_v14_put_rx_char(character);
                    phase = 8;
                    break;
                }
                if (!character) {
                    ++modem_rx_break_flag;
                    modem_rx_break_timer = modem_rate_reset_source;
                } else {
                    modem_rx_break_flag = 0;
                }
                if (modem_dce_rx_buffer_available) {
                    *modem_rx_dce_buffer_wptr++ = character;
                    ++modem_rx_dce_buffer_wcnt;
                }
                switch (modem_v14_line_type) {
                case 22:
                case 23:
                case 24:
                case 25:
                    break;
                default:
                    if (modem_v14_flow_mode != 0 &&
                        (character == modem_dce_xoff || character == modem_dce_xon)) {
                        if (character == modem_dce_xoff) {
                            modem_tx_dce_flow = 0;
                        } else {
                            modem_tx_dce_flow = 1;
                        }
                        if (0) {
                            modem_tx_dce_flow = 0;
                        }
                        if (modem_v14_flow_mode != 4) {
                            if (modem_dce_rx_buffer_available) {
                                --modem_rx_dce_buffer_wptr;
                                --modem_rx_dce_buffer_wcnt;
                            }
                        }
                    }
                    break;
                }
                if (modem_rx_dce_buffer_wcnt >= modem_v14_mrblr) {
                    modem_v14_close_rx_buffer();
                }
                phase = 8;
            }
            break;
        case 3:
            if (word & 1) {
                if ((Uint16)(modem_rate_reset_source - modem_rx_break_timer)) {
                }
                if (modem_rx_dce_buffer_wcnt) {
                    modem_v14_close_rx_buffer();
                }
                modem_rx_break_flag = 0;
                phase = 8;
            }
            word = word >> 1;
            --bits;
        }
    }
    modem_v14_rx.phase = phase;
    modem_v14_rx.bits_left = remaining;
    modem_v14_rx.character = character;
}

void modem_v14_initialize_tx(void)
{
    modem_v14_tx_state.phase = 1;
    modem_tx_phase = 1;
    modem_tx_dce_flow = 1;
    modem_tx_buffer_flag = 0;
    modem_tx_break_flag = 255;
    modem_v14_stops_left = modem_tx_dce_nstop;
    modem_tx_dce_buffer_wcnt = 0;
    modem_n_char_tx_since_last_removing = 0;
    modem_v14_omit_stop = 0;
    modem_v14_tx_state.character = 0xff;
    modem_v14_tx_state.bits_left = 0;
}

void modem_v14_initialize_rx(void)
{
    modem_v14_rx.phase = 8;
    modem_rx_dce_buffer_wcnt = 0;
    modem_rx_dce_flow_flag = 0;
    modem_rx_dce_flow = 1;
    modem_rx_break_flag = 0;
}

void modem_v14_initialize(unsigned char type, unsigned char speed, unsigned char format, unsigned char flow)
{
    modem_v14_line_type = type;
    modem_v14_flow_mode = flow;
    modem_tx_dce_nstop = 1;
    modem_v14_initialize_tx();
    modem_v14_initialize_rx();
    if (format == 8) {
        modem_dce_n_bit_per_char = 7;
    } else {
        modem_dce_n_bit_per_char = 8;
    }
    if (modem_v14_line_type == 2 || modem_v14_line_type == 24) {
        modem_number_of_char_between_stop_deletion = 4;
    } else {
        modem_number_of_char_between_stop_deletion = 8;
    }
    if (speed <= 2) {
        modem_v14_idle_threshold = 11;
    } else if (speed <= 27) {
        modem_v14_idle_threshold = 55;
    } else {
        modem_v14_idle_threshold = 242;
    }
    if (format == 0xfe) {
        modem_v14_mrblr = 280;
    } else if (format == 0xff) {
        modem_tx_dce_nstop = 9;
        switch (speed) {
        case 0:
        case 1:
        case 2:
            modem_v14_mrblr = 6;
            break;
        case 3:
            modem_v14_mrblr = 12;
            break;
        case 4:
            modem_v14_mrblr = 24;
            break;
        case 5:
            modem_v14_mrblr = 36;
            break;
        case 6:
            modem_v14_mrblr = 48;
            break;
        case 7:
            modem_v14_mrblr = 60;
            break;
        case 8:
            modem_v14_mrblr = 72;
            break;
        case 9:
            modem_v14_mrblr = 84;
            break;
        case 10:
            modem_v14_mrblr = 96;
            break;
        case 11:
            modem_v14_mrblr = 108;
            break;
        case 12:
            modem_v14_mrblr = 120;
            break;
        default:
            modem_v14_mrblr = 128;
            break;
        }
    } else {
        modem_v14_mrblr = 128;
    }
    switch (modem_v14_line_type) {
    case 22:
    case 23:
    case 24:
        break;
    default:
        modem_v14_open_rx_buffer = modem_dce_open_rx_buffer;
        modem_v14_close_rx_buffer = modem_dce_close_rx_buffer;
        modem_v14_open_tx_buffer = modem_dce_open_tx_buffer;
        modem_v14_close_tx_buffer = modem_dce_close_tx_buffer;
        modem_v14_rx_buffer_low = modem_first_queue_within_threshold;
        break;
    }
}

void modem_async_receive(void)
{
    register Uint16 budget = 500;
    char done = 0;
    Uint8 character;
    while (!done) {
        if (!budget--) {
            modem_data_pump_error(6100);
            return;
        }
        switch (modem_v14_rx.phase) {
        case 8:
            modem_dce_open_rx_buffer();
            modem_v14_rx.phase = 2;
            break;
        case 2:
            if (modem_dp_get_rx_data_byte(&character)) {
                modem_dce_inactivity_timer = 0;
                if (modem_dce_rx_buffer_available == 1) {
                    *modem_rx_dce_buffer_wptr++ = character;
                    ++modem_rx_dce_buffer_wcnt;
                    modem_setup_timer(&modem_v14_last_rx_tick, 0);
                    if (modem_rx_dce_buffer_wcnt == modem_v14_mrblr) {
                        modem_dce_close_rx_buffer();
                        modem_v14_rx.phase = 8;
                    }
                } else {
                    modem_v14_rx.phase = 8;
                }
            } else {
                done = 1;
            }
            break;
        default:
            done = 1;
        }
    }
}

void modem_async_receive_idle_timeout(void)
{
    char installed;
    goto check_irq;
check_irq:
    if ((installed = modem_target_is_dp_irq_installed()) != 0) {
        modem_target_install_dp_irq(((void *)0));
    }
    if (modem_rx_dce_buffer_wcnt && modem_timer_expired(modem_v14_last_rx_tick + 10)) {
        modem_dce_close_rx_buffer();
        modem_v14_rx.phase = 8;
    }
    if (installed) {
        modem_target_install_dp_irq(modem_dp_interrupt);
    }
}

void modem_sendv14_dce_break(unsigned short ticks)
{
    if (modem_v14_tx_state.phase == 3) {
        return;
    }
    modem_setup_timer(&modem_tx_break_timer, ticks);
    modem_tx_break_flag = 0;
}
