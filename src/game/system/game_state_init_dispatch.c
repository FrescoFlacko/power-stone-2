/* @unit 0c02cb10-0c02cbcc @fill 00 */
/* Straight-line functions with calls and guards (batch gen_at): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct {
    int a, b, c;
} ClearState;
void ADXT_SetOutVol(int, int);
int text_entry_session_tick(void);
int text_entry_char_width_at(int, int);
void menu_mode_cursor_sprite_release(void);
void menu_dialog_request_close(int);
void game_reset_flags_and_state(void);
extern int modem_vs_result_frame_tick(void);
extern int profile_step_dispatch_frame(void);
void font_glyph_cache_init(int);
void player_request_slots_reset(void);
void resource_scene_bank_dispatch(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void anim_matrix_apply_channel_components(int, int, int, int);
void anim_channel_compose_with_model_base(int, int);
int vmu_ready_slot_mask(void);
int vmu_save_slot_mask(void);
int vmu_net_slot_mask(void);
int vmu_slot_flag28_mask(void);
int vmu_slot_flag32_mask(void);
int vmu_slot_flag36_mask(void);
int vmu_slot_flag40_mask(void);
int vmu_five_free_blocks_mask(void);
int vmu_ready_save_capacity_mask(void);
int vmu_six_free_blocks_mask(void);
int vmu_ready_slots_min5_blocks_mask(void);
int status_text_append_unit_id(int);
int status_text_append_record_scores(int);
int status_text_append_unlock_bits(int);
int status_text_append_shp_count(int);
extern void *status_text_append_play_time(void *);
int status_text_append_user_i_bytes(int);
int status_text_append_user_d_bytes(int);
int status_text_append_hpl_hst(int);
int status_text_append_shc_count(int);
int status_text_append_shop_items(int);
void stage_light_fog_apply_scene_mode(int, int);
void object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
void selection_pick_frame_tick(void);
void selection_team_frame_tick(void);
void selection_frame_tick(void);
void ranking_panel_assign_random_choices(void);
void ranking_scene_tick(void);
void round_intro_sequence_tick(void);
void stage_intro_sequence_tick(void);
void camera_all_slots_reset_defaults(void);
void screen_fade_out_start(int, int, int);
void screen_fade_clear(void);
void matrix_extract_translation_vec3(int, int);
void audio_play_player_sound(int, int);
void audio_reset_playback_state(void);
void adxt_ramp_preset_one_to_zero(int, int);
void audio_restore_requested_stereo_volume(void);
void selection_mode2_slots_reset(void);
void selection_phase5_entry_dispatch(void);
void selection_phase6_subphase_dispatch(void);
void selection_disconnect_notice_update(void);
int scene_fade_start(int);
int collision_body_region_add_other(int, int, int);
void collision_body_floor_test_shape(int, int, int);
void collision_body_config_set(int, int, int, int, int, int, int, int);
void actor_item_grab_begin(int);
void player_hit_reenter_command_state(int, int);
void vib_stop_all_ports(void);
int vec_heading_toward(int, int);
void actor_spawn_landing_surface_effect(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_landing_check(int, int, int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
int actor_dash_combo_try_start(int, int);
void actor_set_mirrored_anim_pair(int, int, int, int);
void actor_reset_command_index(int);
void actor_run_timed_commands(int, int);
void player_init_health_for_stage_tier(int, int);
int player_check_active_slot_status(void);
float player_apply_scaled_action_damage(int, int, float);
void item_enter_state(int, int, int);
int item_check_player_interaction(int, int, int);
void item_player_attachment_spawn(int);
int item_spawn_drop_actor(int, int, int, int, int);
void mesh_shift_uv_with_wrap(int, int);
void sound_test_playback_draw_digits(int, int, int);
void sound_test_selection_draw_digits(int, int, int);
void ui_object_apply_perspective_scale(int);
extern void menu_synthesis_result_icon_tick(void *);
void result_ending_run_collection(void);
void result_ending_run_records(void);
void effect_tick_four_frame_ring(int);
void player_model_highlight(int, int);
int render_spawn_owner_attachment(int, int, int, int, int, int, int, int);
void effect_pair_vectors_spawn(int, int, int, int, int);
float math_signed_sqrt(float);
int math_atan_angle16(float);
int math_atan2_angle16(float, float);
float math_cos_angle16(int);
float math_sin_angle16(int);
void matrix_transform_direction(int, int);
int matrix_store_current(int);
void matrix_load_scalar_bank(int);
int matrix_select_stack(int);
void matrix_transpose_current_bank(void);
void matrix_load_extension_identity(void);
int vector3_add_in_place(int, int);
float vector3_resize_output(int, int, float);
float vector3_length(int);
float vector3_subtract(int, int, int);
void render_light_set_intensity(float);
void render_light_set_direction_vector(int);
void render_light_set_position_vector(int);
extern void render_color_scale_set_both(float, float, float);
int nlsnd_enqueue_command(int);
int network_ppp_is_abort(void);
int access_stream_open_and_configure(int);
int network_descriptor_reset_fields(int);
void network_buffer_zero_bytes(int, int);
extern int network_socket_connect(int, void *, int);
int network_reverse_halfword_bytes(int);
extern int network_socket_close(int);
extern int network_socket_open(int, int, int);
int access_os_alloc_buffs(void);
void access_os_free_buffs(int);
int network_interface_clear_scratch(int);
extern int access_dl_send(void *, void *, int, int);
int net_ipv4_fragment_insert(int, int, int, int, int, int);
int net_ipv4_frag_find_or_alloc(int, int, int, int);
int net_ipv4_fragment_assembly_unlink(int, int, int);
void network_pp_timerproc(void);
void handshake_store_slot(void);
void handshake_jump_slot(void);
int network_trace_enable(void);
int network_trace_disable(void);
int access_tcp_socket(void);
int access_tcp_bind(int, int, int, int);
int access_tcp_listen(int, int, int);
int access_tcp_init_sockopt(int, int, int, int, int, int, int);
int access_tcp_close(int);
int net_get_be16(int);
void network_pp_fsm_close(int);
void ppp_pap_close_link(int);
int net_buffer_read_bytes(int, int, int);
int kamui_process_vertex_render_state(int);
int kamui_pack_material_parameters(int, int);
void kamui_fb_sort_by_address(int, int);
int kamui_texture_compact_bank(int, int, int);
void modem_write_dp_ram(int, int, int);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
int memcpy(int, int, int);
int memset(int, int, int);
int strcat(int, int);
int strlen(int);
int syTmrCountToMicro(int);
int syTmrGetCount(void);
int status_text_append(int, int);
void matrix_extract_origin_thunk(int, int);
extern void handshake_jump_step(int, int, int, int);
void menu_synthesis_result_icon_spawn(int a4, int a5);
int effect_spawn_parent_state_model(int a4);
void render_setup_untextured_material(int a4);
int net_ipv4_fragment_receive(int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11,
                              int a12);
int ppp_pap_wait_result(int a4);
void vmsfs_unpack_entry(int a4, int a5);
void network_setup_poll_name_entry(void);
int game_state_init_dispatch(void);
int render_get_joint_group_part(int a4, int a5, int a6);
void anim_compose_scene_root_channels(void);
int ranking_panel_join_players_setup(void);
void collision_apply_shape_response(int a4, int a5, int a6, int a7);
void actor_distance_attachment_spawn(int a4);
int actor_delayed_leap_begin(int a4);
void actor_dash_combo_fall_tick(int a4);
void actor_event_stop_anim18(int a4);
void actor_item_pickup_face_begin(int a4);
void actor_target_hop_start(int a4);
void actor_command_leap_relaunch(int a4);
void actor_pair_grab_begin(int a4);
int item_launch_style_drop(int a4, int a5, int a6, float f4);
void object_create_default_transform(void);
void effect_beam_gate_aim_model(int a4);
int stage_spawn_parent_scale_fade(int a4);
void sound_test_selection_digits_tick(int a4);
void selection_spawn_slot_highlights(void);
void result_ending_fade_out(void);
void effect_spawn_elevated_scale_color(int a4);
void effect_spawn_player_drop_bounce(int a4);
extern void effect_tick_owner_ring(void *);
void spawn_owner_expanding_flash_burst(int a4);
void render_initialize_display_state(int a4);
void render_prepare_context_projected_basis(void);
int nlsnd_send_mixer_command(int a4, int a5, int a6);
int network_socket_close_all(void);
int network_interface_flush_scratch(int a4);
int net_channel_open_sync(int a4);
int kmyGarbageCollection(void);
void modem_dp_set_make_break_ratio(int a4, int a5, int a6);
int modem_osif_get10ms_count(void);
void syG2DmaEndIntrruptHandler(int a4);
void text_entry_delete_forward(void);
int network_menu_connect_server_socket(void);
void font_ascii_to_sjis_string(int a4, int a5);
int render_apply_masked_light_profile(int a4);
void status_text_build_report(int a4);
void debug_camera_slots_init(void);
void adxt_stream_set_channel_volume(int a4, int a5);
void mode_menu_claim_player_requests(int a4, int a5);
void player_owner_sector_update(int a4);
extern void actor_target_ride_hold_tick(void *);
void selection_mode2_phase_dispatch(void);
int item_check_floor_drop(int a4);
void stage_root_spawn_vector_effects(int a4, int a5);
void item_held_tick(int a4);
void sound_test_track_digits_update(int a4);
void selection_scene_background_scroll_tick(int a4);
void vmu_menu_refresh_slot_masks(void);
void player_flash_countdown_tick(int a4);
int collision_debug_step_s8(int a4, int a5, int a6, int a7, int a8);
void network_connection_unlink_entry(int a4);
int network_decode_delta(int a4);

/* manual: share connection setup after existing-entry lookup or allocation. */

/* manual: share the mode dispatcher tail using the actual callee arguments. */
int game_state_init_dispatch(void)
{
    switch (*((unsigned char *)0xC541F41)) {
    case 0:
        ++*((unsigned char *)0xC541F41);
        ((ClearState *)0xC542440)->a = ((ClearState *)0xC542440)->b = ((ClearState *)0xC542440)->c =
            0;
        game_reset_flags_and_state();
        vib_stop_all_ports();
        audio_reset_playback_state();
        *((unsigned char *)0xC30EFA5) = 0;
        screen_fade_clear();
        camera_all_slots_reset_defaults();
        stage_light_fog_apply_scene_mode(3, 0);
        audio_restore_requested_stereo_volume();
        resource_scene_bank_dispatch(0x21);
        font_glyph_cache_init(2);
        goto active;
    case 1:
    active:
        if (*((signed char *)0xC541F43) == 0)
            return modem_vs_result_frame_tick();
        else
            return profile_step_dispatch_frame();
    default:
        break;
    }
    return scene_fade_start(6);
}

/* manual: iterate the four player records and their one-bit masks together. */

/* manual: use the object field types and offsets directly. */

/* manual: use the object field types and offsets directly. */

/* manual: use the object field types and offsets directly. */

/* manual: use the object field types and offsets directly. */

/* manual: use the object field types and offsets directly. */

/* manual: use the object field types and offsets directly. */

/* manual: use the object field types and offsets directly. */

/* manual: add the three vector components in one loop. */

/* manual: describe the repeated diagnostic-formatting chain as named callbacks. */

/* manual: use the object field types and offsets directly. */

/* manual: retain the owner pointer and share the countdown path. */

/* manual: share the position and action check after mode guards. */

/* manual: retain the player base and share the initialized action check. */

/* manual: use the object field types and offsets directly. */

/* manual: share initialization and per-frame object update paths. */

/* manual: use the object field types and offsets directly. */
