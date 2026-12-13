/* @unit 0c2d0c0c-0c2d63ac @fill 00 @shc 5.0r26 -extra=a=400 */
/* Katana modem.lib roc_k56.c (SA2 sdk/modem/roc_k56.c): the K56flex data pump driver, through its registers and its RAM. The #defines below bind SA2's names of the functions this unit defines and calls, and of
 * its data, to this game's names */
#define ConvertTCISpeedToBps modem_tci_speed_to_bps
#define DspDbGetRamFlexPcmVersion modem_dsp_db_get_ram_flex
#define InitWaVariables modem_init_wa_variables
#define InitialDownloadRamModule modem_initial_download_ram_module
#define MonitorABcode modem_monitor_a_bcode
#define MonitorK56Train modem_monitor_k56_train
#define MonitorV32Train modem_monitor_v32_train
#define MonitorV34RR modem_monitor_v34_rr
#define MonitorV34Train modem_monitor_v34_train
#define MonitorV8 modem_update_line_flags
#define MonitorV90RR modem_monitor_v90_rr
#define MonitorV90Train modem_monitor_v90_train
#define PostV8DownloadRamModule modem_post_v8_download_ram_module
#define RamDownload modem_ram_download
#define V90GetRemoteCaps modem_read_line_capabilities
#define WaV34Disc modem_wa_v34_disc
#define ceil_word_pair modem_ceil_word_pair
#define clear_ram_701_bit0 modem_clear_ram_701_bit0
#define clear_ram_702_bit0 modem_clear_ram_702_bit0
#define data_pump_error modem_data_pump_error
#define dce_interrupt modem_dce_interrupt_handler
#define dpSetCallerId modem_dp_set_caller_id
#define dp_abort_retrain modem_dp_abort_retrain
#define dp_analyzer modem_dp_analyzer
#define dp_answer_tone_filter_test modem_dp_answer_tone_filter_test
#define dp_carrier_detect modem_dp_carrier_detect
#define dp_detect_dtmf modem_dp_detect_dtmf
#define dp_detect_retrain modem_dp_detect_retrain
#define dp_detect_v21_fax modem_dp_detect_v21_fax
#define dp_detect_v21_in_high_speed_fax modem_dp_detect_v21_highspeed_fax
#define dp_dial_number modem_dp_dial_number
#define dp_disable_data_mode modem_dp_disable_data_mode
#define dp_disable_rdl modem_dp_disable_rdl
#define dp_disable_tx_irqs modem_dp_disable_tx_irqs
#define dp_disable_v25_answer_tone modem_dp_disable_v25_answer_tone
#define dp_enable_data_mode modem_dp_enable_data_mode
#define dp_enable_rdl modem_dp_enable_rdl
#define dp_enable_tx_irqs modem_dp_enable_tx_irqs
#define dp_enable_v25_answer_tone modem_dp_enable_v25_answer_tone
#define dp_energy_on_line modem_dp_energy_on_line
#define dp_enter_local_analog_loop modem_dp_enter_local_analog_loop
#define dp_enter_local_digital_loop modem_dp_enter_local_digital_loop
#define dp_enter_remote_digital_loop modem_dp_enter_remote_digital_loop
#define dp_enter_self_test modem_dp_enter_self_test
#define dp_facsimile_data_mode modem_dp_facsimile_data_mode
#define dp_fill_tx_fifo modem_dp_fill_tx_fifo
#define dp_filter_test modem_dp_filter_test
#define dp_get_avail_mod_type modem_dp_get_avail_mod_type
#define dp_get_cts sound_device_read_status_bit_five
#define dp_get_dcd sound_device_read_status_bit_seven
#define dp_get_dsr sound_device_read_status_bit_four
#define dp_get_eqm10 modem_dp_get_eqm10
#define dp_get_modulation_type modem_dp_get_modulation_type
#define dp_get_rate_sequence modem_dp_get_rate_sequence
#define dp_get_rx_baud_rate modem_dp_get_rx_baud_rate
#define dp_get_rx_bit_rate modem_dp_get_rx_bit_rate
#define dp_get_rx_data_byte modem_dp_get_rx_data_byte
#define dp_get_tx_baud_rate modem_dp_get_tx_baud_rate
#define dp_get_tx_bit_rate modem_dp_get_tx_bit_rate
#define dp_get_tx_fifo_empty_time modem_dp_tx_fifo_empty_time
#define dp_get_v8_status modem_dp_get_v8_status
#define dp_go_to_stop_mode modem_dp_go_to_stop_mode
#define dp_hardware_reset modem_dp_hardware_reset
#define dp_init_V90_fast_retrain modem_dp_init_v90_fast_retrain
#define dp_init_data_pump modem_dp_init_data_pump
#define dp_init_handshake modem_dp_init_handshake
#define dp_init_rate_renegotiation modem_dp_init_rate_renegotiation
#define dp_init_retrain modem_dp_init_retrain
#define dp_interrupt modem_dp_interrupt
#define dp_is_clear_down_sent modem_dp_is_clear_down_sent
#define dp_monitor_handshake modem_dp_monitor_handshake
#define dp_monitor_local_analog_loop modem_dp_monitor_local_analog_loop
#define dp_monitor_rdl_response modem_dp_monitor_rdl_response
#define dp_monitor_remote_rdl modem_dp_monitor_remote_rdl
#define dp_monitor_retrain modem_dp_monitor_retrain
#define dp_off_hook modem_dp_off_hook
#define dp_on_hook modem_dp_on_hook
#define dp_read_eqm modem_dp_read_eqm
#define dp_read_far_echo_level modem_dp_read_far_echo_level
#define dp_read_near_echo_level modem_dp_read_near_echo_level
#define dp_read_ram_location modem_dp_read_ram_location
#define dp_read_rec_level modem_dp_read_rec_level
#define dp_read_round_trip_delay modem_dp_read_round_trip_delay
#define dp_ready_to_dial modem_dp_ready_to_dial
#define dp_ready_to_tx_data modem_dp_ready_to_tx_data
#define dp_report_fw modem_dp_report_fw
#define dp_reset_data_pump modem_dp_reset_data_pump
#define dp_reset_tone_detectors modem_dp_reset_tone_detectors
#define dp_set_K56_parameters modem_dp_set_k56_parameters
#define dp_set_answer modem_dp_set_answer
#define dp_set_async_mode sound_device_configure_mode
#define dp_set_call_progress_tone_detector modem_dp_set_call_progress_detector
#define dp_set_ceq modem_dp_set_ceq
#define dp_set_dial_mode modem_dp_set_dial_mode
#define dp_set_dtmf modem_dp_set_dtmf
#define dp_set_dtmf_detector modem_dp_set_dtmf_detector
#define dp_set_dtmf_duration modem_dp_set_dtmf_duration
#define dp_set_guard_tone modem_dp_set_guard_tone
#define dp_set_idle modem_dp_set_idle
#define dp_set_make_break_ratio modem_dp_set_make_break_ratio
#define dp_set_modulation_type modem_dp_set_modulation_type
#define dp_set_originate modem_dp_set_originate
#define dp_set_pulse modem_dp_set_pulse
#define dp_set_ring_periods modem_dp_set_ring_periods
#define dp_set_rts_cts_delay sound_device_reserved_noop
#define dp_set_rts_off sound_device_clear_control_bit
#define dp_set_rts_on sound_device_set_control_bit
#define dp_set_short_train modem_dp_set_short_train
#define dp_set_sync_mode modem_dp_set_sync_mode
#define dp_set_tone_detector modem_dp_set_tone_detector
#define dp_set_tx_level modem_dp_set_tx_level
#define dp_set_v13 modem_dp_set_v13
#define dp_set_v21_detector_fax modem_dp_set_v21_detector_fax
#define dp_set_v34_parameters modem_dp_set_v34_parameters
#define dp_set_v8_ci modem_dp_set_v8_ci
#define dp_set_v8_parameters modem_dp_set_v8_parameters
#define dp_set_volume modem_dp_set_volume
#define dp_snr_ratio modem_dp_snr_ratio
#define dp_start_sending_clear_down modem_dp_start_sending_clear_down
#define dp_start_tone_generator modem_dp_start_tone_generator
#define dp_stop_dial_number modem_dp_stop_dial_number
#define dp_stop_local_analog_loop modem_dp_stop_local_analog_loop
#define dp_stop_local_digital_loop modem_dp_stop_local_digital_loop
#define dp_stop_remote_digital_loop modem_dp_stop_remote_digital_loop
#define dp_stop_tone_generator modem_dp_stop_tone_generator
#define dp_test modem_dp_test
#define dp_test_irq_pending modem_dp_test_irq_pending
#define dp_test_ring modem_dp_test_ring
#define dp_test_tone_detector modem_dp_test_tone_detector
#define dp_transmit_PTT modem_dp_transmit_ptt
#define dp_tx_data_byte modem_dp_tx_data_byte
#define dp_tx_irqs_enabled modem_dp_tx_irqs_enabled
#define dp_will_eqm_be_ok modem_dp_will_eqm_be_ok
#define floor_byte_pair modem_lookup_rate_code
#define floor_word_pair modem_floor_word_pair
#define init_biquad_cc modem_init_biquad_cc
#define init_biquad_parameter_cc modem_init_biquad_parameter_cc
#define init_tonec_cc modem_init_tonec_cc
#define is_fax_conf modem_is_fax_conf
#define k56_rx_speed modem_k56_rx_speed
#define newc modem_dp_apply_new_config
#define read_dp_ram modem_read_dp_ram
#define read_rate_sequence modem_read_rate_sequence
#define read_v8_status modem_read_v8_status
#define register_speed modem_register_speed
#define run_deferred_interrupt modem_run_deferred_interrupt
#define select_conf modem_select_conf
#define set_ram_701_bit0 modem_set_ram_701_bit0
#define set_ram_702_bit0 modem_set_ram_702_bit0
#define set_tone_c_1650 modem_set_tone_c_1650
#define setup_timer modem_setup_timer
#define targetGetComMemInterfaceAddr modem_target_get_com_mem_addr
#define target_HwFault modem_target_hw_fault
#define target_InstallDpIrq modem_target_install_dp_irq
#define target_dpNeedsHookControl modem_target_dp_needs_hook_control
#define target_dp_reset modem_target_dp_reset
#define timer_expired modem_timer_expired
#define v25terFindMaxBit modem_v25ter_find_max_bit
#define v34_rx_speed modem_v34_rx_speed
#define v90_rx_speed modem_v90_rx_speed
#define write_biquad modem_write_biquad
#define write_connect_ram modem_write_connect_ram
#define write_dp_ram modem_write_dp_ram
#define write_tone_detector modem_write_tone_detector
#define AgressivityLevel modem_dp_agressivity_level
#define K56flexRemoteInfo modem_dp_k56flex_remote_info
#define K56options modem_dp_k56options
#define MaxV34ReceiveSpeed modem_dp_max_v34_receive_speed
#define MaxV34TransmitSpeed modem_dp_max_v34_transmit_speed
#define MaxV90ReceiveSpeed modem_dp_max_v90_receive_speed
#define TxLevelGain modem_dp_tx_level_gain
#define b11_timer modem_dp_b11_timer
#define clear_down_started modem_dp_clear_down_started
#define clear_down_timer modem_dp_clear_down_timer
#define dat_0cb7039e modem_dp_hook_control_inhibit
#define dat_0cb703ac modem_dp_fax_flag
#define dat_0cb703b6 modem_dp_far_echo_mode
#define data_mode modem_dp_data_mode
#define data_option modem_dp_data_option
#define data_speed modem_dp_data_speed
#define detect_v21_timer modem_dp_detect_v21_timer
#define dp_rdl_phase modem_dp_rdl_phase
#define dp_timer modem_dp_timer
#define dtmf_29b_1 modem_dp_dtmf_29b_1
#define dtmf_29b_2 modem_dp_dtmf_29b_2
#define dtmf_29b_3 modem_dp_dtmf_29b_3
#define dtmf_29d_1 modem_dp_dtmf_29d_1
#define dtmf_29d_2 modem_dp_dtmf_29d_2
#define dtmf_29d_3 modem_dp_dtmf_29d_3
#define dtmf_codes modem_dp_dtmf_codes
#define dtmf_tone_detected modem_dp_dtmf_tone_detected
#define filter_freq modem_dp_filter_freq
#define handshake_flag modem_dp_handshake_flag
#define handshake_options modem_dp_handshake_options
#define handshake_status modem_dp_handshake_status
#define handshake_timer modem_dp_handshake_timer
#define hook_timer modem_dp_hook_timer
#define invert_byte_table modem_invert_byte_table
#define k56_rates modem_dp_k56_rates
#define k56flags modem_k56_flags
#define pulse_timer modem_dp_pulse_timer
#define rate_seq_R1 modem_dp_rate_seq_r1
#define rate_seq_R2 modem_dp_rate_seq_r2
#define rate_seq_R3 modem_dp_rate_seq_r3
#define rate_sequence modem_dp_rate_sequence
#define rcdpi modem_dp_registers
#define rcflags modem_rc_flags
#define renegotiations_seen modem_dp_renegotiations_seen
#define renegotiations_started modem_dp_renegotiations_started
#define reset_info modem_dp_reset_info
#define retrain_timer modem_dp_retrain_timer
#define retrains_seen modem_dp_retrains_seen
#define retrains_started modem_dp_retrains_started
#define ring_off modem_dp_ring_off
#define ring_on modem_dp_ring_on
#define snr_byte_grades modem_dp_snr_byte_grades
#define snr_word_grades_0 modem_dp_snr_word_grades_0
#define snr_word_grades_1 modem_dp_snr_word_grades_1
#define symbol_rates modem_dp_symbol_rates
#define tone_detectors_set modem_dp_tone_detectors_set
#define tonec_at_1650 modem_dp_tonec_at_1650
#define tonec_at_2100 modem_dp_tonec_at_2100
#define tst_initial_TXCLK modem_dp_tst_initial_txclk
#define tst_initial_V54PE modem_dp_tst_initial_v54_pe
#define tx_gains modem_dp_tx_gains
#define tx_irq_timer modem_dp_tx_irq_timer
#define tx_level modem_dp_tx_level
#define v32_max_masks modem_dp_v32_max_masks
#define v32_min_masks modem_dp_v32_min_masks
#define v34_max_masks modem_dp_v34_max_masks
#define v34_min_masks modem_dp_v34_min_masks
#define v34_rate_indexes modem_dp_v34_rate_indexes
#define v34_rates modem_dp_v34_rates
#define v34options modem_dp_v34options
#define v8_status modem_dp_v8_status
#define v90_rate_indexes modem_dp_v90_rate_indexes
#define v90_rates modem_dp_v90_rates
#define volume_state modem_dp_volume_state

/* the K56flex data pump, driven through its registers and its RAM */

typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;

typedef unsigned long Uint32;
typedef long Sint32;
typedef int Int;
typedef float Float;
typedef Sint32 Bool;
#define FALSE (0)
#define TRUE (1)

#define NULL ((void *)0)

#define RAM_BANK_SIGNAL 0
#define RAM_BANK_CONTROLLER 1

#define V34_MODULE 67
#define V90_MODULE 0x4a

char InitialDownloadRamModule(void);

#define RAM_DOWNLOAD_WAITING 0
#define RAM_DOWNLOAD_DONE 1
#define RAM_DOWNLOAD_FAILED 2

int PostV8DownloadRamModule(void);

char RamDownload(Uint8 bank, Uint8 id, char wait, Uint8 custom, char request);
extern Uint8 K56SavedConf, K56SavedOrg, K56SavedEarc, K56SavedArc;
extern Uint8 K56SavedData, K56SavedAutomode, K56SavedTxSpeed;

Uint8 dce_get_rx_data(Uint8 **data, Uint16 *length);

void dce_rx_data_done(void);

Uint16 dce_set_tx_data(Uint8 **data);

void dce_tx_data_done(Uint16 length, char unused);

void dce_interrupt(void);

#define DCE_ASYNC 0
#define DCE_HDLC16 8
#define DCE_HDLC32 9

#define DCE_DIRECT_1 1
#define DCE_DIRECT_2 2
#define DCE_DIRECT_SYNC 3

#define DCE_HELD 7

#define DCE_SYNC 12
#define DCE_LOOPBACK 18
#define DCE_RAW 26
#define DCE_RAW_ASYNC 27

void dce_set_interface(Uint8 type, Uint8 speed, Uint8 format, Uint8 flow,
                       Uint8 xon, Uint8 xoff, Uint8 rx_break_type);
void dce_clr_rx_buff(void);
void dce_clr_tx_buff(void);
Uint8 dce_tx_brk(Uint16 length, Uint8 queued);

Uint8 dce_tx_buff_empty(void);

void dce_del_info_frms(void);
Uint8 dce_get_amount_of_frames(void);

void dce_ignore_rx_async_data(char ignore);
Uint16 dce_get_hdlc_rx_error_cnt(void);

void dce_mark_current_rx_state(void);
void dce_get_marked_rx_data(Uint8 **data, Uint16 *length);

void send_next_dce_break(void);
void dce_sync_tx_direct_mode(void);
void dce_sync_rx_direct_mode(void);
void end_of_dce_brk_rx(Uint16 length);
void dce_Open(void);
void dce_Close(void);
void dceUnderrun(void);

struct SegaOptionalInterface {
    void *(*open_db)(void);
    void *reserved_db;
    void (*close_db)(void *db);
    Uint8 *(*open_country_db)(void);
    void *reserved_country;
    void (*close_country_db)(void *db);
};

void *DspDbInitDataBase(void);

void DspDbRelease(void);

Uint16 DspDbGetRamFlexPcmVersion(void);

char *DspDbGetdpRamHeaderInfo(void);

void DspDbSetApi(struct SegaOptionalInterface *api);

void setup_timer(Uint32 *deadline, Uint32 ticks);
#define TICKS_PER_SECOND 100

char timer_expired(Uint32 deadline);

void utilStartMeasurementTimer(Uint32 *start);
Uint32 utilReadMeasurementTimer(Uint32 start);

void ini_link(void);

void link_made(void);
void re_configure_dce(void);

#define DCE_FORMAT_FF 100
#define DCE_FORMAT_FE 101
void configure_dce(Uint8 mode);
void re_configure_dte(void);
void configure_dte(Uint8 mode);

extern const char *const CodedMessages[134];
#define RESULT_OK 0
#define RESULT_CONNECT 1
#define RESULT_RING 2
#define RESULT_NO_CARRIER 3
#define RESULT_ERROR 4
#define RESULT_NO_DIALTONE 6
#define RESULT_BUSY 7
#define RESULT_NO_ANSWER 8
#define RESULT_CONNECT_38400 15
#define RESULT_CONNECT_57600 16
#define RESULT_CONNECT_115200 17
#define RESULT_RINGING 18
#define RESULT_CONNECT_230400 19
#define RESULT_CONNECT_64000 21
#define RESULT_CONNECT_460800 24
#define RESULT_CONNECT_691200 25
#define RESULT_CONNECT_921600 26
#define RESULT_CARRIER_300 40
#define RESULT_CARRIER_2400 47
#define RESULT_CONNECT_75TX_1200RX 62
#define RESULT_CONNECT_1200TX_75RX 63
#define RESULT_CARRIER_75TX_1200RX 64
#define RESULT_CARRIER_1200TX_75RX 65
#define RESULT_PROTOCOL_NONE 70
#define RESULT_PROTOCOL_V42 77
#define RESULT_PROTOCOL_MNP_REL 79
#define RESULT_CONNECT_128000 96
#define RESULT_TEST_FAILED 97
#define RESULT_TEST_PASSED 98
#define RESULT_CIRCUIT_BUSY 99
void send_coded_message(Uint8 code, const char *text);
void send_connect_message(void);
void send_carrier_message(void);
Uint8 get_dte_spd_mess(void);
void add_bis_secur(char **cursor);

void send_message(const char *text);
void send_message_in_current_mode(const char *text);
void message_byte_to_dte(Uint8 value);
void send_cr_lf(void);
void parity_adjust(Uint8 *byte);

void send_bps_message(Uint8 speed);

Uint32 ConvertTCISpeedToBps(Uint8 speed);
#define TCI_SPEED_300 1
#define TCI_SPEED_1200 2
#define TCI_SPEED_2400 3
#define TCI_SPEED_4800 4
#define TCI_SPEED_7200 5
#define TCI_SPEED_9600 6
#define TCI_SPEED_12000 7
#define TCI_SPEED_14400 8
#define TCI_SPEED_38400 27
#define TCI_SPEED_115200 51
#define TCI_SPEED_230400 53
#define TCI_SPEED_460800 54

#define DIAL_TONE_FILTER 0
#define CALL_PROGRESS_FILTER 1

void dp_set_handshake_tone_detector(Uint16 profile, Uint8 handshake);

Uint8 dp_filter_test(void);

#define DP_REG_STRIDE 4

union dp_byte {
    Uint8 byte;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_volume {
    Uint8 byte;
    struct {
        Uint8 level : 2;
        Uint8 : 6;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r02 {
    Uint8 byte;
    struct {
        Uint8 : 1;
        Uint8 tone_c : 1;
        Uint8 self_test : 1;
        Uint8 : 2;
        Uint8 rdl_far_looped : 1;
        Uint8 rdl_asked : 1;
        Uint8 v54pe : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r03 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 : 3;
        Uint8 unk_bit3 : 1;
        Uint8 : 1;
        Uint8 guard : 1;
        Uint8 guard_select : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r04 {
    Uint8 byte;
    struct {
        Uint8 : 3;
        Uint8 fifo : 1;
        Uint8 : 3;
        Uint8 short_train : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r05 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 : 2;
        Uint8 unk_bit4 : 1;
        Uint8 ceq : 1;
        Uint8 : 3;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_format {
    Uint8 byte;
    struct {
        Uint8 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 unk_low : 2;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r07 {
    Uint8 byte;
    struct {
        Uint8 rdl_enable : 1;
        Uint8 rdl : 1;
        Uint8 digital_loop : 1;
        Uint8 : 1;
        Uint8 analog_loop : 1;
        Uint8 : 1;
        Uint8 off_hook : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r08 {
    Uint8 byte;
    struct {
        Uint8 async : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 rdl_release : 1;
        Uint8 rdl_grant : 1;
        Uint8 rdl_request : 1;
        Uint8 retrain : 1;
        Uint8 rts : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r09 {
    Uint8 byte;
    struct {
        Uint8 no_answer_tone : 1;
        Uint8 : 1;
        Uint8 dtmf : 1;
        Uint8 originate : 1;
        Uint8 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r0a {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 flag : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 : 2;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_tones {
    Uint8 byte;
    struct {
        Uint8 tone_a : 1;
        Uint8 tone_b : 1;
        Uint8 tone_c : 1;
        Uint8 answer_2100 : 1;
        Uint8 answer_2225 : 1;
        Uint8 : 1;
        Uint8 unk_bit1 : 1;
        Uint8 : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r0c {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 unk_bit2 : 1;
        Uint8 rx_waiting : 1;
        Uint8 unk_bit0 : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_r0d {
    Uint8 byte;
    struct {
        Uint8 : 2;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 unk_bit3 : 1;
        Uint8 : 1;
        Uint8 tx_room : 1;
        Uint8 : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_speed {
    Uint8 byte;
    struct {
        Uint8 retrain : 1;
        Uint8 : 1;
        Uint8 renegotiation : 1;
        Uint8 rate : 5;
    } bit;
    struct {
        Uint8 : 4;
        Uint8 rate : 4;
    } old;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_status {
    Uint8 byte;
    struct {
        Uint8 dcd : 1;
        Uint8 unk_bit6 : 1;
        Uint8 cts : 1;
        Uint8 dsr : 1;
        Uint8 ring : 1;
        Uint8 looping : 1;
        Uint8 : 1;
        Uint8 rdl_signal : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_tx_level {
    Uint8 byte;
    struct {
        Uint8 attenuation : 4;
        Uint8 : 2;
        Uint8 clock : 2;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};
#define TX_CLOCK_LOOP 3

union dp_r15 {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 unk_bit5 : 1;
        Uint8 unk_bit4 : 1;
        Uint8 auto_mode : 1;
        Uint8 renegotiate : 1;
        Uint8 unk_bit1 : 1;
        Uint8 rate_range : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_dtmf {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 tone_on : 1;
        Uint8 : 1;
        Uint8 digit_ready : 1;
        Uint8 digit : 4;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_ram_control {
    Uint8 byte;
    struct {
        Uint8 busy : 1;
        Uint8 high : 1;
        Uint8 write : 1;
        Uint8 : 1;
        Uint8 address : 4;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_irq {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 tx_irq : 1;
        Uint8 : 1;
        Uint8 tx_empty : 1;
        Uint8 rx_irq : 1;
        Uint8 : 1;
        Uint8 rx_full : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

union dp_control {
    Uint8 byte;
    struct {
        Uint8 unk_bit7 : 1;
        Uint8 unk_bit6 : 1;
        Uint8 : 1;
        Uint8 status_irq : 1;
        Uint8 new_status : 1;
        Uint8 unk_bit2 : 1;
        Uint8 : 1;
        Uint8 newc : 1;
    } bit;
    Uint8 stride[DP_REG_STRIDE];
};

struct dp_registers {
    union dp_byte rx_data;
    union dp_volume volume;
    union dp_r02 r02;
    union dp_r03 r03;
    union dp_r04 r04;
    union dp_r05 r05;
    union dp_format format;
    union dp_r07 r07;
    union dp_r08 r08;
    union dp_r09 r09;
    union dp_r0a r0a;
    union dp_tones tones;
    union dp_r0c r0c;
    union dp_r0d r0d;
    union dp_speed speed;
    union dp_status status;
    union dp_byte tx_data;
    union dp_byte r11;

    union dp_byte conf;
    union dp_tx_level tx_level;

    union dp_byte abcode;
    union dp_r15 r15;
    union dp_byte r16;
    union dp_byte r17;

    union dp_byte ram_data;
    union dp_byte ram_data_high;
    union dp_byte r1a;
    union dp_dtmf dtmf;

    union dp_byte ram_addr;
    union dp_ram_control ram_control;
    union dp_irq irq;
    union dp_control control;
};

#define CONF_CLASS 0xf0
#define CONF_V32 0x70
#define CONF_K56 0x90
#define CONF_V34 0xc0
#define CONF_V90 0xe0

#define CONF_V32BIS_14400 0x76

#define CONF_V21 0xa0

#define CONF_AUTO 0xaa

#define CONF_TONE 0x80
#define CONF_DIAL 0x81
#define CONF_SILENCE 0x83

#define MOD_BELL 0x01
#define MOD_V21 0x02
#define MOD_V23 0x04
#define MOD_V22 0x08
#define MOD_V22BIS 0x10
#define MOD_V32 0x20
#define MOD_V32BIS 0x40
#define MOD_V34 0x80
#define MOD_K56 0x100
#define MOD_V90 0x200

#define MOD_UNKNOWN 0x8000

#define MOD_TRELLIS 0x800000UL

#define DP_ERR_RESET 1100
#define DP_ERR_RESET_TX 1120
#define DP_ERR_IDLE 1160
#define DP_ERR_ASYNC 1220
#define DP_ERR_ABCODE 1240
#define DP_ERR_DOWNLOAD 1250
#define DP_ERR_TEST_NEWC 1260
#define DP_ERR_ANALOG_LOOP 1270
#define DP_ERR_DIGITAL_LOOP 1290
#define DP_ERR_RAM_READ 1300
#define DP_ERR_RAM_WRITE 1310
#define DP_ERR_NEWC 1330
#define DP_ERR_SYNC_CTS_OFF 1340
#define DP_ERR_SYNC_CTS_ON 1350
#define DP_ERR_SYNC_DRAIN 1360
#define DP_ERR_ASYNC_CTS_OFF 1370
#define DP_ERR_ASYNC_CTS_ON 1380
#define DP_ERR_DISABLE_CTS_OFF 1390
#define DP_ERR_DISABLE_CTS_ON 1400
#define DP_ERR_INTERRUPT 1470

struct rc_flags {
    Uint8 unk_0_7 : 1;

    Uint8 retraining : 1;
    Uint8 renegotiating : 1;

    Uint8 retrain_started : 1;

    Uint8 renegotiation_started : 1;

    Uint8 renegotiation_retrained : 1;

    Uint8 training_progressed : 1;
    Uint8 : 1;

    Uint8 rdl_enabled : 1;
    Uint8 training_table_written : 1;
    Uint8 v34_measurement_configured : 1;

    Uint8 saved_rate_range : 1;
    Uint8 unk_1_3 : 1;

    Uint8 v32bis_fallback_checked : 1;

    Uint8 ceq_checked : 1;
    Uint8 unk_1_0 : 1;
    Uint8 unk_2_7 : 1;
    Uint8 unk_2_6 : 1;
    Uint8 unk_2_5 : 1;
    Uint8 unk_2_4 : 1;

    Uint8 tx_irq_deferred : 1;

    Uint8 saved_tx_irq : 1;
    Uint8 saved_rx_irq : 1;
    Uint8 saved_status_irq : 1;
    Uint8 : 1;
    Uint8 unk_3_6 : 1;

    Uint8 saved_fifo : 1;

    Uint8 in_interrupt : 1;

    Uint8 rx_only : 1;
    Uint8 tx_only : 1;

    Uint8 interrupt_on_carrier_loss : 1;
    Uint8 carrier_seen : 1;
    Uint8 : 8;
};

struct k56_flags {

    Uint8 auto_conf : 1;
    Uint8 keep_v34_rate_limits : 1;
    Uint8 v90_download : 1;
    Uint8 unk_0_4 : 1;
    Uint8 v34_download : 1;
    Uint8 fallback_limits_set : 1;
    Uint8 unk_0_1 : 1;
    Uint8 unk_0_0 : 1;
    Uint8 unk_1_7 : 1;

    Uint8 k56_as_v34 : 1;
    Uint8 v90_as_v34 : 1;
    Uint8 v90_modulation_checked : 1;
    Uint8 in_k56_training_window : 1;
    Uint8 k56_equalizer_checked : 1;

    Uint8 post_v8_download : 1;
    Uint8 unk_1_0 : 1;
    Uint8 training_control_cleared : 1;
    Uint8 receive_limit_adjusted : 1;
    Uint8 v34_retrain_counted : 1;
    Uint8 measure_eqm : 1;
    Uint8 fallback_requested : 1;
    Uint8 training_rate_programmed : 1;
    Uint8 : 2;
    Uint8 unk_3_7 : 1;
    Uint8 v90_state72_adjusted : 1;

    Uint8 b11_timing : 1;
    Uint8 k56_capabilities_checked : 1;
    Uint8 v8_parameter_checked : 1;
    Uint8 v8_workaround_enabled : 1;

    Uint8 renegotiation_timer_set : 1;
    Uint8 v34_progress_timer_set : 1;
    Uint8 v34_stall_recovery_started : 1;
    Uint8 v34_stall_command_sent : 1;
    Uint8 : 6;
};

struct k56flexinfotag {
    Uint16 unk_0;
    Uint8 unk_2;
    Uint8 unk_3;
    Uint8 unk_4;
};

extern volatile struct dp_registers *rcdpi;
extern struct rc_flags rcflags;
extern struct k56_flags k56flags;

#define HANDSHAKE_FAILED 7
#define HANDSHAKE_CONNECTED 32
extern Uint8 handshake_status;

extern Uint8 Wa5State;

extern Uint8 volume_state;

extern Uint8 MaxV34TransmitSpeed;
extern Uint8 MaxK56TransmitSpeed;
extern Uint8 MaxV34ReceiveSpeed;
extern Uint8 MaxK56ReceiveSpeed;
extern Uint8 MaxV90ReceiveSpeed;

extern Uint8 AgressivityLevel;

extern Uint8 K56options;

#define UNITY_GAIN 0x4000

extern Uint16 TxLevelGain;

extern Uint16 rate_seq_R1;
extern Uint16 rate_seq_R2;
extern Uint16 rate_seq_R3;
extern Uint16 e_seq;

extern Uint16 K56_training_cnt;

void dp_reset_data_pump(void);

/* the binary reads neither of the two bytes SA2's prototype takes; dp_reset_data_pump still passes them */
void dp_init_data_pump();

char dp_test(void);

void dp_set_originate(void);
void dp_set_answer(void);
void dp_set_ceq(Uint8 on);

void dp_set_v13(void);
void dp_disable_v25_answer_tone(void);

#define LEVEL_OFFSET 3
#define MOST_ATTENUATION 15

void dp_set_tx_level(Uint8 level);

#define GUARD_TONE_NONE 0
#define GUARD_TONE_FIRST 1
#define GUARD_TONE_SECOND 2
void dp_set_guard_tone(Uint8 tone);

#define HEARD_2100HZ 1
#define HEARD_2225HZ 2
#define HEARD_1300HZ 3

Uint8 dp_answer_tone_filter_test(void);

void dp_start_tone_generator(Uint16 frequency);

void dp_stop_tone_generator(void);

void dp_set_dtmf(Uint8 level, Uint8 table);

void dp_set_pulse(void);

void dp_set_dtmf_duration(Uint16 on_time, Uint16 off_time);

void dp_set_make_break_ratio(Uint16 make, Uint16 brk, Uint16 pause);

void dp_set_dial_mode(void);

char dp_ready_to_dial(void);

void dp_dial_number(Uint8 digit);

#define RATE_V34_MIN 5
#define RATE_V34_MAX 32
#define RATE_V90_RX_MIN 24
#define RATE_V90_RX_MAX 56

#define RATE_75 1
#define RATE_300 2
#define RATE_600 3
#define RATE_1200 4
#define RATE_2400 5
#define RATE_4800 6
#define RATE_9600 8
#define RATE_14400 12
#define RATE_32000 30
#define RATE_56000 56

void dp_set_modulation_type(Uint32 mask, Uint8 min_rate, Uint8 max_rate,
                            Uint8 min_rx_rate, Uint8 max_rx_rate);

void dp_init_handshake(void);

#define TRAIN_PENDING 1
#define TRAIN_RUNNING 2
#define TRAIN_CONNECTED 3
#define TRAIN_RENEGOTIATED 4
#define TRAIN_FAILED 5

Uint8 dp_monitor_handshake(void);

void dp_get_modulation_type(Uint32 *mask, Uint8 *tx_rate, Uint8 *rx_rate);

Uint32 dp_get_rate_sequence(void);

Uint32 dp_get_v8_status(void);

/* the binary reads no argument */
void dp_set_v8_ci();

void dp_set_v8_parameters(Uint8 parameters);

#define V34_ALLOW_K56_V90 0x01

void dp_set_v34_parameters(Uint32 parameters);

Uint16 dp_read_rec_level(void);

Uint16 dp_read_eqm(void);

char dp_carrier_detect(void);

Uint8 dp_energy_on_line(Uint8 level);

Uint8 dp_snr_ratio(void);

Uint16 dp_read_round_trip_delay(void);

Uint16 dp_read_near_echo_level(void);

Uint16 dp_read_far_echo_level(void);

void dp_set_ring_periods(Uint8 on, Uint8 off);

char dp_test_ring(void);
void dp_off_hook(void);
void dp_on_hook(void);

/* the binary reads no argument */
void dp_set_sync_mode();

void dp_set_async_mode(void);
char dp_get_dsr(void);

void dp_enter_local_analog_loop(void);

char dp_monitor_local_analog_loop(Uint16 *errors);

void dp_enable_rdl(void);

void dp_disable_rdl(void);

void dp_enter_remote_digital_loop(void);

#define LOOP_CHANGING 1
#define LOOP_RUNNING 2

Uint8 dp_monitor_rdl_response(Uint16 *errors);

void dp_stop_remote_digital_loop(void);

void dp_enter_self_test(void);

void dp_enter_local_digital_loop(void);

void dp_stop_local_digital_loop(void);

Uint8 dp_monitor_remote_rdl(void);

void dp_init_V90_fast_retrain(void);

void dp_init_retrain(Uint8 min_rate, Uint8 max_rate, Uint8 min_rx_rate,
                     Uint8 max_rx_rate);

void dp_init_rate_renegotiation(Uint8 min_rate, Uint8 max_rate);

#define DETECT_RETRAIN 1
#define DETECT_RENEGOTIATION 2

Uint8 dp_detect_retrain(void);

Uint8 dp_monitor_retrain(void);

Uint16 read_dp_ram(Uint16 address, Uint8 width);

void write_dp_ram(Uint16 address, Uint16 value, Uint8 width);

#define RAM_EQM 0x20c
#define RAM_BAUD 0x2e3
#define RAM_RX_RATE 0x2e4
#define RAM_TX_RATE 0x2e5
#define RAM_V34_RATES 0x382
#define RAM_RATE_RANGE_CONTROL 0x3a5
#define RAM_MAX_RX_RATE 0x604
#define RAM_MAX_TX_RATE 0x605

void init_biquad_cc(Uint16 base, Uint16 b0, Uint16 b1, Uint16 b2, Uint16 a1,
                    Uint16 a2);

void init_biquad_parameter_cc(Uint16 detector, Uint16 at_ba0, Uint16 at_aa0,
                              Uint16 at_ab8, Uint16 at_bb8);
#define TONE_DETECTOR_A 0
#define TONE_DETECTOR_B 1
#define TONE_DETECTOR_C 2
#define TONE_DETECTORS 3

#define TONE_A_FILTER 0x0aa1
#define TONE_B_FILTER 0x0aa7
#define TONE_C_FILTER 0x0aad
#define SECOND_FILTER 0x0100

#define TONE_C_PASS_FILTER 0x0ab2

void init_tonec_cc(void);

void newc(void);

void dp_analyzer(void);

void dp_enable_data_mode(Uint8 mode, Uint8 option, Uint8 speed);

void dp_disable_data_mode(void);

void dp_enable_tx_irqs(void);

void dp_disable_tx_irqs(void);

char dp_tx_irqs_enabled(void);

char dp_get_rx_data_byte(Uint8 *byte);

char dp_ready_to_tx_data(void);
void dp_tx_data_byte(Uint8 byte);

void dp_fill_tx_fifo(void);

Uint32 dp_get_tx_fifo_empty_time(void);

void dp_interrupt(void);

void dp_start_sending_clear_down(void);

char dp_is_clear_down_sent(void);

Uint32 dp_read_ram_location(Uint16 address);

Uint16 dp_report_fw(void);

void dp_get_avail_mod_type(Uint32 *mask, Uint8 *rate);

void dp_transmit_PTT(Uint8 mode, Uint8 guard, Uint8 level);

void dp_set_volume(Uint8 volume);

Uint8 dp_get_tx_bit_rate(void);
Uint8 dp_get_rx_bit_rate(void);

void InitWaVariables(void);

void MonitorV8(void);

Uint32 V90GetRemoteCaps(void);

void MonitorV90Train(void);
void MonitorK56Train(void);
void MonitorV34Train(void);
void MonitorV32Train(void);

void MonitorV34RR(void);
void MonitorV90RR(void);

void WaV34Disc(void);

void MonitorABcode(void);

struct Slimit {
    Uint8 reg;
    Uint8 initial;
    Uint8 minimum;
    Uint8 maximum;
};
#define END_LIMITS 0xff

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

#define ALLOW_TONE_DIALING 0x0001
#define ALLOW_PULSE_DIALING 0x0002
#define ALLOW_BLIND_DIALING 0x0004
#define ALLOW_AUTO_PULSE 0x0008
#define CHECK_LINE_IN_USE 0x0010
#define SEND_CALLING_TONE 0x0020
#define KEEP_CALLING_TONE 0x0040
#define ALLOW_S35 0x0080
#define MUTE_PULSE_DIALING 0x0100
#define COUNTRY_GUARD_TONE 0x0200
#define SECOND_GUARD_TONE 0x0400
#define DETECT_BUSY 0x0800
#define DETECT_RINGBACK 0x1000
#define DETECT_CONGESTED 0x2000
#define DETECT_UNOBTAINABLE 0x4000
#define OFF_HOOK_IS_H9 0x8000

#define RAISE_S0_1 0x0001
#define EARTH_RELAY_DIALING                                                    \
    0x0002
#define BLIND_DIAL_DELAY 0x0004
#define W_WAITS_S6 0x0008
#define FORCE_DTR_HANGUP 0x0010
#define TAKE_OVER_LINE 0x0020
#define NO_STORED_LENGTH_CHECK                                                 \
    0x0040
#define SHORT_RING_PULSES 0x0200
#define REFUSE_PTT_TESTS 0x0400
#define IGNORE_HOOK_FLASH 0x0800
#define STRETCH_PULSES 0x1000
#define RAISE_S0_2 0x2000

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

void CountryDbGetData(Uint8 code, Uint8 *database, struct country_st *country,
                      struct Slimit *limits);

Uint8 *getCountryCodeFromArrayAndConvert(struct country_st *country,
                                         Uint8 *source);
void copyUINT8(Uint8 *dest, Uint8 *source, Uint32 length);

void LeToBeCopyUINT16(Uint8 *dest, Uint8 *source);
void LeToBeCopyUINT32(Uint8 *dest, Uint8 *source);

struct Sys_Time {
    Uint16 year;
    Uint8 month;
    Uint8 day;
    Uint8 hour;
    Uint8 minute;
    Uint8 second;
};

extern void osifHookDataPumpIntr(char hook, void (*func)(void *));

extern void osifHookTimerIntr(char hook, void (*func)(void *));

Uint32 osifGet10msCount(void);

void osifGetSystemTime(struct Sys_Time *time);

void targetSetOptApi(struct SegaOptionalInterface *api);

void targetOpen(void);

void targetClose(void);

char target_test_dp(void);

void break_check(void);

void target_dpNeedsHookControl(Uint8 on);

void target_dp_reset(char reset);

void data_pump_error(Uint32 code);

volatile struct dp_registers *targetGetComMemInterfaceAddr(void);

extern void target_InstallDpIrq(void (*handler)(void));

Uint8 target_HwFault(void);

void target_set_country(Uint8 code);
char target_check_country(Uint8 code);
void targetGetCountryInfo(Uint8 code, struct country_st **record,
                          struct Slimit **limits);

void target_control(Uint8 phase);

char li_get_lcs(void);
char li_get_ring(void);
void li_set_hook(Uint8 on);
void li_set_mute(char on);
void li_set_pulse(Uint8 on);
void li_set_rj11(char on);
void target_dip_switch(Uint8 *registers);
void target_test_pin(Uint8 pin, Uint8 state);
char target_get_TD(void);
void target_local_digital_loop(char on);
void target_set_TCI_timer(Uint16 ticks);
void target_set_volume(Uint8 level);
char target_set_analog(Uint8 on);
void target_apply_extclk(Uint8 transmit, Uint8 receive);
void target_remove_extclk(void);
void led_control(void);
void set_direct_sync_interface(void);
void set_direct_async_interface(void);
void set_normal_interface(void);
void set_v25bis_sync_interface(void);
void disc_dce_clocks(void);
void connect_dce_clocks(void);
void disc_dce_tx_rx(void);
void connect_dce_tx_rx(void);
void SET_75BPS_TX(Uint8 on);
void SET_75BPS_RX(void);
void RESTART_SYSTEM(void);
char *target_id(void);
char *target_send_dp_version(void);
void target_message(char *text);
void targetSetComMemInterfaceAddr(Uint32 address);
void targetReadCurrentSregistersFile(void);
void targetSaveCurrentSregistersFile(void);
void targetReadCurrentFaxFrameFile(void);
void targetSaveCurrentFaxFrameFile(void);
Uint32 targetGetRealTimeClock(void);
Uint32 Compute_YYYYMM_to_seconds(volatile struct Sys_Time date);
char IsBissextile(char year);
char targetIsDpIrqInstalled(void);
void target_set_earth_relay(Uint8 on);
Uint8 targetGetCountryCode(void);
Uint8 targetGetDAA_Type(void);

extern const Uint8 invert_byte_table[256];
extern const Uint8 S23_to_fmt[4];

void convert_value_to_ascii(Uint32 value, Uint8 base, Uint8 width,
                            char *buffer);
Uint8 is_hex_number(Uint8 character);
void update_SS22(void);
void update_S44(void);
void update_OIS(void);

#define RESET_KEEP_PUMP 0xfd
#define RESET_DTR 0xfe
#define RESET_POWER_UP 0xff
void modem_reset(Uint8 mode);

void init_on_line(void);
void umCarrierDetected(void);
void modem_connect(void);
void carrier_lost(void);
void go_off_line(void);

void force_h0_cmd(void);
void force_a_cmd(void);
void force_d_cmd(void);
void force_z_cmd(void);
void force_DS_cmd(Uint8 number);
void force_o_cmd(void);
void enter_escape_mode(void);
void set_on_line_cmd(void);
void set_command_mode(void);
void set_dte_for_message(void);
void adj_spk_level(void);
void redial_monitor(void);
void GetXonXoffValues(Uint8 *xon, Uint8 *xoff);
Uint8 dtr_monitor(void);
void escape_seq_monitor(void);
void rts_monitor(void);

struct v25ter_config {
    Uint16 reserved : 8;
    Uint16 bit7 : 1;
    Uint16 bit6 : 1;
    Uint16 bit4 : 1;
    Uint16 bit5 : 1;
    Uint16 bit3 : 1;
    Uint16 bit2 : 1;
    Uint16 bit1 : 1;
    Uint16 bit0 : 1;
};

Uint8 v25terReadCommand(Uint8 **command);

#define V25TER_OK 1
#define V25TER_SILENT 2
#define V25TER_ERROR 3
#define V25TER_WAIT_COMMAND 4
#define V25TER_WAIT_LINE 5
void send_message_to_dte(char *text);

void v25terRemoveModNotAuthorised(Uint32 *modulations, Uint8 min_tx,
                                  Uint8 max_tx, Uint8 min_rx, Uint8 max_rx);
void v25terUpdateV25terPar(void);
struct v25ter_config v25terReportConf(void);

Uint32 v25terFindMaxBit(Uint32 mask);

#define HANDSHAKE_AUTO_MODE 0x01
#define HANDSHAKE_RATE_RANGE 0x02

#define READY_1C 0xea3c
#define READY_1A 0x5536

#define TICKS(ms) ((ms) / 10)

#define DP_TIMEOUT TICKS(500)

#define RAM_SELF_TEST 0x0a5
#define RAM_ERRORS 0x0a7
#define RAM_DTMF_ON 0x218
#define RAM_DTMF_OFF 0x219
#define RAM_PULSE_PAUSE 0x21a
#define RAM_PULSE_BREAK 0x21c
#define RAM_PULSE_MAKE 0x22c
#define RAM_ROUND_TRIP 0x239
#define RAM_EQM10 0x26f
#define RAM_TONE_1 0x280
#define RAM_TONE_2 0x282
#define RAM_V32_RATES 0x2c0
#define RAM_DTMF_ON_HIGH 0x2db
#define RAM_DTMF_OFF_HIGH 0x2dc
#define RAM_V8_STATUS 0x302
#define RAM_V34_CONF 0x309
#define RAM_TX_GAIN 0x3da
#define RAM_V90_CONF 0x6a2
#define RAM_K56_EQM 0x810
#define RAM_RX_POWER 0xa00
#define RAM_FAR_ECHO 0xb52

#define V90_ATTENUATION 12

#define V32BIS_RATES 0x0880

#define V32_BAUD 2400

#define BAUD_NONE 10

#define EQM10_OK 10

#define INTERRUPT_REPEATS 50

#define FORMAT_SPIN 1000

#define RDL_NONE 0
#define RDL_LOOPED 2
#define RDL_ASKED 4
#define RDL_FAR_ASKED 5
#define RDL_FAR_LOOPED 6
#define RDL_PUMP_LOOPED 7
#define RDL_ENDING 8

struct byte_pair {
    Uint8 key;
    Uint8 value;
};

struct word_pair {
    Uint16 key;
    Uint16 value;
};

/* the lowest reading of each of dp_snr_ratio's grades 1 to 3. a reading
 * below grade_1 is grade 0 */
struct byte_grades {
    Uint8 grade_1;
    Uint8 grade_2;
    Uint8 grade_3;
};

struct word_grades {
    Uint16 grade_1;
    Uint16 grade_2;
    Uint16 grade_3;
};

/* the registers dp_hardware_reset reads as the pump comes up. ready_1c
 * holds registers 0x1c and 0x1d, the first in its low byte, and ready_1a
 * holds 0x1a and 0x1b. nothing reads the unk_ fields */
struct dp_reset_info {
    Uint16 ready_1c;
    Uint16 ready_1a;
    Uint16 unk_4;
    Uint16 unk_6;
    Uint8 unk_8;
    Uint8 unk_9;
    Uint16 unk_a;
    Uint16 unk_c;
    Uint16 unk_e;
    Uint16 unk_10;
    Uint16 unk_12;
    Uint16 unk_14;
    Uint16 unk_16;
    Uint16 unk_18;
};

/* dp_snr_ratio's grades, a row for each AgressivityLevel. snr_byte_grades
 * grades RAM_EQM10. for K56flex and V.90, bit 0 of K56options picks
 * snr_word_grades_1 or snr_word_grades_0, which hold the same rows */
extern const struct byte_grades snr_byte_grades[3];
extern const struct word_grades snr_word_grades_1[3];
extern const struct word_grades snr_word_grades_0[3];
/* the pump's code for each digit dp_dial_number takes. digits 10 to 13 take
 * the codes dp_detect_dtmf reads as A to D. digits 14 and 15 take those it
 * reads as * and # */
extern const Uint8 dtmf_codes[16];
/* the gain, in TxLevelGain's units, for each dB of attenuation past
 * MOST_ATTENUATION, from 1 dB to 25 dB */
extern const Uint16 tx_gains[25];
/* the words dp_set_dtmf writes at RAM 0x29b and 0x29d, by attenuation in
 * dB. dtmf_29b_N holds table N's words for 0x29b, and dtmf_29d_N those for
 * 0x29d */
extern const Uint16 dtmf_29b_1[17];
extern const Uint16 dtmf_29d_1[17];
extern const Uint16 dtmf_29b_2[17];
extern const Uint16 dtmf_29d_2[17];
extern const Uint16 dtmf_29b_3[17];
extern const Uint16 dtmf_29d_3[17];
/* each pair of v32_max_masks gives the mask of the V.32 rates a highest rate
 * allows. each pair of v32_min_masks gives those a lowest rate allows. for
 * MOD_V32BIS, select_conf writes the rates both allow at RAM_V32_RATES */
extern const struct word_pair v32_max_masks[5];
extern const struct word_pair v32_min_masks[5];
/* each pair of v34_max_masks gives the mask of the V.34 rates a highest rate
 * allows. each pair of v34_min_masks gives those a lowest rate allows.
 * select_conf writes the rates they allow at RAM_V34_RATES */
extern const struct word_pair v34_max_masks[15];
extern const struct word_pair v34_min_masks[15];
/* the pump's index of each rate code of V.34, of K56flex and of V.90 */
extern const struct byte_pair v34_rate_indexes[15];
extern const struct byte_pair k56_rate_indexes[14];
extern const struct byte_pair v90_rate_indexes[22];
/* the V.34 symbol rate in baud of each index in RAM_BAUD */
/* @bug logic: gives index 1 a rate of 1000 baud, where V.34's symbol rate is
 * 2743, at 0x0cb03bd0 */
extern const Uint32 symbol_rates[6];

/* the rate code of each index in RAM_RX_RATE and RAM_TX_RATE, or 0xff for
 * none */
extern Uint8 v34_rates[15];
extern Uint8 k56_rates[15];
extern Uint8 v90_rates[24];

extern volatile struct dp_registers *rcdpi;
extern struct rc_flags rcflags;
extern struct k56_flags k56flags;
extern Uint8 handshake_status;
extern Uint8 Wa5State;
extern Uint8 volume_state;
extern Uint8 MaxV34TransmitSpeed;
extern Uint8 MaxK56TransmitSpeed;
extern Uint8 MaxV34ReceiveSpeed;
extern Uint8 MaxK56ReceiveSpeed;
extern Uint8 MaxV90ReceiveSpeed;
extern Uint8 AgressivityLevel;
extern Uint8 K56options;
extern Uint16 TxLevelGain;
extern Uint16 rate_seq_R1;
extern Uint16 rate_seq_R2;
extern Uint16 rate_seq_R3;
extern Uint16 e_seq;
extern Uint16 K56_training_cnt;

/* the member exports these names, though no header of the SDK declares
 * them */
/* NOLINTBEGIN(misc-use-internal-linkage) */
/* the parameters dp_set_v34_parameters last took */
extern Uint32 v34options;
/* the copy of info dp_set_K56_parameters last took */
extern struct k56flexinfotag K56flexRemoteInfo;
extern Uint16 rate_mask;
/* 1 from dp_init_handshake until dp_monitor_handshake sees a connection */
extern Uint8 handshake_flag;
/* the remote digital loop's phase, an RDL_ value */
extern Uint8 dp_rdl_phase;
/* 1 while dp_detect_dtmf has heard a DTMF tone whose digit it awaits */
extern char dtmf_tone_detected;
extern Uint8 v8bis_dual_detected;
extern Uint8 v8bis_signal_detected;
extern Uint8 tst_initial_ASYN;
/* r02's v54pe from before a remote digital loop began */
extern Uint8 tst_initial_V54PE;
/* tx_level's clock from before a local digital loop began */
extern Uint8 tst_initial_TXCLK;
/* the time dp_detect_v21_fax waits until, as setup_timer sets it */
extern Uint32 detect_v21_timer;
/* the frequency in hertz that dp_set_tone_detector gave each of tone
 * detectors A, B and C, or 0 */
extern Uint16 filter_freq[TONE_DETECTORS];
/* 1 once set_tone_c_1650 has set tone detector C to 1650 Hz, until
 * init_tonec_cc or dp_init_data_pump clears it */
extern char tonec_at_1650;
/* nothing sets tonec_at_2100 to other than 0 */
extern char tonec_at_2100;

char dp_hardware_reset(void);
void dp_go_to_stop_mode(void);
void dp_enable_v25_answer_tone(void);
void dp_set_short_train(Uint8 on);
void dpSetCallerId(char on);
void dp_reset_tone_detectors(void);
void dp_set_call_progress_tone_detector(void);
char dp_set_tone_detector(Uint16 frequency);
char dp_test_tone_detector(Uint16 frequency);
void dp_set_dtmf_detector(void);
char dp_detect_dtmf(Uint8 *digit);
void dp_stop_dial_number(void);
void dp_set_idle(void);
void dp_set_K56_parameters(Uint8 options, struct k56flexinfotag *info);
/* the binary reads no argument */
void dp_set_rts_cts_delay();
void dp_set_rts_off(void);
void dp_set_rts_on(void);
char dp_get_cts(void);
char dp_get_dcd(void);
void dp_stop_local_analog_loop(void);
void dp_abort_retrain(void);
void dp_set_v21_detector_fax(void);
char dp_detect_v21_fax(void);
char dp_detect_v21_in_high_speed_fax(void);
char dp_facsimile_data_mode(void);
char dp_test_irq_pending(void);
Uint8 dp_get_eqm10(void);
/* the binary reads neither argument SA2's prototype takes */
char dp_will_eqm_be_ok();
Uint8 dp_get_rx_baud_rate(void);
/* the binary forwards read_dp_ram's word in r0 and no caller reads it: void, with the reading kept in a
 * local so that SHC keeps the call and return of the original rather than a tail jump */
void dp_get_tx_baud_rate(void);
/* NOLINTEND(misc-use-internal-linkage) */

extern struct dp_reset_info reset_info;
/* dp_analyzer calls target_dpNeedsHookControl only while dat_0cb7039e is 0,
 * and nothing sets it to other than 0 */
extern char dat_0cb7039e;
extern Uint8 dat_0cb7039f;
/* the periods dp_set_ring_periods last took */
extern Uint8 ring_on;
extern Uint8 ring_off;
extern Uint8 dat_0cb703a2[6];
/* the time 100 ms after the pump takes the last pulse digit, when dp_analyzer
 * passes 0 to target_dpNeedsHookControl */
extern Uint32 pulse_timer;
/* nothing sets dat_0cb703ac but to 0 */
extern char dat_0cb703ac;
/* the parameters dp_enable_data_mode last took, with which
 * dp_monitor_retrain turns data mode on again */
extern Uint8 data_mode;
extern Uint8 data_option;
extern Uint8 data_speed;
/* the time at which dp_analyzer turns tx_irq back on, once rcflags'
 * tx_irq_deferred is set. nothing sets it, so the time has always passed */
extern Uint32 tx_irq_timer;
/* 1 once dp_start_sending_clear_down has started a clear down, and 0 once
 * it found none to start */
extern char clear_down_started;
/* how many tone detectors dp_set_tone_detector has set, 0 to 3 */
extern Uint8 tone_detectors_set;
/* nothing sets dat_0cb703b6, so dp_read_far_echo_level returns 50 */
extern Uint8 dat_0cb703b6;
/* the level dp_set_tx_level last took */
extern Uint8 tx_level;
/* how the handshake chooses: HANDSHAKE_AUTO_MODE and HANDSHAKE_RATE_RANGE
 * set r15's auto_mode and rate_range */
extern Uint8 handshake_options;
/* what read_rate_sequence last read, for dp_get_rate_sequence */
extern Uint32 rate_sequence;
/* a time 5 seconds ahead, as dp_init_data_pump, dp_test_ring and dp_on_hook
 * set it */
extern Uint32 hook_timer;
/* the time dp_monitor_retrain waits until, 20 ms after a renegotiation's
 * carrier returns */
extern Uint32 retrain_timer;
/* how many retrains and renegotiations this side started, and how many the
 * far end did */
extern Uint32 retrains_started;
extern Uint32 renegotiations_started;
extern Uint32 retrains_seen;
extern Uint32 renegotiations_seen;
/* the time 2 seconds into an originating handshake. dp_monitor_handshake may
 * move configuration 0x4c to CONF_V32BIS_14400 before it, or CONF_AUTO after
 * it, once a handshake */
extern Uint32 handshake_timer;
/* the time dp_start_sending_clear_down's clear down runs until */
extern Uint32 clear_down_timer;
/* the time 3 seconds after a V.90 connection, when dp_analyzer clears RAM
 * 0xb11 */
extern Uint32 b11_timer;
/* what read_v8_status read as the last handshake connected, for
 * dp_get_v8_status. dp_init_handshake clears it outside a fax configuration */
extern Uint32 v8_status;
/* the time each wait for the pump gives up at */
extern Uint32 dp_timer;

void read_rate_sequence(char trained);
char is_fax_conf(void);
Uint32 read_v8_status(void);
void write_biquad(Uint16 base, Uint16 b0, Uint16 b1, Uint16 b2,
                         Uint16 a1, Uint16 a2);
void write_tone_detector(Uint16 detector, Uint16 at_ba0, Uint16 at_aa0,
                                Uint16 at_ab8, Uint16 at_bb8);
void set_tone_c_1650(void);

/* unhook the pump's interrupt handler, and reset the pump in up to three
 * tries. each try holds the reset for 40 ms. it then gives the pump 150 ms to
 * come up and set tx_empty. return 1 once those 150 ms have passed. where no
 * try brings the pump up, report DP_ERR_RESET and return 0. where tx_empty
 * stays clear, report DP_ERR_RESET_TX and return 0 */
char modem_dp_hardware_reset(void)
{
    Uint8 tries = 3;
    Uint8 failed = 0;
    /* @hack spelling: the registers read through reg, a pointer stepped a
     * register at a time, where rcdpi's fields would do */
    const volatile Uint8 *reg;

    target_InstallDpIrq(NULL);
    while (tries) {
        target_dp_reset(1);
        setup_timer(&dp_timer, TICKS(40));
        while (!timer_expired(dp_timer)) {
        }
        target_dp_reset(0);
        setup_timer(&dp_timer, TICKS(150));
        for (;;) {
            if (timer_expired(dp_timer)) {
                failed = 1;
                break;
            }
            reg = &rcdpi->r1a.byte;
            reset_info.ready_1a = *reg;
            reg += DP_REG_STRIDE;
            reset_info.ready_1a |= *reg << 8;
            reg += DP_REG_STRIDE;
            reset_info.ready_1c = *reg;
            reg += DP_REG_STRIDE;
            reset_info.ready_1c |= *reg << 8;
            if (reset_info.ready_1c == READY_1C ||
                reset_info.ready_1a == READY_1A) {
                break;
            }
        }
        tries--;
        if (failed) {
            if (tries) {
                failed = 0;
            }
        } else {
            tries = 0;
        }
    }
    if (failed) {
        data_pump_error(DP_ERR_RESET);
        return 0;
    }
    reg = &rcdpi->r16.byte;
    reset_info.unk_6 = *reg;
    reg += DP_REG_STRIDE;
    reset_info.unk_6 |= *reg << 8;
    reg += DP_REG_STRIDE;
    reset_info.unk_4 = *reg;
    reg += DP_REG_STRIDE;
    reset_info.unk_4 |= *reg << 8;
    /* @hack spelling: register 0x15 read as the register after abcode, where
     * rcdpi->r15.byte would do */
    reg = &rcdpi->abcode.byte;
    reset_info.unk_8 = reg[DP_REG_STRIDE];
    reg = &rcdpi->conf.byte;
    reset_info.unk_a = *reg;
    reg += DP_REG_STRIDE;
    reset_info.unk_a |= *reg << 8;
    reset_info.unk_c = rcdpi->rx_data.byte;
    reg = &rcdpi->r11.byte;
    reset_info.unk_c |= *reg << 8;
    (void)rcdpi->tx_data.byte;
    while (!rcdpi->irq.bit.tx_empty) {
        if (timer_expired(dp_timer)) {
            data_pump_error(DP_ERR_RESET_TX);
            return 0;
        }
    }
    reg = &rcdpi->conf.byte;
    reset_info.unk_16 = *reg;
    reg += DP_REG_STRIDE;
    reset_info.unk_16 |= *reg << 8;
    reg += DP_REG_STRIDE;
    reset_info.unk_14 = *reg;
    reg += DP_REG_STRIDE;
    reset_info.unk_14 |= *reg << 8;
    reg += DP_REG_STRIDE;
    reset_info.unk_12 = *reg;
    reg += DP_REG_STRIDE;
    reset_info.unk_12 |= *reg << 8;
    reg += DP_REG_STRIDE;
    reset_info.unk_10 = *reg;
    reg += DP_REG_STRIDE;
    reset_info.unk_10 |= *reg << 8;
    reg += DP_REG_STRIDE;
    reset_info.unk_e = *reg;
    reg += DP_REG_STRIDE;
    reset_info.unk_e |= *reg << 8;
    reset_info.unk_18 = rcdpi->rx_data.byte;
    reg = &rcdpi->r11.byte;
    reset_info.unk_18 |= *reg << 8;
    (void)rcdpi->tx_data.byte;
    while (!timer_expired(dp_timer)) {
    }
    return 1;
}

void modem_dp_go_to_stop_mode(void)
{
    rcdpi->r15.bit.unk_bit5 = 0;
    rcdpi->r15.bit.unk_bit4 = 0;
    rcdpi->r15.bit.unk_bit7 = 1;
    rcdpi->r15.bit.unk_bit6 = 1;
    rcdpi->control.bit.newc = 1;
}

void modem_dp_reset_data_pump(void)
{
    dp_init_data_pump(43, 48);
}

void modem_dp_init_data_pump()
{
    if (dp_hardware_reset()) {
        InitialDownloadRamModule();
        rcdpi->control.bit.unk_bit2 = 0;
        rcdpi->control.bit.status_irq = 0;
        rcdpi->irq.bit.rx_irq = 0;
        rcdpi->irq.bit.tx_irq = 0;
        rcflags.in_interrupt = 0;
        rcflags.unk_0_7 = 0;
        k56flags.auto_conf = 0;
        k56flags.unk_0_4 = 0;
        k56flags.v90_download = 0;
        k56flags.v34_download = 0;
        k56flags.post_v8_download = 0;
        k56flags.unk_1_0 = 0;
        k56flags.unk_0_1 = 0;
        v8_status = 0;
        dp_rdl_phase = RDL_NONE;
        tonec_at_1650 = 0;
        tonec_at_2100 = 0;
        dp_reset_tone_detectors();
        rcdpi->r09.bit.unk_bit2 = 0;
        rcdpi->r05.bit.unk_bit4 = 0;
        write_dp_ram(0x6a9, 7, 1);
        setup_timer(&hook_timer, TICKS(5000));
        dat_0cb7039e = 0;
        rcdpi->r09.bit.originate = 1;
        newc();
    }
}

void modem_dp_set_originate(void)
{
    rcdpi->r09.bit.originate = 1;
    target_dpNeedsHookControl(0);
}

void modem_dp_set_answer(void)
{
    rcdpi->r09.bit.originate = 0;
    target_dpNeedsHookControl(0);
}

void modem_dp_set_tx_level(unsigned char level)
{
    Uint16 attenuation;

    tx_level = level;
    if (level > LEVEL_OFFSET) {
        level -= LEVEL_OFFSET;
    } else {
        level = 0;
    }
    if (level > MOST_ATTENUATION) {
        attenuation = level - MOST_ATTENUATION;
        /* @hack type: the bound written 50U, which makes the comparison
         * unsigned, where 50 would do */
        if (attenuation > 50U) {
            attenuation = 50;
        }
        /* @bug memory: reads past the end of tx_gains, which holds 25 gains,
         * for an attenuation of 26 to 50 dB, at 0x0cae458c */
        TxLevelGain = tx_gains[attenuation - 1];
        write_dp_ram(RAM_TX_GAIN, TxLevelGain, 2);
        rcdpi->tx_level.bit.attenuation = MOST_ATTENUATION;
    } else {
        TxLevelGain = UNITY_GAIN;
        write_dp_ram(RAM_TX_GAIN, UNITY_GAIN, 2);
        rcdpi->tx_level.bit.attenuation = level;
    }
    newc();
}

void modem_dp_set_ceq(unsigned char on)
{
    if (on) {
        rcdpi->r05.bit.ceq = 1;
    } else {
        rcdpi->r05.bit.ceq = 0;
    }
}

void modem_dp_set_guard_tone(unsigned char tone)
{
    if (tone == 0) {
        rcdpi->r03.bit.guard = 0;
    } else {
        rcdpi->r03.bit.guard = 1;
        if (tone == 1) {
            rcdpi->r03.bit.guard_select = 1;
        } else if (tone == 2) {
            rcdpi->r03.bit.guard_select = 0;
        }
    }
}

void modem_dp_set_v13(void)
{
}

void modem_dp_disable_v25_answer_tone(void)
{
    rcdpi->r09.bit.no_answer_tone = 1;
}

void modem_dp_enable_v25_answer_tone(void)
{
    rcdpi->r09.bit.no_answer_tone = 0;
}

void modem_dp_set_short_train(unsigned char on)
{
    if (on) {
        rcdpi->r04.bit.short_train = 1;
    } else {
        rcdpi->r04.bit.short_train = 0;
    }
}

/* for an on of 1, start an originating handshake in V.23 to receive caller
 * ID. any other on clears r09's unk_bit2 */
void modem_dp_set_caller_id(char on)
{
    if (on == 1) {
        dp_set_originate();
        dp_set_modulation_type(MOD_V23, 1, 1, 4, 4);
        rcdpi->r05.bit.ceq = 0;
        dp_init_handshake();
        rcdpi->r05.bit.unk_bit4 = 1;
    } else {
        rcdpi->r09.bit.unk_bit2 = 0;
    }
}

void modem_dp_reset_tone_detectors(void)
{
    tone_detectors_set = 0;
    filter_freq[TONE_DETECTOR_A] = 0;
    filter_freq[TONE_DETECTOR_B] = 0;
    filter_freq[TONE_DETECTOR_C] = 0;
    rcdpi->r02.bit.tone_c = 0;
}

void modem_dp_set_call_progress_detector(void)
{
    dp_set_tone_detector(245);
}

/* set the next of tone detectors A, B and C to hear frequency, and return 1.
 * return 0 once all three are set. the call tunes two of the detector's
 * filters to 245, 1100, 1300, 2100 or 2225 Hz alone. for any other frequency,
 * they stay as they were */
char modem_dp_set_tone_detector(unsigned short frequency)
{
    Uint16 first;
    Uint16 second;

    if (tone_detectors_set < TONE_DETECTORS) {
        filter_freq[tone_detectors_set] = frequency;
        switch (tone_detectors_set++) {
        case TONE_DETECTOR_A:
            first = TONE_A_FILTER;
            second = TONE_A_FILTER + SECOND_FILTER;
            write_tone_detector(TONE_DETECTOR_A, 0x7f30, 0x00cf, 0x0880,
                                0x0580);
            break;
        case TONE_DETECTOR_B:
            first = TONE_B_FILTER;
            second = TONE_B_FILTER + SECOND_FILTER;
            write_tone_detector(TONE_DETECTOR_B, 0x7e67, 0x02df, 0x2a00,
                                0x1c00);
            break;
        case TONE_DETECTOR_C:
            rcdpi->r02.bit.tone_c = 1;
            first = TONE_C_FILTER;
            second = TONE_C_FILTER + SECOND_FILTER;
            write_biquad(TONE_C_PASS_FILTER, 0, 0, 0x7fff, 0, 0);
            write_biquad(TONE_C_PASS_FILTER + SECOND_FILTER, 0, 0, 0x7fff, 0,
                         0);
            write_tone_detector(TONE_DETECTOR_C, 0x7e67, 0x02df, 0x2a00,
                                0x1c00);
            break;
        }
        switch (frequency) {
        case 245:
            write_biquad(first, 0x08c2, 0xee7c, 0x08c2, 0xc774, 0x74fe);
            write_biquad(second, 0x08c2, 0x1184, 0x08c2, 0xcd4f, 0x6495);
            break;
        case 1100:
            write_biquad(first, 0x01b3, 0xfc9c, 0x01b4, 0xc147, 0x48c6);
            write_biquad(second, 0x01b3, 0x0097, 0x01b4, 0xc147, 0x4897);
            break;
        case 1300:
            write_biquad(first, 0x0244, 0xfb7b, 0x0245, 0xc147, 0x35a7);
            write_biquad(second, 0x0244, 0x00ca, 0x0245, 0xc147, 0x3574);
            break;
        case 2100:
            write_biquad(first, 0x01e8, 0xfc32, 0x01e9, 0xc147, 0xdf4f);
            write_biquad(second, 0x01e8, 0x034e, 0x01e9, 0xc147, 0xdf19);
            break;
        case 2225:
            write_biquad(first, 0x0205, 0xfbf9, 0x0206, 0xc147, 0xd22d);
            write_biquad(second, 0x0205, 0x0380, 0x0206, 0xc147, 0xd1f8);
            break;
        }
        return 1;
    }
    return 0;
}

/* return 1 while a tone detector set to frequency hears it, and 0 otherwise.
 * in CONF_TONE, CONF_SILENCE and CONF_DIAL, detector B at 2100 Hz reads tones'
 * answer_2100 instead. so does detector C at 2225 Hz, with answer_2225. return
 * 0 while dtmf's unk_bit7 or tone_on is set */
char modem_dp_test_tone_detector(unsigned short frequency)
{
    /* @hack spelling: each bit compared with 0, where the bit alone would do */
    /* @hack redundant: the else after the arm that returns */
    if (rcdpi->dtmf.bit.unk_bit7 != 0 || rcdpi->dtmf.bit.tone_on != 0) {
        return 0;
    } else if (rcdpi->conf.byte == CONF_TONE ||
               rcdpi->conf.byte == CONF_SILENCE ||
               rcdpi->conf.byte == CONF_DIAL) {
        if (frequency == 2100 && filter_freq[TONE_DETECTOR_B] == 2100) {
            if (rcdpi->tones.bit.answer_2100) {
                return 1;
            }
            return 0;
        }
        if (frequency == 2225 && filter_freq[TONE_DETECTOR_C] == 2225) {
            if (rcdpi->tones.bit.answer_2225) {
                return 1;
            }
            return 0;
        }
    }
    if (frequency == filter_freq[TONE_DETECTOR_A] && rcdpi->tones.bit.tone_a) {
        return 1;
    }
    if (frequency == filter_freq[TONE_DETECTOR_B] && rcdpi->tones.bit.tone_b) {
        return 1;
    }
    if (frequency == filter_freq[TONE_DETECTOR_C] && rcdpi->tones.bit.tone_c) {
        return 1;
    }
    return 0;
}

unsigned char modem_dp_answer_tone_filter_test(void)
{
    if (!tonec_at_2100) {
        if (rcdpi->tones.bit.answer_2100) {
            return HEARD_2100HZ;
        }
    } else {
        if (rcdpi->tones.bit.tone_c) {
            return HEARD_2100HZ;
        }
    }
    /* @hack redundant: the else after the arm that returns */
    if (rcdpi->tones.bit.tone_b) {
        return HEARD_2225HZ;
    } else if (!tonec_at_2100 && !tonec_at_1650 && rcdpi->tones.bit.tone_c) {
        return HEARD_1300HZ;
    }
    return 0;
}

void modem_dp_set_dtmf_detector(void)
{
    dtmf_tone_detected = 0;
}

/* once a DTMF tone has sounded and its digit is ready, store the digit in
 * *digit. the digit is '0' to '9', '*', '#' or 'A' to 'D'. return 1 then,
 * and 0 otherwise */
char modem_dp_detect_dtmf(unsigned char *digit)
{
    if (rcdpi->dtmf.bit.tone_on) {
        if (dtmf_tone_detected == 0) {
            dtmf_tone_detected = 1;
        }
    } else if (rcdpi->dtmf.bit.digit_ready && dtmf_tone_detected == 1) {
        if (rcdpi->dtmf.bit.digit <= 9) {
            *digit = rcdpi->dtmf.bit.digit + '0';
        } else if (rcdpi->dtmf.bit.digit == 10) {
            *digit = '*';
        } else if (rcdpi->dtmf.bit.digit == 11) {
            *digit = '#';
        } else {
            *digit = rcdpi->dtmf.bit.digit + 'A' - 12;
        }
        dtmf_tone_detected = 0;
        rcdpi->dtmf.bit.digit_ready = 0;
        return 1;
    } else {
        dtmf_tone_detected = 0;
    }
    return 0;
}

void modem_dp_start_tone_generator(unsigned short frequency)
{
    switch (frequency) {
    case 1100:
        write_dp_ram(RAM_TONE_1 + 1, 39, 1);
        write_dp_ram(RAM_TONE_1, 28, 1);
        break;
    case 2100:
        write_dp_ram(RAM_TONE_1 + 1, 74, 1);
        write_dp_ram(RAM_TONE_1, 0xab, 1);
        break;
    case 1300:
        write_dp_ram(RAM_TONE_1 + 1, 46, 1);
        write_dp_ram(RAM_TONE_1, 56, 1);
        break;
    }
    rcdpi->conf.byte = CONF_TONE;
    rcdpi->r08.bit.rts = 1;
    newc();
}

void modem_dp_stop_tone_generator(void)
{
    rcdpi->r08.bit.rts = 0;
    write_dp_ram(RAM_TONE_1 + 1, 0, 1);
    write_dp_ram(RAM_TONE_1, 0, 1);
    write_dp_ram(RAM_TONE_2 + 1, 0, 1);
    write_dp_ram(RAM_TONE_2, 0, 1);
    rcdpi->conf.byte = CONF_SILENCE;
    newc();
}

void modem_dp_set_dtmf(unsigned char level, unsigned char table)
{
    rcdpi->r09.bit.dtmf = 1;
    newc();
    if (level > LEVEL_OFFSET) {
        level -= LEVEL_OFFSET;
    } else {
        level = 0;
    }
    if (level > MOST_ATTENUATION) {
        level = MOST_ATTENUATION;
    }
    switch (table) {
    case 1:
        write_dp_ram(0x29b, dtmf_29b_1[level], 2);
        write_dp_ram(0x29c, dtmf_29b_1[level] >> 8, 2);
        write_dp_ram(0x29d, dtmf_29d_1[level], 2);
        write_dp_ram(0x29e, dtmf_29d_1[level] >> 8, 2);
        break;
    case 2:
        write_dp_ram(0x29b, dtmf_29b_2[level], 2);
        write_dp_ram(0x29c, dtmf_29b_2[level] >> 8, 2);
        write_dp_ram(0x29d, dtmf_29d_2[level], 2);
        write_dp_ram(0x29e, dtmf_29d_2[level] >> 8, 2);
        break;
    case 3:
        write_dp_ram(0x29b, dtmf_29b_3[level], 2);
        write_dp_ram(0x29c, dtmf_29b_3[level] >> 8, 2);
        write_dp_ram(0x29d, dtmf_29d_3[level], 2);
        write_dp_ram(0x29e, dtmf_29d_3[level] >> 8, 2);
        break;
    default:
        write_dp_ram(0x29b, dtmf_29b_2[level], 2);
        write_dp_ram(0x29c, dtmf_29b_2[level] >> 8, 2);
        write_dp_ram(0x29d, dtmf_29d_2[level], 2);
        write_dp_ram(0x29e, dtmf_29d_2[level] >> 8, 2);
        break;
    }
}

void modem_dp_set_pulse(void)
{
    rcdpi->r09.bit.dtmf = 0;
    newc();
    target_dpNeedsHookControl(1);
}

void modem_dp_set_dtmf_duration(unsigned short on_time, unsigned short off_time)
{
    Uint16 count;

    /* @hack type: on_time and off_time read as Sint16, where their Uint16 would
     * do for times below 0x8000 */
    count = (Sint16)on_time * 5 >> 1;
    write_dp_ram(RAM_DTMF_ON, count, 1);
    write_dp_ram(RAM_DTMF_ON_HIGH, count >> 8, 1);
    count = (Sint16)off_time * 5 >> 1;
    write_dp_ram(RAM_DTMF_OFF, count, 1);
    write_dp_ram(RAM_DTMF_OFF_HIGH, count >> 8, 1);
}

void modem_dp_set_make_break_ratio(unsigned short make, unsigned short brk, unsigned short pause)
{
    Uint16 count;

    /* @hack type: each time read as Sint16, where its Uint16 would do for
     * times below 0x8000 */
    count = (Sint16)make * 24 / 10;
    write_dp_ram(RAM_PULSE_MAKE, count, 1);
    count = (Sint16)brk * 24 / 10;
    write_dp_ram(RAM_PULSE_BREAK, count, 1);
    count = (Sint16)pause * 24 / 10;
    write_dp_ram(RAM_PULSE_PAUSE, count, 1);
    write_dp_ram(RAM_PULSE_PAUSE + 1, count >> 8, 1);
}

void modem_dp_set_dial_mode(void)
{
    rcdpi->conf.byte = CONF_DIAL;
    newc();
    setup_timer(&dp_timer, TICKS(20));
    while (!timer_expired(dp_timer)) {
    }
}

char modem_dp_ready_to_dial(void)
{
    return rcdpi->irq.bit.tx_empty;
}

void modem_dp_dial_number(unsigned char digit)
{
    if (!rcdpi->r09.bit.dtmf) {
        target_dpNeedsHookControl(1);
        setup_timer(&pulse_timer, TICKS(100));
    }
    rcdpi->tx_data.byte = dtmf_codes[digit];
}

void modem_dp_stop_dial_number(void)
{
    rcdpi->tx_data.byte = 0xff;
}

void modem_write_connect_ram(void)
{
    write_dp_ram(0x26b, 32, 1);
    write_dp_ram(0x26c, 100, 1);
    write_dp_ram(0x26d, 96, 1);
}

/* return the value of table's greatest key at or below value. a value below
 * every key returns 0. table holds count pairs in rising order of key.
 * floor_word_pair does the same for a table of words */
unsigned char modem_lookup_rate_code(const struct byte_pair *table, unsigned short value,
                             unsigned short count)
{
    Uint16 i;

    if (value < table[0].key) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        /* @hack redundant: the else after the arm that returns */
        if (value == table[i].key) {
            return table[i].value;
        } else if (value < table[i].key) {
            return table[i - 1].value;
        }
    }
    return table[count - 1].value;
}

/* return the value of table's least key at or above value. a value above
 * every key returns 0. table holds count pairs in rising order of key. a value
 * between the first two keys would take the first key's value. each table's
 * first two keys are consecutive codes, so no value falls there */
unsigned short modem_ceil_word_pair(const struct word_pair *table, unsigned short value,
                             unsigned short count)
{
    Uint16 i;

    if (value > table[count - 1].key) {
        return 0;
    }
    for (i = count - 1; i > 0; i--) {
        /* @hack redundant: the else after the arm that returns */
        if (value == table[i].key) {
            return table[i].value;
        } else if (value > table[i].key) {
            return table[i + 1].value;
        }
    }
    return table[0].value;
}

unsigned short modem_floor_word_pair(const struct word_pair *table, unsigned short value,
                              unsigned short count)
{
    Uint16 i;

    if (value < table[0].key) {
        return 0;
    }
    for (i = 0; i < count; i++) {
        /* @hack redundant: the else after the arm that returns */
        if (value == table[i].key) {
            return table[i].value;
        } else if (value < table[i].key) {
            return table[i - 1].value;
        }
    }
    return table[count - 1].value;
}

/* store in *conf the configuration of the highest modulation of mask that
 * fits the rate codes given. write the masks of those rates to RAM. *conf
 * keeps its value where nothing in mask fits */
void modem_select_conf(unsigned long mask, unsigned char min_rate, unsigned char max_rate,
                        unsigned char min_rx_rate, unsigned char max_rx_rate, unsigned char *conf)
{
    char v32;
    char v32bis;
    Uint16 bits;
    Uint8 rate;
    Uint16 rates;
    Uint8 keep;

    /* @hack spelling: v32bis and v32 cleared in one statement, where two
     * would do */
    v32bis = v32 = 0;
    if (min_rate == 0 || min_rate > max_rate) {
        min_rate = 1;
    }
    if (min_rx_rate == 0 || min_rx_rate > max_rx_rate) {
        min_rx_rate = 1;
    }
    rcdpi->r03.bit.unk_bit7 = 0;
    if (mask & 0x00ff0000) {
        if (mask == 0x00040000) {
            if (max_rate >= 6) {
                *conf = 0x02;
            } else {
                *conf = 0x01;
            }
            rcdpi->r03.bit.unk_bit7 = 1;
        } else if (mask == 0x00080000) {
            if (max_rate >= 8) {
                *conf = 0x14;
            } else if (max_rate >= 7) {
                *conf = 0x12;
            } else {
                *conf = 0x11;
            }
        } else if (mask == 0x00100000) {
            if (max_rate >= 12) {
                *conf = 0xb1;
            } else if (max_rate >= 11) {
                *conf = 0xb2;
            } else if (max_rate >= 8) {
                *conf = 0xb4;
            } else if (max_rate >= 7) {
                *conf = 0xb8;
            }
            rcdpi->r03.bit.unk_bit7 = 1;
        } else if (mask == 0x00020000) {
            if (max_rate >= 2) {
                *conf = 0xa8;
            }
            /* @hack spelling: an empty arm for mask 0x400000, where testing
             * mask != 0x400000 for the return would do */
        } else if (mask == 0x00400000) {
        } else {
            return;
        }
    } else {
        if ((mask & ~MOD_V21) == MOD_V23) {
            if (max_rate == 4) {
                *conf = 0xa4;
            } else {
                *conf = 0xa1;
            }
            return;
        }
        if (mask & MOD_BELL) {
            if (max_rate >= 4) {
                *conf = 0x62;
            } else {
                *conf = 0x60;
            }
        }
        if ((mask & MOD_V21) && max_rate >= 2 && min_rate <= 2) {
            *conf = CONF_V21;
        }
        if ((mask & MOD_V22) && max_rate >= 3 && min_rate <= 4) {
            if (max_rate > 3) {
                *conf = 0x52;
            } else {
                *conf = 0x51;
            }
        }
        if ((mask & MOD_V22BIS) && max_rate >= 4 && min_rate <= 5) {
            if (max_rate > 4) {
                *conf = 0x84;
            } else {
                *conf = 0x82;
            }
        }
        if ((mask & MOD_V32) && max_rate >= 6 && min_rate <= 8) {
            v32 = 1;
            bits = 0x111;
            if (min_rate <= 6) {
                bits = 0x511;
                *conf = 0x71;
            }
            if (max_rate >= 8) {
                bits |= 0x200;
                *conf = 0x75;
            }
            /* @bug logic: tests bit 0x800000 of mask where bits 16 to 23 are
             * clear, so its store of 0x74 never runs, at 0x0cae52a4 */
            if (max_rate >= 8 && (mask & 0x00800000)) {
                bits &= 0x80;
                *conf = 0x74;
            }
        }
        if ((mask & MOD_V32BIS) && max_rate >= 6 && min_rate <= 12) {
            v32 = 1;
            v32bis = 1;
            bits = ceil_word_pair(v32_min_masks, min_rate, 5);
            bits &= floor_word_pair(v32_max_masks, max_rate, 5);
            if (bits & 8) {
                *conf = CONF_V32BIS_14400;
            } else if (bits & 0x20) {
                *conf = 0x72;
            } else if (bits & 0x200) {
                *conf = 0x74;
            } else if (bits & 0x40) {
                *conf = 0x78;
            } else if (bits & 0x400) {
                *conf = 0x71;
            }
        }
        if (v32) {
            if (v32bis) {
                write_dp_ram(RAM_V32_RATES + 4, bits, 1);
                write_dp_ram(RAM_V32_RATES + 5, bits >> 8, 1);
                write_dp_ram(RAM_V32_RATES + 6, bits, 1);
                write_dp_ram(RAM_V32_RATES + 7, bits >> 8, 1);
            } else {
                bits &= (Uint16)~V32BIS_RATES;
            }
            write_dp_ram(RAM_V32_RATES, bits, 1);
            write_dp_ram(RAM_V32_RATES + 1, bits >> 8, 1);
            write_dp_ram(RAM_V32_RATES + 2, bits, 1);
            write_dp_ram(RAM_V32_RATES + 3, bits >> 8, 1);
        }
        if ((mask & MOD_V34) && max_rate >= RATE_V34_MIN &&
            min_rate <= RATE_V34_MAX && max_rx_rate >= RATE_V34_MIN &&
            min_rx_rate <= RATE_V34_MAX) {
            rate = floor_byte_pair(v34_rate_indexes, max_rx_rate, 15);
            MaxV34ReceiveSpeed = rate;
            write_dp_ram(RAM_V34_CONF, rate | CONF_V34, 1);
            *conf = rate | CONF_V34;
            rate = floor_byte_pair(v34_rate_indexes, max_rate, 15);
            MaxV34TransmitSpeed = rate;
            rates = ceil_word_pair(v34_min_masks, min_rx_rate, 15);
            write_dp_ram(RAM_V34_RATES, rates, 1);
            write_dp_ram(RAM_V34_RATES + 1, rates >> 8, 1);
            write_dp_ram(0x304, 0xc8, 1);
            write_dp_ram(0x6a3, 0, 1);
            if (!dp_carrier_detect() && !rcdpi->r09.bit.no_answer_tone) {
                *conf = CONF_AUTO;
            } else {
                write_dp_ram(RAM_MAX_RX_RATE, MaxV34ReceiveSpeed, 1);
            }
        }
        if ((mask & MOD_V90) && max_rate >= RATE_V34_MIN &&
            min_rate <= RATE_V34_MAX && max_rx_rate >= RATE_V90_RX_MIN &&
            min_rx_rate <= RATE_V90_RX_MAX) {
            keep = read_dp_ram(0x6a3, 1) & 0x40;
            write_dp_ram(0x6a3, keep | 5, 1);
            write_dp_ram(0x304, 0xd8, 1);
            rate = floor_byte_pair(v90_rate_indexes, max_rx_rate, 22);
            write_dp_ram(RAM_V90_CONF, rate | CONF_V90, 1);
            *conf = rate | CONF_V90;
            MaxV90ReceiveSpeed = rate;
            rates = ceil_word_pair(v34_min_masks, min_rate, 15);
            rates &= floor_word_pair(v34_max_masks, max_rate, 15);
            write_dp_ram(RAM_V34_RATES, rates, 1);
            write_dp_ram(RAM_V34_RATES + 1, rates >> 8, 1);
            if (!dp_carrier_detect() && !rcdpi->r09.bit.no_answer_tone) {
                *conf = CONF_AUTO;
            } else {
                write_dp_ram(RAM_MAX_RX_RATE, MaxV90ReceiveSpeed, 1);
            }
        }
    }
}

void modem_dp_set_modulation_type(unsigned long mask, unsigned char min_rate, unsigned char max_rate,
                            unsigned char min_rx_rate, unsigned char max_rx_rate)
{
    Uint8 conf = 0;

    if (max_rate == 0) {
        max_rate = RATE_V34_MAX;
    }
    if (max_rx_rate == 0) {
        max_rx_rate = RATE_V90_RX_MAX;
    }
    if ((mask & (MOD_K56 | MOD_V90)) && !(v34options & V34_ALLOW_K56_V90)) {
        mask &= ~MOD_V90;
        mask &= ~MOD_K56;
        mask |= MOD_V34;
    }
    select_conf(mask, min_rate, max_rate, min_rx_rate, max_rx_rate, &conf);
    if (!conf) {
        conf = CONF_V21;
    }
    /* @hack spelling: rate_range compared with 1, where its negation would
     * do */
    if (!dp_carrier_detect() || rcdpi->r15.bit.rate_range != 1) {
        rcdpi->conf.byte = conf;
    }
    if (conf == CONF_AUTO) {
        k56flags.auto_conf = 1;
    }
    if (!is_fax_conf()) {
        handshake_options = 0;
        if (v25terFindMaxBit(mask) != mask) {
            if (conf == CONF_AUTO ||
                (rcdpi->conf.byte >= 0x71 && rcdpi->conf.byte <= 0x76)) {
                handshake_options |= HANDSHAKE_AUTO_MODE;
            }
        }
        if (min_rate != max_rate || min_rx_rate != max_rx_rate) {
            handshake_options |= HANDSHAKE_RATE_RANGE;
        }
        if (!dp_carrier_detect()) {
            newc();
        }
    } else {
        rcdpi->r09.bit.unk_bit0 = 0;
        rcdpi->r08.bit.rts = 0;
    }
}

void modem_dp_init_handshake(void)
{
    Uint8 value;

    rcflags.interrupt_on_carrier_loss = 0;
    rcflags.carrier_seen = 0;
    if (!is_fax_conf()) {
        v8_status = 0;
        handshake_status = 0;
        handshake_flag = 1;
        rcflags.retraining = 0;
        rcflags.renegotiating = 0;
        rcflags.retrain_started = 0;
        rcflags.renegotiation_started = 0;
        rcflags.unk_1_3 = 0;
        rcflags.v32bis_fallback_checked = 0;
        InitWaVariables();
        rcdpi->r05.bit.unk_bit4 = 0;
        if (handshake_options & HANDSHAKE_AUTO_MODE) {
            rcdpi->r15.bit.auto_mode = 1;
            rcdpi->r09.bit.unk_bit2 = 0;
        } else {
            rcdpi->r15.bit.auto_mode = 0;
            rcdpi->r09.bit.unk_bit2 = 1;
        }
        if (handshake_options & HANDSHAKE_RATE_RANGE) {
            rcdpi->r03.bit.unk_bit3 = 1;
            rcdpi->r15.bit.rate_range = 1;
            value = read_dp_ram(RAM_RATE_RANGE_CONTROL, 1);
            write_dp_ram(RAM_RATE_RANGE_CONTROL, value | 0x10, 1);
        } else {
            rcdpi->r03.bit.unk_bit3 = 0;
            rcdpi->r15.bit.rate_range = 0;
        }
        rcdpi->r09.bit.unk_bit0 = 1;
        rcdpi->r08.bit.rts = 1;
        if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V21 &&
            !rcdpi->r09.bit.originate) {
            write_dp_ram(0xa04, 0, 2);
        }
        rcflags.saved_rate_range = rcdpi->r15.bit.rate_range;
        value = read_dp_ram(0x10d, 1);
        write_dp_ram(0x10d, value | 8, 1);
        if (rcdpi->r09.bit.originate) {
            setup_timer(&handshake_timer, TICKS(2000));
        }
    } else {
        rcdpi->r05.bit.ceq = 0;
        rcdpi->r09.bit.unk_bit2 = 1;
        /* @hack spelling: the bit stored through ?:, where
         * !originate would do */
        rcdpi->r05.bit.unk_bit4 = rcdpi->r09.bit.originate ? 0 : 1;
        newc();
        rcdpi->r08.bit.unk_bit6 = 1;
        if (!rcdpi->r09.bit.originate &&
            (rcdpi->conf.byte == 0x02 || rcdpi->conf.byte == 0x01)) {
            rcflags.interrupt_on_carrier_loss = 1;
        }
        if (rcdpi->r09.bit.originate) {
            /* @hack redundant: an empty loop of one pass before the store */
            do {
                break;
            } while (1);
            rcdpi->r08.bit.rts = 1;
            setup_timer(&dp_timer, TICKS(10));
            while (!timer_expired(dp_timer)) {
            }
            /* @hack redundant: a read of rcflags.interrupt_on_carrier_loss,
             * which nothing uses */
            (void)rcflags.interrupt_on_carrier_loss;
        }
    }
}

unsigned char modem_dp_monitor_handshake(void)
{
    Uint8 value;
    char retrain;
    int status;

    MonitorABcode();
    if (!rcflags.ceq_checked && !rcdpi->r15.bit.auto_mode &&
        rcdpi->conf.byte != CONF_AUTO) {
        if (rcdpi->conf.byte == 0xa1 || rcdpi->conf.byte == 0xa4 ||
            rcdpi->conf.byte == 0x60 || rcdpi->conf.byte == CONF_V21 ||
            rcdpi->conf.byte == 0xa8) {
            rcdpi->r05.bit.ceq = 0;
        }
        rcflags.ceq_checked = 1;
    }
    if (rcdpi->conf.byte == CONF_K56 || rcdpi->conf.byte == CONF_V32 ||
        rcdpi->conf.byte == 0xaf || rcdpi->conf.byte == CONF_V34 ||
        rcdpi->conf.byte == 0x40) {
        handshake_status = HANDSHAKE_FAILED;
        return TRAIN_FAILED;
    }
    if (dp_carrier_detect() && rcdpi->status.bit.cts &&
        !rcdpi->speed.bit.retrain) {
        handshake_status = HANDSHAKE_CONNECTED;
        handshake_flag = 0;
        rcdpi->r15.bit.rate_range = rcflags.saved_rate_range;
        if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 ||
            (rcdpi->conf.byte & CONF_CLASS) == CONF_K56 ||
            (rcdpi->conf.byte & CONF_CLASS) == CONF_V34) {
            value = read_dp_ram(0x600, 1);
            write_dp_ram(0x459, value, 1);
            value = read_dp_ram(0x601, 1);
            write_dp_ram(0x45b, value, 1);
        }
        if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 && !k56flags.v90_as_v34) {
            setup_timer(&b11_timer, TICKS(3000));
            k56flags.b11_timing = 1;
        }
        read_rate_sequence(1);
        write_connect_ram();
        WaV34Disc();
        v8_status = read_v8_status();
        return TRAIN_CONNECTED;
    }
    if (k56flags.auto_conf && (rcdpi->conf.byte & CONF_CLASS) != CONF_V21) {
        k56flags.auto_conf = 0;
        k56flags.unk_1_0 = 1;
        if ((rcdpi->conf.byte & CONF_V90) == CONF_V90) {
            rcdpi->tx_level.bit.attenuation = V90_ATTENUATION;
            k56flags.unk_1_7 = 1;
            k56flags.post_v8_download = 1;
            k56flags.v90_download = 1;
        } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V34) {
            k56flags.post_v8_download = 1;
            k56flags.v34_download = 1;
        }
    }
    if (k56flags.post_v8_download) {
        status = PostV8DownloadRamModule();
        if (status == RAM_DOWNLOAD_WAITING) {
            return TRAIN_RUNNING;
        }
        if (status == RAM_DOWNLOAD_DONE) {
            k56flags.post_v8_download = 0;
            return TRAIN_RUNNING;
        }
        if (status == RAM_DOWNLOAD_FAILED) {
            k56flags.post_v8_download = 0;
            return TRAIN_FAILED;
        }
    }
    if (!k56flags.post_v8_download && k56flags.unk_1_0) {
        k56flags.unk_1_0 = 0;
    }
    if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V21) {
        MonitorV8();
    } else if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 &&
               !k56flags.v90_as_v34 && !k56flags.post_v8_download) {
        MonitorV90Train();
    } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_K56 &&
               !k56flags.k56_as_v34 && !k56flags.post_v8_download) {
        MonitorK56Train();
    } else if (((rcdpi->conf.byte & CONF_CLASS) == CONF_V34 &&
                !k56flags.post_v8_download) ||
               k56flags.k56_as_v34 || k56flags.v90_as_v34) {
        MonitorV34Train();
    } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V32) {
        MonitorV32Train();
        if (handshake_status == HANDSHAKE_FAILED) {
            return TRAIN_FAILED;
        }
    }
    if (rcdpi->r09.bit.originate && !rcflags.v32bis_fallback_checked) {
        retrain = 0;
        if (!timer_expired(handshake_timer)) {
            if (rcdpi->conf.byte == 0x4c) {
                retrain = 1;
            }
            /* @hack spelling: auto_mode and unk_bit2 each compared with 1,
             * where the bit alone would do */
        } else if (rcdpi->r15.bit.auto_mode == 1 &&
                   rcdpi->r09.bit.unk_bit2 == 1 &&
                   rcdpi->conf.byte == CONF_AUTO &&
                   !(read_dp_ram(RAM_V8_STATUS, 1) & 8)) {
            retrain = 1;
        } else {
            rcflags.v32bis_fallback_checked = 1;
        }
        /* @hack spelling: retrain compared with 1, where the flag alone would
         * do */
        if (retrain == 1) {
            rcdpi->r15.bit.auto_mode = 1;
            rcdpi->r09.bit.unk_bit2 = 0;
            rcdpi->conf.byte = CONF_V32BIS_14400;
            newc();
            write_dp_ram(0x2ec, 1, 1);
            rcflags.v32bis_fallback_checked = 1;
        }
    }
    if (handshake_status) {
        return TRAIN_RUNNING;
    }
    return TRAIN_PENDING;
}

void modem_dp_get_modulation_type(unsigned long *mask, unsigned char *tx_rate, unsigned char *rx_rate)
{
    if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 && !k56flags.v90_as_v34) {
        *mask = MOD_V90;
        *tx_rate = v34_rates[read_dp_ram(RAM_TX_RATE, 1)];
        *rx_rate = v90_rates[read_dp_ram(RAM_RX_RATE, 1)];
    } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_K56 &&
               !k56flags.k56_as_v34) {
        *mask = MOD_K56;
        *tx_rate = v34_rates[read_dp_ram(RAM_TX_RATE, 1)];
        *rx_rate = k56_rates[read_dp_ram(RAM_RX_RATE, 1)];
    } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V34 ||
               k56flags.k56_as_v34 || k56flags.v90_as_v34) {
        *mask = MOD_V34;
        *tx_rate = v34_rates[read_dp_ram(RAM_TX_RATE, 1)];
        *rx_rate = v34_rates[read_dp_ram(RAM_RX_RATE, 1)];
    } else {
        switch (rcdpi->conf.byte) {
        case CONF_V32BIS_14400:
            *mask = MOD_V32BIS;
            *tx_rate = *rx_rate = 12;
            break;
        case 0x72:
            *mask = MOD_V32BIS;
            *tx_rate = *rx_rate = 11;
            break;
        case 0x74:
            *mask = rate_seq_R3 & V32BIS_RATES ? MOD_V32BIS : MOD_V32;
            *tx_rate = *rx_rate = 8;
            break;
        case 0x75:
            *mask = MOD_V32;
            *tx_rate = *rx_rate = 8;
            break;
        case 0x78:
            *mask = MOD_V32BIS;
            *tx_rate = *rx_rate = 7;
            break;
        case 0x71:
            *mask = rate_seq_R3 & V32BIS_RATES ? MOD_V32BIS : MOD_V32;
            *tx_rate = *rx_rate = 6;
            break;
        case 0x84:
            *mask = MOD_V22BIS;
            *tx_rate = *rx_rate = 5;
            break;
        case 0x82:
            *mask = MOD_V22BIS;
            *tx_rate = *rx_rate = 4;
            break;
        case 0x52:
            *mask = MOD_V22;
            *tx_rate = *rx_rate = 4;
            break;
        case 0xa4:
            *mask = MOD_V23;
            *tx_rate = 4;
            *rx_rate = 1;
            break;
        case 0xa1:
            *mask = MOD_V23;
            *tx_rate = 1;
            *rx_rate = 4;
            break;
        case CONF_V21:
            *mask = MOD_V21;
            *tx_rate = *rx_rate = 2;
            break;
        case 0x62:
            *mask = MOD_BELL;
            *tx_rate = *rx_rate = 4;
            break;
        case 0x60:
            *mask = MOD_BELL;
            *tx_rate = *rx_rate = 2;
            break;
        default:
            *mask = MOD_UNKNOWN;
            *tx_rate = *rx_rate = 0xff;
            break;
        }
    }
}

/* set rate_sequence for the connection's modulation. trained is 1 after a
 * handshake or a retrain, and 0 after a rate renegotiation */
void modem_read_rate_sequence(char trained)
{
    /* @hack spelling: valid set from ok, a local that holds only 1, where
     * valid = 1 would do */
    char ok = 1;
    char valid;
    Uint8 low;
    Uint8 high;

    if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V32) {
        valid = ok;
        if (trained == 1) {
            /* @hack spelling: originate compared with 1, where the bit alone
             * would do */
            if (rcdpi->r09.bit.originate == 1) {
                rate_seq_R2 = read_dp_ram(0x204, 2);
                rate_seq_R3 = read_dp_ram(0x208, 2);
                rate_sequence = rate_seq_R1;
            } else {
                rate_seq_R2 = read_dp_ram(0x208, 2);
                rate_seq_R3 = read_dp_ram(0x204, 2);
                rate_sequence = rate_seq_R2;
            }
        } else if (!rcflags.renegotiation_started) {
            rate_sequence = read_dp_ram(0x208, 2);
        } else {
            valid = 0;
        }
        if (valid) {
            rate_sequence &= 0xf66e;
            /* @hack spelling: each byte copied into low or high before the
             * table reads it, where the index alone would do */
            low = rate_sequence;
            low = invert_byte_table[low];
            high = rate_sequence >> 8;
            high = invert_byte_table[high];
            rate_sequence = (low << 8) | high;
        }
    } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V34 ||
               (rcdpi->conf.byte & CONF_CLASS) == CONF_K56) {
        low = read_dp_ram(0x208, 1);
        high = read_dp_ram(0x209, 1);
        high &= 0x7f;
        rate_sequence = (high << 8) | low;
    } else if ((rcdpi->conf.byte & CONF_V90) == CONF_V90) {
        /* @hack redundant: a store of the byte pair that never runs */
        if (0) {
            rate_sequence = (high << 8) | low;
        }
        rate_sequence = V90GetRemoteCaps();
    }
}

unsigned long modem_dp_get_rate_sequence(void)
{
    return rate_sequence;
}

/* drop rts, and wait for cts to drop, or report DP_ERR_IDLE. where rcflags'
 * tx_only is set, first turn tx_irq off and give tx_data time to empty */
void modem_dp_set_idle(void)
{
    Uint32 timer;

    if (rcflags.tx_only) {
        rcdpi->irq.bit.tx_irq = 0;
        setup_timer(&timer, TICKS(100));
        while (!rcdpi->irq.bit.tx_empty) {
            if (timer_expired(timer)) {
                break;
            }
        }
    }
    rcdpi->r09.bit.unk_bit0 = 0;
    rcdpi->r08.bit.rts = 0;
    setup_timer(&timer, TICKS(500));
    while (rcdpi->status.bit.cts) {
        if (timer_expired(timer)) {
            data_pump_error(DP_ERR_IDLE);
            break;
        }
    }
}

char modem_is_fax_conf(void)
{
    Uint8 type;

    if (rcdpi->conf.byte == 0xa8) {
        return 1;
    }
    type = rcdpi->conf.byte & CONF_CLASS;
    if (type == 0xb0 || type == 0x10 || type == 0) {
        return 1;
    }
    return 0;
}

unsigned long modem_dp_get_v8_status(void)
{
    return v8_status;
}

unsigned long modem_read_v8_status(void)
{
    Uint8 first;
    Uint8 second;

    first = read_dp_ram(RAM_V8_STATUS, 1);
    second = read_dp_ram(RAM_V8_STATUS + 1, 1);
    if ((first & 0x10) && (second >> 5) == 1) {
        return 1;
    }
    return 0;
}

void modem_dp_set_v8_ci()
{
}

void modem_dp_set_v8_parameters(unsigned char parameters)
{
    Uint8 options;
    Uint8 modes;

    options = read_dp_ram(0x305, 1);
    modes = read_dp_ram(0x304, 1);
    write_dp_ram(0x306, 0x40, 1);
    write_dp_ram(0x307, 3, 1);
    write_dp_ram(0x308, 0x84, 1);
    /* @hack spelling: the bit stored through ?:, where
     * parameters & 1 would do */
    rcflags.unk_0_7 = (parameters & 1) ? 1 : 0;
    if (parameters & 2) {
        options |= 1;
        options &= 0x1f;
        if (parameters & 8) {
            options |= 0x20;
        }
    } else {
        options &= 0xfe;
    }
    if (parameters & 4) {
        modes |= 0x10;
    } else {
        modes &= 0xef;
    }
    if (parameters & 0x10) {
        options |= 4;
    } else {
        options &= 0xfb;
    }
    write_dp_ram(0x304, modes, 1);
    write_dp_ram(0x305, options, 1);
}

void modem_dp_set_v34_parameters(unsigned long parameters)
{
    Uint8 value;
    Uint8 control;

    v34options = parameters;
    value = read_dp_ram(0x13f, 1);
    if (parameters & 1) {
        value |= 0x40;
    } else {
        value &= 0xbf;
    }
    write_dp_ram(0x13f, value, 1);
    value = read_dp_ram(0x100, 1);
    if (parameters & 2) {
        value &= 0xf7;
    } else {
        value |= 8;
    }
    if (parameters & 8) {
        value &= 0xfd;
    } else {
        value |= 2;
    }
    write_dp_ram(0x100, value, 1);
    if (!(parameters & 0x20)) {
        value = read_dp_ram(0x10d, 1);
        value &= 0x7f;
        write_dp_ram(0x10d, value, 1);
    }
    AgressivityLevel = (parameters & 0xc0) >> 6;
    value = read_dp_ram(0x105, 1);
    control = read_dp_ram(0x101, 1);
    if (parameters & 0x4000) {
        value |= 0x20;
    } else {
        value &= 0xdf;
    }
    if (parameters & 0x8000) {
        value |= 0x10;
    } else {
        value &= 0xef;
    }
    if (!(value & 0x30)) {
        control &= 0xf7;
    } else {
        control |= 8;
    }
    if (parameters & 0x10000) {
        value |= 0x80;
    } else {
        value &= 0x7f;
    }
    if (parameters & 0x20000) {
        value |= 0x40;
    } else {
        value &= 0xbf;
    }
    if (!(value & 0xc0)) {
        control &= 0xef;
    } else {
        control |= 0x10;
    }
    if (parameters & 0x40000) {
        control |= 0x20;
    } else {
        control &= 0xdf;
    }
    write_dp_ram(0x105, value, 1);
    write_dp_ram(0x101, control, 1);
}

/* keep options in K56options, and a copy of info in K56flexRemoteInfo. bit 7
 * of RAM 0x39b takes bit 0 of options. where info's unk_0 is 0x9400 or
 * 0x4a00, its unk_2 and unk_3 set RAM 0x67d */
void modem_dp_set_k56_parameters(unsigned char options, struct k56flexinfotag *info)
{
    Uint16 value;
    struct k56flexinfotag *saved;

    K56options = options;
    /* @hack spelling: the copy made through saved, where K56flexRemoteInfo's
     * fields would do */
    saved = &K56flexRemoteInfo;
    saved->unk_0 = info->unk_0;
    saved->unk_2 = info->unk_2;
    saved->unk_3 = info->unk_3;
    saved->unk_4 = info->unk_4;
    /* @hack redundant: a goto to the next statement */
    goto read;
read:
    value = read_dp_ram(0x39b, 1);
    if (options & 1) {
        write_dp_ram(0x39b, value | 0x80, 1);
    } else {
        write_dp_ram(0x39b, value & 0xff7f, 1);
    }
    if (K56flexRemoteInfo.unk_0 == 0x9400 ||
        K56flexRemoteInfo.unk_0 == 0x4a00) {
        if ((K56flexRemoteInfo.unk_3 & 2) ||
            ((K56flexRemoteInfo.unk_3 & 1) && K56flexRemoteInfo.unk_2)) {
            write_dp_ram(0x67d, 1, 1);
        } else {
            write_dp_ram(0x67d, 0, 1);
        }
    }
}

unsigned short modem_dp_read_rec_level(void)
{
    Uint16 power;
    Uint16 level;
    Uint8 shift;
    Uint8 offset;

    /* @hack spelling: power, a local for the reading, where dividing the
     * reading would do */
    power = read_dp_ram(RAM_RX_POWER, 2);
    level = power / 683;
    if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 ||
        (rcdpi->conf.byte & CONF_CLASS) == CONF_K56 ||
        (rcdpi->conf.byte & CONF_CLASS) == CONF_V34 ||
        (rcdpi->conf.byte & CONF_CLASS) == 0x40 ||
        (rcdpi->conf.byte & CONF_CLASS) == 0x30 ||
        (rcdpi->conf.byte & CONF_CLASS) == 0xb0 ||
        (rcdpi->conf.byte & CONF_CLASS) == 0x10 || rcdpi->conf.byte == 0x02 ||
        rcdpi->conf.byte == 0x01) {
        level = 52 - level;
        if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 ||
            (rcdpi->conf.byte & CONF_CLASS) == CONF_K56) {
            /* @hack type: the reading cast to Uint8 before its shift, where the
             * shift alone would do */
            shift = (Uint8)read_dp_ram(0x3cb, 2) >> 1 & 3;
            switch (shift) {
            case 1:
                offset = 10;
                break;
            case 2:
                offset = 15;
                break;
            case 3:
                offset = 20;
                break;
            case 0:
                offset = 0;
                break;
                /* @hack redundant: an arm for a shift past 3, which
                 * never runs */
            default:
                offset = 0;
                break;
            }
            level += offset;
            read_dp_ram(0x3cd, 2);
            if (shift && level > 3) {
                level -= 4;
            }
        }
    } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V32) {
        level = 53 - level;
    } else if (rcdpi->conf.byte == 0x84 || rcdpi->conf.byte == 0x82 ||
               rcdpi->conf.byte == 0x52 || rcdpi->conf.byte == 0x51 ||
               rcdpi->conf.byte == 0x62 || rcdpi->conf.byte == 0xa4) {
        level = 48 - level;
    } else if (rcdpi->conf.byte == 0xa0 || rcdpi->conf.byte == 0xa8 ||
               rcdpi->conf.byte == 0x86 || rcdpi->conf.byte == 0xa1) {
        level = 54 - level;
    } else if (rcdpi->conf.byte == 0x60) {
        level = 51 - level;
    }
    return level;
}

/* where rcflags' interrupt_on_carrier_loss and carrier_seen are both set, run
 * dp_interrupt once with rx_irq off, and clear carrier_seen. dp_carrier_detect
 * sets carrier_seen as it reports a carrier under interrupt_on_carrier_loss,
 * and calls this where it reports none */
void modem_run_deferred_interrupt(void)
{
    Uint8 enabled;

    if (rcflags.interrupt_on_carrier_loss && rcflags.carrier_seen) {
        enabled = rcdpi->irq.bit.rx_irq;
        rcdpi->irq.bit.rx_irq = 0;
        dp_interrupt();
        rcdpi->irq.bit.rx_irq = enabled;
        rcflags.carrier_seen = 0;
    }
}

char modem_dp_carrier_detect(void)
{
    if (rcdpi->r07.bit.digital_loop) {
        if (rcdpi->status.bit.unk_bit6) {
            return 1;
        }
        return 0;
    }
    if (rcdpi->status.bit.dcd) {
        if (rcdpi->conf.byte == CONF_V32) {
            return 0;
        }
        /* @hack spelling: the test of 0xaf with its return in an else, where a
         * test of its own would do */
        if (rcdpi->conf.byte != 0xaf) {
            if (rcdpi->conf.byte == CONF_V34) {
                return 0;
            }
        } else {
            return 0;
        }
        if (rcdpi->conf.byte == 0x40) {
            return 0;
        }
        if (rcdpi->status.bit.unk_bit6) {
            if (rcflags.interrupt_on_carrier_loss) {
                rcflags.carrier_seen = 1;
            }
            return 1;
        }
    }
    run_deferred_interrupt();
    return 0;
}

unsigned char modem_dp_energy_on_line(unsigned char level)
{
    /* @hack redundant: the else after the arm that returns */
    if (rcdpi->status.bit.dcd) {
        if (dp_read_rec_level() < level) {
            return 1;
        }
        return 0;
    } else {
        return dp_filter_test();
    }
}

unsigned short modem_dp_read_eqm(void)
{
    return read_dp_ram(RAM_EQM, 2);
}

unsigned char modem_dp_snr_ratio(void)
{
    Uint16 value;
    Uint8 reading;
    const struct word_grades *grades;
    const struct word_grades *row;

    if (rcdpi->tones.bit.unk_bit1 && !rcdpi->r07.bit.analog_loop &&
        (rcdpi->conf.byte < 0xc1 || rcdpi->conf.byte > 0xce)) {
        rcdpi->tones.bit.unk_bit1 = 0;
        return 3;
    }
    switch (rcdpi->conf.byte) {
    case 0x60:
    case CONF_V21:
    case 0xa1:
    case 0xa4:
        return 0;
    }
    /* @hack redundant: the else after the arm that returns */
    if (((rcdpi->conf.byte & CONF_CLASS) == CONF_K56 && !k56flags.k56_as_v34) ||
        ((rcdpi->conf.byte & CONF_V90) == CONF_V90 && !k56flags.v90_as_v34)) {
        if (K56options & 1) {
            grades = snr_word_grades_1;
        } else {
            grades = snr_word_grades_0;
        }
        value = read_dp_ram(RAM_K56_EQM, 2);
        /* @hack spelling: the row's assignment joined to the first test by a
         * comma, where a statement of its own would do */
        if (row = &grades[AgressivityLevel], value < row->grade_1) {
            return 0;
        }
        if (value < row->grade_2) {
            return 1;
        }
        if (value < row->grade_3) {
            return 2;
        }
        return 3;
    } else {
        reading = read_dp_ram(RAM_EQM10, 1);
        if (reading < snr_byte_grades[AgressivityLevel].grade_1) {
            return 0;
        }
        if (reading < snr_byte_grades[AgressivityLevel].grade_2) {
            return 1;
        }
        if (reading < snr_byte_grades[AgressivityLevel].grade_3) {
            return 2;
        }
        return 3;
    }
}

unsigned short modem_dp_read_round_trip_delay(void)
{
    Uint32 delay;
    Uint32 rate;
    Uint32 scaled;
    Sint32 result;

    delay = read_dp_ram(RAM_ROUND_TRIP, 2);
    rate = symbol_rates[read_dp_ram(RAM_BAUD, 1)];
    scaled = delay * 1000;
    if (rcdpi->conf.byte >= 0xc1 && rcdpi->conf.byte <= 0xce) {
        result = (scaled / rate) - 10;
    } else if (rcdpi->conf.byte >= 0x46 && rcdpi->conf.byte <= 0x4c) {
        result = ((delay * 10000 / rate) - 35) / 10;
    } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V32) {
        result = (scaled / V32_BAUD) - 29;
    } else {
        return 0;
    }
    if (result < 0) {
        result = 0;
    }
    return result;
}

unsigned short modem_dp_read_near_echo_level(void)
{
    return 0;
}

unsigned short modem_dp_read_far_echo_level(void)
{
    Uint16 value;

    value = read_dp_ram(RAM_FAR_ECHO, 2);
    if (dat_0cb703b6 == 0x80) {
        if (value >= 0x1100) {
            return 8;
        }
        if (value >= 0xf00) {
            return 9;
        }
        if (value >= 0xd00) {
            return 10;
        }
        if (value >= 0xc00) {
            return 11;
        }
        if (value >= 0xa00) {
            return 12;
        }
        if (value >= 0x900) {
            return 13;
        }
        if (value >= 0x700) {
            return 15;
        }
        if (value >= 0x400) {
            return 20;
        }
        if (value >= 0x250) {
            return 25;
        }
        if (value >= 0x150) {
            return 30;
        }
        if (value >= 0xc0) {
            return 35;
        }
        if (value >= 0x70) {
            return 40;
        }
        if (value >= 0x45) {
            return 45;
        }
    }
    if (dat_0cb703b6 == 0x40) {
        if (value >= 0x1300) {
            return 8;
        }
        if (value >= 0x1100) {
            return 9;
        }
        if (value >= 0xf00) {
            return 10;
        }
        if (value >= 0xd00) {
            return 11;
        }
        if (value >= 0xc00) {
            return 12;
        }
        if (value >= 0xa00) {
            return 13;
        }
        if (value >= 0x800) {
            return 15;
        }
        if (value >= 0x500) {
            return 20;
        }
        if (value >= 0x300) {
            return 25;
        }
        if (value >= 0x180) {
            return 30;
        }
        if (value >= 0xd0) {
            return 35;
        }
        if (value >= 0x80) {
            return 40;
        }
        if (value >= 0x40) {
            return 45;
        }
    }
    return 50;
}

void modem_dp_set_ring_periods(unsigned char on, unsigned char off)
{
    ring_on = on;
    ring_off = off;
    write_dp_ram(0x10f, 0, 1);
    write_dp_ram(0x21e, 1, 1);
    write_dp_ram(0x21f, 0xd2, 1);
}

char modem_dp_test_ring(void)
{
    if (rcdpi->r09.bit.unk_bit2) {
        rcdpi->r09.bit.unk_bit2 = 0;
        setup_timer(&hook_timer, TICKS(5000));
    }
    if (rcdpi->status.bit.ring) {
        setup_timer(&hook_timer, TICKS(5000));
        return 1;
    }
    return 0;
}

void modem_dp_off_hook(void)
{
    rcdpi->r07.bit.off_hook = 1;
}

void modem_dp_on_hook(void)
{
    rcdpi->r07.bit.off_hook = 0;
    setup_timer(&hook_timer, TICKS(5000));
}

void modem_dp_set_sync_mode()
{
}

void sound_device_configure_mode(void)
{
    Uint8 enabled;

    rcdpi->format.bit.unk_bit6 = 0;
    rcdpi->format.bit.unk_bit3 = 0;
    rcdpi->format.bit.unk_bit2 = 0;
    setup_timer(&dp_timer, DP_TIMEOUT);
    while (rcdpi->format.bit.unk_low != 3) {
        rcdpi->format.bit.unk_low = 3;
        if (timer_expired(dp_timer)) {
            data_pump_error(DP_ERR_ASYNC);
            return;
        }
    }
    enabled = rcdpi->r08.bit.rts;
    rcdpi->r08.bit.rts = 0;
    rcdpi->r08.bit.async = 1;
    rcdpi->r08.bit.rts = enabled;
}

void sound_device_reserved_noop()
{
}

void sound_device_clear_control_bit(void)
{
    rcdpi->r08.bit.rts = 0;
}

void sound_device_set_control_bit(void)
{
    rcdpi->r08.bit.rts = 1;
}

char sound_device_read_status_bit_five(void)
{
    return rcdpi->status.bit.cts;
}

char sound_device_read_status_bit_four(void)
{
    return rcdpi->status.bit.dsr;
}

char sound_device_read_status_bit_seven(void)
{
    return rcdpi->status.bit.dcd;
}

void modem_dp_enter_local_analog_loop(void)
{
    Uint32 timer;

    if (rcdpi->conf.byte == CONF_AUTO) {
        rcdpi->conf.byte = read_dp_ram(RAM_V34_CONF, 1);
        if (rcdpi->conf.byte == 0xc1) {
            write_dp_ram(RAM_BAUD, 0, 1);
        }
        if (rcdpi->conf.byte == 0xce) {
            write_dp_ram(RAM_BAUD, 5, 1);
        }
    }
    setup_timer(&timer, TICKS(2000));
    do {
        rcdpi->r05.bit.ceq = 0;
        rcdpi->r03.bit.unk_bit3 = 0;
        rcdpi->r09.bit.unk_bit0 = 0;
        rcdpi->r09.bit.unk_bit2 = 0;
        rcdpi->r15.bit.unk_bit1 = 0;
        rcdpi->r07.bit.analog_loop = 1;
        if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V34) {
            rcdpi->control.bit.newc = 1;
            setup_timer(&dp_timer, TICKS(100));
            while (rcdpi->abcode.byte != V34_MODULE) {
                if (timer_expired(dp_timer)) {
                    data_pump_error(DP_ERR_ABCODE);
                    return;
                }
            }
            if (!RamDownload(RAM_BANK_CONTROLLER, V34_MODULE, 1, 0, 0)) {
                data_pump_error(DP_ERR_DOWNLOAD);
                return;
            }
            setup_timer(&dp_timer, TICKS(100));
            while (rcdpi->control.bit.newc) {
                if (timer_expired(dp_timer)) {
                    data_pump_error(DP_ERR_TEST_NEWC);
                    return;
                }
            }
        } else {
            newc();
        }
        rcdpi->r09.bit.unk_bit2 = 1;
        rcdpi->r08.bit.rts = 1;
        rcdpi->r09.bit.unk_bit0 = 1;
        setup_timer(&dp_timer, TICKS(60));
        while (!timer_expired(dp_timer)) {
        }
        if (timer_expired(timer)) {
            data_pump_error(DP_ERR_ANALOG_LOOP);
            return;
        }
    } while (!rcdpi->status.bit.dsr);
}

char modem_dp_monitor_local_analog_loop(unsigned short *errors)
{
    *errors = read_dp_ram(RAM_ERRORS, 2);
    if (rcdpi->status.bit.cts && dp_carrier_detect()) {
        return 1;
    }
    return 0;
}

void modem_dp_stop_local_analog_loop(void)
{
    rcdpi->r07.bit.analog_loop = 0;
    newc();
}

void modem_dp_enable_rdl(void)
{
    rcdpi->r07.bit.rdl_enable = 1;
    rcdpi->r02.bit.v54pe = 1;
    rcflags.rdl_enabled = 1;
}

void modem_dp_disable_rdl(void)
{
    rcdpi->r07.bit.rdl_enable = 0;
    rcdpi->r02.bit.v54pe = 0;
    rcflags.rdl_enabled = 0;
}

void modem_dp_enter_remote_digital_loop(void)
{
    tst_initial_V54PE = rcdpi->r02.bit.v54pe;
    rcdpi->r02.bit.v54pe = 0;
    if (rcdpi->conf.byte == 0x84 || rcdpi->conf.byte == 0x82 ||
        rcdpi->conf.byte == 0x52) {
        rcdpi->r07.bit.rdl = 1;
    } else if ((rcdpi->conf.byte & CONF_CLASS) != CONF_V34 ||
               dp_get_tx_bit_rate() == dp_get_rx_bit_rate()) {
        write_dp_ram(0xa0f, 16, 2);
        write_dp_ram(0xb0f, 0x100, 2);
        dp_rdl_phase = RDL_ASKED;
        rcdpi->r08.bit.rdl_request = 1;
        rcdpi->r02.bit.rdl_asked = 1;
    }
}

unsigned char modem_dp_monitor_rdl_response(unsigned short *errors)
{
    *errors = 0;
    if (dp_rdl_phase == RDL_NONE) {
        if (rcdpi->status.bit.looping && rcdpi->status.bit.cts) {
            return LOOP_RUNNING;
        }
    } else {
        switch (dp_rdl_phase) {
        case RDL_ASKED:
            if (rcdpi->r08.bit.rdl_request || !rcdpi->status.bit.rdl_signal) {
                break;
            }
            dp_rdl_phase = RDL_LOOPED;
            rcdpi->r02.bit.rdl_asked = 0;
            rcdpi->status.bit.rdl_signal = 0;
            break;
        case RDL_LOOPED:
            if (rcdpi->r02.bit.self_test) {
                *errors = read_dp_ram(RAM_ERRORS, 2);
            }
            return LOOP_RUNNING;
        case RDL_ENDING:
            if (!rcdpi->r08.bit.rdl_release) {
                dp_rdl_phase = RDL_NONE;
                break;
            }
            return LOOP_CHANGING;
        }
    }
    return 0;
}

void modem_dp_stop_remote_digital_loop(void)
{
    rcdpi->r02.bit.self_test = 0;
    rcdpi->r02.bit.v54pe = tst_initial_V54PE;
    write_dp_ram(0xa0f, 2, 2);
    write_dp_ram(0xb0f, 16, 2);
    write_dp_ram(RAM_SELF_TEST, 0, 1);
    if (dp_rdl_phase) {
        dp_rdl_phase = RDL_ENDING;
        rcdpi->r08.bit.rdl_release = 1;
    } else {
        rcdpi->r07.bit.rdl = 0;
    }
}

void modem_dp_enter_self_test(void)
{
    rcdpi->r02.bit.self_test = 1;
    setup_timer(&dp_timer, TICKS(100));
    while (!timer_expired(dp_timer)) {
    }
    write_dp_ram(RAM_SELF_TEST, 0xff, 1);
}

void modem_dp_enter_local_digital_loop(void)
{
    Uint8 enabled;

    tst_initial_TXCLK = rcdpi->tx_level.bit.clock;
    enabled = rcdpi->r08.bit.rts;
    rcdpi->r08.bit.rts = 0;
    rcdpi->tx_level.bit.clock = TX_CLOCK_LOOP;
    rcdpi->r08.bit.rts = enabled;
    rcdpi->r07.bit.digital_loop = 1;
}

void modem_dp_stop_local_digital_loop(void)
{
    Uint8 enabled;

    rcdpi->r07.bit.digital_loop = 0;
    setup_timer(&dp_timer, DP_TIMEOUT);
    while (rcdpi->status.bit.looping) {
        if (timer_expired(dp_timer)) {
            data_pump_error(DP_ERR_DIGITAL_LOOP);
            return;
        }
    }
    enabled = rcdpi->r08.bit.rts;
    rcdpi->r08.bit.rts = 0;
    rcdpi->tx_level.bit.clock = tst_initial_TXCLK;
    rcdpi->r08.bit.rts = enabled;
}

unsigned char modem_dp_monitor_remote_rdl(void)
{
    if (!rcflags.rdl_enabled) {
        return 0;
    }
    switch (dp_rdl_phase) {
    case RDL_NONE:
        if (rcdpi->status.bit.rdl_signal) {
            tst_initial_V54PE = rcdpi->r02.bit.v54pe;
            rcdpi->r02.bit.v54pe = 0;
            rcdpi->r08.bit.rdl_grant = 1;
            dp_rdl_phase = RDL_FAR_ASKED;
            return LOOP_CHANGING;
        }
        if (rcdpi->status.bit.looping) {
            dp_rdl_phase = RDL_PUMP_LOOPED;
            return LOOP_RUNNING;
        }
        break;
    case RDL_FAR_ASKED:
        if (!rcdpi->r08.bit.rdl_grant) {
            rcdpi->status.bit.rdl_signal = 0;
            rcdpi->r02.bit.rdl_far_looped = 1;
            dp_rdl_phase = RDL_FAR_LOOPED;
            return LOOP_RUNNING;
        }
        return LOOP_CHANGING;
    case RDL_FAR_LOOPED:
        if (rcdpi->status.bit.rdl_signal) {
            rcdpi->r02.bit.rdl_far_looped = 0;
            rcdpi->status.bit.rdl_signal = 0;
            dp_rdl_phase = RDL_NONE;
            rcdpi->r02.bit.v54pe = tst_initial_V54PE;
            break;
        }
        return LOOP_RUNNING;
    case RDL_PUMP_LOOPED:
        /* @hack redundant: the else after the arm that returns */
        /* @hack spelling: looping compared with 1, where the bit alone would
         * do */
        if (rcdpi->status.bit.looping == 1) {
            return LOOP_RUNNING;
        } else {
            dp_rdl_phase = RDL_NONE;
        }
        break;
    }
    return 0;
}

void modem_dp_init_v90_fast_retrain(void)
{
    Uint8 value;

    dp_disable_data_mode();
    rcdpi->r15.bit.rate_range = 0;
    value = read_dp_ram(0x680, 1);
    write_dp_ram(0x680, value | 0x20, 1);
    rcdpi->r08.bit.retrain = 1;
    rcflags.retraining = 0;
    rcflags.renegotiating = 1;
}

void modem_dp_init_retrain(unsigned char min_rate, unsigned char max_rate, unsigned char min_rx_rate,
                     unsigned char max_rx_rate)
{
    Uint8 conf;
    Uint32 mask;
    Uint8 rate;
    Uint8 value;

    value = read_dp_ram(0x680, 1);
    write_dp_ram(0x680, value & 0xffdf, 1);
    dp_disable_data_mode();
    dp_get_modulation_type(&mask, &rate, &rate);
    /* @bug uninitialized: the store below takes conf unset where select_conf
     * sets none, as for a K56flex connection's MOD_K56 while rate_range is
     * clear, at 0x0cae7636 */
    select_conf(mask, min_rate, max_rate, min_rx_rate, max_rx_rate, &conf);
    handshake_status = 0;
    retrains_started++;
    if (!rcdpi->r15.bit.rate_range) {
        rcdpi->conf.byte = conf;
    }
    rcdpi->r08.bit.retrain = 1;
    rcflags.retraining = 1;
    rcflags.renegotiating = 0;
    rcflags.retrain_started = 1;
    rcdpi->r05.bit.unk_bit7 = 0;
    InitWaVariables();
    if ((rcdpi->conf.byte & CONF_V90) == CONF_V90) {
        k56flags.unk_1_7 = 1;
    } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_K56) {
        k56flags.unk_0_0 = 1;
    }
}

void modem_dp_init_rate_renegotiation(unsigned char min_rate, unsigned char max_rate)
{
    Uint32 mask;
    Uint8 conf;
    Uint8 rate;
    Uint8 value;

    value = read_dp_ram(0x680, 1);
    write_dp_ram(0x680, value & 0xffdf, 1);
    dp_disable_data_mode();
    dp_get_modulation_type(&mask, &rate, &rate);
    /* @bug uninitialized: the store below takes conf unset where select_conf
     * sets none, as for every K56flex connection's MOD_K56, at 0x0cae7790 */
    if (mask == MOD_V32BIS) {
        select_conf(mask, min_rate, max_rate, min_rate, max_rate, &conf);
    } else {
        select_conf(mask, 0, RATE_V34_MAX, min_rate, max_rate, &conf);
    }
    handshake_status = 0;
    renegotiations_started++;
    if (mask == MOD_K56 || mask == MOD_V90 || mask == MOD_V34 ||
        mask == MOD_V32BIS || k56flags.unk_0_0 || k56flags.unk_1_7) {
        rcdpi->r15.bit.rate_range = 0;
    }
    if (!rcdpi->r15.bit.rate_range) {
        rcdpi->conf.byte = conf;
    }
    rcdpi->r15.bit.renegotiate = 1;
    rcflags.retraining = 0;
    rcflags.renegotiating = 1;
    rcflags.renegotiation_retrained = 0;
    rcflags.renegotiation_started = 1;
    k56flags.b11_timing = 0;
    k56flags.renegotiation_timer_set = 0;
}

unsigned char modem_dp_detect_retrain(void)
{
    Uint8 result;

    if (rcdpi->speed.bit.retrain) {
        retrains_seen++;
        rcflags.retraining = 1;
        rcflags.renegotiating = 0;
        rcflags.retrain_started = 0;
        rcdpi->r05.bit.unk_bit7 = 0;
        InitWaVariables();
        if ((rcdpi->conf.byte & CONF_V90) == CONF_V90) {
            k56flags.unk_1_7 = 1;
        } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_K56) {
            k56flags.unk_0_0 = 1;
        }
        result = DETECT_RETRAIN;
    } else if (rcdpi->speed.bit.renegotiation) {
        result = DETECT_RENEGOTIATION;
        renegotiations_seen++;
        rcflags.retraining = 0;
        rcflags.renegotiating = 1;
        rcflags.renegotiation_retrained = 0;
        rcflags.renegotiation_started = 0;
        k56flags.b11_timing = 0;
        k56flags.renegotiation_timer_set = 0;
    } else {
        return 0;
    }
    dp_disable_data_mode();
    handshake_status = 0;
    return result;
}

unsigned char modem_dp_monitor_retrain(void)
{
    Uint8 value;

    MonitorABcode();
    if (rcdpi->conf.byte == CONF_V90 || rcdpi->conf.byte == CONF_K56 ||
        rcdpi->conf.byte == CONF_V32 || rcdpi->conf.byte == 0xaf ||
        rcdpi->conf.byte == CONF_V34 || rcdpi->conf.byte == 0x40) {
        return TRAIN_FAILED;
    }
    if (rcflags.retraining) {
        if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 && !k56flags.v90_as_v34) {
            MonitorV90Train();
        } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_K56 &&
                   !k56flags.k56_as_v34) {
            MonitorK56Train();
        } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V34 ||
                   k56flags.k56_as_v34 || k56flags.v90_as_v34) {
            MonitorV34Train();
        } else if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V32) {
            MonitorV32Train();
            if (handshake_status == HANDSHAKE_FAILED) {
                return TRAIN_FAILED;
            }
        }
        /* @hack redundant: the else after the arm that returns */
        if (dp_carrier_detect() && rcdpi->status.bit.cts &&
            !rcdpi->speed.bit.retrain) {
            rcdpi->r15.bit.rate_range = rcflags.saved_rate_range;
            read_rate_sequence(1);
            write_connect_ram();
            WaV34Disc();
            dp_enable_data_mode(data_mode, data_option, data_speed);
            if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 ||
                (rcdpi->conf.byte & CONF_CLASS) == CONF_K56 ||
                (rcdpi->conf.byte & CONF_CLASS) == CONF_V34) {
                value = read_dp_ram(0x600, 1);
                write_dp_ram(0x459, value, 1);
                value = read_dp_ram(0x601, 1);
                write_dp_ram(0x45b, value, 1);
            }
            if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 &&
                !k56flags.v90_as_v34) {
                setup_timer(&b11_timer, TICKS(3000));
                k56flags.b11_timing = 1;
            }
            return TRAIN_CONNECTED;
        } else if (rcflags.retrain_started &&
                   (rcdpi->r08.bit.retrain || !rcflags.training_progressed)) {
            return TRAIN_PENDING;
        }
        return TRAIN_RUNNING;
    }
    if (!dp_carrier_detect() || !rcdpi->status.bit.cts) {
        if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V34 ||
            k56flags.k56_as_v34 || k56flags.v90_as_v34) {
            MonitorV34RR();
        } else if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 &&
                   !k56flags.v90_as_v34) {
            MonitorV90RR();
        }
        setup_timer(&retrain_timer, TICKS(20));
        if ((rcflags.renegotiation_started && rcdpi->r15.bit.renegotiate) ||
            rcflags.renegotiation_retrained) {
            return TRAIN_PENDING;
        }
        return TRAIN_RUNNING;
    }
    if (!timer_expired(retrain_timer)) {
        return TRAIN_RUNNING;
    }
    rcdpi->r15.bit.rate_range = rcflags.saved_rate_range;
    read_rate_sequence(0);
    rcdpi->speed.bit.renegotiation = 0;
    if (!rate_sequence) {
        return TRAIN_FAILED;
    }
    write_connect_ram();
    WaV34Disc();
    dp_enable_data_mode(data_mode, data_option, data_speed);
    if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 ||
        (rcdpi->conf.byte & CONF_CLASS) == CONF_K56 ||
        (rcdpi->conf.byte & CONF_CLASS) == CONF_V34) {
        value = read_dp_ram(0x600, 1);
        write_dp_ram(0x459, value, 1);
        value = read_dp_ram(0x601, 1);
        write_dp_ram(0x45b, value, 1);
    }
    if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 && !k56flags.v90_as_v34) {
        setup_timer(&b11_timer, TICKS(3000));
        k56flags.b11_timing = 1;
    }
    return TRAIN_RENEGOTIATED;
}

void modem_dp_abort_retrain(void)
{
}

unsigned short modem_read_dp_ram(unsigned short address, unsigned char width)
{
    if (target_HwFault()) {
        return 0;
    }
    if ((address >> 8) & 0x40) {
        rcdpi->ram_control.bit.high = 1;
    } else {
        rcdpi->ram_control.bit.high = 0;
    }
    rcdpi->ram_control.bit.address = (address >> 8) & 0x0f;
    rcdpi->ram_addr.byte = address;
    rcdpi->ram_control.bit.busy = 1;
    setup_timer(&dp_timer, DP_TIMEOUT);
    while (rcdpi->ram_control.bit.busy) {
        if (timer_expired(dp_timer)) {
            data_pump_error(DP_ERR_RAM_READ);
            return 0;
        }
    }
    rcdpi->ram_control.bit.high = 0;
    if (width == 1) {
        return rcdpi->ram_data.byte;
    }
    return (rcdpi->ram_data_high.byte << 8) | rcdpi->ram_data.byte;
}

void modem_write_dp_ram(unsigned short address, unsigned short value, unsigned char width)
{
    if (target_HwFault()) {
        return;
    }
    rcdpi->ram_control.bit.address = (address >> 8) & 0x0f;
    if ((address >> 8) & 0x40) {
        rcdpi->ram_control.bit.high = 1;
    } else {
        rcdpi->ram_control.bit.high = 0;
    }
    rcdpi->ram_control.bit.write = 1;
    rcdpi->ram_addr.byte = address;
    rcdpi->ram_data.byte = value;
    if (width == 2) {
        rcdpi->ram_data_high.byte = value >> 8;
    }
    rcdpi->ram_control.bit.busy = 1;
    setup_timer(&dp_timer, DP_TIMEOUT);
    while (rcdpi->ram_control.bit.busy) {
        if (timer_expired(dp_timer)) {
            data_pump_error(DP_ERR_RAM_WRITE);
            return;
        }
    }
    rcdpi->ram_control.bit.write = 0;
    rcdpi->ram_control.bit.high = 0;
}

void modem_init_biquad_cc(unsigned short base, unsigned short b0, unsigned short b1, unsigned short b2, unsigned short a1,
                    unsigned short a2)
{
    write_biquad(base, b0, b1, b2, a1, a2);
}

void modem_init_biquad_parameter_cc(unsigned short detector, unsigned short at_ba0, unsigned short at_aa0,
                              unsigned short at_ab8, unsigned short at_bb8)
{
    write_tone_detector(detector, at_ba0, at_aa0, at_ab8, at_bb8);
}

void modem_init_tonec_cc(void)
{
    tonec_at_1650 = 0;
    tonec_at_2100 = 0;
}

/* write a biquad filter's five coefficient words at RAM base onward */
void modem_write_biquad(unsigned short base, unsigned short b0, unsigned short b1, unsigned short b2,
                         unsigned short a1, unsigned short a2)
{
    write_dp_ram(base++, b0, 2);
    write_dp_ram(base++, b1, 2);
    write_dp_ram(base++, b2, 2);
    write_dp_ram(base++, a1, 2);
    write_dp_ram(base, a2, 2);
}

/* write the four words of tone detector detector beside its filters. at_ba0
 * and at_aa0 go to RAM 0x0ba0 and 0x0aa0, plus 6 for each detector past A.
 * at_ab8 and at_bb8 go to RAM 0x0ab8 and 0x0bb8, plus 1 for each */
void modem_write_tone_detector(unsigned short detector, unsigned short at_ba0, unsigned short at_aa0,
                                unsigned short at_ab8, unsigned short at_bb8)
{
    Uint16 offset;
    Uint16 address;

    /* @hack spelling: offset assigned inside the first address, where a
     * statement of its own would do */
    address = (offset = detector * 6) + 0x0ba0;
    write_dp_ram(address, at_ba0, 2);
    address = offset + 0x0aa0;
    write_dp_ram(address, at_aa0, 2);
    address = detector + 0x0ab8;
    write_dp_ram(address, at_ab8, 2);
    address = detector + 0x0bb8;
    write_dp_ram(address, at_bb8, 2);
}

void modem_set_ram_702_bit0(void)
{
    Uint16 value;

    value = read_dp_ram(0x702, 1);
    value |= 1;
    write_dp_ram(0x702, value, 1);
}

void modem_clear_ram_702_bit0(void)
{
    Uint16 value;

    value = read_dp_ram(0x702, 1);
    value &= 0xfffe;
    write_dp_ram(0x702, value, 1);
}

void modem_set_ram_701_bit0(void)
{
    Uint16 value;

    value = read_dp_ram(0x701, 1);
    value |= 1;
    write_dp_ram(0x701, value, 1);
}

void modem_clear_ram_701_bit0(void)
{
    Uint16 value;

    value = read_dp_ram(0x701, 1);
    value &= 0xfffe;
    write_dp_ram(0x701, value, 1);
}

void modem_dp_apply_new_config(void)
{
    Uint32 timer;

    rcdpi->control.bit.newc = 1;
    setup_timer(&timer, TICKS(200));
    while (rcdpi->control.bit.newc) {
        if (timer_expired(timer)) {
            data_pump_error(DP_ERR_NEWC);
            break;
        }
    }
}

void modem_dp_analyzer(void)
{
    if (!dat_0cb7039e) {
        /* @hack spelling: dtmf compared with 0, where its negation would do */
        if (rcdpi->conf.byte == CONF_DIAL && rcdpi->r09.bit.dtmf == 0) {
            if (rcdpi->irq.bit.tx_empty) {
                if (timer_expired(pulse_timer)) {
                    target_dpNeedsHookControl(0);
                }
            } else {
                setup_timer(&pulse_timer, TICKS(100));
            }
        } else {
            target_dpNeedsHookControl(0);
        }
    }
    if (rcflags.tx_irq_deferred && timer_expired(tx_irq_timer)) {
        rcdpi->r07.bit.unk_bit0 = 0;
        rcflags.tx_irq_deferred = 0;
        rcdpi->irq.bit.tx_irq = 1;
    }
    if (k56flags.b11_timing && timer_expired(b11_timer)) {
        write_dp_ram(0xb11, 0, 2);
        k56flags.b11_timing = 0;
    }
}

void modem_dp_set_v21_detector_fax(void)
{
    set_tone_c_1650();
    setup_timer(&detect_v21_timer, TICKS(100));
}

void modem_set_tone_c_1650(void)
{
    rcdpi->r02.bit.tone_c = 1;
    write_biquad(TONE_C_PASS_FILTER, 0, 0, 0x7fff, 0, 0);
    write_biquad(TONE_C_PASS_FILTER + SECOND_FILTER, 0, 0, 0x7fff, 0, 0);
    write_biquad(TONE_C_FILTER, 0x306, 0xf9f9, 0x307, 0xc147, 0x10a6);
    write_biquad(TONE_C_FILTER + SECOND_FILTER, 0x306, 0x10d, 0x307, 0xc147,
                 0x106e);
    write_tone_detector(TONE_DETECTOR_C, 0x7e67, 0x2df, 0x2a00, 0x1c00);
    tonec_at_1650 = 1;
    tonec_at_2100 = 0;
}

/* return 1 once tone detector C has heard its tone for 100 ms, and 0
 * before */
char modem_dp_detect_v21_fax(void)
{
    if (rcdpi->tones.bit.tone_c) {
        if (timer_expired(detect_v21_timer)) {
            return 1;
        }
    } else {
        setup_timer(&detect_v21_timer, TICKS(100));
    }
    return 0;
}

char modem_dp_detect_v21_highspeed_fax(void)
{
    return rcdpi->r0a.bit.flag;
}

/* return 1 once a fax modulation carries data, and 0 before */
char modem_dp_facsimile_data_mode(void)
{
    /* @hack spelling: originate compared with 1, where the bit alone would
     * do */
    if (rcdpi->r09.bit.originate == 1) {
        if (rcdpi->status.bit.dsr && rcdpi->status.bit.cts) {
            if (!dat_0cb703ac) {
                clear_ram_702_bit0();
            }
            return 1;
        }
    } else if (rcdpi->r0a.bit.unk_bit7 && rcdpi->status.bit.dcd) {
        if (rcdpi->conf.byte == 0x01) {
            write_dp_ram(0x4803, read_dp_ram(0x4803, 2) & 0xffef, 2);
        } else if ((rcdpi->conf.byte & CONF_CLASS) == 0xb0) {
            write_dp_ram(0x270, 20, 1);
        }
        return 1;
    }
    return 0;
}

void modem_dp_enable_data_mode(unsigned char mode, unsigned char option, unsigned char speed)
{
    Uint8 value;
    Uint8 enabled;

    data_mode = mode;
    data_option = option;
    data_speed = speed;
    rcflags.unk_1_0 = 0;
    rcflags.tx_irq_deferred = 0;
    rcflags.unk_3_6 = 0;
    rcflags.rx_only = 0;
    rcflags.tx_only = 0;
    write_dp_ram(0x247, 0, 1);
    write_dp_ram(0x246, 0, 1);
    value = read_dp_ram(0x89, 1);
    write_dp_ram(0x89, value | 0x40, 1);
    rcdpi->r04.bit.fifo = 1;
    rcdpi->r08.bit.unk_bit6 = 1;
    dat_0cb703ac = 0;
    if (mode == 0) {
        value = read_dp_ram(0x32c, 1);
        value &= 0x3d;
        if (speed < 5) {
            clear_ram_702_bit0();
            clear_ram_701_bit0();
            value |= 0x80;
            if (speed == 1) {
                rcdpi->r04.bit.fifo = 0;
                if (!rcdpi->r08.bit.rts) {
                    rcflags.rx_only = 1;
                    value &= 0x3f;
                } else {
                    rcflags.tx_only = 1;
                }
            }
        } else {
            set_ram_701_bit0();
            clear_ram_702_bit0();
            if (ConvertTCISpeedToBps(dp_get_rx_bit_rate()) <=
                ConvertTCISpeedToBps(dp_get_tx_bit_rate()) >> 1) {
                value |= 0x40;
            } else {
                value |= 0x80;
            }
        }
        write_dp_ram(0x32c, value, 1);
        if (rcflags.tx_only) {
            rcdpi->irq.bit.tx_irq = 1;
        } else {
            rcdpi->irq.bit.rx_irq = 1;
        }
    } else if (mode == 1) {
        clear_ram_702_bit0();
        clear_ram_701_bit0();
        value = read_dp_ram(0x32c, 1);
        value &= 0x3f;
        value |= 0x82;
        write_dp_ram(0x32c, value, 1);
        (void)rcdpi->rx_data.byte;
        rcdpi->irq.bit.rx_irq = 1;
    } else if (mode == 2) {
        value = read_dp_ram(0x32c, 1);
        value &= 0x3f;
        if (speed < 5) {
            clear_ram_702_bit0();
            clear_ram_701_bit0();
            value |= 0x82;
            if (speed == 1) {
                rcdpi->r04.bit.fifo = 0;
            }
        } else {
            set_ram_702_bit0();
            set_ram_701_bit0();
            value |= 0xc2;
        }
        write_dp_ram(0x32c, value, 1);
        value = read_dp_ram(0xb3, 1);
        /* @hack spelling: bit 0 set or cleared through ?:, where an if and an
         * else would do */
        value = option == 1 ? value | 1 : value & ~1;
        write_dp_ram(0xb3, value, 1);
        /* @hack redundant: a test of mode, which the arm has already found 2 */
        if (mode == 2 && !is_fax_conf() && !k56flags.unk_3_7) {
            Uint32 count;

            enabled = rcdpi->r08.bit.rts;
            rcdpi->r08.bit.rts = 0;
            setup_timer(&dp_timer, DP_TIMEOUT);
            while (rcdpi->status.bit.cts) {
                if (timer_expired(dp_timer)) {
                    data_pump_error(DP_ERR_SYNC_CTS_OFF);
                    return;
                }
            }
            rcdpi->format.bit.unk_bit4 = 1;
            for (count = FORMAT_SPIN; count; count--) {
            }
            rcdpi->r08.bit.rts = enabled;
            if (enabled) {
                setup_timer(&dp_timer, DP_TIMEOUT);
                while (!rcdpi->status.bit.cts) {
                    if (timer_expired(dp_timer)) {
                        data_pump_error(DP_ERR_SYNC_CTS_ON);
                        return;
                    }
                }
            }
        } else {
            rcdpi->format.bit.unk_bit4 = 1;
        }
        setup_timer(&dp_timer, DP_TIMEOUT);
        while (rcdpi->r0c.bit.rx_waiting) {
            (void)rcdpi->rx_data.byte;
            if (timer_expired(dp_timer)) {
                data_pump_error(DP_ERR_SYNC_DRAIN);
                return;
            }
        }
        if (rcdpi->r04.bit.fifo) {
            write_dp_ram(0x247, 4, 1);
            rcflags.saved_fifo = 1;
        } else {
            rcflags.saved_fifo = 0;
            write_dp_ram(0x246, 4, 1);
        }
        value = read_dp_ram(RAM_RATE_RANGE_CONTROL, 1);
        write_dp_ram(RAM_RATE_RANGE_CONTROL, value | 0x40, 1);
        rcdpi->control.bit.new_status = 0;
        rcflags.unk_2_7 = rcdpi->r0a.bit.unk_bit5;
        rcflags.unk_2_6 = rcdpi->r0a.bit.unk_bit4;
        rcflags.unk_2_5 = rcdpi->r0a.bit.unk_bit3;
        rcflags.unk_2_4 = rcdpi->r0a.bit.unk_bit0;
        rcdpi->control.bit.status_irq = 1;
        rcdpi->irq.bit.rx_irq = 1;
    } else {
        write_dp_ram(0x32c, 0xc0, 1);
        set_ram_701_bit0();
        clear_ram_702_bit0();
        if (rcdpi->format.bit.unk_bit4) {
            if (!is_fax_conf()) {
                enabled = rcdpi->r08.bit.rts;
                rcdpi->r08.bit.rts = 0;
                setup_timer(&dp_timer, DP_TIMEOUT);
                while (rcdpi->status.bit.cts) {
                    if (timer_expired(dp_timer)) {
                        data_pump_error(DP_ERR_ASYNC_CTS_OFF);
                        return;
                    }
                }
                rcdpi->format.bit.unk_bit4 = 0;
                rcdpi->r08.bit.rts = enabled;
                if (enabled) {
                    setup_timer(&dp_timer, DP_TIMEOUT);
                    while (!rcdpi->status.bit.cts) {
                        if (timer_expired(dp_timer)) {
                            data_pump_error(DP_ERR_ASYNC_CTS_ON);
                            return;
                        }
                    }
                }
            } else {
                rcdpi->format.bit.unk_bit4 = 0;
            }
        }
        rcdpi->irq.bit.rx_irq = 1;
    }
    target_InstallDpIrq(dp_interrupt);
}

void modem_dp_disable_data_mode(void)
{
    Uint8 enabled;
    Uint8 ready;

    target_InstallDpIrq(NULL);
    rcdpi->irq.bit.tx_irq = 0;
    rcdpi->irq.bit.rx_irq = 0;
    rcdpi->control.bit.status_irq = 0;
    if (rcdpi->format.bit.unk_bit4) {
        ready = rcdpi->status.bit.cts;
        enabled = rcdpi->r08.bit.rts;
        rcdpi->r08.bit.rts = 0;
        setup_timer(&dp_timer, DP_TIMEOUT);
        while (rcdpi->status.bit.cts) {
            if (timer_expired(dp_timer)) {
                data_pump_error(DP_ERR_DISABLE_CTS_OFF);
                return;
            }
        }
        rcdpi->format.bit.unk_bit4 = 0;
        rcdpi->r08.bit.rts = enabled;
        if (enabled && ready) {
            setup_timer(&dp_timer, DP_TIMEOUT);
            while (!rcdpi->status.bit.cts) {
                if (timer_expired(dp_timer)) {
                    data_pump_error(DP_ERR_DISABLE_CTS_ON);
                    return;
                }
            }
        }
    }
}

void modem_dp_enable_tx_irqs(void)
{
    if (rcflags.in_interrupt) {
        rcflags.saved_tx_irq = 1;
    } else {
        rcdpi->irq.bit.tx_irq = 1;
    }
}

void modem_dp_disable_tx_irqs(void)
{
    if (rcflags.in_interrupt) {
        rcflags.saved_tx_irq = 0;
    } else {
        rcdpi->irq.bit.tx_irq = 0;
    }
}

char modem_dp_tx_irqs_enabled(void)
{
    char enabled;

    if (rcflags.unk_1_0 || rcflags.tx_irq_deferred || rcflags.unk_3_6) {
        return 1;
    }
    /* @hack spelling: enabled, a local for the result, where returning it would
     * do */
    enabled =
        rcflags.in_interrupt ? rcflags.saved_tx_irq : rcdpi->irq.bit.tx_irq;
    return enabled;
}

char modem_dp_get_rx_data_byte(unsigned char *byte)
{
    if (rcdpi->r0c.bit.rx_waiting || rcdpi->irq.bit.rx_full) {
        *byte = rcdpi->rx_data.byte;
        return 1;
    }
    return 0;
}

char modem_dp_ready_to_tx_data(void)
{
    /* @hack redundant: the else after the arm that returns */
    if (rcflags.rx_only) {
        return 0;
    } else {
        return rcdpi->r04.bit.fifo ? rcdpi->r0d.bit.tx_room
                                   : rcdpi->irq.bit.tx_empty;
    }
}

void modem_dp_tx_data_byte(unsigned char byte)
{
    rcdpi->tx_data.byte = byte;
}

void modem_dp_fill_tx_fifo(void)
{
}

unsigned long modem_dp_tx_fifo_empty_time(void)
{
    Uint8 rate;

    rate = dp_get_tx_bit_rate();
    /* @hack redundant: the else after the arm that returns */
    if (dat_0cb703ac == 1) {
        switch (rate) {
        case 2:
            return 96;
        case 3:
            return 48;
        case 4:
            return 24;
        case 5:
            return 16;
        case 6:
            return 12;
        case 7:
            return 10;
        case 8:
            return 8;
        }
        return 1;
    } else {
        if (rate > 5) {
            return 2;
        }
        switch (rate) {
        case 0:
            return 171;
        case 1:
            /* @hack redundant: a store of data_mode that never runs */
            if (0) {
                data_mode = 0;
            }
            if (rcdpi->format.bit.unk_bit4) {
                return 13;
            }
            return 4;
        case 2:
            return 11;
        case 3:
            return 6;
        case 4:
            return 3;
        case 5:
            return 2;
        }
    }
    return 1;
}

char modem_dp_test_irq_pending(void)
{
    if (!rcdpi->irq.bit.unk_bit6 && !rcdpi->irq.bit.unk_bit7 &&
        !rcdpi->control.bit.unk_bit7 && !rcdpi->control.bit.unk_bit6) {
        return 0;
    }
    return 1;
}

void modem_dp_interrupt(void)
{
    Uint16 count = INTERRUPT_REPEATS;

    rcflags.in_interrupt = 1;
    rcflags.saved_tx_irq = rcdpi->irq.bit.tx_irq;
    rcflags.saved_status_irq = rcdpi->control.bit.status_irq;
    rcflags.saved_rx_irq = rcdpi->irq.bit.rx_irq;
    rcdpi->irq.bit.tx_irq = 0;
    rcdpi->control.bit.status_irq = 0;
    rcdpi->irq.bit.rx_irq = 0;
    do {
        rcdpi->control.bit.new_status = 0;
        dce_interrupt();
        rcdpi->control.bit.new_status = 0;
        if (count-- == 0) {
            data_pump_error(DP_ERR_INTERRUPT);
            return;
        }
    } while (rcdpi->irq.bit.rx_full ||
             (rcflags.saved_tx_irq && rcdpi->irq.bit.tx_empty) ||
             (rcflags.saved_status_irq && rcdpi->control.bit.new_status));
    rcdpi->irq.bit.tx_irq = rcflags.saved_tx_irq;
    rcdpi->control.bit.status_irq = rcflags.saved_status_irq;
    rcdpi->irq.bit.rx_irq = rcflags.saved_rx_irq;
    rcflags.in_interrupt = 0;
}

void modem_dp_start_sending_clear_down(void)
{
    dp_disable_data_mode();
    if ((rcdpi->conf.byte >= 0xc1 && rcdpi->conf.byte <= 0xce) ||
        (rcdpi->conf.byte >= 0x91 && rcdpi->conf.byte <= 0x9d) ||
        (rcdpi->conf.byte & CONF_V90) == CONF_V90) {
        rcdpi->r15.bit.rate_range = 0;
        rcdpi->conf.byte = CONF_V34;
        rcdpi->r15.bit.renegotiate = 1;
        setup_timer(&clear_down_timer, TICKS(2000));
        clear_down_started = 1;
    } else if (rcdpi->conf.byte >= 0x71 && rcdpi->conf.byte <= 0x76) {
        rcdpi->r15.bit.rate_range = 0;
        rcdpi->conf.byte = CONF_V32;
        rcdpi->r15.bit.renegotiate = 1;
        setup_timer(&clear_down_timer, TICKS(1000));
        clear_down_started = 1;
    } else {
        clear_down_started = 0;
    }
}

char modem_dp_is_clear_down_sent(void)
{
    if (clear_down_started && rcdpi->r15.bit.renegotiate &&
        !timer_expired(clear_down_timer)) {
        return 0;
    }
    return 1;
}

unsigned long modem_dp_read_ram_location(unsigned short address)
{
    return read_dp_ram(address, 2);
}

unsigned short modem_dp_report_fw(void)
{
    return DspDbGetRamFlexPcmVersion();
}

void modem_dp_get_avail_mod_type(unsigned long *mask, unsigned char *rate)
{
    if (!(read_dp_ram(0x9f, 1) & 0x80)) {
        *mask = 0x005f00ff;
    } else {
        *mask = 0x005f02ff;
    }
    if (*mask & (MOD_K56 | MOD_V90)) {
        *rate = RATE_V90_RX_MAX;
    } else {
        *rate = RATE_V34_MAX;
    }
}

void modem_dp_transmit_ptt(unsigned char mode, unsigned char guard, unsigned char level)
{
    char started = 0;

    dp_set_tx_level(level);
    /* @hack redundant: the else after the arm that returns */
    if (mode <= 15) {
        dp_set_dtmf_duration(0, 0);
        dp_set_dial_mode();
        if (mode < 10) {
            dp_dial_number(mode);
        } else {
            switch (mode) {
            case 10:
                dp_dial_number(14);
                break;
            case 11:
                dp_dial_number(10);
                break;
            case 12:
                dp_dial_number(11);
                break;
            case 13:
                dp_dial_number(12);
                break;
            case 14:
                dp_dial_number(15);
                break;
            case 15:
                dp_dial_number(13);
                break;
            }
        }
        return;
    } else {
        switch (mode) {
        case 16:
            rcdpi->r07.bit.unk_bit0 = 1;
            rcdpi->conf.byte = CONF_V21;
            break;
        case 17:
            rcdpi->r07.bit.unk_bit0 = 1;
            rcdpi->conf.byte = 0xa8;
            break;
        case 18:
            rcdpi->r07.bit.unk_bit0 = 1;
            rcdpi->conf.byte = 0xa4;
            break;
        case 19:
            rcdpi->r07.bit.unk_bit0 = 1;
            rcdpi->conf.byte = 0xa1;
            break;
        case 21:
            rcdpi->r07.bit.unk_bit0 = 1;
            rcdpi->conf.byte = 0x52;
            break;
        case 22:
            rcdpi->r07.bit.unk_bit0 = 1;
            rcdpi->conf.byte = 0x84;
            break;
        case 23:
            dp_set_guard_tone(guard);
            rcdpi->conf.byte = 0x51;
            break;
        case 24:
            dp_set_guard_tone(guard);
            rcdpi->r07.bit.unk_bit0 = 0;
            rcdpi->conf.byte = 0x82;
            break;
        case 25:
            rcdpi->r07.bit.unk_bit0 = 0;
            rcdpi->conf.byte = CONF_V21;
            break;
        case 26:
            rcdpi->conf.byte = 0x75;
            break;
        case 27:
            rcdpi->conf.byte = CONF_V32BIS_14400;
            break;
        case 28:
            rcdpi->r07.bit.unk_bit0 = 0;
            rcdpi->conf.byte = 0xa8;
            break;
        case 29:
            rcdpi->r07.bit.unk_bit0 = 0;
            rcdpi->conf.byte = 0xa4;
            break;
        case 30:
            rcdpi->r07.bit.unk_bit0 = 0;
            rcdpi->conf.byte = 0xa1;
            break;
        case 31:
            rcdpi->conf.byte = 0x86;
            return;
        case 32:
            dp_start_tone_generator(2100);
            return;
        case 33:
            dp_set_guard_tone(2);
            rcdpi->conf.byte = 0x86;
            break;
        case 34:
            dp_start_tone_generator(1300);
            return;
        case 35:
            dp_start_tone_generator(1100);
            return;
        case 36:
            break;
        case 37:
            rcdpi->conf.byte = 0x01;
            break;
        case 38:
            rcdpi->conf.byte = 0x02;
            break;
        case 39:
            rcdpi->conf.byte = 0x12;
            break;
        case 40:
            rcdpi->conf.byte = 0x14;
            break;
        case 41:
            dp_set_short_train(0);
            rcdpi->conf.byte = 0xb8;
            break;
        case 42:
            dp_set_short_train(1);
            rcdpi->conf.byte = 0xb8;
            break;
        case 43:
            dp_set_short_train(0);
            rcdpi->conf.byte = 0xb4;
            break;
        case 44:
            dp_set_short_train(1);
            rcdpi->conf.byte = 0xb4;
            break;
        case 45:
            dp_set_short_train(0);
            rcdpi->conf.byte = 0xb2;
            break;
        case 46:
            dp_set_short_train(1);
            rcdpi->conf.byte = 0xb2;
            break;
        case 47:
            dp_set_short_train(0);
            rcdpi->conf.byte = 0xb1;
            break;
        case 48:
            dp_set_short_train(1);
            rcdpi->conf.byte = 0xb1;
            break;
        case 49:
            rcdpi->conf.byte = 0x71;
            break;
        case 50:
            rcdpi->conf.byte = 0x75;
            break;
        case 51:
            rcdpi->conf.byte = 0x71;
            break;
        case 52:
            rcdpi->conf.byte = 0x78;
            break;
        case 53:
            rcdpi->conf.byte = 0x74;
            break;
        case 54:
            rcdpi->conf.byte = 0x72;
            break;
        case 55:
            rcdpi->conf.byte = CONF_V32BIS_14400;
            break;
        case 56:
            dp_set_modulation_type(MOD_V34, 5, 5, 5, 5);
            started = 1;
            break;
        case 57:
            dp_set_modulation_type(MOD_V34, 6, 6, 6, 6);
            started = 1;
            break;
        case 58:
            dp_set_modulation_type(MOD_V34, 7, 7, 7, 7);
            started = 1;
            break;
        case 59:
            dp_set_modulation_type(MOD_V34, 8, 8, 8, 8);
            started = 1;
            break;
        case 60:
            dp_set_modulation_type(MOD_V34, 12, 12, 12, 12);
            started = 1;
            break;
        case 61:
            dp_set_modulation_type(MOD_V34, 13, 13, 13, 13);
            started = 1;
            break;
        case 62:
            dp_set_modulation_type(MOD_V34, 14, 14, 14, 14);
            started = 1;
            break;
        case 63:
            dp_set_modulation_type(MOD_V34, 21, 21, 21, 21);
            started = 1;
            break;
        case 64:
            dp_set_modulation_type(MOD_V34, 22, 22, 22, 22);
            started = 1;
            break;
        case 65:
            dp_set_modulation_type(MOD_V34, 23, 23, 23, 23);
            started = 1;
            break;
        case 66:
            dp_set_modulation_type(MOD_V34, 25, 25, 25, 25);
            started = 1;
            break;
        case 67:
            dp_set_modulation_type(MOD_V34, 29, 29, 29, 29);
            started = 1;
            break;
        case 68:
            dp_set_modulation_type(MOD_V34, 32, 32, 32, 32);
            started = 1;
            break;
        default:
            return;
        }
    }
    if (started) {
        rcdpi->conf.byte = read_dp_ram(RAM_V34_CONF, 1);
        if (rcdpi->conf.byte == 0xc1) {
            write_dp_ram(RAM_BAUD, 0, 1);
        }
        if (rcdpi->conf.byte == 0xce) {
            write_dp_ram(RAM_BAUD, 5, 1);
        }
    }
    rcdpi->r15.bit.auto_mode = 0;
    rcdpi->r08.bit.rts = 1;
    rcdpi->r09.bit.unk_bit2 = 1;
    rcdpi->r09.bit.unk_bit0 = 1;
    rcdpi->r15.bit.unk_bit1 = 1;
    rcdpi->r07.bit.analog_loop = 1;
    if (started) {
        rcdpi->control.bit.newc = 1;
        setup_timer(&dp_timer, TICKS(100));
        while (rcdpi->abcode.byte != V34_MODULE) {
            if (timer_expired(dp_timer)) {
                data_pump_error(DP_ERR_ABCODE);
                return;
            }
        }
        if (!RamDownload(RAM_BANK_CONTROLLER, V34_MODULE, 1, 0, 0)) {
            data_pump_error(DP_ERR_DOWNLOAD);
            return;
        }
        setup_timer(&dp_timer, TICKS(100));
        while (rcdpi->control.bit.newc) {
            if (timer_expired(dp_timer)) {
                data_pump_error(DP_ERR_TEST_NEWC);
                return;
            }
        }
    } else {
        newc();
    }
}

void modem_dp_set_volume(unsigned char volume)
{
    if (volume == 1) {
        rcdpi->volume.bit.level = volume_state = 3;
    } else if (volume == 2) {
        rcdpi->volume.bit.level = volume_state = 1;
    } else if (volume == 3) {
        rcdpi->volume.bit.level = volume_state = 2;
    } else {
        rcdpi->volume.bit.level = volume_state = 0;
    }
}

unsigned char modem_dp_get_eqm10(void)
{
    return read_dp_ram(RAM_EQM10, 1);
}

char modem_dp_will_eqm_be_ok()
{
    if (dp_get_eqm10() < EQM10_OK) {
        return 1;
    }
    return 0;
}

/* return RAM_BAUD's index of the symbol rate. a K56flex or V.90
 * configuration that doesn't run V.34 returns BAUD_NONE */
unsigned char modem_dp_get_rx_baud_rate(void)
{
    /* @hack redundant: the else after the arm that returns */
    if (((rcdpi->conf.byte & CONF_V90) == CONF_V90 && !k56flags.v90_as_v34) ||
        ((rcdpi->conf.byte & CONF_CLASS) == CONF_K56 && !k56flags.k56_as_v34)) {
        return BAUD_NONE;
    } else {
        return read_dp_ram(RAM_BAUD, 1);
    }
}

void modem_dp_get_tx_baud_rate(void)
{
    Uint8 rate;

    rate = read_dp_ram(RAM_BAUD, 1);
}

/* return the speed code of the V.90 receive rate whose index in RAM_RX_RATE
 * is rate. an index of 0, or past 22, returns itself */
unsigned char modem_v90_rx_speed(unsigned char rate)
{
    switch (rate) {
    case 1:
        rate = 14;
        break;
    case 2:
        rate = 16;
        break;
    case 3:
        rate = 17;
        break;
    case 4:
        rate = 19;
        break;
    case 5:
        rate = 20;
        break;
    case 6:
        rate = 23;
        break;
    case 7:
        rate = 24;
        break;
    case 8:
        rate = 25;
        break;
    case 9:
        rate = 28;
        break;
    case 10:
        rate = 29;
        break;
    case 11:
        rate = 30;
        break;
    case 12:
        rate = 32;
        break;
    case 13:
        rate = 33;
        break;
    case 14:
        rate = 34;
        break;
    case 15:
        rate = 36;
        break;
    case 16:
        rate = 37;
        break;
    case 17:
        rate = 38;
        break;
    case 18:
        rate = 40;
        break;
    case 19:
        rate = 41;
        break;
    case 20:
        rate = 42;
        break;
    case 21:
        rate = 44;
        break;
    case 22:
        rate = 45;
        break;
    }
    return rate;
}

/* the same for K56flex, whose index of 0, or past 13, returns itself */
unsigned char modem_k56_rx_speed(unsigned char rate)
{
    switch (rate) {
    case 1:
        rate = 19;
        break;
    case 2:
        rate = 22;
        break;
    case 3:
        rate = 24;
        break;
    case 4:
        rate = 26;
        break;
    case 5:
        rate = 29;
        break;
    case 6:
        rate = 31;
        break;
    case 7:
        rate = 33;
        break;
    case 8:
        rate = 35;
        break;
    case 9:
        rate = 37;
        break;
    case 10:
        rate = 39;
        break;
    case 11:
        rate = 41;
        break;
    case 12:
        rate = 43;
        break;
    case 13:
        rate = 45;
        break;
    }
    return rate;
}

/* the same for V.34, whose index of 0, or past 14, returns itself */
unsigned char modem_v34_rx_speed(unsigned char rate)
{
    switch (rate) {
    case 1:
        rate = 3;
        break;
    case 2:
        rate = 4;
        break;
    case 3:
        rate = 5;
        break;
    case 4:
        rate = 6;
        break;
    case 5:
        rate = 7;
        break;
    case 6:
        rate = 8;
        break;
    case 7:
        rate = 9;
        break;
    case 8:
        rate = 10;
        break;
    case 9:
        rate = 11;
        break;
    case 10:
        rate = 12;
        break;
    case 11:
        rate = 13;
        break;
    case 12:
        rate = 15;
        break;
    case 13:
        rate = 18;
        break;
    case 14:
        rate = 21;
        break;
    }
    return rate;
}

/* return the speed code of rate, as rcdpi's speed reports it, 0 to 29. a
 * rate past 29 returns itself */
unsigned char modem_register_speed(unsigned char rate)
{
    switch (rate) {
    case 0:
    case 1:
        rate = 1;
        break;
    case 2:
        rate = 2;
        break;
    case 3:
        rate = 3;
        break;
    case 4:
        rate = 4;
        break;
    case 5:
        rate = 6;
        break;
    case 6:
        rate = 7;
        break;
    case 7:
        rate = 8;
        break;
    case 8:
        rate = 5;
        break;
    case 9:
        rate = 9;
        break;
    case 10:
        rate = 10;
        break;
    case 11:
        rate = 11;
        break;
    case 12:
        rate = 12;
        break;
    case 13:
        rate = 13;
        break;
    case 14:
        rate = 15;
        break;
    case 15:
        rate = 18;
        break;
    case 16:
        rate = 21;
        break;
    case 17:
        rate = 19;
        break;
    case 18:
        rate = 22;
        break;
    case 19:
        rate = 24;
        break;
    case 20:
        rate = 26;
        break;
    case 21:
        rate = 29;
        break;
    case 22:
        rate = 31;
        break;
    case 23:
        rate = 33;
        break;
    case 24:
        rate = 35;
        break;
    case 25:
        rate = 37;
        break;
    case 26:
        rate = 39;
        break;
    case 27:
        rate = 41;
        break;
    case 28:
        rate = 43;
        break;
    case 29:
        rate = 45;
        break;
    }
    return rate;
}

unsigned char modem_dp_get_tx_bit_rate(void)
{
    /* @hack redundant: the else after the arm that returns */
    if ((rcdpi->conf.byte & CONF_CLASS) == CONF_K56 ||
        (rcdpi->conf.byte & CONF_CLASS) == CONF_V34 ||
        (rcdpi->conf.byte & CONF_V90) == CONF_V90) {
        return register_speed(rcdpi->speed.bit.rate);
    } else {
        return register_speed(rcdpi->speed.old.rate);
    }
}

unsigned char modem_dp_get_rx_bit_rate(void)
{
    if ((rcdpi->conf.byte & CONF_V90) == CONF_V90 && !k56flags.v90_as_v34) {
        return v90_rx_speed(read_dp_ram(RAM_RX_RATE, 1));
    }
    if ((rcdpi->conf.byte & CONF_CLASS) == CONF_K56 && !k56flags.k56_as_v34) {
        return k56_rx_speed(read_dp_ram(RAM_RX_RATE, 1));
    }
    if ((rcdpi->conf.byte & CONF_CLASS) == CONF_V34 || k56flags.k56_as_v34 ||
        k56flags.v90_as_v34) {
        return v34_rx_speed(read_dp_ram(RAM_RX_RATE, 1));
    }
    return register_speed(rcdpi->speed.old.rate);
}

char modem_dp_test(void)
{
    rcdpi = targetGetComMemInterfaceAddr();
    if (!dp_hardware_reset()) {
        return 0;
    }
    return 1;
}
