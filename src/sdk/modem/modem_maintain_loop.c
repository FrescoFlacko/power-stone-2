/* @unit 0c2f9af8-0c2fa4c4 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;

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

enum ring_state {
    RING_IDLE = 0,
    RING_FIRST_PULSE = 1,
    RING_SHORT_PULSE = 2,
    RING_COUNT = 3,
    RING_AUTO_ANSWER = 4,
    RING_ANSWER = 5,
    RING_GAP = 7,
    RING_SECOND_PULSE = 8
};
enum {
    SHORT_RING_PULSE = 30,
    SHORT_RING_GAP = 200,
    LEASE_LINE_DELAY = 300,
    RING_COUNT_TIMEOUT = 800
};
enum {
    MAINTAIN_IDLE = 0,
    MAINTAIN_DIAL = 1,
    MAINTAIN_ESTABLISH = 2,
    MAINTAIN_WAIT_CONNECT = 3,
    MAINTAIN_ONLINE = 4,
    MAINTAIN_DRAIN = 6,
    MAINTAIN_CLEAR_DOWN = 8
};

#define DIAL_PENDING 0
#define DIAL_DONE 1
#define DIAL_COMMAND 2
#define BL_EVENT_DTR_OFF 0x02
#define ECDC_RESPONSE_CONNECTED 5
#define ECDC_RESPONSE_RESET 6
#define HALT_NOW 2
#define SHORT_RING_PULSES 0x0200
#define BMR6_ON_LINE 0x08
#define BMR6_RUNNING_COMMAND 0x40
#define BMR7_COMMAND_LINE 0x01
#define BMR7_HOST_BYTE 0x08
#define BMR7_LINK_LOST 0x80
#define BMR9_OFF_HOOK 0x80
#define BMR10_ANSWERING 0x40
#define BMR11_LEASED_LINE 0x10
#define BMR11_LEASE_TIMER 0x20
#define BMR16_RESUME_LINE 0x01
#define BMR16_CONNECT_DUE 0x40
#define BMR31_NO_ANSWER 0x01
#define BMR32_ANSWER 0x20
#define STATUS_INACTIVE 0x08
#define S14_ORIGINATE 0x80
#define S21_D 0x18
#define S21_D2 0x10
#define S27_LEASED_LINE 0x04
#define S45_INACTIVE 4
#define RESULT_OK 0
#define RESULT_RING 2
#define RESULT_NO_CARRIER 3
#define AT_OK 1
#define LINE_RESET 0
#define LINE_MONITORING 3
#define ESTAB_BEGIN 0
#define TEST_RESET 0

extern Uint8 modem_s_registers[80];
extern Uint8 modem_bmr_registers[33];
#define SREG(number) (*(Uint8 *)(modem_s_registers + (number)))
#define BMR(number) (*(volatile Uint8 *)(modem_bmr_registers + (number)))

extern struct country_st *modem_current_country;
extern Uint8 modem_maintain_idle_polls;
extern Uint8 modem_maintain_phase, modem_data_test_phase, modem_transfer_mode, modem_dial_phase;
extern Uint8 modem_line_estab_phase, modem_ring_monitor_phase, modem_logon_phase, modem_ties_phase;
extern char modem_carrier_off;
extern Uint8 modem_cmd_response_buffer[8], modem_cmd_parameter_buffer[30];
extern Uint8 modem_status_bits, modem_status_saved_byte, modem_sreg_41;
extern Uint16 modem_cmd_buf_pos;
extern Uint32 modem_off_hook_timer, modem_wait_timer, modem_ring_timer, modem_lease_line_timer;
extern Uint32 modem_maintain_reset_timer;
extern Uint32 modem_ring_gap_deadline, modem_ring_high_deadline, modem_short_pulse_deadline;
extern Uint8 modem_previous_auto_answer;

#define cur_cnt modem_current_country
#define idle_polls modem_maintain_idle_polls
#define maintain_phase modem_maintain_phase
#define test_phase modem_data_test_phase
#define line_monitor_phase modem_transfer_mode
#define dial_phase modem_dial_phase
#define line_estab_phase modem_line_estab_phase
#define ring_monitor_phase modem_ring_monitor_phase
#define logon_phase modem_logon_phase
#define ties_phase modem_ties_phase
#define carrier_off modem_carrier_off
#define cmd_response_buffer modem_cmd_response_buffer
#define cmd_parameter_buffer modem_cmd_parameter_buffer
#define STATUS_BITS modem_status_bits
#define at_com_result modem_status_saved_byte
#define SS41 modem_sreg_41
#define CMD_B_PT modem_cmd_buf_pos
#define OFF_HOOK_TIM modem_off_hook_timer
#define WAIT_TIM modem_wait_timer
#define ring_timer modem_ring_timer
#define lease_line_timer modem_lease_line_timer
#define ring_gap_deadline modem_ring_gap_deadline
#define ring_high_deadline modem_ring_high_deadline
#define short_pulse_deadline modem_short_pulse_deadline
#define previous_auto_answer modem_previous_auto_answer

extern void modem_dp_set_ring_periods(Uint8 on, Uint8 off);
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 timer);
extern void modem_dp_analyzer(void);
extern void modem_blacklist_update_clock(void);
extern void modem_send_coded_message(Uint8 code, const char *text);
extern void modem_set_command_mode(void);
extern void modem_release_active_link(void);
extern Uint8 modem_dtr_monitor(void);
extern Uint8 modem_dialing_3(void);
extern void modem_dialing_error(Uint8 result);
extern void modem_blacklist_handle_event(Uint8 event);
extern void modem_line_estab(void);
extern char modem_target_get_td(void);
extern void modem_cmd_halt(void);
extern void modem_dte_finish_rx_data(void);
extern void modem_line_monitor_step(void);
extern void modem_dp_start_sending_clear_down(void);
extern char modem_dp_is_clear_down_sent(void);
extern void modem_at_h0_common_section(void);
extern void modem_dte_generate_irq(Uint32 irq);
extern void modem_at_commands(void);
extern void modem_redial_monitor(void);
extern void modem_data_test_manager(void);
extern void modem_force_h0_cmd(void);
extern void modem_rts_monitor(void);
extern void modem_escape_seq_monitor(void);
extern void modem_connect_established(void);
extern void modem_dce_ignore_rx_async(Uint8 ignore);
extern void modem_dte_set_ri(Uint8 on);
extern char modem_dte_test_dtr_low(void);
extern void modem_force_a_cmd(void);
extern void modem_force_d_cmd(void);
extern char modem_dp_test_ring(void);

#define dp_set_ring_periods modem_dp_set_ring_periods
#define setup_timer modem_setup_timer
#define timer_expired modem_timer_expired
#define dp_analyzer modem_dp_analyzer
#define send_coded_message modem_send_coded_message
#define set_command_mode modem_set_command_mode
#define go_off_line modem_release_active_link
#define dtr_monitor modem_dtr_monitor
#define dialing modem_dialing_3
#define dialing_error modem_dialing_error
#define BL_Condition modem_blacklist_handle_event
#define line_estab modem_line_estab
#define target_get_TD modem_target_get_td
#define cmd_HALT modem_cmd_halt
#define vxd_dte_rx_data_done modem_dte_finish_rx_data
#define line_monitor modem_line_monitor_step
#define dp_start_sending_clear_down modem_dp_start_sending_clear_down
#define dp_is_clear_down_sent modem_dp_is_clear_down_sent
#define H0_common_section modem_at_h0_common_section
#define GenerateIRQ modem_dte_generate_irq
#define at_commands modem_at_commands
#define redial_monitor modem_redial_monitor
#define data_test_manager modem_data_test_manager
#define force_h0_cmd modem_force_h0_cmd
#define rts_monitor modem_rts_monitor
#define escape_seq_monitor modem_escape_seq_monitor
#define modem_connect modem_connect_established
#define dce_ignore_rx_async_data modem_dce_ignore_rx_async
#define vxd_dte_set_ri modem_dte_set_ri
#define vxd_dte_get_dtr modem_dte_test_dtr_low
#define force_a_cmd modem_force_a_cmd
#define force_d_cmd modem_force_d_cmd
#define dp_test_ring modem_dp_test_ring

void modem_off_line_maintain(void);
void modem_on_line_maintain(void);
void modem_ring_monitor(void);
char modem_get_ring_state(void);
void modem_lease_line_monitor(void);
void modem_poll_status_transitions(void);
#define off_line_maintain modem_off_line_maintain
#define on_line_maintain modem_on_line_maintain
#define ring_monitor modem_ring_monitor
#define get_ring_state modem_get_ring_state
#define lease_line_monitor modem_lease_line_monitor
#define dte_tests_monitor modem_poll_status_transitions

void modem_maintain(unsigned char run)
{
    Uint8 result;

    if (!run) {
        idle_polls = 0;
        maintain_phase = MAINTAIN_IDLE;
        test_phase = TEST_RESET;
        line_monitor_phase = LINE_RESET;
        dial_phase = 0;
        line_estab_phase = ESTAB_BEGIN;
        ring_monitor_phase = RING_IDLE;
        logon_phase = 0;
        ties_phase = 0;
        dp_set_ring_periods(cur_cnt->ring_on, cur_cnt->ring_off);
        setup_timer(&modem_maintain_reset_timer, 100);
        return;
    }
    dp_analyzer();
    modem_blacklist_update_clock();
    switch (maintain_phase) {
    case MAINTAIN_IDLE:
        off_line_maintain();
        carrier_off = 0;
        break;
    case MAINTAIN_DIAL:
        if (dtr_monitor() != 0) {
            maintain_phase = MAINTAIN_IDLE;
            BL_Condition(BL_EVENT_DTR_OFF);
            break;
        }
        result = dialing();
        if (result == DIAL_DONE) {
            maintain_phase = MAINTAIN_ESTABLISH;
        } else if (result == DIAL_COMMAND) {
            modem_maintain(0);
        } else if (result != DIAL_PENDING) {
            go_off_line();
            CMD_B_PT = 0;
            BMR(7) &= ~BMR7_COMMAND_LINE;
            dialing_error(result);
            set_command_mode();
        }
        if (result != DIAL_PENDING) {
        }
        break;
    case MAINTAIN_ESTABLISH:
        if (dtr_monitor()) {
            BMR(6) &= 0xf0;
            maintain_phase = MAINTAIN_IDLE;
            if (SREG(14) & S14_ORIGINATE) {
                BL_Condition(BL_EVENT_DTR_OFF);
            }
        } else {
            line_estab();
        }
        break;
    case MAINTAIN_WAIT_CONNECT:
        on_line_maintain();
        if (cmd_response_buffer[0] == ECDC_RESPONSE_CONNECTED) {
            BMR(16) |= BMR16_CONNECT_DUE;
            setup_timer(&WAIT_TIM, 0);
            maintain_phase = MAINTAIN_ONLINE;
        }
        if (!target_get_TD() ||
            ((BMR(7) & BMR7_HOST_BYTE) && !(BMR(11) & BMR11_LEASED_LINE) &&
             ((SREG(14) & S14_ORIGINATE) || !(SREG(31) & 8))) ||
            cmd_response_buffer[0] == ECDC_RESPONSE_RESET) {
            go_off_line();
            cmd_parameter_buffer[0] = HALT_NOW;
            cmd_HALT();
            send_coded_message(RESULT_NO_CARRIER, 0);
            set_command_mode();
        }
        break;
    case MAINTAIN_ONLINE:
        if (!(BMR(6) & BMR6_ON_LINE)) {
            go_off_line();
            cmd_parameter_buffer[0] = HALT_NOW;
            cmd_HALT();
            set_command_mode();
            return;
        }
        if (BMR(10) & 4) {
            vxd_dte_rx_data_done();
        }
        on_line_maintain();
        break;
    case MAINTAIN_DRAIN:
        if (!carrier_off) {
            line_monitor();
        }
        if (cmd_response_buffer[0] == ECDC_RESPONSE_RESET) {
            if (carrier_off == 1 || cmd_response_buffer[1] == 1) {
                if (!(SREG(14) & S14_ORIGINATE)) {
                    BMR(10) |= BMR10_ANSWERING;
                }
                go_off_line();
                send_coded_message(RESULT_NO_CARRIER, 0);
                set_command_mode();
                BMR(7) &= ~BMR7_COMMAND_LINE;
                BMR(6) &= ~BMR6_RUNNING_COMMAND;
                CMD_B_PT = 0;
            } else {
                dp_start_sending_clear_down();
                maintain_phase = MAINTAIN_CLEAR_DOWN;
            }
        }
        break;
    case MAINTAIN_CLEAR_DOWN:
        if (dp_is_clear_down_sent()) {
            H0_common_section();
            if (at_com_result == AT_OK) {
                send_coded_message(RESULT_OK, 0);
                set_command_mode();
                BMR(7) &= ~BMR7_COMMAND_LINE;
                BMR(6) &= ~BMR6_RUNNING_COMMAND;
                CMD_B_PT = 0;
            } else {
                BMR(16) |= BMR16_RESUME_LINE;
            }
        }
    }

    if (maintain_phase == MAINTAIN_IDLE && !(BMR(7) & BMR7_COMMAND_LINE)) {
        if (++idle_polls == 2) {
            GenerateIRQ(0x2000);
            idle_polls = 0;
        }
    } else {
        idle_polls = 0;
    }
}

void modem_off_line_maintain(void)
{
    at_commands();
    dtr_monitor();
    dte_tests_monitor();
    ring_monitor();
    redial_monitor();
    lease_line_monitor();
    data_test_manager();
}

void modem_on_line_maintain(void)
{
    if (BMR(6) & BMR6_ON_LINE) {
        if (STATUS_BITS & STATUS_INACTIVE) {
            SREG(45) = S45_INACTIVE;
            force_h0_cmd();
        }
        if (BMR(7) & BMR7_LINK_LOST) {
            go_off_line();
            cmd_parameter_buffer[0] = HALT_NOW;
            cmd_HALT();
            send_coded_message(RESULT_NO_CARRIER, 0);
            set_command_mode();
            BMR(7) &= ~BMR7_LINK_LOST;
            CMD_B_PT = 0;
            return;
        }
        dtr_monitor();
        rts_monitor();
        dte_tests_monitor();
        escape_seq_monitor();
        if (timer_expired(WAIT_TIM)) {
            if (BMR(16) & BMR16_CONNECT_DUE) {
                BMR(16) |= 0x10;
                BMR(16) &= ~BMR16_CONNECT_DUE;
                modem_connect();
            }
            if (line_monitor_phase == LINE_MONITORING) {
                dce_ignore_rx_async_data(0);
            }
        }
        at_commands();
        data_test_manager();
        line_monitor();
    }
}
void modem_ring_monitor(void)
{
    Uint8 auto_answer_rings;

    if (timer_expired(OFF_HOOK_TIM) && !(SREG(27) & S27_LEASED_LINE) &&
        !(BMR(9) & BMR9_OFF_HOOK)) {
        if (SREG(1) && (BMR(32) & BMR32_ANSWER)) {
            BMR(32) &= ~BMR32_ANSWER;
            ring_monitor_phase = RING_ANSWER;
        }
        if ((auto_answer_rings = SREG(0)) != previous_auto_answer &&
            auto_answer_rings) {
            if (SREG(1) >= auto_answer_rings) {
                ring_monitor_phase = RING_AUTO_ANSWER;
            }
        }
        previous_auto_answer = SREG(0);
        switch (ring_monitor_phase) {
        case RING_IDLE:
            if (timer_expired(ring_timer)) {
                BMR(31) &= ~BMR31_NO_ANSWER;
                SREG(1) = 0;
            }
            if (get_ring_state()) {
                setup_timer(&ring_timer, cur_cnt->ringback.on1.minimum);
                setup_timer(&ring_high_deadline, cur_cnt->ringback.on1.maximum);
                setup_timer(&short_pulse_deadline, SHORT_RING_PULSE);
                setup_timer(&ring_gap_deadline, SHORT_RING_GAP);
                vxd_dte_set_ri(0);
                ring_monitor_phase = RING_FIRST_PULSE;
            }
            break;
        case RING_FIRST_PULSE:
        case RING_SECOND_PULSE:
            if (!get_ring_state()) {
                vxd_dte_set_ri(1);
                if (!timer_expired(ring_timer)) {
                    if (timer_expired(short_pulse_deadline) &&
                        (cur_cnt->reset_flags & SHORT_RING_PULSES)) {
                        ring_monitor_phase = RING_SHORT_PULSE;
                    } else {
                        ring_monitor_phase = RING_IDLE;
                        setup_timer(&ring_timer, RING_COUNT_TIMEOUT);
                    }
                } else if (timer_expired(ring_high_deadline)) {
                    ring_monitor_phase = RING_IDLE;
                    setup_timer(&ring_timer, RING_COUNT_TIMEOUT);
                } else if (cur_cnt->ringback.off1.minimum !=
                               cur_cnt->ringback.off2.minimum &&
                           ring_monitor_phase == RING_FIRST_PULSE) {
                    setup_timer(&ring_timer, cur_cnt->ringback.off1.minimum);
                    setup_timer(&ring_gap_deadline,
                                cur_cnt->ringback.off1.maximum);
                    ring_monitor_phase = RING_GAP;
                } else {
                    ring_monitor_phase = RING_COUNT;
                }
            }
            break;
        case RING_GAP:
            if (get_ring_state()) {
                vxd_dte_set_ri(0);
                if (!timer_expired(ring_timer)) {
                    ring_monitor_phase = RING_IDLE;
                    setup_timer(&ring_timer, RING_COUNT_TIMEOUT);
                } else {
                    setup_timer(&ring_timer, cur_cnt->ringback.on2.minimum);
                    setup_timer(&ring_high_deadline,
                                cur_cnt->ringback.on1.maximum);
                    ring_monitor_phase = RING_SECOND_PULSE;
                }
            } else if (timer_expired(ring_gap_deadline)) {
                ring_monitor_phase = RING_IDLE;
                setup_timer(&ring_timer, RING_COUNT_TIMEOUT);
            }
            break;
        case RING_SHORT_PULSE:
            if (timer_expired(ring_gap_deadline) && !get_ring_state()) {
                ring_monitor_phase = RING_COUNT;
            }
            break;
        case RING_COUNT:
            SREG(1)++;
            setup_timer(&ring_timer, RING_COUNT_TIMEOUT);
            if (CMD_B_PT == 0) {
                BMR(10) |= BMR10_ANSWERING;
                send_coded_message(RESULT_RING, 0);
                set_command_mode();
            }
            if (!auto_answer_rings || SREG(1) < auto_answer_rings) {
                ring_monitor_phase = RING_IDLE;
                break;
            }

            /* fall through */
        case RING_AUTO_ANSWER:
            if ((BMR(31) & BMR31_NO_ANSWER) ||
                (((SREG(27) & 2) || (SREG(21) & S21_D) == S21_D2) &&
                 vxd_dte_get_dtr())) {
                ring_monitor_phase = RING_IDLE;
                set_command_mode();
                break;
            }

            /* fall through */
        case RING_ANSWER:
            SREG(1) = 0;
            SS41 = 0;
            force_a_cmd();
            ring_monitor_phase = RING_IDLE;
            break;
        }
    }
}

char modem_get_ring_state(void)
{
    return dp_test_ring();
}
void modem_lease_line_monitor(void)
{
    if (!(BMR(11) & BMR11_LEASED_LINE)) {
        BMR(11) &= ~BMR11_LEASE_TIMER;
    } else if (CMD_B_PT >= 2) {
        BMR(11) &= ~BMR11_LEASED_LINE;
        BMR(11) &= ~BMR11_LEASE_TIMER;
    } else if (!(BMR(11) & BMR11_LEASE_TIMER)) {
        setup_timer(&lease_line_timer, LEASE_LINE_DELAY);
        BMR(11) |= BMR11_LEASE_TIMER;
    } else if (timer_expired(lease_line_timer) && timer_expired(OFF_HOOK_TIM)) {
        if (SREG(14) & S14_ORIGINATE) {
            force_d_cmd();
        } else {
            force_a_cmd();
        }
        BMR(11) &= ~BMR11_LEASE_TIMER;
    }
}

typedef unsigned char U8;
extern U8 modem_status_enable[];
extern U8 modem_status_flags[];
extern U8 modem_status_primary;
extern U8 modem_status_secondary;
extern U8 modem_status_state[];
extern U8 modem_status_saved_byte;

extern int modem_dte_test_local_loop_low(void);
extern int modem_dte_test_remote_loop_low(void);
extern void modem_at_test_command(int);

void modem_poll_status_transitions(void)
{
    U8 saved;
    if (!(modem_status_enable[0]&64) || (modem_status_flags[0]&64)) return;
    if ((signed char)modem_dte_test_local_loop_low() == 0) {
        if (!modem_status_primary && !modem_status_state[0] && !(modem_status_flags[0]&8)) {
            saved = modem_status_saved_byte;
            modem_at_test_command(1);
            modem_status_saved_byte = saved;
        }
        modem_status_primary = 1;
    } else {
        if (modem_status_primary && modem_status_state[0]==1) {
            saved = modem_status_saved_byte;
            modem_at_test_command(0);
            modem_status_saved_byte = saved;
        }
        modem_status_primary = 0;
    }
    if ((signed char)modem_dte_test_remote_loop_low() == 0) {
        if (!modem_status_secondary && !modem_status_state[0] && (modem_status_flags[0]&8)) {
            saved = modem_status_saved_byte;
            modem_at_test_command(6);
            modem_status_saved_byte = saved;
        }
        modem_status_secondary = 1;
    } else {
        if (modem_status_secondary && modem_status_state[0]==16) {
            saved = modem_status_saved_byte;
            modem_at_test_command(0);
            modem_status_saved_byte = saved;
        }
        modem_status_secondary = 0;
    }
}
