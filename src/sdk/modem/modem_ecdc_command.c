/* @unit 0c2eb974-0c2ec10c @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef unsigned long size_t;
extern void *memset(void *s, int c, size_t n);

#define PROTOCOL_RAW 1
#define PROTOCOL_NORMAL 2
#define PROTOCOL_MNP_ASYNC 3
#define PROTOCOL_MNP_SYNC 4
#define PROTOCOL_LAPM 5
#define OIS_PARAMETERS 29
#define LINE_WAIT 0x03
#define TERMINAL_WAIT 0x0c
#define WAIT_NONE 0
#define WAIT_FOREVER 1
#define WAIT_SECONDS 2
#define LAST_TICK 0xffffffff

#define ECDC_RESPONSE_BAD_CHECKSUM 1
#define ECDC_RESPONSE_DIAG_OK 2
#define ECDC_RESPONSE_DIAG_ERROR 3
#define ECDC_RESPONSE_ID 4
#define ECDC_RESPONSE_CONNECTED 5
#define ECDC_RESPONSE_RESET 6
#define ECDC_RESPONSE_READY 9
#define ECDC_RESPONSE_TEST_BAD 12
#define STATUS_LINKING 0x01
#define STATUS_CONNECTED 0x02
#define STATUS_COMMAND_MODE 0x04
#define STATUS_HANGUP 0x20
#define REQ_ALLOW_FALLBACK 0x01
#define REQ_ALTERNATE 0x02
#define REQ_LAPM 0x04
#define REQ_IGNORE_TIMEOUT 0x08
#define REQ_RAW 0x10
#define REQ_ORIGINATE 0x40
#define REQ_OFFER_LAPM 0x80
#define HALT_AFTER_TERMINAL 0
#define HALT_NOW 2
#define HALT_END_WAIT 3
#define HALT_AFTER_LINE_PHASE 3
#define HALT_AFTER_TERMINAL_PHASE 5
#define BMR27_TEST_REQUEST 0x04
#define BMR27_LAPM 0x80
#define BMR28_HALT_AFTER_LINE 0x20
#define BMR29_MNP 0x20
#define OIS7_ORIGINATE 0x80
#define OIS10_FALLBACK_RAW 0x08
#define LINK_MODE 0x0f
#define TICKS_PER_SECOND 100
#define DTE_HELD 7
#define RATIO_INPUT 1024
#define TCI_SPEED_300 1

struct EcdcStatistics {
    Uint32 compression_ratio;
    Uint16 frames_sent;
    Uint16 frames_received;
    Uint16 frames_resent;
    Uint16 rejects_sent;
    Uint16 timeouts;
    Uint16 rejects_received;
    Uint32 link_end;
};
typedef struct EcdcStatus EcdcStatus;
struct EcdcStatus {
    Uint32 error_corrected : 1;
    Uint32 crc32 : 1;
    Uint32 selective_reject : 1;
    Uint32 max_information_field : 1;
    Uint32 fixed_header : 1;
    Uint32 protocol : 3;
    Uint32 max_string_length : 7;
    Uint32 compress_tx : 1;
    Uint32 compress_rx : 1;
    Uint32 : 15;
    Uint16 frame_size;
    Uint16 dictionary_size;
    Uint8 receive_window;
    Uint8 transmit_window;
};

/* the error controller's registers and host interface */
extern Uint8 modem_bmr_registers[33];
extern Uint8 modem_ois_registers[29];
extern Uint8 modem_scm_main_phase;
extern Uint16 modem_req_link;
extern Uint8 modem_status_bits;
extern Uint16 modem_dte_inactivity_timer, modem_dce_inactivity_timer;
extern Uint8 modem_ecdc_fhud_failed;
extern Uint32 modem_ecdc_fhud_timer;
extern Uint8 modem_cmd_parameter_buffer[30];
extern Uint8 modem_cmd_response_buffer[8];
extern Uint8 modem_ecdc_last_response, modem_ecdc_self_test;
extern Uint16 modem_ecdc_last_nb_out;
extern struct EcdcStatistics modem_ecdc_statistic_info;
extern struct EcdcStatus modem_ecdc_status_info;
#define BMRregisters modem_bmr_registers
#define OISregisters modem_ois_registers
#define BMR(number) (*(volatile Uint8 *)(BMRregisters + (number)))
#define OIS(number) (*(Uint8 *)(OISregisters + (number)))
#define scm_main_phase modem_scm_main_phase
#define REQ_LINK modem_req_link
#define STATUS_BITS modem_status_bits
#define DTE_INAC_TIM modem_dte_inactivity_timer
#define DCE_INAC_TIM modem_dce_inactivity_timer
#define fhud_failed modem_ecdc_fhud_failed
#define fhud_timer modem_ecdc_fhud_timer
#define cmd_parameter_buffer modem_cmd_parameter_buffer
#define cmd_response_buffer modem_cmd_response_buffer
#define last_response modem_ecdc_last_response
#define ecdc_self_test modem_ecdc_self_test
#define last_nb_out modem_ecdc_last_nb_out
#define StatisticInfo modem_ecdc_statistic_info
#define StatusInfo modem_ecdc_status_info

/* MNP's negotiated link */
extern Uint8 modem_mnp_class_5, modem_mnp_window, modem_mnp_bit_oriented_mode;
extern Uint16 modem_mnp_n401;
extern Uint8 modem_mnp_max_info_field, modem_mnp_fixed_field;
#define class_5 modem_mnp_class_5
#define k modem_mnp_window
#define bit_oriented_mode modem_mnp_bit_oriented_mode
#define n401 modem_mnp_n401
#define max_info_field modem_mnp_max_info_field
#define fixed_field_lt_la modem_mnp_fixed_field
/* LAPM's negotiated link */
extern Uint16 modem_v42_n401_tx, modem_v42_n401_tx_init;
#define n401_tx_init modem_v42_n401_tx_init
extern Uint8 modem_v42_win_k_rx, modem_v42_win_k_tx_used;
extern Uint8 modem_v42bis_accept;
extern Uint16 modem_v42bis_p0, modem_v42bis_p1, modem_v42bis_p2;
extern Uint8 modem_v42_crc, modem_v42_s_rej;
#define n401_tx modem_v42_n401_tx
#define win_k_rx modem_v42_win_k_rx
#define win_k_tx_used modem_v42_win_k_tx_used
#define bis_accept modem_v42bis_accept
#define p0 modem_v42bis_p0
#define p1 modem_v42bis_p1
#define p2 modem_v42bis_p2
#define crc modem_v42_crc
#define s_rej modem_v42_s_rej
extern Uint8 modem_mnp_reason_code, modem_mnp_user_code;
#define reason_code modem_mnp_reason_code
#define user_code modem_mnp_user_code

extern const Uint16 modem_req_link_offline[16];
extern const Uint16 modem_req_link_online[16];
#define req_link_offline modem_req_link_offline
#define req_link_online modem_req_link_online

extern void modem_tci_send_response(void);
extern void modem_session_reset(void);
extern void modem_dte_break_command_noop(Uint16 length);
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern void modem_reconfigure_dce(void);
extern void modem_reconfigure_dte(void);
extern void modem_configure_dte(Uint8 mode);
void modem_start_of_ecdc_rom(void);
void modem_cmd_resp_to_host(unsigned char response);
void modem_cmd_accept_link(void);
void modem_cmd_diagnose(void);
void modem_cmd_get_id(void);
void modem_cmd_get_statistics(struct EcdcStatistics *statistics);
void modem_cmd_clear_statistics(void);
EcdcStatus *modem_cmd_get_status(void);
void modem_cmd_halt(void);
void modem_cmd_init_link(void);
void modem_cmd_loop_test(void);
void modem_cmd_make_link(void);
void modem_cmd_normal_link(void);
void modem_cmd_load_ois(void);
void modem_cmd_resend(void);
void modem_cmd_send_break(void);
void modem_cmd_start_data(void);
void modem_do_start_data(void);
void modem_cmd_stop_data(void);
void modem_do_stop_data(void);
void modem_cmd_stop_link(void);
char modem_get_ois(void);
void modem_configure_ecdc(void);
void modem_start_of_ecdc_rom(void)
{
}

void modem_cmd_resp_to_host(unsigned char response)
{
    last_response = response;
    cmd_response_buffer[0] = response;
    switch (response) {
    case ECDC_RESPONSE_RESET:
        cmd_response_buffer[1] = 0;
        if (fhud_failed == 1) {
            cmd_response_buffer[1] = 1;
        }
        fhud_failed = 0;
        break;
    case ECDC_RESPONSE_CONNECTED:
        break;
    }
    modem_tci_send_response();
}

void modem_cmd_accept_link(void)
{
    if (!(STATUS_BITS & STATUS_LINKING)) {
        if (!(STATUS_BITS & STATUS_CONNECTED)) {
            modem_session_reset();
        } else if ((BMR(27) & BMR27_LAPM) || (BMR(29) & BMR29_MNP)) {
            modem_cmd_resp_to_host(ECDC_RESPONSE_CONNECTED);
        } else if (!modem_get_ois()) {
            REQ_LINK &= (Uint16)~REQ_ORIGINATE;
            REQ_LINK |= REQ_IGNORE_TIMEOUT;
            STATUS_BITS |= STATUS_LINKING;
        }
    }
}

void modem_cmd_diagnose(void)
{
    const char *rom = (const char *)modem_start_of_ecdc_rom;
    /* @hack spelling: flags, a local that holds the 0 stored to
     * cmd_response_buffer[1], where the 0 itself would do */
    Uint8 flags = 0;
    cmd_response_buffer[1] = flags;
    /* @bug logic: the test never holds, so the diagnostic always reports
     * ECDC_RESPONSE_DIAG_ERROR. the byte it reads is the low byte of
     * modem_start_of_ecdc_rom's RTS, 0x0b, at 0x0caee73c */
    if (*rom == 0) {
        ecdc_self_test = ECDC_RESPONSE_DIAG_OK;
        modem_cmd_resp_to_host(ECDC_RESPONSE_DIAG_OK);
    } else {
        ecdc_self_test = ECDC_RESPONSE_DIAG_ERROR;
        modem_cmd_resp_to_host(ECDC_RESPONSE_DIAG_ERROR);
    }
}

void modem_cmd_get_id(void)
{
    cmd_response_buffer[1] = 0;
    cmd_response_buffer[2] = 0;
    modem_cmd_resp_to_host(ECDC_RESPONSE_ID);
}

void modem_cmd_get_statistics(struct EcdcStatistics *statistics)
{
    const struct EcdcStatistics *current;
    if (last_nb_out) {
        StatisticInfo.compression_ratio = 100 * RATIO_INPUT / last_nb_out;
    }
    current = &StatisticInfo;
    statistics->compression_ratio = current->compression_ratio;
    statistics->frames_sent = current->frames_sent;
    statistics->frames_received = current->frames_received;
    statistics->frames_resent = current->frames_resent;
    statistics->rejects_sent = current->rejects_sent;
    statistics->timeouts = current->timeouts;
    statistics->rejects_received = current->rejects_received;
    statistics->link_end = current->link_end;
}

void modem_cmd_clear_statistics(void)
{
    memset(&StatisticInfo, 0, sizeof(StatisticInfo));
}

EcdcStatus *modem_cmd_get_status(void)
{
    memset(&StatusInfo, 0, sizeof(StatusInfo));
    if (STATUS_BITS & STATUS_CONNECTED) {
        if (BMR(29) & BMR29_MNP) {
            if (fixed_field_lt_la) {
                StatusInfo.fixed_header = 1;
            }
            if (max_info_field) {
                StatusInfo.max_information_field = 1;
            }
            StatusInfo.frame_size = n401;
            if (bit_oriented_mode) {
                StatusInfo.error_corrected = 1;
            }
            if (bit_oriented_mode) {
                StatusInfo.protocol = PROTOCOL_MNP_SYNC;
            } else {
                StatusInfo.protocol = PROTOCOL_MNP_ASYNC;
            }
            if (class_5) {
                StatusInfo.compress_rx = 1;
                StatusInfo.compress_tx = 1;
            }
            StatusInfo.receive_window = StatusInfo.transmit_window = k;
        } else if (BMR(27) & BMR27_LAPM) {
            if (s_rej) {
                StatusInfo.selective_reject = 1;
            }
            if (crc) {
                StatusInfo.crc32 = 1;
            }
            if (n401_tx > n401_tx_init) {
                StatusInfo.frame_size = n401_tx_init;
            } else {
                StatusInfo.frame_size = n401_tx;
            }
            StatusInfo.error_corrected = 1;
            StatusInfo.protocol = PROTOCOL_LAPM;
            StatusInfo.max_string_length = p2;
            if (bis_accept) {
                StatusInfo.compress_tx = p0 ? 1 : 0;
                StatusInfo.compress_rx = p0 ? 1 : 0;
                StatusInfo.dictionary_size = p1;
            }
            StatusInfo.receive_window = win_k_rx;
            StatusInfo.transmit_window = win_k_tx_used;
        } else if (!(BMR(28) & 0xc0)) {
            StatusInfo.protocol = PROTOCOL_NORMAL;
        } else {
            StatusInfo.protocol = PROTOCOL_RAW;
        }
    }
    return &StatusInfo;
}

void modem_cmd_halt(void)
{
    Uint8 mode;
    if (!(STATUS_BITS & STATUS_CONNECTED) ||
        cmd_parameter_buffer[0] == HALT_NOW || (BMR(28) & 0xc0)) {
        modem_session_reset();
        return;
    }
    if (cmd_parameter_buffer[0] == HALT_AFTER_TERMINAL) {
        if (STATUS_BITS & STATUS_COMMAND_MODE) {
            modem_session_reset();
            return;
        }
        mode = (OIS(25) & TERMINAL_WAIT) >> 2;
        scm_main_phase = HALT_AFTER_TERMINAL_PHASE;
    } else if (cmd_parameter_buffer[0] == HALT_END_WAIT) {
        mode = WAIT_NONE;
    } else {
        if (!(BMR(27) & BMR27_LAPM) && !(BMR(29) & BMR29_MNP)) {
            modem_session_reset();
            return;
        }
        BMR(28) |= BMR28_HALT_AFTER_LINE;
        mode = OIS(25) & LINE_WAIT;
        scm_main_phase = HALT_AFTER_LINE_PHASE;
    }
    switch (mode) {
    case WAIT_NONE:
        modem_setup_timer(&fhud_timer, 0);
        break;
    case WAIT_FOREVER:
        fhud_timer = LAST_TICK;
        break;
    case WAIT_SECONDS:
        modem_setup_timer(&fhud_timer, OIS(18) * TICKS_PER_SECOND);
        break;
    }
}

void modem_cmd_init_link(void)
{
    if (!(STATUS_BITS & STATUS_LINKING)) {
        if (!(STATUS_BITS & STATUS_CONNECTED)) {
            modem_session_reset();
        } else if ((BMR(27) & BMR27_LAPM) || (BMR(29) & BMR29_MNP)) {
            modem_cmd_resp_to_host(ECDC_RESPONSE_CONNECTED);
        } else if (!modem_get_ois()) {
            REQ_LINK |= REQ_ORIGINATE;
            STATUS_BITS |= STATUS_LINKING;
        }
    }
}

void modem_cmd_loop_test(void)
{
    if (BMR(27) & BMR27_LAPM) {
        BMR(27) |= BMR27_TEST_REQUEST;
    } else {
        cmd_response_buffer[1] = 0;
        modem_cmd_resp_to_host(ECDC_RESPONSE_TEST_BAD);
    }
}

void modem_cmd_make_link(void)
{
    if (!(STATUS_BITS & STATUS_LINKING)) {
        if (STATUS_BITS & STATUS_CONNECTED) {
            modem_cmd_resp_to_host(ECDC_RESPONSE_CONNECTED);
        } else if (!modem_get_ois()) {
            if (OIS(7) & OIS7_ORIGINATE) {
                REQ_LINK |= REQ_ORIGINATE;
            }
            STATUS_BITS |= STATUS_LINKING;
        }
    }
}

void modem_cmd_normal_link(void)
{
    if (!(STATUS_BITS & STATUS_LINKING)) {
        if (!(STATUS_BITS & STATUS_CONNECTED)) {
            modem_session_reset();
        } else if ((BMR(27) & BMR27_LAPM) || (BMR(29) & BMR29_MNP)) {
            modem_cmd_resp_to_host(ECDC_RESPONSE_CONNECTED);
        } else if (!modem_get_ois()) {
            if (OIS(7) & OIS7_ORIGINATE) {
                REQ_LINK |= REQ_ORIGINATE;
            }
            STATUS_BITS |= STATUS_LINKING;
        }
    }
}

void modem_cmd_load_ois(void)
{
    if (!(STATUS_BITS & STATUS_LINKING)) {
        if (modem_get_ois()) {
            return;
        }
        REQ_LINK &= 0x71;
    }
    modem_cmd_resp_to_host(ECDC_RESPONSE_READY);
}

void modem_cmd_resend(void)
{
    modem_cmd_resp_to_host(last_response);
}

void modem_cmd_send_break(void)
{
    if (!(STATUS_BITS & STATUS_CONNECTED)) {
        modem_cmd_resp_to_host(ECDC_RESPONSE_READY);
    } else {
        modem_dte_break_command_noop(cmd_parameter_buffer[0]);
    }
}

void modem_cmd_start_data(void)
{
    if (STATUS_BITS & STATUS_CONNECTED) {
        modem_do_start_data();
    }
    modem_cmd_resp_to_host(ECDC_RESPONSE_READY);
}

void modem_do_start_data(void)
{
    if (STATUS_BITS & STATUS_COMMAND_MODE) {
        STATUS_BITS &= ~STATUS_COMMAND_MODE;
        modem_reconfigure_dte();
    }
}

void modem_cmd_stop_data(void)
{
    if (STATUS_BITS & STATUS_CONNECTED) {
        modem_do_stop_data();
    }
    modem_cmd_resp_to_host(ECDC_RESPONSE_READY);
}

void modem_do_stop_data(void)
{
    if (!(STATUS_BITS & STATUS_COMMAND_MODE)) {
        STATUS_BITS |= STATUS_COMMAND_MODE;
        modem_configure_dte(DTE_HELD);
    }
}

void modem_cmd_stop_link(void)
{
    if (STATUS_BITS & (STATUS_LINKING | STATUS_CONNECTED)) {
        if ((STATUS_BITS & STATUS_LINKING) || (BMR(27) & BMR27_LAPM) ||
            (BMR(29) & BMR29_MNP)) {
            reason_code = 0;
            user_code = 0;
            STATUS_BITS |= STATUS_HANGUP;
        } else {
            modem_cmd_resp_to_host(ECDC_RESPONSE_CONNECTED);
        }
    } else {
        modem_session_reset();
    }
}

char modem_get_ois(void)
{
    Uint8 index;
    Uint8 checksum;
    checksum = 0;
    /* cmd_parameter_buffer[OIS_PARAMETERS] makes the bytes through it sum
     * to 0 */
    for (index = 0; index <= OIS_PARAMETERS; index++) {
        checksum += cmd_parameter_buffer[index];
    }
    if (checksum) {
        modem_cmd_resp_to_host(ECDC_RESPONSE_BAD_CHECKSUM);
        return 1;
    }
    for (index = 0; index < OIS_PARAMETERS; index++) {
        OISregisters[index] = cmd_parameter_buffer[index];
    }
    modem_configure_ecdc();
    return 0;
}

void modem_configure_ecdc(void)
{
    Uint8 mode;

    mode = OIS(0) & LINK_MODE;
    if (STATUS_BITS & STATUS_CONNECTED) {
        REQ_LINK = req_link_online[mode];
    } else {
        REQ_LINK = req_link_offline[mode];
    }
    if ((OIS(10) & OIS10_FALLBACK_RAW) && (REQ_LINK & REQ_ALLOW_FALLBACK) &&
        (REQ_LINK & (REQ_LAPM | REQ_IGNORE_TIMEOUT))) {
        REQ_LINK &= (Uint16)~REQ_ALLOW_FALLBACK;
        REQ_LINK |= REQ_RAW;
    }
    if (OIS(28) <= TCI_SPEED_300) {
        REQ_LINK |= 0x20;
        REQ_LINK &= (Uint16)~REQ_LAPM;
        REQ_LINK &= (Uint16) ~(REQ_OFFER_LAPM | REQ_ALTERNATE);
    }
    DCE_INAC_TIM = 0;
    DTE_INAC_TIM = 0;
    if (STATUS_BITS & STATUS_CONNECTED) {
        modem_reconfigure_dce();
        if (!(STATUS_BITS & STATUS_COMMAND_MODE)) {
            modem_reconfigure_dte();
        }
    }
}
