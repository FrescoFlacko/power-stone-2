/* @unit 0c2fbc38-0c2fc074 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned int Uint32;
extern Uint32 modem_mnp_host_t401, host_t402, host_t403, host_t404;
extern Uint16 modem_mnp_bps;
extern void modem_cmd_resp_to_host(Uint8 response);
extern Uint8 modem_cmd_response_buffer[8];
extern Uint8 modem_tm_buffer[4096];
extern Uint8 *modem_reset_range_start, *TM_TOPP, *TM_READ, *TM_WRITE, *tm_shadow_ptr;
extern Uint16 modem_tm_cnt, tm_lnt, tm_cnt_shadow;
extern Uint8 modem_rr_buffer[4096];
extern Uint16 modem_rr_cnt, rr_cnt_shadow;
extern Uint8 modem_v42_srej_buffer[1036];
extern Uint16 modem_v42_srej_buff_cntr, modem_v42_srej_frame_length;
extern Uint8 modem_v42_vs_srej, modem_v42_srej_condition, modem_v42_srej_to_send, modem_v42_srej_on;
extern Uint16 modem_tm_cnt_temp;
extern Uint16 *tm_frame_address, *tm_frame_length, modem_v42_rm_frame_length;
extern Uint8 modem_v42_ch, modem_v42_ns_rx, modem_v42_nr_rx, modem_reset_71, modem_reset_72, modem_reset_73, modem_reset_74;
extern Uint8 modem_v42_nrb_tx, modem_v42_vrb, modem_v42_vsb, modem_v42_nsb_tx, modem_v42_tx_brk, modem_v42_fn;
extern Uint32 modem_v42_timer_t401_max, modem_reset_clock, modem_v42_timer_t403_offset;
extern Uint32 modem_v42_timer_test_offset;
extern Uint8 modem_v42_timer_t401_run, modem_v42_timer_t403_run, modem_v42_n400, modem_v42_retransmission_count;
extern Uint8 modem_reset_90, modem_reset_91, modem_v42_pf_rx, modem_v42_cr_rx, modem_reset_94, modem_reset_95;
extern Uint8 modem_v42_tx_address, modem_v42_break_handling_option_s, modem_v42_break_handling_option_d;
extern Uint8 modem_v42_break_sequence_number_rx, modem_v42_break_length, modem_v42_tx_break_length;
extern Uint8 modem_v42_break_option, modem_v42_brk_sent, modem_v42_destructive, modem_v42_break_or_sabme_sent;
extern Uint8 modem_v42_same_nr_as_previous, modem_reset_a1, modem_v42_reject_condition;
extern Uint8 modem_reset_a3, modem_reset_a4, modem_v42_break_type, modem_ans_org, modem_v42_tr_full;
extern Uint8 modem_v42_recover_with_rej, modem_reset_a9, modem_v42_xid_rec, modem_v42_sabme_sent;
extern Uint8 modem_reset_ac, modem_v42_no_connect_possible, modem_v42_disc_sent, modem_v42_test_sent;
extern Uint8 modem_v42_remote_is_mma;
extern Uint8 modem_v42_group_length, modem_v42_group_identifier, modem_v42_parameter_identifier,
    modem_v42_parameter_length;
extern Uint16 modem_v42_n401_tx, modem_v42_n401_tx_init, modem_v42_n401_rx, modem_v42_n401_rx_init;
extern Uint8 modem_v42_win_k_tx, modem_v42_win_k_rx, modem_v42_win_k_tx_init, modem_v42_win_k_rx_init, modem_v42_win_k_tx_used;
extern Uint8 modem_v42_hdlc[4];
extern Uint32 modem_ec_estab_timer;
extern Uint8 modem_v42_seq, modem_v42_adj_cnt, modem_v42_num_adj_obsv, modem_v42_countx, modem_v42_received_work;
extern Uint8 modem_v42_comp, modem_v42_comp_val1, modem_v42_comp_val2, modem_v42_comp_val2a, modem_v42_valid_tx;
extern Uint8 modem_v42_lapm_established, modem_v42bis_accept, modem_v42_get_ready;
extern Uint16 modem_v42bis_p0, modem_v42bis_p0_init, modem_v42bis_p1, modem_v42bis_p1_init, modem_v42bis_p2, modem_v42bis_p2_init;
extern Uint8 modem_v42_crc_init, modem_v42_crc, modem_v42_s_rej_init, modem_v42_s_rej, modem_v42_loopb_init, modem_v42_loopb;
extern Uint16 modem_v42_tx_max_packet_size, modem_v42_test_packet_size;
extern Uint16 modem_v42_dce_in_cntr;
extern Uint8 modem_v42bis_encryption, key_string[8], ENCRYPT_KEY[8];
extern Uint16 modem_v42_rx_break_lengths[4];
extern Uint16 modem_v42_tx_break_lengths[4];
void lapm_post_sequence_error(void);
void lapm_post_rej_frame(void);
void lapm_post_test_match(void);
void lapm_post_test_result(unsigned char reason);
void modem_clear_ec_ram(void);
void modem_divide_t401(void);

void lapm_post_sequence_error(void)
{
    modem_cmd_resp_to_host(7);
}

void lapm_post_rej_frame(void)
{
    modem_cmd_resp_to_host(8);
}

void lapm_post_test_match(void)
{
    modem_cmd_resp_to_host(11);
}

void lapm_post_test_result(unsigned char reason)
{
    if (reason == 1) {
        modem_cmd_response_buffer[1] = 1 << 6;
    } else if (reason == 2) {
        modem_cmd_response_buffer[1] = 2 << 6;
    } else {
        modem_cmd_response_buffer[1] = 3 << 6;
    }
    modem_cmd_resp_to_host(12);
}

void modem_clear_ec_ram(void)
{
    int remaining;
    Uint8 *bytes;
    Uint16 *words;
    modem_tm_cnt = 0;
    modem_reset_range_start = modem_tm_buffer;
    bytes = modem_reset_range_start;
    for (remaining = 4096; remaining > 0; remaining--) {
        *bytes++ = 0;
    }
    bytes = modem_rr_buffer;
    for (remaining = 4096; remaining > 0; remaining--) {
        *bytes++ = 0;
    }
    modem_rr_cnt = 0;
    bytes = modem_v42_srej_buffer;
    for (remaining = 1036; remaining > 0; remaining--) {
        *bytes++ = 0;
    }
    modem_v42_srej_buff_cntr = 0;
    modem_v42_srej_frame_length = 0;
    modem_v42_vs_srej = 0;
    modem_v42_srej_condition = 0;
    modem_v42_srej_to_send = 0;
    modem_v42_srej_on = 0;
    modem_tm_cnt_temp = 0;
    modem_v42_rm_frame_length = 0;
    modem_v42_ch = 0;
    modem_v42_ns_rx = 0;
    modem_v42_nr_rx = 0;
    modem_reset_71 = 0;
    modem_reset_72 = 0;
    modem_reset_73 = 0;
    modem_reset_74 = 0;
    modem_v42_nrb_tx = 0;
    modem_v42_vrb = 0;
    modem_v42_vsb = 0;
    modem_v42_nsb_tx = 0;
    modem_v42_tx_brk = 0;
    modem_v42_fn = 0;
    modem_v42_timer_t401_max = 0;
    modem_reset_clock = 0;
    modem_v42_timer_t403_offset = 0;
    modem_v42_timer_test_offset = 0;
    modem_v42_timer_t401_run = 0;
    modem_v42_timer_t403_run = 0;
    modem_v42_n400 = 0;
    modem_v42_retransmission_count = 0;
    modem_reset_90 = 0;
    modem_reset_91 = 0;
    modem_v42_pf_rx = 0;
    modem_v42_cr_rx = 0;
    modem_reset_94 = 0;
    modem_reset_95 = 0;
    modem_v42_tx_address = 0;
    modem_v42_break_handling_option_s = 0;
    modem_v42_break_handling_option_d = 0;
    modem_v42_break_sequence_number_rx = 0;
    modem_v42_break_length = 0;
    modem_v42_tx_break_length = 0;
    modem_v42_break_option = 0;
    modem_v42_brk_sent = 0;
    modem_v42_destructive = 0;
    modem_v42_break_or_sabme_sent = 0;
    modem_v42_same_nr_as_previous = 0;
    modem_reset_a1 = 0;
    modem_v42_reject_condition = 0;
    modem_reset_a3 = 0;
    modem_reset_a4 = 0;
    modem_v42_break_type = 0;
    modem_ans_org = 0;
    modem_v42_tr_full = 0;
    modem_v42_recover_with_rej = 0;
    modem_reset_a9 = 0;
    modem_v42_xid_rec = 0;
    modem_v42_sabme_sent = 0;
    modem_reset_ac = 0;
    modem_v42_no_connect_possible = 0;
    modem_v42_disc_sent = 0;
    modem_v42_test_sent = 0;
    modem_v42_remote_is_mma = 0;
    modem_v42_group_length = 0;
    modem_v42_group_identifier = 0;
    modem_v42_parameter_identifier = 0;
    modem_v42_parameter_length = 0;
    modem_v42_n401_tx = 0;
    modem_v42_n401_tx_init = 0;
    modem_v42_n401_rx = 0;
    modem_v42_n401_rx_init = 0;
    modem_v42_win_k_tx = 0;
    modem_v42_win_k_rx = 0;
    modem_v42_win_k_tx_init = 0;
    modem_v42_win_k_rx_init = 0;
    modem_v42_win_k_tx_used = 0;
    bytes = modem_v42_hdlc;
    for (remaining = sizeof modem_v42_hdlc; remaining > 0; remaining--) {
        *bytes++ = 0;
    }
    modem_ec_estab_timer = 0;
    modem_v42_seq = 0;
    modem_v42_adj_cnt = 0;
    modem_v42_num_adj_obsv = 0;
    modem_v42_countx = 0;
    modem_v42_received_work = 0;
    modem_v42_comp = 0;
    modem_v42_comp_val1 = 0;
    modem_v42_comp_val2 = 0;
    modem_v42_comp_val2a = 0;
    modem_v42_valid_tx = 0;
    modem_v42_lapm_established = 0;
    modem_v42bis_accept = 0;
    modem_v42_get_ready = 0;
    modem_v42bis_p0 = 0;
    modem_v42bis_p0_init = 0;
    modem_v42bis_p1 = 0;
    modem_v42bis_p1_init = 0;
    modem_v42bis_p2 = 0;
    modem_v42bis_p2_init = 0;
    modem_v42_crc_init = 0;
    modem_v42_crc = 0;
    modem_v42_s_rej_init = 0;
    modem_v42_s_rej = 0;
    modem_v42_loopb_init = 0;
    modem_v42_loopb = 0;
    modem_v42_tx_max_packet_size = 0;
    modem_v42_test_packet_size = 0;
    modem_v42_dce_in_cntr = 0;
    modem_v42bis_encryption = 0;
    words = modem_v42_rx_break_lengths;
    for (remaining = 4; remaining > 0; remaining--) {
        *words++ = 0;
    }
    words = modem_v42_tx_break_lengths;
    for (remaining = 4; remaining > 0; remaining--) {
        *words++ = 0;
    }
}

void modem_divide_t401(void)
{
    modem_mnp_host_t401 /= modem_mnp_bps;
}
