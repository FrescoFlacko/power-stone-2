/* @unit 0c2ec888-0c2ecd24 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern Uint16 length, frame_size;
extern Uint8 modem_mnp_reason_code, modem_mnp_user_code, lt_good_transmission_count;
extern void modem_blacklist_reset(void);
extern void modem_cmd_diagnose(void);
extern void modem_cmd_halt(void);
extern char modem_poll_transfer_control(void);
extern void modem_copy_bidirectional_transfer(void);
extern Uint8 modem_dce_tx_buffer_empty(void);
extern char modem_dte_get_rx_data(Uint8 **data, Uint16 *length);
extern char modem_dte_test_tx_empty(char wait);
extern void modem_ec_estab(void);
extern Uint8 modem_bmr_registers[33];
extern Uint8 modem_scm_main_phase;
extern Uint8 modem_status_bits;
extern Uint16 modem_dte_inactivity_timer;
extern Uint16 modem_dce_inactivity_timer;
extern Uint8 modem_ecdc_fhud_failed;
extern Uint32 modem_ecdc_fhud_timer;
extern Uint32 modem_ecdc_data_pass_timer;
extern Uint8 modem_cmd_parameter_buffer[30];
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
extern void modem_ini_link(void);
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
extern void modem_maintain(Uint8 run);
extern Uint8 modem_s_registers[80];
extern Uint8 modem_transfer_mode, mon_ret_phase, ret_cntr, v32_v34_ret_cntr;
extern Uint8 modem_no_connection_yet, max_connection_tx_speed,
    max_connection_rx_speed;
extern Uint8 modem_target_hw_fault(void);
extern void modem_target_control(Uint8 phase);
extern void modem_session_reset(void);
extern void modem_reset(Uint8 mode);
extern void modem_release_active_link(void);
extern void modem_force_h0_cmd(void);
extern void modem_set_command_mode(void);
extern void modem_v42_service(void);
extern void modem_v42bis_2(char encode);
extern Uint16 modem_tm_cnt, tm_lnt, tm_cnt_shadow;
void modem_scm_main_2(void);
char modem_rx_dte_empty(void);
void modem_scm_main_init(void);
void modem_scm_set_ptt_homologation_phase(void);
void modem_scm_main_core(void);

void modem_scm_main_2(void)
{
    modem_scm_main_init();
    for (;;) {
        modem_scm_main_core();
    }
}

char modem_rx_dte_empty(void)
{
    Uint8 *data;
    Uint16 length;
    modem_dte_get_rx_data(&data, &length);
    if (length) {
        return 0;
    }
    return 1;
}

void modem_scm_main_init(void)
{
    modem_no_connection_yet = 1;
    modem_target_control(0);
    modem_cmd_diagnose();
    modem_ecdc_fhud_failed = 0;
    modem_reset(0xff);
    modem_maintain(0);
    modem_session_reset();
    modem_set_command_mode();
    modem_blacklist_reset();
}

void modem_scm_set_ptt_homologation_phase(void)
{
    (*(volatile Uint8 *)(modem_bmr_registers + (7))) &= ~0x08;
    modem_scm_main_phase = 8;
}

void modem_scm_main_core(void)
{
    if (modem_target_hw_fault()) {
        return;
    }
    modem_maintain(1);
    modem_target_control(1);
    switch (modem_scm_main_phase) {
    case 0:
        modem_session_reset();
        break;
    case 1:
        modem_dte_inactivity_timer = 0;
        modem_dce_inactivity_timer = 0;
        if (modem_status_bits & 0x01) {
            modem_ini_link();
        }
        break;
    case 2:
        if (modem_transfer_mode > LINE_MONITORING) {
            break;
        }
        modem_ec_estab();
        break;
    case 3:
        if (!((*(volatile Uint8 *)(modem_bmr_registers + (27))) & 0x80) && !((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x20)) {
            modem_session_reset();
            break;
        }
        if (modem_rx_dte_empty() && !modem_tm_cnt) {
            modem_mnp_reason_code = 0xff;
            modem_mnp_user_code = 0xff;
            if (!(modem_status_bits & 0x20)) {
                modem_setup_timer(&modem_ecdc_fhud_timer, 100);
            }
            modem_status_bits |= 0x20;
        }
        if (modem_timer_expired(modem_ecdc_fhud_timer)) {
            if (!(modem_status_bits & 0x20)) {
                modem_ecdc_fhud_failed = 1;
            }
            modem_session_reset();
            break;
        }
    case 4:
        if (modem_transfer_mode > LINE_MONITORING) {
            break;
        }
        if (modem_status_bits & 0x08) {
            modem_force_h0_cmd();
            modem_dte_inactivity_timer = 0;
            modem_dce_inactivity_timer = 0;
            modem_status_bits &= ~0x08;
        }
        if (modem_poll_transfer_control()) {
            break;
        }
        if ((*(volatile Uint8 *)(modem_bmr_registers + (27))) & 0x80) {
            if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x80) {
                modem_v42bis_2(1);
            }
            modem_v42_service();
            if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x80) {
                modem_v42bis_2(0);
            }
        } else if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x20) {
            if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x80) {
                if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x01) {
                    modem_v42bis_2(1);
                }
            }
            if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x80) {
                if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x01) {
                    modem_v42bis_2(0);
                }
            }
        } else if (!((*(volatile Uint8 *)(modem_bmr_registers + (28))) & 0xc0) && !((*(Uint8 *)(modem_s_registers + (16))) & 0x0c)) {
            modem_copy_bidirectional_transfer();
        }
        break;
    case 5:
        if (modem_timer_expired(modem_ecdc_fhud_timer) || modem_dte_test_tx_empty(1)) {
            if (!modem_dte_test_tx_empty(1)) {
                modem_ecdc_fhud_failed = 1;
            }
            modem_session_reset();
        } else if ((*(volatile Uint8 *)(modem_bmr_registers + (27))) & 0x80) {
            if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x80) {
                modem_v42bis_2(1);
            }
            modem_v42_service();
            if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x80) {
                modem_v42bis_2(0);
            }
        } else if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x20) {
            if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x80) {
                if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x01) {
                    modem_v42bis_2(1);
                } else {
                }
            }
            if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x80) {
                if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x01) {
                    modem_v42bis_2(0);
                }
            }
        }
        return;
    case 6:
        if ((char)modem_dce_tx_buffer_empty() || modem_timer_expired(modem_ecdc_data_pass_timer)) {
            if ((*(volatile Uint8 *)(modem_bmr_registers + (28))) & 0x20) {
                modem_setup_timer(&modem_ecdc_data_pass_timer, 10);
                modem_scm_main_phase = 7;
            } else if (((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 0x20) && modem_mnp_reason_code == 0) {
                (*(volatile Uint8 *)(modem_bmr_registers + (27))) = 0;
                (*(volatile Uint8 *)(modem_bmr_registers + (29))) = 0;
                modem_status_bits |= 0x01;
                modem_ini_link();
            } else if (modem_status_bits & 0x20) {
                modem_session_reset();
            } else {
                modem_cmd_parameter_buffer[0] = 0;
                modem_cmd_halt();
            }
        }
        break;
    case 7:
        if (modem_timer_expired(modem_ecdc_data_pass_timer)) {
            modem_session_reset();
        }
        break;
    case 8:
        if ((*(volatile Uint8 *)(modem_bmr_registers + (7))) & 0x08) {
            modem_release_active_link();
        }
        break;
    default:
        modem_scm_main_phase = 0;
        break;
    }
}
