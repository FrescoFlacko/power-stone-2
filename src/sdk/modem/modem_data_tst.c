/* @unit 0c2fc074-0c2fc748 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern void modem_cmd_halt(void);
enum modem_test_phase {
    TEST_RESET,
    TEST_IDLE,
    TEST_REMOTE_REQUEST,
    TEST_ACTIVE,
    TEST_LOCAL_ANALOG,
    TEST_REMOTE_DIGITAL,
    TEST_REPORT
};
extern void modem_reset_first_tx_queue(void);
extern void modem_reset_second_tx_queue(void);
extern Uint8 modem_dce_tx_buffer_empty(void);
extern void modem_dce_ignore_rx_async(char ignore);
extern void modem_dte_clear_tx_buffer(void);
extern void modem_dte_set_tst(char on);
extern Uint8 modem_bmr_registers[33];
extern Uint32 modem_rate_reset_source;
extern Uint8 modem_cmd_parameter_buffer[30];
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
extern void modem_refresh_rate_codes(void);
extern void modem_prepare_link(void);
enum line_monitor_phase_id {
    LINE_RESET,
    LINE_SAMPLE_RESET,
    LINE_INITIAL_SAMPLES,
    LINE_MONITORING,
    LINE_COMMAND_RETRAIN,
    LINE_V22BIS_RETRAIN,
    LINE_RETRAIN,
    LINE_RESUME,
    LINE_HANG_UP
};
extern void modem_send_coded_message(Uint8 code, const char *text);
extern void modem_send_message(const char *text);
extern void modem_send_cr_lf(void);
extern Uint8 modem_s_registers[80];
extern Uint32 at_command_timer, modem_sreg_18_timer;
extern Uint8 modem_data_test_phase, modem_anl_phase, modem_rdl_phase, modem_end_test_phase;
extern Uint16 modem_error_cnt;
extern Uint32 modem_test_timer;
extern Uint8 modem_transfer_mode, mon_ret_phase, ret_cntr, v32_v34_ret_cntr;
extern Uint32 OFF_HOOK_TIM, modem_wait_timer, ON_LI_TIM;
extern void modem_dp_enter_local_analog_loop(void);
extern char modem_dp_monitor_local_analog_loop(Uint16 *errors);
extern void modem_dp_enter_remote_digital_loop(void);
extern Uint8 modem_dp_monitor_rdl_response(Uint16 *errors);
extern void modem_dp_stop_remote_digital_loop(void);
extern void modem_dp_enter_self_test(void);
extern Uint8 modem_dp_monitor_remote_rdl(void);
extern void modem_target_local_digital_loop(char on);
extern void modem_format_unsigned_radix(Uint32 value, Uint8 base, Uint8 width,
                            char *buffer);
extern void modem_connect_established(void);
extern void modem_release_active_link(void);
extern void modem_set_on_line_cmd(void);
extern void modem_set_command_mode(void);
extern void modem_set_dte_for_message(void);
enum analog_loop_phase { ANALOG_START, ANALOG_WAIT_FOR_CARRIER };
enum digital_loop_phase {
    DIGITAL_REQUEST,
    DIGITAL_DRAIN,
    DIGITAL_SETTLE,
    DIGITAL_WAIT_FOR_LAPM,
    DIGITAL_START,
    DIGITAL_WAIT_FOR_LOOP,
    DIGITAL_WAIT_FOR_DATA
};
enum test_report_phase { REPORT_STOP, REPORT_ERRORS, REPORT_DRAIN };
void modem_data_test_manager(void);
void modem_data_tst_error(void);
void modem_reset_test_vars(void);

void modem_data_test_manager(void)
{
    Uint16 pump_status;
    Uint8 saved_status;
    char error_digits[10];
    if (modem_transfer_mode > LINE_MONITORING) {
        return;
    }
    switch (modem_data_test_phase) {
    case TEST_RESET:
        modem_reset_test_vars();
        break;
    case TEST_IDLE:
        if (((*(volatile Uint8 *)(modem_bmr_registers + (6))) & (0x02 | 0x04)) && ((*(Uint8 *)(modem_s_registers + (23))) & 1) &&
            !((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x20) && !((*(volatile Uint8 *)(modem_bmr_registers + (27))) & 0x80)) {
            pump_status = modem_dp_monitor_remote_rdl();
            if (pump_status != 0) {
                if (pump_status == 1) {
                    modem_wait_timer = modem_rate_reset_source + 10;
                    modem_dce_ignore_rx_async(1);
                    modem_reset_first_tx_queue();
                } else {
                    (*(Uint8 *)(modem_s_registers + (16))) = 0x08;
                    modem_target_local_digital_loop(1);
                    (*(volatile Uint8 *)(modem_bmr_registers + (12))) |= 1;
                    (*(volatile Uint8 *)(modem_bmr_registers + (3))) |= 0x08;
                    modem_dte_set_tst(0);
                    modem_data_test_phase = TEST_REMOTE_REQUEST;
                }
            }
        }
        break;
    case TEST_REMOTE_REQUEST:
        if (modem_dp_monitor_remote_rdl() == 0) {
            modem_wait_timer = modem_rate_reset_source + 100;
            modem_dce_ignore_rx_async(1);
            modem_target_local_digital_loop(0);
            modem_transfer_mode = LINE_RESET;
            modem_reset_first_tx_queue();
            modem_reset_second_tx_queue();
            modem_reset_test_vars();
        }
        break;
    case TEST_ACTIVE:
        if ((*(Uint8 *)(modem_s_registers + (18))) && modem_sreg_18_timer < modem_rate_reset_source) {
            (*(volatile Uint8 *)(modem_bmr_registers + (12))) |= 0x20;
            modem_set_on_line_cmd();
            modem_data_test_phase = TEST_REPORT;
        }
        break;
    case TEST_LOCAL_ANALOG:
        switch (modem_anl_phase) {
        case ANALOG_START:
            (*(volatile Uint8 *)(modem_bmr_registers + (7))) &= ~0x08;
            (*(Uint8 *)(modem_s_registers + (14))) |= 0x80;
            (*(volatile Uint8 *)(modem_bmr_registers + (9))) |= 0x80;
            (*(volatile Uint8 *)(modem_bmr_registers + (6))) = ((*(volatile Uint8 *)(modem_bmr_registers + (6))) & 0xf8) | 9;
            modem_dp_enter_local_analog_loop();
            modem_setup_timer(&modem_test_timer, 2000);
            modem_anl_phase = ANALOG_WAIT_FOR_CARRIER;
            break;
        case ANALOG_WAIT_FOR_CARRIER:
            if (modem_dp_monitor_local_analog_loop(&modem_error_cnt)) {
                (*(volatile Uint8 *)(modem_bmr_registers + (3))) |= 0x08;
                (*(volatile Uint8 *)(modem_bmr_registers + (3))) |= 0x40;
                modem_dte_set_tst(0);
                modem_wait_timer = modem_rate_reset_source + 25;
                modem_dce_ignore_rx_async(1);
                if ((*(Uint8 *)(modem_s_registers + (16))) == 0x40) {
                    (*(volatile Uint8 *)(modem_bmr_registers + (3))) |= 0x20;
                    modem_dp_enter_self_test();
                }
                modem_sreg_18_timer = ((*(Uint8 *)(modem_s_registers + (18))) * 100) + modem_rate_reset_source;
                modem_refresh_rate_codes();
                if (!((*(Uint8 *)(modem_s_registers + (27))) & 3) && ((*(Uint8 *)(modem_s_registers + (36))) & 0x0c)) {
                    modem_dce_ignore_rx_async(0);
                }
                modem_prepare_link();
                modem_data_test_phase = TEST_ACTIVE;
            } else if (modem_timer_expired(modem_test_timer) || ((*(volatile Uint8 *)(modem_bmr_registers + (7))) & 0x08)) {
                modem_data_tst_error();
            }
            break;
        }
        break;
    case TEST_REMOTE_DIGITAL:
        switch (modem_rdl_phase) {
        case DIGITAL_REQUEST:
            if ((*(volatile Uint8 *)(modem_bmr_registers + (27))) & 0x80) {
                modem_dte_set_tst(0);
                (*(volatile Uint8 *)(modem_bmr_registers + (24))) &= 0x3f;
                (*(volatile Uint8 *)(modem_bmr_registers + (27))) |= 0x04;
                modem_setup_timer(&modem_test_timer, 400);
                modem_rdl_phase = DIGITAL_WAIT_FOR_LAPM;
            } else {
                modem_rdl_phase = DIGITAL_START;
            }
            break;
        case DIGITAL_DRAIN:
            if (modem_timer_expired(modem_test_timer)) {
                modem_data_tst_error();
            } else if (!((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x20) && (char)modem_dce_tx_buffer_empty()) {
                modem_setup_timer(&modem_test_timer, 10);
                modem_rdl_phase = DIGITAL_SETTLE;
            }
            break;
        case DIGITAL_SETTLE:
            if (modem_timer_expired(modem_test_timer)) {
                modem_rdl_phase = DIGITAL_START;
            }
            break;
        case DIGITAL_WAIT_FOR_LAPM:
            if (modem_timer_expired(modem_test_timer) || ((*(volatile Uint8 *)(modem_bmr_registers + (24))) & 0xc0)) {
                if ((*(volatile Uint8 *)(modem_bmr_registers + (24))) & 0x80) {
                    modem_send_coded_message(98, ((void *)0));
                } else {
                    modem_send_coded_message(97, ((void *)0));
                }
                modem_reset_test_vars();
                modem_send_coded_message(0, ((void *)0));
                modem_set_command_mode();
            }
            break;
        case DIGITAL_START:
            modem_dce_ignore_rx_async(1);
            (*(volatile Uint8 *)(modem_bmr_registers + (3))) &= ~(0x08 | 0x20 | 0x40 | 0x80);
            (*(volatile Uint8 *)(modem_bmr_registers + (12))) &= 0xde;
            modem_dp_enter_remote_digital_loop();
            modem_setup_timer(&modem_wait_timer, 400);
            modem_setup_timer(&modem_test_timer, 400);
            modem_rdl_phase = DIGITAL_WAIT_FOR_LOOP;
            break;
        case DIGITAL_WAIT_FOR_LOOP:
            if (modem_dp_monitor_rdl_response(&modem_error_cnt)) {
                modem_reset_first_tx_queue();
                (*(volatile Uint8 *)(modem_bmr_registers + (3))) |= 0x80;
                (*(volatile Uint8 *)(modem_bmr_registers + (3))) |= 0x08;
                modem_dte_set_tst(0);
                modem_transfer_mode = LINE_RESET;
                modem_setup_timer(&modem_test_timer, 100);
                modem_rdl_phase = DIGITAL_WAIT_FOR_DATA;
            } else if (modem_timer_expired(modem_test_timer)) {
                modem_reset_first_tx_queue();
                modem_reset_test_vars();
                modem_send_coded_message(4, ((void *)0));
                (*(volatile Uint8 *)(modem_bmr_registers + (6))) &= ~0x40;
                modem_set_command_mode();
            }
            break;
        case DIGITAL_WAIT_FOR_DATA:
            if (modem_timer_expired(modem_test_timer)) {
                modem_sreg_18_timer = ((*(Uint8 *)(modem_s_registers + (18))) * 100) + modem_rate_reset_source;
                if ((*(Uint8 *)(modem_s_registers + (16))) == 0x20) {
                    (*(volatile Uint8 *)(modem_bmr_registers + (3))) |= 0x20;
                    modem_dp_enter_self_test();
                }
                modem_connect_established();
                modem_dce_ignore_rx_async(0);
                modem_data_test_phase = TEST_ACTIVE;
            }
            break;
        }
        break;
    case TEST_REPORT:
        switch (modem_end_test_phase) {
        case REPORT_STOP:
            modem_set_dte_for_message();
            if ((*(volatile Uint8 *)(modem_bmr_registers + (12))) & 0x20) {
                modem_send_cr_lf();
            }
            if ((*(volatile Uint8 *)(modem_bmr_registers + (3))) & 0x40) {
                modem_dp_monitor_local_analog_loop(&modem_error_cnt);
                saved_status = (*(volatile Uint8 *)(modem_bmr_registers + (3)));
                modem_release_active_link();
                (*(volatile Uint8 *)(modem_bmr_registers + (3))) = saved_status;
                modem_cmd_parameter_buffer[0] = 2;
                modem_cmd_halt();
            } else {
                modem_wait_timer = modem_rate_reset_source + 100;
                modem_dce_ignore_rx_async(1);
                modem_transfer_mode = LINE_RESET;
                if ((*(volatile Uint8 *)(modem_bmr_registers + (3))) & 0x80) {
                    modem_dp_monitor_rdl_response(&modem_error_cnt);
                    modem_dp_stop_remote_digital_loop();
                    modem_end_test_phase = REPORT_DRAIN;
                    break;
                } else {
                    modem_target_local_digital_loop(0);
                }
            }
        case REPORT_ERRORS:
            if ((*(volatile Uint8 *)(modem_bmr_registers + (3))) & 0x20) {
                modem_send_cr_lf();
                modem_send_cr_lf();
                if (modem_error_cnt > 255) {
                    modem_error_cnt = 255;
                }
                modem_format_unsigned_radix(modem_error_cnt, 10, 3, error_digits);
                modem_send_message(error_digits);
            }
            modem_reset_test_vars();
            modem_send_coded_message(0, ((void *)0));
            (*(volatile Uint8 *)(modem_bmr_registers + (6))) &= ~0x40;
            modem_set_command_mode();
            break;
        case REPORT_DRAIN:
            if (!modem_dp_monitor_rdl_response(&pump_status)) {
                modem_reset_first_tx_queue();
                modem_dte_clear_tx_buffer();
                modem_end_test_phase = REPORT_ERRORS;
            }
            break;
        }
        break;
    }
}

void modem_data_tst_error(void)
{
    modem_reset_test_vars();
    modem_release_active_link();
    modem_send_coded_message(3, ((void *)0));
    modem_set_command_mode();
}

void modem_reset_test_vars(void)
{
    modem_dte_set_tst(1);
    (*(Uint8 *)(modem_s_registers + (16))) = 0;
    modem_data_test_phase = TEST_IDLE;
    modem_rdl_phase = DIGITAL_REQUEST;
    modem_anl_phase = ANALOG_START;
    modem_end_test_phase = REPORT_STOP;
    (*(volatile Uint8 *)(modem_bmr_registers + (3))) &= ~(0x08 | 0x20 | 0x40 | 0x80);
    (*(volatile Uint8 *)(modem_bmr_registers + (12))) &= 0xde;
}
