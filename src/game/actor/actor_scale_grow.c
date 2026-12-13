/* @unit 0c128088-0c1281a8 @fill EE @poolalign 4 */
#include "ps2_object.h"

/* Hand-written repairs of argument, stack-buffer and state-machine reconstruction. */
#define B(a) (*(signed char *)(a))
#define UB(a) (*(unsigned char *)(a))
#define H(a) (*(short *)(a))
#define UH(a) (*(unsigned short *)(a))
#define W(a) (*(int *)(a))
#define F(a) (*(float *)(a))

int network_socket_write(int, void *, int);
int network_socket_close(int);
int network_menu_teardown_session_step(void);
int buDeleteFile(int, const void *);
void adxt_play_nonzero_track(int, int, int, int);
void scene_fade_start(int);
void audio_play_player_sound(int, int);
int actor_tick_press_counter(void *, void *);
void actor_return_to_neutral(void *);
void actor_bound_shake_init(void *);
void actor_bound_shake_settle(void *);
void actor_bound_shake_tick(void *);
void actor_turn_toward_goal_point(void *, int);
void vector3_add_in_place(void *, void *);
int anim_channels_update_playback(void *);
void actor_set_animation_pair(void *, int, int, int, int, int, int);
void camera_slots_set_script_limits(int, int, int);
void camera_all_slots_apply_request(int);

/* manual: preserve the state-specific handle and the three-byte command buffer. */
int menu_lobby_exit_handshake_tick(void);

/* manual: tail call supplies the first fixed save-file name in r5. */
int vmu_delete_save_file(int port);

/* manual: tail call supplies the second fixed save-file name in r5. */
int vmu_download_file_delete(int port);

/* manual: the caller's second argument survives as the fourth callee argument. */
void adxt_play_track_from_entry(int index, int arg);

/* manual: both tail-call arguments and the mode-transition argument are explicit. */
void mode_flow_fade_out_start(void);

/* manual: every state dispatch forwards the object pointer. */
void actor_bound_shake_dispatch(char *obj);

/* manual: retain the initialization size and all seven effect-call arguments. */
void actor_high_jump_tick(char *obj);

/* manual: retain the input as the third sound-call argument on both paths. */
int stage_start_round_camera_turn(int value);

/* manual: distinguish the direct sound request from the preset handle path. */
void stage_layout_apply_camera_preset(int value);

void debug_text_set_cursor(int, int);
int syRtcGetStat(void);
void debug_text_set_color(int);
int syRtcGetDate(void *);
void syRtcSetServerMode(int);
int debug_text_printf(const char *, ...);
int menu_cursor_step_v_wrap_bank1(int, int);
void player_palette_apply(int);
int menu_input_cancel_pressed(void);
int ui_menu_item_group_spawn(int);
char *object_list_insert_end(int, int);
void actor_select_player_animation(void *, int);
void collision_body_config_set(void *, int, int, int, int, int, int, int);
void actor_select_default_animation(void *, int);
int kamui_create_texture_surface(void *, int, int, int);
void kmyEnableASyncCopy(int);
int texture_upload_dispatch(void *, int);
int kmQueryFinishLastTextureDMA(void);
void matrix_push_and_load(void *);
void matrix_multiply_current(int);
void matrix_multiply_by_previous_entry(void);
int matrix_stack_pop_levels(int);
int tcp_disp_api_call(int, void *, void *);
int access_udp_get_address(int, void *);
int channel_get_info(int, void *);

/* manual: the formatter uses stack varargs; the RTC state advances on successful polls. */
void shop_debug_rtc_clock_display(void);

/* manual: the selection helper takes a limit of three and the timer is signed short. */
void equipment_palette_select_tick(char *obj);

/* manual: print all 160 cells using the formatter's stack calling convention. */
void item_availability_debug_print(void);

int actor_scale_grow_tick(int, int, int);
/* manual: allocation takes two ones; the effect call has four stack arguments. */
void actor_scale_grow_spawn(char *source)
{
    char *obj;
    if ((obj = object_list_insert_end(1, 1)) != 0) {
        *((signed char *)(obj + 1)) = *((signed char *)(source + 1));
        *((int *)(obj + 4)) = (int)actor_scale_grow_tick;
        *(Vec3i *)(obj + 40) = *(Vec3i *)(source + 40);
        *((short *)(obj + 0xac)) = 31;
        *((signed char *)(obj + 0xa9)) = 0;
        ((ObjectHead *)obj)->scale.x = ((ObjectHead *)obj)->scale.y = ((ObjectHead *)obj)->scale.z =
            0;
        actor_select_player_animation(obj, 104);
        ((ObjectHead *)obj)->scale.x = ((ObjectHead *)obj)->scale.y = ((ObjectHead *)obj)->scale.z =
            1;
        collision_body_config_set(obj, 1, 67, 1, 256, ~(1 << (*((signed char *)(obj + 1)))), 0, 0);
    }
}

/* manual: byte arguments are spilled and the four stack arguments start with 256. */
void effect_register_collision_sound(char *obj, int kind, int variant);

/* manual: preserve the callback override, asynchronous-copy flag and DMA polling loop. */
int texture_surface_create_and_load(char *header, int index, int source);

/* manual: the lookup fills an eight-byte result and errors map to minus four. */
int net_channel_query_info(short *handle, int *word, short *first, short *second);

/* manual: both request and response point to the same twenty-byte local buffer. */
void request_blank_buffer(void);

int network_reverse_halfword_bytes(int);
int network_reverse_word_bytes(int);
void *memcpy(void *, const void *, unsigned int);
int manual_handle_entry_offset(int, int);
int manual_handle_release_call(int, int);
void ADXERR_CallErrFunc(const char *, ...);
void ADXT_Stop(void *);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
int ADXF_GetFileRange(int, int, int *, int *);
int ADXSTM_OpenRange(int, int, int);
void adxt_start_stm(void *);
int modem_timer_expired(int);
void modem_setup_timer(int *, int);
void modem_target_dp_needs_hook_control(void);
void modem_write_dp_ram(int, int, int);
void modem_write_biquad(int, int, int, int, int, int);
void modem_write_tone_detector(int a4, int a5, int a6, int a7, int a8);
int modem_dte_test_message_empty(void);

/* manual: request and response alias; the final request field is a short ten. */
void request_value_and_ten(int value);

/* manual: preserve both dispatcher buffers and the converted two-byte/four-byte outputs. */
int tcp_channel_accept_peer(int handle, int *word, short *half);

/* manual: dispatcher output has a word and two shorts; all three conversions are separate calls. */
int tcp_request_channel_info(int handle, short *first, int *word, short *second);

/* manual: include the fifth caller argument and a null dispatcher output pointer. */
void tcp_request_send_batch(int handle, int pointer, int size, int last, int extra);

/* manual: both resource operations receive the third input as their second argument. */
int net_socket_a_event(int handle, int release, int value);

/* manual: the sibling wrapper has the same two-argument resource ABI. */
int net_socket_b_event(int handle, int release, int value);

/* manual: the error reporter is variadic and receives its arguments on the stack. */
void adxini_rnaerr_cbfn(int unused, int error);

/* manual: fill both range outputs, retain the nested unlock and report AFS identifiers as varargs. */
void ADXT_StartAfs(char *player, int archive, int file);

/* manual: every timeout test uses its stored deadline; preserve each independent flag update. */
void modem_dp_analyzer(void);

/* manual: the first two register writes have two explicit zero stack arguments. */
void modem_set_tone_c_1650(void);

/* manual: readiness returns false only while the stored deadline has not elapsed. */
int modem_dp_is_clear_down_sent(void);

/* manual: preserve signed-byte request truncation and both timeout branches. */
int modem_dte_test_tx_empty(int request);

/* manual: two global inhibitors guard the stored-deadline test. */
int modem_dte_test_message_empty(void);

void modem_send_dc_cr_lf(void);
void modem_send_message(const void *);
void modem_flash_read_bytes(int, int, void *);
void modem_message_byte_to_dte(int);
void modem_format_unsigned_radix(int, int, int, void *);
void modem_set_dte_for_message(void);
void modem_send_cr_lf(void);
int modem_li_get_lcs(void);
void modem_force_d_cmd(void);
void modem_cmd_resp_to_host(int);
void modem_configure_ecdc(void);
void modem_reconfigure_dce(void);
int modem_dce_set_tx_data(void *);
void modem_dce_tx_data_done(int);

/* manual: retain all output buffers and the formatter's width argument. */
void modem_send_list_of_dial_string(int first, int last);

/* manual: both prefix and formatted digits update the output column counter. */
void modem_send_conf_to_dte(signed char *prefix, int value, int width);

/* manual: honor the suppression flags and pass a real local digit buffer. */
void modem_send_coded_message(int value, signed char *text);

/* manual: the countdown decrements only after its deadline and eligibility tests. */
void modem_redial_monitor(void);

/* manual: both tail calls retain the fixed table address in their second register. */
void modem_cmd_diagnose(void);

/* manual: the checksum covers thirty bytes, while the successful copy covers twenty-nine. */
int modem_get_ois(void);

/* manual: sample the current clock with a zero deadline before adding the requested interval. */
void modem_setup_timer(int *deadline, int interval);

/* manual: preserve the flag masks and state pointer passed by the final tail call. */
void modem_link_made(void);

/* manual: an expired deadline schedules the next interval and advances the state byte. */
void modem_send_hdlc_flags(void);

/* manual: the allocator fills a local pointer which advances through 128 alternating bytes. */
void modem_tx_v42_detection_char(int first, int second);

void lapm_post_test_result(int);
void modem_dp_start_tone_generator(int);
void modem_dp_stop_tone_generator(void);
extern int modem_v42_pwork0;
extern unsigned char modem_v42_overflow_write;
extern signed char modem_v42_overflow_buffer[];
/* Keep the pointer update before evaluating the source byte, as the original does. */
#define OUTPUT_BYTE(value)                  \
    do {                                    \
        int destination = modem_v42_pwork0; \
        modem_v42_pwork0 = destination + 1; \
        B(destination) = (value);           \
    } while (0)
#define QUEUE_BYTE(value)                          \
    do {                                           \
        int slot = modem_v42_overflow_write;       \
        modem_v42_overflow_write = slot + 1;       \
        modem_v42_overflow_buffer[slot] = (value); \
        if (modem_v42_overflow_write >= 28)        \
            modem_v42_overflow_write = 0;          \
    } while (0)

/* manual: allocate through the global output pointer and preserve both payload loops. */
void modem_tx_test(void);

/* manual: send the two-byte packet immediately or enqueue three bytes with wrap at 28. */
void modem_tx_unnumbered(void);

/* manual: payload length and offset come from channel tables and the source wraps inclusively. */
void modem_re_transmit_srej(void);

/* manual: a request starts a timed transfer; cancellation and timeout send distinct commands. */
void modem_test_manager(void);

/* manual: alternate the hardware command and schedule the corresponding 60/175 tick delay. */
void modem_advance_calling_tone(void);

/* from src/gen_cr.c */
int ADXF_Stop(int);
void name_entry_reset_editor(void);
void play_time_overlay_spawn(void);
void menu_dialog_open_message(int);
void menu_spawn_diagonal_sprites(void);
void game_reset_flags_and_state(void);
int net_control_socket_poll_ready(void);
void net_control_packet_dispatch(int, int, int);
void network_profile_command_handle(int, int, int);
void net_lobby_room_header_draw(void);
void menu_message_log_draw(void);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
void anim_apply_root_motion_delta(int);
int object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
void camera_slot_start_shake(int, int, int, int, int, int);
void screen_fade_in_start(int, int, int);
void screen_fade_out_start(int, int, int);
void matrix_extract_translation_vec3(int, int);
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
extern void actor_set_action(void *, int, int);
int actor_select_target_from_hold_pose(int, int);
int actor_held_item_can_continue(int);
void item_apply_owner_model_timing(int, int);
void item_apply_pickup_timing(int, int);
void item_release_slot_and_free(int);
int item_apply_model_and_clear_masks(int, int);
void item_enter_state(int, int, int);
void item_enter_state_seven(int, int, int);
int item_check_floor_drop(int);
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
float math_signed_sqrt(float);
float math_cos_angle16(int);
float math_sin_angle16(int);
float vector3_add(int, int, int);
void adxf_SetCmdHstry(int, int, int, int, int);
int rand(void);
void matrix_extract_origin_thunk(int, int);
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
int actor_scale_grow_tick(int a4, int a5, int a6)
{
#define actor ((ObjectHead *)a4)
    switch (actor->phase) {
    case 0:
        ++actor->phase;
        actor->timer = 10;
    case 1:
        switch (actor->subphase) {
        case 0: {
            actor->scale.y = actor->scale.z = actor->scale.x += 0.600000024f;
            if (--actor->timer <= 0) {
                ++actor->subphase;
                actor->timer = 5;
            }
            break;
        }
        default: {
            if (--actor->timer <= 0)
                ++actor->phase;
        }
        }
        break;
    default:
        return object_destroy_and_unlink(a4);
    }
#undef actor
}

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
