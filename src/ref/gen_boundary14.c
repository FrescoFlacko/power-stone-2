/* Generated from independent leaf/short entries in boundary round 14. */

void menu_select_enter_stage_one(int);
void menu_shop_ui_actors_spawn(void);
extern void lobby_message_overlay_close(void);

extern void play_time_overlay_close(void);









extern int request_settings_default_query(void);

extern int resource_chunk_header_size_get(void);

extern int resource_chunk_size_get(int a4);

extern int mesh_stream_read_second_vector(int a4);

extern int mesh_stream_write_second_vector(int a4);

extern int render_start_timed_light_fade(int a4);

extern void render_cancel_timed_light_fade(void);

extern int render_start_extended_light_fade(void);

extern void render_cancel_extended_light_fade(void);

extern void object_list_noop(void);















extern void audio_set_sound_group_id(int a4, int a5);







extern void menu_shop_root_init(int a4);

void matrix_bank_noop(void)
{

}







extern void network_vs_stop_ppp_daemon(void);

extern void network_vs_stop_tcpip_daemon(void);

extern int serial_write_used_count(void);

extern void net_dns_get_ticket_host(int a4, int a5);



extern int network_channel_read_state(int a4);

extern void network_pp_start_arp_timer(void);

extern void network_pp_stop_arp_timer(void);

extern void handshake_empty_return(void);



extern int access_tcp_accept_retry_notify(int a4, int a5, int a6);







extern int shinobi_gd_fs_da_play(int, int, int);

extern int shinobi_gd_fs_da_play_sectors(int, int, int);

extern int shinobi_gd_fs_da_stop(void);

extern int shinobi_gd_fs_da_release(int);

extern int shinobi_gd_fs_da_get_info(void *);






extern void adxt_set_playback_time_offset(int a4, int a5);



int shinobi_cache_ici_p2(void)
{
    int t0;

    t0 = *(int *)0xFF00001C;
    *(unsigned int *)0xFF00001C = (t0 | 0x800);
    return (t0 | 0x800);
}

int shinobi_cache_oci_p2(void)
{
    int t0;

    t0 = *(int *)0xFF00001C;
    *(unsigned int *)0xFF00001C = (t0 | 0x8);
    return (t0 | 0x8);
}













extern float sofdec_adxamp_get_frm_prd(int a4);















extern void modem_dp_enable_v25_answer_tone(void);

extern void modem_dp_set_dtmf_detector(void);

extern void modem_dp_stop_dial_number(void);



extern void sound_device_clear_control_bit(void);

extern void sound_device_set_control_bit(void);

extern int sound_device_read_status_bit_five(void);

extern int sound_device_read_status_bit_seven(void);





































extern int modem_target_read_daa_strap(void);

extern int modem_dte_test_rts_low(void);

extern void modem_dte_set_callbacks(int a4, int a5);

extern void modem_dte_disable_callbacks(void);

extern void modem_pacing_clear_queue_bindings(void);



extern int maple_driver_read_work_10b0(void);





extern int utility_return_zero(void);



extern void modem_start_measurement_timer(int a4);

extern int modem_read_measurement_timer(int a4);





extern void modem_dce_underrun_stub(void);

extern void modem_divide_t401(void);
