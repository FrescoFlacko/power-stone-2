/* Straight-line functions with calls and guards (batch gen_bl): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct { int w[3]; } Stk3;
void resource_scene_bank_dispatch(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
int anim_channel_start_animation(int, int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
int vmu_ready_slot_mask(void);
int vmu_slot_flag36_mask(void);
void stage_light_fog_apply_scene_mode(int, int);
void object_system_reset_all(void);
int object_create_with_initializer(int, int, int);
void model_subpart_pool_a_alloc(int);
void model_subpart_pool_b_alloc(int);
extern int camera_slot_set_mode(int, int, int, int, int, int, int, void *, void *);
void camera_all_slots_apply_request(int);
void vec3_transform_point_with_matrix(int, int);
void adxt_play_track_from_index(int);
int adxt_play_track_from_entry(int, int);
void player_voice_play(int, int);
int player_env_cue_play_bank0(int, int);
extern void audio_play_command_entry(void *, int, int, void *);
void audio_play_player_sound(int, int);
void mode_menu_set_ready_and_step(void);
int scene_fade_start(void);
void rtc_server_mode_set_if_clear(void);
void actor_integrate_fall_height(int);
void player_hit_apply_row_with_command(int, int, int);
int actor_launch_check_landing(int);
void actor_distance_attachment_spawn(int);
void actor_hold_pose_start(int);
void actor_hold_pose_tick(int);
int actor_find_tagged_opponent(int);
int actor_tick_press_counter(int, int);
int actor_snap_floor_height_ahead(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_landing_check(int, int, int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
int item_apply_model_and_clear_masks(int, int);
void item_enter_state(int, int, int);
int stage_item_pool_pop_queued(void);
void stage_item_pattern_animation(int, int);
int menu_input_player_press0(int, int);
int ui_slide_panel_spawn(void);
int shop_preview_panel_create(void);
void item_event_check_spawn_list(int);
void item_event_check_pending_unlock(int);
void item_event_intro_sequence(int);
void item_event_select_unlock_entry(int);
extern void item_event_unlock_message_sequence(void *);
extern void item_event_reward_message_sequence(void *);
void item_event_message_then_stage_one(int);
void item_event_message_then_end_phase(int);
void item_event_swap_widget_stage_one(int);
void menu_actor_set_mode(int);
int ui_slide_banner_spawn(void);
int ui_score_counter_spawn(void);
int ui_text_box_spawn(void);
int menu_actor_spawn_list(int, int);
int actor_set_matched_animation_pair(int, int, int, int);
void menu_overlay_pair_spawn(void);
extern void menu_spawn_scaled_model_group(int, int, void *, void *);
void net_menu_open_top(int);
void smoke_puff_spawn_double_player_ring(int, int);
int effect_seven_part_construct_spawn(int, int, int, int, float);
int effect_launch_configured_projectile(int, int, int, int);
void texture_surfaces_free_all(void);
float math_signed_sqrt(float);
int math_atan_angle16(float);
float math_cos_angle16(int);
float math_sin_angle16(int);
int vector3_add_in_place(int, int);
float vector3_add(int, int, int);
float vector3_point_distance(int, int);
int serial_service_close_hook(void);
int access_os_init(void);
int access_os_htons(int);
int sync_get_scaled_count(void);
int net_iface_table_reset(void);
int network_channel_table_initialize(void);
int maple_endpoint_tables_reset(void);
int access_tcp_init(void);
int runtime_memory_compare(int, int, int);
int access_mp_init(void);
int stream_get_total_queued_bytes(int);
int access_udp_init(void);
int access_udp_port_used(int);
void network_lcp_emit_option(int, int, int, int, int);
void ov_interrupt_lock(int);
void ov_interrupt_unlock(int);
int shinobi_cache_purge_all(void);
void modem_write_dp_ram(int, int, int);
int modem_target_get_td(void);
void modem_break_check(void);
void modem_dte_stop_escape(void);
int middleware_mw_rna_err_call_func(int, ...);
void nlsnd_sound_set_quartet_level(int, int, int);
void nlsnd_sound_set_pitch(int, int, int);
void nlsnd_sound_set_filter_values(int, int, int);
void nlsnd_sound_set_envelope_level(int, int);
void nlsnd_sound_load_stream_header(int, int);
int kamui_is_native_buffer_desc(int);
void modem_setup_timer(int, int);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
int kmiSetFogDMA(int, int, int, int);
int kmyAllocateArea(int, int, int);
int kmyConvertAddress64to32(int);
int memcpy(int, int, int);
int ovGetLibTbl(int);
int vmsfs_c_getstate(int);
void vmsfs_c_setfname(int, int, int);
void vmsfs_c_setfunc(int, int);
void vmsfs_c_setparam(int, int, int, int, int, int, int);
void kamui_unlink_vq_page(int a4, int a5);
void stage_intro_prop_spawn(int a4, int a5);
void actor_rear_hop_land_tick(int a4);
int actor_delayed_leap_land(int a4);
void actor_spawn_heavy_landing_effect(int a4);
void actor_turn_hop_recover(int a4);
int actor_hop_lunge_start(int a4);
int actor_track_lunge_start(int a4);
void actor_bounce_fall_tick(int a4);
int actor_mirror_launch_start(int a4);
void boss_spawn_seven_part_construct(int a4);
void item_advance_timed_launch(int a4);
int item_transfer_stage_queue(int a4);
int stage_lever_detect_nearby_player(void);
void stage_item_grow_in_mode(int a4);
int sequence_spawn_text_model(int a4, int a5);
void vmu_menu_dispatch_screen_exit(void);
void selection_value_digits_show(int a4);
int menu_cursor_player_step_v_wrap(int a4, int a5, int a6);
int menu_cursor_player_step_h_wrap(int a4, int a5, int a6);
void shop_menu_widgets_spawn(void);
void menu_actor_mode_three_tick(void);
void shop_event_npc_idle_update(int a4);
void result_ending_start_records(void);
void menu_spawn_sparkle_at(int a4, int a5);
void effect_owner_model_rotation_spawn(int a4, int a5, int a6, int a7);
int player_action_spawn_attachment_effect(int a4);
int effect_scale_motion_integrate(int a4);
void effect_integrate_velocity_accel(int a4);
void effect_motion_integrate(int a4);
void effect_puff_spawn_at(int a4, int a5);
int effect_spawn_at_position(int a4, int a5);
float math_trunc(float f4);
void serial_service_close(void);
int access_init_protocol_stack(void);
int stream_queue_install_header(int a4, int a5, int a6);
int buLoadFileEx(int a4, int a5, int a6, int a7, int a8);
int buRewriteExecFile(int a4, int a5, int a6, int a7, int a8);
void shinobi_cache_init_p2(int a4, int a5, int a6, int a7);
int syTmrGenCountToMicro(int a4, int a5);
void modem_write_tone_detector(int a4, int a5, int a6, int a7, int a8);
int kmySetPassInfo(int a4, int a5, int a6);
int modem_copy_dial_string(int a4, int a5);
void modem_dce_close_tx_buffer(void);
void syintchk_serial_finish(void);
void vmu_profile_unlock_up_to_level(int a4, int a5);
void menu_vmu_probe_slot_flags(int a4);
int model_attach_subpart_pool_a(int a4, int a5);
int model_attach_subpart_pool_b(int a4, int a5);
void camera_all_slots_set_mode(int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11);
void camera_slots_set_framing_limits(int a4, int a5, int a6, int a7);
float vec2_cosine_similarity(float f4, float f5, float f6, float f7);
extern void audio_play_mode_sound_set(int, int, int, void *);
void ui_spawn_stage_marker(void);
void collision_point_quadrant_bit_set(int a4, float f4, float f5);
void collision_point_quadrant_high_bit_set(int a4, float f4, float f5);
int actor_attach_hold_start(int a4);
void actor_hold_pose_update(int a4);
int actor_heading_to_target(int a4);
int actor_heading_to_sub_target(int a4);
int actor_command_available(int a4, int a5);
int actor_command_pair_select(int a4);
void actor_command_finish_on_motion(int a4);
int player_action_allows_damage_response(int a4);
int stage_spring_catch_player(int a4);
void effect_spawn_parent_alpha(int a4);
void stage_item_hide_with_effect(int a4);
void effect_rising_fade_column_spawn(int a4);
void stage_item_alt_pattern_animation(int a4);
void stage_light_music_select(void);
int option_menu_settings_changed(void);
extern void item_event_phase_dispatch(void *);
void effect_attached_visual_show(int a4);
int effect_spawn_silent_puff(int a4, int a5, int a6, float f4);
int effect_spawn_audible_puff(int a4, int a5, int a6, float f4);
int object_transition_near_player(int a4);
void texture_manager_reset(void);
int sys_interrupt_set_priority(int a4, int a5);
int access_udp_new_port(void);
void network_lcp_write_options(int a4, int a5, int a6);
int _rsfts(int a4, int a5, int a6);
int ovSearchLibByUuid(int a4);
int ovLibOpen(int a4);
int buCalcBackupFileSize(int a4, int a5, int a6);
int kamui_mem_copy(int a4, int a5, int a6);
void mwRnaSetOutPan(int a4, int a5, int a6);
int kmyWriteFogDMA(int a4);
int kmyAllocateFrameBuffer(int a4, int a5, int a6);
void nlsnd_sound_set_extended_parameter(int a4, int a5, int a6, int a7);
void modem_poll_carrier_timers(void);
int modem_dial_line_est_abort(void);
void camera_slot_start_shake(int a4, int a5, int a6, int a7, int a8, int a9);





















































int effect_scale_motion_integrate(int a4);

void effect_integrate_velocity_accel(int a4);

void effect_motion_integrate(int a4);
















void shinobi_cache_init_p2(int a4, int a5, int a6, int a7)
{
    int stk[4];

    *(unsigned int *)(((int)stk + 4)) = a4;
    *(unsigned short *)(((int)stk + 8)) = (_builtin_get_imask());
    _builtin_set_imask(0xF);
    shinobi_cache_purge_all();
    *(unsigned int *)0xFF00001C = (*(int *)(((int)stk + 4)));
    *(unsigned int *)0xFF00001C = (((*(int *)0xFF00001C) & 0xFFFFF7FF) | 0x800);
    *(unsigned int *)0xFF00001C = (((*(int *)0xFF00001C) & 0xFFFFFFF7) | 0x8);
    _builtin_set_imask(((unsigned int)((((*(short *)(((int)stk + 8))) & 0xF) << 2) << 2) >> 4));
}
























































































int kamui_mem_copy(int a4, int a5, int a6)
{
    int t0;
    int t1;
    int t2;
    float u3;
    float u4;
    int t5;
    int t6;
    int t7;
    int t8;
    int t9;
    int t10;
    int t11;
    int t12;
    int t13;
    int t14;
    int t15;
    int t16;

    if ((((a4 | a5) | a6) & 7) == 0) {
        t0 = a4;
        t1 = a5;
        t2 = ((unsigned int)((unsigned int)a6 >> 2) >> 1);
        for (;;) {
            u3 = *(float *)((t1 + 0x0));
            u4 = *(float *)(((t1 + 0x0) + 4));
            t1 = (t1 + 0x8);
            t2 = (t2 - 0x1);
            *(float *)((t0 + 0x0)) = u3;
            *(float *)(((t0 + 0x0) + 4)) = u4;
            t0 = (t0 + 0x8);
            if (t2 == 0) {
                break;
            }
        }
        return ((a4 | a5) | a6);
    }
    if ((((a4 | a5) | a6) & 3) == 0) {
        t5 = a4;
        t6 = a5;
        t7 = ((unsigned int)a6 >> 2);
        for (;;) {
            t8 = *(int *)((t6 + 0x0));
            t6 = (t6 + 0x4);
            t7 = (t7 - 0x1);
            *(unsigned int *)((t5 + 0x0)) = t8;
            t5 = (t5 + 0x4);
            if (t7 == 0) {
                break;
            }
        }
        return t8;
    }
    if ((((a4 | a5) | a6) & 1) == 0) {
        t9 = a4;
        t10 = a5;
        t11 = ((unsigned int)a6 >> 1);
        for (;;) {
            t12 = *(short *)((t10 + 0x0));
            t10 = (t10 + 0x2);
            t11 = (t11 - 0x1);
            *(unsigned short *)((t9 + 0x0)) = t12;
            t9 = (t9 + 0x2);
            if (t11 == 0) {
                break;
            }
        }
        return t12;
    }
    t13 = a4;
    t14 = a5;
    t15 = a6;
    for (;;) {
        t16 = *(signed char *)((t14 + 0x0));
        t14 = (t14 + 0x1);
        t15 = (t15 - 0x1);
        *(unsigned char *)((t13 + 0x0)) = t16;
        t13 = (t13 + 0x1);
        if (t15 == 0) {
            break;
        }
    }
    return t16;
}














