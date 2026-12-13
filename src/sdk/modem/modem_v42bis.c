/* @unit 0c2f703c-0c2f8530 @fill 00 @shc 5.0r26 -extra=a=400 */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned int Uint32;
typedef int Sint32;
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
extern Uint16 modem_v42bis_tm_cnt_temp_temp;
extern Sint8 modem_v42bis_end_of_string, modem_v42bis_go_compressed, modem_v42bis_go_transparent, modem_v42bis_flushing_coder_data;
extern Sint8 modem_v42bis_c_transparent;
extern Uint8 modem_v42bis_byte_to_encode, modem_v42bis_c_esc_char, modem_v42bis_c_bit_ptr;
extern Sint8 modem_v42bis_flush_fl, modem_v42bis_update_cdic;
extern Uint8 *modem_v42bis_comp_in_pntr;
extern Uint16 modem_v42bis_comp_in_cntr;
extern Uint8 *modem_v42bis_comp_in_pntr_bak;
extern Uint16 modem_comp_in_cntr_bak, modem_v42bis_tm_byte_temp, P0, P1, P2;
extern Uint16 modem_v42bis_current_string_length, modem_v42bis_nptr, modem_v42bis_stat_delay, modem_v42bis_n_codeword_out,
    modem_v42bis_n_byte_in;
extern Uint16 modem_v42bis_cw_ready, modem_v42bis_n1, modem_v42bis_n2, modem_v42bis_n5, modem_v42bis_n6, modem_v42bis_n7, modem_v42bis_n2_moins1;
extern Uint16 modem_v42bis_cc1, modem_v42bis_cc2, modem_v42bis_cc3;
extern Sint16 modem_v42bis_cc2_moins_8, modem_v42bis_cc2_moins_16;
extern Uint16 modem_v42bis_last_node_created;
extern Uint8 *modem_v42bis_c_symbol;
extern Uint16 *modem_v42bis_c_parent, *modem_v42bis_c_dependant, *modem_v42bis_c_rbrother;
extern Uint16 modem_v42bis_decomp_out_cntr;
extern Uint8 *modem_v42bis_decomp_out_pntr_bak;
extern Sint8 modem_v42bis_d_transparent, modem_v42bis_d_escape_mode, modem_v42bis_entering_decoder_tr_mode;
extern Uint8 modem_v42bis_d_symbol_to_add, modem_v42bis_d_esc_char, modem_v42bis_list[256], modem_v42bis_d_bit_ptr;
extern Sint8 modem_v42bis_d_check_tree;
extern Uint16 modem_v42bis_dc1, modem_v42bis_dc2, modem_v42bis_dc3, modem_v42bis_dc2_mask, modem_v42bis_n_list, modem_v42bis_d_last_node_created;
extern Uint16 modem_v42bis_d_current_string_length, modem_v42bis_d_nptr, modem_v42bis_rr_cnt_temp, modem_v42bis_rr_word_temp;
extern Uint16 modem_v42bis_rr_input_buf, modem_v42bis_decomp_out_max;
extern Uint8 *modem_v42bis_d_symbol;
extern Uint16 *modem_v42bis_d_parent, *modem_v42bis_d_dependant, *modem_v42bis_d_rbrother;
extern Sint8 modem_v42bis_get_v42bis_out;
extern Uint8 modem_v42bis_encrypt_cumul_key, modem_v42bis_decrypt_cumul_key;
extern Sint8 modem_v42bis_encryp_cnt, modem_v42bis_decryp_cnt;
extern Sint32 modem_v42bis_scram_q, modem_v42bis_descram_q;
extern void modem_cmd_resp_to_host(Uint8 response);
struct EcdcStatistics;
extern char modem_dte_get_rx_data(Uint8 **data, Uint16 *length);
extern void modem_dte_finish_rx_data(void);
extern Uint16 modem_dte_provide_tx_buffer(Uint8 **data);
extern void modem_dte_finish_tx_data(Uint16 length);
extern char modem_dte_queue_tx_break(Uint16 length, Uint8 queued);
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
extern Uint16 modem_ecdc_last_nb_out;
extern Uint16 modem_ecdc_n_of_bytes_in;
extern Uint16 modem_ecdc_n_of_bytes_out;
extern struct EcdcStatistics modem_ecdc_statistic_info;
extern void modem_v42_empty_rx(void);
extern Uint16 modem_get_ec_brk_length(void);
extern Uint8 *modem_reset_range_start, *modem_tm_top_ptr, *TM_READ, *modem_tm_write_ptr, *tm_shadow_ptr;
extern Uint16 modem_tm_cnt, modem_tm_lnt, modem_tm_cnt_shadow;
extern Uint8 modem_rr_buffer[4096];
extern Uint8 *modem_rr_top_ptr, *modem_rr_read_ptr, *RR_WRITE, *rr_shadow_ptr;
extern Uint16 modem_rr_cnt, modem_rr_cnt_shadow;
extern Uint16 modem_tm_cnt_temp;
extern Uint8 modem_v42_remote_is_mma;
extern Uint16 modem_v42bis_p0, p0_init, p1, p1_init, p2, p2_init;
extern Uint16 modem_v42_tx_max_packet_size, test_packet_size;
extern Uint8 modem_v42bis_encryption, modem_v42_key_string[8], ENCRYPT_KEY[8];
extern Uint8 *modem_v42_rx_break_pointer[4];
enum transparent_command { ENTER_COMPRESSED, LITERAL_ESCAPE, RESET_DICTIONARY };
enum compressed_command {
    ENTER_TRANSPARENT,
    FLUSH_CODE,
    EXTEND_CODE,
    CONTROL_CODEWORDS
};
void modem_v42bis_2(char encode);
void modem_v42bis_coder(void);
void modem_output_transparent_word(void);
void modem_flush_v42bis_coder(void);
void modem_reset_v42bis_coder(void);
void modem_check_mode(void);
void modem_search_dictionary(void);
void modem_add_node_coder(void);
char modem_find_c_left_brother(unsigned short code, unsigned short *previous);
void modem_v42bis_decoder(void);
void modem_decoder_transparent_mode(void);
void modem_decoder_search_dictionary_tm(void);
void modem_decoder_compressed_mode(void);
void modem_data_codeword_rx_cm(void);
char modem_check_decoder_tree(void);
void modem_add_node_decoder(void);
char modem_find_d_left_brother(unsigned short code, unsigned short *previous);
void modem_write_codeword_to_tm(unsigned short code);
void modem_check_codeword_size(unsigned short code);
void modem_write_to_tm(unsigned char byte);
void modem_coder_octet_alignment(void);
char modem_read_rrbyte_to_codeword(void);
void modem_write_to_dte(unsigned char byte);
void modem_raz(unsigned short directions, unsigned short dictionary_size, unsigned short string_limit);
void modem_init_coder(void);
void modem_init_decoder(void);
void modem_init_encrypt(void);
unsigned char modem_encrypt(unsigned char byte);
unsigned char modem_decrypt(unsigned char byte);
unsigned char modem_scrambler(unsigned char byte);
unsigned char modem_descrambler(unsigned char byte);

void modem_v42bis_2(char encode)
{
    modem_rr_cnt_shadow = modem_rr_cnt;
    if (encode == 0) {
        if (modem_v42bis_p0 & 0x02) {
            if (((*(volatile Uint8 *)(modem_bmr_registers + (23))) & 0x01) != 0 &&
                modem_v42_rx_break_pointer[0] == modem_rr_read_ptr) {
                modem_dte_queue_tx_break(modem_get_ec_brk_length(), (1));
            } else if (modem_dte_provide_tx_buffer(&modem_v42bis_decomp_out_pntr_bak) >=
                       128) {
                modem_v42bis_decoder();
            }
        }
    } else {
        if (modem_v42bis_p0 & 0x01) {
            if (modem_tm_cnt_shadow < modem_tm_lnt - 300) {
                modem_v42bis_tm_cnt_temp_temp = modem_tm_cnt_shadow - modem_tm_cnt_temp;
                if (modem_v42bis_tm_cnt_temp_temp < modem_v42_tx_max_packet_size) {
                    modem_v42bis_coder();
                    if (modem_v42bis_flush_fl != 0 &&
                        (modem_dte_get_rx_data(&modem_v42bis_comp_in_pntr,
                                             &modem_v42bis_tm_cnt_temp_temp) == 0 ||
                         (((*(volatile Uint8 *)(modem_bmr_registers + (25))) & 0x08) != 0 &&
                          (((*(Uint8 *)(modem_ois_registers + (1))) & 0x06) !=
                               0x04 ||
                           modem_comp_in_cntr_bak == 0)))) {
                        modem_v42bis_flush_fl = 0;
                        modem_flush_v42bis_coder();
                    }
                }
            }
        }
    }
    modem_v42bis_get_v42bis_out = 0;
    modem_tm_cnt = modem_tm_cnt_shadow;
}

void modem_v42bis_coder(void)
{
    Uint8 escape;
    if (!modem_comp_in_cntr_bak) {
        if ((*(volatile Uint8 *)(modem_bmr_registers + (25))) & 0x08) {
            return;
        }
        modem_dte_get_rx_data(&modem_v42bis_comp_in_pntr_bak, &modem_v42bis_comp_in_cntr);
        modem_comp_in_cntr_bak = modem_v42bis_comp_in_cntr;
        if (modem_comp_in_cntr_bak == 0) {
            return;
        }
    }
    while (modem_v42bis_tm_cnt_temp_temp < modem_v42_tx_max_packet_size) {
        if (modem_v42bis_get_v42bis_out) {
            modem_v42bis_get_v42bis_out = 0;
            modem_v42_empty_rx();
        }
        if (modem_comp_in_cntr_bak == 0) {
            if (modem_v42bis_comp_in_cntr != 0) {
                modem_dte_finish_rx_data();
            }
            if ((*(volatile Uint8 *)(modem_bmr_registers + (25))) & 0x08) {
                return;
            }
            modem_dte_get_rx_data(&modem_v42bis_comp_in_pntr_bak, &modem_v42bis_comp_in_cntr);
            modem_comp_in_cntr_bak = modem_v42bis_comp_in_cntr;
            if (modem_comp_in_cntr_bak == 0) {
                return;
            }
        }
        modem_v42bis_byte_to_encode = *modem_v42bis_comp_in_pntr_bak++;
        modem_comp_in_cntr_bak--;
        modem_v42bis_n_byte_in++;
        modem_v42bis_flush_fl = 1;
        modem_search_dictionary();
        if (!modem_v42bis_flushing_coder_data) {
            if (modem_v42bis_end_of_string && modem_v42bis_c_transparent == 0) {
                if (modem_v42bis_cw_ready >= modem_v42bis_cc3) {
                    modem_check_codeword_size(modem_v42bis_cw_ready);
                }
                modem_write_codeword_to_tm(modem_v42bis_cw_ready);
            }
        } else {
            modem_v42bis_flushing_coder_data = 0;
            if (modem_v42bis_end_of_string == 0) {
                modem_v42bis_nptr = modem_v42bis_n6 + modem_v42bis_byte_to_encode;
                modem_v42bis_current_string_length = 1;
                modem_v42bis_last_node_created = 0;
            }
        }
        if (modem_v42bis_end_of_string) {
            modem_v42bis_end_of_string = 0;
            modem_v42bis_n_codeword_out += modem_v42bis_cc2;
            if (modem_v42bis_n_byte_in > modem_v42bis_stat_delay) {
                modem_check_mode();
            }
            if (modem_v42bis_update_cdic) {
                modem_add_node_coder();
                modem_v42bis_nptr = modem_v42bis_n6 + modem_v42bis_byte_to_encode;
                modem_v42bis_current_string_length = 1;
            }
        }
        if (modem_v42bis_c_transparent) {
            modem_output_transparent_word();
        }
        escape = modem_v42bis_c_esc_char;
        if (modem_v42bis_byte_to_encode == escape) {
            modem_v42bis_c_esc_char = escape + 51;
        }
    }
    if (modem_comp_in_cntr_bak == 0) {
        modem_dte_finish_rx_data();
        modem_v42bis_comp_in_cntr = 0;
    }
}

void modem_output_transparent_word(void)
{
    modem_write_to_tm(modem_v42bis_byte_to_encode);
    if (modem_v42bis_byte_to_encode == modem_v42bis_c_esc_char) {
        modem_write_to_tm(LITERAL_ESCAPE);
    }
}

void modem_flush_v42bis_coder(void)
{
    if (!modem_v42bis_c_transparent) {
        modem_check_codeword_size(modem_v42bis_nptr);
        modem_write_codeword_to_tm(modem_v42bis_nptr);
        modem_write_codeword_to_tm(FLUSH_CODE);
        modem_coder_octet_alignment();
        modem_v42bis_flushing_coder_data = 1;
    }
}

void modem_reset_v42bis_coder(void)
{
    if (!modem_v42bis_c_transparent) {
        if (modem_v42bis_flush_fl) {
            modem_v42bis_flush_fl = 0;
            modem_flush_v42bis_coder();
        }
        modem_write_codeword_to_tm(ENTER_TRANSPARENT);
        modem_coder_octet_alignment();
    }
    modem_write_to_tm(modem_v42bis_c_esc_char);
    modem_write_to_tm(RESET_DICTIONARY);
    modem_init_coder();
}

void modem_check_mode(void)
{
    modem_ecdc_n_of_bytes_in += modem_v42bis_n_byte_in;
    if (modem_ecdc_n_of_bytes_in >= 1024) {
        modem_ecdc_last_nb_out = modem_ecdc_n_of_bytes_out;
        modem_ecdc_n_of_bytes_in = 0;
        modem_ecdc_n_of_bytes_out = 0;
    }
    if (modem_v42bis_encryption) {
        if (modem_v42bis_c_transparent) {
            modem_v42bis_c_transparent = 0;
            modem_v42bis_stat_delay = 256;
            modem_write_to_tm(modem_v42bis_c_esc_char);
            modem_write_to_tm(ENTER_COMPRESSED);
            modem_v42bis_n_byte_in = 0;
            modem_v42bis_n_codeword_out = 0;
        }
        return;
    }
    if (modem_v42bis_c_transparent) {
        if (modem_v42bis_n_byte_in * 8 > modem_v42bis_n_codeword_out + 16) {
            modem_v42bis_c_transparent = 0;
            modem_v42bis_stat_delay = 256;
            modem_write_to_tm(modem_v42bis_c_esc_char);
            modem_write_to_tm(ENTER_COMPRESSED);
        }
    } else {
        if (modem_v42bis_n_byte_in * 8 >= modem_v42bis_n_codeword_out - 16) {
        } else {
            modem_v42bis_stat_delay = 64;
            modem_v42bis_c_transparent = 1;
            modem_write_codeword_to_tm(ENTER_TRANSPARENT);
            modem_coder_octet_alignment();
        }
    }
    modem_v42bis_n_byte_in = 0;
    modem_v42bis_n_codeword_out = 0;
}

void modem_search_dictionary(void)
{
    Uint16 prefix;
    register unsigned int code;
    register Uint8 *symbols;
    register Uint16 *next;
    register unsigned int byte;
    modem_v42bis_update_cdic = 0;
    code = modem_v42bis_c_dependant[prefix = modem_v42bis_nptr];
    if (code == 0) {
        if (modem_v42bis_current_string_length == 0) {
            modem_v42bis_nptr = modem_v42bis_n6 + modem_v42bis_byte_to_encode;
            modem_v42bis_current_string_length = 1;
            return;
        }
        goto no_match;
    } else {
        symbols = modem_v42bis_c_symbol;
        next = modem_v42bis_c_rbrother;
        byte = modem_v42bis_byte_to_encode;
        while (symbols[code] != byte) {
            code = next[code];
            if (code == 0) {
                goto no_match;
            }
        }
    }
    if (code == 0) {
    no_match:
        modem_v42bis_cw_ready = prefix;
        modem_v42bis_end_of_string = 1;
        modem_v42bis_update_cdic = 1;
        return;
    }
    if (code == modem_v42bis_last_node_created) {
        modem_v42bis_cw_ready = prefix;
        modem_v42bis_nptr = modem_v42bis_n6 + modem_v42bis_byte_to_encode;
        modem_v42bis_current_string_length = 1;
        modem_v42bis_end_of_string = 1;
        modem_v42bis_last_node_created = 0;
        modem_v42bis_n_codeword_out += modem_v42bis_cc2;
    } else {
        modem_v42bis_current_string_length++;
        modem_v42bis_nptr = code;
    }
}

void modem_add_node_coder(void)
{
    register unsigned int code;
    Uint16 previous;
    register Uint16 *children;
    register unsigned int last;
    unsigned int first;
    if (modem_v42bis_current_string_length < modem_v42bis_n7) {
        code = modem_v42bis_cc1;
        children = modem_v42bis_c_dependant;
        modem_v42bis_c_rbrother[code] = children[modem_v42bis_nptr];
        children[modem_v42bis_nptr] = code;
        modem_v42bis_c_symbol[code] = modem_v42bis_byte_to_encode;
        modem_v42bis_c_parent[code] = modem_v42bis_nptr;
        children[code] = 0;
        modem_v42bis_last_node_created = code;
        last = modem_v42bis_n2_moins1;
        first = modem_v42bis_n5;
        code++;
        if (code > last) {
            code = first;
        }
        while (children[code]) {
            code++;
            if (code > last) {
                code = first;
            }
        }
        modem_v42bis_cc1 = code;
        if (modem_find_c_left_brother(modem_v42bis_cc1, &previous)) {
            modem_v42bis_c_rbrother[previous] = modem_v42bis_c_rbrother[modem_v42bis_cc1];
        } else {
            modem_v42bis_c_dependant[modem_v42bis_c_parent[modem_v42bis_cc1]] = modem_v42bis_c_rbrother[modem_v42bis_cc1];
        }
    } else {
        modem_v42bis_last_node_created = 0;
    }
}

char modem_find_c_left_brother(unsigned short code, unsigned short *previous)
{ register Uint16 wanted; register Uint16 *next; next = (modem_v42bis_c_rbrother); wanted = code; code = (modem_v42bis_c_dependant)[(modem_v42bis_c_parent)[wanted]]; while (code != 0) { if (wanted == next[code]) { *previous = code; return 1; } code = next[code]; } return 0; }

void modem_v42bis_decoder(void)
{
    modem_v42bis_rr_cnt_temp = modem_rr_cnt_shadow;
    while ((!((*(volatile Uint8 *)(modem_bmr_registers + (23))) & 0x01) || modem_v42_rx_break_pointer[0] != modem_rr_read_ptr) &&
           modem_rr_cnt_shadow != 0) {
        if (modem_v42bis_get_v42bis_out) {
            modem_v42bis_get_v42bis_out = 0;
            modem_v42_empty_rx();
        }
        if (modem_v42bis_decomp_out_cntr > modem_v42bis_decomp_out_max) {
            modem_dte_finish_tx_data(modem_v42bis_decomp_out_cntr);
            modem_v42bis_decomp_out_cntr = 0;
            if (modem_v42bis_rr_cnt_temp - modem_rr_cnt_shadow > modem_v42_tx_max_packet_size) {
                return;
            }
            if (modem_dte_provide_tx_buffer(&modem_v42bis_decomp_out_pntr_bak) < 128) {
                return;
            }
        }
        if (modem_v42bis_d_transparent) {
            modem_decoder_transparent_mode();
        } else {
            modem_decoder_compressed_mode();
        }
    }
    if (modem_v42bis_decomp_out_cntr) {
        modem_dte_finish_tx_data(modem_v42bis_decomp_out_cntr);
        modem_v42bis_decomp_out_cntr = 0;
    }
}

void modem_decoder_transparent_mode(void)
{
    if (modem_v42bis_encryption != 0) {
        modem_v42bis_cw_ready = modem_decrypt(*modem_rr_read_ptr++);
    } else {
        modem_v42bis_cw_ready = *modem_rr_read_ptr++;
    }
    modem_rr_cnt--;
    modem_rr_cnt_shadow--;
    if (modem_rr_read_ptr > modem_rr_top_ptr) {
        modem_rr_read_ptr = modem_rr_buffer;
    }
    if (!modem_v42bis_d_escape_mode) {
        if (modem_v42bis_cw_ready == modem_v42bis_d_esc_char) {
            modem_v42bis_d_escape_mode = 1;
        } else {
            goto output;
        }
    } else {
        modem_v42bis_d_escape_mode = 0;
        if (modem_v42bis_cw_ready == ENTER_COMPRESSED) {
            modem_v42bis_d_bit_ptr = 0;
            modem_v42bis_rr_word_temp = 0;
            modem_v42bis_d_check_tree = 1;
            modem_v42bis_d_transparent = 0;
        } else if (modem_v42bis_cw_ready == LITERAL_ESCAPE) {
            modem_v42bis_cw_ready = modem_v42bis_d_esc_char;
            modem_write_to_dte(modem_v42bis_d_esc_char);
            modem_decoder_search_dictionary_tm();
            modem_v42bis_entering_decoder_tr_mode = 0;
            modem_v42bis_d_esc_char += 51;
        } else if (modem_v42bis_cw_ready == RESET_DICTIONARY) {
            modem_init_decoder();
        }
    }
    return;
output:
    modem_write_to_dte(modem_v42bis_cw_ready);
    modem_decoder_search_dictionary_tm();
    modem_v42bis_entering_decoder_tr_mode = 0;
}

void modem_decoder_search_dictionary_tm(void)
{
    Uint16 code;
    if (modem_v42bis_d_dependant[modem_v42bis_d_nptr] == 0) {
        if (modem_v42bis_d_current_string_length == 0) {
            modem_v42bis_d_nptr = modem_v42bis_cw_ready + modem_v42bis_n6;
            modem_v42bis_d_current_string_length = 1;
            return;
        }
        goto add;
    }
    code = modem_v42bis_d_dependant[modem_v42bis_d_nptr];
    while (modem_v42bis_d_symbol[code] != modem_v42bis_cw_ready) {
        code = modem_v42bis_d_rbrother[code];
        if (code == 0) {
        add:
            modem_v42bis_d_symbol_to_add = modem_v42bis_cw_ready;
            modem_add_node_decoder();
            modem_v42bis_d_current_string_length = 1;
            modem_v42bis_d_nptr = modem_v42bis_cw_ready + modem_v42bis_n6;
            return;
        }
    }
    if (code == modem_v42bis_d_last_node_created || modem_v42bis_entering_decoder_tr_mode) {
        modem_v42bis_d_nptr = modem_v42bis_cw_ready + modem_v42bis_n6;
        modem_v42bis_d_current_string_length = 1;
        modem_v42bis_d_last_node_created = 0;
    } else {
        modem_v42bis_d_current_string_length++;
        modem_v42bis_d_nptr = code;
    }
}

void modem_decoder_compressed_mode(void)
{
    if (!modem_read_rrbyte_to_codeword()) {
        return;
    }
    if (modem_v42bis_cw_ready > EXTEND_CODE) {
        modem_data_codeword_rx_cm();
    } else if (modem_v42bis_cw_ready == ENTER_TRANSPARENT) {
        modem_v42bis_d_bit_ptr = 0;
        modem_v42bis_rr_word_temp = 0;
        modem_v42bis_d_transparent = 1;
        modem_v42bis_entering_decoder_tr_mode = 1;
    } else if (modem_v42bis_cw_ready == FLUSH_CODE) {
        modem_v42bis_d_bit_ptr = 0;
        modem_v42bis_rr_word_temp = 0;
        modem_v42bis_d_check_tree = 1;
    } else if (modem_v42bis_cw_ready == EXTEND_CODE) {
        modem_v42bis_dc2++;
        if (modem_v42bis_dc2 == 9) {
            modem_v42bis_dc2_mask = 0x1ff;
        } else if (modem_v42bis_dc2 == 10) {
            modem_v42bis_dc2_mask = 0x3ff;
        } else if (modem_v42bis_dc2 == 11) {
            modem_v42bis_dc2_mask = 0x7ff;
        } else if (modem_v42bis_dc2 == 12) {
            modem_v42bis_dc2_mask = 0xfff;
        } else if (modem_v42bis_dc2 == 13) {
            modem_v42bis_dc2_mask = 0x1fff;
        } else if (modem_v42bis_dc2 == 14) {
            modem_v42bis_dc2_mask = 0x3fff;
        }
    }
}

void modem_data_codeword_rx_cm(void)
{
    Uint16 code;
    Uint32 cursor;
    cursor = (Uint32)modem_v42bis_list;
    code = modem_v42bis_cw_ready;
    *(Uint8 *)cursor++ = modem_v42bis_d_symbol[code];
    if (code == modem_v42bis_dc1) {
        { modem_rr_cnt_shadow = 0; modem_cmd_resp_to_host(19); modem_ecdc_statistic_info.link_end = 5; }
    } else {
        while (code >= modem_v42bis_n5) {
            if (0) {
                if (&modem_v42bis_n5) {
                }
            }
            code = modem_v42bis_d_parent[code];
            *(Uint8 *)cursor++ = modem_v42bis_d_symbol[code];
        }
        modem_v42bis_n_list = (Uint8)(cursor - (Uint32)modem_v42bis_list);
        cursor--;
        modem_v42bis_d_symbol_to_add = *(Uint8 *)cursor;
        modem_v42bis_decomp_out_cntr += modem_v42bis_n_list;
        while (cursor >= (Uint32)modem_v42bis_list) {
            if (*(Uint8 *)cursor == modem_v42bis_d_esc_char) {
                modem_v42bis_d_esc_char = modem_v42bis_d_esc_char + 51;
            }
            *modem_v42bis_decomp_out_pntr_bak++ = *(Uint8 *)cursor--;
            if (0) {
                if (modem_v42bis_n_list) {
                }
            }
        }
    if (modem_check_decoder_tree()) {
        if (modem_v42bis_d_nptr) {
            modem_add_node_decoder();
        }
    }
    modem_v42bis_d_current_string_length = modem_v42bis_n_list;
    modem_v42bis_d_nptr = modem_v42bis_cw_ready;
    }
}

char modem_check_decoder_tree(void)
{
    register Uint16 code;
    register Uint16 byte;
    register Uint8 *symbols;
    register Uint16 *next;
    if (!modem_v42bis_d_check_tree && modem_v42_remote_is_mma) {
        if (modem_v42bis_d_nptr == modem_v42bis_d_parent[modem_v42bis_d_last_node_created]) {
            if (modem_v42bis_d_symbol_to_add == modem_v42bis_d_symbol[modem_v42bis_d_last_node_created]) {
                modem_v42bis_d_last_node_created = 0;
                return 0;
            }
        }
    } else {
        modem_v42bis_d_check_tree = 0;
        code = modem_v42bis_d_dependant[modem_v42bis_d_nptr];
        byte = modem_v42bis_d_symbol_to_add;
        next = modem_v42bis_d_rbrother;
        symbols = modem_v42bis_d_symbol;
        while (code) {
            if (symbols[code] == byte) {
                modem_v42bis_d_last_node_created = 0;
                return 0;
            }
            code = next[code];
        }
    }
    return 1;
}

void modem_add_node_decoder(void)
{
    unsigned int code;
    Uint16 previous;
    Uint16 *children;
    if (modem_v42bis_d_current_string_length < modem_v42bis_n7) {
        children = modem_v42bis_d_dependant, code = modem_v42bis_dc1;
        modem_v42bis_d_rbrother[code] = children[modem_v42bis_d_nptr];
        children[modem_v42bis_d_nptr] = code;
        modem_v42bis_d_symbol[code] = modem_v42bis_d_symbol_to_add;
        modem_v42bis_d_parent[code] = modem_v42bis_d_nptr;
        children[code] = 0;
        modem_v42bis_d_last_node_created = code;
        code++;
        if (code > modem_v42bis_n2_moins1) {
            code = modem_v42bis_n5;
        }
        while (children[code]) {
            code++;
            if (code > modem_v42bis_n2_moins1) {
                code = modem_v42bis_n5;
            }
        }
        modem_v42bis_dc1 = code;
        if (modem_find_d_left_brother(modem_v42bis_dc1, &previous)) {
            modem_v42bis_d_rbrother[previous] = modem_v42bis_d_rbrother[modem_v42bis_dc1];
        } else {
            modem_v42bis_d_dependant[modem_v42bis_d_parent[modem_v42bis_dc1]] = modem_v42bis_d_rbrother[modem_v42bis_dc1];
        }
    } else {
        modem_v42bis_d_last_node_created = 0;
    }
}

char modem_find_d_left_brother(unsigned short code, unsigned short *previous)
{ register Uint16 wanted; register Uint16 *next; next = (modem_v42bis_d_rbrother); wanted = code; code = (modem_v42bis_d_dependant)[(modem_v42bis_d_parent)[wanted]]; while (code != 0) { if (wanted == next[code]) { *previous = code; return 1; } code = next[code]; } return 0; }

void modem_write_codeword_to_tm(unsigned short code)
{
    Uint16 *queued;
    Uint8 **write_pointer;
    register Uint16 word;
    word = modem_v42bis_tm_byte_temp;
    word = word | (code << modem_v42bis_c_bit_ptr), write_pointer = &modem_tm_write_ptr;
    if (modem_v42bis_encryption) { *(*write_pointer)++ = modem_encrypt(word); } else { *(*write_pointer)++ = word; }
    queued = &modem_tm_cnt_shadow;
    (*queued)++; modem_v42bis_tm_cnt_temp_temp++; modem_ecdc_n_of_bytes_out++; if (*write_pointer > modem_tm_top_ptr) { *write_pointer = modem_reset_range_start; }
    word = code >> (8 - modem_v42bis_c_bit_ptr);
    modem_v42bis_c_bit_ptr += modem_v42bis_cc2_moins_8;
    if (modem_v42bis_c_bit_ptr >= 8) {
        if (modem_v42bis_encryption) { *(*write_pointer)++ = modem_encrypt(word); } else { *(*write_pointer)++ = word; }
        (*queued)++; modem_v42bis_tm_cnt_temp_temp++; modem_ecdc_n_of_bytes_out++; if (*write_pointer > modem_tm_top_ptr) { *write_pointer = modem_reset_range_start; }
        word = word >> 8;
        modem_v42bis_c_bit_ptr -= 8;
    }
    modem_v42bis_tm_byte_temp = word;
}

void modem_check_codeword_size(unsigned short code)
{
    while (code >= modem_v42bis_cc3) {
        modem_write_codeword_to_tm(EXTEND_CODE);
        modem_v42bis_cc2++;
        modem_v42bis_cc2_moins_8++;
        modem_v42bis_cc2_moins_16++;
        modem_v42bis_cc3 += modem_v42bis_cc3;
    }
}

void modem_write_to_tm(unsigned char byte)
{
    if (modem_v42bis_encryption) {
        *modem_tm_write_ptr++ = modem_encrypt(byte);
    } else {
        *modem_tm_write_ptr++ = byte;
    }
    modem_tm_cnt_shadow++;
    modem_v42bis_tm_cnt_temp_temp++;
    modem_ecdc_n_of_bytes_out++;
    if (modem_tm_write_ptr > modem_tm_top_ptr) {
        modem_tm_write_ptr = modem_reset_range_start;
    }
}

void modem_coder_octet_alignment(void)
{
    if (modem_v42bis_c_bit_ptr != 0) {
        modem_v42bis_c_bit_ptr = 0;
        modem_write_to_tm(modem_v42bis_tm_byte_temp);
    }
}

char modem_read_rrbyte_to_codeword(void)
{
    while (modem_rr_cnt_shadow > 0) {
        if (modem_v42bis_encryption) {
            modem_v42bis_rr_input_buf = modem_decrypt(*modem_rr_read_ptr++);
        } else {
            modem_v42bis_rr_input_buf = *modem_rr_read_ptr++;
        }
        if (modem_rr_read_ptr > modem_rr_top_ptr) {
            modem_rr_read_ptr = modem_rr_buffer;
        }
        modem_rr_cnt_shadow--;
        modem_rr_cnt--;
        modem_v42bis_rr_word_temp = (modem_v42bis_rr_input_buf << modem_v42bis_d_bit_ptr) | modem_v42bis_rr_word_temp;
        modem_v42bis_d_bit_ptr += 8;
        if (modem_v42bis_d_bit_ptr >= modem_v42bis_dc2) {
            modem_v42bis_cw_ready = modem_v42bis_rr_word_temp & modem_v42bis_dc2_mask;
            modem_v42bis_d_bit_ptr -= modem_v42bis_dc2;
            modem_v42bis_rr_word_temp = modem_v42bis_rr_input_buf >> (8 - modem_v42bis_d_bit_ptr);
            return 1;
        }
    }
    return 0;
}

void modem_write_to_dte(unsigned char byte)
{
    *modem_v42bis_decomp_out_pntr_bak++ = byte;
    modem_v42bis_decomp_out_cntr++;
}

void modem_raz(unsigned short directions, unsigned short dictionary_size, unsigned short string_limit)
{
    Sint16 capacity;
    modem_v42bis_n2 = dictionary_size;
    modem_v42bis_n2_moins1 = dictionary_size - 1;
    capacity = (1 << 9);
    modem_v42bis_n1 = 9;
    for (; modem_v42bis_n2 > capacity; capacity *= 2) {
        modem_v42bis_n1++;
    }
    modem_v42bis_n5 = 259;
    modem_v42bis_n6 = CONTROL_CODEWORDS;
    modem_v42bis_n7 = string_limit;
    modem_v42bis_decomp_out_max = (128 - 2) - string_limit;
    modem_init_coder();
    modem_init_decoder();
    if (modem_v42bis_encryption) {
        modem_init_encrypt();
    }
}

void modem_init_coder(void)
{
    Sint16 i;
    modem_v42bis_cc1 = modem_v42bis_n5;
    modem_v42bis_cc2 = 9;
    modem_v42bis_cc2_moins_8 = 9 - 8;
    modem_v42bis_cc2_moins_16 = 9 - 16;
    modem_v42bis_cc3 = (1 << 9);
    modem_v42bis_current_string_length = 0;
    modem_v42bis_c_bit_ptr = 0;
    modem_v42bis_nptr = 0;
    modem_v42bis_cw_ready = 0;
    modem_v42bis_tm_byte_temp = 0;
    modem_v42bis_last_node_created = 0;
    modem_v42bis_n_byte_in = 0;
    modem_ecdc_last_nb_out = 1024;
    modem_ecdc_n_of_bytes_in = 0;
    modem_ecdc_n_of_bytes_out = 0;
    modem_v42bis_n_codeword_out = 0;
    modem_v42bis_c_esc_char = 0;
    modem_v42bis_c_transparent = 1;
    modem_v42bis_end_of_string = 0;
    modem_v42bis_go_compressed = 0;
    modem_v42bis_go_transparent = 0;
    modem_v42bis_flush_fl = 0;
    modem_v42bis_flushing_coder_data = 0;
    if (modem_v42bis_encryption) {
        modem_v42bis_stat_delay = 0;
    } else {
        modem_v42bis_stat_delay = 64;
    }
    modem_v42bis_comp_in_cntr = 0;
    modem_comp_in_cntr_bak = 0;
    modem_v42bis_c_symbol = modem_v42bis_common_buffer.dictionary.symbols;
    modem_v42bis_d_symbol = modem_v42bis_c_symbol + 1024;
    modem_v42bis_c_parent = (Uint16 *)(modem_v42bis_c_symbol + (2 * 1024));
    modem_v42bis_c_dependant = (Uint16 *)(modem_v42bis_c_symbol + (2 * (2 * 1024)));
    modem_v42bis_c_rbrother = (Uint16 *)(modem_v42bis_c_symbol + (3 * (2 * 1024)));
    modem_v42bis_d_parent = (Uint16 *)(modem_v42bis_c_symbol + (4 * (2 * 1024)));
    modem_v42bis_d_dependant = (Uint16 *)(modem_v42bis_c_symbol + (5 * (2 * 1024)));
    modem_v42bis_d_rbrother = (Uint16 *)(modem_v42bis_c_symbol + (6 * (2 * 1024)));
    for (i = 0; i <= modem_v42bis_n2_moins1; i++) {
        modem_v42bis_c_symbol[i] = 0;
        modem_v42bis_c_parent[i] = 0;
        modem_v42bis_c_dependant[i] = 0;
        modem_v42bis_c_rbrother[i] = 0;
    }
    for (i = modem_v42bis_n6; i < modem_v42bis_n5; i++) {
        modem_v42bis_c_symbol[i] = i - modem_v42bis_n6;
    }
}

void modem_init_decoder(void)
{
    Sint16 i;
    modem_v42bis_dc1 = modem_v42bis_n5;
    modem_v42bis_dc2 = 9;
    modem_v42bis_dc3 = (1 << 9);
    modem_v42bis_dc2_mask = (1 << 9) - 1;
    modem_v42bis_d_current_string_length = 0;
    modem_v42bis_d_nptr = 0;
    modem_v42bis_d_bit_ptr = 0;
    modem_v42bis_d_last_node_created = 0;
    modem_v42bis_rr_word_temp = 0;
    modem_v42bis_d_esc_char = 0;
    modem_v42bis_d_escape_mode = 0;
    modem_v42bis_d_transparent = 1;
    modem_v42bis_entering_decoder_tr_mode = 0;
    modem_v42bis_d_check_tree = 1;
    modem_v42bis_rr_input_buf = 0;
    modem_v42bis_decomp_out_cntr = 0;
    for (i = 0; i <= modem_v42bis_n2_moins1; i++) {
        modem_v42bis_d_symbol[i] = 0;
        modem_v42bis_d_parent[i] = 0;
        modem_v42bis_d_dependant[i] = 0;
        modem_v42bis_d_rbrother[i] = 0;
    }
    for (i = modem_v42bis_n6; i < modem_v42bis_n5; i++) {
        modem_v42bis_d_symbol[i] = i - modem_v42bis_n6;
    }
}

void modem_init_encrypt(void)
{
    Sint8 i;
    Sint8 index;
    modem_v42bis_scram_q = 0;
    modem_v42bis_descram_q = 0;
    modem_v42bis_encryp_cnt = 3;
    modem_v42bis_decryp_cnt = 3;
    modem_v42bis_encrypt_cumul_key = 0;
    modem_v42bis_decrypt_cumul_key = 0;
    index = 0;
    for (i = 1; i <= 20; i++) {
        if (index++ >= 8) {
            index = 0;
        }
        modem_descrambler(modem_scrambler((modem_v42_key_string[index])));
        modem_v42bis_encrypt_cumul_key += (modem_v42_key_string[index]);
        modem_v42bis_decrypt_cumul_key += (modem_v42_key_string[index]);
    }
}

unsigned char modem_encrypt(unsigned char byte)
{
    if (++modem_v42bis_encryp_cnt >= 8) {
        modem_v42bis_encryp_cnt = 0;
    }
    modem_v42bis_encrypt_cumul_key += modem_v42_key_string[modem_v42bis_encryp_cnt];
    byte = modem_scrambler(byte) ^ modem_v42bis_encrypt_cumul_key;
    return byte;
}

unsigned char modem_decrypt(unsigned char byte)
{
    if (++modem_v42bis_decryp_cnt >= 8) {
        modem_v42bis_decryp_cnt = 0;
    }
    modem_v42bis_decrypt_cumul_key += modem_v42_key_string[modem_v42bis_decryp_cnt];
    byte ^= modem_v42bis_decrypt_cumul_key;
    return modem_descrambler(byte);
}

unsigned char modem_scrambler(unsigned char byte)
{
    Uint16 taps = modem_v42bis_scram_q >> 6;
    unsigned int delayed;
    delayed = taps >> 3;
    byte ^= delayed ^ taps;
    modem_v42bis_scram_q = ((Uint32)modem_v42bis_scram_q << 8) | byte;
    return byte;
}

unsigned char modem_descrambler(unsigned char byte)
{
    Uint16 taps = modem_v42bis_descram_q >> 6;
    unsigned int delayed;
    delayed = taps >> 3;
    modem_v42bis_descram_q = ((Uint32)modem_v42bis_descram_q << 8) | byte;
    return taps ^ delayed ^ byte;
}
