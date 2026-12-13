/* Straight-line functions with calls and guards (batch gen_bi): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void ADXF_Close(int);
void ADXSJD_SetInSj(int, int);
void ADXSJD_Start(int);
int text_entry_ctrl_modifier_held(void);
int text_entry_shift_modifier_held(void);
int text_entry_alt_modifier_held(void);
int text_entry_get_charset_mode(void);
void text_entry_set_charset_mode(int);
int text_entry_is_kana_mode(void);
void text_entry_toggle_romaji_mode(void);
int text_entry_delete_prefix_bytes(int, int);
void text_entry_delete_backward(int);
void menu_mode_selection_sprites_spawn(void);
void text_entry_release_sprites(void);
int lobby_draw_player_name_label(int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
void anim_channel_start_animation(int, int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void vmu_reset_all_save_data(void);
void menu_banner_object_spawn(int);
extern void menu_objects_locked_flush();
int menu_record_flags_any(int);
extern void * object_list_insert_end(int, int);
void object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
int round_is_active_stage_three(void);
void round_player_clear_choices(int);
int camera_player_above_floor(int);
void camera_script_install(int, int);
void text_glyph_queue_string(int, int);
void vec3_transform_point_with_matrix(int, int);
void vec3_transform_vector_with_matrix(int, int);
void audio_play_player_sound(int, int);
int mode_menu_find_pad_pressed(int);
void collision_body_config_set(int, int, int, int, int, int, int, int);
int collision_body_rising(int);
void actor_attack_hit_feedback(int, int, int);
void actor_hit_dispatch_or_damage(int, int);
int actor_hit_enter_tech_recovery(int);
int actor_launch_check_landing(int);
int actor_launch_check_wall_bounce(int);
void actor_bounce_land_impact(int);
void actor_landing_enter_snap(int);
void actor_select_common_animation(int, int);
int actor_stick_heading(int);
int actor_button_100_pressed(int);
int actor_landing_check(int, int, int);
int actor_attack_button_kind(int);
int actor_set_stance_on_flag80(int);
int actor_resolve_attack_command(int);
int actor_target_within_attack_range(int);
int actor_check_opponent_grab_range(int);
int actor_dispatch_context_action(int, int);
void actor_play_knockdown_pose_secondary(int);
void actor_set_action(int, int, int);
int difficulty_roll_chance_check(void);
int item_owner_grip_lost(int);
void item_enter_state(int, int, int);
int item_check_player_interaction(int, int, int);
void item_tracking_shot_begin(int);
void item_tracking_shot_tick(int);
int item_spawn_thrown(int, int, int, int, int, int);
int stage_spawn_object_from_desc(int);
int item204_set_state_and_parts(int, int, int);
void stage_item_chase_immediate(int);
void stage_item_chase_then_settle(int);
void stage_item_chase_and_flash(int);
int menu_input_slot_has_flags(int, int);
int menu_input_confirm_pressed(void);
int menu_input_cancel_pressed(void);
int menu_input_player_press0(int, int);
extern int menu_cursor_step_v_page5_range(int, int, int);
void menu_mode_enter_stage_one(int);
void item_event_enter_phase4(int);
void item_event_enter_end_phase(int);
void menu_actor_set_mode(int);
void ui_text_box_set_message(int, ...);
int ui_text_box_get_state(void);
void ui_prompt_cursor_spawn_sfx(void);
int actor_set_matched_animation_pair(int, int, int, int);
void effect_pair_vectors_spawn(int, int, int, int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int matrix_load_scalar_bank(int);
int matrix_select_stack(int);
void matrix_translate_to_point(float, float, float);
void matrix_load_extension_identity(void);
int vector3_add_in_place(int, int);
float vector3_point_distance(int, int);
void render_projection_set_fov_y_rh(int, float, float, float);
int nlsnd_validate_pack_unload(int);
int nlsnd_free_pack_slot(int, int, int);
void nlsnd_stream_set_channel_filter(int, int);
void nlsnd_stream_set_channel_resonance(int, int);
void tcp_disp_allocate_buffers(void);
int access_debug_trace_noop(void);
int network_subsystem_initialize(void);
int access_os_htons(int);
void sync_start_and_wait_flag_one(void);
int sync_get_scaled_count(void);
int net_arp_free_entry(int);
int network_channel_get_open_slot(int);
int access_tcp_port_in_use(int, int);
int channel_check_open(int);
int sjmem_lock_interrupts(void);
int kamui_is_native_buffer_address(int);
int modem_read_dp_ram(int, int);
void modem_data_pump_error(int);
void modem_dte_send_next_break(void);
extern void modem_dte_invoke_tx_callback(void);
int middleware_mw_rna_err_call_func(int, ...);
int kamui_is_native_buffer_desc(int);
int modem_send_message(void);
void modem_setup_timer(int, int);
int modem_timer_expired(void);
void modem_configure_dte(int);
int modem_v25ter_start_message(int);
void modem_v25ter_flush(void);
void modem_dce_set_tx_phase(int);
void modem_ready_link_reset(void);
void SJMEM_Unlock(int, int);
extern int _builtin_tas(char *);
int adxf_CreateAdxFs(void);
int adxf_SetFileInfo(int, int);
int kdRecvFrame(void);
int kdSetCallback(int, int, int);
int kmiWriteRegister(int, int);
int kmyReleaseRenderPacket(int);
int memcpy(int, int, int);
void mpdrv_dpf(int, ...);
int mpdrv_set_allstatreq_ns(int);
int mpdrv_set_arctrl_ns(int, int);
int mpdrv_set_dkill_ns(int);
int mpdrv_set_dreq_ns(int);
int mpdrv_set_ft4ctrl_ns(int, int);
int mpdrv_set_getcond_ns(int, int);
int mpdrv_set_getminfo_ns(int, int, int);
int rand(void);
int syG2Read(int, int, int, int, int, int);
void syRtcDbgWriteLog(int);
void effect_spawn_screen_fade_hold(int a4);
void hud_spawn_radial_scale_envelope(int a4, int a5);
void adxt_start_sj(int a4, int a5);
int kamui_zero_memory(int a4, int a5);
void text_entry_backspace_or_clear(void);
void text_entry_key_kana_submode(void);
void render_setup_split_projection(float f4, float f5);
void lobby_update_primary_ready_label(int a4);
int model_bank_update_object_bounds(int a4, int a5, int a6);
extern void menu_vmu_status_banner_tick(void *);
extern void menu_record_banner_delay_tick(void *);
int stage_spawn_end_state_fade(int a4, int a5);
int interp_int3_linear(int a4, int a5, int a6, int a7, int a8, int a9);
void interp_float4_linear(int a4, int a5, int a6, int a7, int a8, int a9);
extern void collision_record_shape_contact(void *, void *, void *);
int player_palette_resolve_set(int a4);
extern void actor_grab_range_countdown(void *);
int actor_try_start_dash_mode(int a4);
extern void actor_push_along_heading(void *, float, int);
void actor_substate_dodge_or_action_dispatch(int a4);
void actor_stick_velocity_update(int a4, float f4);
void actor_wait_animation_then_fall(int a4);
void item_tracking_shot_dispatch(int a4);
int item_spawn_random_thrown(int a4, int a5, int a6);
int stage_spawn_object_list(int a4, int a5, int a6);
void stage_drum_wave_effect(int a4);
int item204_tick_hit_flash(int a4);
int stage_entrance_riser_spawn(void);
void stage_item_chase_dispatch(int a4);
void sound_test_refresh_track_count(int a4);
int menu_input_adjust_wrapped_value(int a4, int a5, int a6, int a7, int a8, int a9, int a10);
void menu_synthesis_preview_item_spawn(int a4, int a5, int a6);
void menu_spawn_screen_object(int a4, int a5, int a6);
void effect_radial_burst_advance_frame(int a4);
void effect_vector_lerp_xyzw(int a4, int a5, int a6, int a7, int a8, int a9);
void effect_spawn_pop_shrink(int a4, int a5);
int motion_vector_state_countdown(int a4, int a5, int a6, int a7);
extern float math_sin_half_tan_series(float, void *);
float math_sin_radians(float f4);
extern float math_tan_quadrant_series(float, void *);
int matrix_stack_pop_levels(int a4);
int nlsnd_pack_unload_async(int a4);
int tcp_disp_init(void);
void net_arp_update_table(void);
int network_initialize_configuration(void);
int access_tcp_generate_local_port(int a4);
int access_tcp_get_sockopt(int a4, int a5, int a6, int a7);
int syRtcAicaGetCount(int a4);
void adxf_SetCmdHstry(int a4, int a5, int a6, int a7, int a8);
int ADXF_Open(int a4, int a5);
int kdSetAllStatusRequestEx(int a4, int a5);
int kdSetDeviceKillEx(int a4, int a5);
int kdSetDeviceRequestEx(int a4, int a5);
int kdSetGetConditionEx(int a4, int a5, int a6);
int kdSetGetMediaInfoEx(int a4, int a5, int a6, int a7);
int kdSetFT4ControlEx(int a4, int a5, int a6);
int kdSetARControlEx(int a4, int a5, int a6);
void mwRnaSetOutVol(int a4, int a5);
int SJMEM_IsGetChunk(int a4, int a5, int a6, int a7);
void kmi_display_registers_commit(void);
int kmyDeleteNativeBuffer(int a4, int a5);
void modem_dp_apply_new_config(void);
void nlsnd_sound_set_pitch(int a4, int a5, int a6);
int kmyGetBGPlaneBase(int a4, int a5);
int modem_measure_signal_ratio(void);
void modem_reconfigure_dte(void);
int modem_v25ter_put(int a4);
void modem_dce_discard_long_frames(void);
void modem_update_pc_tx_cnt(void);
void modem_transfer_timer_poll(void);
void player_request_clear_slot_state(int a4);
int lobby_update_player_icon_and_name(int a4);
float camera_max_player_focus_dist(int a4);
void camera_script_select_start(int a4);
void collision_point_transform_by_part(int a4, int a5, int a6);
int actor_hit_try_tech_recovery(int a4);
void actor_subtype_anim_fall_tick(int a4);
int actor_select_held_item_attack(int a4);
int actor_target_above_check(int a4);
void actor_release_held_item_alternate(int a4);
void effect_phase_tick_timeout_reset(int a4);
void stage_item_pattern_animation(int a4, int a5);
int menu_cursor_player_step_v_clamp(int a4, int a5, int a6);
void item_event_message_then_end_phase(int a4);
void item_event_select_unlock_entry(int a4);
void item_event_message_then_stage_one(int a4);
void menu_actor_mode_five_tick(void);






int kamui_zero_memory(int a4, int a5)
{
    int t0;
    int t1;
    int t2;
    int t3;
    int t4;
    int t5;
    int t6;
    int t7;

    if (((a4 | a5) & 7) == 0) {
        t0 = a4;
        t1 = ((unsigned int)((unsigned int)a5 >> 2) >> 1);
        for (;;) {
            t1 = (t1 - 0x1);
            *(float *)((t0 + 0x0)) = 0.0f;
            *(float *)(((t0 + 0x0) + 4)) = 0.0f;
            t0 = (t0 + 0x8);
            if (t1 == 0) {
                break;
            }
        }
        return (a4 | a5);
    }
    if (((a4 | a5) & 3) == 0) {
        t2 = a4;
        t3 = ((unsigned int)a5 >> 2);
        for (;;) {
            t3 = (t3 - 0x1);
            *(unsigned int *)((t2 + 0x0)) = 0x0;
            t2 = (t2 + 0x4);
            if (t3 == 0) {
                break;
            }
        }
        return 0x0;
    }
    if (((a4 | a5) & 1) == 0) {
        t4 = a4;
        t5 = ((unsigned int)a5 >> 1);
        for (;;) {
            t5 = (t5 - 0x1);
            *(unsigned short *)((t4 + 0x0)) = 0x0;
            t4 = (t4 + 0x2);
            if (t5 == 0) {
                break;
            }
        }
        return 0x0;
    }
    t6 = a4;
    t7 = a5;
    for (;;) {
        t7 = (t7 - 0x1);
        *(unsigned char *)((t6 + 0x0)) = 0x0;
        t6 = (t6 + 0x1);
        if (t7 == 0) {
            break;
        }
    }
    return 0x0;
}






































































int matrix_stack_pop_levels(int a4)
{
    int t0;
    int t1;
    int t3;
    int t4;
    int t6;

    t0 = *(short *)0xC868774;
    t1 = a4;
    if ((int)a4 <= 0) {
        t1 = 0x1;
    }
    t3 = *(short *)0xC868776;
    t4 = (t0 - t1);
    if ((int)t0 < (int)t1) {
        t4 = 0x0;
    }
    t6 = *(int *)0xC868778;
    *(unsigned short *)0xC868774 = t4;
    if ((int)t4 < (int)t3) {
        *(unsigned int *)0xC86877C = (t6 + ((unsigned int)(t4 << 8) >> 2));
    }
    return ((((int)t0 >= (int)t1)) ? 1 : 0);
}




























































