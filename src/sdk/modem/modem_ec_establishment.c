/* @unit 0c2f2da4-0c2f3d0c @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
typedef unsigned long size_t;
extern void *memset(void *s, int c, size_t n);
extern Uint8 modem_mnp_bit_oriented_mode;
extern Uint16 length, frame_size;
extern Uint16 modem_mnp_async_in_cntr_bak;
extern Uint8 *modem_mnp_async_in_pntr_bak;
extern Uint16 modem_mnp_async_in_cntr;
extern Uint8 *modem_mnp_async_in_pntr, *octet_buff_pntr;
struct v42bis_dictionary_storage {
    Uint8 symbols[2 * 1024];
    Uint16 encode_parent[1024], encode_child[1024];
    Uint16 encode_sibling[1024], decode_parent[1024];
    Uint16 decode_child[1024], decode_sibling[1024];
};
union modem_compression_storage {
    struct v42bis_dictionary_storage dictionary;
    struct {
        Uint16 count;
        Uint8 data[(14 * 1024) - 2];
    } fallback;
    Uint8 bytes[(14 * 1024)];
};
extern union modem_compression_storage modem_v42bis_common_buffer;
extern Uint8 modem_dce_get_rx_data(Uint8 **data, Uint16 *length);
extern void modem_dce_rx_data_done(void);
extern Uint16 modem_dce_set_tx_data(Uint8 **data);
extern void modem_dce_tx_data_done(Uint16 length, char unused);
extern void modem_reset_first_tx_queue(void);
extern void modem_reset_second_tx_queue(void);
extern Uint8 modem_dce_tx_buffer_empty(void);
extern Uint16 modem_dte_provide_tx_buffer(Uint8 **data);
extern void modem_dte_finish_tx_data(Uint16 length);
enum establishment_phase {
    INITIALIZE,
    WAIT_TO_ORIGINATE,
    DETECT_PATTERN,
    REPEAT_ANSWER_PATTERN,
    SEND_FLAGS,
    NEGOTIATE_LAPM,
    START_FALLBACK,
    WAIT_FALLBACK,
    DRAIN_LINE,
    FINISH_LINK
};
extern Uint8 modem_ec_estab_phase;
extern Uint8 modem_ec_char_detected, modem_ec_detect_cnt, previous_char;
extern Uint8 modem_ec_mdp_sent, modem_ec_v42_call_no_odp;
extern Uint32 modem_ec_invalid_data_timer;
extern Uint8 modem_ec_previous_ois_28;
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
extern Uint8 modem_bmr_registers[33];
extern Uint8 modem_ois_registers[29];
extern Uint8 modem_scm_main_phase;
extern Uint16 modem_req_link;
extern Uint8 modem_status_bits;
extern struct EcdcStatistics modem_ecdc_statistic_info;
extern void modem_setup_timer(Uint32 *deadline, Uint32 ticks);
extern char modem_timer_expired(Uint32 deadline);
extern void modem_link_made(void);
extern void modem_configure_dce(Uint8 mode);
extern void modem_clear_ec_ram(void);
extern void modem_v42_service(void);
extern Uint8 modem_tm_buffer[4096];
extern Uint8 *modem_reset_range_start, *modem_tm_top_ptr, *modem_reset_range_end, *modem_tm_write_ptr, *modem_tm_shadow_ptr;
extern Uint16 modem_tm_cnt, modem_tm_lnt, modem_tm_cnt_shadow;
extern Uint8 modem_rr_buffer[4096];
extern Uint8 *modem_rr_top_ptr, *modem_rr_read_ptr, *modem_rr_write_ptr, *modem_rr_shadow_ptr;
extern Uint16 modem_rr_cnt, modem_rr_cnt_shadow;
extern Uint8 modem_v42_srej_buffer[1036];
extern Uint8 *modem_v42_srej_buff_topp, *srej_buff_read, *srej_buff_write;
extern Uint8 *rm_read_temp, *modem_tm_read_temp;
extern Uint16 modem_v42_retrans_array[2 * 128];
extern Uint16 *modem_reset_delta_out, *modem_reset_table, rm_frame_length;
extern Uint32 modem_v42_timer_t401_max, timer_t401_offset, timer_t403_offset;
extern Uint8 timer_t401_run, timer_t403_run, modem_v42_n400, retransmission_count;
extern Uint8 remote_busy, own_busy, break_type, modem_ans_org, tr_full;
extern Uint8 recover_with_rej, xid_sent, modem_v42_xid_rec, sabme_sent;
extern Uint16 modem_v42_n401_tx, modem_v42_n401_tx_init, modem_v42_n401_rx, modem_v42_n401_rx_init;
extern Uint8 modem_v42_win_k_tx, modem_v42_win_k_rx, modem_v42_win_k_tx_init, modem_v42_win_k_rx_init, win_k_tx_used;
extern Uint32 modem_ec_estab_timer;
extern Uint8 seq, adj_cnt, num_adj_obsv, modem_v42_countx, received_work;
extern Uint8 lapm_established, modem_v42bis_accept, get_ready;
extern Uint16 modem_v42bis_p0, modem_v42bis_p0_init, modem_v42bis_p1, modem_v42bis_p1_init, modem_v42bis_p2, modem_v42bis_p2_init;
extern Uint8 modem_v42_crc_init, modem_v42_crc, modem_v42_s_rej_init, modem_v42_s_rej, modem_v42_loopb_init, modem_v42_loopb;
extern Uint8 overflow_buffer[28], modem_v42_overflow_read,
    modem_v42_overflow_write, modem_v42_overflow_cnt;
enum detected_pattern {
    NO_PATTERN,
    ORIGINATOR_PATTERN,
    ANSWER_PATTERN,
    NO_LAPM_PATTERN,
    ALTERNATE_PATTERN,
    LAPM_FLAGS
};
enum { DETECTION_BLOCK = 128 };
enum {
    DC1_EVEN = 0x11,
    DC1_ODD = 0x91,
    DETECTION_CHAR_NUL = 0,
    DETECTION_CHAR_C = 0x43,
    DETECTION_CHAR_E = 0x45,
    DETECTION_CHAR_M = 0x4d,
    FLAG_CHAR = 0x7e,
    FLAG_CHAR_SHIFTED = 0x3f
};
enum { ODP_COUNT = 4, ADP_COUNT = 2, NO_LAPM_COUNT = 4, FLAGS_COUNT = 32 };
enum {
    ORIGINATE_DELAY = 10,
    FLAGS_TICKS = 20,
    FINISH_TICKS = 50,
    REPEAT_TICKS = 100,
    ANSWER_DETECT_TICKS = 500,
    NEGOTIATE_TICKS = 1200,
    DETECTION_UNIT = 5
};
extern Uint8 modem_ec_char_detected, modem_ec_detect_cnt;
extern Uint8 previous_char;
extern Uint8 modem_ec_previous_detection_byte;
void modem_ec_estab(void);
void modem_init_ec_estab(void);
void modem_v42_detection_phase(void);
void modem_rx_v42_detection_char(void);
void modem_send_hdlc_flags(void);
void modem_v42_establishment_phase(void);
void modem_drop_the_link(void);
void modem_fallback(void);
void modem_fb_char_buff_data(void);
void modem_analyse_rx_data(void);
void modem_send_buffered_data(void);
void modem_tx_v42_detection_char(unsigned char first, unsigned char second);
void modem_rec_odp_adp(unsigned char byte);
void modem_init_v42_hand_shake(void);
void modem_set_dce_in_hdlc_mode(void);
void modem_user_send_buff_data(unsigned char *data, unsigned short count);

void modem_ec_estab(void)
{
    Uint8 *registers = modem_bmr_registers;
    if (modem_status_bits & 0x20) {
        modem_status_bits &= ~0x20;
        modem_drop_the_link();
        return;
    }
    if (modem_ec_previous_ois_28 != (*(Uint8 *)(modem_ois_registers + (28)))) {
        modem_v42bis_common_buffer.bytes[0] = 0;
        modem_v42bis_common_buffer.bytes[1] = 0;
        switch (modem_ec_estab_phase) {
        case WAIT_TO_ORIGINATE:
            modem_setup_timer(&modem_ec_estab_timer, ORIGINATE_DELAY);
            break;
        case DETECT_PATTERN:
            if (!((*(Uint8 *)(modem_ois_registers + (3))) & 0xf8)) {
                modem_setup_timer(&modem_ec_estab_timer, ((Uint32)0 - 256));
            } else if (!modem_ans_org && (modem_req_link & 0x80)) {
                modem_setup_timer(&modem_ec_estab_timer, ANSWER_DETECT_TICKS);
            } else {
                modem_setup_timer(&modem_ec_estab_timer,
                            (((*(Uint8 *)(modem_ois_registers + (3))) & 0xf8) >> 3) * DETECTION_UNIT);
            }
            break;
        case REPEAT_ANSWER_PATTERN:
            modem_setup_timer(&modem_ec_estab_timer, REPEAT_TICKS);
            break;
        case SEND_FLAGS:
            modem_setup_timer(&modem_ec_estab_timer, FLAGS_TICKS);
            break;
        case NEGOTIATE_LAPM:
            modem_setup_timer(&modem_ec_estab_timer, NEGOTIATE_TICKS);
            break;
        case START_FALLBACK:
            if ((modem_req_link & 0x40) &&
                modem_ec_char_detected != ALTERNATE_PATTERN) {
                modem_setup_timer(&modem_ec_estab_timer, ((*(Uint8 *)(modem_ois_registers + (3))) >> 3) * DETECTION_UNIT);
            } else {
                modem_setup_timer(&modem_ec_estab_timer, 0);
            }
            break;
        case WAIT_FALLBACK:
            modem_setup_timer(&modem_ec_estab_timer, 0);
            break;
        default:
            break;
        }
    }
    modem_ec_previous_ois_28 = (*(Uint8 *)(modem_ois_registers + (28)));
    switch (modem_ec_estab_phase) {
    case INITIALIZE:
        if ((modem_req_link & 0x04) && (modem_req_link & 0x40)) {
            modem_ec_estab_phase = WAIT_TO_ORIGINATE;
            modem_setup_timer(&modem_ec_estab_timer, ORIGINATE_DELAY);
        } else {
            modem_init_ec_estab();
        }
        memset(&modem_ecdc_statistic_info, 0, sizeof(modem_ecdc_statistic_info));
        break;
    case WAIT_TO_ORIGINATE:
        if (modem_timer_expired(modem_ec_estab_timer)) {
            modem_init_ec_estab();
        }
        break;
    case DETECT_PATTERN:
        modem_v42_detection_phase();
        break;
    case REPEAT_ANSWER_PATTERN:
        modem_rx_v42_detection_char();
        if (*(Uint8 *)(registers + 29) & 8) {
            *(Uint8 *)(registers + 27) = 0;
            modem_setup_timer(&modem_ec_estab_timer, 0);
            modem_ec_estab_phase = START_FALLBACK;
            break;
        }
        if (modem_ec_char_detected == LAPM_FLAGS || modem_timer_expired(modem_ec_estab_timer)) {
            Uint8 *control = (Uint8 *)(registers + 27);
            *control &= 0xfe;
            *control |= 0x80;
            modem_setup_timer(&modem_ec_estab_timer, NEGOTIATE_TICKS);
            modem_set_dce_in_hdlc_mode();
            modem_ec_estab_phase = NEGOTIATE_LAPM;
        } else {
            modem_tx_v42_detection_char(DETECTION_CHAR_C, DETECTION_CHAR_E);
        }
        break;
    case SEND_FLAGS:
        modem_send_hdlc_flags();
        break;
    case NEGOTIATE_LAPM:
        modem_v42_establishment_phase();
        break;
    case START_FALLBACK:
    case WAIT_FALLBACK:
        modem_fallback();
        break;
    case DRAIN_LINE:
        if ((char)modem_dce_tx_buffer_empty()) {
            modem_setup_timer(&modem_ec_estab_timer, FINISH_TICKS);
            modem_ec_estab_phase = FINISH_LINK;
        }
        break;
    case FINISH_LINK:
        modem_rx_v42_detection_char();
        if (modem_timer_expired(modem_ec_estab_timer) || !modem_ans_org ||
            modem_ec_char_detected == LAPM_FLAGS) {
            if (modem_mnp_bit_oriented_mode) {
                modem_set_dce_in_hdlc_mode();
            }
            modem_link_made();
        }
        break;
    }
    if (*(Uint8 *)(registers + 25) & 0x80) {
        modem_fallback();
    }
}

void modem_init_ec_estab(void)
{
    (*(volatile Uint8 *)(modem_bmr_registers + (23))) = 0;
    (*(volatile Uint8 *)(modem_bmr_registers + (25))) &= 0x37;
    (*(volatile Uint8 *)(modem_bmr_registers + (27))) = 0;
    (*(volatile Uint8 *)(modem_bmr_registers + (28))) &= 0x18;
    (*(volatile Uint8 *)(modem_bmr_registers + (29))) = 0x10;
    modem_clear_ec_ram();
    modem_ec_char_detected = NO_PATTERN;
    modem_ec_detect_cnt = 0;
    modem_v42_countx = 0;
    modem_ec_mdp_sent = 0;
    modem_v42bis_common_buffer.bytes[0] = 0;
    modem_v42bis_common_buffer.bytes[1] = 0;
    if (!(modem_req_link & 0x80) || (modem_req_link & 0x04)) {
        modem_init_v42_hand_shake();
        modem_ec_v42_call_no_odp = 0;
        if (!(modem_req_link & 0x02) && !(modem_req_link & 0x01) &&
            (modem_req_link & 0x40) && !((*(Uint8 *)(modem_ois_registers + (9))) & 0x40)) {
            modem_ec_v42_call_no_odp = 1;
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) |= 0x80;
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) &= 0xfe;
            modem_set_dce_in_hdlc_mode();
            modem_setup_timer(&modem_ec_estab_timer, FLAGS_TICKS);
            modem_ec_estab_phase = SEND_FLAGS;
        } else {
            modem_configure_dce(100);
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) |= 1;
            modem_mnp_async_in_cntr = 0;
            modem_mnp_async_in_cntr_bak = 0;
            if (!((*(Uint8 *)(modem_ois_registers + (3))) & 0xf8)) {
                modem_setup_timer(&modem_ec_estab_timer, ((Uint32)0 - 256));
            } else if (!modem_ans_org && (modem_req_link & 0x80)) {
                modem_setup_timer(&modem_ec_estab_timer, ANSWER_DETECT_TICKS);
            } else {
                modem_setup_timer(&modem_ec_estab_timer,
                            (((*(Uint8 *)(modem_ois_registers + (3))) & 0xf8) >> 3) * DETECTION_UNIT);
            }
            modem_ec_estab_phase = DETECT_PATTERN;
        }
    } else if (modem_req_link & 0x02) {
        if (modem_req_link & 0x40) {
            modem_setup_timer(&modem_ec_estab_timer, ((*(Uint8 *)(modem_ois_registers + (3))) >> 3) * DETECTION_UNIT);
        } else {
            modem_setup_timer(&modem_ec_estab_timer, 0);
        }
        modem_ec_estab_phase = START_FALLBACK;
    }
}

void modem_v42_detection_phase(void)
{
    if (modem_ans_org) {
        modem_tx_v42_detection_char(DC1_ODD, DC1_EVEN);
        modem_rx_v42_detection_char();
        if (modem_ec_char_detected == ALTERNATE_PATTERN) {
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) = 0;
            modem_setup_timer(&modem_ec_estab_timer, 0);
            modem_ec_estab_phase = START_FALLBACK;
        } else if (modem_ec_char_detected == ANSWER_PATTERN ||
                   modem_ec_char_detected == LAPM_FLAGS) {
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) &= 0xfe;
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) |= 0x80;
            modem_setup_timer(&modem_ec_estab_timer, FLAGS_TICKS);
            modem_set_dce_in_hdlc_mode();
            modem_ec_estab_phase = SEND_FLAGS;
        } else if (modem_ec_char_detected == NO_LAPM_PATTERN) {
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) |= 8;
            modem_fallback();
            return;
        }
    } else {
        modem_rx_v42_detection_char();
        if ((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 8) {
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) = 0;
            modem_setup_timer(&modem_ec_estab_timer, 0);
            modem_ec_estab_phase = START_FALLBACK;
            return;
        }
        if (modem_ec_char_detected == ORIGINATOR_PATTERN || modem_v42_countx) {
            if (modem_req_link & 0x80) {
                if (((*(Uint8 *)(modem_ois_registers + (10))) & 0x10) && !modem_ec_mdp_sent) {
                    if (modem_v42_countx < 10) {
                        modem_tx_v42_detection_char(DETECTION_CHAR_M,
                                              DETECTION_CHAR_E);
                    } else {
                        modem_ec_mdp_sent = 1;
                        modem_v42_countx = 0;
                        modem_tx_v42_detection_char(DETECTION_CHAR_C,
                                              DETECTION_CHAR_E);
                    }
                } else {
                    modem_tx_v42_detection_char(DETECTION_CHAR_C, DETECTION_CHAR_E);
                }
            } else {
                modem_tx_v42_detection_char(DETECTION_CHAR_NUL, DETECTION_CHAR_E);
            }
        }
        if (modem_ec_char_detected == LAPM_FLAGS || modem_v42_countx > 21) {
            if (modem_req_link & 0x80) {
                if (modem_ec_char_detected != LAPM_FLAGS) {
                    modem_setup_timer(&modem_ec_estab_timer, REPEAT_TICKS);
                    modem_ec_estab_phase = REPEAT_ANSWER_PATTERN;
                } else {
                    (*(volatile Uint8 *)(modem_bmr_registers + (27))) &= 0xfe;
                    (*(volatile Uint8 *)(modem_bmr_registers + (27))) |= 0x80;
                    modem_setup_timer(&modem_ec_estab_timer, NEGOTIATE_TICKS);
                    modem_set_dce_in_hdlc_mode();
                    modem_ec_estab_phase = NEGOTIATE_LAPM;
                }
            } else {
                modem_fallback();
            }
        }
    }
    if (modem_timer_expired(modem_ec_estab_timer)) {
        if (modem_req_link & 0x01) {
            modem_fallback();
        } else {
            (*(volatile Uint8 *)(modem_bmr_registers + (27))) |= 0x80;
            modem_setup_timer(&modem_ec_estab_timer, NEGOTIATE_TICKS);
            modem_set_dce_in_hdlc_mode();
            modem_ec_estab_phase = NEGOTIATE_LAPM;
        }
    }
}

void modem_rx_v42_detection_char(void)
{
    Uint8 pattern = modem_ec_char_detected;
    if (!modem_mnp_async_in_cntr_bak) {
        modem_dce_get_rx_data(&modem_mnp_async_in_pntr, &modem_mnp_async_in_cntr);
        modem_mnp_async_in_cntr_bak = modem_mnp_async_in_cntr;
        modem_mnp_async_in_pntr_bak = modem_mnp_async_in_pntr;
    }
    if (!modem_mnp_async_in_cntr_bak) {
        return;
    }
    while (pattern == modem_ec_char_detected && modem_mnp_async_in_cntr_bak) {
        modem_rec_odp_adp(*modem_mnp_async_in_pntr_bak++);
        modem_mnp_async_in_cntr_bak--;
    }
    if (modem_mnp_async_in_cntr_bak == 0) {
        if ((!modem_ans_org && (modem_req_link & 0x02)) ||
            modem_ec_estab_phase == WAIT_FALLBACK) {
            modem_mnp_async_in_cntr_bak = modem_mnp_async_in_cntr;
            modem_mnp_async_in_pntr_bak = modem_mnp_async_in_pntr;
        }
        modem_fb_char_buff_data();
        modem_dce_rx_data_done();
    }
}

void modem_send_hdlc_flags(void)
{
    if (modem_timer_expired(modem_ec_estab_timer)) {
        modem_setup_timer(&modem_ec_estab_timer, NEGOTIATE_TICKS);
        modem_ec_estab_phase = NEGOTIATE_LAPM;
    }
}

void modem_v42_establishment_phase(void)
{
    modem_v42_service();
    if ((*(volatile Uint8 *)(modem_bmr_registers + (27))) & 0x02) {
        (*(volatile Uint8 *)(modem_bmr_registers + (27))) = 0;
        modem_drop_the_link();
    }
    if ((*(volatile Uint8 *)(modem_bmr_registers + (27))) & 0x10) {
        modem_link_made();
    }
    if (!(modem_req_link & 0x08) && modem_timer_expired(modem_ec_estab_timer)) {
        (*(volatile Uint8 *)(modem_bmr_registers + (27))) = 0;
        modem_ecdc_statistic_info.link_end = 1;
        modem_drop_the_link();
    }
}

void modem_drop_the_link(void)
{
    if (modem_status_bits & 0x02) {
        modem_fallback();
        return;
    }
    (*(volatile Uint8 *)(modem_bmr_registers + (27))) &= 8;
    (*(volatile Uint8 *)(modem_bmr_registers + (29))) = 0;
    (*(volatile Uint8 *)(modem_bmr_registers + (25))) = 0x7f;
    modem_scm_main_phase = 0;
}

void modem_fallback(void)
{
    if (modem_status_bits & 0x02) {
        modem_req_link |= 0x01;
    }
    (*(volatile Uint8 *)(modem_bmr_registers + (27))) &= 8;
    (*(volatile Uint8 *)(modem_bmr_registers + (29))) = 0;
    (*(volatile Uint8 *)(modem_bmr_registers + (25))) = 0x7f;
    if (!(modem_req_link & (0x01 | 0x10))) {
        modem_drop_the_link();
        modem_ecdc_statistic_info.link_end = 1;
    } else {
        if (!(modem_req_link & 0x10) && ((*(Uint8 *)(modem_ois_registers + (1))) & 0x40)) {
            modem_send_buffered_data();
        }
        modem_link_made();
    }
}

void modem_fb_char_buff_data(void)
{
    if (!((*(volatile Uint8 *)(modem_bmr_registers + (29))) & 8) &&
        ((*(Uint8 *)(modem_ois_registers + (1))) & (0x40 | 0x80)) &&
        !((*(volatile Uint8 *)(modem_bmr_registers + (25))) & 0x80) && (modem_req_link & 0x01) &&
        modem_timer_expired(modem_ec_invalid_data_timer) && (modem_ans_org || !modem_v42_countx)) {
        if ((modem_mnp_async_in_cntr_bak = modem_mnp_async_in_cntr) != 0) {
            modem_mnp_async_in_pntr_bak = modem_mnp_async_in_pntr;
            modem_analyse_rx_data();
            modem_mnp_async_in_pntr_bak = modem_mnp_async_in_pntr;
            modem_mnp_async_in_cntr_bak = 0;
        }
    }
}

void modem_analyse_rx_data(void)
{
    Uint8 terminator;
    Uint16 limit;
    Uint16 count;
    Uint8 *data;
    Uint16 *header;
    union modem_compression_storage *buffer;
    if ((*(Uint8 *)(modem_ois_registers + (1))) & 0x80) {
        terminator = (*(Uint8 *)(modem_ois_registers + (2))) & 0x7f;
    } else {
        terminator = 0x80;
    }
    if ((*(Uint8 *)(modem_ois_registers + (1))) & 0x40) {
        limit = 512;
    } else {
        limit = 4000;
    }
    buffer = &modem_v42bis_common_buffer;
    data = buffer->fallback.data;
    header = &buffer->fallback.count;
    count = *header;
    while (modem_mnp_async_in_cntr_bak--) {
        if ((*modem_mnp_async_in_pntr_bak & 0x7f) != DC1_EVEN) {
            data[count++] = *modem_mnp_async_in_pntr_bak;
        }
        if ((*modem_mnp_async_in_pntr_bak++ & 0x7f) == terminator ||
            count > limit) {
            (*(volatile Uint8 *)(modem_bmr_registers + (25))) |= 0x80;
        }
    }
    modem_mnp_async_in_cntr_bak = 0;
    *header = count;
}

void modem_send_buffered_data(void)
{
    Uint16 *header = &modem_v42bis_common_buffer.fallback.count;
    if (*header) {
        Uint16 count = *header++;
        modem_user_send_buff_data((Uint8 *)header, count);
    }
}

void modem_tx_v42_detection_char(unsigned char first, unsigned char second)
{
    Uint8 *data;
    Uint8 count;
    if (modem_dce_set_tx_data(&data)) {
        for (count = 0; count < (Uint8)DETECTION_BLOCK; count++) {
            if (modem_v42_countx++ % 2) {
                *data++ = first;
            } else {
                *data++ = second;
            }
        }
        modem_dce_tx_data_done(count, 1);
    }
}

void modem_rec_odp_adp(unsigned char byte)
{
    Uint8 old_count = modem_ec_detect_cnt;
    switch (byte) {
    case DC1_EVEN:
        if (modem_ec_previous_detection_byte == DC1_ODD) {
            modem_ec_detect_cnt++;
        }
        break;
    case DC1_ODD:
        if (modem_ec_previous_detection_byte == DC1_EVEN) {
            if (modem_ec_detect_cnt++ >= ODP_COUNT) {
                modem_ec_char_detected = ORIGINATOR_PATTERN;
            }
        }
        break;
    case DETECTION_CHAR_E:
        if (modem_ec_previous_detection_byte == DETECTION_CHAR_C ||
            modem_ec_previous_detection_byte == DETECTION_CHAR_NUL ||
            modem_ec_previous_detection_byte == DETECTION_CHAR_M) {
            modem_ec_detect_cnt++;
        }
        break;
    case DETECTION_CHAR_C:
        if (modem_ec_previous_detection_byte == DETECTION_CHAR_E) {
            if (modem_ec_detect_cnt++ >= ADP_COUNT) {
                modem_ec_char_detected = ANSWER_PATTERN;
            }
        }
        break;
    case DETECTION_CHAR_NUL:
        if (modem_ec_previous_detection_byte == DETECTION_CHAR_E) {
            if (modem_ec_detect_cnt++ >= NO_LAPM_COUNT) {
                modem_ec_char_detected = NO_LAPM_PATTERN;
            }
        }
        break;
    case DETECTION_CHAR_M:
        if (modem_ec_previous_detection_byte == DETECTION_CHAR_E) {
            if (((*(Uint8 *)(modem_ois_registers + (10))) & 0x30) && modem_ec_detect_cnt++ >= ADP_COUNT) {
                modem_ec_char_detected = ALTERNATE_PATTERN;
            }
        }
        break;
    case FLAG_CHAR_SHIFTED:
        if (modem_ec_previous_detection_byte == FLAG_CHAR) {
            modem_ec_detect_cnt++;
        }
        break;
    case FLAG_CHAR:
        if (modem_ec_previous_detection_byte == FLAG_CHAR_SHIFTED) {
            if (modem_ec_detect_cnt++ >= FLAGS_COUNT) {
                modem_ec_char_detected = LAPM_FLAGS;
            }
        }
        break;
    }
    modem_ec_previous_detection_byte = byte;
    if (old_count == modem_ec_detect_cnt) {
        modem_ec_detect_cnt = 0;
    }
}

void modem_init_v42_hand_shake(void)
{
    Uint8 dictionary;
    modem_v42_xid_rec = 0;
    modem_v42_timer_t401_max = (((*(Uint8 *)(modem_ois_registers + (8))) & 0x3f) * 10) + 400;
    modem_v42bis_p0 = ((*(Uint8 *)(modem_ois_registers + (11))) & 0x0c) >> 2;
    dictionary = (*(Uint8 *)(modem_ois_registers + (19))) & 0xc0;
    if (dictionary == 0) {
        modem_v42bis_p1 = 512;
    } else if (dictionary == 0x40) {
        modem_v42bis_p1 = 1024;
    } else if (dictionary == 0x80) {
        modem_v42bis_p1 = 2048;
    } else {
        modem_v42bis_p1 = 1024;
    }
    if (modem_v42bis_p1 > 1024) {
        modem_v42bis_p1 = 1024;
    }
    modem_v42bis_p2 = ((*(Uint8 *)(modem_ois_registers + (19))) & ~0xc0) + 6;
    modem_v42bis_accept = 0;
    if ((*(Uint8 *)(modem_ois_registers + (8))) & 0x80) {
        modem_v42_s_rej = 0x04;
    } else {
        modem_v42_s_rej = 0;
    }
    if ((*(Uint8 *)(modem_ois_registers + (8))) & 0x40) {
        modem_v42_crc = 1;
    } else {
        modem_v42_crc = 0;
    }
    if ((*(Uint8 *)(modem_ois_registers + (9))) & 0x80) {
        modem_v42_loopb = 0x20;
    } else {
        modem_v42_loopb = 0;
    }
    modem_v42_n400 = ((*(Uint8 *)(modem_ois_registers + (0))) & 0xf0) >> 4;
    modem_v42_n401_tx = (*(Uint8 *)(modem_ois_registers + (1))) & 0x30;
    modem_v42_n401_tx = (modem_v42_n401_tx << 2) + 64;
    modem_v42_n401_rx = modem_v42_n401_tx;
    modem_v42_win_k_tx = (*(Uint8 *)(modem_ois_registers + (9))) & 0x1f;
    if (modem_v42_win_k_tx < 15) {
        modem_v42_win_k_rx = 15;
    } else {
        modem_v42_win_k_rx = modem_v42_win_k_tx;
    }
    if (modem_req_link & 0x40) {
        modem_ans_org = 1;
    } else {
        modem_ans_org = 0;
    }
    modem_v42bis_p0_init = modem_v42bis_p0;
    modem_v42bis_p1_init = modem_v42bis_p1;
    modem_v42bis_p2_init = modem_v42bis_p2;
    modem_v42_s_rej_init = modem_v42_s_rej;
    modem_v42_crc_init = modem_v42_crc;
    modem_v42_loopb_init = modem_v42_loopb;
    modem_v42_n401_rx_init = modem_v42_n401_rx;
    modem_v42_n401_tx_init = modem_v42_n401_tx;
    modem_v42_win_k_tx_init = modem_v42_win_k_tx;
    modem_v42_win_k_rx_init = modem_v42_win_k_rx;
    modem_rr_cnt = 0;
    modem_rr_read_ptr = modem_rr_buffer;
    modem_rr_write_ptr = modem_rr_buffer;
    modem_rr_top_ptr = modem_rr_buffer + 4096 - 1;
    modem_rr_shadow_ptr = modem_rr_buffer;
    modem_rr_cnt_shadow = 0;
    modem_tm_lnt = 4096;
    modem_tm_cnt = 0;
    modem_reset_range_start = modem_tm_buffer;
    modem_reset_range_end = modem_reset_range_start;
    modem_tm_write_ptr = modem_reset_range_start;
    modem_tm_top_ptr = modem_reset_range_start + 4096 - 1;
    modem_tm_shadow_ptr = modem_reset_range_start;
    modem_tm_cnt_shadow = 0;
    modem_tm_read_temp = modem_reset_range_start;
    modem_reset_delta_out = modem_v42_retrans_array;
    modem_reset_table = modem_v42_retrans_array + 128;
    *modem_reset_delta_out = 0;
    modem_v42_srej_buff_topp = modem_v42_srej_buffer + 1036 - 1;
    modem_v42_overflow_read = modem_v42_overflow_write = modem_v42_overflow_cnt = 0;
}

void modem_set_dce_in_hdlc_mode(void)
{
    (*(volatile Uint8 *)(modem_bmr_registers + (29))) |= 0x40;
    modem_reset_first_tx_queue();
    modem_reset_second_tx_queue();
    modem_configure_dce(8);
}

void modem_user_send_buff_data(unsigned char *data, unsigned short count)
{
    Uint8 *output;
    Uint16 available;
    Uint16 written;
    while (count) {
        written = 0;
        available = modem_dte_provide_tx_buffer(&output);
        if (available) {
            for (; count && written < available; written++, count--) {
                *output++ = *data++;
            }
            modem_dte_finish_tx_data(written);
        } else {
            return;
        }
    }
}
