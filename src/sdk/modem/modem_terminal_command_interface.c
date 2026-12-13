/* @unit 0c2cf040-0c2cf974 @fill 00 @shc 5.0r26 -extra=a=400 */
struct at_interrogation {
    unsigned char reserved : 5;
    unsigned char phase : 3;
};
struct ties_command_limit {
    unsigned char allowed;
    unsigned char maximum;
};
extern unsigned char *ptr_CMD_ALT;
extern unsigned char modem_s_registers[80];
extern unsigned char at_com_result, last_s_used;
extern unsigned char *ptr_num_buff;
extern unsigned char fixed_dte_speed, fixed_dte_format, line_length;
extern unsigned char modem_cmd_buffer[128 + 1];
extern unsigned short modem_cmd_buf_pos;
extern unsigned char modem_sreg_3, modem_sreg_4_mask, Z_COMMAND, SS22, SS41, s27_copy, s31_copy;
extern struct at_interrogation interrogation;
extern unsigned char *ptr_dial_string, *ptr_logon_buff;
extern unsigned char log_buf[45], dial_buf[35];
extern unsigned char log_size, logon_to_use;
extern unsigned char logon_phase, logon_cmd, pause_started;
extern unsigned char test_phase, anl_phase, rdl_phase, end_test_phase;
extern unsigned short error_cnt;
extern unsigned char line_monitor_phase, mon_ret_phase, ret_cntr, v32_v34_ret_cntr;
extern unsigned char fb_cntr, ffwd_on, ffwd_suspended, o1_cmd_retrain, remote_init_ret;
extern unsigned char present_rx_rate, wish_rx_rate, initial_rx_rate;
extern unsigned char dp_max_rate;
extern unsigned char no_connection_yet, max_connection_tx_speed,
    max_connection_rx_speed;
extern unsigned char last_connection_tx_speed, last_connection_rx_speed;
extern unsigned char line_estab_phase, speed_of_dce;
extern unsigned char calling_tone_on, previous_filter_state, busy_cntr;
extern unsigned char modem_maintain_phase, ring_monitor_phase, v24_anl_previous,
    v24_rdl_previous;
extern unsigned char cts_is_low;
extern char modem_carrier_off;
extern unsigned int IdTimer, modem_cmd_echo_timer, dcd_timer;
extern unsigned char speed_of_AT, format_of_AT, prsc_100;
extern unsigned int TIM_208US;
extern unsigned char modem_timer_at_4k8;
extern unsigned char ties_cmd_buff[41], ties_cmd_ptr, modem_ties_phase, ties_s_reg,
    ties_upper_range;
extern const struct ties_command_limit *ties_cmd_tbl_ptr;
extern unsigned char *dial_string_ptr;
extern unsigned char dial_phase, dial_exec_phase, lcs_previous_state;
extern unsigned char dial_buffer[70 + 2];
extern unsigned char mute_is_on, NoSilenceFor210ms;
extern unsigned char v25_bis_com_result, PwrUpWithSpeed;
extern const unsigned char modem_sreg_range_min[80];
extern const unsigned char modem_sreg_range_max[80];
extern const unsigned char S_REG[80];
extern unsigned char second_dialing, use_keypad_ie, keypad_index, time_block_expired;
void modem_cmd_stop_data(void);
struct com_buffer {
    union {
        volatile unsigned short all;
        struct {
            volatile unsigned short : 15;
            volatile unsigned short empty : 1;
        } bit;
    } status;
    volatile unsigned short length;
    volatile unsigned char data[128];
    union {
        volatile unsigned short slot[4];
        struct {
            volatile unsigned short first;
            volatile unsigned short second;
            volatile unsigned short third;
            volatile unsigned short fourth;
        } queue;
    } breaks;
};
struct com_memory {
    volatile unsigned char unk_0[60];
    volatile unsigned short mrblr;
    volatile unsigned char unk_3e;
    volatile unsigned char rx_index;
    volatile unsigned char tx_index;
    volatile unsigned char event_mask_lo;
    volatile unsigned char event_mask_hi;
    volatile unsigned char event_lo;
    volatile unsigned char event_hi;
    volatile unsigned char md_mask;
    volatile unsigned char md_ier;
    volatile unsigned char unk_47;
    volatile unsigned char unk_48;
    volatile unsigned char prio_char;
    union {
        volatile unsigned char byte[2 * 3];
        struct {
            volatile unsigned char stop_flags;
            volatile unsigned char stop_char;
            volatile unsigned char start_flags;
            volatile unsigned char start_char;
            volatile unsigned char escape_flags;
            volatile unsigned char escape_char;
        } entry;
    } cchar;
    volatile unsigned char prio_count;
    volatile unsigned char prio[16];
    volatile unsigned char cmd_count;
    volatile unsigned char cmd[16];
    volatile unsigned char baud;
    volatile unsigned char lcr;
    volatile unsigned char mcr;
    volatile unsigned char msr;
    volatile unsigned char mode;
    struct com_buffer rx[8];
    struct com_buffer tx[8];
    volatile unsigned char speed;
    volatile unsigned char command_tx[128];
    volatile unsigned char command_rx[128];
};
extern struct com_memory Buffer_memory;
char modem_dte_test_tx_empty(char wait);
char modem_dte_queue_command_byte(unsigned char c);
void modem_dte_set_dcd(char on);
void modem_dte_set_dsr(char on);
struct EcdcStatistics {
    unsigned int compression_ratio;
    unsigned short frames_sent;
    unsigned short frames_received;
    unsigned short frames_resent;
    unsigned short rejects_sent;
    unsigned short timeouts;
    unsigned short rejects_received;
    unsigned int link_end;
};
struct EcdcStatus {
    unsigned int error_corrected : 1;
    unsigned int crc32 : 1;
    unsigned int selective_reject : 1;
    unsigned int max_information_field : 1;
    unsigned int fixed_header : 1;
    unsigned int protocol : 3;
    unsigned int max_string_length : 7;
    unsigned int compress_tx : 1;
    unsigned int compress_rx : 1;
    unsigned int : 15;
    unsigned short frame_size;
    unsigned short dictionary_size;
    unsigned char receive_window;
    unsigned char transmit_window;
};
extern unsigned char modem_bmr_registers[33];
extern unsigned char OISregisters[29];
extern unsigned char scm_main_phase;
extern unsigned short REQ_LINK;
extern unsigned char STATUS_BITS;
extern unsigned short DTE_INAC_TIM;
extern unsigned short DCE_INAC_TIM;
extern unsigned char fhud_failed;
extern unsigned char prsc_1;
extern unsigned char Last_BMR27;
extern unsigned char Last_BMR29;
extern unsigned char cmd_parameter_buffer[30];
extern unsigned char modem_cmd_response_buffer[8];
extern unsigned char last_response;
extern unsigned char ecdc_self_test;
extern unsigned short last_nb_out;
extern unsigned short n_of_bytes_in;
extern unsigned short n_of_bytes_out;
extern struct EcdcStatistics StatisticInfo;
extern struct EcdcStatus StatusInfo;
void modem_setup_timer(unsigned int *deadline, unsigned int ticks);
char modem_timer_expired(unsigned int deadline);
enum maintain_state {
    MAINTAIN_IDLE = 0,
    MAINTAIN_DIAL = 1,
    MAINTAIN_ESTABLISH = 2,
    MAINTAIN_WAIT_CONNECT = 3,
    MAINTAIN_ONLINE = 4,
    MAINTAIN_DRAIN = 6,
    MAINTAIN_CLEAR_DOWN = 8
};
extern const char *const CodedMessages[134];
void modem_message_byte_to_dte(unsigned char value);
void modem_session_tick_timeout(void);
void modem_tci_service_timers(void);
char modem_ties_validate_byte(unsigned char byte);
void modem_tci_receive_command_byte(unsigned char byte);
void modem_ties_restart_parser(void);
char modem_ties_analyze_command(unsigned char value);
char modem_ties_read_command_prefix(unsigned char value);
char modem_ties_read_command_argument(unsigned char value, unsigned char *number);
void modem_tci_send_response(void);
extern const unsigned char invert_byte_table[256];
extern const unsigned char S23_to_fmt[4];
void modem_connect_established(void);
void modem_force_o_cmd(void);
extern unsigned char tci_s49_flags;
enum ties_state {
    TIES_COMMAND = 1,
    TIES_LETTER,
    TIES_ARGUMENT,
    TIES_REGISTER,
    TIES_VALUE,
    TIES_PLUS,
    TIES_F
};
extern const struct ties_command_limit modem_ties_base[26];
extern const struct ties_command_limit modem_ties_amp[26];
extern const struct ties_command_limit modem_ties_percent[26];
extern const struct ties_command_limit modem_ties_slash[26];
extern const struct ties_command_limit modem_ties_star[26];
extern const struct ties_command_limit modem_ties_at[26];

void modem_tci_receive_command_byte(unsigned char byte)
{
    unsigned char received;
    char echo;
    int count;
    unsigned char *terminator;
    unsigned short *position;
    received = byte;
    if (((*(unsigned char *)(modem_s_registers + (23))) & 0x30) != 0x10 || modem_cmd_buf_pos < 2) {
        byte &= 0x7f;
    }
    if ((*(unsigned char *)(modem_s_registers + (14))) & 2) {
        if (!((*(volatile unsigned char *)(modem_bmr_registers + (32))) & 0x40) || !((*(volatile unsigned char *)(modem_bmr_registers + (31))) & 2)) {
            echo = 1;
        } else {
            echo = 0;
        }
    } else {
        echo = 0;
    }
    if (byte != modem_sreg_4_mask) {
        (*(volatile unsigned char *)(modem_bmr_registers + (7))) |= 0x08;
    }
    if (0) {
        modem_message_byte_to_dte(byte);
    }
    if ((*(volatile unsigned char *)(modem_bmr_registers + (7))) & 0x01) {
        if (!modem_timer_expired(modem_cmd_echo_timer)) {
            modem_message_byte_to_dte(byte);
        }
        return;
    }
    if (!((*(volatile unsigned char *)(modem_bmr_registers + (22))) & 0x80)) {
        return;
    }
    if ((*(volatile unsigned char *)(modem_bmr_registers + (6))) & 1) {
        return;
    }
    if ((*(volatile unsigned char *)&tci_s49_flags) & 0x40) {
        return;
    }
    if (((*(volatile unsigned char *)(modem_bmr_registers + (6))) & 0x04) && !modem_ties_validate_byte(byte)) {
        return;
    }
    (*(volatile unsigned char *)(modem_bmr_registers + (21))) &= 0xdf;
    position = &modem_cmd_buf_pos;
    if (!((*(unsigned char *)(modem_s_registers + (31))) & 0x80) && modem_cmd_buf_pos < 2 && byte != 'a' && byte != 'A') {
        if (modem_cmd_buf_pos == 0 || (byte != 't' && byte != 'T' && byte != '/')) {
            *position = 0;
            return;
        }
    }
    if (!((*(unsigned char *)(modem_s_registers + (31))) & 0x10) && *position == 0 && !modem_dte_test_tx_empty(0)) {
        return;
    }
    count = *position;
    if (byte == (*(unsigned char *)(modem_s_registers + (5)))) {
        if ((*(volatile unsigned char *)(modem_bmr_registers + (32))) & 0x40) {
            if (count == 0) {
                return;
            }
        } else if (count <= 2) {
            return;
        }
        --*position;
        if (echo) {
            modem_message_byte_to_dte((*(unsigned char *)(modem_s_registers + (5))));
            modem_message_byte_to_dte(' ');
            modem_message_byte_to_dte((*(unsigned char *)(modem_s_registers + (5))));
        }
        return;
    }
    terminator = &modem_sreg_3;
    if (count >= 128 - 1) {
        if (byte != *terminator) {
            byte = *terminator;
            *position += 2;
        }
    }
    if (byte == *terminator) {
        *terminator = (*(unsigned char *)(modem_s_registers + (3)));
        (*(volatile unsigned char *)(modem_bmr_registers + (20))) &= 0xf7;
        if ((*(volatile unsigned char *)(modem_bmr_registers + (32))) & 0x40) {
            (*(volatile unsigned char *)(modem_bmr_registers + (32))) |= 0x80;
        } else {
            (*(volatile unsigned char *)(modem_bmr_registers + (22))) &= 0x7f;
            (*(volatile unsigned char *)(modem_bmr_registers + (7))) |= 0x01;
            (*(volatile unsigned char *)(modem_bmr_registers + (6))) |= 0x40;
            if (echo) {
                modem_setup_timer(&modem_cmd_echo_timer, 13);
            }
        }
    }
    count = *position;
    if (count > 128) {
        return;
    }
    if (!((*(volatile unsigned char *)(modem_bmr_registers + (31))) & 2) && !((*(volatile unsigned char *)(modem_bmr_registers + (20))) & 0x20) && echo &&
        !((*(volatile unsigned char *)(modem_bmr_registers + (6))) & 0x02)) {
        if (count < 2) {
            modem_dte_queue_command_byte(received);
        } else {
            modem_message_byte_to_dte(byte);
        }
    }
    if (byte >= 'a' && byte <= 'z' && byte != modem_sreg_3) {
        byte -= 'a' - 'A';
    }
    if (!((*(volatile unsigned char *)(modem_bmr_registers + (32))) & 0x40) && modem_cmd_buf_pos == 1) {
        if (byte == 'A') {
            return;
        }
        if (byte == '/') {
            (*(volatile unsigned char *)(modem_bmr_registers + (22))) &= 0x7f;
            (*(volatile unsigned char *)(modem_bmr_registers + (7))) |= 0x01;
            (*(volatile unsigned char *)(modem_bmr_registers + (6))) |= 0x40;
            if (echo) {
                modem_setup_timer(&modem_cmd_echo_timer, 13);
            }
        }
    }
    modem_cmd_buffer[*position] = byte;
    ++*position;
}

char modem_ties_validate_byte(unsigned char byte)
{
    unsigned char i;
    if (!modem_ties_phase) {
        return 1;
    }
    if (((*(unsigned char *)(modem_s_registers + (23))) & 0x30) != 0x10) {
        byte &= 0x7f;
    }
    if (byte >= 'a' && byte <= 'z' && byte != modem_sreg_3 && byte != (*(unsigned char *)(modem_s_registers + (5)))) {
        byte -= 'a' - 'A';
    }
    if (byte == (*(unsigned char *)(modem_s_registers + (5)))) {
        if (ties_cmd_ptr < 2) {
            goto invalid;
        } else if (ties_cmd_ptr == 2) {
            return 1;
        } else {
            --ties_cmd_ptr;
            if (ties_cmd_ptr == 2) {
                modem_ties_phase = TIES_COMMAND;
            } else {
                i = ties_cmd_ptr - 1;
                while ((ties_cmd_buff[i] >= '0' && ties_cmd_buff[i] <= '9') ||
                       ties_cmd_buff[i] == '=') {
                    --i;
                }
                if (modem_ties_read_command_prefix(ties_cmd_buff[i - 1])) {
                    --i;
                }
                modem_ties_phase = TIES_COMMAND;
                while (i != ties_cmd_ptr) {
                    modem_ties_analyze_command(ties_cmd_buff[i++]);
                }
            }
            return 1;
        }
    }
    if (byte == ' ' || byte == ',' || byte > '~' ||
        (byte < ' ' && byte != '\r')) {
        return 1;
    } else {
        if (byte == '\r' && modem_sreg_3 != byte) {
            return 1;
        }
        ties_cmd_buff[ties_cmd_ptr++] = byte;
        if (ties_cmd_ptr > (int)sizeof(ties_cmd_buff)) {
            goto invalid;
        }
        if (ties_cmd_ptr == 1) {
            if (ties_cmd_buff[0] != 'A') {
                goto invalid;
            }
            return 1;
        }
        if (ties_cmd_ptr == 2) {
            if (ties_cmd_buff[1] == 'T') {
                return 1;
            }
            if (ties_cmd_buff[1] != 'A') {
                goto invalid;
            }
            --ties_cmd_ptr;
            return 1;
        }
        if (!modem_ties_analyze_command(byte)) {
            goto invalid;
        } else if (modem_sreg_3 == byte) {
            modem_ties_phase = 0;
            (*(volatile unsigned char *)(modem_bmr_registers + (21))) |= 0x20;
            modem_cmd_buf_pos = 0;
            while (ties_cmd_ptr--) {
                modem_cmd_buffer[modem_cmd_buf_pos] = ties_cmd_buff[modem_cmd_buf_pos];
                ++modem_cmd_buf_pos;
            }
        }
        return 1;
    }
invalid:
    modem_ties_restart_parser();
    if (modem_bmr_registers[6] & 0x04) {
        modem_force_o_cmd();
    }
    return 0;
}

char modem_ties_analyze_command(unsigned char value)
{
    unsigned char number;
    int byte_offset;
    const struct ties_command_limit *limit;
    switch (modem_ties_phase) {
    case TIES_COMMAND:
    command:
        if (modem_sreg_3 == value || value == '?') {
            break;
        }
        if (value == '!') {
            break;
        }
        if (value == '=') {
            ties_s_reg = last_s_used;
            modem_ties_phase = TIES_VALUE;
            break;
        }
        if (modem_ties_read_command_prefix(value)) {
            break;
        }
    case TIES_LETTER:
        if (value < 'A' || value > 'Z') {
            goto invalid;
        }
        byte_offset = (value - 'A') * sizeof(*limit);
        limit = (const struct ties_command_limit *)((const unsigned char *)
                                                        ties_cmd_tbl_ptr +
                                                    (unsigned char)byte_offset);
        if (!limit->allowed) {
            goto invalid;
        }
        ties_upper_range = limit->maximum;
        if (ties_upper_range == 0) {
            if (modem_ties_base == ties_cmd_tbl_ptr &&
                (unsigned char)byte_offset == ('S' - 'A') * (int)sizeof(*limit)) {
                modem_ties_phase = TIES_REGISTER;
            }
        } else {
            modem_ties_phase = TIES_ARGUMENT;
        }
        break;
    case TIES_ARGUMENT:
        if (modem_ties_read_command_argument(value, &number)) {
            if (number > ties_upper_range) {
                goto invalid;
            } else {
                ties_cmd_tbl_ptr = modem_ties_base;
                modem_ties_phase = TIES_LETTER;
                goto command;
            }
        }
        break;
    case TIES_REGISTER:
        if (modem_ties_read_command_argument(value, &number)) {
            if (value == '=') {
                if (number > 51) {
                    goto invalid;
                }
                ties_s_reg = number;
                modem_ties_phase = TIES_VALUE;
            } else {
                ties_cmd_tbl_ptr = modem_ties_base;
                goto command;
            }
        }
        break;
    case TIES_VALUE:
        if (modem_ties_read_command_argument(value, &number)) {
            if (number < modem_sreg_range_min[ties_s_reg] ||
                number > modem_sreg_range_max[ties_s_reg]) {
                goto invalid;
            }
            ties_cmd_tbl_ptr = modem_ties_base;
            goto command;
        }
        break;
    case TIES_PLUS:
        if (value == 'F') {
            modem_ties_phase = TIES_F;
        } else {
            goto invalid;
        }
        break;
    case TIES_F:
    case 8:
    default:
        break;
    }
    goto valid;
invalid:
    return 0;
valid:
    return 1;
}

char modem_ties_read_command_prefix(unsigned char value)
{
    switch (value) {
    case '&':
        ties_cmd_tbl_ptr = modem_ties_amp;
        break;
    case '%':
        ties_cmd_tbl_ptr = modem_ties_percent;
        break;
    case '*':
        ties_cmd_tbl_ptr = modem_ties_star;
        break;
    case '\\':
        ties_cmd_tbl_ptr = modem_ties_slash;
        break;
    case '@':
        ties_cmd_tbl_ptr = modem_ties_at;
        break;
    case '+':
        modem_ties_phase = TIES_PLUS;
        break;
    default:
        return 0;
    }
    return 1;
}

char modem_ties_read_command_argument(unsigned char value, unsigned char *number)
{
    unsigned char i;
    unsigned char result;
    if (value >= '0' && value <= '9') {
        return 0;
    }
    i = ties_cmd_ptr - 2;
    while (ties_cmd_buff[i] >= '0' && ties_cmd_buff[i] <= '9') {
        --i;
    }
    do {
        ++i;
    } while (ties_cmd_buff[i] == '0');
    result = 0;
    while (ties_cmd_buff[i] >= '0' && ties_cmd_buff[i] <= '9') {
        result = (result * 10) + ties_cmd_buff[i] - '0';
        ++i;
    }
    *number = result;
    return 1;
}

void modem_ties_restart_parser(void)
{
    modem_ties_phase = TIES_COMMAND;
    ties_cmd_ptr = 0;
    ties_cmd_tbl_ptr = modem_ties_base;
}

void modem_tci_service_timers(void)
{
    if (modem_timer_at_4k8) {
        ++TIM_208US;
        if (++prsc_100 != 10) {
            return;
        }
        prsc_100 = 0;
    }
    if ((*(volatile unsigned char *)(modem_bmr_registers + (16))) & 0x10) {
        if (!((*(volatile unsigned char *)(modem_bmr_registers + (16))) & 0x20)) {
            if (modem_dte_test_tx_empty(0)) {
                (*(volatile unsigned char *)(modem_bmr_registers + (16))) |= 0x20;
                modem_setup_timer(&dcd_timer, (*(unsigned char *)(modem_s_registers + (9))) * 10);
            }
        } else if (modem_timer_expired(dcd_timer)) {
            modem_dte_set_dcd(0);
            if ((*(unsigned char *)(modem_s_registers + (21))) & 2) {
                modem_dte_set_dsr(0);
            }
            (*(volatile unsigned char *)(modem_bmr_registers + (16))) &= 0xce;
        }
    }
    modem_session_tick_timeout();
}

void modem_tci_send_response(void)
{
    if (modem_cmd_response_buffer[0] == 16) {
        (*(volatile unsigned char *)(modem_bmr_registers + (14))) |= 0x10;
    }
    if (modem_cmd_response_buffer[0] == 5) {
        if (modem_maintain_phase == MAINTAIN_ONLINE) {
            modem_cmd_stop_data();
            modem_connect_established();
        }
    } else if (modem_cmd_response_buffer[0] == 6) {
        if (modem_maintain_phase == MAINTAIN_ONLINE && !modem_carrier_off) {
            (*(volatile unsigned char *)(modem_bmr_registers + (7))) |= 0x80;
        }
    } else if (modem_cmd_response_buffer[0] == 19) {
        (*(unsigned char *)(modem_s_registers + (45))) = 19;
        (*(volatile unsigned char *)(modem_bmr_registers + (7))) |= 0x80;
    }
}
