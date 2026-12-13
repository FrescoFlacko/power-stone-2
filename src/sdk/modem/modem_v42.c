/* @unit 0c2f3e28-0c2f703c @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef signed char Sint8;
typedef short Sint16;
typedef long Sint32;
typedef int Bool;
#define NULL ((void *)0)
/* from SA2 ecdc_def.h */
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
#define BMR3_TESTS                                                                  (BMR3_TEST | BMR3_PATTERN | BMR3_LOCAL_ANALOG | BMR3_REMOTE_DIGITAL)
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
#define BMR21_ESCAPE                                                                (BMR21_LEAD_GUARD | BMR21_TEXT_VALID | BMR21_GUARD | BMR21_ESC_THIRD |           BMR21_TEXT)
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
#define REQ_ALLOW_FALLBACK 0x01
#define REQ_ALTERNATE 0x02
#define REQ_LAPM 0x04
#define REQ_IGNORE_TIMEOUT 0x08
#define REQ_RAW 0x10
#define REQ_ORIGINATE 0x40
#define REQ_OFFER_LAPM 0x80
#define STATUS_LINKING 0x01
#define STATUS_CONNECTED 0x02
#define STATUS_COMMAND_MODE 0x04
#define STATUS_INACTIVE 0x08
#define STATUS_LAPM_FAILED 0x10
#define STATUS_HANGUP 0x20
#define RATIO_INPUT 1024
/* from SA2 v42def.h */
#define LAPM_RING_BYTES 4096
#define LAPM_REJECT_BYTES 1036
#define LAPM_BREAKS 4
#define LAPM_SEQUENCE_NUMBERS 128
#define LAPM_OVERFLOW_BYTES 28
union lapm_receive_scratch {
    Uint8 *data;
    Uint16 length;
};
#define P0_CODER 0x01
#define P0_DECODER 0x02
#define HDLC_SREJ 0x04
#define HDLC_TEST 0x20
#define KEY_BYTES 8
/* from SA2 bisdef.h */
#define V42BIS_MAX_NODES 1024
#define V42BIS_ALPHABET 256
#define V42BIS_FIRST_STRING 259
#define V42BIS_STORAGE_BYTES (14 * V42BIS_MAX_NODES)
struct v42bis_dictionary_storage {
    Uint8 symbols[2 * V42BIS_MAX_NODES];
    Uint16 encode_parent[V42BIS_MAX_NODES], encode_child[V42BIS_MAX_NODES];
    Uint16 encode_sibling[V42BIS_MAX_NODES], decode_parent[V42BIS_MAX_NODES];
    Uint16 decode_child[V42BIS_MAX_NODES], decode_sibling[V42BIS_MAX_NODES];
};
union modem_compression_storage {
    struct v42bis_dictionary_storage dictionary;
    struct {
        Uint16 count;
        Uint8 data[V42BIS_STORAGE_BYTES - 2];
    } fallback;
    Uint8 bytes[V42BIS_STORAGE_BYTES];
};
/* from SA2 command.h */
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
#define HALT_AFTER_TERMINAL 0
#define HALT_AFTER_LINE 1
#define HALT_NOW 2
#define HALT_END_WAIT 3
#define LINK_MODE 0x0f
/* from SA2 dce.h */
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
/* from SA2 dte_vxd.h */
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
/* from SA2 ecdcutil.h */
#define TICKS_PER_SECOND 100
#define DCE_FORMAT_FF 100
#define DCE_FORMAT_FE 101
/* from SA2 tci_ecdc.h */

/* from SA2 user.h */
#define TEST_NO_LOOPBACK 1
#define TEST_TIMED_OUT 2
#define TEST_ANSWER_DIFFERS 3
#define TEST_REASON_SHIFT 6
/* from SA2 v42.h */

/* from SA2 v42bis.h */

/* from SA2 dce_line.h */
#define DCE_FRAMES 8
#define DCE_FRAME_BYTES 280
#define DCE_FRAME_BREAKS 4
#define DCE_FRAME_BAD_CRC 0x01
#define DCE_FRAME_ABORT 0x02
#define DCE_FRAME_TOO_LONG 0x08
struct dce_frame {
    Uint8 status;
    Uint16 length;
    Uint8 data[DCE_FRAME_BYTES];
    Uint16 breaks[DCE_FRAME_BREAKS];
};
struct dce_pump_buffer {
    union {
        Uint32 word;
        Uint8 byte[4];
    } data;
    Uint16 count;
};
extern Uint8 modem_ans_org;
extern Uint8 modem_reset_90;
extern Uint8 modem_reset_91;
extern Uint8 modem_reset_95;
extern Uint8 modem_reset_94;
extern Uint8 modem_v42_lapm_established;
extern Uint8 modem_v42bis_accept;
extern Uint16 modem_v42bis_p0;
extern Uint8 *modem_v42_dce_in_pntr;
extern Uint16 modem_v42_dce_in_cntr;
extern Uint8 modem_reset_ac;
extern Uint8 modem_v42_fn;
extern Uint8 modem_v42_overflow_cnt;
extern Uint8 *modem_v42_pwork0;
extern Uint8 modem_v42_overflow_buffer[LAPM_OVERFLOW_BYTES];
extern Uint8 modem_v42_overflow_read;
extern Uint8 modem_v42_tr_full;
extern Uint8 modem_v42_destructive;
extern Uint16 modem_rr_cnt;
extern Uint8 modem_reset_a4;
extern Uint8 modem_v42_srej_condition;
extern Uint16 modem_v42_srej_buff_cntr;
extern Uint8 modem_v42_recover_with_rej;
extern Uint8 modem_v42_reject_condition;
extern Uint8 modem_v42_break_option;
extern Uint8 modem_v42_break_or_sabme_sent;
extern Uint8 modem_ois_registers[29];
extern Uint16 modem_tm_cnt;
extern Uint8 modem_v42_nsb_tx;
extern Uint8 modem_v42_vsb;
extern Uint8 modem_v42_tx_break_length;
extern Uint8 modem_v42_tx_brk;
extern Uint8 modem_v42_timer_t403_run;
extern Uint8 modem_reset_72;
extern Uint8 modem_reset_71;
extern Uint8 modem_v42_nr_rx;
extern Uint8 modem_v42_s_rej;
extern Uint16 modem_tm_cnt_temp;
extern Uint8 modem_reset_74;
extern Uint16 *modem_reset_table;
extern Uint16 modem_tm_cnt_shadow;
extern Uint8 *modem_reset_range_end;
extern Uint8 *modem_reset_range_start;
extern Uint16 *modem_reset_delta_out;
extern Uint16 modem_tm_lnt;
extern Uint8 *modem_tm_top_ptr;
extern Uint8 modem_v42_valid_tx;
extern Uint8 modem_v42_win_k_tx_used;
extern Uint8 modem_reset_a9;
extern Uint8 modem_v42_sabme_sent;
extern Uint8 modem_v42_disc_sent;
extern Uint32 modem_rate_reset_source;
extern Uint32 modem_reset_clock;
extern Uint32 modem_v42_timer_t401_max;
extern Uint8 modem_reset_a1;
extern Uint8 modem_v42_retransmission_count;
extern struct EcdcStatistics modem_ecdc_statistic_info;
extern Uint8 modem_v42_n400;
extern Uint8 modem_status_bits;
extern Uint8 modem_v42_timer_t401_run;
extern Uint8 modem_v42_srej_to_send;
extern Uint8 modem_v42_xid_rec;
extern Uint32 modem_v42_timer_t403_offset;
extern Uint8 modem_reset_73;
extern Uint8 modem_reset_a3;
extern Uint8 modem_v42_ns_rx;
extern Uint8 *modem_v42_rm_read_temp;
extern Uint16 modem_v42_rm_frame_length;
extern Uint8 modem_v42_cr_rx;
extern Uint8 modem_v42_pf_rx;
extern Uint8 modem_v42_same_nr_as_previous;
extern union lapm_receive_scratch modem_v42_pwork1;
extern Uint8 *modem_rr_write_ptr;
extern Uint8 *modem_rr_top_ptr;
extern Uint8 modem_rr_buffer[LAPM_RING_BYTES];
extern Uint8 modem_v42_win_k_rx;
extern Uint8 modem_v42_no_connect_possible;
extern Uint8 modem_v42_break_type;
extern Uint8 modem_v42_brk_sent;
extern Uint8 modem_v42_break_sequence_number_rx;
extern Uint8 modem_v42_break_handling_option_d;
extern Uint8 modem_v42_break_handling_option_s;
extern Uint8 modem_v42_break_length;
extern Uint8 modem_v42_vrb;
extern Uint8 modem_v42_nrb_tx;
extern Uint8 modem_v42_parameter_length;
extern Uint8 modem_v42_group_length;
extern Uint8 modem_v42_parameter_identifier;
extern Uint8 modem_v42_hdlc[4];
extern Uint8 modem_v42_s_rej_init;
extern Uint8 modem_v42_loopb;
extern Uint8 modem_v42_loopb_init;
extern Uint8 modem_v42_crc;
extern Uint8 modem_v42_crc_init;
extern Uint16 modem_v42_n401_rx;
extern Uint16 modem_v42_n401_rx_init;
extern Uint16 modem_v42_n401_tx;
extern Uint16 modem_v42_n401_tx_init;
extern Uint16 modem_v42_tx_max_packet_size;
extern Uint8 modem_v42_win_k_rx_init;
extern Uint8 modem_v42_win_k_tx;
extern Uint8 modem_v42_win_k_tx_init;
extern Uint16 modem_v42_test_packet_size;
extern Uint8 modem_v42_group_identifier;
extern Uint16 modem_v42bis_p0_init;
extern Uint16 modem_v42bis_p1;
extern Uint16 modem_v42bis_p1_init;
extern Uint16 modem_v42bis_p2;
extern Uint16 modem_v42bis_p2_init;
extern Uint8 modem_v42_remote_is_mma;
extern Uint8 modem_v42bis_encryption;
extern Uint8 modem_v42_key_string[KEY_BYTES];
extern Uint8 modem_v42_test_sent;
extern Uint8 modem_v42_vs_srej;
extern Uint8 modem_v42_tx_address;
extern Uint8 *modem_tm_read_temp;
extern Uint8 modem_v42_overflow_write;
extern Uint8 modem_v42_encrypt_key[KEY_BYTES];
extern Uint8 *modem_tm_write_ptr;
extern Uint8 modem_tm_buffer[LAPM_RING_BYTES];
extern Uint8 *modem_tm_shadow_ptr;
extern Uint8 *modem_rr_read_ptr;
extern Uint8 *modem_rr_shadow_ptr;
extern Uint16 modem_rr_cnt_shadow;
extern Uint16 modem_v42_retrans_array[2 * LAPM_SEQUENCE_NUMBERS];
extern Uint16 modem_comp_in_cntr_bak;
extern Uint8 *modem_v42_srej_buff_read;
extern Uint8 *modem_v42_srej_buff_topp;
extern Uint8 modem_v42_srej_buffer[LAPM_REJECT_BYTES];
extern Uint16 modem_v42_srej_frame_length;
extern Uint8 *modem_v42_srej_buff_write;
extern Uint32 modem_v42_timer_test_offset;
extern Uint8 *modem_v42_rx_break_pointer[LAPM_BREAKS];
extern Uint16 modem_v42_rx_break_lengths[LAPM_BREAKS];
#define ans_org modem_ans_org
#define tx_frame_number modem_reset_90
#define tx_code_number modem_reset_91
#define cr_tx modem_reset_95
#define pf_tx modem_reset_94
#define lapm_established modem_v42_lapm_established
#define bis_accept modem_v42bis_accept
#define p0 modem_v42bis_p0
#define dce_in_pntr modem_v42_dce_in_pntr
#define dce_in_cntr modem_v42_dce_in_cntr
#define enter_disconnect modem_reset_ac
#define fn modem_v42_fn
#define overflow_cnt modem_v42_overflow_cnt
#define pwork0 modem_v42_pwork0
#define overflow_buffer modem_v42_overflow_buffer
#define overflow_read modem_v42_overflow_read
#define tr_full modem_v42_tr_full
#define destructive modem_v42_destructive
#define RR_CNT modem_rr_cnt
#define own_busy modem_reset_a4
#define srej_condition modem_v42_srej_condition
#define srej_buff_cntr modem_v42_srej_buff_cntr
#define recover_with_rej modem_v42_recover_with_rej
#define reject_condition modem_v42_reject_condition
#define break_option modem_v42_break_option
#define break_or_sabme_sent modem_v42_break_or_sabme_sent
#define OISregisters modem_ois_registers
#define TM_CNT modem_tm_cnt
#define nsb_tx modem_v42_nsb_tx
#define vsb modem_v42_vsb
#define tx_break_length modem_v42_tx_break_length
#define tx_brk modem_v42_tx_brk
#define timer_t403_run modem_v42_timer_t403_run
#define vs modem_reset_72
#define va modem_reset_71
#define nr_rx modem_v42_nr_rx
#define s_rej modem_v42_s_rej
#define tm_cnt_temp modem_tm_cnt_temp
#define previous_va modem_reset_74
#define tm_frame_length modem_reset_table
#define tm_cnt_shadow modem_tm_cnt_shadow
#define TM_READ modem_reset_range_end
#define TM_BUFFER modem_reset_range_start
#define tm_frame_address modem_reset_delta_out
#define tm_lnt modem_tm_lnt
#define TM_TOPP modem_tm_top_ptr
#define valid_tx modem_v42_valid_tx
#define win_k_tx_used modem_v42_win_k_tx_used
#define xid_sent modem_reset_a9
#define sabme_sent modem_v42_sabme_sent
#define disc_sent modem_v42_disc_sent
#define TIM_10MS modem_rate_reset_source
#define timer_t401_offset modem_reset_clock
#define timer_t401_max modem_v42_timer_t401_max
#define timer_recovery_condition modem_reset_a1
#define retransmission_count modem_v42_retransmission_count
#define StatisticInfo modem_ecdc_statistic_info
#define n400 modem_v42_n400
#define STATUS_BITS modem_status_bits
#define timer_t401_run modem_v42_timer_t401_run
#define srej_to_send modem_v42_srej_to_send
#define xid_rec modem_v42_xid_rec
#define timer_t403_offset modem_v42_timer_t403_offset
#define vr modem_reset_73
#define remote_busy modem_reset_a3
#define ns_rx modem_v42_ns_rx
#define rm_read_temp modem_v42_rm_read_temp
#define rm_frame_length modem_v42_rm_frame_length
#define cr_rx modem_v42_cr_rx
#define pf_rx modem_v42_pf_rx
#define same_nr_as_previous modem_v42_same_nr_as_previous
#define pwork1 modem_v42_pwork1
#define RR_WRITE modem_rr_write_ptr
#define RR_TOPP modem_rr_top_ptr
#define RR_BUFFER modem_rr_buffer
#define win_k_rx modem_v42_win_k_rx
#define no_connect_possible modem_v42_no_connect_possible
#define break_type modem_v42_break_type
#define brk_sent modem_v42_brk_sent
#define break_sequence_number_rx modem_v42_break_sequence_number_rx
#define break_handling_option_d modem_v42_break_handling_option_d
#define break_handling_option_s modem_v42_break_handling_option_s
#define break_length modem_v42_break_length
#define vrb modem_v42_vrb
#define nrb_tx modem_v42_nrb_tx
#define parameter_length modem_v42_parameter_length
#define group_length modem_v42_group_length
#define parameter_identifier modem_v42_parameter_identifier
#define hdlc modem_v42_hdlc
#define s_rej_init modem_v42_s_rej_init
#define loopb modem_v42_loopb
#define loopb_init modem_v42_loopb_init
#define crc modem_v42_crc
#define crc_init modem_v42_crc_init
#define n401_rx modem_v42_n401_rx
#define n401_rx_init modem_v42_n401_rx_init
#define n401_tx modem_v42_n401_tx
#define n401_tx_init modem_v42_n401_tx_init
#define tx_max_packet_size modem_v42_tx_max_packet_size
#define win_k_rx_init modem_v42_win_k_rx_init
#define win_k_tx modem_v42_win_k_tx
#define win_k_tx_init modem_v42_win_k_tx_init
#define test_packet_size modem_v42_test_packet_size
#define group_identifier modem_v42_group_identifier
#define p0_init modem_v42bis_p0_init
#define p1 modem_v42bis_p1
#define p1_init modem_v42bis_p1_init
#define p2 modem_v42bis_p2
#define p2_init modem_v42bis_p2_init
#define remote_is_mma modem_v42_remote_is_mma
#define encryption modem_v42bis_encryption
#define key_string modem_v42_key_string
#define test_sent modem_v42_test_sent
#define vs_srej modem_v42_vs_srej
#define tx_address modem_v42_tx_address
#define tm_read_temp modem_tm_read_temp
#define overflow_write modem_v42_overflow_write
#define ENCRYPT_KEY modem_v42_encrypt_key
#define TM_WRITE modem_tm_write_ptr
#define TM_BUFFER_ARRAY modem_tm_buffer
#define tm_shadow_ptr modem_tm_shadow_ptr
#define RR_READ modem_rr_read_ptr
#define rr_shadow_ptr modem_rr_shadow_ptr
#define rr_cnt_shadow modem_rr_cnt_shadow
#define retrans_array modem_v42_retrans_array
#define comp_in_cntr_bak modem_comp_in_cntr_bak
#define srej_buff_read modem_v42_srej_buff_read
#define srej_buff_topp modem_v42_srej_buff_topp
#define srej_buffer modem_v42_srej_buffer
#define srej_frame_length modem_v42_srej_frame_length
#define srej_buff_write modem_v42_srej_buff_write
#define timer_test_offset modem_v42_timer_test_offset
#define RxBreakPointer modem_v42_rx_break_pointer
#define RxBreakLength modem_v42_rx_break_lengths
extern Uint16 modem_dte_provide_tx_buffer(Uint8 **data);
extern Uint16 modem_dce_set_tx_data(Uint8 **data);
extern Uint8 modem_dce_count_tx_frames(void);
extern Uint8 modem_dce_get_rx_data(Uint8 **data, Uint16 *length);
extern Uint8 modem_dce_tx_buffer_empty(void);
extern char modem_dte_get_rx_data(Uint8 **data, Uint16 *length);
extern char modem_dte_queue_tx_break(Uint16 length, Uint8 queued);
extern char modem_timer_expired(Uint32 deadline);
extern void modem_dte_clear_rx_buffer(void);
extern void modem_dte_clear_tx_buffer(void);
extern void modem_dte_finish_rx_data(void);
extern void modem_dte_finish_tx_data(Uint16 length);
extern void modem_cmd_clear_statistics(void);
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern void modem_configure_dce(Uint8 mode);
extern void modem_dce_discard_long_frames(void);
extern void lapm_post_rej_frame(void);
extern void lapm_post_sequence_error(void);
extern void lapm_post_test_match(void);
extern void lapm_post_test_result(Uint8 reason);
extern void modem_dce_rx_data_done(void);
extern void modem_dce_tx_data_done(Uint16 length, char unused);
extern void modem_raz(Uint16 directions, Uint16 dictionary_size, Uint16 string_limit);
extern void modem_cmd_resp_to_host(Uint8 response);
extern Uint16 modem_tci_get_dte_break(void);
extern Uint8 modem_bmr_registers[33];
#define BMRregisters modem_bmr_registers
void modem_v42_service(void);
void modem_v42_empty_rx(void);
Uint16 modem_get_ec_brk_length(void);
/* the frames LAPM tells apart, as fn and tx_frame_number hold them. the
 * information and supervisory frames come before SET_BALANCED */
enum lapm_frame {
    NO_FRAME,
    INFORMATION,
    RECEIVE_READY,
    RECEIVE_NOT_READY,
    REJECT,
    SELECTIVE_REJECT,
    SET_BALANCED,
    DISCONNECTED,
    UNNUMBERED_INFO,
    DISCONNECT,
    ACKNOWLEDGE,
    FRAME_REJECT,
    EXCHANGE_ID,
    TEST_FRAME,
    UNKNOWN_FRAME
};

/* each frame's first control octet. an unnumbered frame has one, whose P/F
 * bit, POLL_FINAL, these values leave clear. a supervisory frame has a
 * second, which holds N(R) and the P/F bit */
enum hdlc_control {
    CTL_RR = 0x01,
    CTL_UI = 0x03,
    CTL_RNR = 0x05,
    CTL_REJ = 0x09,
    CTL_SREJ = 0x0d,
    CTL_DM = 0x0f,
    CTL_DISC = 0x43,
    CTL_UA = 0x63,
    CTL_SABME = 0x6f,
    CTL_FRMR = 0x87,
    CTL_XID = 0xaf,
    CTL_TEST = 0xe3,
    POLL_FINAL = 0x10
};
#define POLL_FINAL_SHIFT 4

/* a control octet's FORMAT_BITS give its frame's format. an information
 * frame's octet has FORMAT_SUPERVISORY's bit clear */
#define FORMAT_BITS 0x03
#define FORMAT_SUPERVISORY 0x01
#define FORMAT_UNNUMBERED 0x03
#define IS_INFORMATION(control) (!((control) & FORMAT_SUPERVISORY))
#define IS_UNNUMBERED(control) (((control) & FORMAT_BITS) == FORMAT_UNNUMBERED)
/* a sequence octet holds N(S) or N(R) above its low bit. under N(S) the bit
 * is 0, and under N(R) it is the P/F bit, SEQUENCE_PF */
#define SEQUENCE_SHIFT 1
#define SEQUENCE_PF 0x01

/* an address octet. ADDRESS_EA marks the address's last octet, and
 * ADDRESS_CR tells a command from a response. the originator sets ADDRESS_CR
 * in its commands, and the answerer in its responses. modem_v42_decode_command takes
 * an address whose first octet lacks ADDRESS_EA for LONG_ADDRESS_BYTES */
#define LONG_ADDRESS_BYTES 2
#define ADDRESS_EA 0x01
#define ADDRESS_CR 0x02
#define ADDRESS_CR_SHIFT 1
#define ADDRESS(command)                                                       \
    ((((command) ^ !ans_org) << ADDRESS_CR_SHIFT) + ADDRESS_EA)

/* a break's octets in a UI frame. the first holds BREAK_MESSAGE and the
 * break's sequence bit, with BREAK_ACK in an acknowledgement. the second
 * holds the break's handling, and a third, where present, its length in
 * 10 ms ticks. BREAK_BYTES counts all three */
#define BREAK_BYTES 3
#define BREAK_MESSAGE 0x40
#define BREAK_ACK 0x20
#define BREAK_SEQUENCE_SHIFT 7
#define BREAK_DESTRUCTIVE 0x80
#define BREAK_EXPEDITED 0x40

/* a frame's address and control field. they take INFORMATION_HEADER_BYTES
 * in an information frame and UNNUMBERED_BYTES in an unnumbered one. a
 * supervisory frame has nothing past its SUPERVISORY_BYTES */
#define INFORMATION_HEADER_BYTES 3
#define SUPERVISORY_BYTES 3
#define UNNUMBERED_BYTES 2

/* the frame size and window LAPM takes for a parameter an XID leaves out, or
 * gives as 0. n401_tx and win_k_tx fall below them only where the peer's XID
 * does */
#define DEFAULT_FRAME_BYTES 128
#define DEFAULT_WINDOW 15

/* the receive ring's fill. at RING_BUSY_BYTES the receiver tells the peer it
 * is busy. below RING_READY_BYTES it says it is ready again */
#define RING_BUSY_BYTES 3840
#define RING_READY_BYTES 2048
/* LAPM holds back information frames, new or sent again, while QUEUED_FRAMES
 * or more wait at the line. once the receive ring holds RING_BACKLOG_BYTES,
 * it holds them back while any frame waits */
#define RING_BACKLOG_BYTES 384
#define QUEUED_FRAMES 4
/* the most bytes of the receive ring that modem_pass_rr_to_dte gives the host in
 * one block */
#define DTE_PASS_BYTES 128

/* the wait, in 10 ms ticks, before an XID command's sender changes to the
 * 32-bit FCS agreed */
#define CRC_CHANGE_TICKS 10

#define NEXT_SEQUENCE(value) (((value) + 1) & (LAPM_SEQUENCE_NUMBERS - 1))
/* @hack spelling: the assignments of the macros below as bare statements,
 * where do { } while (0) or a comma expression would do */
#define QUEUE_FRAME(frame, control)                                            \
    tx_frame_number = (frame);                                                 \
    tx_code_number = (control)
#define POLL_COMMAND()                                                         \
    cr_tx = 1;                                                                 \
    pf_tx = 1
#define FINAL_RESPONSE()                                                       \
    cr_tx = 0;                                                                 \
    pf_tx = 1
#define RESPONSE()                                                             \
    cr_tx = 0;                                                                 \
    pf_tx = 0
#define COMMAND()                                                              \
    cr_tx = 1;                                                                 \
    pf_tx = 0

/* set once an XID agrees on a 32-bit FCS. LAPM switches the line to it once
 * the line's transmit buffer is empty and crc_change_deadline has passed.
 * only the end that sent the XID command sets the deadline. the other end's
 * stays 0, as modem_v42_service set it */
/* @hack type: changing_crc a char, where a Uint8 would do */
extern char modem_v42_changing_crc;
extern Uint32 modem_v42_crc_change_deadline;
#define changing_crc modem_v42_changing_crc
#define crc_change_deadline modem_v42_crc_change_deadline
void modem_v42_tx_flow_control(void);
void modem_v42_rx_flow_control(void);
void modem_v42_break_control(void);
void lapm_check_received_sequence(void);
void lapm_link_manager(void);
void lapm_establishment_procedure(void);
void modem_reset_transfer_defaults(void);
void modem_v42_execute_command(void);
Uint8 modem_v42_decode_command(void);
void modem_v42_info(void);
void modem_v42_sabme(void);
void modem_v42_dm(void);
void modem_v42_ui(void);
void modem_v42_disc(void);
void modem_v42_ua(void);
void modem_v42_frmr(void);
void modem_v42_xid(void);
void modem_test(void);
void modem_unid(void);
void modem_rr(void);
void modem_rej(void);
void modem_rnr(void);
void modem_srej(void);
void modem_transmit_frame(void);
void modem_tx_information(void);
void modem_tx_supervisory(void);
void modem_tx_xid(void);
void modem_tx_test(void);
void modem_tx_unnumbered(void);
void modem_tx_ui(void);
void modem_reset_2(void);
void modem_pass_srej_buffer(void);
void modem_re_transmit_srej(void);
void modem_scrap_srej_buff(void);
void modem_store_in_srej_buff(void);
void modem_test_manager(void);
void modem_pass_rr_to_dte(void);
void modem_pass_dte_to_tm(void);
void modem_buff_rx_ec_brk(unsigned short length);

void modem_v42_service(void)
{
    if (lapm_established) {
        if (!bis_accept) {
            modem_pass_rr_to_dte();
            if (!(BMR(25) & BMR25_BREAK_PENDING)) {
                modem_pass_dte_to_tm();
            }
        } else if (!(p0 & P0_DECODER)) {
            modem_pass_rr_to_dte();
        } else if (!(p0 & P0_CODER)) {
            if (!(BMR(25) & BMR25_BREAK_PENDING)) {
                modem_pass_dte_to_tm();
            }
        }
        /* @hack spelling: changing_crc and ans_org compared with 1 and 0 here
         * and below in modem_v42_service, where their truth would do */
        if (changing_crc == 1) {
            /* @hack type: modem_dce_tx_buffer_empty's Uint8 read as a char, where the
             * Uint8 would do */
            if ((char)modem_dce_tx_buffer_empty()) {
                if (!modem_timer_expired(crc_change_deadline)) {
                    return;
                }
                changing_crc = 0;
                modem_configure_dce(DCE_HDLC32);
                modem_transmit_frame();
            } else {
                return;
            }
        }
        modem_v42_empty_rx();
        if (changing_crc == 0) {
            modem_v42_rx_flow_control();
            modem_transmit_frame();
            modem_v42_break_control();
            modem_transmit_frame();
            lapm_link_manager();
            modem_transmit_frame();
            modem_test_manager();
            modem_transmit_frame();
            modem_v42_tx_flow_control();
            tx_frame_number = INFORMATION;
            modem_transmit_frame();
        }
    } else {
        changing_crc = 0;
        crc_change_deadline = 0;
        lapm_established = 1;
        if (ans_org == 1) {
            modem_reset_transfer_defaults();
            modem_transmit_frame();
        }
    }
}

void modem_v42_empty_rx(void)
{
    /* modem_dce_get_rx_data takes a block received with an error itself. each loop
     * passes over those to the next block received whole */
    while (modem_dce_get_rx_data(&dce_in_pntr, &dce_in_cntr)) {
    }
    while (dce_in_cntr && !enter_disconnect) {
        fn = modem_v42_decode_command();
        lapm_check_received_sequence();
        modem_transmit_frame();
        modem_v42_execute_command();
        if (changing_crc == 0) {
            modem_transmit_frame();
        }
        modem_dce_rx_data_done();
        dce_in_cntr = 0;
        if (!changing_crc) {
            /* @hack spelling: an empty do while, where a while would do */
            do {
            } while (modem_dce_get_rx_data(&dce_in_pntr, &dce_in_cntr));
        }
    }
}

/* overflow_buffer keeps each frame the line had no room for as a length
 * octet and the frame */
#define OVERFLOW_LENGTH_BYTES 1

/* send the frames overflow_buffer keeps. set tr_full where frames stay there,
 * destructive is set or too many frames wait at the line. tr_full holds back
 * information frames */
void modem_v42_tx_flow_control(void)
{
    Uint8 count;
    Uint8 length;
    Uint8 frames;

    while (overflow_cnt && modem_dce_set_tx_data(&pwork0)) {
        count = overflow_buffer[overflow_read++];
        if (overflow_read >= LAPM_OVERFLOW_BYTES) {
            overflow_read = 0;
        }
        length = count;
        while (count--) {
            *pwork0++ = overflow_buffer[overflow_read++];
            if (overflow_read >= LAPM_OVERFLOW_BYTES) {
                overflow_read = 0;
            }
        }
        overflow_cnt -= length + OVERFLOW_LENGTH_BYTES;
        modem_dce_tx_data_done(length, 1);
    }
    if (overflow_cnt) {
        tr_full = 1;
    }
    if (destructive) {
        tr_full = 1;
    }
    frames = modem_dce_count_tx_frames();
    if (RR_CNT < RING_BACKLOG_BYTES) {
        if (frames >= QUEUED_FRAMES) {
            tr_full = 1;
        }
    } else if (frames >= 1) {
        tr_full = 1;
    }
}

void modem_v42_rx_flow_control(void)
{
    tx_frame_number = NO_FRAME;
    tr_full = 0;
    if (own_busy && !srej_condition) {
        if (srej_buff_cntr) {
            if (RR_CNT < RING_READY_BYTES) {
                modem_pass_srej_buffer();
            }
        } else if (RR_CNT < RING_READY_BYTES) {
            own_busy = 0;
            if (!recover_with_rej || reject_condition) {
                QUEUE_FRAME(RECEIVE_READY, CTL_RR);
            } else {
                /* @hack redundant: a jump to the next line */
                goto discard;
            discard:
                modem_scrap_srej_buff();
                reject_condition = 1;
                QUEUE_FRAME(REJECT, CTL_REJ);
            }
            COMMAND();
            recover_with_rej = 0;
        }
    }
}

/* queue the host's oldest break as a UI frame. none goes while an earlier
 * break or a SABME waits for its answer */
void modem_v42_break_control(void)
{
    break_option = 0;
    if (!break_or_sabme_sent && (BMR(25) & BMR25_BREAK_PENDING)) {
        /* a break in sequence waits for the peer to acknowledge the data
         * before it */
        /* @hack type: OISregisters read through a byte pointer to the array,
         * where OIS(1) would do */
        if ((((Uint8 *)&OISregisters)[1] & OIS1_BREAK_TYPE) ==
                OIS1_BREAK_IN_SEQUENCE &&
            TM_CNT) {
            return;
        }
        break_or_sabme_sent = 1;
        QUEUE_FRAME(UNNUMBERED_INFO, CTL_UI);
        COMMAND();
        nsb_tx = vsb;
        if (!(OIS(1) & OIS1_BREAK_IN_SEQUENCE)) {
            break_option = BREAK_EXPEDITED;
        }
        /* @hack type: the break field cast to Uint16, where the field would
         * do */
        if (!(Uint16)(OIS(1) & OIS1_BREAK_TYPE)) {
            break_option = BREAK_DESTRUCTIVE | BREAK_EXPEDITED;
        }
        /* @bug logic: a break sent without its length stays in
         * TxBreakLength. with OIS11_BREAK_LENGTH clear, the branch at
         * 0x0cafc9f0 skips modem_tci_get_dte_break, so BMR25_BREAK_PENDING stays set,
         * modem_v42_service holds the host's data back, and each acknowledgement sends the
         * break again */
        if (OIS(11) & OIS11_BREAK_LENGTH) {
            tx_break_length = modem_tci_get_dte_break();
        } else {
            tx_break_length = 0;
        }
        tx_brk = 1;
    }
}

/* any frame LAPM knows stops T403. an information or supervisory frame's
 * N(R) must lie from va to vs. va takes it unless the frame is an SREJ.
 * an N(R) outside restarts the link by SABME, unless SREJ is agreed. so does
 * an SREJ of vs, which asks for a frame not yet sent. vs_ahead and nr_ahead
 * are vs and N(R) counted on past LAPM_SEQUENCE_NUMBERS where they lie below
 * va */
void lapm_check_received_sequence(void)
{
    Uint8 first_unsent;
    Uint8 vs_ahead;
    Uint8 nr_ahead;

    if (fn > NO_FRAME && fn < UNKNOWN_FRAME) {
        timer_t403_run = 0;
        if (fn < SET_BALANCED) {
            vs_ahead = vs;
            first_unsent = vs_ahead;
            if (vs_ahead < va) {
                vs_ahead += LAPM_SEQUENCE_NUMBERS;
            }
            if (nr_rx >= va) {
                nr_ahead = nr_rx;
            } else {
                nr_ahead = nr_rx + LAPM_SEQUENCE_NUMBERS;
            }
            if (nr_ahead <= vs_ahead && nr_ahead >= va) {
                if (fn != SELECTIVE_REJECT) {
                    va = nr_rx;
                } else if (nr_rx == first_unsent) {
                    lapm_establishment_procedure();
                    BMR(23) |= BMR23_LINK_ERROR;
                    lapm_post_sequence_error();
                }
            } else if (!s_rej) {
                lapm_establishment_procedure();
                BMR(23) |= BMR23_LINK_ERROR;
                lapm_post_sequence_error();
            }
        }
    }
}

void lapm_link_manager(void)
{
    Uint8 vs_ahead;
    /* @hack redundant: stores to tm_cnt_temp and the frame to send that never
     * run */
    if (0) {
        tm_cnt_temp = 0;
        QUEUE_FRAME(RECEIVE_READY, CTL_RR);
    }
    /* the frames the peer has acknowledged since the last pass leave the
     * transmit ring */
    while (previous_va != va) {
        tm_cnt_temp -= tm_frame_length[previous_va];
        TM_CNT -= tm_frame_length[previous_va];
        tm_cnt_shadow -= tm_frame_length[previous_va];
        TM_READ = TM_BUFFER + tm_frame_address[previous_va];
        TM_READ += tm_frame_length[previous_va];
        if (TM_READ > TM_TOPP) {
            /* @hack spelling: TM_READ stepped back inside the expression that
             * sets it, where TM_READ - 1 - TM_TOPP + TM_BUFFER would do */
            /* NOLINTNEXTLINE(clang-diagnostic-unsequenced) */
            TM_READ = (TM_READ -= 1) - TM_TOPP + TM_BUFFER;
        }
        tm_frame_length[previous_va] = 0;
        previous_va = NEXT_SEQUENCE(previous_va);
    }
    valid_tx = 0;
    vs_ahead = vs;
    if (vs_ahead < va) {
        vs_ahead += LAPM_SEQUENCE_NUMBERS;
    }
    if (vs_ahead - va < win_k_tx_used) {
        valid_tx = 1;
    }
    if (xid_sent || sabme_sent || disc_sent) {
        if (TIM_10MS - timer_t401_offset > timer_t401_max) {
            timer_t401_offset = TIM_10MS;
            if (!timer_recovery_condition) {
                timer_recovery_condition = 1;
                retransmission_count = 0;
            } else {
                retransmission_count++;
                StatisticInfo.timeouts++;
            }
            if (n400 && retransmission_count >= n400) {
                BMR(27) |= BMR27_LINK_DOWN;
                STATUS_BITS |= STATUS_LAPM_FAILED;
                StatisticInfo.link_end = LINK_END_NO_ANSWER;
            } else {
                if (xid_sent) {
                    QUEUE_FRAME(EXCHANGE_ID, CTL_XID);
                    POLL_COMMAND();
                }
                if (sabme_sent) {
                    QUEUE_FRAME(SET_BALANCED, CTL_SABME | POLL_FINAL);
                    POLL_COMMAND();
                }
                if (disc_sent) {
                    QUEUE_FRAME(DISCONNECT, CTL_DISC);
                    POLL_COMMAND();
                }
            }
        }
    } else {
        if (timer_t401_run) {
            timer_t403_run = 0;
            if (TIM_10MS - timer_t401_offset > timer_t401_max) {
                if (!timer_recovery_condition) {
                    srej_to_send = 0;
                    timer_recovery_condition = 1;
                    retransmission_count = 0;
                } else {
                    retransmission_count++;
                    StatisticInfo.timeouts++;
                }
                if (n400 && retransmission_count >= n400) {
                    lapm_establishment_procedure();
                    BMR(23) |= BMR23_LINK_ERROR;
                    lapm_post_sequence_error();
                } else {
                    timer_t401_offset = TIM_10MS;
                    if (!own_busy) {
                        goto ready;
                    }
                    goto busy;
                    /* @hack redundant: a POLL_COMMAND that never runs */
                    POLL_COMMAND();
                }
            }
        } else if (xid_rec) {
            if (!timer_t403_run) {
                timer_t403_run = 1;
                timer_t403_offset = TIM_10MS;
            } else if (TIM_10MS - timer_t403_offset > timer_t401_max) {
                timer_t403_run = 0;
                srej_to_send = 0;
                retransmission_count = 0;
                timer_recovery_condition = 1;
                timer_t401_offset = TIM_10MS;
                timer_t401_run = 1;
                if (!own_busy) {
                ready:
                    QUEUE_FRAME(RECEIVE_READY, CTL_RR);
                } else {
                busy:
                    /* @hack redundant: a jump to the next line */
                    goto busy_step;
                busy_step:
                    QUEUE_FRAME(RECEIVE_NOT_READY, CTL_RNR);
                }
                POLL_COMMAND();
            }
        }
        if (STATUS_BITS & STATUS_HANGUP) {
            QUEUE_FRAME(DISCONNECT, CTL_DISC);
            POLL_COMMAND();
            timer_recovery_condition = 0;
            timer_t401_offset = TIM_10MS;
        }
    }
    /* @hack redundant: stores to the timers that never run */
    if (0) {
        timer_recovery_condition = 1;
        timer_recovery_condition = 1;
        timer_recovery_condition = 1;
        timer_recovery_condition = 1;
        TIM_10MS = 1;
        TIM_10MS = 1;
        timer_t401_offset = 1;
        timer_t401_offset = 1;
    }
}

void lapm_establishment_procedure(void)
{
    if (!break_or_sabme_sent) {
        QUEUE_FRAME(SET_BALANCED, CTL_SABME | POLL_FINAL);
        POLL_COMMAND();
        timer_recovery_condition = 0;
        timer_t401_offset = TIM_10MS;
        destructive = 1;
        break_or_sabme_sent = 1;
    }
}

void modem_reset_transfer_defaults(void)
{
    Uint16 i;

    enter_disconnect = 0;
    vs = 0;
    va = 0;
    vr = 0;
    previous_va = 0;
    remote_busy = 0;
    own_busy = 0;
    tm_frame_address[0] = TM_READ - TM_BUFFER;
    /* @hack spelling: i <= LAPM_SEQUENCE_NUMBERS - 1, where
     * i < LAPM_SEQUENCE_NUMBERS would do */
    for (i = 0; i <= LAPM_SEQUENCE_NUMBERS - 1; i++) {
        tm_frame_length[i] = 0;
    }
    QUEUE_FRAME(EXCHANGE_ID, CTL_XID);
    POLL_COMMAND();
    xid_sent = 1;
    timer_recovery_condition = 0;
    timer_t401_offset = TIM_10MS;
}

void modem_v42_execute_command(void)
{
    switch (fn) {
    case NO_FRAME:
        break;
    case INFORMATION:
        modem_v42_info();
        break;
    case RECEIVE_READY:
        modem_rr();
        break;
    case RECEIVE_NOT_READY:
        modem_rnr();
        break;
    case REJECT:
        modem_rej();
        break;
    case SELECTIVE_REJECT:
        modem_srej();
        break;
    case SET_BALANCED:
        modem_v42_sabme();
        break;
    case DISCONNECTED:
        modem_v42_dm();
        break;
    case UNNUMBERED_INFO:
        modem_v42_ui();
        break;
    case DISCONNECT:
        modem_v42_disc();
        break;
    case ACKNOWLEDGE:
        modem_v42_ua();
        break;
    case FRAME_REJECT:
        modem_v42_frmr();
        break;
    case EXCHANGE_ID:
        modem_v42_xid();
        break;
    case TEST_FRAME:
        modem_test();
        break;
    default:
        modem_unid();
        break;
    }
}

/* the lapm_frame of the frame at dce_in_pntr. until an XID has come, every
 * other frame is an UNKNOWN_FRAME. cr_rx is set to 1 for a command, and pf_rx
 * to the P/F bit. an information frame sets ns_rx. it and a supervisory frame
 * set nr_rx, and same_nr_as_previous where nr_rx stays as it was.
 * rm_read_temp is left past the control field. rm_frame_length counts an
 * information frame's information, and any other frame from its first
 * control octet on */
Uint8 modem_v42_decode_command(void)
{
    Uint8 control;
    Uint8 sequence;

    pf_tx = 0;
    if (dce_in_cntr) {
        ns_rx = 0;
        rm_read_temp = dce_in_pntr;
        rm_frame_length = dce_in_cntr;
        /* @hack spelling: ADDRESS_CR's bit tested > 1, where != 0 would do */
        cr_rx = (*rm_read_temp & ADDRESS_CR) > 1;
        cr_rx ^= ans_org;
        if (*rm_read_temp & ADDRESS_EA) {
            rm_read_temp++;
            rm_frame_length--;
        } else {
            rm_read_temp += LONG_ADDRESS_BYTES;
            rm_frame_length -= LONG_ADDRESS_BYTES;
        }
        control = *rm_read_temp++;
        if (!xid_rec) {
            if (control != CTL_XID && control != (CTL_XID | POLL_FINAL)) {
                return UNKNOWN_FRAME;
            }
        }
        /* @hack redundant: a jump to the next line */
        goto frame_kind;
    frame_kind:
        if (IS_INFORMATION(control)) {
            sequence = *rm_read_temp++;
            rm_frame_length -= 2;
            ns_rx = control >> SEQUENCE_SHIFT;
            pf_rx = sequence & SEQUENCE_PF;
            if (nr_rx != (sequence >> SEQUENCE_SHIFT)) {
                same_nr_as_previous = 0;
                nr_rx = sequence >> SEQUENCE_SHIFT;
            } else {
                same_nr_as_previous = 1;
            }
            return INFORMATION;
        } else if (IS_UNNUMBERED(control)) {
            pf_rx = control & POLL_FINAL;
            pf_rx >>= POLL_FINAL_SHIFT;
            control &= ~POLL_FINAL;
            switch (control) {
            case CTL_SABME:
                return SET_BALANCED;
            case CTL_DM:
                return DISCONNECTED;
            case CTL_UI:
                return UNNUMBERED_INFO;
            case CTL_DISC:
                return DISCONNECT;
            case CTL_UA:
                return ACKNOWLEDGE;
            case CTL_FRMR:
                return FRAME_REJECT;
            case CTL_XID:
                return EXCHANGE_ID;
            case CTL_TEST:
                return TEST_FRAME;
            }
        } else {
            sequence = *rm_read_temp++;
            pf_rx = sequence & SEQUENCE_PF;
            if (nr_rx != (sequence >> SEQUENCE_SHIFT)) {
                nr_rx = sequence >> SEQUENCE_SHIFT;
                same_nr_as_previous = 0;
            } else {
                same_nr_as_previous = 1;
            }
            if (control == CTL_SREJ) {
                return SELECTIVE_REJECT;
            } else if (control == CTL_RNR) {
                return RECEIVE_NOT_READY;
            } else if (control == CTL_REJ) {
                return REJECT;
            } else if (control == CTL_RR) {
                return RECEIVE_READY;
            }
        }
        return UNKNOWN_FRAME;
    }
    return NO_FRAME;
}

void modem_v42_info(void)
{
    Uint8 ns_ahead;
    Uint16 i;

    if (destructive) {
        recover_with_rej = 0;
        return;
    }
    if (!own_busy) {
        if (ns_rx == vr) {
            StatisticInfo.frames_received++;
            vr = NEXT_SEQUENCE(vr);
            reject_condition = 0;
            pwork1.data = RR_WRITE;
            for (i = 1; i <= rm_frame_length; i++) {
                *pwork1.data++ = *rm_read_temp++;
                RR_CNT++;
                if (pwork1.data > RR_TOPP) {
                    pwork1.data = RR_BUFFER;
                }
            }
            /* @hack redundant: a store to RR_CNT that never runs */
            if (0) {
                RR_CNT = i + StatisticInfo.frames_received;
            }
            RR_WRITE = pwork1.data;
            if (RR_CNT < RING_BUSY_BYTES) {
                if (!srej_condition) {
                    if (pf_rx) {
                        QUEUE_FRAME(RECEIVE_READY, CTL_RR);
                        FINAL_RESPONSE();
                    } else if (tm_cnt_temp == TM_CNT || remote_busy) {
                        QUEUE_FRAME(RECEIVE_READY, CTL_RR);
                        RESPONSE();
                    }
                } else {
                    srej_condition = 0;
                    modem_pass_srej_buffer();
                }
            } else {
                srej_condition = 0;
                own_busy = 1;
                if (pf_rx) {
                    QUEUE_FRAME(RECEIVE_NOT_READY, CTL_RNR);
                    FINAL_RESPONSE();
                } else {
                    QUEUE_FRAME(RECEIVE_NOT_READY, CTL_RNR);
                    RESPONSE();
                }
            }
        } else {
            ns_ahead = ns_rx;
            if (ns_ahead < vr) {
                ns_ahead += LAPM_SEQUENCE_NUMBERS;
            }
            if (ns_ahead - vr >= win_k_rx) {
                return;
            }
            lapm_post_sequence_error();
            BMR(23) |= BMR23_LINK_ERROR;
            if (!s_rej) {
                rm_frame_length = 0;
                if (pf_rx) {
                    if (!reject_condition) {
                        reject_condition = 1;
                        QUEUE_FRAME(REJECT, CTL_REJ);
                        FINAL_RESPONSE();
                    } else {
                        QUEUE_FRAME(RECEIVE_READY, CTL_RR);
                        FINAL_RESPONSE();
                    }
                } else if (!reject_condition) {
                    StatisticInfo.rejects_sent++;
                    reject_condition = 1;
                    QUEUE_FRAME(REJECT, CTL_REJ);
                    COMMAND();
                }
            } else if (!reject_condition) {
                if (!srej_buff_cntr) {
                    StatisticInfo.rejects_sent++;
                    srej_condition = 1;
                    QUEUE_FRAME(SELECTIVE_REJECT, CTL_SREJ);
                    COMMAND();
                }
                modem_store_in_srej_buff();
            } else {
                rm_frame_length = 0;
                if (pf_rx) {
                    QUEUE_FRAME(RECEIVE_READY, CTL_RR);
                    FINAL_RESPONSE();
                }
            }
        }
    } else {
        if (!s_rej) {
            recover_with_rej = 1;
        } else {
            recover_with_rej = 0;
            modem_store_in_srej_buff();
        }
        if (pf_rx) {
            QUEUE_FRAME(RECEIVE_NOT_READY, CTL_RNR);
            FINAL_RESPONSE();
        }
    }
    if (!remote_busy && !same_nr_as_previous) {
        timer_t401_run = 0;
        timer_recovery_condition = 0;
        if (va != vs) {
            timer_t401_run = 1;
            timer_t401_offset = TIM_10MS;
        }
    }
}

void modem_v42_sabme(void)
{
    tx_frame_number = ACKNOWLEDGE;
    tx_code_number = CTL_UA;
    pf_tx = pf_rx;
    cr_tx = 0;
    modem_reset_2();
    remote_busy = 0;
    BMR(27) |= BMR27_LINK_UP;
}

void modem_v42_dm(void)
{
    if (sabme_sent && !cr_rx) {
        if (pf_rx) {
            enter_disconnect = 1;
            no_connect_possible = 1;
            BMR(27) |= BMR27_LINK_DOWN;
            sabme_sent = 0;
        }
    }
    if (disc_sent && !cr_rx) {
        if (pf_rx) {
            enter_disconnect = 1;
            BMR(27) |= BMR27_LINK_DOWN;
            disc_sent = 0;
        }
    } else if (!pf_rx) {
        lapm_establishment_procedure();
    }
}

void modem_v42_ui(void)
{
    if ((*rm_read_temp & BREAK_ACK) == BREAK_ACK) {
        break_type = 0;
        brk_sent = 0;
    } else {
        break_type = 1;
    }
    break_sequence_number_rx =
        (*rm_read_temp++ & (1 << BREAK_SEQUENCE_SHIFT)) >> BREAK_SEQUENCE_SHIFT;
    if (break_type == 1) {
        break_handling_option_d = *rm_read_temp & BREAK_DESTRUCTIVE;
        break_handling_option_s = *rm_read_temp++ & BREAK_EXPEDITED;
        /* @bug logic: a break with no length octet takes the octet past the
         * frame for its length. one with a length octet takes the default
         * length instead. the modem_test at 0x0cafd594 compares BREAK_BYTES with
         * rm_frame_length, which counts the control octet too */
        if (rm_frame_length == BREAK_BYTES) {
            break_length = *rm_read_temp++;
        } else {
            break_length = OIS(OIS_BREAK_LENGTH);
        }
        if (break_sequence_number_rx == vrb) {
            vrb ^= 1;
            if (break_handling_option_d) {
                destructive = 1;
                modem_reset_2();
                destructive = 0;
            }
            modem_cmd_resp_to_host(ECDC_RESPONSE_DCE_BREAK);
            if (break_handling_option_s) {
                modem_dte_queue_tx_break(break_length, 0);
            } else {
                modem_buff_rx_ec_brk(break_length);
            }
        }
        pf_tx = pf_rx;
        QUEUE_FRAME(UNNUMBERED_INFO, CTL_UI);
        cr_tx = 0;
        nrb_tx = vrb;
        tx_brk = 0;
    } else if (break_sequence_number_rx == (vsb ^ 1)) {
        vsb ^= 1;
        rm_read_temp = rm_read_temp + (rm_frame_length - 2);
        break_or_sabme_sent = 0;
        if (destructive) {
            modem_reset_2();
            destructive = 0;
        }
    }
}

void modem_v42_disc(void)
{
    pf_tx = pf_rx;
    tx_code_number = CTL_UA;
    tx_frame_number = ACKNOWLEDGE;
    cr_tx = 0;
    enter_disconnect = 1;
    BMR(27) |= BMR27_LINK_DOWN;
    StatisticInfo.link_end = LINK_END_DISCONNECT;
}

void modem_v42_ua(void)
{
    BMR(27) |= BMR27_LINK_UP;
    if (break_or_sabme_sent) {
        break_or_sabme_sent = 0;
        destructive = 1;
        modem_reset_2();
        destructive = 0;
    }
    if (disc_sent && !cr_rx) {
        if (pf_rx) {
            enter_disconnect = 1;
            BMR(27) |= BMR27_LINK_DOWN;
            disc_sent = 0;
        }
    }
    if (sabme_sent && !cr_rx) {
        if (pf_rx) {
            sabme_sent = 0;
            modem_reset_2();
        }
    }
}

void modem_v42_frmr(void)
{
    tx_code_number = CTL_SABME | POLL_FINAL;
    tx_frame_number = SET_BALANCED;
    cr_tx = 1;
    pf_tx = 0;
}

/* an XID's format identifier, and the identifiers of its groups. the
 * negotiation group comes first, and each other group is optional. the
 * address, the control octet and the format identifier make
 * XID_HEADER_BYTES. a group starts with its identifier and two octets of
 * length, high first */
#define XID_FORMAT 0x82
#define XID_NEGOTIATION 0x80
#define XID_V42BIS_GROUP 0xf0
#define XID_PRIVATE_GROUP 0xff
#define XID_HEADER_BYTES 3
#define XID_GROUP_HEADER_BYTES 3
/* a parameter's octets: its identifier, its length, and bytes of value */
#define XID_PARAMETER_BYTES(bytes) (2 + (bytes))
/* the negotiation group's parameters, and the bytes of value each takes.
 * XID_NEGOTIATION_BYTES is the group's length as this end sends it. its HDLC
 * options are HDLC_OFFER_0 with s_rej, HDLC_OFFER_1 with loopb, and crc. an
 * XID gives a frame size in bits, and n401 holds it in octets, SIZE_SHIFT
 * bits down */
enum xid_parameter {
    XID_HDLC_OPTIONS = 3,
    XID_TRANSMIT_BITS = 5,
    XID_RECEIVE_BITS = 6,
    XID_TRANSMIT_WINDOW = 7,
    XID_RECEIVE_WINDOW = 8
};
#define XID_HDLC_BYTES 3
#define XID_SIZE_BYTES 2
#define XID_WINDOW_BYTES 1
#define XID_NEGOTIATION_BYTES                                                  \
    (XID_PARAMETER_BYTES(XID_HDLC_BYTES) +                                     \
     (2 * XID_PARAMETER_BYTES(XID_SIZE_BYTES)) +                               \
     (2 * XID_PARAMETER_BYTES(XID_WINDOW_BYTES)))
#define HDLC_OFFER_0 0x8a
#define HDLC_OFFER_1 0x89
#define SIZE_SHIFT 3
/* the V.42bis group's parameters, and the bytes of value each takes: the
 * name V42, then P0 to P2 */
enum xid_compression_parameter {
    XID_COMPRESSION_NAME,
    XID_DIRECTIONS,
    XID_DICTIONARY_SIZE,
    XID_STRING_LENGTH
};
#define XID_NAME_BYTES 3
#define XID_DIRECTIONS_BYTES 1
#define XID_DICTIONARY_BYTES 2
#define XID_STRING_BYTES 1
#define XID_V42BIS_BYTES                                                       \
    (XID_PARAMETER_BYTES(XID_NAME_BYTES) +                                     \
     XID_PARAMETER_BYTES(XID_DIRECTIONS_BYTES) +                               \
     XID_PARAMETER_BYTES(XID_DICTIONARY_BYTES) +                               \
     XID_PARAMETER_BYTES(XID_STRING_BYTES))
/* the private group's parameters, and the bytes of value each takes. an MMA
 * from the peer sets remote_is_mma. MIX offers encryption. its value is the
 * name MIX and then the originator's end of key_string, from KEY_CLOCK on */
enum xid_private_parameter { XID_MMA = 1, XID_MIX };
#define XID_MMA_BYTES 3
#define XID_MIX_BYTES 5
#define KEY_CLOCK 6
/* an XID gives P0 from the originator's side. OTHER_SIDE swaps P0_CODER and
 * P0_DECODER for the answerer's */
#define OTHER_SIDE(bits)                                                       \
    ((((bits) << 1) & (P0_CODER | P0_DECODER)) + ((bits) >> 1))

/* the image checks no length against the frame. it steps over a parameter
 * only by the octets it reads, none for one it doesn't know */
#define REQUIRE_XID(condition)
#define XID_OPTIONAL(bytes, modem_test) (modem_test)
#define XID_SET_NEXT()
#define XID_ADVANCE()

/* take an XID: its negotiation group, then any V.42bis or private group. a
 * command gets the XID response, and a response gets a SABME */
void modem_v42_xid(void)
{
    Uint8 used;
    Uint8 i;
    Uint8 saw_hdlc;
    Uint8 saw_rx_size;
    Uint8 saw_tx_size;
    Uint8 saw_rx_window;
    Uint8 saw_tx_window;
    Uint8 peer_mode;
    Uint16 high;
    Uint8 *option;

    xid_sent = 0;
    xid_rec = 1;
    /* pwork0 skips the format identifier, the group's identifier and the
     * high octet of its length. modem_v42_xid keeps only the low octet */
    pwork0 = rm_read_temp + 3;
    group_length = *pwork0++;
    used = 1;
    saw_hdlc = 0;
    saw_rx_size = 0;
    saw_tx_size = 0;
    saw_rx_window = 0;
    saw_tx_window = 0;
    /* @hack redundant: stores to tm_lnt and RR_CNT that never run */
    if (0) {
        tm_lnt = 52;
        RR_CNT = 52;
    }
    /* @hack redundant: stores to saw_rx_size, saw_tx_size, saw_rx_window and
     * saw_tx_window that never run */
    if (0) {
        saw_rx_size = 99;
        saw_tx_size = 98;
        saw_rx_window = 97;
        saw_tx_window = 96;
    }
    /* @hack redundant: second stores to saw_rx_size and saw_tx_size that
     * never run */
    if (0) {
        saw_rx_size = 95;
        saw_tx_size = 94;
    }
    /* @bug memory: the loop at 0x0cafdae8 reads on past the frame without
     * end for a group_length of 255. used, a Uint8, can't pass 255 */
    while (used <= group_length) {
        REQUIRE_XID(group_end - pwork0 >= 2)
        parameter_identifier = *pwork0++;
        parameter_length = *pwork0++;
        used += parameter_length + 2;
        REQUIRE_XID(group_end - pwork0 >= parameter_length)
        XID_SET_NEXT();
        if (parameter_identifier == XID_HDLC_OPTIONS) {
            saw_hdlc = 1;
            i = 0;
            option = hdlc;
            REQUIRE_XID(parameter_length <= sizeof(hdlc))
            /* @bug memory: the copy writes past hdlc's 4 octets for a longer
             * HDLC options parameter. the store at 0x0cafd8e4 takes
             * parameter_length octets without a bound */
            while (i < parameter_length) {
                *option = *pwork0++;
                i++;
                option++;
            }
            /* @hack type: hdlc read through a byte pointer to the array, here
             * and in the two reads below, where hdlc[0] to hdlc[2] would do */
            s_rej = ((Uint8 *)&hdlc)[0] & HDLC_SREJ;
            if (s_rej) {
                s_rej = s_rej_init;
            }
            loopb = ((Uint8 *)&hdlc)[1] & HDLC_TEST;
            if (loopb) {
                loopb = loopb_init;
            }
            /* @hack spelling: the octet && 1, where != 0 would do */
            crc = ((Uint8 *)&hdlc)[2] && 1;
            if (crc) {
                crc = crc_init;
            }
            /* @hack redundant: a store to crc_init that never runs */
            if (0) {
                crc_init = crc_init ? 1 : 0;
            }
        } else if (parameter_identifier == XID_TRANSMIT_BITS) {
            REQUIRE_XID(parameter_length == XID_SIZE_BYTES)
            saw_rx_size = 1;
            high = *pwork0++;
            high <<= 8;
            n401_rx = *pwork0++;
            n401_rx |= high;
            n401_rx >>= SIZE_SHIFT;
            if (!n401_rx) {
                n401_rx = DEFAULT_FRAME_BYTES;
            }
            if (n401_rx_init < n401_rx) {
                n401_rx = n401_rx_init;
            }
        } else if (parameter_identifier == XID_RECEIVE_BITS) {
            REQUIRE_XID(parameter_length == XID_SIZE_BYTES)
            saw_tx_size = 1;
            high = *pwork0++;
            high <<= 8;
            n401_tx = *pwork0++;
            n401_tx |= high;
            n401_tx >>= SIZE_SHIFT;
            if (!n401_tx) {
                n401_tx = DEFAULT_FRAME_BYTES;
            }
            if (n401_tx_init > n401_tx) {
                tx_max_packet_size = n401_tx + INFORMATION_HEADER_BYTES;
            } else {
                tx_max_packet_size = n401_tx_init + INFORMATION_HEADER_BYTES;
                if (n401_tx_init < DEFAULT_FRAME_BYTES) {
                    if (n401_tx > DEFAULT_FRAME_BYTES) {
                        n401_tx = DEFAULT_FRAME_BYTES;
                    }
                } else {
                    n401_tx = n401_tx_init;
                }
            }
        } else if (parameter_identifier == XID_TRANSMIT_WINDOW) {
            REQUIRE_XID(parameter_length == XID_WINDOW_BYTES)
            saw_rx_window = 1;
            win_k_rx = *pwork0++;
            if (win_k_rx == 0) {
                win_k_rx = DEFAULT_WINDOW;
            }
            if (win_k_rx_init < win_k_rx) {
                win_k_rx = win_k_rx_init;
            }
        } else if (parameter_identifier == XID_RECEIVE_WINDOW) {
            REQUIRE_XID(parameter_length == XID_WINDOW_BYTES)
            saw_tx_window = 1;
            win_k_tx = *pwork0++;
            if (!win_k_tx) {
                win_k_tx = DEFAULT_WINDOW;
            }
            if (win_k_tx_init > win_k_tx) {
                win_k_tx_used = win_k_tx;
            } else {
                win_k_tx_used = win_k_tx_init;
                if (win_k_tx_init < DEFAULT_WINDOW) {
                    if (win_k_tx > DEFAULT_WINDOW) {
                        win_k_tx = DEFAULT_WINDOW;
                    }
                } else {
                    win_k_tx = win_k_tx_init;
                }
            }
        }
        XID_ADVANCE();
    }
    if (!saw_hdlc) {
        s_rej = 0;
        crc = 0;
        loopb = 0;
    }
    if (!saw_rx_size) {
        n401_rx = DEFAULT_FRAME_BYTES;
    }
    if (!saw_tx_size) {
        n401_tx = DEFAULT_FRAME_BYTES;
        if (n401_tx_init > DEFAULT_FRAME_BYTES) {
            tx_max_packet_size = n401_tx + INFORMATION_HEADER_BYTES;
        } else {
            tx_max_packet_size = n401_tx_init + INFORMATION_HEADER_BYTES;
        }
    }
    if (!saw_rx_window) {
        win_k_rx = DEFAULT_WINDOW;
    }
    if (!saw_tx_window) {
        win_k_tx = DEFAULT_WINDOW;
        if (win_k_tx_init > DEFAULT_WINDOW) {
            win_k_tx_used = win_k_tx;
        } else {
            win_k_tx_used = win_k_tx_init;
            /* @hack redundant: a store to TM_CNT that never runs */
            if (0) {
                TM_CNT = 128;
            }
        }
    }
    if (n401_tx > n401_rx) {
        test_packet_size = n401_rx;
    } else {
        test_packet_size = n401_tx;
    }
    if (*pwork0 == XID_V42BIS_GROUP && rm_frame_length > 35) {
        /* @hack redundant: a store to cr_rx that never runs */
        if (0) {
            cr_rx = 0;
        }
        group_identifier = *pwork0++;
        /* as for the negotiation group, modem_v42_xid keeps only the low octet of the
         * group's length */
        group_length = *pwork0++;
        group_length = *pwork0++;
        used = 1;
        /* @bug memory: the loop at 0x0cafdce0 reads on past the group where a
         * parameter takes used past 255. used, a Uint8, then wraps to a small
         * count */
        while (used < group_length) {
            REQUIRE_XID(group_end - pwork0 >= 2)
            parameter_identifier = *pwork0++;
            parameter_length = *pwork0++;
            used += parameter_length + 2;
            REQUIRE_XID(group_end - pwork0 >= parameter_length)
            XID_SET_NEXT();
            if (parameter_identifier == XID_COMPRESSION_NAME) {
                /* @bug arithmetic: the loop at 0x0cafdc2c never ends for a
                 * name parameter_length of 255. i, a Uint8, wraps before it
                 * can pass 255 */
                for (i = 1; i <= parameter_length; i++) {
                    pwork0++;
                }
            } else if (parameter_identifier == XID_DIRECTIONS) {
                REQUIRE_XID(parameter_length == XID_DIRECTIONS_BYTES)
                peer_mode = *pwork0++;
                if (ans_org) {
                    p0 = peer_mode & p0_init;
                } else {
                    p0 = OTHER_SIDE(peer_mode) & p0_init;
                }
            } else if (parameter_identifier == XID_DICTIONARY_SIZE) {
                REQUIRE_XID(parameter_length == XID_DICTIONARY_BYTES)
                p1 = *pwork0++ << 8;
                p1 = p1 | *pwork0++;
                if (p1_init < p1) {
                    p1 = p1_init;
                }
            } else if (parameter_identifier == XID_STRING_LENGTH) {
                REQUIRE_XID(parameter_length == XID_STRING_BYTES)
                p2 = *pwork0++;
                if (p2_init < p2) {
                    p2 = p2_init;
                }
            }
            XID_ADVANCE();
        }
        if ((OIS(2) & OIS2_V42BIS) && p0) {
            bis_accept = 1;
            if (p0 > 0 && p0 < (P0_CODER | P0_DECODER)) {
                BMR(29) |= BMR29_ONE_WAY;
                if (ans_org) {
                    if (p0 & P0_CODER) {
                        BMR(29) |= BMR29_FROM_ORIGINATOR;
                    } else {
                        BMR(29) &= ~BMR29_FROM_ORIGINATOR;
                    }
                } else {
                    if (p0 & P0_DECODER) {
                        BMR(29) |= BMR29_FROM_ORIGINATOR;
                    } else {
                        BMR(29) &= ~BMR29_FROM_ORIGINATOR;
                    }
                }
            } else {
                BMR(29) &= ~BMR29_ONE_WAY;
            }
            BMR(27) |= BMR27_V42BIS;
            BMR(29) |= BMR29_COMPRESSION;
            modem_raz(p0, p1, p2);
        }
    }
    remote_is_mma = 0;
    encryption = 0;
    /* @bug logic: a group of any identifier passes for the private group
     * where its low octet of length is nonzero. the identifier's modem_test guards
     * only the high octet's, and the branch at 0x0cafdda2 takes any other
     * group to the low octet's modem_test at 0x0cafddac */
    if (XID_OPTIONAL(XID_GROUP_HEADER_BYTES,
                     (*pwork0 == XID_PRIVATE_GROUP && pwork0[1]) ||
                         pwork0[2])) {
        pwork0 += XID_GROUP_HEADER_BYTES;
        if (XID_OPTIONAL(XID_PARAMETER_BYTES(XID_MMA_BYTES),
                         pwork0[0] == XID_MMA && pwork0[1] == XID_MMA_BYTES &&
                             pwork0[2] == 'M' && pwork0[3] == 'M' &&
                             pwork0[4] == 'A')) {
            remote_is_mma = 1;
            pwork0 += XID_PARAMETER_BYTES(XID_MMA_BYTES);
        }
        if (XID_OPTIONAL(XID_PARAMETER_BYTES(XID_MIX_BYTES),
                         pwork0[0] == XID_MIX && pwork0[1] == XID_MIX_BYTES &&
                             pwork0[2] == 'M' && pwork0[3] == 'I' &&
                             pwork0[4] == 'X')) {
            if (OIS(11) & OIS11_ENCRYPTION) {
                encryption = 1;
            }
            if (!ans_org) {
                key_string[KEY_CLOCK] = pwork0[5];
                key_string[KEY_CLOCK + 1] = pwork0[6];
            }
            pwork0 += XID_PARAMETER_BYTES(XID_MIX_BYTES);
        }
    }
    /* @bug arithmetic: the loop at 0x0cafde84 never ends for an
     * rm_frame_length of 255 or more. i, a Uint8, wraps before it can pass
     * it */
    /* NOLINTNEXTLINE(bugprone-too-small-loop-variable) */
    for (i = 2; i <= rm_frame_length; i++) {
        rm_read_temp++;
    }
    if (cr_rx) {
        QUEUE_FRAME(EXCHANGE_ID, CTL_XID);
        FINAL_RESPONSE();
    } else {
        if (crc) {
            changing_crc = 1;
            modem_setup_timer(&crc_change_deadline, CRC_CHANGE_TICKS);
        }
        QUEUE_FRAME(SET_BALANCED, CTL_SABME | POLL_FINAL);
        POLL_COMMAND();
        timer_recovery_condition = 0;
        timer_t401_offset = TIM_10MS;
        break_or_sabme_sent = 1;
    }
}

void modem_test(void)
{
    Uint8 expected;
    Uint16 i;

    if (loopb) {
        if (test_sent) {
            test_sent = 0;
            expected = 1;
            pwork0 = rm_read_temp;
            i = 1;
            while (i++ < rm_frame_length && expected++ == *pwork0++) {
            }
            i--;
            /* @hack type: i - 1 cast to Uint16, where its int would do for an
             * i of 1 or more */
            if ((Uint16)(i - 1) == test_packet_size &&
                --expected == *--pwork0) {
                lapm_post_test_match();
            } else {
                lapm_post_test_result(TEST_ANSWER_DIFFERS);
            }
        } else if (cr_rx == 1) {
            QUEUE_FRAME(TEST_FRAME, CTL_TEST);
        }
    }
}

void modem_unid(void)
{
}

#define ANSWER_POLL()                                                          \
    do {                                                                       \
        modem_scrap_srej_buff();                                                     \
        if (!own_busy) {                                                       \
            QUEUE_FRAME(RECEIVE_READY, CTL_RR);                                \
            FINAL_RESPONSE();                                                  \
        } else {                                                               \
            QUEUE_FRAME(RECEIVE_NOT_READY, CTL_RNR);                           \
            FINAL_RESPONSE();                                                  \
        }                                                                      \
    } while (0)

void modem_rr(void)
{
    remote_busy = 0;
    if (cr_rx && pf_rx) {
        ANSWER_POLL();
    } else if (!cr_rx && pf_rx && timer_recovery_condition) {
        vs = nr_rx;
        timer_recovery_condition = 0;
    }
    if (!timer_recovery_condition && !same_nr_as_previous) {
        timer_t401_run = 0;
        if (va != vs) {
            timer_t401_run = 1;
            timer_t401_offset = TIM_10MS;
        }
    }
}

void modem_rej(void)
{
    modem_dce_discard_long_frames();
    StatisticInfo.rejects_received++;
    if (!remote_busy) {
        BMR(23) |= BMR23_LINK_ERROR;
        lapm_post_rej_frame();
    }
    remote_busy = 0;
    if (!timer_recovery_condition) {
        vs = nr_rx;
        va = nr_rx;
        timer_t401_run = 0;
        if (cr_rx && pf_rx) {
            ANSWER_POLL();
        }
    } else if (!cr_rx && pf_rx) {
        vs = nr_rx;
        va = nr_rx;
        timer_recovery_condition = 0;
        timer_t401_run = 0;
    } else {
        va = nr_rx;
        if (cr_rx && pf_rx) {
            ANSWER_POLL();
        }
    }
}

void modem_rnr(void)
{
    if (brk_sent != 1) {
        remote_busy = 1;
    }
    if (cr_rx && pf_rx) {
        ANSWER_POLL();
    } else if (!cr_rx && pf_rx && timer_recovery_condition) {
        vs = nr_rx;
        timer_recovery_condition = 0;
    }
    if (!timer_recovery_condition) {
        timer_t401_run = 1;
        timer_t401_offset = TIM_10MS;
    }
}

void modem_srej(void)
{
    StatisticInfo.rejects_received++;
    if (!pf_rx && !timer_recovery_condition) {
        remote_busy = 0;
        vs_srej = nr_rx;
        srej_to_send = 1;
        timer_t401_offset = TIM_10MS;
        timer_t401_run = 1;
    }
}

void modem_transmit_frame(void)
{
    tx_address = ADDRESS(cr_tx);
    switch (tx_frame_number) {
    case NO_FRAME:
        break;
    case INFORMATION:
        pf_tx = 0;
        modem_tx_information();
        break;
    case RECEIVE_READY:
    case RECEIVE_NOT_READY:
    case REJECT:
    case SELECTIVE_REJECT:
        modem_tx_supervisory();
        break;
    case SET_BALANCED:
        sabme_sent = 1;
        modem_tx_unnumbered();
        break;
    case DISCONNECTED:
        modem_tx_unnumbered();
        break;
    case UNNUMBERED_INFO:
        modem_tx_ui();
        break;
    case DISCONNECT:
        disc_sent = 1;
        modem_tx_unnumbered();
        break;
    case ACKNOWLEDGE:
    case FRAME_REJECT:
        modem_tx_unnumbered();
        break;
    case EXCHANGE_ID:
        modem_tx_xid();
        if (xid_rec && crc) {
            changing_crc = 1;
        }
        break;
    case TEST_FRAME:
        modem_tx_test();
    }
    tx_frame_number = NO_FRAME;
}

#define START_T401()                                                           \
    do {                                                                       \
        if (!timer_t401_run) {                                                 \
            timer_t401_offset = TIM_10MS;                                      \
            timer_t401_run = 1;                                                \
            timer_recovery_condition = 0;                                      \
        }                                                                      \
    } while (0)
#define INFORMATION_HEADER(sequence)                                           \
    do {                                                                       \
        length = INFORMATION_HEADER_BYTES;                                     \
        *pwork0++ = tx_address;                                                \
        *pwork0++ = (sequence) << SEQUENCE_SHIFT;                              \
        *pwork0++ = (vr << SEQUENCE_SHIFT) + pf_tx;                            \
    } while (0)

void modem_tx_information(void)
{
    Uint16 remaining;
    Uint16 length;
    Uint16 i;

    if (xid_rec && !break_or_sabme_sent && !brk_sent) {
        if (srej_to_send) {
            if (!tr_full) {
                srej_to_send = 0;
                modem_re_transmit_srej();
            }
        } else if (valid_tx) {
            cr_tx = 1;
            tx_address = ADDRESS(1);
            if (!tr_full && modem_dce_set_tx_data(&pwork0) &&
                !timer_recovery_condition && !remote_busy) {
                if (!tm_frame_length[vs]) {
                    remaining = TM_CNT - tm_cnt_temp;
                    if (remaining >= tx_max_packet_size ||
                        (remaining &&
                         !modem_dte_get_rx_data(&pwork1.data, &pwork1.length) &&
                         !modem_dce_count_tx_frames())) {
                        START_T401();
                        tm_frame_address[vs] = tm_read_temp - TM_BUFFER;
                        INFORMATION_HEADER(vs);
                        while (remaining-- && length < tx_max_packet_size) {
                            *pwork0++ = *tm_read_temp++;
                            if (tm_read_temp > TM_TOPP) {
                                tm_read_temp = TM_BUFFER;
                            }
                            length++;
                        }
                        tm_cnt_temp += length - INFORMATION_HEADER_BYTES;
                        tm_frame_length[vs] = length - INFORMATION_HEADER_BYTES;
                        vs = NEXT_SEQUENCE(vs);
                        modem_dce_tx_data_done(length, 1);
                        StatisticInfo.frames_sent++;
                    }
                } else {
                    START_T401();
                    INFORMATION_HEADER(vs);
                    tm_read_temp = TM_BUFFER + tm_frame_address[vs];
                    for (i = 1; i <= tm_frame_length[vs]; i++) {
                        *pwork0++ = *tm_read_temp++;
                        length++;
                        if (tm_read_temp > TM_TOPP) {
                            tm_read_temp = TM_BUFFER;
                        }
                    }
                    vs = NEXT_SEQUENCE(vs);
                    modem_dce_tx_data_done(length, 1);
                    StatisticInfo.frames_resent++;
                }
            }
        }
    }
    valid_tx = 0;
}

#define SAVE_OVERFLOW_BYTE(value)                                              \
    do {                                                                       \
        overflow_buffer[overflow_write++] = (value);                           \
        if (overflow_write >= LAPM_OVERFLOW_BYTES) {                           \
            overflow_write = 0;                                                \
        }                                                                      \
    } while (0)

void modem_tx_supervisory(void)
{
    if (!destructive) {
        if (modem_dce_set_tx_data(&pwork0) && !overflow_cnt) {
            *pwork0++ = tx_address;
            *pwork0++ = tx_code_number;
            *pwork0++ = (vr << SEQUENCE_SHIFT) + pf_tx;
            modem_dce_tx_data_done(SUPERVISORY_BYTES, 1);
        } else if (overflow_cnt <= LAPM_OVERFLOW_BYTES - OVERFLOW_LENGTH_BYTES -
                                       SUPERVISORY_BYTES) {
            overflow_cnt += OVERFLOW_LENGTH_BYTES + SUPERVISORY_BYTES;
            SAVE_OVERFLOW_BYTE(SUPERVISORY_BYTES);
            SAVE_OVERFLOW_BYTE(tx_address);
            SAVE_OVERFLOW_BYTE(tx_code_number);
            SAVE_OVERFLOW_BYTE((vr << SEQUENCE_SHIFT) + pf_tx);
        }
    }
}

#define PUT_XID(value) (*pwork0++ = (value))
#define XID_PARAMETER(id, bytes)                                               \
    do {                                                                       \
        PUT_XID(id);                                                           \
        PUT_XID(bytes);                                                        \
    } while (0)

void modem_tx_xid(void)
{
    Uint16 length;
    if (modem_dce_set_tx_data(&pwork0) && !overflow_cnt) {
        PUT_XID(tx_address);
        /* @hack redundant: stores to xid_sent and xid_rec that never run */
        if (0) {
            xid_sent = 20;
            xid_rec = 20;
        }
        PUT_XID(CTL_XID);
        PUT_XID(XID_FORMAT);
        PUT_XID(XID_NEGOTIATION);
        PUT_XID(0);
        PUT_XID(XID_NEGOTIATION_BYTES);
        XID_PARAMETER(XID_HDLC_OPTIONS, XID_HDLC_BYTES);
        PUT_XID(s_rej | HDLC_OFFER_0);
        PUT_XID(loopb | HDLC_OFFER_1);
        PUT_XID(crc);
        XID_PARAMETER(XID_TRANSMIT_BITS, XID_SIZE_BYTES);
        /* @hack spelling: each frame size's octets put through length, where
         * PUT_XID of each would do */
        length = n401_tx >> (8 - SIZE_SHIFT);
        PUT_XID(length);
        length = n401_tx * 8;
        PUT_XID(length);
        XID_PARAMETER(XID_RECEIVE_BITS, XID_SIZE_BYTES);
        length = n401_rx;
        length >>= 8 - SIZE_SHIFT;
        PUT_XID(length);
        length = n401_rx * 8;
        PUT_XID(length);
        XID_PARAMETER(XID_TRANSMIT_WINDOW, XID_WINDOW_BYTES);
        PUT_XID(win_k_tx);
        XID_PARAMETER(XID_RECEIVE_WINDOW, XID_WINDOW_BYTES);
        PUT_XID(win_k_rx);
        length =
            XID_HEADER_BYTES + XID_GROUP_HEADER_BYTES + XID_NEGOTIATION_BYTES;
        if ((OIS(2) & OIS2_V42BIS) && (cr_tx || bis_accept)) {
            PUT_XID(XID_V42BIS_GROUP);
            PUT_XID(0);
            PUT_XID(XID_V42BIS_BYTES);
            XID_PARAMETER(XID_COMPRESSION_NAME, XID_NAME_BYTES);
            PUT_XID('V');
            PUT_XID('4');
            PUT_XID('2');
            XID_PARAMETER(XID_DIRECTIONS, XID_DIRECTIONS_BYTES);
            if (ans_org) {
                PUT_XID(p0);
            } else {
                PUT_XID(OTHER_SIDE(p0));
            }
            XID_PARAMETER(XID_DICTIONARY_SIZE, XID_DICTIONARY_BYTES);
            PUT_XID(p1 >> 8);
            PUT_XID(p1);
            XID_PARAMETER(XID_STRING_LENGTH, XID_STRING_BYTES);
            PUT_XID(p2);
            length = XID_HEADER_BYTES + (2 * XID_GROUP_HEADER_BYTES) +
                     XID_NEGOTIATION_BYTES + XID_V42BIS_BYTES;
        }
        if (cr_tx || remote_is_mma ||
            ((OIS(11) & OIS11_ENCRYPTION) && encryption)) {
            /* pwork1.data points at the group's two octets of length. each
             * parameter after adds its octets to the low one */
            PUT_XID(XID_PRIVATE_GROUP);
            pwork1.data = pwork0;
            PUT_XID(0);
            PUT_XID(0);
            length += XID_GROUP_HEADER_BYTES;
        }
        if (cr_tx || remote_is_mma) {
            pwork1.data[0] = 0;
            /* @hack redundant: a store to pwork1.length that never runs */
            if (0) {
                pwork1.length = 99;
            }
            pwork1.data[1] = XID_PARAMETER_BYTES(XID_MMA_BYTES);
            XID_PARAMETER(XID_MMA, XID_MMA_BYTES);
            PUT_XID('M');
            PUT_XID('M');
            PUT_XID('A');
            length += XID_PARAMETER_BYTES(XID_MMA_BYTES);
        }
        if ((OIS(11) & OIS11_ENCRYPTION) && (cr_tx || encryption)) {
            pwork1.data[1] += XID_PARAMETER_BYTES(XID_MIX_BYTES);
            XID_PARAMETER(XID_MIX, XID_MIX_BYTES);
            PUT_XID('M');
            PUT_XID('I');
            PUT_XID('X');
            key_string[0] = ENCRYPT_KEY[0];
            key_string[1] = ENCRYPT_KEY[1];
            key_string[2] = ENCRYPT_KEY[2];
            key_string[3] = ENCRYPT_KEY[3];
            key_string[4] = ENCRYPT_KEY[4];
            key_string[5] = ENCRYPT_KEY[5];
            length += XID_PARAMETER_BYTES(XID_MIX_BYTES);
            /* the originator picks its end of key_string from the clock */
            if (ans_org) {
                key_string[KEY_CLOCK] = TIM_10MS >> 8;
                key_string[KEY_CLOCK + 1] = TIM_10MS;
                PUT_XID(key_string[KEY_CLOCK]);
                PUT_XID(key_string[KEY_CLOCK + 1]);
            } else {
                PUT_XID(TIM_10MS >> 8);
                PUT_XID(TIM_10MS);
            }
        }
        /* @hack redundant: a store to win_k_rx that never runs, and a jump to
         * the next line */
        if (0) {
            win_k_rx = 5;
        }
        goto send;
    send:
        modem_dce_tx_data_done(length, 1);
    }
}

void modem_tx_test(void)
{
    Uint16 length;
    Uint16 i;

    if (!destructive && modem_dce_set_tx_data(&pwork0) && !overflow_cnt) {
        *pwork0++ = tx_address;
        *pwork0++ = (pf_tx << POLL_FINAL_SHIFT) | tx_code_number;
        length = UNNUMBERED_BYTES;
        if (test_sent) {
            for (i = 1; i <= test_packet_size; i++) {
                *pwork0++ = i;
                length++;
            }
        } else {
            for (i = 1; i < rm_frame_length; i++) {
                *pwork0++ = *rm_read_temp++;
                length++;
            }
        }
        tr_full = 1;
        modem_dce_tx_data_done(length, 1);
    }
}

void modem_tx_unnumbered(void)
{
    if (modem_dce_set_tx_data(&pwork0) && !overflow_cnt) {
        *pwork0++ = tx_address;
        *pwork0++ = (pf_tx << POLL_FINAL_SHIFT) | tx_code_number;
        modem_dce_tx_data_done(UNNUMBERED_BYTES, 1);
    } else if (overflow_cnt <=
               LAPM_OVERFLOW_BYTES - OVERFLOW_LENGTH_BYTES - UNNUMBERED_BYTES) {
        overflow_cnt += OVERFLOW_LENGTH_BYTES + UNNUMBERED_BYTES;
        SAVE_OVERFLOW_BYTE(UNNUMBERED_BYTES);
        SAVE_OVERFLOW_BYTE(tx_address);
        SAVE_OVERFLOW_BYTE((pf_tx << POLL_FINAL_SHIFT) | tx_code_number);
    }
}

void modem_tx_ui(void)
{
    Uint16 length;
    if (modem_dce_set_tx_data(&pwork0) && !overflow_cnt) {
        *pwork0++ = tx_address;
        *pwork0++ = (pf_tx << POLL_FINAL_SHIFT) | tx_code_number;
        if (tx_brk == 1) {
            *pwork0++ = (nsb_tx << BREAK_SEQUENCE_SHIFT) | BREAK_MESSAGE;
            *pwork0++ = break_option;
            if (tx_break_length) {
                *pwork0++ = tx_break_length;
                length = UNNUMBERED_BYTES + BREAK_BYTES;
            } else {
                length = UNNUMBERED_BYTES + BREAK_BYTES - 1;
            }
            /* @hack spelling: break_option tested twice, where one modem_test would
             * do */
            if (break_option == (BREAK_DESTRUCTIVE | BREAK_EXPEDITED)) {
                brk_sent = 1;
            }
            if (break_option == (BREAK_DESTRUCTIVE | BREAK_EXPEDITED)) {
                destructive = 1;
                tr_full = 1;
                timer_t401_run = 0;
                timer_recovery_condition = 0;
            }
        } else {
            *pwork0++ =
                (nrb_tx << BREAK_SEQUENCE_SHIFT) | BREAK_MESSAGE | BREAK_ACK;
            length = UNNUMBERED_BYTES + 1;
        }
        modem_dce_tx_data_done(length, 1);
    }
}

void modem_reset_2(void)
{
    Uint16 i;
    if (destructive) {
        modem_dte_clear_rx_buffer();
        modem_dte_clear_tx_buffer();
    }
    TM_READ = TM_WRITE;
    TM_BUFFER = TM_BUFFER_ARRAY;
    tm_read_temp = TM_WRITE;
    tm_shadow_ptr = TM_WRITE;
    TM_CNT = 0;
    tm_cnt_temp = 0;
    tm_cnt_shadow = 0;
    RR_READ = RR_WRITE;
    rr_shadow_ptr = RR_WRITE;
    RR_CNT = 0;
    rr_cnt_shadow = 0;
    own_busy = 0;
    vs = 0;
    va = 0;
    vr = 0;
    nr_rx = 0;
    previous_va = 0;
    remote_busy = 0;
    test_sent = 0;
    tm_frame_address = retrans_array;
    tm_frame_length = retrans_array + LAPM_SEQUENCE_NUMBERS;
    tm_frame_address[0] = tm_read_temp - TM_BUFFER;
    /* @hack spelling: i <= LAPM_SEQUENCE_NUMBERS - 1, where
     * i < LAPM_SEQUENCE_NUMBERS would do */
    for (i = 0; i <= LAPM_SEQUENCE_NUMBERS - 1; ++i) {
        tm_frame_length[i] = 0;
    }
    modem_scrap_srej_buff();
    timer_t401_run = 0;
    timer_recovery_condition = 0;
    recover_with_rej = 0;
    comp_in_cntr_bak = 0;
    modem_raz(p0, p1, p2);
    modem_cmd_clear_statistics();
    overflow_cnt = 0;
    overflow_write = 0;
    overflow_read = 0;
}

#define WRAP_REJECT_READ()                                                     \
    do {                                                                       \
        if (srej_buff_read > srej_buff_topp) {                                 \
            srej_buff_read = srej_buffer;                                      \
        }                                                                      \
    } while (0)

/* srej_buffer keeps each frame as SREJ_HEADER_BYTES and its information.
 * the header holds the frame's N(S) and its length in two octets, high
 * first */
#define SREJ_HEADER_BYTES 3

/* move each frame of srej_buffer numbered vr into the receive ring, and drop
 * each outside the window. a frame inside it waits for one still missing,
 * which an SREJ asks for */
void modem_pass_srej_buffer(void)
{
    Uint8 ns;
    Uint8 ns_ahead;
    int high;
    Uint16 i;
    /* @hack redundant: a local that only takes pwork1.data */
    /* NOLINTNEXTLINE(clang-diagnostic-unused-but-set-variable) */
    Uint8 *unused;
    if (destructive) {
        return;
    }
    /* @hack redundant: stores to srej_condition and srej_to_send that never
     * run */
    if (0) {
        srej_condition = 0;
        srej_to_send = 0;
    }
    while (srej_buff_cntr && RR_CNT < RING_BUSY_BYTES && !srej_condition) {
        ns = *srej_buff_read++;
        if (ns == vr) {
            WRAP_REJECT_READ();
            srej_buff_cntr--;
            high = *srej_buff_read++;
            WRAP_REJECT_READ();
            srej_buff_cntr--;
            srej_frame_length = *srej_buff_read++;
            WRAP_REJECT_READ();
            high <<= 8;
            srej_buff_cntr--;
            srej_frame_length |= high;
            unused = pwork1.data;
            vr = NEXT_SEQUENCE(vr);
            pwork1.data = RR_WRITE;
            for (i = 1; i <= srej_frame_length; i++) {
                *pwork1.data++ = *srej_buff_read++;
                WRAP_REJECT_READ();
                srej_buff_cntr--;
                RR_CNT++;
                if (pwork1.data > RR_TOPP) {
                    /* @hack redundant: an empty block that never runs */
                    if (0) {
                    }
                    pwork1.data = RR_BUFFER;
                }
            }
            RR_WRITE = pwork1.data;
            unused = pwork1.data;
        } else {
            ns_ahead = ns;
            if (ns_ahead < vr) {
                ns_ahead += LAPM_SEQUENCE_NUMBERS;
            }
            /* @hack redundant: a store to ns_ahead that never runs */
            if (0) {
                ns_ahead = 1;
            }
            if (ns_ahead - vr < win_k_rx) {
                srej_condition = 1;
                srej_buff_read--;
            } else {
                WRAP_REJECT_READ();
                high = *srej_buff_read++;
                WRAP_REJECT_READ();
                srej_frame_length = *srej_buff_read++;
                WRAP_REJECT_READ();
                high <<= 8;
                srej_frame_length |= high;
                srej_buff_cntr -= srej_frame_length + SREJ_HEADER_BYTES;
                srej_buff_read += srej_frame_length;
                if (srej_buff_read > srej_buff_topp) {
                    /* @hack spelling: srej_buff_read stepped back inside the
                     * expression that sets it, where srej_buff_read - 1 -
                     * srej_buff_topp + srej_buffer would do */
                    /* NOLINTBEGIN(clang-diagnostic-unsequenced) */
                    srej_buff_read =
                        (srej_buff_read -= 1) - srej_buff_topp + srej_buffer;
                    /* NOLINTEND(clang-diagnostic-unsequenced) */
                }
            }
        }
    }
    if (!srej_condition) {
        if (!own_busy) {
            if (RR_CNT < RING_BUSY_BYTES) {
                if (cr_rx && pf_rx) {
                    return;
                }
                if (tm_cnt_temp != TM_CNT && !remote_busy && valid_tx) {
                    return;
                }
                QUEUE_FRAME(RECEIVE_READY, CTL_RR);
                RESPONSE();
            } else {
                own_busy = 1;
                QUEUE_FRAME(RECEIVE_NOT_READY, CTL_RNR);
                RESPONSE();
            }
        }
    } else {
        own_busy = 0;
        BMR(23) |= BMR23_LINK_ERROR;
        lapm_post_sequence_error();
        QUEUE_FRAME(SELECTIVE_REJECT, CTL_SREJ);
        COMMAND();
    }
}

void modem_re_transmit_srej(void)
{
    Uint16 length;
    Uint16 i;
    Uint8 *data;
    if (modem_dce_set_tx_data(&pwork0) && !overflow_cnt) {
        INFORMATION_HEADER(vs_srej);
        data = tm_frame_address[vs_srej] + TM_BUFFER;
        for (i = 1; i <= tm_frame_length[vs_srej]; ++i) {
            *pwork0++ = *data++;
            if (data > TM_TOPP) {
                data = TM_BUFFER;
            }
            ++length;
        }
        modem_dce_tx_data_done(length, 1);
        ++StatisticInfo.frames_resent;
    }
}

void modem_scrap_srej_buff(void)
{
    srej_buff_read = srej_buffer;
    srej_buff_write = srej_buffer;
    srej_buff_cntr = 0;
    srej_condition = 0;
}

#define BUFFER_REJECT_BYTE(value)                                              \
    do {                                                                       \
        *srej_buff_write++ = (value);                                          \
        if (srej_buff_write > srej_buff_topp) {                                \
            srej_buff_write = srej_buffer;                                     \
        }                                                                      \
        ++srej_buff_cntr;                                                      \
    } while (0)

void modem_store_in_srej_buff(void)
{
    Uint16 i;
    if (rm_frame_length + srej_buff_cntr + SREJ_HEADER_BYTES <=
        LAPM_REJECT_BYTES) {
    /* @hack redundant: a label no jump takes */
    /* NOLINTNEXTLINE(clang-diagnostic-unused-label) */
    store_header:
        BUFFER_REJECT_BYTE(ns_rx);
        BUFFER_REJECT_BYTE(rm_frame_length >> 8);
        BUFFER_REJECT_BYTE(rm_frame_length);
        for (i = 1; i <= rm_frame_length; ++i) {
            BUFFER_REJECT_BYTE(*rm_read_temp++);
        }
    }
}

void modem_test_manager(void)
{
    if (loopb) {
        if ((BMR(27) & BMR27_TEST_REQUEST) && !test_sent && !destructive) {
            if (modem_dce_set_tx_data(&pwork0) && !overflow_cnt) {
                QUEUE_FRAME(TEST_FRAME, CTL_TEST);
                pf_tx = 0;
                cr_tx = 1;
                test_sent = 1;
                BMR(27) &= ~BMR27_TEST_REQUEST;
                timer_test_offset = TIM_10MS;
            }
        } else if (test_sent && TIM_10MS - timer_test_offset > timer_t401_max) {
            lapm_post_test_result(TEST_TIMED_OUT);
            test_sent = 0;
        }
    } else if (BMR(27) & BMR27_TEST_REQUEST) {
        BMR(27) &= ~BMR27_TEST_REQUEST;
        lapm_post_test_result(TEST_NO_LOOPBACK);
    }
}

void modem_pass_rr_to_dte(void)
{
    Uint8 *buffer;
    Uint16 length;
    Uint16 count;

    rr_cnt_shadow = RR_CNT;
    do {
        length = modem_dte_provide_tx_buffer(&buffer);
        if (rr_cnt_shadow < length) {
            length = rr_cnt_shadow;
        }
        count = 0;
        if (length > DTE_PASS_BYTES) {
            length = DTE_PASS_BYTES;
        }
        /* a break from the line stops the bytes at its place in the ring */
        while (length--) {
            if ((BMR(23) & BMR23_LINE_BREAK) && RxBreakPointer[0] == RR_READ) {
                break;
            }
            *buffer++ = *RR_READ++;
            if (RR_READ > RR_TOPP) {
                RR_READ = RR_BUFFER;
            }
            ++count;
        }
        if (count) {
            RR_CNT -= count;
            rr_cnt_shadow -= count;
            modem_dte_finish_tx_data(count);
        }
        if ((BMR(23) & BMR23_LINE_BREAK) && RxBreakPointer[0] == RR_READ) {
            modem_dte_queue_tx_break(modem_get_ec_brk_length(), 1);
        }
    } while (modem_dte_provide_tx_buffer(&buffer) && rr_cnt_shadow);
}

void modem_pass_dte_to_tm(void)
{
    Uint8 *buffer;
    Uint16 length;
    for (;;) {
        modem_dte_get_rx_data(&buffer, &length);
        if (!length || tm_cnt_shadow + length >= tm_lnt) {
            break;
        }
        tm_cnt_shadow += length;
        while (length--) {
            *TM_WRITE++ = *buffer++;
            if (TM_WRITE > TM_TOPP) {
                TM_WRITE = TM_BUFFER;
            }
        }
        modem_dte_finish_rx_data();
    }
    TM_CNT = tm_cnt_shadow;
}

void modem_buff_rx_ec_brk(unsigned short length)
{
    Uint8 i = 0;
    while (RxBreakLength[i]) {
        if (i == LAPM_BREAKS - 1) {
            return;
        }
        ++i;
    }
    RxBreakLength[i] = length;
    RxBreakPointer[i] = RR_WRITE;
    BMR(23) |= BMR23_LINE_BREAK;
}

Uint16 modem_get_ec_brk_length(void)
{
    Uint16 length = RxBreakLength[0];
    /* @bug logic: a break that waits behind another goes to the host at the
     * other's place in the ring. it goes ahead of the bytes between them. the
     * shift at 0x0caff7b6 moves RxBreakLength alone, not RxBreakPointer */
    RxBreakLength[0] = RxBreakLength[1];
    RxBreakLength[1] = RxBreakLength[2];
    RxBreakLength[2] = RxBreakLength[3];
    RxBreakLength[3] = 0;
    if (!RxBreakLength[0]) {
        BMR(23) &= ~BMR23_LINE_BREAK;
    }
    return length;
}
