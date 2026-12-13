/* @unit 0c2f2290-0c2f29c8 @fill 00 @shc 5.0r26 -extra=a=400 */
#ifndef SG_XPT_H
#define SG_XPT_H

#ifdef __LP64__

#else

#endif

#define FALSE (0)
#define TRUE (1)

#define NULL ((void *)0)

#endif

#ifndef MODEM_COUNTRY_H
#define MODEM_COUNTRY_H

#ifndef MODEM_COUNTRYDB_H
#define MODEM_COUNTRYDB_H

struct Slimit {
    unsigned char reg;
    unsigned char initial;
    unsigned char minimum;
    unsigned char maximum;
};
#define END_LIMITS 0xff

struct tone_interval {
    unsigned short maximum;
    unsigned short minimum;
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
    unsigned char country_name[32];
    unsigned short unk_20;
    unsigned char tone_level;
    unsigned char tone_table;
    unsigned char tone_on;
    unsigned char tone_off;
    unsigned short pulse_break;
    unsigned short fast_pulse_break;
    unsigned short pulse_pause;
    unsigned short fast_pulse_pause;
    unsigned char pulse_format;
    struct tone_cadence busy;
    struct tone_cadence ringback;
    struct tone_cadence unobtainable;
    struct tone_cadence congested;
    struct tone_cadence dialtone;
    unsigned long initial_dialtone;
    unsigned long subsequent_dialtone;
    unsigned char pump_option_1;
    unsigned char pump_option_2;
    unsigned char s35_default;
    unsigned short ring_off;
    unsigned short ring_on;
    unsigned short blacklist_options;
    unsigned short delay_after_failures;
    unsigned short delay_seconds;
    unsigned short bar_after_failures;
    unsigned short bar_after_minutes;
    unsigned short expire_after_minutes;
    unsigned short count_failure_events;
    unsigned short reserved_failure_events;
    unsigned short clear_number_events;
    unsigned short clear_all_events;
    unsigned short redial_delay;
    unsigned short answer_tone_time;
    unsigned short blind_dial_delay;
    unsigned short mute_delay;
    unsigned short unmute_delay;
    unsigned short hook_flash_time;
    unsigned short options;
    unsigned short reset_flags;
    unsigned short handshake_tones;
};

void CountryDbGetData(unsigned char code, unsigned char *database, struct country_st *country,
                      struct Slimit *limits);

unsigned char *getCountryCodeFromArrayAndConvert(struct country_st *country,
                                         unsigned char *source);
void copyUINT8(unsigned char *dest, unsigned char *source, unsigned long length);

void LeToBeCopyUINT16(unsigned char *dest, unsigned char *source);
void LeToBeCopyUINT32(unsigned char *dest, unsigned char *source);
#endif

extern struct country_st *cur_cnt;
extern struct Slimit *cur_slimits;

void modem_country_init_country(unsigned char code);
char modem_country_check_country(unsigned char code);

void country_CheckSregLimits(unsigned char reg, unsigned char *value);

void modem_country_check_all_sreg_limits(unsigned char *registers);

void country_CheckSregDefault(unsigned char reg, unsigned char *value);

void modem_country_check_all_sreg_defaults(unsigned char *registers);

void country_InitDialtoneDetection(void);
void country_InitCallProgress(void);

char country_BusyTest(unsigned char tone, unsigned long length);
char country_RingbackTest(unsigned char tone, unsigned long length);
char country_CongestedTest(unsigned char tone, unsigned long length);
char country_UnobtainableTest(unsigned char tone, unsigned long length);
char country_DialtoneTest(unsigned char tone, unsigned long length);

unsigned char country_convert_pulse_format(unsigned char digit);
#endif

#ifndef MODEM_ECDC_DEF_H
#define MODEM_ECDC_DEF_H

struct EcdcStatistics {
    unsigned long compression_ratio;
    unsigned short frames_sent;
    unsigned short frames_received;
    unsigned short frames_resent;
    unsigned short rejects_sent;
    unsigned short timeouts;
    unsigned short rejects_received;
    unsigned long link_end;
};

#define LINK_END_SETUP_FAILED 1
#define LINK_END_NO_ANSWER 3
#define LINK_END_BAD_CODEWORD 5
#define LINK_END_DISCONNECT 6

struct EcdcStatus {
    unsigned long error_corrected : 1;
    unsigned long crc32 : 1;
    unsigned long selective_reject : 1;
    unsigned long max_information_field : 1;
    unsigned long fixed_header : 1;
    unsigned long protocol : 3;
    unsigned long max_string_length : 7;
    unsigned long compress_tx : 1;
    unsigned long compress_rx : 1;
    unsigned long : 15;
    unsigned short frame_size;
    unsigned short dictionary_size;
    unsigned char receive_window;
    unsigned char transmit_window;
};

extern unsigned char modem_bmr_registers[33];

extern unsigned char OISregisters[29];

#define BMR(number) (*(volatile unsigned char *)(modem_bmr_registers + (number)))
#define OIS(number) (*(unsigned char *)(OISregisters + (number)))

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

extern unsigned char scm_main_phase;
extern unsigned short REQ_LINK;

#define REQ_ALLOW_FALLBACK 0x01
#define REQ_ALTERNATE 0x02
#define REQ_LAPM 0x04
#define REQ_IGNORE_TIMEOUT 0x08
#define REQ_RAW 0x10
#define REQ_ORIGINATE 0x40
#define REQ_OFFER_LAPM 0x80

extern unsigned char STATUS_BITS;

#define STATUS_LINKING 0x01
#define STATUS_CONNECTED 0x02
#define STATUS_COMMAND_MODE 0x04

#define STATUS_INACTIVE 0x08

#define STATUS_LAPM_FAILED 0x10

#define STATUS_HANGUP 0x20

extern unsigned long TIM_10MS;

extern unsigned short DTE_INAC_TIM;
extern unsigned short DCE_INAC_TIM;
extern unsigned char fhud_failed;
extern unsigned long fhud_timer;

extern unsigned long data_pass_timer;
extern unsigned char prsc_1;
extern unsigned char Last_BMR27;
extern unsigned char Last_BMR29;
extern unsigned char cmd_parameter_buffer[30];
extern unsigned char cmd_response_buffer[8];
extern unsigned char last_response;
extern unsigned char ecdc_self_test;

extern unsigned short last_nb_out;
#define RATIO_INPUT 1024
extern unsigned short n_of_bytes_in;
extern unsigned short n_of_bytes_out;
extern struct EcdcStatistics StatisticInfo;
extern struct EcdcStatus StatusInfo;
#endif

#ifndef MODEM_EE_DRVER_H
#define MODEM_EE_DRVER_H

#define EEPROM_PROFILES 4
#define EEPROM_DIAL_SLOTS 10

#define EEPROM_NUMBER_LENGTH 35

void modem_flash_test_eeprom(unsigned char *registers);

void modem_flash_init_eeprom(unsigned char *registers);

void eedrvClearEeprom(void);

void modem_flash_write_profile(unsigned char profile, unsigned char *registers);
void modem_flash_read_profile(unsigned char profile, unsigned char *registers);

void modem_flash_save_s49(void);
void modem_flash_set_country_code(unsigned char country);

void modem_flash_store_header_byte(unsigned char profile);

void modem_flash_store_config_bytes(unsigned char *key, unsigned char length);

char modem_flash_store_dial_string(unsigned char slot, unsigned char **text, unsigned char mode);
void modem_flash_prepare_dial_string(unsigned char slot, unsigned char **text, unsigned char mode);

char modem_flash_is_dump_separator(unsigned char value);

char eedrvAppendDialString(unsigned char slot, unsigned char **destination, unsigned short capacity);

char modem_flash_read_dial_and_logon(unsigned char slot, unsigned char **destination);

unsigned short GetLengthOfDialString(unsigned char slot);

void modem_flash_dump_dial_section(unsigned char slot);

#endif

#ifndef MODEM_EE_LAYOUT_H
#define MODEM_EE_LAYOUT_H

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

#endif

#ifndef MODEM_EE_RAM_H
#define MODEM_EE_RAM_H

#define EEPROM_SIZE 512

void modem_flash_write_byte(unsigned char data, unsigned short offset);

void modem_flash_read_bytes(unsigned short offset, unsigned short count, unsigned char *buf);

long modem_flash_commit(void);

#endif

#ifndef MODEM_MESSAGES_H
#define MODEM_MESSAGES_H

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
void send_coded_message(unsigned char code, const char *text);
void send_connect_message(void);
void send_carrier_message(void);
unsigned char get_dte_spd_mess(void);
void add_bis_secur(char **cursor);

void modem_send_message(const char *text);
void send_message_in_current_mode(const char *text);
void modem_message_byte_to_dte(unsigned char value);
void modem_send_cr_lf(void);
void parity_adjust(unsigned char *byte);

void send_bps_message(unsigned char speed);

unsigned long ConvertTCISpeedToBps(unsigned char speed);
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

#endif

#ifndef MODEM_MODEMDEF_H
#define MODEM_MODEMDEF_H

#define MODEM_S_REGISTERS 80
#define MODEM_COMMAND_LENGTH 128
#define MODEM_DIAL_LENGTH 70

struct at_interrogation {
    unsigned char reserved : 5;
    unsigned char phase : 3;
};

struct ties_command_limit {
    unsigned char allowed;
    unsigned char maximum;
};

extern unsigned char *ptr_CMD_ALT;

extern unsigned char modem_s_registers[MODEM_S_REGISTERS];
extern unsigned long at_command_timer, S18_timer;
extern unsigned char at_com_result, last_s_used;
extern unsigned char *ptr_num_buff;
extern unsigned char fixed_dte_speed, fixed_dte_format, line_length;
extern unsigned char CMD_BUF[MODEM_COMMAND_LENGTH + 1];
extern unsigned short CMD_B_PT;
extern unsigned char modem_sreg_3, S4_MASK, modem_z_command, SS22, SS41, s27_copy, s31_copy;

#define SS22_AUTO_PULSE 0x04
#define SS22_DETECT_RINGBACK 0x08
#define SS22_WAIT_DIALTONE 0x10
#define SS22_DETECT_BUSY 0x20
#define SS22_EXTENDED 0x40
extern struct at_interrogation interrogation;

extern unsigned char *ptr_dial_string, *ptr_logon_buff;
extern unsigned char modem_log_buf[45], modem_dial_buf[35];
extern unsigned char modem_log_size, modem_logon_to_use;
extern unsigned long logon_timer;
extern unsigned char logon_phase, logon_cmd, pause_started;

extern unsigned char test_phase, anl_phase, rdl_phase, end_test_phase;
extern unsigned short error_cnt;
extern unsigned long test_timer;

extern unsigned char line_monitor_phase, mon_ret_phase, ret_cntr, v32_v34_ret_cntr;
extern unsigned char fb_cntr, ffwd_on, ffwd_suspended, o1_cmd_retrain, remote_init_ret;
extern unsigned char present_rx_rate, wish_rx_rate, initial_rx_rate;
extern unsigned long present_modulation;
extern unsigned long line_monitor_timer, carrier_lost_timer, mse_pace_timer,
    mse_good_timer;
extern unsigned long v32_v34_fbw_timer, v32_v34_retw_timer;

extern unsigned long line_estab_timer, auto_fax_timer;
extern unsigned long timer_1300hz, timer_2100hz, timer_2225_2250hz, cng_timer;
extern unsigned char dp_max_rate;
extern unsigned long dp_mod_types;
extern unsigned char no_connection_yet, max_connection_tx_speed,
    max_connection_rx_speed;
extern unsigned char last_connection_tx_speed, last_connection_rx_speed;
extern unsigned char line_estab_phase, speed_of_dce;
extern unsigned long ct_timer;
extern unsigned char calling_tone_on, previous_filter_state, busy_cntr;
extern unsigned long busy_rb_timer, rts_to_cts_timer, dtr_timer, ring_timer,
    lease_line_timer;
extern unsigned char maintain_phase, ring_monitor_phase, v24_anl_previous,
    v24_rdl_previous;
extern unsigned char cts_is_low;
extern unsigned long OFF_HOOK_TIM, WAIT_TIM, ON_LI_TIM;
extern char carrier_off;
extern unsigned long IdTimer, CMD_ECHO_TIM, dcd_timer;

extern unsigned char speed_of_AT, format_of_AT, prsc_100;
extern unsigned long TIM_208US;
extern unsigned char timer_at_4k8;
extern unsigned long BL_clock_parse_tmr;
extern unsigned char ties_cmd_buff[41], ties_cmd_ptr, ties_phase, ties_s_reg,
    ties_upper_range;
extern const struct ties_command_limit *ties_cmd_tbl_ptr;

#define FORMAT_7_BITS 8
#define FORMAT_EVEN_PARITY 12
#define FORMAT_ODD_PARITY 13
#define FORMAT_8_BITS 16

#define FORMAT_MARK_PARITY 40

extern unsigned long dial_timer, dial_timer2, last_digit_timer;
extern unsigned char *dial_string_ptr;
extern unsigned char dial_phase, dial_exec_phase, lcs_previous_state;
extern unsigned char dial_buffer[MODEM_DIAL_LENGTH + 2];
extern unsigned char mute_is_on, NoSilenceFor210ms;
extern unsigned long dt_timer, wfdt_timer, dt_valid_tim;
extern unsigned char v25_bis_com_result, PwrUpWithSpeed;

#define SREG(number) (*(unsigned char *)(modem_s_registers + (number)))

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

#endif

#ifndef MODEM_TARGET_H
#define MODEM_TARGET_H

#ifndef MODEM_DSPDB_H
#define MODEM_DSPDB_H

struct SegaOptionalInterface {
    void *(*open_db)(void);
    void *reserved_db;
    void (*close_db)(void *db);
    unsigned char *(*open_country_db)(void);
    void *reserved_country;
    void (*close_country_db)(void *db);
};

void *DspDbInitDataBase(void);

void DspDbRelease(void);

unsigned short DspDbGetRamFlexPcmVersion(void);

char *DspDbGetdpRamHeaderInfo(void);

void DspDbSetApi(struct SegaOptionalInterface *api);

#endif

#ifndef MODEM_OSIF_H
#define MODEM_OSIF_H

struct Sys_Time {
    unsigned short year;
    unsigned char month;
    unsigned char day;
    unsigned char hour;
    unsigned char minute;
    unsigned char second;
};

void osifHookDataPumpIntr(char hook, void (*func)(void *));

void osifHookTimerIntr(char hook, void (*func)(void *));

unsigned long osifGet10msCount(void);

void osifGetSystemTime(struct Sys_Time *time);

#endif

#ifndef MODEM_ROC_K56_H
#define MODEM_ROC_K56_H

#define DP_REG_STRIDE 4

union dp_byte {
    unsigned char byte;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_volume {
    unsigned char byte;
    struct {
        unsigned char level : 2;
        unsigned char : 6;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r02 {
    unsigned char byte;
    struct {
        unsigned char : 1;
        unsigned char tone_c : 1;
        unsigned char self_test : 1;
        unsigned char : 2;
        unsigned char rdl_far_looped : 1;
        unsigned char rdl_asked : 1;
        unsigned char v54pe : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r03 {
    unsigned char byte;
    struct {
        unsigned char unk_bit7 : 1;
        unsigned char : 3;
        unsigned char unk_bit3 : 1;
        unsigned char : 1;
        unsigned char guard : 1;
        unsigned char guard_select : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r04 {
    unsigned char byte;
    struct {
        unsigned char : 3;
        unsigned char fifo : 1;
        unsigned char : 3;
        unsigned char short_train : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r05 {
    unsigned char byte;
    struct {
        unsigned char unk_bit7 : 1;
        unsigned char : 2;
        unsigned char unk_bit4 : 1;
        unsigned char ceq : 1;
        unsigned char : 3;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_format {
    unsigned char byte;
    struct {
        unsigned char : 1;
        unsigned char unk_bit6 : 1;
        unsigned char : 1;
        unsigned char unk_bit4 : 1;
        unsigned char unk_bit3 : 1;
        unsigned char unk_bit2 : 1;
        unsigned char unk_low : 2;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r07 {
    unsigned char byte;
    struct {
        unsigned char rdl_enable : 1;
        unsigned char rdl : 1;
        unsigned char digital_loop : 1;
        unsigned char : 1;
        unsigned char analog_loop : 1;
        unsigned char : 1;
        unsigned char off_hook : 1;
        unsigned char unk_bit0 : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r08 {
    unsigned char byte;
    struct {
        unsigned char async : 1;
        unsigned char unk_bit6 : 1;
        unsigned char : 1;
        unsigned char rdl_release : 1;
        unsigned char rdl_grant : 1;
        unsigned char rdl_request : 1;
        unsigned char retrain : 1;
        unsigned char rts : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r09 {
    unsigned char byte;
    struct {
        unsigned char no_answer_tone : 1;
        unsigned char : 1;
        unsigned char dtmf : 1;
        unsigned char originate : 1;
        unsigned char : 1;
        unsigned char unk_bit2 : 1;
        unsigned char : 1;
        unsigned char unk_bit0 : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r0a {
    unsigned char byte;
    struct {
        unsigned char unk_bit7 : 1;
        unsigned char flag : 1;
        unsigned char unk_bit5 : 1;
        unsigned char unk_bit4 : 1;
        unsigned char unk_bit3 : 1;
        unsigned char : 2;
        unsigned char unk_bit0 : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_tones {
    unsigned char byte;
    struct {
        unsigned char tone_a : 1;
        unsigned char tone_b : 1;
        unsigned char tone_c : 1;
        unsigned char answer_2100 : 1;
        unsigned char answer_2225 : 1;
        unsigned char : 1;
        unsigned char unk_bit1 : 1;
        unsigned char : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r0c {
    unsigned char byte;
    struct {
        unsigned char unk_bit7 : 1;
        unsigned char unk_bit6 : 1;
        unsigned char unk_bit5 : 1;
        unsigned char unk_bit4 : 1;
        unsigned char unk_bit3 : 1;
        unsigned char unk_bit2 : 1;
        unsigned char rx_waiting : 1;
        unsigned char unk_bit0 : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_r0d {
    unsigned char byte;
    struct {
        unsigned char : 2;
        unsigned char unk_bit5 : 1;
        unsigned char unk_bit4 : 1;
        unsigned char unk_bit3 : 1;
        unsigned char : 1;
        unsigned char tx_room : 1;
        unsigned char : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_speed {
    unsigned char byte;
    struct {
        unsigned char retrain : 1;
        unsigned char : 1;
        unsigned char renegotiation : 1;
        unsigned char rate : 5;
    } bit;
    struct {
        unsigned char : 4;
        unsigned char rate : 4;
    } old;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_status {
    unsigned char byte;
    struct {
        unsigned char dcd : 1;
        unsigned char unk_bit6 : 1;
        unsigned char cts : 1;
        unsigned char dsr : 1;
        unsigned char ring : 1;
        unsigned char looping : 1;
        unsigned char : 1;
        unsigned char rdl_signal : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_tx_level {
    unsigned char byte;
    struct {
        unsigned char attenuation : 4;
        unsigned char : 2;
        unsigned char clock : 2;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};
#define TX_CLOCK_LOOP 3

union dp_r15 {
    unsigned char byte;
    struct {
        unsigned char unk_bit7 : 1;
        unsigned char unk_bit6 : 1;
        unsigned char unk_bit5 : 1;
        unsigned char unk_bit4 : 1;
        unsigned char auto_mode : 1;
        unsigned char renegotiate : 1;
        unsigned char unk_bit1 : 1;
        unsigned char rate_range : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_dtmf {
    unsigned char byte;
    struct {
        unsigned char unk_bit7 : 1;
        unsigned char tone_on : 1;
        unsigned char : 1;
        unsigned char digit_ready : 1;
        unsigned char digit : 4;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_ram_control {
    unsigned char byte;
    struct {
        unsigned char busy : 1;
        unsigned char high : 1;
        unsigned char write : 1;
        unsigned char : 1;
        unsigned char address : 4;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_irq {
    unsigned char byte;
    struct {
        unsigned char unk_bit7 : 1;
        unsigned char unk_bit6 : 1;
        unsigned char tx_irq : 1;
        unsigned char : 1;
        unsigned char tx_empty : 1;
        unsigned char rx_irq : 1;
        unsigned char : 1;
        unsigned char rx_full : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
};

union dp_control {
    unsigned char byte;
    struct {
        unsigned char unk_bit7 : 1;
        unsigned char unk_bit6 : 1;
        unsigned char : 1;
        unsigned char status_irq : 1;
        unsigned char new_status : 1;
        unsigned char unk_bit2 : 1;
        unsigned char : 1;
        unsigned char newc : 1;
    } bit;
    unsigned char stride[DP_REG_STRIDE];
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
    unsigned char unk_0_7 : 1;

    unsigned char retraining : 1;
    unsigned char renegotiating : 1;

    unsigned char retrain_started : 1;

    unsigned char renegotiation_started : 1;

    unsigned char renegotiation_retrained : 1;

    unsigned char training_progressed : 1;
    unsigned char : 1;

    unsigned char rdl_enabled : 1;
    unsigned char training_table_written : 1;
    unsigned char v34_measurement_configured : 1;

    unsigned char saved_rate_range : 1;
    unsigned char unk_1_3 : 1;

    unsigned char v32bis_fallback_checked : 1;

    unsigned char ceq_checked : 1;
    unsigned char unk_1_0 : 1;
    unsigned char unk_2_7 : 1;
    unsigned char unk_2_6 : 1;
    unsigned char unk_2_5 : 1;
    unsigned char unk_2_4 : 1;

    unsigned char tx_irq_deferred : 1;

    unsigned char saved_tx_irq : 1;
    unsigned char saved_rx_irq : 1;
    unsigned char saved_status_irq : 1;
    unsigned char : 1;
    unsigned char unk_3_6 : 1;

    unsigned char saved_fifo : 1;

    unsigned char in_interrupt : 1;

    unsigned char rx_only : 1;
    unsigned char tx_only : 1;

    unsigned char interrupt_on_carrier_loss : 1;
    unsigned char carrier_seen : 1;
    unsigned char : 8;
};

struct k56_flags {

    unsigned char auto_conf : 1;
    unsigned char keep_v34_rate_limits : 1;
    unsigned char v90_download : 1;
    unsigned char unk_0_4 : 1;
    unsigned char v34_download : 1;
    unsigned char fallback_limits_set : 1;
    unsigned char unk_0_1 : 1;
    unsigned char unk_0_0 : 1;
    unsigned char unk_1_7 : 1;

    unsigned char k56_as_v34 : 1;
    unsigned char v90_as_v34 : 1;
    unsigned char v90_modulation_checked : 1;
    unsigned char in_k56_training_window : 1;
    unsigned char k56_equalizer_checked : 1;

    unsigned char post_v8_download : 1;
    unsigned char unk_1_0 : 1;
    unsigned char training_control_cleared : 1;
    unsigned char receive_limit_adjusted : 1;
    unsigned char v34_retrain_counted : 1;
    unsigned char measure_eqm : 1;
    unsigned char fallback_requested : 1;
    unsigned char training_rate_programmed : 1;
    unsigned char : 2;
    unsigned char unk_3_7 : 1;
    unsigned char v90_state72_adjusted : 1;

    unsigned char b11_timing : 1;
    unsigned char k56_capabilities_checked : 1;
    unsigned char v8_parameter_checked : 1;
    unsigned char v8_workaround_enabled : 1;

    unsigned char renegotiation_timer_set : 1;
    unsigned char v34_progress_timer_set : 1;
    unsigned char v34_stall_recovery_started : 1;
    unsigned char v34_stall_command_sent : 1;
    unsigned char : 6;
};

struct k56flexinfotag {
    unsigned short unk_0;
    unsigned char unk_2;
    unsigned char unk_3;
    unsigned char unk_4;
};

extern volatile struct dp_registers *rcdpi;
extern struct rc_flags rcflags;
extern struct k56_flags k56flags;

#define HANDSHAKE_FAILED 7
#define HANDSHAKE_CONNECTED 32
extern unsigned char handshake_status;

extern unsigned char Wa5State;

extern unsigned char volume_state;

extern unsigned char MaxV34TransmitSpeed;
extern unsigned char MaxK56TransmitSpeed;
extern unsigned char MaxV34ReceiveSpeed;
extern unsigned char MaxK56ReceiveSpeed;
extern unsigned char MaxV90ReceiveSpeed;

extern unsigned char AgressivityLevel;

extern unsigned char K56options;

#define UNITY_GAIN 0x4000

extern unsigned short TxLevelGain;

extern unsigned short rate_seq_R1;
extern unsigned short rate_seq_R2;
extern unsigned short rate_seq_R3;
extern unsigned short e_seq;

extern unsigned short K56_training_cnt;

void dp_reset_data_pump(void);

void dp_init_data_pump(unsigned char unused_1, unsigned char unused_2);

char dp_test(void);

void dp_set_originate(void);
void dp_set_answer(void);
void dp_set_ceq(unsigned char on);

void dp_set_v13(void);
void dp_disable_v25_answer_tone(void);

#define LEVEL_OFFSET 3
#define MOST_ATTENUATION 15

void dp_set_tx_level(unsigned char level);

#define GUARD_TONE_NONE 0
#define GUARD_TONE_FIRST 1
#define GUARD_TONE_SECOND 2
void dp_set_guard_tone(unsigned char tone);

#define HEARD_2100HZ 1
#define HEARD_2225HZ 2
#define HEARD_1300HZ 3

unsigned char dp_answer_tone_filter_test(void);

void dp_start_tone_generator(unsigned short frequency);

void dp_stop_tone_generator(void);

void dp_set_dtmf(unsigned char level, unsigned char table);

void dp_set_pulse(void);

void dp_set_dtmf_duration(unsigned short on_time, unsigned short off_time);

void dp_set_make_break_ratio(unsigned short make, unsigned short brk, unsigned short pause);

void dp_set_dial_mode(void);

char dp_ready_to_dial(void);

void dp_dial_number(unsigned char digit);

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

void dp_set_modulation_type(unsigned long mask, unsigned char min_rate, unsigned char max_rate,
                            unsigned char min_rx_rate, unsigned char max_rx_rate);

void dp_init_handshake(void);

#define TRAIN_PENDING 1
#define TRAIN_RUNNING 2
#define TRAIN_CONNECTED 3
#define TRAIN_RENEGOTIATED 4
#define TRAIN_FAILED 5

unsigned char dp_monitor_handshake(void);

void dp_get_modulation_type(unsigned long *mask, unsigned char *tx_rate, unsigned char *rx_rate);

unsigned long dp_get_rate_sequence(void);

unsigned long dp_get_v8_status(void);

void dp_set_v8_ci(char ci);

void dp_set_v8_parameters(unsigned char parameters);

#define V34_ALLOW_K56_V90 0x01

void dp_set_v34_parameters(unsigned long parameters);

unsigned short dp_read_rec_level(void);

unsigned short dp_read_eqm(void);

char dp_carrier_detect(void);

unsigned char dp_energy_on_line(unsigned char level);

unsigned char dp_snr_ratio(void);

unsigned short dp_read_round_trip_delay(void);

unsigned short dp_read_near_echo_level(void);

unsigned short dp_read_far_echo_level(void);

void dp_set_ring_periods(unsigned char on, unsigned char off);

char dp_test_ring(void);
void dp_off_hook(void);
void dp_on_hook(void);

void dp_set_sync_mode(unsigned char mode);

void dp_set_async_mode(void);
char dp_get_dsr(void);

void dp_enter_local_analog_loop(void);

char dp_monitor_local_analog_loop(unsigned short *errors);

void dp_enable_rdl(void);

void dp_disable_rdl(void);

void dp_enter_remote_digital_loop(void);

#define LOOP_CHANGING 1
#define LOOP_RUNNING 2

unsigned char dp_monitor_rdl_response(unsigned short *errors);

void dp_stop_remote_digital_loop(void);

void dp_enter_self_test(void);

void dp_enter_local_digital_loop(void);

void dp_stop_local_digital_loop(void);

unsigned char dp_monitor_remote_rdl(void);

void dp_init_V90_fast_retrain(void);

void dp_init_retrain(unsigned char min_rate, unsigned char max_rate, unsigned char min_rx_rate,
                     unsigned char max_rx_rate);

void dp_init_rate_renegotiation(unsigned char min_rate, unsigned char max_rate);

#define DETECT_RETRAIN 1
#define DETECT_RENEGOTIATION 2

unsigned char dp_detect_retrain(void);

unsigned char dp_monitor_retrain(void);

unsigned short read_dp_ram(unsigned short address, unsigned char width);

void write_dp_ram(unsigned short address, unsigned short value, unsigned char width);

#define RAM_EQM 0x20c
#define RAM_BAUD 0x2e3
#define RAM_RX_RATE 0x2e4
#define RAM_TX_RATE 0x2e5
#define RAM_V34_RATES 0x382
#define RAM_RATE_RANGE_CONTROL 0x3a5
#define RAM_MAX_RX_RATE 0x604
#define RAM_MAX_TX_RATE 0x605

void init_biquad_cc(unsigned short base, unsigned short b0, unsigned short b1, unsigned short b2, unsigned short a1,
                    unsigned short a2);

void init_biquad_parameter_cc(unsigned short detector, unsigned short at_ba0, unsigned short at_aa0,
                              unsigned short at_ab8, unsigned short at_bb8);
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

void dp_enable_data_mode(unsigned char mode, unsigned char option, unsigned char speed);

void dp_disable_data_mode(void);

void dp_enable_tx_irqs(void);

void dp_disable_tx_irqs(void);

char dp_tx_irqs_enabled(void);

char dp_get_rx_data_byte(unsigned char *byte);

char dp_ready_to_tx_data(void);
void dp_tx_data_byte(unsigned char byte);

void dp_fill_tx_fifo(void);

unsigned long dp_get_tx_fifo_empty_time(void);

void dp_interrupt(void);

void dp_start_sending_clear_down(void);

char dp_is_clear_down_sent(void);

unsigned long dp_read_ram_location(unsigned short address);

unsigned short dp_report_fw(void);

void dp_get_avail_mod_type(unsigned long *mask, unsigned char *rate);

void dp_transmit_PTT(unsigned char mode, unsigned char guard, unsigned char level);

void dp_set_volume(unsigned char volume);

unsigned char dp_get_tx_bit_rate(void);
unsigned char dp_get_rx_bit_rate(void);

#endif

void targetSetOptApi(struct SegaOptionalInterface *api);

void targetOpen(void);

void targetClose(void);

char target_test_dp(void);

void break_check(void);

void target_dpNeedsHookControl(unsigned char on);

void target_dp_reset(char reset);

void data_pump_error(unsigned long code);

volatile struct dp_registers *targetGetComMemInterfaceAddr(void);

void target_InstallDpIrq(void (*handler)(void));

unsigned char target_HwFault(void);

void target_set_country(unsigned char code);
char target_check_country(unsigned char code);
void targetGetCountryInfo(unsigned char code, struct country_st **record,
                          struct Slimit **limits);

void target_control(unsigned char phase);

char li_get_lcs(void);
char li_get_ring(void);
void li_set_hook(unsigned char on);
void li_set_mute(char on);
void li_set_pulse(unsigned char on);
void li_set_rj11(char on);
void target_dip_switch(unsigned char *registers);
void target_test_pin(unsigned char pin, unsigned char state);
char target_get_TD(void);
void target_local_digital_loop(char on);
void target_set_TCI_timer(unsigned short ticks);
void target_set_volume(unsigned char level);
char target_set_analog(unsigned char on);
void target_apply_extclk(unsigned char transmit, unsigned char receive);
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
void SET_75BPS_TX(unsigned char on);
void SET_75BPS_RX(void);
void RESTART_SYSTEM(void);
char *target_id(void);
char *target_send_dp_version(void);
void target_message(char *text);
void targetSetComMemInterfaceAddr(unsigned long address);
void targetReadCurrentSregistersFile(void);
void targetSaveCurrentSregistersFile(void);
void targetReadCurrentFaxFrameFile(void);
void targetSaveCurrentFaxFrameFile(void);
unsigned long targetGetRealTimeClock(void);
unsigned long Compute_YYYYMM_to_seconds(volatile struct Sys_Time date);
char IsBissextile(char year);
char targetIsDpIrqInstalled(void);
void target_set_earth_relay(unsigned char on);
unsigned char modem_target_read_country_straps(void);
unsigned char targetGetDAA_Type(void);

#endif

#ifndef MODEM_V42DEF_H
#define MODEM_V42DEF_H

#define LAPM_RING_BYTES 4096
#define LAPM_REJECT_BYTES 1036
#define LAPM_BREAKS 4
#define LAPM_SEQUENCE_NUMBERS 128
#define LAPM_OVERFLOW_BYTES 28

union lapm_receive_scratch {
    unsigned char *data;
    unsigned short length;
};

extern unsigned char TM_BUFFER_ARRAY[LAPM_RING_BYTES];
extern unsigned char *TM_BUFFER, *TM_TOPP, *TM_READ, *TM_WRITE, *tm_shadow_ptr;
extern unsigned short TM_CNT, tm_lnt, tm_cnt_shadow;
extern unsigned char RR_BUFFER[LAPM_RING_BYTES];
extern unsigned char *RR_TOPP, *RR_READ, *RR_WRITE, *rr_shadow_ptr;
extern unsigned short RR_CNT, rr_cnt_shadow;

extern unsigned char srej_buffer[LAPM_REJECT_BYTES];
extern unsigned char *srej_buff_topp, *srej_buff_read, *srej_buff_write;
extern unsigned short srej_buff_cntr, srej_frame_length;
extern unsigned char vs_srej, srej_condition, srej_to_send, srej_on;
extern unsigned char *rm_read_temp, *tm_read_temp;
extern unsigned short tm_cnt_temp;
extern unsigned char *pwork0;
extern union lapm_receive_scratch pwork1;

extern unsigned short retrans_array[2 * LAPM_SEQUENCE_NUMBERS];
extern unsigned short *tm_frame_address, *tm_frame_length, rm_frame_length;
extern unsigned char ch, ns_rx, nr_rx, va, vs, vr, previous_va;
extern unsigned char nrb_tx, vrb, vsb, nsb_tx, tx_brk, fn;
extern unsigned long timer_t401_max, timer_t401_offset, timer_t403_offset;
extern unsigned long timer_test_offset;
extern unsigned char timer_t401_run, timer_t403_run, n400, retransmission_count;
extern unsigned char tx_frame_number, tx_code_number, pf_rx, cr_rx, pf_tx, cr_tx;
extern unsigned char tx_address, break_handling_option_s, break_handling_option_d;
extern unsigned char break_sequence_number_rx, break_length, tx_break_length;
extern unsigned char break_option, brk_sent, destructive, break_or_sabme_sent;
extern unsigned char same_nr_as_previous, timer_recovery_condition, reject_condition;

extern unsigned char remote_busy, own_busy, break_type, ans_org, tr_full;
extern unsigned char recover_with_rej, xid_sent, xid_rec, sabme_sent;
extern unsigned char enter_disconnect, no_connect_possible, disc_sent, test_sent;
extern unsigned char remote_is_mma;

extern unsigned char group_length, group_identifier, parameter_identifier,
    parameter_length;
extern unsigned short n401_tx, n401_tx_init, n401_rx, n401_rx_init;
extern unsigned char win_k_tx, win_k_rx, win_k_tx_init, win_k_rx_init, win_k_tx_used;
extern unsigned char hdlc[4];
extern unsigned long connect_timer;
extern unsigned char seq, adj_cnt, num_adj_obsv, countx, received_work;
extern unsigned char *sendptr;
extern unsigned short start_send;
extern unsigned char comp, comp_val1, comp_val2, comp_val2a, valid_tx;
extern unsigned char lapm_established, bis_accept, get_ready;
extern unsigned short p0, p0_init, p1, p1_init, p2, p2_init;

#define P0_CODER 0x01
#define P0_DECODER 0x02
extern unsigned char crc_init, crc, s_rej_init, s_rej, loopb_init, loopb;

#define HDLC_SREJ 0x04
#define HDLC_TEST 0x20
extern unsigned short tx_max_packet_size, test_packet_size;
extern unsigned char *dce_in_pntr;
extern unsigned short dce_in_cntr;
extern unsigned char overflow_buffer[LAPM_OVERFLOW_BYTES], overflow_read,
    overflow_write, overflow_cnt;
#define KEY_BYTES 8
extern unsigned char encryption, key_string[KEY_BYTES], modem_v42_encrypt_key[KEY_BYTES];
extern unsigned short RxBreakLength[LAPM_BREAKS];
extern unsigned char *RxBreakPointer[LAPM_BREAKS];
extern unsigned short TxBreakLength[LAPM_BREAKS];

#endif

#define CONTROL(letter) ((letter) - '@')

#define NO_SIGNATURE 0xff

#define HEADER_END 0xff

extern const unsigned char modem_eeprom_profile_registers[EE_PROFILE_SIZE];

extern const unsigned char modem_eeprom_initial_header[EE_DIRECTORY];
extern const char sdk68_dump_prefix[16];
extern const char sdk68_dump_suffix[13];

char modem_flash_write_dial_record(unsigned char slot, unsigned char **text, unsigned char mode);
void modem_flash_load_settings(unsigned char *registers);

void modem_flash_test_eeprom(unsigned char *registers)
{
    unsigned char signature[EE_SIGNATURE_BYTES];

    modem_flash_read_bytes(EE_SIGNATURE, EE_SIGNATURE_BYTES, signature);
    if (signature[0] != modem_eeprom_initial_header[0] ||
        signature[1] != modem_eeprom_initial_header[1] ||
        signature[2] != modem_eeprom_initial_header[2] ||
        signature[3] != modem_eeprom_initial_header[3]) {
        modem_flash_init_eeprom(registers);
    } else {
        modem_flash_load_settings(registers);
    }
    modem_flash_read_bytes(EE_COUNTRY, 1, registers + 56);
}

void modem_flash_init_eeprom(unsigned char *registers)
{
    unsigned char index;
    unsigned char first_number;
    unsigned short offset;

    offset = EE_PROFILE_SELECTOR;
    index = EE_PROFILE_SELECTOR;
    while (modem_eeprom_initial_header[index] != HEADER_END) {
        modem_flash_write_byte(modem_eeprom_initial_header[index++], offset++);
    }
    modem_flash_read_bytes(EE_KEY_OFFSET, EE_KEY_BYTES, modem_v42_encrypt_key);
    modem_flash_write_byte(modem_target_read_country_straps(), EE_COUNTRY);
    modem_country_init_country(modem_target_read_country_straps());
    modem_country_check_all_sreg_defaults(registers);
    offset = EE_DIRECTORY;
    for (index = 0; index <= EEPROM_DIAL_SLOTS; index++) {

        first_number = EE_NUMBERS;
        modem_flash_write_byte(first_number, offset++);
        modem_flash_write_byte(EE_NUMBERS >> 8, offset++);
    }
    index = 0;
    while (index < EEPROM_PROFILES) {
        modem_flash_write_profile(index++, registers);
    }
    offset = EE_SIGNATURE;
    index = EE_SIGNATURE;
    while (offset < EE_SIGNATURE + EE_SIGNATURE_BYTES) {
        modem_flash_write_byte(modem_eeprom_initial_header[index++], offset++);
    }
    modem_flash_commit();
}

void modem_flash_write_profile(unsigned char profile, unsigned char *registers)
{

    int displacement = profile * EE_PROFILE_SIZE;
    unsigned short offset = displacement + EE_PROFILES;
    unsigned char index;

    index = 0;
    while (modem_eeprom_profile_registers[index] != EE_REGISTER_END) {
        modem_flash_write_byte(registers[modem_eeprom_profile_registers[index++]],
                          offset++);
    }
    modem_flash_commit();
}

void modem_flash_load_settings(unsigned char *registers)
{
    unsigned char profile;
    unsigned char country;

    modem_flash_read_bytes(EE_KEY_OFFSET, EE_KEY_BYTES, modem_v42_encrypt_key);
    modem_flash_read_bytes(EE_PROFILE_SELECTOR, 1, &profile);
    if (BMR(4) & BMR4_Z_PROFILE) {
        profile = modem_z_command;
    }
    modem_flash_read_bytes(EE_COUNTRY, 1, &country);
    if (!modem_country_check_country(country)) {
        country = 0;
    }
    modem_country_init_country(country);
    modem_flash_read_profile(profile, registers);
    modem_country_check_all_sreg_limits(registers);
}

void modem_flash_read_profile(unsigned char profile, unsigned char *registers)
{
    unsigned char saved[EE_PROFILE_SIZE];
    unsigned char *value;
    unsigned char index;
    unsigned short offset = (profile * EE_PROFILE_SIZE) + EE_PROFILES;

    modem_flash_read_bytes(offset, EE_PROFILE_SIZE, saved);
    index = 0;
    value = saved;
    while (modem_eeprom_profile_registers[index] != EE_REGISTER_END) {
        registers[modem_eeprom_profile_registers[index++]] = *value++;
    }
}

void modem_flash_save_s49(void)
{
    unsigned char profile;
    unsigned short offset;
    unsigned char index;

    modem_flash_read_bytes(EE_PROFILE_SELECTOR, 1, &profile);
    offset = profile * EE_PROFILE_SIZE;
    index = 0;
    while (modem_eeprom_profile_registers[index] != 49) {
        index++;
        if (modem_eeprom_profile_registers[index] == EE_REGISTER_END) {

            for (;;) {
            }
        }
    }
    modem_flash_write_byte(modem_s_registers[49], offset + index + EE_PROFILES);
    modem_flash_commit();
}

char modem_flash_store_dial_string(unsigned char slot, unsigned char **text, unsigned char mode)
{
    char result = modem_flash_write_dial_record(slot, text, mode);
    if (result == 1) {
        modem_flash_commit();
    }
    return result;
}

void modem_flash_prepare_dial_string(unsigned char slot, unsigned char **text, unsigned char mode)
{
    char result = modem_flash_write_dial_record(slot, text, mode);
}

char modem_flash_write_dial_record(unsigned char slot, unsigned char **text, unsigned char mode)
{
    unsigned char *cursor = *text;
    unsigned char *out;
    unsigned char count;

    char quoted;
    unsigned short start;
    unsigned short end;
    unsigned short total;
    int index;
    unsigned short new_total;

    unsigned char old_length;

    char change;
    unsigned char signature;
    unsigned char tail[EE_NUMBERS_LIMIT - EE_NUMBERS];
    unsigned char *tail_cursor;

    quoted = 0;
    out = modem_dial_buf;
    count = 0;
    while ((!modem_flash_is_dump_separator(*cursor) || quoted) && *cursor != modem_sreg_3 &&
           (*cursor != ';' || mode > 1)) {
        if (*cursor != ' ' || quoted) {

            if (count >= EEPROM_NUMBER_LENGTH) {
                return 0;
            } else {
                count++;
                *out++ = *cursor;
            }
        }
        cursor++;
    }
    modem_log_size = 0;

    modem_flash_read_bytes(((index = slot) << 1) + EE_DIRECTORY, EE_ENTRY_BYTES,
                     (unsigned char *)&start);
    modem_flash_read_bytes(((index + 1) * EE_ENTRY_BYTES) + EE_DIRECTORY,
                     EE_ENTRY_BYTES, (unsigned char *)&end);
    old_length = end - start;
    modem_flash_read_bytes(EE_DIRECTORY + (EEPROM_DIAL_SLOTS * EE_ENTRY_BYTES),
                     EE_ENTRY_BYTES, (unsigned char *)&total);

    change = count + modem_log_size - old_length;
    new_total = total + change;
    if (new_total >= EE_NUMBERS_LIMIT) {
        return 0;
    }
    modem_flash_read_bytes(end, total - end, tail);
    modem_flash_read_bytes(EE_SIGNATURE, 1, &signature);
    modem_flash_write_byte(signature + 1, EE_SIGNATURE);
    out = modem_dial_buf;
    while (count-- > 0) {
        modem_flash_write_byte(*out++, start++);
    }

    out = modem_log_buf;
    while (modem_log_size-- > 0) {
        modem_flash_write_byte(*out++, start++);
    }
    tail_cursor = tail;
    while (start < new_total) {
        modem_flash_write_byte(*tail_cursor++, start++);
    }

    for (count = slot + 1; count <= EEPROM_DIAL_SLOTS; count++) {

        unsigned char low;
        unsigned char high;

        modem_flash_read_bytes((count * EE_ENTRY_BYTES) + EE_DIRECTORY,
                         EE_ENTRY_BYTES, (unsigned char *)&start);
        start += change;
        low = start;
        high = (start & 0xff00) >> 8;
        modem_flash_write_byte(low, (count * EE_ENTRY_BYTES) + EE_DIRECTORY);
        modem_flash_write_byte(high, (count * EE_ENTRY_BYTES) + EE_DIRECTORY + 1);
    }
    modem_flash_write_byte(signature, EE_SIGNATURE);
    *text = cursor;
    return 1;
}

char modem_flash_read_dial_and_logon(unsigned char slot, unsigned char **destination)
{
    unsigned short start;
    unsigned short end;
    int index;
    unsigned char byte;
    unsigned char *logon;
    unsigned char *cursor;

    modem_flash_read_bytes(((index = slot) << 1) + EE_DIRECTORY, EE_ENTRY_BYTES,
                     (unsigned char *)&start);
    modem_flash_read_bytes(((index + 1) * EE_ENTRY_BYTES) + EE_DIRECTORY,
                     EE_ENTRY_BYTES, (unsigned char *)&end);

    cursor = *destination;
    modem_logon_to_use = slot;
    modem_log_size = 0;

    modem_flash_read_bytes(start, 1, &byte);
    if (start == end) {
        return 0;
    }
    while (start < end) {
        modem_flash_read_bytes(start++, 1, &byte);

        modem_bmr_registers[20] |= BMR20_LOGON;

        if (0) {
            logon = modem_log_buf;
            *cursor++ = byte;
            modem_bmr_registers[20] = 1;
            cursor = logon;
        }

        *logon++ = byte;
        modem_log_size++;
    }
    *destination = cursor;
    return 1;
}

void modem_flash_dump_dial_section(unsigned char slot)
{
    unsigned short start;
    unsigned short end;
    int index;
    unsigned char byte;

    unsigned char hidden;

    modem_flash_read_bytes(((index = slot) << 1) + EE_DIRECTORY, EE_ENTRY_BYTES,
                     (unsigned char *)&start);
    modem_flash_read_bytes(((index + 1) * EE_ENTRY_BYTES) + EE_DIRECTORY,
                     EE_ENTRY_BYTES, (unsigned char *)&end);
    modem_send_cr_lf();
    modem_send_message(sdk68_dump_prefix);

    hidden = 0;
    while (start < end) {
        modem_flash_read_bytes(start++, 1, &byte);
        if (modem_flash_is_dump_separator(byte)) {
            modem_send_cr_lf();
        } else if (hidden == 1) {
            if (byte == ']') {
                hidden = 0;
            }
        } else if (byte == '[') {
            hidden = 1;
        } else {
            modem_message_byte_to_dte(byte);
        }
    }
    modem_send_cr_lf();
    modem_send_message(sdk68_dump_suffix);
    modem_send_cr_lf();
}

char modem_flash_is_dump_separator(unsigned char value)
{
    switch (value) {
    case CONTROL('A'):
    case CONTROL('C'):
    case CONTROL('P'):
    case CONTROL('R'):
    case CONTROL('T'):
    case CONTROL('X'):
        return 1;
    }
    return 0;
}

void modem_flash_set_country_code(unsigned char country)
{
    modem_flash_write_byte(country, EE_COUNTRY);
    modem_flash_commit();
}

void modem_flash_store_header_byte(unsigned char profile)
{
    modem_flash_write_byte(profile, EE_PROFILE_SELECTOR);
    modem_flash_commit();
}

void modem_flash_store_config_bytes(unsigned char *key, unsigned char length)
{
    unsigned char index;

    for (index = 0; index < length; index++) {
        modem_flash_write_byte(key[index], EE_KEY_OFFSET + index);
    }
    modem_flash_commit();
}
