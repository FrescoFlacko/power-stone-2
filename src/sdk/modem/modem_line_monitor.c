/* @unit 0c2fd598-0c2fe504 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef struct {
    unsigned char first;
    unsigned char pad0[9];
    unsigned char control_index;
    unsigned char pad1[34];
} SoundControl;

typedef struct {
    unsigned char pad0[25];
    unsigned char seq[2];
    unsigned char ready[1];
} SoundStatus;

extern Uint8 modem_s_registers[80];
extern Uint8 modem_bmr_registers[33];
#define CONTROL_FLAGS (*(volatile unsigned char *)0x0C8D677F)
#define TRANSFER_MODE (*(unsigned char *)0x0C8D65A0)
#define TRANSFER_BUFFER ((Uint32 *)0x0C8D65B4)

#define MOD_V32BIS 0x40
#define MOD_V34 0x80
#define MOD_K56 0x100
#define MOD_V90 0x200
#define S24_N2 0x08
#define S24_N1 0x10
#define S39_FALL_FORWARD 0x01
#define S39_FALL_BACK 0x02
#define LINE_RETRAIN 6
#define LINE_HANG_UP 8
#define GOOD_LINE_TICKS 6000
#define FALLBACK_WINDOW_TICKS 2000
#define MOST_FALLBACKS 2
#define RETRAIN_WINDOW_TICKS 9000
#define MOST_RETRAINS 3

struct receive_rate {
    Uint32 code;
    Uint32 capability;
};

#define SREG(number) (*(Uint8 *)(modem_s_registers + (number)))

extern Uint8 modem_present_rx_rate, modem_initial_rx_rate, modem_dp_max_rate;
extern Uint8 modem_transfer_timer_pending, modem_transfer_channel;
extern Uint8 modem_transfer_retry_count, modem_transfer_mode;
extern Uint8 modem_retrain_count, modem_o1_cmd_retrain;
extern Uint32 modem_present_modulation, modem_mse_good_timer;
extern Uint32 modem_transfer_timer, modem_rate_reset_source, modem_retrain_window_timer;
extern Uint8 modem_lmon_line_degraded, modem_lmon_carrier_resumed;
extern Uint8 modem_lmon_fast_retrain_next, modem_lmon_fast_retrain_done;
extern Uint8 modem_lmon_v90_fallback_requested, modem_lmon_reduce_retrain_rate;
extern Uint32 modem_lmon_fast_retrain_deadline;
extern const struct receive_rate modem_lmon_v32bis_rates[7];
extern const struct receive_rate modem_lmon_v34_rates[14];
extern const struct receive_rate modem_lmon_v90_rates[22];

#define present_rx_rate modem_present_rx_rate
#define initial_rx_rate modem_initial_rx_rate
#define dp_max_rate modem_dp_max_rate
#define ffwd_suspended modem_transfer_timer_pending
#define wish_rx_rate modem_transfer_channel
#define fb_cntr modem_transfer_retry_count
#define line_monitor_phase modem_transfer_mode
#define v32_v34_ret_cntr modem_retrain_count
#define o1_cmd_retrain modem_o1_cmd_retrain
#define present_modulation modem_present_modulation
#define mse_good_timer modem_mse_good_timer
#define v32_v34_fbw_timer modem_transfer_timer
#define TIM_10MS modem_rate_reset_source
#define v32_v34_retw_timer modem_retrain_window_timer
#define line_degraded modem_lmon_line_degraded
#define carrier_resumed modem_lmon_carrier_resumed
#define fast_retrain_next modem_lmon_fast_retrain_next
#define fast_retrain_done modem_lmon_fast_retrain_done
#define v90_fallback_requested modem_lmon_v90_fallback_requested
#define reduce_retrain_rate modem_lmon_reduce_retrain_rate
#define fast_retrain_deadline modem_lmon_fast_retrain_deadline
#define v32bis_rates modem_lmon_v32bis_rates
#define v34_rates modem_lmon_v34_rates
#define v90_rates modem_lmon_v90_rates

extern Uint32 modem_dp_get_rate_sequence(void);
extern Uint8 modem_lest_get_min_rate(void);
extern Uint8 modem_lest_get_max_rate(void);
extern Uint8 modem_lest_get_min_rx_rate(void);
extern Uint8 modem_lest_get_max_rx_rate(void);
extern char modem_timer_expired(Uint32 timer);
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern void modem_dp_init_v90_fast_retrain(void);
extern void modem_dp_init_retrain(Uint8 min_rate, Uint8 max_rate, Uint8 min_rx_rate, Uint8 max_rx_rate);
extern void modem_dp_init_rate_renegotiation(Uint8 min_rate, Uint8 max_rate);
#define dp_get_rate_sequence modem_dp_get_rate_sequence
#define lestGetMinRate modem_lest_get_min_rate
#define lestGetMaxRate modem_lest_get_max_rate
#define lestGetMinRxRate modem_lest_get_min_rx_rate
#define lestGetMaxRxRate modem_lest_get_max_rx_rate
#define timer_expired modem_timer_expired
#define setup_timer modem_setup_timer
#define dp_init_V90_fast_retrain modem_dp_init_v90_fast_retrain
#define dp_init_retrain modem_dp_init_retrain
#define dp_init_rate_renegotiation modem_dp_init_rate_renegotiation

char modem_lmon_step_receive_rate(unsigned long capabilities, char lower);
Uint32 modem_pack_line_status(unsigned long pump_bits);

#define step_receive_rate modem_lmon_step_receive_rate
#define v32bis_capabilities modem_pack_line_status

extern Uint8 modem_mon_ret_phase, modem_v22bis_retrain_count;
extern Uint8 modem_ffwd_on, modem_remote_init_ret;
extern Uint32 modem_line_monitor_timer, modem_mse_pace_timer;
extern Uint32 modem_wait_timer;
extern Uint8 modem_data_test_phase, modem_reported_tx_rate_code;
extern Uint8 modem_lmon_snr_window[16];
extern Uint8 modem_lmon_snr_win_pnt, modem_lmon_last_win_was_high;
extern Uint16 modem_lmon_error_poll_count;

#define mon_ret_phase modem_mon_ret_phase
#define ret_cntr modem_v22bis_retrain_count
#define ffwd_on modem_ffwd_on
#define remote_init_ret modem_remote_init_ret
#define line_monitor_timer modem_line_monitor_timer
#define mse_pace_timer modem_mse_pace_timer
#define WAIT_TIM modem_wait_timer
#define test_phase modem_data_test_phase
#define speed_of_dce modem_reported_tx_rate_code
#define snr_window modem_lmon_snr_window
#define snr_win_pnt modem_lmon_snr_win_pnt
#define last_win_was_HIGH modem_lmon_last_win_was_high
#define error_poll_count modem_lmon_error_poll_count

#define BMR(number) (*(volatile Uint8 *)(modem_bmr_registers + (number)))
#define BMR6_DATA 0x02
#define BMR6_COMMAND 0x04
#define BMR7_CARRIER_HELD 0x10
#define BMR11_LINE_LOST 0x01
#define S39_LINE_QUALITY 0x80
#define S52_AGGRESSIVITY_2 0x80
#define SNR_SAMPLES 16
#define SNR_HIGH 24
#define SNR_MAXIMUM 48
#define INITIAL_SAMPLE_TICKS 4
#define MONITOR_DELAY_TICKS 300
#define SAMPLE_TICKS 10
#define V22BIS_RETRAIN_TICKS 200
#define V22BIS_RETRAINS 3
#define RETRAIN_REQUEST_TICKS 300
#define V34_RETRAIN_REQUEST_TICKS 2300
#define RETRAIN_TICKS 6000
#define FAST_RETRAIN_TICKS 42000
#define ERROR_SAMPLES 100
#define MOST_FRAME_ERRORS 10
#define CARRIER_LOSS_OFF 0xff
#define MOD_V22BIS 0x10
#define RATE_2400 5
#define TRAIN_PENDING 1
#define TRAIN_CONNECTED 3
#define TRAIN_RENEGOTIATED 4
#define TRAIN_FAILED 5
#define TEST_IDLE 1
#define TCI_SPEED_2400 3

enum line_monitor_phase_id {
    LINE_RESET,
    LINE_SAMPLE_RESET,
    LINE_INITIAL_SAMPLES,
    LINE_MONITORING,
    LINE_COMMAND_RETRAIN,
    LINE_V22BIS_RETRAIN,
    LINE_RESUME = 7
};

extern void modem_dp_get_modulation_type(Uint32 *mask, Uint8 *tx_rate, Uint8 *rx_rate);
extern char modem_dp_carrier_detect(void);
extern unsigned char modem_dp_detect_retrain(void);
extern unsigned char modem_dp_snr_ratio(void);
extern unsigned char modem_dp_monitor_retrain(void);
extern unsigned short modem_dce_get_hdlc_errors(void);
extern void modem_refresh_rate_codes(void);
extern void modem_update_ois(void);
extern void modem_cmd_load_ois(void);
extern void modem_carrier_detected(void);
extern void modem_connect_established(void);
extern void modem_carrier_lost(void);
void modem_dce_ignore_rx_async(int);
#define dp_get_modulation_type modem_dp_get_modulation_type
#define dp_carrier_detect modem_dp_carrier_detect
#define dp_detect_retrain modem_dp_detect_retrain
#define dp_snr_ratio modem_dp_snr_ratio
#define dp_monitor_retrain modem_dp_monitor_retrain
#define dce_get_hdlc_rx_error_cnt modem_dce_get_hdlc_errors
#define dce_ignore_rx_async_data modem_dce_ignore_rx_async
#define update_dce_speed modem_refresh_rate_codes
#define update_OIS modem_update_ois
#define cmd_OIS modem_cmd_load_ois
#define umCarrierDetected modem_carrier_detected
#define modem_connect modem_connect_established
#define carrier_lost modem_carrier_lost

void modem_transfer_timer_poll(void);
void modem_ready_link_reset(void);
char modem_lmon_select_higher_rate(void);
char modem_lmon_select_lower_rate(void);
void modem_update_transfer_retry_timer(void);
void modem_lmon_start_retrain(void);
#define check_carrier_loss modem_transfer_timer_poll
#define discard_async_input modem_ready_link_reset
#define select_higher_rate modem_lmon_select_higher_rate
#define select_lower_rate modem_lmon_select_lower_rate
#define renegotiate_rate modem_update_transfer_retry_timer
#define start_retrain modem_lmon_start_retrain

void modem_line_monitor_step(void)
{
    Uint8 transmit_rate;
    Uint8 receive_rate;
    Uint16 frame_errors;
    Uint16 sample;
    Uint16 total;
    Uint32 timeout_ticks;

    if (!(BMR(6) & (BMR6_DATA | BMR6_COMMAND))) {
        return;
    }
    switch (line_monitor_phase) {
    case LINE_RESET:
        v32_v34_fbw_timer = TIM_10MS;
        fb_cntr = 0;
        ffwd_suspended = 0;
        setup_timer(&fast_retrain_deadline, FAST_RETRAIN_TICKS);
        fast_retrain_next = 0;
        fast_retrain_done = 0;
        v90_fallback_requested = 0;
        reduce_retrain_rate = 1;
        dp_get_modulation_type(&present_modulation, &transmit_rate,
                               &initial_rx_rate);
        /* fall through */
    case LINE_SAMPLE_RESET:
        ffwd_on = 0;
        o1_cmd_retrain = 0;
        carrier_resumed = 0;
        remote_init_ret = 0;
        BMR(7) |= BMR7_CARRIER_HELD;
        line_monitor_phase = LINE_INITIAL_SAMPLES;
        mon_ret_phase = 0;
        setup_timer(&mse_good_timer, 0);
        setup_timer(&mse_pace_timer, INITIAL_SAMPLE_TICKS);
        dp_get_modulation_type(&present_modulation, &transmit_rate,
                               &present_rx_rate);
        snr_win_pnt = 0;
        for (sample = 0; sample < SNR_SAMPLES; sample++) {
            snr_window[sample] = 0;
        }
        last_win_was_HIGH = 0;
        line_degraded = 0;
        error_poll_count = 0;
        dce_get_hdlc_rx_error_cnt();
        break;
    case LINE_INITIAL_SAMPLES:
        if (!timer_expired(mse_good_timer) && fb_cntr < 1) {
            if (timer_expired(mse_pace_timer)) {
                setup_timer(&mse_pace_timer, INITIAL_SAMPLE_TICKS);
                snr_window[snr_win_pnt++] = dp_snr_ratio();
                if (snr_win_pnt == SNR_SAMPLES) {
                    snr_win_pnt = 0;
                    for (sample = 0, total = 0; sample < SNR_SAMPLES;
                         sample++) {
                        total += snr_window[sample];
                    }
                    if (total > SNR_HIGH) {
                        line_degraded = 1;
                        if (select_lower_rate()) {
                            renegotiate_rate();
                        } else {
                            line_degraded = 0;
                        }
                    }
                }
            }
        } else {
            ffwd_on = 0;
            o1_cmd_retrain = 0;
            carrier_resumed = 0;
            remote_init_ret = 0;
            BMR(7) |= BMR7_CARRIER_HELD;
            line_monitor_phase = LINE_MONITORING;
            mon_ret_phase = 0;
            setup_timer(&mse_good_timer, GOOD_LINE_TICKS);
            setup_timer(&mse_pace_timer, MONITOR_DELAY_TICKS);
            dp_get_modulation_type(&present_modulation, &transmit_rate,
                                   &present_rx_rate);
            snr_win_pnt = 0;
            for (sample = 0; sample < SNR_SAMPLES; sample++) {
                snr_window[sample] = 0;
            }
            last_win_was_HIGH = 0;
            line_degraded = 0;
            error_poll_count = 0;
            dce_get_hdlc_rx_error_cnt();
        }
        break;
    case LINE_MONITORING:
        if (dp_carrier_detect()) {
            if (dp_detect_retrain()) {
                if (present_modulation == MOD_V22BIS) {
                    line_monitor_phase = LINE_V22BIS_RETRAIN;
                } else {
                    line_monitor_phase = LINE_RETRAIN;
                }
                remote_init_ret = 1;
            } else {
                if (BMR(11) & BMR11_LINE_LOST) {
                    check_carrier_loss();
                } else {
                    if (timer_expired(WAIT_TIM)) {
                        dce_ignore_rx_async_data(0);
                    }
                    BMR(7) |= BMR7_CARRIER_HELD;
                }
                if (test_phase != TEST_IDLE) {
                    break;
                }
                if (!timer_expired(mse_pace_timer)) {
                    break;
                }
                setup_timer(&mse_pace_timer, SAMPLE_TICKS);
                error_poll_count++;
                if (error_poll_count >= ERROR_SAMPLES) {
                    error_poll_count = 0;
                    line_degraded = 1;
                    frame_errors = dce_get_hdlc_rx_error_cnt();
                    if (frame_errors > MOST_FRAME_ERRORS &&
                        select_lower_rate()) {
                        renegotiate_rate();
                        break;
                    }
                    line_degraded = 0;
                }
                snr_window[snr_win_pnt++] = dp_snr_ratio();
                if (snr_win_pnt == SNR_SAMPLES) {
                    snr_win_pnt = 0;
                    for (sample = 0, total = 0; sample < SNR_SAMPLES;
                         sample++) {
                        total += snr_window[sample];
                    }
                    if (total == 0) {
                        BMR(11) &= ~BMR11_LINE_LOST;
                        last_win_was_HIGH = 0;
                        if ((SREG(39) & S39_LINE_QUALITY) &&
                            select_higher_rate()) {
                            line_monitor_phase = LINE_RETRAIN;
                            dce_ignore_rx_async_data(1);
                            dp_init_rate_renegotiation(0, wish_rx_rate);
                            ffwd_on = 1;
                        }
                    } else if (total < SNR_HIGH) {
                        BMR(11) &= ~BMR11_LINE_LOST;
                        setup_timer(&mse_good_timer, GOOD_LINE_TICKS);
                        last_win_was_HIGH = 0;
                    } else if (speed_of_dce <= TCI_SPEED_2400) {
                        if (total == SNR_MAXIMUM) {
                            BMR(11) |= BMR11_LINE_LOST;
                            discard_async_input();
                        } else if (present_modulation == MOD_V22BIS &&
                                   (SREG(39) & S39_LINE_QUALITY)) {
                            line_monitor_phase = LINE_V22BIS_RETRAIN;
                            dp_init_retrain(RATE_2400, RATE_2400, 0, 0);
                        }
                    } else if (total != SNR_MAXIMUM) {
                        setup_timer(&mse_good_timer, GOOD_LINE_TICKS);
                        if (SREG(52) & S52_AGGRESSIVITY_2) {
                            last_win_was_HIGH = 0;
                            break;
                        } else if (!last_win_was_HIGH) {
                            last_win_was_HIGH = 1;
                        } else if (SREG(39) & S39_LINE_QUALITY) {
                            if (select_lower_rate()) {
                                renegotiate_rate();
                            } else {
                                start_retrain();
                            }
                        }
                    } else {
                        setup_timer(&mse_good_timer, GOOD_LINE_TICKS);
                        if ((SREG(52) & S52_AGGRESSIVITY_2) &&
                            !last_win_was_HIGH) {
                            last_win_was_HIGH = 1;
                        } else if ((SREG(39) & S39_LINE_QUALITY) &&
                                   select_lower_rate()) {
                            renegotiate_rate();
                        } else {
                            start_retrain();
                        }
                    }
                }
            }
        } else {
            check_carrier_loss();
        }
        break;
    case LINE_COMMAND_RETRAIN:
        if (present_modulation == MOD_V22BIS) {
            line_monitor_phase = LINE_V22BIS_RETRAIN;
            dp_init_retrain(RATE_2400, RATE_2400, 0, 0);
        } else {
            line_monitor_phase = LINE_RETRAIN;
            start_retrain();
        }
        o1_cmd_retrain = 1;
        carrier_resumed = 0;
        v32_v34_ret_cntr = 0;
        dce_ignore_rx_async_data(1);
        break;
    case LINE_V22BIS_RETRAIN:
        switch (mon_ret_phase) {
        case 0:
            setup_timer(&line_monitor_timer, V22BIS_RETRAIN_TICKS);
            ret_cntr = V22BIS_RETRAINS;
            mon_ret_phase = 1;
            break;
        case 1:
            if (timer_expired(line_monitor_timer)) {
                if (--ret_cntr == 0) {
                    line_monitor_phase = LINE_HANG_UP;
                } else {
                    setup_timer(&line_monitor_timer, V22BIS_RETRAIN_TICKS);
                    dp_init_retrain(RATE_2400, RATE_2400, 0, 0);
                }
            } else if (dp_monitor_retrain() == TRAIN_CONNECTED) {
                line_monitor_phase = LINE_RESUME;
            }
            break;
        }
        break;
    case LINE_RETRAIN:
        switch (mon_ret_phase) {
        case 0:
            if (present_modulation == MOD_V34 ||
                present_modulation == MOD_V90 ||
                present_modulation == MOD_K56) {
                timeout_ticks = V34_RETRAIN_REQUEST_TICKS;
            } else {
                timeout_ticks = RETRAIN_REQUEST_TICKS;
            }
            setup_timer(&line_monitor_timer, timeout_ticks);
            mon_ret_phase = 1;
            break;
        case 1:
            if (dp_monitor_retrain() == TRAIN_PENDING) {
                if (timer_expired(line_monitor_timer)) {
                    line_monitor_phase = LINE_HANG_UP;
                }
            } else {
                mon_ret_phase = 2;
                setup_timer(&line_monitor_timer, RETRAIN_TICKS);
            }
            break;
        case 2: {
            Uint16 status = dp_monitor_retrain();

            if (status == TRAIN_CONNECTED || status == TRAIN_RENEGOTIATED) {
                line_monitor_phase = LINE_RESUME;
            } else if (timer_expired(line_monitor_timer) ||
                       status == TRAIN_FAILED) {
                line_monitor_phase = LINE_HANG_UP;
            }
            break;
        }
        }
        break;
    case LINE_RESUME:
        update_dce_speed();
        update_OIS();
        cmd_OIS();
        dp_get_modulation_type(&present_modulation, &transmit_rate,
                               &receive_rate);
        if (!ffwd_on || carrier_resumed) {
            setup_timer(&WAIT_TIM, 50);
            if (o1_cmd_retrain || carrier_resumed) {
                umCarrierDetected();
                modem_connect();
                carrier_resumed = 0;
                o1_cmd_retrain = 0;
            }
            if (remote_init_ret == 1 && present_modulation != MOD_V34 &&
                present_modulation != MOD_V90 &&
                present_modulation != MOD_K56) {
                initial_rx_rate = receive_rate;
            }
        } else if (wish_rx_rate != receive_rate) {
            ffwd_suspended = 1;
        }
        line_monitor_phase = LINE_SAMPLE_RESET;
        break;
    case LINE_HANG_UP:
        if (SREG(10) != CARRIER_LOSS_OFF) {
            carrier_lost();
        } else {
            dce_ignore_rx_async_data(1);
            if (dp_carrier_detect()) {
                line_monitor_phase = LINE_SAMPLE_RESET;
            }
        }
        break;
    }
}

void modem_reset_first_tx_queue(void);
void modem_dce_ignore_rx_async(int);
void modem_ready_link_reset(void);

void modem_transfer_timer_poll(void)
{
    SoundControl *s;
    modem_ready_link_reset();
    s = (SoundControl *)modem_s_registers;
    if (CONTROL_FLAGS & 16) {
        CONTROL_FLAGS &= 0xef;
        modem_setup_timer(TRANSFER_BUFFER, s->control_index * 10);
        return;
    }
    if (s->control_index != 0xff &&
        (signed char)modem_timer_expired(*TRANSFER_BUFFER) != 0) {
        s++;
        s->first = 0;
        TRANSFER_MODE = 8;
    }
}

void modem_ready_link_reset(void)
{
    volatile SoundStatus *st = (volatile SoundStatus *)modem_bmr_registers;
    if ((st->ready[0] & 128) == 0 &&
        (st->seq[0] & 32) == 0) {
        modem_dce_ignore_rx_async(1);
        modem_reset_first_tx_queue();
    }
}

char modem_lmon_select_higher_rate(void)
{
    if ((SREG(39) & S39_FALL_FORWARD) && present_rx_rate < initial_rx_rate &&
        present_rx_rate < dp_max_rate && ffwd_suspended != 1) {
        if (!step_receive_rate(dp_get_rate_sequence(), 0)) {
            return 0;
        }
        if (present_modulation == MOD_V34 && wish_rx_rate &&
            wish_rx_rate > lestGetMaxRxRate()) {
            return 0;
        } else if (present_modulation == MOD_V32BIS && wish_rx_rate &&
                   wish_rx_rate > lestGetMaxRate()) {
            return 0;
        }
        if (timer_expired(mse_good_timer) || carrier_resumed) {
            setup_timer(&mse_good_timer, GOOD_LINE_TICKS);
            return 1;
        }
    }
    return 0;
}

char modem_lmon_select_lower_rate(void)
{
    char rate_change_enabled;
    Uint32 capabilities;
    Uint32 modulation;

    if ((SREG(24) & S24_N1) || (SREG(24) & S24_N2)) {
        rate_change_enabled = 1;
    } else {
        rate_change_enabled = 0;
    }
    if (!((SREG(39) & S39_FALL_BACK) && rate_change_enabled) &&
        !line_degraded) {
        return 0;
    }
    if (fb_cntr >= MOST_FALLBACKS && !timer_expired(v32_v34_fbw_timer)) {
        return 0;
    }
    if (SREG(15) && present_modulation == MOD_V90 && !fast_retrain_done) {
        v90_fallback_requested = 1;
        if (v32_v34_fbw_timer <= TIM_10MS) {
            setup_timer(&v32_v34_fbw_timer, FALLBACK_WINDOW_TICKS);
            fb_cntr = 1;
        } else {
            fb_cntr++;
        }
        return 0;
    } else {
        fast_retrain_done = 0;
    }
    modulation = present_modulation;
    if (modulation != MOD_V32BIS && modulation != MOD_V34 &&
        modulation != MOD_K56 && modulation != MOD_V90) {
        return 0;
    }
    capabilities = dp_get_rate_sequence();
    if (present_modulation == MOD_K56) {
        switch (present_rx_rate) {
        case 56: wish_rx_rate = 54; break;
        case 54: wish_rx_rate = 52; break;
        case 52: wish_rx_rate = 50; break;
        case 50: wish_rx_rate = 48; break;
        case 48: wish_rx_rate = 46; break;
        case 46: wish_rx_rate = 44; break;
        case 44: wish_rx_rate = 42; break;
        case 42: wish_rx_rate = 40; break;
        case 40: wish_rx_rate = 37; break;
        case 37: wish_rx_rate = 35; break;
        case 35: wish_rx_rate = 33; break;
        case 33: wish_rx_rate = 30; break;
        default:
            return 0;
        }
    } else if (!step_receive_rate(capabilities, 1)) {
        return 0;
    }
    if ((present_modulation == MOD_V34 || present_modulation == MOD_K56 ||
         present_modulation == MOD_V90) &&
        wish_rx_rate < lestGetMinRxRate()) {
        return 0;
    } else if (present_modulation == MOD_V32BIS &&
               wish_rx_rate < lestGetMinRate()) {
        return 0;
    }
    return 1;
}

char modem_lmon_step_receive_rate(unsigned long capabilities, char lower)
{
    Uint32 candidate;
    const struct receive_rate *rates;
    Uint8 count;
    Uint8 index;

    candidate = 0;
    switch (present_modulation) {
    case MOD_V32BIS:
        rates = v32bis_rates;
        count = sizeof(v32bis_rates) / sizeof(v32bis_rates[0]);
        capabilities = v32bis_capabilities(capabilities);
        break;
    case MOD_V34:
        rates = v34_rates;
        count = sizeof(v34_rates) / sizeof(v34_rates[0]);
        break;
    case MOD_V90:
        rates = v90_rates;
        count = sizeof(v90_rates) / sizeof(v90_rates[0]);
        break;
    default:
        return 0;
        break;
    }
    for (index = 0; index < count; index++) {
        if (present_rx_rate == rates[index].code) {
            candidate = rates[index].capability;
            break;
        }
    }
    if (count == index) {
        return 0;
    }
    if (lower) {
        while (candidate && !((candidate >>= 1) & capabilities)) {
        }
    } else {
        candidate = (candidate << 1) & capabilities;
    }
    if (!candidate) {
        return 0;
    }
    for (index = 0; index < count; index++) {
        if (candidate == rates[index].capability) {
            wish_rx_rate = rates[index].code;
            break;
        }
    }
    if (count == index) {
        return 0;
    }
    return 1;
}

Uint32 modem_pack_line_status(unsigned long pump_bits)
{
    Uint32 rates;

    rates = 0;
    if (pump_bits & 0x20) {
        rates = 1;
    }
    if (pump_bits & 0x200) {
        rates |= 2;
    }
    if (pump_bits & 0x40) {
        rates |= 4;
    }
    if (pump_bits & 0x400) {
        rates |= 8;
    }
    if (pump_bits & 0x1000) {
        rates |= 0x10;
    }
    if (pump_bits & 0x2000) {
        rates |= 0x20;
    }
    if (pump_bits & 0x4000) {
        rates |= 0x40;
    }
    return rates;
}

void modem_update_transfer_retry_timer(void)
{
    line_monitor_phase = LINE_RETRAIN;
    dp_init_rate_renegotiation(0, wish_rx_rate);
    if (v32_v34_fbw_timer <= TIM_10MS) {
        setup_timer(&v32_v34_fbw_timer, FALLBACK_WINDOW_TICKS);
        fb_cntr = 1;
    } else {
        fb_cntr++;
    }
    ffwd_suspended = 0;
}

void modem_lmon_start_retrain(void)
{
    Uint8 rate;

    if (v90_fallback_requested) {
        fast_retrain_done = 1;
        dp_init_V90_fast_retrain();
    }
    fb_cntr = 0;
    setup_timer(&v32_v34_fbw_timer, 0);
    if (present_modulation == MOD_V90 && !o1_cmd_retrain &&
        !timer_expired(fast_retrain_deadline)) {
        line_monitor_phase = LINE_RETRAIN;
        if (v32_v34_ret_cntr == MOST_RETRAINS &&
            !timer_expired(v32_v34_retw_timer)) {
            line_monitor_phase = LINE_HANG_UP;
            return;
        }
        if (fast_retrain_next) {
            fast_retrain_next = 0;
            if (!reduce_retrain_rate) {
                reduce_retrain_rate = 1;
                if (step_receive_rate(dp_get_rate_sequence(), 1)) {
                    rate = wish_rx_rate;
                } else {
                    rate = present_rx_rate;
                }
            } else {
                reduce_retrain_rate = 0;
                rate = initial_rx_rate;
            }
            dp_init_retrain(lestGetMinRate(), lestGetMaxRate(),
                            lestGetMinRxRate(), rate);
        } else {
            fast_retrain_next = 1;
            dp_init_V90_fast_retrain();
            return;
        }
        if (timer_expired(v32_v34_retw_timer)) {
            setup_timer(&v32_v34_retw_timer, RETRAIN_WINDOW_TICKS);
            v32_v34_ret_cntr = 1;
        } else {
            v32_v34_ret_cntr++;
        }
    } else if (v32_v34_ret_cntr == MOST_RETRAINS &&
               !timer_expired(v32_v34_retw_timer)) {
        line_monitor_phase = LINE_HANG_UP;
        return;
    } else {
        line_monitor_phase = LINE_RETRAIN;
        if ((SREG(24) & S24_N1) || (SREG(24) & S24_N2)) {
            if (present_modulation == MOD_V34 ||
                present_modulation == MOD_V90 ||
                present_modulation == MOD_K56) {
                dp_init_retrain(lestGetMinRate(), lestGetMaxRate(),
                                lestGetMinRxRate(), initial_rx_rate);
            } else {
                dp_init_retrain(lestGetMinRate(), initial_rx_rate, 0, 0);
            }
        } else {
            dp_init_retrain(present_rx_rate, present_rx_rate, present_rx_rate,
                            present_rx_rate);
        }
        if (timer_expired(v32_v34_retw_timer)) {
            setup_timer(&v32_v34_retw_timer, RETRAIN_WINDOW_TICKS);
            v32_v34_ret_cntr = 1;
        } else {
            v32_v34_ret_cntr++;
        }
    }
}
