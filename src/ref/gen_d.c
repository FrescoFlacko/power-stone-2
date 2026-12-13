/* Straight-line functions with calls and guards (batch gen_d): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

void ADXPD_Reset(int);
int ADXRNA_GetNumData(int);
void ADXRNA_SetPlaySw(int, int);
int ADXSTM_Tell(int);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
int menu_sprite_spawn_with_callback(int, int);
void menu_lobby_transition_tick(void);
int resource_load_asset_to_buffer_alt(int, int);
int model_header_release_group_textures(int, int);
void player_resource_release_slot(int);
void player_resource_release_slot_char(int);
void resource_release_stage_model_bank(void);
void resource_load_stage_model_bank(int);
void resource_release_table_bank_slot(int, int, int);
void resource_rebind_bank_by_id(int);
int anim_channels_update_playback(int);
void anim_pose_blend_channels(int);
void anim_apply_root_motion_delta(int);
void anim_object_compose_model_channels(int);
void anim_object_compose_inline_channels(int);
int vmu_ready_slot_mask(void);
void object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
void ranking_panel_setup_single_cpu(void);
void ranking_panel_activate_humans(void);
extern void camera_slots_set_script_limits(int, int, int);
void camera_track_script_update(int);
int camera_aux_mode_enter_noop(void);
void matrix_place_scaled_xy(int, float, float);
void player_voice_play(int, int);
void player_sfx_play_footstep_variant(int, int);
void audio_restore_requested_stereo_volume(void);
void selection_phase6_timer_init(void);
void selection_phase6_timer_tick(void);
void selection_scene_mark_finished(void);
extern void mode_text_queue_at_cell(float, float, int);
void mode_page_number_draw(void);
void debug_menu_open(void);
void debug_menu_run_pages(void);
void debug_menu_close(void);
int collision_body_region_fetch(int, int);
void actor_drain_gauge(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void actor_return_to_neutral(int);
void actor_charge_hop_launch(int);
void actor_set_mirrored_anim_pair(int, int, int, int);
int item_animation_type_one_complete(int);
void item_enter_state(int, int, int);
void mesh_shift_uv_with_wrap(int, int);
void stage_slot_release_and_rotate_kind(int, int);
int item204_set_state_and_parts(int, int, int);
int item204_tick_held_effect(int);
void stage_spawn_falling_projectile(int);
void stage_entrance_set_camera_limits(int);
int actor_set_matched_animation_pair(int, int, int, int);
void item_inventory_add_one(int);
void result_ending_start_preview(void);
extern void result_ending_preview_steps();
void result_ending_fade_out(void);
void result_ending_start_collection(void);
void result_ending_collection_steps(void);
void result_ending_collection_fade_out(void);
void result_ending_start_records(void);
void result_ending_records_steps(void);
void result_ending_records_fade_out(void);
void result_ending_reset_new_items(void);
void particle_effect_spawn_by_kind(int, int, int);
int effect_launch_configured_projectile(int, int, int, int);
void render_snapshot_list_counters(void);
void timer_refresh_kamui_metrics(void);
int timer_read_kamui_load(void);
void tmu0_stopwatch_start(void);
float math_cos_angle16(int);
float math_sin_angle16(int);
void debug_text_update_texture_word(void);
void matrix_transform_point_xyz(int, int);
void matrix_copy_or_load(int, int);
int matrix_store_current(int);
int matrix_store_paired_bank(int);
float matrix_lu_decompose_pivoted(int, int);
int matrix_multiply_by_previous_entry(void);
int matrix_pop_and_reload(int);
int matrix_push_and_load(int);
void matrix_apply_axis_sincos(int, float, float);
int nlsnd_send_stream_command(int, int, int);
void nlsnd_stream_stop_channel(int);
extern int tcp_disp_api_call(int, void *, void *);
int net_channel_query_status(int, int, int, int, int);
extern void sync_sleep_one_frame(void);
int network_interface_clear_scratch(int);
int packet_driver_validate_slot(int);
void delay_noop_tick(void);
int net_route_lookup_index(int);
int stream_queue_deferred_request(int, int, int, int);
int network_pp_channel_mark_up(int);
void network_pp_fsm_start(int);
int gdrom_gdc_request_command(int, int);
int kamui_get_last_texture_dma_id(void);
void modem_configure_rate_and_format(int, int);
void modem_write_dp_ram(int, int, int);
int modem_dte_queue_command_byte(int);
void modem_dte_generate_irq(int);
extern void modem_scc_rx_in_cmd_mode(void *);
int modem_scc_send_int(int, int);
int modem_pacing_tick_output_queue(int);
int middleware_mw_rna_err_call_func(int, ...);
void modem_at_command_next(void);
void modem_at_prepare_command(void);
void modem_at_finish_command(void);
void modem_parity_adjust(int);
void modem_send_coded_message(int, int);
void modem_set_on_line_cmd(void);
void modem_set_command_mode(void);
void modem_cmd_resp_to_host(int);
void modem_cmd_halt(void);
extern int modem_timer_expired(int);
int modem_flash_write_dial_record(int, int, int);
void modem_write_to_tm(int);
int modem_flash_commit(void);
extern float _builtin_fipr(float *, float *);
extern void _builtin_set_imask(int);
extern float _builtin_sqrtf(float);
int buMount(int);
int check_valid(int);
int kmiFLWCTRLFindFreeNBuf(void);
int kmiQueryFinishAllPacket(void);
int kmiWriteRegister(int, int);
int kmyQueryFinishDMA(int);
int kmyResetRenderer(void);
int kmyResetTA(void);
int memset(int, int, int);
int pdVibMxIsReady(int);
extern int pdVibStart(int, void *, int);
int strncmp(int, int, int);
void audio_send_indexed_command_pair(int, int);
int vmsfs_c_getstate(int);
int vmsfs_setwork(int, int, int);
int vmsfs_unmount(int);
void modem_at_commands(void);
void mode_text_entry_draw(int a4);
void actor_anim6_wait_advance(int a4);
void actor_wait_animation_advance_phase(int a4);
void actor_anim6_pose_wait_advance(int a4);
void actor_turn_launch_finish_tick(int a4);
void actor_bank6_wait_advance_phase(int a4);
void actor_recover_after_anim(int a4);
void actor_drop_onto_target_finish(int a4);
void actor_aura_charge_tick(int a4);
void actor_aim31_launch_finish(int a4);
void actor_grab_wait_anim_end(int a4);
void actor_anim_end_return_neutral(int a4);
void actor_pose_alt_anim_end_advance(int a4);
int actor_drop_brake_finish(int a4);
void actor_tumble_roll_land_tick(int a4);
int actor_turnaround_launch_recover_tick(int a4);
int actor_turnaround_strike_recover_tick(int a4);
int actor_launch_land_finish(int a4);
void actor_variant_end_after_anim(int a4);
void actor_end_after_anim(int a4);
void actor_anim6_pose6_wait(int a4);
void actor_homing_leap_recover_tick(int a4);
void actor_homing_leap_recover(int a4);
void actor_target_hop_land_tick(int a4);
void actor_finish_on_motion_end(int a4);
void actor_pull_finish_on_motion_end(int a4);
void actor_outer_step_on_motion_end(int a4);
void actor_command_leap_finish(int a4);
void actor_pose14_substate_wait(int a4);
int player_count_active_flags(void);
void actor_pair_landing_anim_finish(int a4);
void actor_pair_grab_launch_finish(int a4);
void actor_pair_anim49_wait(int a4);
void actor_spin_lift_end_tick(int a4);
void actor_anim6_pose_tick(int a4);
int player_get_active_link(int a4);
void item_release_slot_and_free(int a4);
void item_reset_drop_slots(int a4);
int stage_slot_try_claim(int a4);
int effect_joint_forward_hit(int a4);
int actor_block_ready_predicate(int a4);
void stage_item_scene_exit_check(int a4);
int item204_resume_held_effect(int a4);
void stage_display_settings_copy_params(void);
void shop_preview_clear_slot(int a4);
int menu_mode_three_stage_in_range(int a4);
void menu_overlay_mesh_tick(int a4);
void collision_debug_apply_variant_target(int a4, int a5);
void debug_text_reset_header(void);
extern void matrix_copy_and_invert(void *);
int sound_stream_get_channel_bits(int a4);
int sound_stream_get_channel_rate(int a4);
int nlsnd_g2_dma_alloc_handle(void);
int ntInfGetFlag(int a4);
int tcp_disp_slot23_forward_words(int a4, int a5);
int tcp_api_receive_channel_data(int a4, int a5, int a6);
int access_os_htonl(int a4);
int net_arp_free_entry(int a4);
void scan_unread_character(int a4);
int access_ip_route_search(int a4);
int net_put_be32(int a4, int a5);
int channel_set_frame_limit(int a4, int a5);
void net_buffer_trim_length(int a4, int a5);
int net_swap_u32(int a4);
int ppp_fsm_reset_then_reopen(int a4);
int shinobi_gdfs_check_iso_descriptor(int a4);
int pd_peripheral_pack_capabilities(int a4);
int syBtFntGetGaijAddr(int a4, int a5);
int pdVibMxStop(int a4);
int modem_dte_timer_step_due(void);
int gdrom_request_command_20(int a4, int a5, int a6);
int gdrom_request_command_34(int a4, int a5, int a6);
int gdrom_request_command_21(int a4, int a5, int a6);
int pd_vms_lcd_blt_asm(int a4, int a5);
extern void vmsfs_c_progress(int, int, int, int);
void ADXAMP_Init(void);
void adxt_stat_decend(int a4);
int mwRnaGetNumRoom(int a4);
int kmyEnableInterrupt(void);
int kamui_dispatch_event_callback(int a4);
int kmiFLWCTRLFindVacantQueue(void);
void modem_write_connect_ram(void);
void modem_dte_set_cts(int a4);
void modem_dte_set_dcd(int a4);
void modem_dte_set_dsr(int a4);
void modem_dte_set_ri(int a4);
void nlsnd_stream_stop_playback(int a4);
int kamui_render_packet_is_valid(int a4);
int kmySetTADMA(int a4, int a5, int a6, int a7, int a8, int a9);
int kmResetRenderer(void);
int modem_v25ter_find_max_bit(int a4);
int modem_v25ter_is_fclass(void);
void modem_save_rate(int a4);
void bu_fiber_free_slot(int a4, int a5);
void modem_carrier_lost(void);
int kmyConvertAddress64to32(int a4);
int modem_descrambler(int a4);
void text_entry_spawn_notice_overlay(void);
int menu_input_confirm_requested(void);
int menu_player_buttons_pressed(int a4, int a5);
int menu_player_buttons_held(int a4, int a5);
int menu_cycle_selection_with_sound(int a4, int a5, int a6);
void menu_request_find_first_slot(int a4);
void object_list_update_all(int a4);
void part_pool_b_alloc(int a4);
void part_pool_a_alloc(int a4);
void part_pool_d_alloc(int a4);
void model_subpart_pool_a_alloc(int a4);
void model_part_pool_pop(int a4);
void model_subpart_pool_b_alloc(int a4);
int ranking_panel_setup_small_team(void);
void camera_aux_mode_enter_then_tick(int a4);
void perf_profile_frame_begin(void);
void camera_script_update_dispatch(int a4);
void audio_set_scaled_sample_volume(int a4, int a5);
void player_slot_setup(int a4, int a5);
float collision_shape_upper_extent_alt(int a4);
float collision_body_upper_extent_or_zero(int a4);
int collision_regions_contains_object(int a4, int a5);
void player_clear_slot_entries(int a4);
void actor_hop_generic_anim_start(int a4);
void actor_rise_step(int a4);
void actor_move_cue_apply_flags(int a4, int a5, int a6, int a7);
void actor_charge_hop_enter(int a4);
int stage_item_pool_pop_queued(void);
int stage_start_round_camera_turn(int a4);
void stage_entrance_start_cue(void);
int stage_part_interrupt_start_countdown(int a4);
int stage_part_forward_hit_to_parent(int a4);
void stage_dial_change_flash_spawn(void);
void stage_dial_spawn(void);
void options_menu_page_create(void);
void option_menu_root_spawn(void);
void shop_menu_objects_dismiss(void);
int menu_input_slot_has_flags(int a4, int a5);
int menu_input_player_press0(int a4, int a5);
void menu_actor_enter_mode_eight(void);
void result_ending_end_round(void);
void result_ending_tick_collection(void);
void result_ending_tick_records(void);
void result_ending_reset_totals(void);
int object_below_stage_floor_check(int a4);
void debug_preview_request_release(int a4);
void matrix_apply_axis_angle(int a4, int a5);
int vector3_add_in_place(int a4, int a5);
float vector3_add(int a4, int a5, int a6);
float vector3_point_distance(int a4, int a5);
float vector3_subtract(int a4, int a5, int a6);
float vector3_subtract_in_place(int a4, int a5);
void render_projection_invert_view_matrix(void);
void render_screen_matrix_push(int a4, int a5);
void render_projection_invert_proj_matrix(void);
int ntInfGetNetworkInfo(int a4);
int access_os_init(void);
extern void sync_request_and_wait_flag_zero(void);
int network_channel_get_slot(int a4);
int net_iface_table_reset(void);
int packet_driver_check_slot(int a4);
void request_value_and_ten(int a4);
void delay_noop_repeat(int a4);
void delay_noop_repeat_alt(int a4);
int channel_forward_c018(int a4, int a5, int a6, int a7);
int net_get_be32(int a4);
int network_pp_chap_local(int a4);
int network_pp_doipcp_dns2_address(int a4, int a5);
int ppp_set_option_word24(int a4, int a5);
int network_pp_doipcp_remote_dns1_address(int a4, int a5);
int network_pp_doipcp_remote_dns2_address(int a4, int a5);
float runtime_app_sins(float f4);
void syRtcDbgWriteLog(int a4);
int buUnmount(int a4);
int buMountDisk(int a4, int a5, int a6);
int kmQueryFinishLastTextureDMA(void);
int gdrom_request_command_36(int a4, int a5, int a6, int a7);
void debug_menu_tick(void);
int vmsfs_fat_fetch(int a4, int a5);
void ADXSTM_SetEos(int a4, int a5);
int ADXSTM_GetCurOfst(int a4, int a5);
int mwRnaIsPause(int a4);
int mwRnaGetStat(int a4);
int mwRnaGetOutVol(int a4);
void mwRnaSetStartSmpl(int a4, int a5);
int mwRnaGetDrctLvl(int a4);
int kamui_vq_find_by_address(int a4);
int kmiFLWCTRLCheckFreeNBuf(void);
void modem_scc_close_device(int a4);
extern void modem_pacing_service_output(void);
int vmsfs_memcmp(int a4, int a5);
void ADXB_Reset(int a4);
int kamui_set_cheap_shadow_mode(int a4, int a5);
int kamui_reset_driver_end_entry(int a4);
void modem_message_byte_to_dte(int a4);
void modem_monitor_a_bcode(void);
void modem_reset_cadence(void);
void modem_enter_escape_mode(void);
void modem_cmd_diagnose(void);
void modem_setup_timer(int a4, int a5);
void buFbrInit(void);
int modem_flash_store_dial_string(int a4, int a5, int a6);
int modem_scrambler(int a4);
void modem_output_transparent_word(void);
int modem_flash_read_bytes(int a4, int a5, int a6);
int menu_input_cancel_requested(void);
void vmu_poll_slot_disconnect(void);
void player_resource_release_all_slots(void);
void resource_release_aux_model_bank(void);
void player_resource_release_all_char(void);
void resource_release_common_model_bank(void);
void resource_load_font_glyph_bank(void);
void resource_release_bank_by_id(int a4);
void resource_rebind_shop_banks(void);
int mesh_stream_write_uv_pair(int a4, int a5);
void anim_blend_object_list_poses(int a4);
void anim_list_compose_model_channels(int a4);
int anim_list_compose_inline_channels(int a4);
void menu_lobby_transition_dispatch(void);
int round_mode_is_mode1_sub3_ev99(void);
void stage_camera_stage_entry_dispatch(int a4);
void player_voice_play_on_model_level(int a4, int a5, int a6);
int text_place_scaled_eight(int a4, float f4, float f5, float f6, float f7);
void selection_phase6_subphase_dispatch(void);
int pad_get_disconnected_player_mask(void);
void pause_menu_exit_state(void);
int collision_region_find_by_kind(int a4, int a5);
extern void actor_launch_emit_effect_step(void *);
void actor_play_idle_anim_notify(int a4);
void item_bounce_apply_round_mask(int a4);
void item_apply_round_flag_bit(int a4);
void stage_prop_reset_motion_phase(int a4, int a5);
int effect_joint_queue_hit_flash(int a4);
int stage_part_hit_flash_start(int a4);
int options_menu_backup_configs(void);
int options_menu_restore_configs(void);
void vmu_menu_reset_state_for_screen(int a4);
int menu_all_twelve_flags_set(int a4);
void result_ending_collection_flow(void);
void item_bonus_slots_clear(void);
extern void result_ending_preview_flow(void);
void result_ending_records_flow(void);
void effect_spawn_reverse_hit_projectile(int a4, int a5, int a6);
int effect_oppose_direction_spawn(int a4, int a5, int a6);
int rand(void);
int sys_interrupt_on_vblank(void);
int sys_interrupt_on_hblank(void);
int sys_interrupt_on_texture_overflow(void);


















































































































































int pd_vms_lcd_blt_asm(int a4, int a5)
{
    int t0;
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    int t6;

    t0 = 0xC0;
    t1 = a4;
    t2 = a5;
    for (;;) {
        t3 = 0x80;
        t4 = 0x0;
        t5 = 0x8;
        for (;;) {
            t6 = *(signed char *)((t2 + 0x0));
            t2 = (t2 + 0x1);
            if ((t6 & 8) != 0) {
                t4 = (t4 | t3);
            }
            t3 = ((unsigned int)t3 >> 1);
            t5 = (t5 - 0x1);
            if (t5 == 0) {
                break;
            }
        }
        *(unsigned char *)((t1 + 0x0)) = t4;
        t0 = (t0 - 0x1);
        t1 = (t1 + 0x1);
        if (t0 == 0) {
            break;
        }
    }
    return t6;
}





































































































































/* The original leaves -4 in r0; integer-result callers forward that word. */
int vector3_add_in_place(int a4, int a5)
{
    float u0;
    float u1;
    float u2;
    float u3;
    float u4;
    float u5;

    u0 = *(float *)((a4 + 0x0));
    u1 = *(float *)((a5 + 0x0));
    u2 = *(float *)(((a4 + 0x4) + 0x0));
    u3 = *(float *)(((a5 + 0x4) + 0x0));
    u4 = *(float *)((((a4 + 0x4) + 0x4) + 0x0));
    u5 = *(float *)((((a5 + 0x4) + 0x4) + 0x0));
    *(float *)((((a4 + 0x4) + 0x4) + 0xFFFFFFF8)) = (u0 + u1);
    *(float *)((((a4 + 0x4) + 0x4) + 0xFFFFFFFC)) = (u2 + u3);
    *(float *)((((a4 + 0x4) + 0x4) + 0x0)) = (u4 + u5);
    return -4;
}

float vector3_add(int a4, int a5, int a6)
{
    float u0;
    float u1;
    float u2;
    float u3;
    float u4;
    float u5;

    u0 = *(float *)((a5 + 0x0));
    u1 = *(float *)((a6 + 0x0));
    u2 = *(float *)(((a5 + 0x4) + 0x0));
    u3 = *(float *)(((a6 + 0x4) + 0x0));
    u4 = *(float *)((((a5 + 0x4) + 0x4) + 0x0));
    u5 = *(float *)((((a6 + 0x4) + 0x4) + 0x0));
    *(float *)((a4 + 0x0)) = (u0 + u1);
    *(float *)(((a4 + 0x4) + 0x0)) = (u2 + u3);
    *(float *)((((a4 + 0x4) + 0x4) + 0x0)) = (u4 + u5);
    return (u0 + u1);
}



float vector3_subtract(int a4, int a5, int a6)
{
    float u0;
    float u1;
    float u2;
    float u3;
    float u4;
    float u5;

    u0 = *(float *)((a5 + 0x0));
    u1 = *(float *)((a6 + 0x0));
    u2 = *(float *)(((a5 + 0x4) + 0x0));
    u3 = *(float *)(((a6 + 0x4) + 0x0));
    u4 = *(float *)((((a5 + 0x4) + 0x4) + 0x0));
    u5 = *(float *)((((a6 + 0x4) + 0x4) + 0x0));
    *(float *)((a4 + 0x0)) = (u0 - u1);
    *(float *)(((a4 + 0x4) + 0x0)) = (u2 - u3);
    *(float *)((((a4 + 0x4) + 0x4) + 0x0)) = (u4 - u5);
    return (u0 - u1);
}

float vector3_subtract_in_place(int a4, int a5)
{
    float u0;
    float u1;
    float u2;
    float u3;
    float u4;
    float u5;

    u0 = *(float *)((a4 + 0x0));
    u1 = *(float *)((a5 + 0x0));
    u2 = *(float *)(((a4 + 0x4) + 0x0));
    u3 = *(float *)(((a5 + 0x4) + 0x0));
    u4 = *(float *)((((a4 + 0x4) + 0x4) + 0x0));
    u5 = *(float *)((((a5 + 0x4) + 0x4) + 0x0));
    *(float *)((((a4 + 0x4) + 0x4) + 0xFFFFFFF8)) = (u0 - u1);
    *(float *)((((a4 + 0x4) + 0x4) + 0xFFFFFFFC)) = (u2 - u3);
    *(float *)((((a4 + 0x4) + 0x4) + 0x0)) = (u4 - u5);
    return (u0 - u1);
}












































































































































































