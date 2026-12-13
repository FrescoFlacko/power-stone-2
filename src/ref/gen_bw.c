/* Straight-line functions with calls and guards (batch gen_bw): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

void ADXB_ExecOneAdx(int);
void ADXB_ExecOneAiff(int);
void ADXB_ExecOneAu(int);
void ADXB_ExecOneSpsd(int);
void ADXB_ExecOneWav(int);
int ADXSTM_Tell(int);
int menu_currency_summary_draw(void);
int play_time_overlay_spawn(void);
void menu_spawn_diagonal_sprites(void);
int menu_sprite_spawn_with_callback(int, int);
void game_reset_flags_and_state(void);
int net_control_socket_poll_ready(void);
void net_control_packet_dispatch(int, int, int);
void network_profile_command_handle(int, int, int);
int resource_load_asset_to_scratch_a(int);
int resource_load_asset_to_buffer_alt(int, int);
int resource_unpack_and_flush_scratch(int, int);
int model_header_bind_group_textures(int, int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
void model_bank_relocate(int);
int anim_channels_update_playback(int);
void stage_light_set_slot_distance(int, float);
int stage_light_fog_apply_scene_mode(int, int);
void object_pool_init(void);
int object_create_with_initializer(int, int, int);
void camera_all_slots_apply_request(int);
void camera_all_slots_reset_defaults(void);
void screen_fade_in_start(int, int, int);
void screen_fade_out_start(int, int, int);
void screen_fade_clear(void);
int text_glyph_queue_string(int, int);
int vec3_scale_components(int, float, float, float);
int vec3_angle16_shortest_delta(int, int, int);
void adxt_play_track_from_index(int);
extern void audio_play_mode_sound_set(int, int, int, void *);
void adxt_stream_set_channel_volume(int, int);
void adxt_play_indexed_secondary_track(int);
void audio_reset_playback_state(void);
void adxt_ramp_current_to_preset_zero(int, int);
int text_place_scaled_eight(int, float, float, float, float);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void item_enter_state(int, int, int);
void stage_store_world_position(int);
int menu_input_slot_is_active(int);
int ui_slide_banner_spawn(void);
int ui_score_counter_spawn(void);
void ui_text_box_force_message(int, ...);
void ui_text_box_update(int);
int ui_menu_item_group_spawn(int);
void item_inventory_remove_one(int);
int score_table_find_active_player(void);
void smoke_puff_spawn_aged_trail(int, int, int, int);
void texture_surface_build_words(int);
void render_enable_display_output(void);
int tmu0_stopwatch_elapsed(void);
float math_sin_angle16(int);
float math_tan_angle16(int);
void debug_text_draw_string(int);
void debug_text_set_cursor(int, int);
void matrix_transform_point_xyz(int, int);
int matrix_push_and_load(int);
void matrix_rotate_x_axis(int);
void matrix_rotate_xz_by_angle(int);
void matrix_rotate_xy_by_angle(int);
void matrix_load_extension_identity(void);
int vector3_add_in_place(int, int);
float vector3_subtract(int, int, int);
int sprite_texture_rebind_entry(int, int, int);
int nlsnd_enqueue_command(int);
int nlsnd_g2_dma_get_status(int);
int serial_read_available_count(void);
int model_mesh_draw_opaque(int, int);
int model_mesh_draw_alpha(int, int, float);
int network_channel_get_slot(int);
void retry_timer_disarm(int);
int packet_driver_validate_slot(int);
int modem_link_irq_lock(void);
void modem_link_irq_restore(int);
int net_invoke_read_callback(int, int, int);
int channel_stop(int);
int channel_set_option_d0(int, int);
int channel_check_open(int);
void network_ppp_ready(int);
int net_open_socket_pair(void);
int net_socket_send_mode6(int);
int kamui_mem_copy(int, int, int);
int kamui_garbage_collect_texture(void);
int sjmem_lock_interrupts(void);
void modem_dte_program_escape(void);
int middleware_mw_rna_err_call_func(int, ...);
int kamui_adjust_render_buffer_end(int, int, int);
int kmyi_driver_list_contains_node(int, int, int);
void modem_update_rate_select(void);
void modem_poll_carrier_timers(void);
void SJMEM_Unlock(int, int);
extern int _builtin_get_imask(void);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_set_imask(int);
extern void _builtin_st_ext(float (*)[4]);
extern int _builtin_tas(char *);
int gdFsSeek(int, int, int);
int kdGetDevice(int);
int kdGetDeviceInfo(int);
int kmSetFogDensity(int);
int kmiFLWCTRLFindTopQueue(void);
int kmiWriteRegister(int, int);
int memcpy(int, int, int);
int memset(int, int, int);
void mpdrv_dpf(int, ...);
int mwRnaGetSfreq(int);
void mwlRnaAddRdPos(int);
int ovGetLibTbl(int);
int strlen(int);
void audio_send_indexed_command_pair(int, int);
int network_pp_get_time_low(void);
int mpdrv_insertnop(int a4);
void menu_dialog_open_owner_cursor(int a4, int a5, int a6);
void result_clock_banner_slide_spawn(void);
void result_countdown_banner_slide_spawn(void);
void camera_broadcast_local_preset(int a4, int a5);
int vec3_rotate_by_euler_angles(int a4, int a5, int a6);
void effect_burst_spark_spawn(int a4, int a5, int a6);
void effect_spark_flash_spawn(int a4, int a5, int a6);
int render_set_fog_density_float(float f4);
void render_light_set_position_vector(int a4);
int sprite_texture_rebind_list(int a4);
int sprite_texture_rebind_list_remapped(int a4);
void render_set_line_alpha_enable(int a4);
void serial_set_ring_buffers(int a4, int a5, int a6, int a7);
extern int net_channel_read_callback(int, void *, int);
void scan_next_character(int a4);
int net_iface_open_slot(int a4);
int access_udp_set_asr(int a4, int a5);
int net_buffer_peek_bytes(int a4, int a5, int a6);
int kmSetPaletteEntry4bppMode(int a4, int a5, int a6);
void maple_refresh_device_cache(void);
void ADXAMP_Start(int a4);
int kamui_vq_reserve_free_entry(void);
int mpdrv_frame_recv_pre(void);
void ADXB_ExecHndl(int a4);
int mwsnd_get_mblk_stat(int a4, int a5);
int kmyi_driver_list_insert_node(int a4, int a5, int a6);
void modem_advance_ptr_and_eliminate_space(void);
void modem_poll_signal_edge(void);
void text_entry_cursor_move_end(void);
void profile_countdown_play_track_tick(void);
void result_blue_sweep_pair_spawn(void);
void result_red_drop_pair_spawn(void);
void result_slide_pair_spawn(void);
void anim_stream_read_scale(int a4, int a5);
void anim_stream_read_position(int a4, int a5);
void anim_rotation_blend_delta(int a4, int a5, int a6, float f4);
float anim_sample_channel0_root_height(int a4);
void object_pool_free(int a4);
void round_fadeout_exit_scene_tick(void);
void perf_profile_begin_sample(int a4);
void heading_clamp_signed_bounds(int a4, int a5, int a6, int a7);
void player_slot_draw_coin_message(int a4, int a5);
void actor_hover_bob_height_tick(int a4);
void actor_add_player_score(int a4, int a5);
void actor_opening_stretch_hold(int a4);
void actor_part7_stretch_hold(int a4);
void actor_part11_stretch_hold(int a4);
int actor_play_motion_if_changed(int a4, int a5);
void stage_mover_set_linear_velocity(int a4, int a5, int a6);
void stage_select_start_slot(int a4);
void stage_entrance_select_world_position(int a4);
void menu_main_widgets_spawn(void);
void menu_actor_mode_zero_tick(void);
int ui_text_box_spawn(void);
void result_ending_reset_new_items(void);
void effect_puff_sequence_spawn_raised(int a4);
void effect_spawn_flash_scale_fade(int a4, int a5, int a6);
void kamui_display_passes_reset(int a4);
float math_cot_angle16(int a4);
int matrix_pop_and_reload(int a4);
int model_mesh_draw_alpha_and_pop(int a4, float f4);
int model_mesh_draw_and_pop(int a4);
int nlsnd_send_system_command(int a4, int a5);
int packet_driver_set_receive_mode(int a4, int a5);
int modem_link_query_received(int a4);
int access_tcp_close(int a4);
int stream_queue_deferred_request(int a4, int a5, int a6, int a7);
void ppp_pap_auth_done(int a4, int a5);
void network_encode(int a4, int a5, int a6);
int ovSearchLib(int a4);
void gdFsEntryErrFuncAllG(int a4, int a5);
int ADXT_IsIbufSafety(int a4);
int fmMngWrite(int a4, int a5);
int ADXSTM_Seek(int a4, int a5);
extern void mwRnaGetTime(void *, void *, void *);
void mwRnaGetFx(int a4, int a5, int a6);
void mwRnaGetPitch(int a4, int a5, int a6);
void SJMEM_PutChunk(int a4, int a5, int a6);
int kmyGetFrameBufferAddress(int a4, int a5);
int kmyWriteFogTable(void);
void kmiFLWCTRLOBJOverflowCallback(void);
int vmsio_isready(int a4);
int kmyWritePaletteDMA(void);
void modem_save_lcr(void);
int modem_find_c_left_brother(int a4, int a5);
int modem_find_d_left_brother(int a4, int a5);
void opponent_message_scene_start(void);
void net_lobby_advance_wait_state_tick(void);
int lobby_update_secondary_ready_label(int a4);
void result_color_banner_spawn(void);
void result_continue_digit_spawn(void);
void resource_load_aux_model_bank(void);
void stage_light_slots_reset_defaults(void);
int ranking_panel_active_choice_mask(void);
void camera_slots_set_script_limits(int a4, int a5, int a6);
void rec_table_entry_set_floats(int a4, int a5, float f4, float f5, float f6, float f7);
void matrix_place_scaled_xy(int a4, float f4, float f5);
void adxt_play_track_from_grid(int a4, int a5);
void player_voice_play(int a4, int a5);
void player_voice_play_at(int a4, int a5, int a6);
int ranking_count_higher_players_a(int a4);
int ranking_count_higher_players_b(int a4);
int collision_shape_group_get(int a4, int a5, int a6);
void actor_capture_pulse_effect(int a4);
void actor_partner_strike_recover_tick(int a4);
int player_find_opponent_in_action(int a4);
void ai_substate_clear(void);
void item_spawn_height_trailing_smoke(int a4);
void item_recoil_blink_expire(int a4);
void stage_fountain_particle_animate(int a4);
void stage_item_follow_owner(int a4);
int vmu_menu_poll_active_ports_mask(void);
int shop_preview_select_item(int a4, int a5);
void equipment_menu_hud_exit(void);
void result_ending_start_round(void);
void effect_flare_envelope_alt_spawn(int a4, int a5, int a6);
void effect_flare_envelope_spawn(int a4, int a5, int a6);
void texture_surfaces_rebuild_words(void);
int network_ppp_is_abort(void);
int net_udp_find_endpoint_by_id(int a4);
int strncmp(int a4, int a5, int a6);






















































































































int model_mesh_draw_alpha_and_pop(int a4, float f4)
{
    if ((*(int *)((a4 + 0x0))) == 1) {
        model_mesh_draw_alpha(a4, 0xC8A6C68, f4);
        return (matrix_pop_and_reload(0x1));
    }
    if (0) {
        model_mesh_draw_alpha(a4, 0xC8A6C68, f4);
        return (matrix_pop_and_reload(0x1));
    }
    return (matrix_pop_and_reload(0x1));
}

int model_mesh_draw_and_pop(int a4)
{
    if ((*(int *)((a4 + 0x0))) == 1) {
        model_mesh_draw_opaque(a4, 0xC8A6C68);
        return (matrix_pop_and_reload(0x1));
    }
    if (0) {
        model_mesh_draw_opaque(a4, 0xC8A6C68);
        return (matrix_pop_and_reload(0x1));
    }
    return (matrix_pop_and_reload(0x1));
}





















































