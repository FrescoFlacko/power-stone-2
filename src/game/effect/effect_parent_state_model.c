/* @unit 0c15fa88-0c15fb90 @fill 00 */
/* Straight-line functions with calls and guards (batch gen_at): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */
void ADXT_SetOutVol(int, int);
int text_entry_session_tick(void);
int text_entry_char_width_at(int, int);
void menu_mode_cursor_sprite_release(void);
void menu_dialog_request_close(int);
void game_reset_flags_and_state(void);
extern void modem_vs_result_frame_tick(void);
extern void profile_step_dispatch_frame(void);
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
int object_destroy_and_unlink(int);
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
void scene_fade_start(int);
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
int effect_tick_parent_state_model(int a4, int a5, int a6, int a7);
extern int effect_model_bank;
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

void menu_synthesis_result_icon_spawn(int a4, int a5);

int effect_spawn_parent_state_model(int a4)
{
    int t0;
    int t3;

    if ((t0 = object_create_with_initializer(0x5, 0x0, 0x1)) != 0) {
        *(unsigned char *)((t0 + 0x1)) = (*(signed char *)((a4 + 0x1)));
        *(unsigned int *)((t0 + 0x4)) = (unsigned int)effect_tick_parent_state_model;
        *(unsigned int *)((t0 + 0x10)) = a4;
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x28)) = *(struct mv3 *)((a4 + 0x28));
        }
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x34)) = *(struct mv3 *)((a4 + 0x34));
        }
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)((t0 + 0x40)) = *(struct mv3 *)((a4 + 0x40));
        }
        *(unsigned char *)((t0 + 0xA8)) = 0x1;
        *(unsigned short *)((t0 + 0xAC)) = 0x1F;
        *(unsigned char *)((t0 + 0xA9)) = 0x1;
        t3 = *(int *)((t0 + 0xC4));
        model_bank_bind_single_part(t3, 0x0, 0x4E, effect_model_bank);
        *(unsigned char *)((t3 + 0x0)) = 0x1;
        *(unsigned short *)((t3 + 0x6)) = 0xF;
    }
}

void render_setup_untextured_material(int a4);

/* manual: share connection setup after existing-entry lookup or allocation. */
int net_ipv4_fragment_receive(int a4, int a5, int a6, int a7, int a8, int a9, int a10, int a11,
                              int a12);

int ppp_pap_wait_result(int a4);

void vmsfs_unpack_entry(int a4, int a5);

void network_setup_poll_name_entry(void);

/* manual: share the mode dispatcher tail using the actual callee arguments. */
int game_state_init_dispatch(void);

int render_get_joint_group_part(int a4, int a5, int a6);

void anim_compose_scene_root_channels(void);

/* manual: iterate the four player records and their one-bit masks together. */
int ranking_panel_join_players_setup(void);

void collision_apply_shape_response(int a4, int a5, int a6, int a7);

void actor_distance_attachment_spawn(int a4);

/* manual: use the object field types and offsets directly. */
int actor_delayed_leap_begin(int a4);

void actor_dash_combo_fall_tick(int a4);

/* manual: use the object field types and offsets directly. */
void actor_event_stop_anim18(int a4);

/* manual: use the object field types and offsets directly. */
void actor_item_pickup_face_begin(int a4);

/* manual: use the object field types and offsets directly. */
void actor_target_hop_start(int a4);

/* manual: use the object field types and offsets directly. */
void actor_command_leap_relaunch(int a4);

/* manual: use the object field types and offsets directly. */
void actor_pair_grab_begin(int a4);

int item_launch_style_drop(int a4, int a5, int a6, float f4);

void object_create_default_transform(void);

void effect_beam_gate_aim_model(int a4);

int stage_spawn_parent_scale_fade(int a4);

/* manual: use the object field types and offsets directly. */
void sound_test_selection_digits_tick(int a4);

void selection_spawn_slot_highlights(void);

void result_ending_fade_out(void);

void effect_spawn_elevated_scale_color(int a4);

void effect_spawn_player_drop_bounce(int a4);


void spawn_owner_expanding_flash_burst(int a4);

void render_initialize_display_state(int a4);

/* manual: add the three vector components in one loop. */
void render_prepare_context_projected_basis(void);

int nlsnd_send_mixer_command(int a4, int a5, int a6);

int network_socket_close_all(void);

int network_interface_flush_scratch(int a4);

int net_channel_open_sync(int a4);


void modem_dp_set_make_break_ratio(int a4, int a5, int a6);

int modem_osif_get10ms_count(void);


void text_entry_delete_forward(void);

int network_menu_connect_server_socket(void);

void font_ascii_to_sjis_string(int a4, int a5);

int render_apply_masked_light_profile(int a4);

/* manual: describe the repeated diagnostic-formatting chain as named callbacks. */
void status_text_build_report(int value);

void debug_camera_slots_init(void);

void adxt_stream_set_channel_volume(int a4, int a5);


/* manual: use the object field types and offsets directly. */
void player_owner_sector_update(int a4);

/* manual: retain the owner pointer and share the countdown path. */
extern void actor_target_ride_hold_tick(void *);

void selection_mode2_phase_dispatch(void);

/* manual: share the position and action check after mode guards. */
int item_check_floor_drop(int a4);

void stage_root_spawn_vector_effects(int a4, int a5);

/* manual: retain the player base and share the initialized action check. */
void item_held_tick(int a4);

/* manual: use the object field types and offsets directly. */
void sound_test_track_digits_update(int a4);

/* manual: share initialization and per-frame object update paths. */
void selection_scene_background_scroll_tick(int a4);

void vmu_menu_refresh_slot_masks(void);

/* manual: use the object field types and offsets directly. */
void player_flash_countdown_tick(int a4);

int collision_debug_step_s8(int a4, int a5, int a6, int a7, int a8);

void network_connection_unlink_entry(int a4);

int network_decode_delta(int a4);

/* from src/gen_cr.c */
extern void ADXERR_CallErrFunc(void *, int);
int ADXF_Stop(int);
void name_entry_reset_editor(void);
void play_time_overlay_spawn(void);
void menu_dialog_open_message(int);
void menu_spawn_diagonal_sprites(void);
int net_control_socket_poll_ready(void);
void net_control_packet_dispatch(int, int, int);
void network_profile_command_handle(int, int, int);
void net_lobby_room_header_draw(void);
void menu_message_log_draw(void);
void camera_slot_start_shake(int, int, int, int, int, int);
void screen_fade_in_start(int, int, int);
void player_sfx_play(int, int);
void player_voice_play(int, int);
float interval_overlap_signed_depth(float, float, float, float);
int collision_body_rising(int);
void player_clear_timer_entries(int);
void player_restore_display_state(int);
void actor_hit_launch_partner_by_index(int, int);
void actor_hit_compute_launch_velocity(int);
void actor_drain_gauge(int, int);
int actor_find_tagged_opponent_b(int);
int actor_heading_to_goal_point(int);
extern int actor_check_target_dash_direction(void *);
int actor_apply_special_grab_action(int, int);
void actor_play_slot_animation(int, int);
int actor_stick_heading(int);
int actor_stick_held(int);
int actor_button_100_pressed(int);
int actor_resolve_attack_command(int);
int actor_dispatch_context_action(int, int);
void actor_release_held_item_flagged(int);
int actor_select_target_from_hold_pose(int, int);
int actor_held_item_can_continue(int);
void item_apply_owner_model_timing(int, int);
void item_apply_pickup_timing(int, int);
void item_release_slot_and_free(int);
int item_apply_model_and_clear_masks(int, int);
void item_enter_state_seven(int, int, int);
void item_dispatch_ballistic_drop(int);
void item_poll_drop_update_gate(int);
int item_dispatch_ground_motion(int);
int item_finish_ground_contact(int);
void item_recoil_arc_dispatch(int);
void item_hand_attach_enter_held(int);
void item_hand_attach_held_tick(int);
int item_spawn_random_thrown(int, int, int);
void actor_build_axis_flags(int, int);
void stage_spawn_twin_shards(int, int);
void motion_keyframe_interpolate(int);
void smoke_puff_spawn_rgb_with_vel(int, int, float, float, float, float);
void particle_effect_spawn_by_kind(int, int, int);
int effect_spawn_radial_wave_group(int);
float vector3_add(int, int, int);
int network_socket_write(int, int, int);
void adxf_SetCmdHstry(int, int, int, int, int);
int rand(void);
void audio_send_indexed_command_pair(int, int);
void actor_enter_guard_action(int a4);
void actor_held_combo_begin(int a4);
void actor_spinning_hop_enter(int a4);
extern void item_hand_attach_mode_dispatch(void *);
void stage_attachment_heading_ease(int a4);
extern void effect_spin_and_scale_tick(void *);
extern void net_lobby_send_fade_notice(void);
void actor_pop_launch_start(int a4);
extern void item_reset_visual_state(void *);
void effect_spawn_owner_scale_sweep(int a4);
int actor_scale_grow_tick(int a4, int a5, int a6);
void effect_spawn_player_particle_trail(int a4);
extern void credits_text_line_tick(int);
void actor_enter_revert_form_action(int a4);
void actor_grab_slam_start(int a4);
void actor_plunge_strike_launch(int a4);
extern void actor_init_model_axis_flags(void *);
extern void stage_mode_two_axis_init(void *);
int effect_spawn_owner_scale_jitter(int a4, int a5);
extern void net_lobby_exit_fade_tick(void);
extern void overlay_fade_sprite_tick(void *);
void actor_launch_move33_start(int a4);
void actor_release_held_item_reset(int a4, int a5);
void actor_lift_throw_release_tick(int a4);
void net_exit_reset_and_fade(void);
void actor_grab_hold_start(int a4);
void actor_item_heave_release_check(int a4);
void actor_child_axis_init(int a4);
void stage_drop_block_dust(int a4);
void menu_scale_growth_tick(int a4);
extern void effect_owner_debris_tumble_tick(void *);
int ADXF_Seek(int a4, int a5, int a6);
extern void actor_neutral_input_poll(void *);
void actor_item_lob_begin(int a4);
void actor_spin_attack_windup_tick(int a4);
int actor_tick_display_phase(int a4, int a5, int a6, int a7);
int actor_tick_phase_timer(int a4, int a5, int a6, int a7);
float collision_sphere_cylinder_overlap(int a4, int a5);
void item_rise_fade_out_tick(int a4);
int effect_flag_parts_spin_second(int a4);
extern void effect_grow_darken_tick(void *);
int effect_tick_parent_state_model(int a4, int a5, int a6, int a7);
extern void motion_keyframe_update(void *);
extern void effect_tick_owner_state_spinner(void *);
int effect_update_radial_wave_launcher(int a4, int a5, int a6, int a7);
void actor_update_phase_vectors(int a4);
void actor_enter_guard_action(int a4);
void actor_held_combo_begin(int a4);
void actor_spinning_hop_enter(int a4);
extern void item_hand_attach_mode_dispatch(void *);
void stage_attachment_heading_ease(int a4);
extern void effect_spin_and_scale_tick(void *);
extern void net_lobby_send_fade_notice(void);
void actor_pop_launch_start(int a4);
extern void item_reset_visual_state(void *);
void effect_spawn_owner_scale_sweep(int a4);
void effect_spawn_player_particle_trail(int a4);
extern void credits_text_line_tick(int);
void actor_enter_revert_form_action(int a4);
void actor_grab_slam_start(int a4);
void actor_plunge_strike_launch(int a4);
extern void actor_init_model_axis_flags(void *);
extern void stage_mode_two_axis_init(void *);
int effect_spawn_owner_scale_jitter(int a4, int a5);
extern void net_lobby_exit_fade_tick(void);
void actor_launch_move33_start(int a4);
void actor_release_held_item_reset(int a4, int a5);
void actor_lift_throw_release_tick(int a4);
void net_exit_reset_and_fade(void);
void actor_grab_hold_start(int a4);
void actor_item_heave_release_check(int a4);
void actor_child_axis_init(int a4);
void stage_drop_block_dust(int a4);
void menu_scale_growth_tick(int a4);
extern void effect_owner_debris_tumble_tick(void *);
int ADXF_Seek(int a4, int a5, int a6);
extern void actor_neutral_input_poll(void *);
void actor_item_lob_begin(int a4);
void actor_spin_attack_windup_tick(int a4);
int actor_tick_phase_timer(int a4, int a5, int a6, int a7);
float collision_sphere_cylinder_overlap(int a4, int a5);
void item_rise_fade_out_tick(int a4);
int effect_flag_parts_spin_second(int a4);
extern void effect_grow_darken_tick(void *);
int effect_tick_parent_state_model(int a4, int a5, int a6, int a7)
{
    struct Parent {
        char pad[0x3818];
        unsigned short state;
    };
    struct Fields {
        char pad_0[16];
        struct Parent *field_10;
        union {
            signed char signed_char;
            unsigned char unsigned_char;
        } phase;
        char pad_15[147];
        unsigned char visible;
    };

    switch (((struct Fields *)a4)->phase.signed_char) {
    case 0:
        ((struct Fields *)a4)->visible = 1;
        ((struct Fields *)a4)->phase.signed_char++;
    case 1: {
        struct mv3 {
            int w[3];
        };
        *(struct mv3 *)(a4 + 0x28) = *(struct mv3 *)((int)((struct Fields *)a4)->field_10 + 0x28);
    }
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)(a4 + 0x34) =
                *(struct mv3 *)((int)((struct Fields *)a4)->field_10 + 0x34);
        }
        {
            struct mv3 {
                int w[3];
            };
            *(struct mv3 *)(a4 + 0x40) =
                *(struct mv3 *)((int)((struct Fields *)a4)->field_10 + 0x40);
        }
        if (((struct Fields *)a4)->field_10->state == 0x45F)
            return 0x3818;
        ((struct Fields *)a4)->phase.unsigned_char = ((struct Fields *)a4)->phase.signed_char + 1;
    default:
        return object_destroy_and_unlink(a4);
    }
}

extern void motion_keyframe_update(void *);
extern void effect_tick_owner_state_spinner(void *);
int effect_update_radial_wave_launcher(int a4, int a5, int a6, int a7);
void actor_update_phase_vectors(int a4);
