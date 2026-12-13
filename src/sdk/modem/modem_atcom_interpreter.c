/* @unit 0c2e3400-0c2e6978 @data 0c301118-0c301514 @fill 00 @shc 5.0r26 -extra=a=400 */
#define at_commands modem_at_commands
#define command_next modem_at_command_next
#define command_test_only modem_at_command_test_only
#define command_basic modem_at_command_basic
#define at_command_answer modem_at_command_answer
#define answer_modem_on_pstn modem_answer_on_pstn
#define at_command_dial modem_at_command_dial
#define do_modem_dial_on_pstn modem_dial_on_pstn
#define get_dial_string modem_at_get_dial_string
#define dial_slot modem_at_dial_slot
#define echo_number modem_at_echo_number
#define at_command_hang_up modem_at_command_hang_up
#define hang_up modem_at_hang_up
#define H0_common_section modem_at_h0_common_section
#define command_off_hook modem_at_command_off_hook
#define off_hook modem_at_off_hook
#define identify_modem modem_at_identify_modem
#define speaker_level modem_at_speaker_level
#define speaker_mode modem_at_speaker_mode
#define speaker_update modem_at_speaker_update
#define return_online modem_at_return_online
#define resume_data modem_at_resume_data
#define at_register_command modem_at_register_command
#define update_phone_jack modem_at_update_phone_jack
#define at_reset_profile modem_at_reset_profile
#define ampersand_command modem_at_ampersand_command
#define set_data_carrier_detect_option modem_at_set_dcd_option
#define set_data_terminal_option modem_at_set_dtr_option
#define load_factory_profile modem_at_load_factory_profile
#define sync_mode modem_at_sync_mode
#define set_data_set_ready_options modem_at_set_dsr_option
#define test_command modem_at_test_command
#define start_test modem_at_start_test
#define at_prepare_command modem_at_prepare_command
#define at_finish_command modem_at_finish_command
#define at_dial_restricted modem_at_dial_restricted
#define atcomResetBlackList modem_at_reset_black_list
#define AT_BLACKLISTED_TEXT modem_at_blacklisted_text
#define AT_RESULT_29 modem_at_result_29
#define AT_IDENTIFICATION_A modem_at_identification_a
#define AT_IDENTIFICATION_B modem_at_identification_b
#define AT_IDENTIFICATION_R1 modem_at_identification_r1
#define AT_IDENTIFICATION_R3 modem_at_identification_r3
#define AT_PRODUCT_ID modem_at_product_id
#define AT_REVISION_TEXT modem_at_revision_text
#define at_port_rates modem_at_port_rates
#define at_x_bits modem_at_x_bits
#define hang_up_inserted modem_at_hang_up_inserted
#define at_dial_history modem_at_dial_history
#define BL_Checking modem_blacklist_check_number
#define BL_Dial_Delay modem_blacklist_print_delay
#define BL_Condition modem_blacklist_handle_event
#define CMD_B_PT modem_cmd_buf_pos
#define CMD_ECHO_TIM modem_cmd_echo_timer
#define CompiledTime modem_compiled_time
#define GetLengthOfDialString modem_flash_dial_string_length
#define OFF_HOOK_TIM modem_off_hook_timer
#define ON_LI_TIM modem_on_line_timer
#define S18_timer modem_sreg_18_timer
#define S23_to_fmt modem_s23_to_fmt
#define SS41 modem_sreg_41
#define STATUS_BITS modem_status_bits
#define S_REG modem_sreg_factory_defaults
#define S_range_max modem_sreg_range_max
#define S_range_min modem_sreg_range_min
#define TCI_got_format modem_configure_rate_and_format
#define TCI_sw_reset modem_session_reset
#define TIM_10MS modem_transfer_tick
#define adj_spk_level modem_adj_spk_level
#define at_command_timer modem_at_command_timer
#define at_pending_profile modem_at_pending_profile
#define at_profile_1 modem_at_profile_1
#define at_profile_2 modem_at_profile_2
#define cmd_HALT modem_cmd_halt
#define cmd_OIS modem_cmd_load_ois
#define cmd_parameter_buffer modem_cmd_parameter_buffer
#define cmd_response_buffer modem_cmd_response_buffer
#define country_CheckSregLimits modem_country_check_sreg_limits
#define dce_tx_brk modem_dce_tx_break
#define dial_buffer modem_dial_buffer
#define dial_string_ptr modem_dial_string_ptr
#define dp_disable_rdl modem_dp_disable_rdl
#define dp_enable_rdl modem_dp_enable_rdl
#define dp_get_rx_bit_rate modem_dp_get_rx_bit_rate
#define dp_get_tx_bit_rate modem_dp_get_tx_bit_rate
#define dp_init_data_pump modem_dp_init_data_pump
#define dp_off_hook modem_dp_off_hook
#define dp_report_fw modem_dp_report_fw
#define dp_start_sending_clear_down modem_dp_start_sending_clear_down
#define dte_set_tst modem_dte_set_tst
#define dte_speed_restriction modem_dte_speed_restriction
#define fixed_dte_format modem_fixed_dte_format
#define fixed_dte_speed modem_fixed_dte_speed
#define format_of_AT modem_at_format
#define get_ring_state modem_get_ring_state
#define go_off_line modem_release_active_link
#define init_on_line modem_init_on_line
#define li_set_hook modem_li_set_hook
#define li_set_rj11 modem_li_set_rj11
#define line_monitor_phase modem_transfer_mode
#define lnk_timeDisplayCompiledTime modem_lnk_time_display_compiled_time
#define maintain modem_maintain
#define maintain_phase modem_maintain_phase
#define modem_connect modem_connect_established
#define read_dial_and_logon_strings modem_flash_read_dial_and_logon
#define s27_copy modem_sreg_27_copy
#define s31_copy modem_sreg_31_copy
#define select_dce_speed modem_select_dce_speed
#define set_command_mode modem_set_command_mode
#define setup_timer modem_setup_timer
#define speed_of_AT modem_at_speed
#define speed_of_dce modem_reported_tx_rate_code
#define target_control modem_target_control
#define target_get_TD modem_target_get_td
#define target_id modem_target_id
#define target_local_digital_loop modem_target_local_digital_loop
#define target_send_dp_version modem_target_send_dp_version
#define target_set_volume modem_target_set_volume
#define test_phase modem_data_test_phase
#define timer_expired modem_timer_expired
#define umCarrierDetected modem_carrier_detected
#define update_OIS modem_update_ois
#define update_SS22 modem_update_config_flags
#define v25terUpdateV25terPar modem_v25ter_update_parameters
#define vxd_dte_get_dtr modem_dte_test_dtr_low
#define vxd_dte_set_cts modem_dte_set_cts
#define vxd_dte_set_dcd modem_dte_set_dcd
#define vxd_dte_set_dsr modem_dte_set_dsr
#define vxd_dte_tx_buff_empty modem_dte_test_tx_empty
/* Katana modem.lib atcom.c (SA2 sdk/modem/atcom.c), the AT interpreter from the configuration report to copy_dial_string, with its texts. The #defines below bind SA2's names of the functions this unit defines and calls, and of
 * its data, to this game's names */
#define ConvertTCISpeedToBps modem_tci_speed_to_bps
#define advance_ptr_and_eliminate_space modem_advance_ptr_and_eliminate_space
#define at_backslash_command modem_at_backslash_command
#define at_bang_command modem_at_bang_command
#define at_country_command modem_at_country_command
#define at_dollar_command modem_at_dollar_command
#define at_finish_key modem_at_finish_key
#define at_hash_command modem_at_hash_command
#define at_hex_digit modem_at_hex_digit
#define at_line_available modem_at_line_available
#define at_paren_command modem_at_paren_command
#define at_percent_command modem_at_percent_command
#define at_save_profile modem_at_save_profile
#define at_skip_separators modem_at_skip_separators
#define at_star_command modem_at_star_command
#define at_tilde_command modem_at_tilde_command
#define at_v25_command modem_at_v25_command
#define convert_value_to_ascii modem_format_unsigned_radix
#define copy_dial_string modem_copy_dial_string
#define country_CheckAllSregDefaults modem_country_check_all_sreg_defaults
#define country_CheckCountry modem_country_check_country
#define country_InitCountry modem_country_init_country
#define country_parameter modem_at_country_parameter
#define dp_get_modulation_type modem_dp_get_modulation_type
#define dp_read_eqm modem_dp_read_eqm
#define dp_read_far_echo_level modem_dp_read_far_echo_level
#define dp_read_near_echo_level modem_dp_read_near_echo_level
#define dp_read_ram_location modem_dp_read_ram_location
#define dp_read_rec_level modem_dp_read_rec_level
#define dp_read_round_trip_delay modem_dp_read_round_trip_delay
#define dp_set_dtmf modem_dp_set_dtmf
#define dp_transmit_PTT modem_dp_transmit_ptt
#define eedrvSaveCountryCode modem_flash_set_country_code
#define eeprom_read_data modem_flash_read_bytes
#define hangup_voice_call modem_at_hangup_voice_call
#define isphonedigit modem_dtmf_is_valid_digit
#define lestConvertDpRate modem_decode_line_rate
#define li_get_lcs modem_li_get_lcs
#define memory_diagnostic modem_at_memory_diagnostic
#define message_byte_to_dte modem_message_byte_to_dte
#define read_number modem_at_read_number
#define report_line modem_at_report_line
#define scm_set_PTT_homologation_phase modem_scm_set_ptt_homologation_phase
#define send_bps_message modem_send_bps_message
#define send_coded_message modem_send_coded_message
#define send_conf_to_dte modem_send_conf_to_dte
#define send_configuration_to_dte modem_send_configuration_to_dte
#define send_cr_lf modem_send_cr_lf
#define send_dc_cr_lf modem_send_dc_cr_lf
#define send_list_of_dial_string modem_send_list_of_dial_string
#define send_message modem_send_message
#define set_dte_for_message modem_set_dte_for_message
#define set_error_control modem_at_set_error_control
#define sprintf runtime_sprintf
#define v25_result modem_at_v25_result
#define v25terReadCommand modem_v25ter_read_command
#define write_profile_to_eeprom modem_flash_write_profile
#define BMRregisters modem_bmr_registers
#define CMD_BUF modem_cmd_buffer
#define Last_BMR27 modem_ecdc_last_bmr27
#define Last_BMR29 modem_ecdc_last_bmr29
#define S3_THEN modem_sreg_3
#define S4_MASK modem_sreg_4_mask
#define Sregisters modem_s_registers
#define at_active_registers modem_at_active_registers
#define at_c_values modem_at_c_values
#define at_com_result modem_status_saved_byte
#define at_e_values modem_at_e_values
#define at_k_values modem_at_k_values
#define at_link_values modem_at_link_values
#define at_n_values modem_at_n_values
#define at_saved_registers modem_at_saved_registers
#define at_x_values modem_at_x_values
#define cur_cnt modem_current_country
#define interrogation modem_interrogation
#define last_connection_rx_speed modem_current_tx_rate_code
#define last_connection_tx_speed modem_current_rx_rate_code
#define last_s_used last_s_used
#define line_length modem_line_length
#define max_connection_rx_speed modem_peak_tx_rate_code
#define max_connection_tx_speed modem_peak_rx_rate_code
#define no_connection_yet modem_no_connection_yet
#define ptr_CMD_ALT modem_ptr_cmd_alt

/* the AT command interpreter. a command line in CMD_BUF starts AT, or is A/,
 * which runs the last line's commands again. a command reads its text at
 * ptr_CMD_ALT, and leaves at_com_result AT_CONTINUE for the next to run */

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

typedef char *va_list;
#define _VA_ALIGN 4U

#define _VA_PAST(p, size)                                                      \
    ((int)((p) + (size)) % _VA_ALIGN                                           \
         ? (p) + (size) + (_VA_ALIGN - ((size) % _VA_ALIGN))                   \
         : (p) + (size))

#define _VA_BEFORE(p, size)                                                    \
    ((int)((p) - (size)) % _VA_ALIGN                                           \
         ? (p) - (size) - (_VA_ALIGN - ((size) % _VA_ALIGN))                   \
         : (p) - (size))
#define va_start(ap, param)                                                    \
    ((void)((ap) = _VA_PAST((char *)&(param), sizeof(param))))
#define va_arg(ap, type)                                                       \
    (*((ap) = _VA_PAST(ap, sizeof(type)), (type *)_VA_BEFORE(ap, sizeof(type))))
#define va_end(ap)

#ifndef NULL
#define NULL ((void *)0)
#endif

int sprintf(char *s, const char *format, ...);

int vsprintf(char *s, const char *format, va_list arg);

typedef struct _iobuf {
    unsigned char *_bufptr;
    long _bufcnt;
    unsigned char *_bufbase;
    long _buflen;
    char _ioflag1;
} FILE;

#define _IOREAD 1
#define _IOWRITE 2
#define _IORW 4
#define _IOERR 64

enum { PRINT_TO_STREAM, PRINT_TO_STRING };

extern int _fmtout(int mode, int (*put)(int c, FILE *stream), void *destination,
            const char *format, va_list arguments);

enum {
    PRINT_STOP = 1,
    PRINT_LEFT = 2,
    PRINT_ALTERNATE = 4,
    PRINT_PLUS = 8,
    PRINT_SPACE = 16,
    PRINT_G = 32
};

struct format_parts {
    char flags;

    char fill;
    short unk_2;
    int width;
    int precision;
    int length;
    char *prefix_end;
    char *digits;
    char *suffix;
    int prefix_zeros;
    int digit_zeros;
    int suffix_zeros;
    int padding;
};

void _xtostr(va_list *arguments, char *text, int conversion,
             struct format_parts *parts);

#ifndef SIZE_T_DEFINED
#define SIZE_T_DEFINED
typedef unsigned long size_t;
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

void *memcpy(void *s1, const void *s2, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);
void *memset(void *s, int c, size_t n);
char *strcpy(char *s1, const char *s2);
char *strncpy(char *s1, const char *s2, size_t n);
int strncmp(const char *s1, const char *s2, size_t n);
char *strcat(char *s1, const char *s2);
char *strncat(char *s1, const char *s2, size_t n);
char *strchr(const char *s, int c);
char *strpbrk(const char *string, const char *set);
size_t strlen(const char *s);
void *memmove(void *s1, const void *s2, size_t n);

int strcmp(const char *s1, const char *s2);

#define MODEM_S_REGISTERS 80
#define MODEM_COMMAND_LENGTH 128
#define MODEM_DIAL_LENGTH 70

struct at_interrogation {
    Uint8 reserved : 5;
    Uint8 phase : 3;
};

struct ties_command_limit {
    Uint8 allowed;
    Uint8 maximum;
};

extern Uint8 *ptr_CMD_ALT;

extern Uint8 Sregisters[MODEM_S_REGISTERS];
extern Uint32 at_command_timer, S18_timer;
extern Uint8 at_com_result, last_s_used;
extern Uint8 *ptr_num_buff;
extern Uint8 fixed_dte_speed, fixed_dte_format, line_length;
extern Uint8 CMD_BUF[MODEM_COMMAND_LENGTH + 1];
extern Uint16 CMD_B_PT;
extern Uint8 S3_THEN, S4_MASK, Z_COMMAND, SS22, SS41, s27_copy, s31_copy;

#define SS22_AUTO_PULSE 0x04
#define SS22_DETECT_RINGBACK 0x08
#define SS22_WAIT_DIALTONE 0x10
#define SS22_DETECT_BUSY 0x20
#define SS22_EXTENDED 0x40
extern struct at_interrogation interrogation;

extern Uint8 *ptr_dial_string, *ptr_logon_buff;
extern Uint8 log_buf[45], dial_buf[35];
extern Uint8 log_size, logon_to_use;
extern Uint32 logon_timer;
extern Uint8 logon_phase, logon_cmd, pause_started;

extern Uint8 test_phase, anl_phase, rdl_phase, end_test_phase;
extern Uint16 error_cnt;
extern Uint32 test_timer;

extern Uint8 line_monitor_phase, mon_ret_phase, ret_cntr, v32_v34_ret_cntr;
extern Uint8 fb_cntr, ffwd_on, ffwd_suspended, o1_cmd_retrain, remote_init_ret;
extern Uint8 present_rx_rate, wish_rx_rate, initial_rx_rate;
extern Uint32 present_modulation;
extern Uint32 line_monitor_timer, carrier_lost_timer, mse_pace_timer,
    mse_good_timer;
extern Uint32 v32_v34_fbw_timer, v32_v34_retw_timer;

extern Uint32 line_estab_timer, auto_fax_timer;
extern Uint32 timer_1300hz, timer_2100hz, timer_2225_2250hz, cng_timer;
extern Uint8 dp_max_rate;
extern Uint32 dp_mod_types;
extern Uint8 no_connection_yet, max_connection_tx_speed,
    max_connection_rx_speed;
extern Uint8 last_connection_tx_speed, last_connection_rx_speed;
extern Uint8 line_estab_phase, speed_of_dce;
extern Uint32 ct_timer;
extern Uint8 calling_tone_on, previous_filter_state, busy_cntr;
extern Uint32 busy_rb_timer, rts_to_cts_timer, dtr_timer, ring_timer,
    lease_line_timer;
extern Uint8 maintain_phase, ring_monitor_phase, v24_anl_previous,
    v24_rdl_previous;
extern Uint8 cts_is_low;
extern Uint32 OFF_HOOK_TIM, WAIT_TIM, ON_LI_TIM;
extern char carrier_off;
extern Uint32 IdTimer, CMD_ECHO_TIM, dcd_timer;

extern Uint8 speed_of_AT, format_of_AT, prsc_100;
extern Uint32 TIM_208US;
extern Uint8 timer_at_4k8;
extern Uint32 BL_clock_parse_tmr;
extern Uint8 ties_cmd_buff[41], ties_cmd_ptr, ties_phase, ties_s_reg,
    ties_upper_range;
extern const struct ties_command_limit *ties_cmd_tbl_ptr;

#define FORMAT_7_BITS 8
#define FORMAT_EVEN_PARITY 12
#define FORMAT_ODD_PARITY 13
#define FORMAT_8_BITS 16

#define FORMAT_MARK_PARITY 40

extern Uint32 dial_timer, dial_timer2, last_digit_timer;
extern Uint8 *dial_string_ptr;
extern Uint8 dial_phase, dial_exec_phase, lcs_previous_state;
extern Uint8 dial_buffer[MODEM_DIAL_LENGTH + 2];
extern Uint8 mute_is_on, NoSilenceFor210ms;
extern Uint32 dt_timer, wfdt_timer, dt_valid_tim;
extern Uint8 v25_bis_com_result, PwrUpWithSpeed;

#define SREG(number) (*(Uint8 *)(Sregisters + (number)))

#define S14_ECHO 0x02
#define S14_PULSE 0x20
#define S14_ORIGINATE 0x80

#define S14_QUIET 0x04
#define S14_VERBOSE 0x08
#define S14_QUIET_ANSWER 0x10

#define S21_D 0x18
#define S21_D1 0x08
#define S21_D2 0x10
#define S21_D3 0x18

#define S21_LONG_SPACE_DISCONNECT 0x80

#define S22_VOLUME 0x03
#define S22_SPEAKER 0x0c
#define S22_SPEAKER_UNTIL_CONNECTED 0x04
#define S22_SPEAKER_ALWAYS 0x08
#define S22_RESULTS 0x70
#define S22_FAST_PULSE 0x80

#define S23_RDL 0x01

#define S23_PARITY 0x30
#define S23_SPACE_PARITY 0x10
#define S23_ODD_PARITY 0x20
#define S23_MARK_PARITY 0x30

#define S23_GUARD 0xc0
#define S23_GUARD_FIRST 0x40
#define S23_GUARD_SECOND 0x80

#define S24_N2 0x08
#define S24_N1 0x10
#define S24_N (S24_N1 | S24_N2)
#define S24_W1 0x20
#define S24_W2 0x40
#define S24_W (S24_W1 | S24_W2)
#define S24_FIXED_DTE 0x80

#define S27_Q 0x03

#define S27_LEASED_LINE 0x04

#define S27_BELL 0x40

#define S31_EXTENDED 0x40

#define S39_FALL_FORWARD 0x01
#define S39_FALL_BACK 0x02

#define S39_SPEED 0x0c
#define S39_SPEED_115200 0x04
#define S39_SPEED_230400 0x08
#define S39_SPEED_460800 0x0c

#define S39_BREAK 0x30
#define S39_BREAK_EXPEDITED 0x10
#define S39_BREAK_DESTRUCTIVE 0x20
#define S39_TEST_INPUTS 0x40
#define S39_LINE_QUALITY 0x80

#define S45_LOCAL_REQUEST 1
#define S45_HUNG_UP 2
#define S45_INACTIVE 4

#define S52_AGGRESSIVITY_2 0x80

#define MS_MODULATIONS (SREG(61) << 8 | SREG(60))
#define MS_MIN_TX SREG(62)
#define MS_MAX_TX SREG(63)
#define MS_MIN_RX SREG(64)
#define MS_MAX_RX SREG(65)
#define S66_NO_AUTOMODE 0x80

enum at_result {
    AT_CONTINUE,
    AT_OK,
    AT_ERROR,
    AT_NO_CARRIER,
    AT_SILENT,
    AT_WAIT_LINE,
    AT_WAIT_COMMAND
};

char isphonedigit(Uint8 digit);

char copy_dial_string(Uint8 *destination, Uint8 *source);
/* the binary reads no argument */
void hangup_voice_call();
void atcomResetBlackList(void);
void advance_ptr_and_eliminate_space(void);

Uint8 read_number(void);

extern const Uint8 S_range_min[MODEM_S_REGISTERS];
extern const Uint8 S_range_max[MODEM_S_REGISTERS];
extern const Uint8 S_REG[MODEM_S_REGISTERS];

void send_configuration_to_dte(Uint8 saved);
void send_list_of_dial_string(Uint8 first, Uint8 last);
#define REPORT_LAST_COLUMN 74

void send_conf_to_dte(char *name, Uint8 value, Uint8 width);
void send_dc_cr_lf(void);

void at_commands(void);
void answer_modem_on_pstn(void);
void do_modem_dial_on_pstn(void);

Uint8 get_dial_string(Uint8 **source, Uint8 *buffer, char resume, Uint16 limit);
void H0_common_section(void);

void set_data_carrier_detect_option(Uint8 setting);
void set_data_terminal_option(Uint8 setting);
void set_data_set_ready_options(Uint8 setting);
void test_command(Uint8 test);
extern Uint8 second_dialing, use_keypad_ie, keypad_index, time_block_expired;
extern Uint32 IsdnRedialTimer;

#define AT_REPORT_B "B\0\0"
#define AT_REPORT_E "E\0\0"
#define AT_REPORT_L "L\0\0"
#define AT_REPORT_M "M\0\0"
#define AT_REPORT_N "N\0\0"
#define AT_REPORT_Q "Q\0\0"
#define AT_REPORT_V "V\0\0"
#define AT_REPORT_W "W\0\0"
#define AT_REPORT_X "X\0\0"
#define AT_REPORT_Y "Y\0\0"
#define AT_REPORT_AMPERSAND_B "&B\0"
#define AT_REPORT_AMPERSAND_C "&C\0"
#define AT_REPORT_AMPERSAND_D "&D\0"
#define AT_REPORT_AMPERSAND_E "&E\0"
#define AT_REPORT_AMPERSAND_G "&G\0"
#define AT_REPORT_AMPERSAND_I "&I\0"
#define AT_REPORT_AMPERSAND_J "&J\0"
#define AT_REPORT_AMPERSAND_K "&K\0"
#define AT_REPORT_AMPERSAND_L "&L\0"
#define AT_REPORT_AMPERSAND_N "&N\0"
#define AT_REPORT_AMPERSAND_O "&O\0"
#define AT_REPORT_AMPERSAND_P "&P\0"
#define AT_REPORT_AMPERSAND_Q "&Q\0"
#define AT_REPORT_AMPERSAND_R "&R\0"
#define AT_REPORT_AMPERSAND_S "&S\0"
#define AT_REPORT_AMPERSAND_U "&U\0"
#define AT_REPORT_AMPERSAND_X "&X\0"
#define AT_REPORT_AMPERSAND_Y "&Y\0"
#define AT_REPORT_PERCENT_C "%C\0"
#define AT_REPORT_PERCENT_D "%D\0"
#define AT_REPORT_BACKSLASH_A "\\A\0"
#define AT_REPORT_BACKSLASH_C "\\C\0"
#define AT_REPORT_BACKSLASH_F "\\F\0"
#define AT_REPORT_BACKSLASH_G "\\G\0"
#define AT_REPORT_BACKSLASH_J "\\J\0"
#define AT_REPORT_BACKSLASH_K "\\K\0"
#define AT_REPORT_BACKSLASH_N "\\N\0"
#define AT_REPORT_BACKSLASH_V "\\V\0"
#define AT_REPORT_AT_C "@C\0"
#define AT_PHONE_NUMBERS_HEADING "PHONE NUMBERS :"
#define AT_PHONE_NUMBER_PREFIX "&Z\0"
#define AT_OPEN_PAREN "(\0\0"
#define AT_COMMA ",\0\0"
#define AT_CLOSE_PAREN ")\0\0"
extern const char AT_BLACKLISTED_TEXT[], AT_IDENTIFICATION_A[], AT_IDENTIFICATION_B[], AT_IDENTIFICATION_R1[], AT_IDENTIFICATION_R3[], AT_PRODUCT_ID[], AT_RESULT_29[], AT_REVISION_TEXT[];

#define BL_ALLOWED 1
#define BL_DELAYED 2
#define BL_BARRED 3
void BL_Dial_Delay(void);
void BL_Reset(void);

Uint8 BL_Checking(Uint8 *number);

#define BL_EVENT_ABORTED 0x01
#define BL_EVENT_DTR_OFF 0x02
#define BL_EVENT_HANDSHAKE_TIMEOUT 0x04
#define BL_EVENT_BUSY 0x08
#define BL_EVENT_NO_ANSWER 0x10
#define BL_EVENT_ANSWER_TONE 0x40
#define BL_EVENT_CONNECTED 0x80
void BL_Condition(Uint8 event);

#define BL_SHOW_ENTRIES 0
#define BL_SHOW_TIME 1
#define BL_SHOW_CLEAR 'K'
void BL_show_struct(Uint8 which);

Uint16 BL_GetBlackListBuffer(Uint8 **buffer);

#define ECDC_RESPONSE_BAD_CHECKSUM 1
#define ECDC_RESPONSE_DIAG_OK 2
#define ECDC_RESPONSE_DIAG_ERROR 3
#define ECDC_RESPONSE_ID 4
#define ECDC_RESPONSE_CONNECTED 5
#define ECDC_RESPONSE_RESET 6

#define ECDC_RESPONSE_REMOTE_ERROR 7
#define ECDC_RESPONSE_LOCAL_ERROR 8
#define ECDC_RESPONSE_READY 9

#define ECDC_RESPONSE_TEST_PASSED 11
#define ECDC_RESPONSE_TEST_BAD 12
#define ECDC_RESPONSE_ESCAPE 16

#define ECDC_RESPONSE_DTE_BREAK 17
#define ECDC_RESPONSE_DCE_BREAK 18
#define ECDC_RESPONSE_BAD_CODEWORD 19

#define ECDC_RESPONSE_NONE 0xff

void cmd_resp_to_host(Uint8 response);
void cmd_CLEAR_STAT(void);
void cmd_DIAG(void);

#define HALT_AFTER_TERMINAL 0
#define HALT_AFTER_LINE 1
#define HALT_NOW 2
#define HALT_END_WAIT 3
void cmd_HALT(void);
void cmd_OIS(void);

struct EcdcStatistics;
struct EcdcStatus;

void cmd_ACC_LINK(void);
void cmd_GET_ID(void);
void cmd_GET_STAT(struct EcdcStatistics *statistics);
struct EcdcStatus *cmd_GET_STATUS(void);
void cmd_INIT_LINK(void);
void cmd_LOOP_TST(void);
void cmd_MAKE_LINK(void);
void cmd_NORM_LINK(void);
void cmd_RESEND(void);
void cmd_SND_BRK(void);
void cmd_START_DATA(void);
void cmd_STOP_DATA(void);
void cmd_STOP_LINK(void);
void do_strt_data(void);
void do_stop_data(void);

char get_OIS(void);

#define LINK_MODE 0x0f
void configure_ECDC(void);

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

extern struct country_st *cur_cnt;
extern struct Slimit *cur_slimits;

void country_InitCountry(Uint8 code);
char country_CheckCountry(Uint8 code);

void country_CheckSregLimits(Uint8 reg, Uint8 *value);

void country_CheckAllSregLimits(Uint8 *registers);

void country_CheckSregDefault(Uint8 reg, Uint8 *value);

void country_CheckAllSregDefaults(Uint8 *registers);

void country_InitDialtoneDetection(void);
void country_InitCallProgress(void);

char country_BusyTest(Uint8 tone, Uint32 length);
char country_RingbackTest(Uint8 tone, Uint32 length);
char country_CongestedTest(Uint8 tone, Uint32 length);
char country_UnobtainableTest(Uint8 tone, Uint32 length);
char country_DialtoneTest(Uint8 tone, Uint32 length);

Uint8 country_convert_pulse_format(Uint8 digit);

enum modem_test_phase {
    TEST_RESET,
    TEST_IDLE,
    TEST_REMOTE_REQUEST,
    TEST_ACTIVE,
    TEST_LOCAL_ANALOG,
    TEST_REMOTE_DIGITAL,
    TEST_REPORT
};

void data_test_manager(void);

void reset_test_vars(void);

void data_tst_error(void);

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

#define COM_BUFFER_SIZE 128

#define COM_BUFFERS 8
#define COM_PRIO_SIZE 16
#define COM_CMD_SIZE 16
#define COM_BREAKS 4

#define COM_CCHARS 3

#define CCHAR_END 0x80
#define CCHAR_REJECT 0x40

#define COM_STATUS_EMPTY 0x01
#define COM_STATUS_UNK_2 0x02
#define COM_STATUS_CCHAR 0x04

#define COM_MODE_HOLD_IN 0x01
#define COM_MODE_COMMAND 0x02
#define COM_MODE_HOLD_OUT 0x04
#define COM_MODE_INT_OFF 0x10

#define COM_MCR_DTR 0x01
#define COM_MCR_RTS 0x02
#define COM_MCR_IDLE 0x80

#define COM_LCR_WLS0 0x01
#define COM_LCR_WLS1 0x02
#define COM_LCR_PARITY 0x08
#define COM_LCR_EVEN 0x10
#define COM_LCR_STICK 0x20
#define COM_LCR_BREAK 0x40

#define COM_MSR_CTS 0x10
#define COM_MSR_DSR 0x20
#define COM_MSR_RI 0x40
#define COM_MSR_DCD 0x80

#define COM_EVENT_TX 0x0001
#define COM_EVENT_RX 0x0002
#define COM_EVENT_PRIO 0x0004
#define COM_EVENT_CMD_DONE 0x0008
#define COM_EVENT_MODE 0x0010
#define COM_EVENT_MSR 0x0020
#define COM_EVENT_MRBLR 0x0040
#define COM_EVENT_CCHAR 0x0080
#define COM_EVENT_BREAK 0x0100
#define COM_EVENT_RESTART 0x0200
#define COM_EVENT_TX_CLEAR 0x0400
#define COM_EVENT_SPEED 0x0800

#define COM_MD_RESET 0xff

#define COM_MD_RX 0x01
#define COM_MD_TX 0x02
#define COM_MD_CCHAR 0x08
#define COM_MD_PRIO_SENT 0x10
#define COM_MD_CMD 0x20
#define COM_MD_MCR 0x40
#define COM_MD_LCR 0x80

#define DTE_ASYNC_DATA 0

#define DTE_DIRECT_1 1
#define DTE_DIRECT_2 2
#define DTE_DIRECT_SYNC 3

#define DTE_UNK_4 4
#define DTE_UNK_5 5
#define DTE_ASYNC_CMD 6
#define DTE_HELD 7
#define DTE_UNK_10 10
#define DTE_RATE_CMD 11
#define DTE_REMOTE 13
#define DTE_NONE 0xfe

#define FLOW_XON_XOFF 2
#define FLOW_KEEP_XON_XOFF 4
#define FLOW_UNK_7 7

#define ESC_CHAR_MAX 127

#define SEVEN_BITS 0x7f

#define TX_EMPTY_TICKS 10

#define ESC_TEXT_MAX 40

#define S12_TICKS 2U

#define MESS_FULL_TRIES 1000

struct com_buffer {
    union {
        volatile Uint16 all;
        struct {
            volatile Uint16 : 15;
            volatile Uint16 empty : 1;
        } bit;
    } status;
    volatile Uint16 length;
    volatile Uint8 data[COM_BUFFER_SIZE];
    union {
        volatile Uint16 slot[COM_BREAKS];
        struct {
            volatile Uint16 first;
            volatile Uint16 second;
            volatile Uint16 third;
            volatile Uint16 fourth;
        } queue;
    } breaks;
};

struct com_memory {
    volatile Uint8 unk_0[60];
    volatile Uint16 mrblr;
    volatile Uint8 unk_3e;

    volatile Uint8 rx_index;
    volatile Uint8 tx_index;

    volatile Uint8 event_mask_lo;
    volatile Uint8 event_mask_hi;
    volatile Uint8 event_lo;
    volatile Uint8 event_hi;

    volatile Uint8 md_mask;
    volatile Uint8 md_ier;
    volatile Uint8 unk_47;
    volatile Uint8 unk_48;
    volatile Uint8 prio_char;

    union {
        volatile Uint8 byte[2 * COM_CCHARS];
        struct {
            volatile Uint8 stop_flags;
            volatile Uint8 stop_char;
            volatile Uint8 start_flags;
            volatile Uint8 start_char;
            volatile Uint8 escape_flags;
            volatile Uint8 escape_char;
        } entry;
    } cchar;

    volatile Uint8 prio_count;
    volatile Uint8 prio[COM_PRIO_SIZE];

    volatile Uint8 cmd_count;
    volatile Uint8 cmd[COM_CMD_SIZE];
    volatile Uint8 baud;
    volatile Uint8 lcr;
    volatile Uint8 mcr;
    volatile Uint8 msr;
    volatile Uint8 mode;
    struct com_buffer rx[COM_BUFFERS];
    struct com_buffer tx[COM_BUFFERS];

    volatile Uint8 speed;

    volatile Uint8 command_tx[COM_BUFFER_SIZE];
    volatile Uint8 command_rx[COM_BUFFER_SIZE];
};

extern struct com_memory Buffer_memory;

char vxd_dte_get_rx_data(Uint8 **data, Uint16 *length);

void vxd_dte_rx_data_done(void);

Uint16 vxd_dte_set_tx_data(Uint8 **data);

void vxd_dte_tx_data_done(Uint16 length);

void vxd_esc_seq_timr(void);

void vxd_dte_clr_rx_buff(void);

void vxd_dte_clr_tx_buff(void);

void vxd_dte_set_interface(Uint8 type, Uint8 speed, Uint8 format, Uint8 flow,
                           Uint8 esc, Uint8 guard_time, Uint8 xon, Uint8 xoff,
                           Uint8 rx_break_type);

void vxd_prog_esc_code(void);

void vxd_stop_esc_code(void);

void dte_simulate_rx_break(Uint16 length);

Uint8 dte_speed_restriction(Uint8 speed);

char vxd_dte_tx_brk(Uint16 length, Uint8 queued);

void vxd_send_next_dte_break(void);

void vxd_end_of_dte_brk_rx(Uint16 length);

char vxd_dte_tx_buff_empty(char wait);

char vxd_message_buff_empty(void);

char vxd_dte_tx_cmd_byte(Uint8 c);

char dte_get_anl(void);

char vxd_dte_get_dtr(void);

char dte_get_rdl(void);

void vxd_dte_set_cts(char on);
void vxd_dte_set_dcd(char on);
void vxd_dte_set_dsr(char on);
void vxd_dte_set_ri(char on);

void dte_set_tst(char on);

void GenerateIRQ(Uint16 event);

void vxd_dte_dce_rx_idle(void);

int vxd_dte_async_rx_direct_mode(Uint8 *data, Uint8 *control);

void vxd_dte_async_tx_direct_mode(Uint8 c);

void dteExecCallbackTx(void);
void dteExecCallbackRx(void);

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

#define LINK_END_SETUP_FAILED 1
#define LINK_END_NO_ANSWER 3
#define LINK_END_BAD_CODEWORD 5
#define LINK_END_DISCONNECT 6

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

extern Uint8 BMRregisters[33];

extern Uint8 OISregisters[29];

#define BMR(number) (*(volatile Uint8 *)(BMRregisters + (number)))
#define OIS(number) (*(Uint8 *)(OISregisters + (number)))

#define OIS0_N400 0xf0
#define OIS1_N401 0x30

#define OIS1_FALLBACK_SEND 0x40
#define OIS1_FALLBACK_TERMINATOR 0x80

#define OIS2_V42BIS 0x80

#define OIS3_DETECTION 0xf8
#define OIS3_LINE_IDLE 0x07

#define OIS7_ORIGINATE 0x80

#define OIS8_T401 0x3f
#define OIS8_FCS32 0x40
#define OIS8_SREJ 0x80

#define OIS9_WINDOW 0x1f
#define OIS9_ANSWER_DETECT 0x20
#define OIS9_SEND_ODP 0x40
#define OIS9_LOOPBACK 0x80

#define OIS10_FALLBACK_RAW 0x08

#define OIS11_P0 0x0c

#define OIS11_ENCRYPTION 0x10
#define OIS11_BREAK_LENGTH 0x20

#define OIS11_XON_XOFF 0x40
#define OIS11_KEEP_XON_XOFF 0x80

#define OIS19_DICTIONARY 0xc0

#define OIS25_FOLLOW_LINE 0x10

#define OIS25_LONG_SPACE_DISCONNECT 0x40

#define BMR2_DTR_DIAL 0x04

#define BMR2_HOOK_FLASHED 0x40

#define BMR3_TEST 0x08
#define BMR3_PATTERN 0x20
#define BMR3_LOCAL_ANALOG 0x40
#define BMR3_REMOTE_DIGITAL 0x80
#define BMR3_TESTS                                                             \
    (BMR3_TEST | BMR3_PATTERN | BMR3_LOCAL_ANALOG | BMR3_REMOTE_DIGITAL)

#define BMR4_Z_PROFILE 0x20

#define BMR6_DATA 0x02
#define BMR6_COMMAND 0x04
#define BMR6_ON_LINE 0x08

#define BMR6_RUNNING_COMMAND 0x40

#define BMR7_COMMAND_LINE 0x01

#define BMR7_HOST_BYTE 0x08

#define BMR7_DIALED 0x20

#define BMR7_LINK_LOST 0x80

#define BMR8_NO_CALLING_TONE 0x40

#define BMR9_OFF_HOOK 0x80

#define BMR10_ANSWERING 0x40

#define BMR10_DIRECT_MODE 0x10

#define BMR11_LEASED_LINE 0x10

#define BMR16_RESUME_LINE 0x01

#define BMR16_DTR_DROPPED 0x04
#define BMR16_DTR_ON 0x08

#define BMR18_PULSE 0x04

#define BMR20_LOGON 0x20

#define BMR23_LINK_ERROR 0x80

#define BMR27_LINK_DOWN 0x02

#define BMR27_TEST_REQUEST 0x04

#define BMR27_LINK_UP 0x10

#define BMR27_V42BIS 0x20
#define BMR27_LAPM 0x80

#define BMR28_HALT_AFTER_LINE 0x20

#define BMR28_RAW_SYNC 0x40
#define BMR28_RAW_ASYNC 0x80

#define BMR29_V42BIS 0x01

#define BMR29_ONE_WAY 0x02
#define BMR29_FROM_ORIGINATOR 0x04

#define BMR29_ESTABLISHING 0x10
#define BMR29_MNP 0x20

#define BMR29_DCE_HDLC 0x40
#define BMR29_COMPRESSION 0x80

#define BMR31_NO_ANSWER 0x01

#define BMR32_ANSWER 0x20

#define BMR14_ESC_FIRST 0x01
#define BMR14_ESC_SECOND 0x02
#define BMR14_ESC_COUNT (BMR14_ESC_FIRST | BMR14_ESC_SECOND)
#define BMR14_ESC_ON 0x20
#define BMR21_LEAD_GUARD 0x01
#define BMR21_TEXT_VALID 0x02
#define BMR21_GUARD 0x04
#define BMR21_ESC_THIRD 0x08
#define BMR21_TEXT 0x10
#define BMR21_ESCAPE                                                           \
    (BMR21_LEAD_GUARD | BMR21_TEXT_VALID | BMR21_GUARD | BMR21_ESC_THIRD |     \
     BMR21_TEXT)

#define BMR23_LINE_BREAK 0x01

#define BMR25_BREAK_PENDING 0x08

#define OIS1_BREAK_TYPE 0x06
#define OIS1_BREAK_IN_SEQUENCE 0x04

#define OIS1_BREAK_EXPEDITED 0x02

#define OIS1_SEND_BREAK 0x01

#define OIS1_KEEP_LENGTH 0x08

#define OIS_BREAK_LENGTH 24

#define BREAK_DEFAULT_TICKS 30

#define ESTABLISH_PHASE 2
#define DATA_PHASE 4
#define DRAIN_PHASE 6

#define RESET_PHASE 0

#define HALT_AFTER_LINE_PHASE 3
#define HALT_AFTER_TERMINAL_PHASE 5

#define IDLE_PHASE 1
#define RESET_DELAY_PHASE 7
#define HOMOLOGATION_PHASE 8

extern Uint8 scm_main_phase;
extern Uint16 REQ_LINK;

#define REQ_ALLOW_FALLBACK 0x01
#define REQ_ALTERNATE 0x02
#define REQ_LAPM 0x04
#define REQ_IGNORE_TIMEOUT 0x08
#define REQ_RAW 0x10
#define REQ_ORIGINATE 0x40
#define REQ_OFFER_LAPM 0x80

extern Uint8 STATUS_BITS;

#define STATUS_LINKING 0x01
#define STATUS_CONNECTED 0x02
#define STATUS_COMMAND_MODE 0x04

#define STATUS_INACTIVE 0x08

#define STATUS_LAPM_FAILED 0x10

#define STATUS_HANGUP 0x20

extern Uint32 TIM_10MS;

extern Uint16 DTE_INAC_TIM;
extern Uint16 DCE_INAC_TIM;
extern Uint8 fhud_failed;
extern Uint32 fhud_timer;

extern Uint32 data_pass_timer;
extern Uint8 prsc_1;
extern Uint8 Last_BMR27;
extern Uint8 Last_BMR29;
extern Uint8 cmd_parameter_buffer[30];
extern Uint8 cmd_response_buffer[8];
extern Uint8 last_response;
extern Uint8 ecdc_self_test;

extern Uint16 last_nb_out;
#define RATIO_INPUT 1024
extern Uint16 n_of_bytes_in;
extern Uint16 n_of_bytes_out;
extern struct EcdcStatistics StatisticInfo;
extern struct EcdcStatus StatusInfo;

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

#define EEPROM_PROFILES 4
#define EEPROM_DIAL_SLOTS 10

#define EEPROM_NUMBER_LENGTH 35

void eedrvTestEeprom(Uint8 *registers);

void eedrvInitEeprom(Uint8 *registers);

void eedrvClearEeprom(void);

void write_profile_to_eeprom(Uint8 profile, Uint8 *registers);
void read_profile_from_eeprom(Uint8 profile, Uint8 *registers);

void set_dumb_bit(void);
void eedrvSaveCountryCode(Uint8 country);

void eedrvSavePwrUpProfile(Uint8 profile);

void eedrvSaveEncryptKey(Uint8 *key, Uint8 length);

char store_dial_string(Uint8 slot, Uint8 **text, Uint8 mode);
char eedrvPrepareToStoreString(Uint8 slot, Uint8 **text, Uint8 mode);

char is_logon_code(Uint8 value);

char eedrvAppendDialString(Uint8 slot, Uint8 **destination, Uint16 capacity);

char read_dial_and_logon_strings(Uint8 slot, Uint8 **destination);

Uint16 GetLengthOfDialString(Uint8 slot);

void send_dial_logon_str_to_dte(Uint8 slot);

#define EE_SIGNATURE 0
#define EE_SIGNATURE_BYTES 4
#define EE_PROFILE_SELECTOR 4
#define EE_KEY_OFFSET 5
#define EE_KEY_BYTES 6
#define EE_COUNTRY 11
#define EE_DIRECTORY 12
#define EE_ENTRY_BYTES 2
#define EE_PROFILES 34
#define EE_PROFILE_SIZE 40
#define EE_NUMBERS 194
#define EE_NUMBERS_LIMIT 491
#define EE_REGISTER_END 255

#define EEPROM_SIZE 512

void eeprom_write_data(Uint8 data, Uint16 offset);

void eeprom_read_data(Uint16 offset, Uint16 count, Uint8 *buf);

Bool eeprom_save_complete(void);

#define ESTAB_BEGIN 0
#define ESTAB_ANSWER_DELAY 2
#define ESTAB_DIAL_DELAY 3
#define ESTAB_CALLING_TONE 4
#define ESTAB_HANDSHAKE 5
#define ESTAB_CARRIER 6
#define ESTAB_DATA_DELAY 7
#define ESTAB_CLEAR_DOWN 9
void line_estab(void);
void set_fax_is_on(void);
void select_dce_speed(char update);

Uint8 lestConvertDpRate(Uint8 rate);

Uint8 lestGetMinRate(void);
Uint8 lestGetMaxRate(void);
Uint8 lestGetMinRxRate(void);
Uint8 lestGetMaxRxRate(void);
Uint32 lestGetModulationMask(void);
void lestUpdateModRates(void);
void update_dce_speed(void);
void init_busy_ringback_detector(void);

#define PROGRESS_NONE 0
#define PROGRESS_RINGBACK 1
#define PROGRESS_BUSY 2
#define PROGRESS_CONGESTED 3
#define PROGRESS_UNOBTAINABLE 4
Uint8 detect_busy_ringback(void);
void init_answer_tone_detector(void);
char detect_answer_tone(void);
void prepare_link(void);

#define SNR_SAMPLES 16
extern Uint8 snr_window[SNR_SAMPLES];
extern Uint8 snr_win_pnt, last_win_was_HIGH;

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

void line_monitor(void);

void lnk_timeDisplayCompiledTime(void);
void DisplayTime(Uint8 *text);

void CompiledTime(Uint8 *destination);

enum maintain_state {
    MAINTAIN_IDLE = 0,
    MAINTAIN_DIAL = 1,
    MAINTAIN_ESTABLISH = 2,
    MAINTAIN_WAIT_CONNECT = 3,
    MAINTAIN_ONLINE = 4,
    MAINTAIN_DRAIN = 6,
    MAINTAIN_CLEAR_DOWN = 8
};

void maintain(Uint8 run);

void off_line_maintain(void);
void on_line_maintain(void);

char get_ring_state(void);

void ring_monitor(void);

void lease_line_monitor(void);

void dte_tests_monitor(void);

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

void dp_init_data_pump(Uint8 unused_1, Uint8 unused_2);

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

void dp_set_v8_ci(char ci);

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

void dp_set_sync_mode(Uint8 mode);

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

void scm_main(void);

void scm_main_init(void);

void scm_main_core(void);

char rx_dte_empty(void);
void scm_set_PTT_homologation_phase(void);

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

void TCI_timer(void);

char TIES_validation(Uint8 byte);

void TCI_got_format(Uint8 speed, Uint8 format);

void TCI_sw_reset(void);

void TCI_dte_rx_cmd_byte(Uint8 byte);

void restart_TIES(void);

char ties_analysis(Uint8 value);

char get_cmd_prefix(Uint8 value);

char get_cmd_argument(Uint8 value, Uint8 *number);
void TCI_tx_response(void);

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

#define LONG_SPACE_TICKS 400
#define RESET_WAIT_TICKS 100

extern const Uint8 S_range_min[MODEM_S_REGISTERS];
extern const Uint8 S_range_max[MODEM_S_REGISTERS];

extern const Uint8 S_REG[MODEM_S_REGISTERS];
/* the factory profiles of &F1 and &F2, which differ from S_REG only in S24,
 * S36 and S52 */
extern const Uint8 at_profile_1[MODEM_S_REGISTERS];
extern const Uint8 at_profile_2[MODEM_S_REGISTERS];
extern const Uint8 at_x_bits[8];
extern const Uint8 at_x_values[8];
extern const Uint8 at_n_values[4];
extern const Uint8 at_c_values[4];
extern const Uint8 at_k_values[4];
extern const Uint8 at_link_values[16];
extern const Uint8 at_e_values[8];

#define REGISTER_LIST_END 255
extern const Uint8 at_saved_registers[24];
extern const Uint8 at_active_registers[20];
extern const Uint8 at_port_rates[11];
extern const Uint8 other_registers[30];

void at_command_answer(void);
void at_command_dial(void);
void at_command_hang_up(void);
void at_register_command(Uint8 reg);
void at_reset_profile(Uint8 profile);
void report_line(Uint8 mode);
Uint8 at_hex_digit(Uint8 digit);
/* the image's at_assignment_label starts on an 8-byte boundary: this unit's data starts on one, and the label
 * falls 0xb0 bytes into it, so it needs no alignment pragma here */
static const char at_assignment_label[4];
void at_backslash_command(void);
void at_tilde_command(void);
void at_dollar_command(void);
void at_star_command(void);
void at_paren_command(void);
void at_country_command(void);
void at_hash_command(void);
void at_v25_command(void);
void at_bang_command(void);
void at_skip_separators(void);
char at_line_available(void);
void at_prepare_command(void);
void at_finish_command();
char at_dial_restricted(Uint8 *number);
void command_off_hook(void);
void at_save_profile(Uint8 profile);
void at_percent_command(void);
void country_parameter(void);
void command_next(void);
void command_test_only(void);
void command_basic(void);
Uint8 dial_slot(Uint8 **cursor);
void echo_number(Uint8 *number);
void hang_up(void);
void off_hook(void);
void identify_modem(Uint8 page);
void speaker_level(Uint8 level);
void speaker_mode(Uint8 setting);
void speaker_update(Uint8 mode);
void return_online(Uint8 retrain);
void resume_data(Uint8 retrain);
void update_phone_jack(void);
void ampersand_command(void);
void load_factory_profile(Uint8 profile);
void sync_mode(Uint8 mode);
void start_test(Uint8 test);

/* last_number holds the number dialed last, which ATDL dials again */
struct at_dial_history {
    Uint8 reserved_before_number[70];
    Uint8 last_number[MODEM_DIAL_LENGTH + 1];
    Uint8 reserved_after_number[63];
};

extern Uint8 second_dialing;
extern Uint8 use_keypad_ie;
extern Uint8 keypad_index;
extern Uint8 time_block_expired;
extern Uint32 IsdnRedialTimer;
extern struct at_dial_history at_dial_history;
/* the profile ATZ loads once the terminal's transmit buffer empties, or
 * RESET_WAIT_TICKS pass. hang_up_inserted marks the H that ATZ on line puts
 * before its Z */
extern Uint8 at_pending_profile;
extern Uint8 hang_up_inserted;
extern Uint8 reserved_tail[6];

#define REPORT_OPTION(name, value) send_conf_to_dte((name), (value), 1)

void modem_at_commands(void)
{
    modem_at_prepare_command();
    while (at_com_result == AT_CONTINUE) {
        modem_at_command_next();
    }
    modem_at_finish_command(0);
}

void modem_at_command_next(void)
{
    Uint8 *command;
    at_skip_separators();
    command = ptr_CMD_ALT;
    if (*command == S3_THEN) {
        at_com_result = AT_OK;
        return;
    }
    if (BMR(3) & BMR3_PATTERN) {
        modem_at_command_test_only();
    } else {
        switch (*command) {
        case '=':
        case '?': {
            Uint8 reg = last_s_used;
            modem_at_register_command(reg);
            break;
        }
        case '!':
            at_bang_command();
            break;
        case '&':
            modem_at_ampersand_command();
            break;
        case '%':
            at_percent_command();
            break;
        case '*':
            at_star_command();
            break;
        case '\\':
            at_backslash_command();
            break;
        case ')':
            at_paren_command();
            break;
        case '@':
            at_country_command();
            break;
        case '~':
            at_tilde_command();
            break;
        case '#':
            at_hash_command();
            break;
        case '+':
            at_v25_command();
            break;
        case '$':
            at_dollar_command();
            break;
        default:
            modem_at_command_basic();
            break;
        }
    }
}

void modem_at_command_test_only(void)
{
    if (*ptr_CMD_ALT == '&') {
        advance_ptr_and_eliminate_space();
        if (*ptr_CMD_ALT == 'T') {
            advance_ptr_and_eliminate_space();
            if (*ptr_CMD_ALT < '0' || *ptr_CMD_ALT > '9' ||
                *ptr_CMD_ALT == '0') {
                if (*ptr_CMD_ALT == '0') {
                    ptr_CMD_ALT++;
                }
                modem_at_test_command(0);
                return;
            }
        }
    }
    at_com_result = AT_ERROR;
}

void modem_at_command_basic(void)
{
    Uint8 command = *ptr_CMD_ALT;
    Uint8 value;
    advance_ptr_and_eliminate_space();
    if (command != 'D') {
        value = read_number();
    }
    switch (command) {
    case 'A':
        modem_at_command_answer();
        break;
    case 'C':
        if (value != 1) {
            at_com_result = AT_ERROR;
        }
        break;
    case 'D':
        modem_at_command_dial();
        break;
    case 'E':
        if (value > 1) {
            at_com_result = AT_ERROR;
        } else if (value == 0) {
            SREG(14) &= ~S14_ECHO;
        } else {
            SREG(14) |= S14_ECHO;
        }
        break;
    case 'F':
        if (value != 1) {
            at_com_result = AT_ERROR;
        }
        break;
    case 'G':
    case 'H':
        if (cur_cnt->options & OFF_HOOK_IS_H9) {
            if (value != 0 && value != 9) {
                at_com_result = AT_ERROR;
                break;
            }
            if (value == 9) {
                value = 1;
            }
        }
        if (value == 1) {
            modem_at_command_off_hook();
        } else if (value == 0) {
            modem_at_command_hang_up();
        } else {
            at_com_result = AT_ERROR;
        }
        break;
    case 'I':
        modem_at_identify_modem(value);
        break;
    case 'L':
        modem_at_speaker_level(value);
        break;
    case 'M':
        modem_at_speaker_mode(value);
        break;
    case 'N':
        switch (value) {
        case 0:
            SREG(24) &= ~S24_N;
            break;
        case 1:
            SREG(24) &= ~S24_N;
            SREG(24) |= S24_N1;
            break;
        case 2:
            SREG(24) &= ~S24_N;
            SREG(24) |= S24_N2;
            break;
        case 3:
            SREG(24) |= S24_N;
            break;
        default:
            at_com_result = AT_ERROR;
            break;
        }
        break;
    case 'O':
        if (value > 1) {
            at_com_result = AT_ERROR;
        } else {
            modem_at_return_online(value);
        }
        break;
    case 'P':
        SREG(14) |= S14_PULSE;
        break;
    case 'S':
        modem_at_register_command(value);
        break;
    case 'T':
        SREG(14) &= ~S14_PULSE;
        break;
    case 'V':
        if (value == 0) {
            SREG(14) &= ~S14_VERBOSE;
        } else if (value == 1) {
            SREG(14) |= S14_VERBOSE;
        } else {
            at_com_result = AT_ERROR;
        }
        break;
    case 'W':
        if (value == 3) {


            int bits = value << 5;
            Uint8 *reg = &SREG(24);
            *reg = (*reg & ~S24_W) | bits;
        } else {
            at_com_result = AT_ERROR;
        }
        break;
    case 'X':
        if (value < 7) {
            SREG(22) = modem_at_x_bits[value] | (SREG(22) & ~S22_RESULTS);
            modem_update_config_flags();
        } else {
            at_com_result = AT_ERROR;
        }
        return;
    case 'Z':
        modem_at_reset_profile(value);
        break;
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_command_answer(void)
{
    SREG(1) = 0;
    modem_answer_on_pstn();
}

void modem_answer_on_pstn(void)
{
    if (modem_get_ring_state()) {
        at_com_result = AT_WAIT_COMMAND;
        return;
    }
    if (!modem_timer_expired(modem_off_hook_timer)) {
        BMR(11) |= 2;
        at_com_result = AT_WAIT_COMMAND;
        return;
    }
    BMR(5) &= 0xfd;
    BMR(5) &= 0xfe;
    if ((cur_cnt->options & CHECK_LINE_IN_USE) && !at_line_available()) {
        return;
    }
    if (BMR(6) & BMR6_ON_LINE) {
        at_com_result = AT_ERROR;
        return;
    }
    modem_init_on_line();
    SREG(14) &= ~S14_ORIGINATE;
    modem_reported_tx_rate_code = TCI_SPEED_14400;
    modem_maintain_phase = MAINTAIN_ESTABLISH;
    at_com_result = AT_WAIT_LINE;
}

void modem_at_command_dial(void)
{
    if (!modem_timer_expired(modem_off_hook_timer) || SREG(1)) {
        BMR(11) |= 2;
        at_com_result = AT_WAIT_COMMAND;
        return;
    }
    modem_dial_on_pstn();
}

void modem_dial_on_pstn(void)
{
    Uint8 resume = BMR(5) & 8;
    Uint8 result = 1;
    BMR(5) &= 0xf7;
    BMR(5) &= 0xfe;
    BMR(13) &= 0xbf;
    if (!(BMR(6) & BMR6_ON_LINE)) {
        if (cur_cnt->options & CHECK_LINE_IN_USE) {
            if (!at_line_available()) {
                return;
            }
        }
        if (!(SREG(27) & S27_Q) || !(SREG(27) & 2)) {
            if (BMR(16) & 0x80) {
                BMR(16) &= 0x7f;
                BMR(16) |= 2;
            }
            if (*ptr_CMD_ALT == 'L') {


                Uint8 *volatile digit;
                modem_at_echo_number(modem_at_dial_history.last_number);
                copy_dial_string(modem_dial_buffer, modem_at_dial_history.last_number);
                digit = modem_at_dial_history.last_number;
                do {
                    if (*digit == ';') {
                        result = 2;
                    } else if (*digit != S3_THEN) {
                        continue;
                    }
                    break;
                } while (*digit++);
            } else if (!(BMR(1) & 1)) {
                result = modem_at_get_dial_string(&ptr_CMD_ALT, modem_dial_buffer, resume,
                                         MODEM_DIAL_LENGTH);
                if (!result) {
                    at_com_result = AT_ERROR;
                    return;
                }
                if (BMR(8) & 0x80) {
                    modem_at_echo_number(modem_dial_buffer);
                    BMR(8) &= 0x7f;
                }
            }
        } else if (BMR(2) & BMR2_DTR_DIAL) {
            BMR(2) &= ~BMR2_DTR_DIAL;
            result = modem_at_get_dial_string(&ptr_CMD_ALT, modem_dial_buffer, resume,
                                     MODEM_DIAL_LENGTH);
            if (!result) {
                at_com_result = AT_ERROR;
                return;
            }
        } else {
            at_com_result = AT_OK;
            return;
        }
        copy_dial_string(modem_at_dial_history.last_number, modem_dial_buffer);
        if (modem_at_dial_restricted(modem_dial_buffer) == 1) {
            at_com_result = AT_SILENT;
        } else {
            SREG(14) |= S14_ORIGINATE;
            modem_reported_tx_rate_code = TCI_SPEED_14400;
            modem_dial_string_ptr = modem_dial_buffer;


            if (S3_THEN == modem_dial_buffer[0]) {
                BMR(16) |= 2;
            }
            modem_maintain_phase = MAINTAIN_DIAL;
            BMR(30) |= 4;
            if (result == 2) {
                at_com_result = AT_WAIT_COMMAND;
            } else {
                at_com_result = AT_WAIT_LINE;
            }
        }
    } else {
        at_com_result = AT_ERROR;
    }
}

unsigned char modem_at_get_dial_string(unsigned char **source, unsigned char *buffer, char resume, unsigned short limit)
{
    Uint8 *cursor = *source;
    Uint8 *out = buffer;
#ifdef NONMATCHING


    Uint16 length = 0;
    Uint16 stored_length;
#else
    Uint8 length = 0;
#endif
    Uint8 slot;
    int remaining;
    BMR(8) &= 0x7f;
    if (resume) {
        if ((SREG(27) & S27_Q) == 2) {
            BMR(13) |= 0x40;
#ifdef NONMATCHING



            if (modem_flash_dial_string_length(0) != 0 &&
                !eedrvAppendDialString(0, &out, limit)) {
                return 0;
            }
#else
            modem_flash_read_dial_and_logon(0, &out);
#endif
            BMR(8) &= 0x7f;
        }
        *out = S3_THEN;
        return 1;
    }
    do {

        if (0) {
            if (S3_THEN && source) {
            }
        }
        remaining = limit;
        if (*cursor == 'S') {
            cursor++;
            if (S3_THEN != ' ') {
                while (*cursor == ' ') {
                    cursor++;
                }
            }
            if (*cursor == '=') {
                cursor++;
                if (S3_THEN != ' ') {
                    while (*cursor == ' ') {
                        cursor++;
                    }
                }
            }
            slot = modem_at_dial_slot(&cursor);
            if (slot >= EEPROM_DIAL_SLOTS) {
                *source = cursor;
                return 0;
            }
            BMR(13) |= 0x40;
#ifdef NONMATCHING



            stored_length = modem_flash_dial_string_length(slot);
            if (stored_length != 0 ||
                (cur_cnt->reset_flags & NO_STORED_LENGTH_CHECK)) {
                if (!eedrvAppendDialString(slot, &out,
                                           (Uint16)(limit - length))) {
                    return 0;
                }
            }
            length = (Uint16)(out - buffer);
#else
            if (cur_cnt->reset_flags & NO_STORED_LENGTH_CHECK) {
                if (!modem_flash_read_dial_and_logon(slot, &out)) {
                    return 0;
                }
            } else {
                if (modem_flash_dial_string_length(slot) <=
                    (remaining = remaining - length)) {
                    modem_flash_read_dial_and_logon(slot, &out);
                    length += modem_flash_dial_string_length(slot);
                } else {
                    return 0;
                }
            }
#endif
            BMR(8) |= 0x80;
        } else {
#ifdef NONMATCHING


            if (length == limit && *cursor != S3_THEN) {
                break;
            }
#endif
            *out++ = *cursor;
            if (*cursor == S3_THEN) {
                *out++ = 0;
                *source = cursor;
                return 1;
            } else {
                cursor++;
                length++;
                if (length >= remaining || cursor[-1] == ';') {
                    break;
                }
            }
        }
    } while (1);

    if (0) {
        if (source) {
        }
    }
    *out = S3_THEN;
    if (length >= remaining) {
        *source = cursor;
        return 3;
    } else {
        *source = cursor;
        return 2;
    }
}

unsigned char modem_at_dial_slot(unsigned char **cursor)
{
    Uint8 slot = 0;
    while (**cursor >= '0' && **cursor <= '9') {
#ifdef NONMATCHING



        if (slot < EEPROM_DIAL_SLOTS) {
            slot = (slot * 10) + **cursor - '0';
        }
#else




        slot = (slot * 10) + **cursor - '0';
#endif
        (*cursor)++;
        if (S3_THEN != ' ') {
            while (**cursor == ' ') {
                (*cursor)++;
            }
        }
    }
    return slot;
}

void modem_at_echo_number(unsigned char *number)
{
    Uint8 hidden;
    if (!(SREG(14) & S14_QUIET)) {
        hidden = 0;
        send_dc_cr_lf();
        while (*number != SREG(3) && *number != 0) {
            if (hidden == 1) {
                if (*number == ']') {
                    hidden = 0;
                }
            } else if (*number == '[') {
                hidden = 1;
            } else {
                message_byte_to_dte(*number);
            }
            number++;
        }
        send_dc_cr_lf();
    }
}

void modem_at_command_hang_up(void)
{
    modem_at_hang_up();
}

void modem_at_hang_up(void)
{
    if (BMR(6) & BMR6_ON_LINE) {
        if (!(modem_status_bits & STATUS_INACTIVE)) {
            SREG(45) = S45_HUNG_UP;
        }
        if (BMR(3) & BMR3_LOCAL_ANALOG) {
            modem_data_test_phase = TEST_REPORT;
            at_com_result = AT_WAIT_LINE;
            if (BMR(5) & 4) {
                BMR(5) &= 0xfb;
                BMR(5) &= 0xfe;
            }
        } else {
            if ((BMR(27) & BMR27_LAPM) || (BMR(29) & BMR29_MNP)) {
                modem_cmd_parameter_buffer[0] = HALT_AFTER_LINE;
                modem_cmd_response_buffer[0] = ECDC_RESPONSE_NONE;
                modem_cmd_halt();
                modem_maintain_phase = MAINTAIN_DRAIN;
            } else if (SREG(21) & S21_LONG_SPACE_DISCONNECT) {
                modem_dce_tx_break(LONG_SPACE_TICKS, 0);
                BMR(1) |= 0x40;
                modem_setup_timer(&modem_at_command_timer, LONG_SPACE_TICKS);
                at_com_result = AT_WAIT_COMMAND;
                return;
            } else {
                modem_dp_start_sending_clear_down();
                modem_maintain_phase = MAINTAIN_CLEAR_DOWN;
            }
            at_com_result = AT_WAIT_COMMAND;
        }
    } else {
        modem_release_active_link();
        if (BMR(5) & 4) {
            BMR(5) &= 0xfb;
            BMR(5) &= 0xfe;
            at_com_result = AT_OK;
        } else {
            at_com_result = AT_CONTINUE;
        }
    }
}

void modem_at_h0_common_section(void)
{
    BMR(16) &= 0x7f;
    BMR(11) &= ~BMR11_LEASED_LINE;
    modem_release_active_link();
    modem_cmd_parameter_buffer[0] = HALT_NOW;
    modem_cmd_halt();
    BMR(1) &= 0x7f;
    BMR(1) &= 0xbf;
    if (BMR(5) & 4) {
        BMR(5) &= 0xfb;
        BMR(5) &= 0xfe;
        at_com_result = AT_OK;
    } else {
        at_com_result = AT_CONTINUE;
    }
}

void modem_at_command_off_hook(void)
{
    modem_at_off_hook();
}

void modem_at_off_hook(void)
{
    if (!(BMR(6) & BMR6_ON_LINE)) {
        if (!(BMR(9) & BMR9_OFF_HOOK)) {
            modem_dp_init_data_pump(cur_cnt->pump_option_1, cur_cnt->pump_option_2);
        }
        if (SREG(22) & S22_SPEAKER) {
            modem_adj_spk_level();
        }
        BMR(9) |= BMR9_OFF_HOOK;
        modem_li_set_hook(0);
        modem_dp_off_hook();
        if (SREG(21) & 1) {
            modem_li_set_rj11(0);
        } else {
            modem_li_set_rj11(1);
        }
    }
}

void modem_at_identify_modem(unsigned char page)
{
    char number[11];
    char timestamp[32];
    Uint16 checksum;


    int i;
    switch (page) {
    case 0:
        send_dc_cr_lf();
        send_message(modem_at_product_id);
        send_dc_cr_lf();
        break;
    case 1:
        checksum = 0;
        modem_compiled_time((Uint8 *)timestamp);
        for (i = 0; (size_t)i < strlen(timestamp); i++) {
            checksum += (Uint8)timestamp[i];
        }
        send_dc_cr_lf();
        convert_value_to_ascii(checksum, 10, 3, number);
        send_message(number);
        send_dc_cr_lf();
        break;
    case 2:
        send_dc_cr_lf();
        send_coded_message(RESULT_OK, NULL);
        send_dc_cr_lf();
        break;
    case 3:
        send_dc_cr_lf();
        send_message(modem_at_revision_text);
        send_dc_cr_lf();
        break;
    case 4:
        send_dc_cr_lf();
        send_message(modem_at_identification_a);
        send_dc_cr_lf();
        send_dc_cr_lf();
        send_message(modem_at_identification_b);
        send_dc_cr_lf();
        send_dc_cr_lf();
        send_message(modem_at_identification_r1);
        send_dc_cr_lf();
        send_dc_cr_lf();
        send_message(modem_at_identification_r3);
        send_dc_cr_lf();
        send_dc_cr_lf();
        break;
    case 5:
        send_dc_cr_lf();
        send_message(modem_target_send_dp_version());
        convert_value_to_ascii(modem_dp_report_fw(), 16, 4, number);
        send_message(number);
        send_dc_cr_lf();
        break;
    case 6:
        break;
    case 7:
        send_cr_lf();
        send_message(modem_target_id());
        send_cr_lf();
        break;
    case 8:
        send_cr_lf();
        send_message((char *)cur_cnt->country_name);
        send_cr_lf();
        break;
    case 9:
        modem_lnk_time_display_compiled_time();
        break;
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_speaker_level(unsigned char level)
{
    if (level > 3) {
        at_com_result = AT_ERROR;
    } else {
        if (level == 0) {
            level++;
        }
        SREG(22) = (SREG(22) & ~S22_VOLUME) + level;
        modem_at_speaker_update(SREG(22) & S22_SPEAKER);
    }
}

void modem_at_speaker_mode(unsigned char setting)
{
    if (setting > 3) {
        at_com_result = AT_ERROR;
    } else {
        Uint8 mode = setting << 2;
        SREG(22) = (SREG(22) & ~S22_SPEAKER) + mode;
        modem_at_speaker_update(mode);
    }
}

void modem_at_speaker_update(unsigned char mode)
{
    if (BMR(9) & BMR9_OFF_HOOK) {
        if (((BMR(6) & BMR6_ON_LINE) && mode == S22_SPEAKER_ALWAYS) ||
            (!(BMR(6) & BMR6_ON_LINE) && mode != 0)) {

            if (0) {
            }
            modem_adj_spk_level();
            return;
        }

        if (0) {
        }
        modem_target_set_volume(0);
    }
}

void modem_at_return_online(unsigned char retrain)
{
    modem_at_resume_data(retrain);
}

void modem_at_resume_data(unsigned char retrain)
{
    if (BMR(12) & 1) {
        at_com_result = AT_ERROR;
    } else if (BMR(16) & 0x80) {
        modem_maintain_phase = MAINTAIN_ESTABLISH;
        at_com_result = AT_WAIT_LINE;
    } else if (!(BMR(6) & BMR6_ON_LINE)) {
        at_com_result = AT_NO_CARRIER;
    } else if (retrain != 0) {
        if (modem_reported_tx_rate_code >= TCI_SPEED_1200 && !(BMR(3) & BMR3_LOCAL_ANALOG)) {
            if (BMR(3) & BMR3_LOCAL_ANALOG) {
                at_com_result = AT_ERROR;
            }
            modem_transfer_mode = LINE_COMMAND_RETRAIN;
            at_com_result = AT_WAIT_LINE;
        } else {
            at_com_result = AT_ERROR;
        }
    } else {
        modem_v25ter_update_parameters();
        modem_update_ois();
        modem_cmd_load_ois();
        modem_carrier_detected();
        modem_connect_established();
        BMR(7) &= ~BMR7_COMMAND_LINE;
        S3_THEN = SREG(3);
        at_com_result = AT_WAIT_LINE;
    }
}

void modem_at_register_command(unsigned char reg)
{
    Uint8 value;
    char number[11];
    Uint8 speed;
#ifdef NONMATCHING

    Uint8 *setting;
#else
    Uint8 *setting = &SREG(reg);
#endif
    if (reg >= MODEM_S_REGISTERS) {
        at_com_result = AT_ERROR;
        return;
    }
#ifdef NONMATCHING

    setting = &SREG(reg);
#endif
    at_skip_separators();
    switch (*ptr_CMD_ALT) {
    case '?':
        send_cr_lf();
        convert_value_to_ascii(*setting, 10, 3, number);
        send_message(number);
        send_cr_lf();
        advance_ptr_and_eliminate_space();
        last_s_used = reg;
        break;
    case '!':
        send_cr_lf();
        convert_value_to_ascii(*setting, 16, 2, number);
        send_message(number);
        send_cr_lf();
        advance_ptr_and_eliminate_space();
        last_s_used = reg;
        break;
    case '=':
        advance_ptr_and_eliminate_space();
        value = read_number();
        if (value < modem_sreg_range_min[reg] || value > modem_sreg_range_max[reg]) {
            at_com_result = AT_ERROR;
            break;
        }
        if (reg == 27 && ((SREG(27) ^ value) & S27_Q)) {
            if (BMR(6) & BMR6_ON_LINE) {
                at_com_result = AT_ERROR;
                break;
            }
            BMR(16) &= ~BMR16_DTR_ON;
            BMR(16) &= ~BMR16_DTR_DROPPED;
            if (modem_dte_test_dtr_low()) {
                BMR(16) |= BMR16_DTR_ON;
            }
        } else if (reg == 21 && ((SREG(21) ^ value) & 1)) {
            if (BMR(6) & BMR6_ON_LINE) {
                modem_at_update_phone_jack();
            }
        } else if (reg == 20 && SREG(20) != value) {
            if (value == 48 || value == 49 || value == 50 || value == 55 ||
                value == 57 || value == 58) {
                at_com_result = AT_ERROR;
                break;
            }
            if (value != modem_dte_speed_restriction(value)) {
                at_com_result = AT_ERROR;
                return;
            }
            modem_at_speed = value;
            modem_configure_rate_and_format(modem_at_speed, modem_at_format);
        } else if ((reg == 23 && ((SREG(23) ^ value) & 0x0e)) ||
                   (reg == 39 && ((SREG(39) ^ value) & S39_SPEED))) {
            *setting = value;
            if ((SREG(39) & S39_SPEED) == S39_SPEED_460800) {
                speed = 10;
            } else if (SREG(39) & S39_SPEED_115200) {
                speed = 8;
            } else if (SREG(39) & S39_SPEED_230400) {
                speed = 9;
            } else {
                speed = (SREG(23) & 0x0e) >> 1;
            }
            modem_at_speed = modem_at_port_rates[speed];
            SREG(20) = modem_at_speed;
            modem_at_format = modem_s23_to_fmt[(SREG(23) & S23_PARITY) >> 4];
        } else {
            if (reg == 3 && (value == SREG(4) || value == SREG(5))) {
                at_com_result = AT_ERROR;
                break;
            } else if (reg == 4 && (value == SREG(3) || value == SREG(5))) {
                at_com_result = AT_ERROR;
                break;
            }
            if (reg == 5 && (value == SREG(3) || value == SREG(4))) {
                at_com_result = AT_ERROR;
                break;
            }
            if (reg == 0) {
                if (value == 1 && (cur_cnt->reset_flags & RAISE_S0_1)) {
                    value = 2;
                }
                if (value == 2 && (cur_cnt->reset_flags & RAISE_S0_2)) {
                    value = 3;
                }
            } else {
                if (reg == 35 && !(cur_cnt->options & ALLOW_S35)) {
                    at_com_result = AT_ERROR;
                    break;
                }
                if (reg == 56) {
                    if (country_CheckCountry(value)) {
                        eedrvSaveCountryCode(value);
                    } else {
                        at_com_result = AT_ERROR;
                    }
                    break;
                }
            }
        }
        modem_country_check_sreg_limits(reg, &value);
        *setting = value;
        last_s_used = reg;
        S4_MASK = SREG(4) & 0x7f;
        modem_update_config_flags();
        if (SREG(49) & 0x40) {
            SREG(14) |= S14_QUIET;
        }
        break;
    }
}

void modem_at_update_phone_jack(void)
{
    if (SREG(21) & 1) {
        modem_li_set_rj11(0);
    } else {
        modem_li_set_rj11(1);
    }
}

void modem_at_reset_profile(unsigned char profile)
{
    Uint8 *cursor;
    if ((BMR(6) & BMR6_ON_LINE) && !modem_at_hang_up_inserted) {
        if (modem_cmd_buf_pos != MODEM_COMMAND_LENGTH) {

            cursor = CMD_BUF + modem_cmd_buf_pos;
            do {
#ifdef NONMATCHING


                if (cursor == CMD_BUF) {
                    at_com_result = AT_ERROR;
                    return;
                }
#endif
                cursor--;
                cursor[1] = *cursor;
            } while (*cursor != 'Z' || cursor >= ptr_CMD_ALT);
            ptr_CMD_ALT = cursor;
            *ptr_CMD_ALT = 'H';
            modem_cmd_buf_pos++;
            modem_at_hang_up_inserted = 1;
            return;
        }
    }
    if (profile < EEPROM_PROFILES) {
        modem_setup_timer(&modem_at_command_timer, RESET_WAIT_TICKS);
        if (!modem_dte_test_tx_empty(0)) {
            modem_at_pending_profile = profile;
            BMR(5) |= 0x10;
            at_com_result = AT_WAIT_LINE;
        } else {
            BMR(5) &= 0xef;
            modem_at_hang_up_inserted = 0;
            modem_target_control(0);
            modem_reset(profile);
            modem_maintain(0);
            modem_session_reset();
            set_dte_for_message();
        }
    } else {
        at_com_result = AT_ERROR;
    }

    return;
}

void modem_at_ampersand_command(void)
{
    Uint8 command;
    Uint8 value;
    advance_ptr_and_eliminate_space();
    command = *ptr_CMD_ALT;
    advance_ptr_and_eliminate_space();
    value = read_number();
    switch (command) {
    case 'C':
        modem_at_set_dcd_option(value);
        break;
    case 'D':
        modem_at_set_dtr_option(value);
        break;
    case 'F':
        modem_at_load_factory_profile(value);
        break;
    case 'P':
        if (value == 0) {
            SREG(22) &= ~S22_FAST_PULSE;
        } else if (value == 1) {
            SREG(22) |= S22_FAST_PULSE;
        } else {
            at_com_result = AT_ERROR;
        }
        break;
    case 'Q':
        modem_at_sync_mode(value);
        break;
    case 'T':
        modem_at_test_command(value);
        break;
    case 'W':
        at_save_profile(value);
        break;
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_set_dcd_option(unsigned char setting)
{
    if (setting == 0) {
        SREG(31) &= 0xfb;
        SREG(21) &= 0xdf;
        if (!(SREG(21) & 2) || !(SREG(21) & S21_D)) {
            modem_dte_set_dcd(0);
        }
    } else if (setting == 1) {
        SREG(31) &= 0xfb;
        SREG(21) |= 0x20;
        if (!(BMR(6) & BMR6_ON_LINE)) {
            modem_dte_set_dcd(1);
        }
    } else {
        at_com_result = AT_ERROR;
    }
}

void modem_at_set_dtr_option(unsigned char setting)
{
    if (setting <= 3) {
        if (setting < 2 && (cur_cnt->reset_flags & FORCE_DTR_HANGUP)) {
            setting = 2;
        }
        BMR(16) &= ~BMR16_DTR_DROPPED;
        BMR(16) &= ~BMR16_DTR_ON;
        if (!modem_dte_test_dtr_low()) {
            BMR(16) |= BMR16_DTR_ON;
        }
        setting = setting << 3;
        SREG(21) = (SREG(21) & ~S21_D) + setting;
    } else {
        at_com_result = AT_ERROR;
    }
}

void modem_at_load_factory_profile(unsigned char profile)
{
    const Uint8 *defaults;
    Uint8 *settings;
    Uint8 old17;
    Uint8 old20;
    Uint8 old23;
    Uint8 old31;
    Uint8 old39;
    Uint8 i;
    if (BMR(6) & BMR6_ON_LINE) {
        at_com_result = AT_ERROR;
        return;
    }
    switch (profile) {
    case 0:
        defaults = modem_sreg_factory_defaults;
        break;
    case 1:
        defaults = modem_at_profile_1;
        break;
    case 2:
        defaults = modem_at_profile_2;
        break;
    default:
        at_com_result = AT_ERROR;
        return;
    }
    old17 = SREG(17) & 0xf0;
    old20 = SREG(20);
    old23 = SREG(23);
    old31 = SREG(31);
    old39 = SREG(39);
    settings = Sregisters;
    for (i = 0; i < MODEM_S_REGISTERS; i++) {
        *settings++ = *defaults++;
    }
    modem_update_config_flags();
    S4_MASK = SREG(4) & 0x7f;
    SREG(17) = old17;
    SREG(20) = old20;
    SREG(23) = (SREG(23) & 0xc1) | (old23 & 0x3e);
    SREG(31) = (SREG(31) & 0xef) | (old31 & 0x10);
    SREG(39) = (SREG(39) & ~S39_SPEED) | (old39 & S39_SPEED);
    country_CheckAllSregDefaults(Sregisters);
    eeprom_read_data(EE_COUNTRY, 1, &SREG(56));
    modem_dte_set_cts(0);
    if (SREG(21) & 0x40) {
        modem_dte_set_dsr(1);
    } else if (!(SREG(21) & 2) || !(SREG(21) & S21_D)) {
        modem_dte_set_dsr(0);
    }
    if (SREG(21) & 0x20) {
        modem_dte_set_dcd(1);
    } else if (!(SREG(21) & 2) || !(SREG(21) & S21_D)) {
        modem_dte_set_dcd(0);
    }
}

void modem_at_sync_mode(unsigned char mode)
{
    if (mode > 7 || (BMR(6) & BMR6_ON_LINE)) {
        at_com_result = AT_ERROR;
        return;
    }
    if (mode >= 1 && mode <= 3) {
        at_com_result = AT_ERROR;
        return;
    }

    if (mode >= 1 && mode <= 3) {
        Sregisters[27] = (Sregisters[27] & 0xf4) | (mode & 3);
    } else {
        Sregisters[27] &= ~S27_Q;
        switch (mode) {
        case 0:
            Sregisters[36] = 0x22;
            break;
        case 4:
            Sregisters[36] = 0x11;
            break;
        case 7:
            Sregisters[36] = 0xaa;
            break;
        default:
            at_com_result = AT_ERROR;
            break;
        }
    }
    BMR(16) &= ~BMR16_DTR_DROPPED;
    BMR(16) &= ~BMR16_DTR_ON;
    if (!modem_dte_test_dtr_low()) {
        BMR(16) |= BMR16_DTR_ON;
    }
}

void modem_at_set_dsr_option(unsigned char setting)
{
    if (setting == 1) {
        SREG(21) |= 0x40;
        if (!(BMR(6) & BMR6_ON_LINE)) {
            modem_dte_set_dsr(1);
        } else {
            modem_dte_set_dsr(0);
        }
    } else if (setting == 0) {
        SREG(21) &= 0xbf;
        if (!(SREG(21) & 2) || !(SREG(21) & S21_D)) {
            modem_dte_set_dsr(0);
        }
    } else {
        at_com_result = AT_ERROR;
    }
}

void modem_at_test_command(unsigned char test)
{
    modem_at_start_test(test);
}

void modem_at_start_test(unsigned char test)
{
    if (test == 10) {
        SREG(39) &= ~S39_TEST_INPUTS;
    } else if (test == 9) {
        SREG(39) |= S39_TEST_INPUTS;
    } else {

        int mode = test;
        if (SREG(16) && mode) {
            at_com_result = AT_ERROR;
            return;
        }
        switch (mode) {
        case 8:
            if (!(SREG(27) & S27_Q) && (SREG(36) & 0x0d)) {
                at_com_result = AT_ERROR;
                break;
            }

        case 1:
        case 2:
            if (BMR(6) & BMR6_ON_LINE) {
                at_com_result = AT_ERROR;
                break;
            }
            modem_dp_init_data_pump(cur_cnt->pump_option_1, cur_cnt->pump_option_2);
            modem_select_dce_speed(1);
            if (SREG(37) == 12) {
                at_com_result = AT_ERROR;
                break;
            }
            SREG(16) = (mode == 8) ? 0x40 : 1;
            modem_on_line_timer = modem_transfer_tick;
            modem_data_test_phase = TEST_LOCAL_ANALOG;
            at_com_result = AT_WAIT_LINE;
            break;
        case 6:
        case 7:
            if (!(BMR(6) & BMR6_ON_LINE) || modem_reported_tx_rate_code < TCI_SPEED_1200 ||
                modem_dp_get_tx_bit_rate() != modem_dp_get_rx_bit_rate()) {
                at_com_result = AT_ERROR;
                break;
            }
            SREG(16) = (mode == 6) ? 0x10 : 0x20;
            modem_data_test_phase = TEST_REMOTE_DIGITAL;
            at_com_result = AT_WAIT_LINE;
            break;
        case 5:
            SREG(23) &= ~S23_RDL;
            if (BMR(6) & BMR6_ON_LINE) {
                modem_dp_disable_rdl();
            }
            break;
        case 4:
            SREG(23) |= S23_RDL;
            if (BMR(6) & BMR6_ON_LINE) {
                modem_dp_enable_rdl();
            }
            break;
        case 3:
            if ((BMR(29) & BMR29_MNP) || (BMR(27) & BMR27_LAPM) ||
                !(BMR(6) & BMR6_ON_LINE)) {
                at_com_result = AT_ERROR;
                break;
            }
            SREG(16) = 4;
            modem_target_local_digital_loop(1);
            BMR(12) |= 1;
            BMR(3) |= BMR3_TEST;
            modem_dte_set_tst(0);
            modem_setup_timer(&modem_sreg_18_timer, (Uint32)(SREG(18) * TICKS_PER_SECOND));
            modem_data_test_phase = TEST_ACTIVE;
            at_com_result = AT_OK;
            break;
        case 0:
            if (BMR(3) & BMR3_TEST) {
                modem_data_test_phase = TEST_REPORT;
                at_com_result = AT_WAIT_LINE;
            }
            break;
        default:
            at_com_result = AT_ERROR;
            break;
        }
    }
}

#define REPORT_OPTION(name, value) send_conf_to_dte((name), (value), 1)

void modem_send_configuration_to_dte(unsigned char saved)
{
    char label[8];
    char number[4];
    Uint8 option;
    const Uint8 *registers;
    Uint8 width;
    char *digit;
    char *out;
    line_length = 0;
    REPORT_OPTION(AT_REPORT_B, (SREG(27) & S27_BELL) >> 6);
    REPORT_OPTION(AT_REPORT_E, (SREG(14) & S14_ECHO) >> 1);
    REPORT_OPTION(AT_REPORT_L, SREG(22) & S22_VOLUME);
    REPORT_OPTION(AT_REPORT_M, (SREG(22) & S22_SPEAKER) >> 2);
    REPORT_OPTION(AT_REPORT_N, at_n_values[(SREG(24) & S24_N) >> 3]);
    REPORT_OPTION(AT_REPORT_Q, ((SREG(14) & S14_QUIET_ANSWER) >> 3) +
                                   ((SREG(14) & S14_QUIET) >> 2));
    REPORT_OPTION(AT_REPORT_V, (SREG(14) & S14_VERBOSE) >> 3);
    REPORT_OPTION(AT_REPORT_W, (SREG(24) & S24_W) >> 5);
    REPORT_OPTION(AT_REPORT_X, at_x_values[(SREG(22) & S22_RESULTS) >> 4]);
    REPORT_OPTION(AT_REPORT_Y, (SREG(21) & S21_LONG_SPACE_DISCONNECT) >> 7);
    REPORT_OPTION(AT_REPORT_AMPERSAND_B, (SREG(24) & S24_FIXED_DTE) >> 7);
    REPORT_OPTION(AT_REPORT_AMPERSAND_C, (SREG(21) & 0x20) >> 5);
    REPORT_OPTION(AT_REPORT_AMPERSAND_D, (SREG(21) & S21_D) >> 3);
    REPORT_OPTION(AT_REPORT_AMPERSAND_E,
                  at_e_values[((SREG(39) & S39_LINE_QUALITY) >> 5) |
                              (SREG(39) & (S39_FALL_FORWARD | S39_FALL_BACK))]);
    REPORT_OPTION(AT_REPORT_AMPERSAND_G, (SREG(23) & S23_GUARD) >> 6);
    REPORT_OPTION(AT_REPORT_AMPERSAND_I, (SREG(39) & S39_BREAK) >> 4);
    REPORT_OPTION(AT_REPORT_AMPERSAND_J, SREG(21) & 1);
    REPORT_OPTION(AT_REPORT_AMPERSAND_K, SREG(49) & 0x1f);
    REPORT_OPTION(AT_REPORT_AMPERSAND_L, (SREG(27) & S27_LEASED_LINE) >> 2);
    REPORT_OPTION(AT_REPORT_AMPERSAND_N, SREG(24) & 1);
    REPORT_OPTION(AT_REPORT_AMPERSAND_O, (SREG(24) & 2) >> 1);
    REPORT_OPTION(AT_REPORT_AMPERSAND_P, (SREG(22) & S22_FAST_PULSE) >> 7);
    if ((SREG(27) & S27_Q) > 0) {
        REPORT_OPTION(AT_REPORT_AMPERSAND_Q, SREG(27) & S27_Q);
    } else if ((SREG(36) & 4) && (SREG(36) & 8)) {
        REPORT_OPTION(AT_REPORT_AMPERSAND_Q, 6);
    } else if (SREG(36) & 8) {
        REPORT_OPTION(AT_REPORT_AMPERSAND_Q, 7);
    } else if (SREG(36) & 4) {
        REPORT_OPTION(AT_REPORT_AMPERSAND_Q, 5);
    } else if (SREG(36) & 1) {
        REPORT_OPTION(AT_REPORT_AMPERSAND_Q, 4);
    } else {
        REPORT_OPTION(AT_REPORT_AMPERSAND_Q, 0);
    }
    REPORT_OPTION(AT_REPORT_AMPERSAND_R, (SREG(21) & 4) >> 2);
    REPORT_OPTION(AT_REPORT_AMPERSAND_S, (SREG(21) & 0x40) >> 6);
    REPORT_OPTION(AT_REPORT_AMPERSAND_U, (SREG(24) & 4) >> 2);
    REPORT_OPTION(AT_REPORT_AMPERSAND_X, (SREG(27) & 0x30) >> 4);
    if (saved) {
        eeprom_read_data(EE_PROFILE_SELECTOR, 1, &option);
        option &= 15;
        REPORT_OPTION(AT_REPORT_AMPERSAND_Y, option);
    }
    REPORT_OPTION(AT_REPORT_PERCENT_C, (SREG(24) & 4) >> 2);
    send_conf_to_dte(AT_REPORT_PERCENT_D, SREG(38), 3);
    REPORT_OPTION(AT_REPORT_BACKSLASH_A, SREG(28) & 3);
    REPORT_OPTION(AT_REPORT_BACKSLASH_C, at_c_values[SREG(24) & 3]);
    send_conf_to_dte(AT_REPORT_BACKSLASH_F, SREG(46), 3);
    REPORT_OPTION(AT_REPORT_BACKSLASH_G, (SREG(49) & 0x10) >> 4);
    if (SREG(24) & S24_FIXED_DTE) {
        REPORT_OPTION(AT_REPORT_BACKSLASH_J, 0);
    } else {
        REPORT_OPTION(AT_REPORT_BACKSLASH_J, 1);
    }
    REPORT_OPTION(AT_REPORT_BACKSLASH_K,
                  at_k_values[(SREG(39) & S39_BREAK) >> 4]);
    if ((SREG(27) & S27_Q) > 0) {
        REPORT_OPTION(AT_REPORT_BACKSLASH_N, 1);
    } else {
        REPORT_OPTION(AT_REPORT_BACKSLASH_N, at_link_values[SREG(36) & 15]);
    }
    if (!(SREG(24) & S24_W1) && (SREG(24) & S24_W2)) {
        REPORT_OPTION(AT_REPORT_BACKSLASH_V, 1);
    } else {
        REPORT_OPTION(AT_REPORT_BACKSLASH_V, 0);
    }
    if (saved) {
        send_conf_to_dte(AT_REPORT_AT_C, SREG(56), 3);
    }
    send_dc_cr_lf();
    line_length = 0;
    if (saved) {
        registers = at_saved_registers;
    } else {
        registers = at_active_registers;
    }
    while (*registers != REGISTER_LIST_END) {
        if (*registers >= 100) {
            width = 3;
        } else {
            width = 2;
        }
        convert_value_to_ascii(*registers, 10, width, number);
        out = label;
        digit = number;
        *out++ = 'S';
        while (width--) {
            *out++ = *digit++;
        }
        *out++ = '=';
        *out = 0;
        send_conf_to_dte(label, Sregisters[*registers++], 3);
    }
}

void modem_send_list_of_dial_string(unsigned char first, unsigned char last)
{
    Uint16 offset;
    Uint16 end;
    Uint8 byte;
    char number[2];
    Uint8 slot;
    send_dc_cr_lf();
    send_message(AT_PHONE_NUMBERS_HEADING);
    send_dc_cr_lf();
    for (slot = first; slot <= last; ++slot) {
        eeprom_read_data((slot * EE_ENTRY_BYTES) + EE_DIRECTORY, EE_ENTRY_BYTES,
                         (Uint8 *)&offset);
        eeprom_read_data(((slot + 1) * EE_ENTRY_BYTES) + EE_DIRECTORY,
                         EE_ENTRY_BYTES, (Uint8 *)&end);
        send_message(AT_PHONE_NUMBER_PREFIX);
        convert_value_to_ascii(slot, 10, 1, number);
        send_message(number);
        send_message(at_assignment_label);
        while (offset < end) {
            eeprom_read_data(offset++, 1, &byte);
            message_byte_to_dte(byte);
        }
        /* @hack redundant: the continue that ends the loop's body */
        continue; /* NOLINT(readability-redundant-control-flow) */
    }
}

void modem_send_conf_to_dte(char *name, unsigned char value, unsigned char width)
{
    char number[11];
    char *digit;
    if (line_length > REPORT_LAST_COLUMN) {
        line_length = 0;
        send_dc_cr_lf();
    }
    while (*name != 0) {
        message_byte_to_dte(*name++);
        line_length++;
    }
    convert_value_to_ascii(value, 10, width, number);
    digit = number;
    while (*digit != 0) {
        message_byte_to_dte(*digit++);
        line_length++;
    }
    if (line_length <= REPORT_LAST_COLUMN) {
        message_byte_to_dte(' ');
        line_length++;
    }
}

void modem_send_dc_cr_lf(void)
{
    message_byte_to_dte(S3_THEN);
    message_byte_to_dte(S4_MASK);
}

void modem_at_save_profile(unsigned char profile)
{
    if (profile < EEPROM_PROFILES) {
        write_profile_to_eeprom(profile, Sregisters);
    } else {
        at_com_result = AT_ERROR;
    }
}

void modem_at_percent_command(void)
{
    Uint8 suffix;
    Uint8 command;
    Uint8 value;
    advance_ptr_and_eliminate_space();
    command = ptr_CMD_ALT[0];
    suffix = ptr_CMD_ALT[1];
    advance_ptr_and_eliminate_space();
    value = read_number();
    switch (command) {
    case 'C':
        if (value > 1) {
            at_com_result = AT_ERROR;
        } else if (value == 0) {
            SREG(24) &= 0xfb;
        } else {
            SREG(24) |= 4;
            SREG(42) |= 0xc0;
        }
        break;
    case 'H':
        if (cur_cnt->reset_flags & REFUSE_PTT_TESTS) {
            at_com_result = AT_ERROR;
            return;
        }
        if (suffix == 'L') {
            country_parameter();
            return;
        }
        command_off_hook();
        if (value <= 15) {
            dp_set_dtmf(cur_cnt->tone_level, cur_cnt->tone_table);
            dp_transmit_PTT(value, (SREG(23) & S23_GUARD) >> 6,
                            cur_cnt->tone_level);
        } else {
            if (value >= 56) {
                scm_set_PTT_homologation_phase();
            }
            dp_transmit_PTT(value, (SREG(23) & S23_GUARD) >> 6, SREG(35));
        }
        break;
    case 'L':
        report_line(value);
        break;
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_country_parameter(void)
{
    char number[11];
    Uint8 index;
    Uint8 value;
    Uint8 *record;
    advance_ptr_and_eliminate_space();
    index = read_number();
    /* @bug memory: takes an index of the record's size, whose byte lies past
     * the country's record. the test at 0x0caed508 passes it, the ? below
     * reads that byte and the = writes it */
    if (index > sizeof(*cur_cnt)) {
        at_com_result = AT_ERROR;
        return;
    }
    record = (Uint8 *)cur_cnt;
    if (*ptr_CMD_ALT == '?') {
        advance_ptr_and_eliminate_space();
        convert_value_to_ascii(record[index], 16, 2, number);
        send_cr_lf();
        send_message(number);
        send_cr_lf();
    } else if (*ptr_CMD_ALT == '=') {
        advance_ptr_and_eliminate_space();
        value = 0;
        do {
            value <<= 4;
            value += at_hex_digit(*ptr_CMD_ALT);
            advance_ptr_and_eliminate_space();
        } while (*ptr_CMD_ALT != S3_THEN);
        record[index] = value;
    } else {
        at_com_result = AT_ERROR;
    }
}

static const char at_assignment_label[4] = "=";
static const char number_separator[4] = " ";
static const char modulation_label[20] = "Modulation type: ";
static const char bell_103[12] = "Bell 103";
static const char bell_1200[12] = "Bell 1200";
static const char v21_300[8] = "V21 300";
static const char v23_low_tx[16] = "V23 75TX/1200RX";
static const char v23_high_tx[16] = "V23 1200TX/75RX";
static const char v22_1200[12] = "V22 1200";
static const char v22_600[8] = "V22 600";
static const char v22bis_1200[12] = "V22bis 1200";
static const char v22bis_2400[12] = "V22bis 2400";
static const char v32_4800[12] = "V32 4800";
static const char v32_9600_coded[28] = "V32 9600 (treillis coded)";
static const char v32_9600_uncoded[20] = "V32 9600 (uncoded)";
static const char v32bis_4800[12] = "V32bis 4800";
static const char v32bis_7200[12] = "V32bis 7200";
static const char v32bis_9600[12] = "V32bis 9600";
static const char v32bis_12000[16] = "V32bis 12000";
static const char v32bis_14400[16] = "V32bis 14400";
static const char v32terbo_16800[16] = "V32terbo 16800";
static const char v32terbo_19200[16] = "V32terbo 19200";
static const char v34[8] = "V34 ";
static const char k56[8] = "K56 ";
static const char v90[8] = "V90 ";
static const char unknown_modulation[20] = "message not listed";
static const char rate_format[4] = "%d";
static const char receive_level[20] = "Receive level: -";
static const char receive_error[36] = "DSP`s Receive mean square error: 0x";
static const char round_trip[20] = "Round trip delay: ";
static const char milliseconds[4] = " ms";
static const char near_echo[20] = "Near echo level: -";
static const char dbm[8] = " dbm";
static const char far_echo[20] = "Far echo level: -";
static const char termination_reason[32] = "Termination reason.......... ";
static const char local_request[16] = "LOCAL REQUEST";
static const char link_disconnect[16] = "LINK DISCONNECT";
static const char last_tx[32] = "Last Tx data rate........... ";
static const char highest_tx[32] = "Highest Tx data rate........ ";
static const char last_rx[32] = "Last Rx data rate........... ";
static const char highest_rx[32] = "Highest Rx data rate........ ";
static const char error_protocol[32] = "Error correction protocol... ";
static const char lapm[8] = "LAPM";
static const char mnp[4] = "MNP";
static const char no_protocol[8] = "NONE";
static const char compression[32] = "Data compression............ ";
static const char v42bis_label[8] = "V42Bis";
static const char line_quality[32] = "Line quality................ ";

/* the prompts for a new key and for its retyping */
static const char enter_key_prompt[16] = "Enter new key :";
static const char verify_key_prompt[28] = "Retype for verification :";

void v25_result(Uint8 result);

/* %L's reports. REPORT_DIAGNOSTIC is the factory's, whose next letter picks
 * the pump's RAM or the console's memory */
enum line_report {
    REPORT_RECEIVE_LEVEL = 0,
    REPORT_SIGNAL = 1,
    REPORT_HISTORY = 2,
    REPORT_DIAGNOSTIC = 9
};

/* the factory's memory diagnostic, %L9Y. the hex digits after Y give an
 * address, less its low bit. =VALUE stores the 32-bit VALUE there. otherwise
 * the command writes the word there to the terminal, or as many words as
 * the two hex digits after a T give, eight to a line */
void modem_at_memory_diagnostic(void)
{
    /* @hack type: the address as a volatile union of a number and a
     * pointer, where a Uint32 cast at each use would do */
    volatile union {
        Uint32 value;
        Uint32 *pointer;
    } address;
    char number[11];
    Uint32 value;
    Uint8 count;
    Uint8 i;

    send_cr_lf();
    send_cr_lf();
    address.value = 0;
    count = 1;
    advance_ptr_and_eliminate_space();
    do {
        address.value <<= 4;
        address.value += at_hex_digit(*ptr_CMD_ALT);
        advance_ptr_and_eliminate_space();
    } while (*ptr_CMD_ALT != S3_THEN && *ptr_CMD_ALT != '=' &&
             *ptr_CMD_ALT != 'T');
    address.value &= ~1;
    if (*ptr_CMD_ALT != '=') {
        if (*ptr_CMD_ALT == 'T') {
            advance_ptr_and_eliminate_space();
            count = at_hex_digit(*ptr_CMD_ALT);
            advance_ptr_and_eliminate_space();
            if (*ptr_CMD_ALT != S3_THEN) {
                count <<= 4;
                count += at_hex_digit(*ptr_CMD_ALT);
                advance_ptr_and_eliminate_space();
            }
        }
        if (count == 255) {
            count--;
        }
        for (i = 1; i <= count; i++) {
            convert_value_to_ascii(*address.pointer, 16, 8, number);
            send_message(number_separator);
            send_message(number);
            address.pointer++;
            /* @hack redundant: the test of i against 0, where the loop
             * starts it at 1 */
            if (i > 0 && i % 8 == 0) {
                send_cr_lf();
            }
        }
    } else {
        value = 0;
        advance_ptr_and_eliminate_space();
        do {
            value <<= 4;
            value += at_hex_digit(*ptr_CMD_ALT);
            advance_ptr_and_eliminate_space();
        } while (*ptr_CMD_ALT != S3_THEN);
        *address.pointer = value;
    }
    send_cr_lf();
}

void modem_at_report_line(unsigned char mode)
{
    char number[11];
    char bit_rate[12];
    Uint8 tx_rate;
    Uint8 rx_rate;
    Uint32 modulation;
    Uint16 address;
    /* @hack type: show_rate, a flag, held in a char and compared with 1,
     * where a Uint8 tested as it is would do */
    char show_rate;
    if (mode == REPORT_DIAGNOSTIC) {
        if (*ptr_CMD_ALT == 'Y') {
            memory_diagnostic();
        } else if (*ptr_CMD_ALT == 'X') {
            send_cr_lf();
            advance_ptr_and_eliminate_space();
            address = at_hex_digit(*ptr_CMD_ALT) << 12;
            advance_ptr_and_eliminate_space();
            address += at_hex_digit(*ptr_CMD_ALT) << 8;
            advance_ptr_and_eliminate_space();
            address += at_hex_digit(*ptr_CMD_ALT) << 4;
            advance_ptr_and_eliminate_space();
            address += at_hex_digit(*ptr_CMD_ALT);
            advance_ptr_and_eliminate_space();
            convert_value_to_ascii(dp_read_ram_location(address), 16, 8,
                                   number);
            send_message(number);
        } else {
            at_com_result = AT_ERROR;
        }
    } else if ((BMR(6) & BMR6_ON_LINE) && mode == REPORT_RECEIVE_LEVEL) {
        send_cr_lf();
        convert_value_to_ascii(dp_read_rec_level(), 10, 3, number);
        send_message(number);
        send_cr_lf();
    } else if ((BMR(6) & BMR6_ON_LINE) && mode == REPORT_SIGNAL) {
        show_rate = 0;
        send_cr_lf();
        dp_get_modulation_type(&modulation, &tx_rate, &rx_rate);
        send_message(modulation_label);
        switch (modulation & ~MOD_TRELLIS) {
        case MOD_BELL:
            if (rx_rate == 2) {
                send_message(bell_103);
            } else {
                send_message(bell_1200);
            }
            break;
        case MOD_V21:
            send_message(v21_300);
            break;
        case MOD_V23:
            /* @bug logic: a call sending at 75 bps reports V23 1200TX/75RX.
             * the test at 0x0caed888 wants RATE_300, but V.23 sends at RATE_75
             * or RATE_1200 */
            if (tx_rate == RATE_300) {
                send_message(v23_low_tx);
            } else {
                send_message(v23_high_tx);
            }
            break;
        case MOD_V22:
            if (rx_rate == 4) {
                send_message(v22_1200);
            } else if (rx_rate == 3) {
                send_message(v22_600);
            }
            break;
        case MOD_V22BIS:
            if (rx_rate == 4) {
                send_message(v22bis_1200);
            } else {
                send_message(v22bis_2400);
            }
            break;
        case MOD_V32:
            if (rx_rate == 6) {
                send_message(v32_4800);
            } else if (rx_rate == 8 && (modulation & MOD_TRELLIS)) {
                send_message(v32_9600_coded);
            } else {
                send_message(v32_9600_uncoded);
            }
            break;
        case MOD_V32BIS:
            if (rx_rate == 6) {
                send_message(v32bis_4800);
            } else if (rx_rate == 7) {
                send_message(v32bis_7200);
            } else if (rx_rate == 8) {
                send_message(v32bis_9600);
            } else if (rx_rate == 11) {
                send_message(v32bis_12000);
            } else if (rx_rate == 12) {
                send_message(v32bis_14400);
            } else if (rx_rate == 13) {
                send_message(v32terbo_16800);
            } else if (rx_rate == 14) {
                send_message(v32terbo_19200);
            }
            break;
        case MOD_V34:
            send_message(v34);
            show_rate = 1;
            break;
        case MOD_K56:
            send_message(k56);
            show_rate = 1;
            break;
        case MOD_V90:
            send_message(v90);
            show_rate = 1;
            break;
        default:
            send_message(unknown_modulation);
            break;
        }
        if (show_rate == 1) {
            sprintf(bit_rate, rate_format,
                    (int)ConvertTCISpeedToBps(lestConvertDpRate(rx_rate)));
            send_message(bit_rate);
        }
        send_cr_lf();
        send_message(receive_level);
        convert_value_to_ascii(dp_read_rec_level(), 10, 3, number);
        send_message(number);
        send_cr_lf();
        if (modulation != MOD_V21 && modulation != MOD_V23 &&
            modulation != MOD_BELL) {
            /* @hack redundant: an empty block that never runs */
            if (0) {
            }
            send_message(receive_error);
            convert_value_to_ascii(dp_read_eqm(), 16, 4, number);
            send_message(number);
            send_cr_lf();
            if (modulation == MOD_V32 || modulation == MOD_V32BIS ||
                modulation == MOD_V34 || modulation == MOD_K56 ||
                modulation == MOD_V90) {
                send_message(round_trip);
                convert_value_to_ascii(dp_read_round_trip_delay(), 10, 4,
                                       number);
                send_message(number);
                send_message(milliseconds);
                send_cr_lf();
                send_message(near_echo);
                convert_value_to_ascii(dp_read_near_echo_level(), 10, 3,
                                       number);
                send_message(number);
                send_message(dbm);
                send_cr_lf();
                send_message(far_echo);
                convert_value_to_ascii(dp_read_far_echo_level(), 10, 3, number);
                send_message(number);
                send_message(dbm);
                send_cr_lf();
            }
        }
        send_cr_lf();
    } else if (mode == REPORT_HISTORY && !no_connection_yet) {
        send_cr_lf();
        send_message(termination_reason);
        if (SREG(45) == S45_LOCAL_REQUEST || (BMR(6) & BMR6_ON_LINE)) {
            send_message(local_request);
        } else {
            send_message(link_disconnect);
        }
        send_cr_lf();
        send_message(last_tx);
        send_bps_message(last_connection_tx_speed);
        send_cr_lf();
        send_message(highest_tx);
        send_bps_message(max_connection_tx_speed);
        send_cr_lf();
        send_message(last_rx);
        send_bps_message(last_connection_rx_speed);
        send_cr_lf();
        send_message(highest_rx);
        send_bps_message(max_connection_rx_speed);
        send_cr_lf();
        send_message(error_protocol);
        if (Last_BMR27 & BMR27_LAPM) {
            send_message(lapm);
        } else if (Last_BMR29 & BMR29_MNP) {
            send_message(mnp);
        } else {
            send_message(no_protocol);
        }
        send_cr_lf();
        send_message(compression);
        if (Last_BMR29 & BMR29_COMPRESSION) {
            send_message(v42bis_label);
        } else {
            send_message(no_protocol);
        }
        send_cr_lf();
        send_message(line_quality);
        convert_value_to_ascii(dp_read_eqm() >> 8, 10, 3, number);
        send_message(number);
        send_cr_lf();
    } else {
        at_com_result = AT_ERROR;
    }
}

void set_error_control(Uint8 mode);

unsigned char modem_at_hex_digit(unsigned char digit)
{
    if (digit >= '0' && digit <= '9') {
        digit -= '0';
    } else if (digit >= 'A' && digit <= 'F') {
        digit -= 'A' - 10;
    } else {
        at_com_result = AT_ERROR;
    }
    return digit;
}

void modem_at_backslash_command(void)
{
    Uint8 command;
    Uint8 value;
    advance_ptr_and_eliminate_space();
    command = *ptr_CMD_ALT;
    advance_ptr_and_eliminate_space();
    value = read_number();
    switch (command) {
    case 'N':
        if (!(BMR(6) & BMR6_ON_LINE)) {
            set_error_control(value);
        } else {
            at_com_result = AT_ERROR;
        }
        break;
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_set_error_control(unsigned char mode)
{
    SREG(27) &= ~S27_Q;
    if (mode >= 8) {
        at_com_result = AT_ERROR;
    } else if (mode == 0) {
        SREG(36) = 0x22;
    } else if (mode == 1) {
        SREG(36) = 0x11;
    } else if (mode == 2 || mode == 3) {
        at_com_result = AT_ERROR;
    } else {
        SREG(36) = (mode << 1) + (mode << 5);
    }
}

void modem_at_tilde_command(void)
{
    Uint8 command;
    advance_ptr_and_eliminate_space();
    command = *ptr_CMD_ALT;
    advance_ptr_and_eliminate_space();
    /* @hack redundant: the switch, whose one arm sets AT_ERROR */
    switch (command) {
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_dollar_command(void)
{
    Uint8 command;
    advance_ptr_and_eliminate_space();
    command = *ptr_CMD_ALT;
    advance_ptr_and_eliminate_space();
    if (command != 'K') {
        read_number();
    }
    /* @hack redundant: the switch, whose one arm sets AT_ERROR */
    switch (command) {
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

/* end a key's interrogation, with AT_OK where success is set and AT_ERROR
 * otherwise. the library exports the call, though no source makes it */
void modem_at_finish_key(char success)
{
    CMD_BUF[2] = S3_THEN;
    interrogation.phase = 0;
    if (success) {
        at_com_result = AT_OK;
    } else {
        at_com_result = AT_ERROR;
    }
}

void modem_at_star_command(void)
{
    Uint8 command;
    advance_ptr_and_eliminate_space();
    command = *ptr_CMD_ALT;
    advance_ptr_and_eliminate_space();
    if (command != 'D') {
        read_number();
    }
    /* @hack redundant: the switch, whose one arm sets AT_ERROR */
    switch (command) {
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_hangup_voice_call()
{
}

void modem_at_paren_command(void)
{
    Uint8 command;
    advance_ptr_and_eliminate_space();
    command = *ptr_CMD_ALT;
    advance_ptr_and_eliminate_space();
    read_number();
    /* @hack redundant: the switch, whose one arm sets AT_ERROR */
    switch (command) {
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_country_command(void)
{
    char number[11];
    Uint8 command;
    Uint8 selection;
    Uint16 country;
    char first;
    advance_ptr_and_eliminate_space();
    command = *ptr_CMD_ALT;
    advance_ptr_and_eliminate_space();
    selection = read_number();
    switch (command) {
    case 'C':
        if (*ptr_CMD_ALT == '?') {
            advance_ptr_and_eliminate_space();
            send_cr_lf();
            convert_value_to_ascii(SREG(56), 10, 1, number);
            send_message(number);
            send_cr_lf();
        } else if (*ptr_CMD_ALT == '=') {
            ptr_CMD_ALT++;
            if (*ptr_CMD_ALT == '?') {
                advance_ptr_and_eliminate_space();
                set_dte_for_message();
                send_cr_lf();
                send_message(AT_OPEN_PAREN);
                first = 1;
                for (country = 0; country < 255; country++) {
                    if (country_CheckCountry(country)) {
                        if (first) {
                            first = 0;
                        } else {
                            send_message(AT_COMMA);
                        }
                        convert_value_to_ascii(country, 10, 1, number);
                        send_message(number);
                    }
                }
                send_message(AT_CLOSE_PAREN);
                send_cr_lf();
            } else {
                at_com_result = AT_ERROR;
            }
        } else if (country_CheckCountry(selection)) {
            eedrvSaveCountryCode(selection);
            country_InitCountry(selection);
            country_CheckAllSregDefaults(Sregisters);
            SREG(56) = selection;
        } else {
            at_com_result = AT_ERROR;
        }
        break;
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

void modem_at_hash_command(void)
{
    ptr_CMD_ALT++;
    at_com_result = AT_ERROR;
}

void modem_at_v25_command(void)
{
    v25_result(v25terReadCommand(&ptr_CMD_ALT));
}

void modem_at_v25_result(unsigned char result)
{
    if (result == V25TER_SILENT && *ptr_CMD_ALT == S3_THEN) {
        at_com_result = AT_SILENT;
    } else if (result == V25TER_WAIT_LINE) {
        at_com_result = AT_WAIT_LINE;
    } else if (result == V25TER_ERROR) {
        at_com_result = AT_ERROR;
    } else if (result == V25TER_WAIT_COMMAND) {
        at_com_result = AT_WAIT_COMMAND;
    } else if (*ptr_CMD_ALT == ';') {
        ptr_CMD_ALT++;
    }
}

void modem_at_bang_command(void)
{
    Uint8 *next = ptr_CMD_ALT + 1;
    Uint8 command;
    if (S3_THEN != ' ') {
        while (*next == ' ') {
            next++;
        }
    }
    if (*next == S3_THEN) {
        at_register_command(last_s_used);
        return;
    }
    advance_ptr_and_eliminate_space();
    command = *ptr_CMD_ALT;
    advance_ptr_and_eliminate_space();
    read_number();
    /* @hack redundant: the switch, whose one arm sets AT_ERROR */
    switch (command) {
    case '+':
    default:
        at_com_result = AT_ERROR;
        break;
    }
}

unsigned char modem_at_read_number(void)
{
    Uint8 value = 0;
    while (*ptr_CMD_ALT >= '0' && *ptr_CMD_ALT <= '9') {
        value = (value * 10) + *ptr_CMD_ALT - '0';
        advance_ptr_and_eliminate_space();
    }
    return value;
}

void modem_at_skip_separators(void)
{
    while ((*ptr_CMD_ALT == ',' || *ptr_CMD_ALT <= ' ' || *ptr_CMD_ALT > '~') &&
           *ptr_CMD_ALT != S3_THEN) {
        ptr_CMD_ALT++;
    }
}

void modem_advance_ptr_and_eliminate_space(void)
{
    ptr_CMD_ALT++;
    if (S3_THEN != ' ') {
        while (*ptr_CMD_ALT == ' ') {
            ptr_CMD_ALT++;
        }
    }
}

char modem_dtmf_is_valid_digit(unsigned char digit)
{
    return (digit >= '0' && digit <= '9') || (digit >= 'A' && digit <= 'D') ||
           digit == '*' || digit == '#';
}

char modem_at_line_available(void)
{
    Uint8 *next = ptr_CMD_ALT;
    while (*next == ' ') {
        next++;
    }
    if (*next == SREG(3) && (cur_cnt->reset_flags & TAKE_OVER_LINE)) {
        if (!li_get_lcs()) {
            at_com_result = AT_ERROR;
            return 0;
        }
    } else if (!(BMR(9) & BMR9_OFF_HOOK) && li_get_lcs()) {
        send_coded_message(RESULT_CIRCUIT_BUSY, NULL);
        at_com_result = AT_SILENT;
        return 0;
    }
    return 1;
}

char modem_copy_dial_string(unsigned char *destination, unsigned char *source)
{
    Uint8 length = 0;
    while (*source != S3_THEN && *source != 0) {
        *destination++ = *source++;
        if (++length > MODEM_DIAL_LENGTH) {
            return 0;
        }
    }
    *destination = S3_THEN;
    return 1;
}

void modem_at_prepare_command(void)
{
    Uint8 command;
    at_com_result = AT_WAIT_COMMAND;
    if (BMR(1) & 0x40) {
        if (modem_timer_expired(modem_at_command_timer)) {
            modem_dp_start_sending_clear_down();
            modem_maintain_phase = MAINTAIN_CLEAR_DOWN;
        }
        return;
    }
    if (BMR(5) & 0x10) {
        if (modem_dte_test_tx_empty(0) || modem_timer_expired(modem_at_command_timer)) {
            modem_at_reset_profile(modem_at_pending_profile);
            at_com_result = AT_OK;
        }
        return;
    }
    if (!(BMR(7) & BMR7_COMMAND_LINE)) {
        return;
    }
    if (BMR(11) & 2) {
        if (((BMR(7) & BMR7_HOST_BYTE) && !(BMR(4) & 0x10) &&
             !(BMR(11) & BMR11_LEASED_LINE) &&
             ((SREG(14) & S14_ORIGINATE) || !(SREG(31) & 8))) ||
            !modem_target_get_td()) {
            BMR(11) &= 0xfd;
            BMR(5) &= 0xfe;
            at_com_result = AT_OK;
            return;
        } else if (!modem_timer_expired(modem_off_hook_timer) || SREG(1)) {
            return;
        }
        BMR(11) &= 0xfd;
        if (!(BMR(5) & 1)) {
            command = 0;
            while (command != 'A' && command != 'D') {
#ifdef NONMATCHING


                if (ptr_CMD_ALT == CMD_BUF) {
                    at_com_result = AT_ERROR;
                    return;
                }
#endif
                command = *--ptr_CMD_ALT;
            }
            at_com_result = AT_CONTINUE;
            return;
        }
    }
    if (BMR(5) & 1) {
        if (BMR(5) & 2) {
            if (modem_get_ring_state()) {
                return;
            }
            modem_at_command_answer();
        } else if (BMR(5) & 4) {
            modem_at_command_hang_up();
        } else if (BMR(5) & 8) {
            modem_at_command_dial();
        }
        return;
    }
    if (BMR(16) & BMR16_RESUME_LINE) {
        BMR(16) &= ~BMR16_RESUME_LINE;
        at_com_result = AT_CONTINUE;
        return;
    }
    if (modem_timer_expired(modem_cmd_echo_timer)) {
        if (modem_cmd_buf_pos > MODEM_COMMAND_LENGTH) {
            at_com_result = AT_ERROR;
            return;
        }
        ptr_CMD_ALT = CMD_BUF;
        BMR(7) &= ~BMR7_HOST_BYTE;
        if (ptr_CMD_ALT[1] != 'T' && ptr_CMD_ALT[1] != '/') {
            at_com_result = AT_SILENT;
            return;
        }

        ptr_CMD_ALT++;
        ptr_CMD_ALT++;
        at_com_result = AT_CONTINUE;
        set_dte_for_message();
    }
}

void modem_at_finish_command()
{
    switch (at_com_result) {
    case AT_OK:
        send_coded_message(RESULT_OK, NULL);
        break;
    case AT_ERROR:
        send_coded_message(RESULT_ERROR, NULL);
        modem_sreg_41 = 0;
        break;
    case AT_NO_CARRIER:
        send_coded_message(RESULT_NO_CARRIER, NULL);
        modem_sreg_41 = 0;
        break;
    }
    if (at_com_result != AT_WAIT_LINE && at_com_result != AT_WAIT_COMMAND) {
        BMR(6) &= ~BMR6_RUNNING_COMMAND;
        S3_THEN = SREG(3);
        modem_v25ter_update_parameters();
        modem_update_ois();
        modem_cmd_load_ois();
        modem_set_command_mode();
    }
    if (at_com_result != AT_WAIT_COMMAND) {
        if (SREG(27) != modem_sreg_27_copy || SREG(31) != modem_sreg_31_copy) {
            modem_sreg_27_copy = SREG(27);
            modem_sreg_31_copy = SREG(31);
            if (!(BMR(6) & BMR6_DATA) && at_com_result != AT_WAIT_LINE) {
                modem_set_command_mode();
            }
        }
        if (SREG(31) & 0x10) {
            modem_configure_rate_and_format(modem_fixed_dte_speed, modem_fixed_dte_format);
            if (!(BMR(6) & BMR6_DATA) && at_com_result != AT_WAIT_LINE) {
                modem_set_command_mode();
            }
        }
        modem_cmd_buf_pos = 0;
        BMR(7) &= ~BMR7_COMMAND_LINE;
        BMR(7) &= ~BMR7_HOST_BYTE;
    }
    at_com_result = AT_CONTINUE;
}

char modem_at_dial_restricted(unsigned char *number)
{
    Uint8 skip = 0;
    Uint8 restriction;
    if (*number >= 'I' && *number <= 'Z') {
        skip = 1;
    }
    restriction = modem_blacklist_check_number(number + skip);
    if (restriction == BL_BARRED || restriction == BL_DELAYED) {
        if (!(SREG(14) & S14_VERBOSE)) {
            send_message(modem_at_result_29);
            message_byte_to_dte(SREG(3));
        } else if (restriction == BL_DELAYED) {
            modem_blacklist_print_delay();
        } else {
            send_cr_lf();
            send_message(modem_at_blacklisted_text);
            send_cr_lf();
        }
        return 1;
    }
    return 0;
}

void modem_at_reset_black_list(void)
{
    modem_blacklist_handle_event(BL_EVENT_CONNECTED);
}
