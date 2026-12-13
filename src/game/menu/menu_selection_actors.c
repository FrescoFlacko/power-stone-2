/* @unit 0c011ad0-0c011ce8 @fill 00 -extra=a=400 */
extern float menu_actor_row_y_positions[];
#define B(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define SB(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))

int menu_tick_sprite_scale_pulse(int);
void menu_sprite_idle_color_pulse(int);
void menu_sprite_release(int);
void debug_text_set_cursor(int, int);
int debug_text_printf(const char *, ...);
void resource_scene_bank_dispatch(int);
void lobby_room_list_init(void);
void lobby_room_list_dispatch(void);
char *strcpy(char *, const char *);
int menu_buttons_pressed(int);
int menu_buttons_equal_held(int);
void audio_play_player_sound(int, int);
void game_reset_flags_and_state(void);
void stage_light_fog_apply_scene_mode(int, int);
void debug_menu_empty_handler(void);
void test_text_screen_tick(void);
void rank_result_preview_state_update(void);
void debug_voice_bank_browser_tick(void);
void scene_fade_start(int);
void net_menu_init(int);
void debug_lobby_room_list_tick(int);

/* manual: debug menu selection, entry setup, submenu dispatch and exit input. */
void net_boot_debug_menu_flow(void);

/* manual: track non-special menu rows and complete the selected row's pulse animation. */
typedef struct MenuChoice {
    char pad0[8];
    signed char row;
    char pad9;
    signed char index;
    signed char animation;
} MenuChoice;
typedef struct MenuData {
    MenuChoice *choice;
    char pad4[2];
    signed char row;
    unsigned char index;
    unsigned char animation;
} MenuData;
typedef struct MenuActor {
    char pad0[20];
    signed char phase;
    char pad15[6];
    unsigned char frame;
    char pad1c[6];
    short timer;
    char pad24[4];
    float x;
    float y;
    char pad30[16];
    float scale_x;
    float scale_y;
    char pad48[96];
    signed char visible;
    char pada9[883];
    MenuData menu;
} MenuActor;

int menu_actor_sync_index_visibility(int a4)
{
    MenuActor *actor = (MenuActor *)a4;
    MenuData *menu = &actor->menu;
    MenuChoice *choice = menu->choice;
    switch (actor->phase) {
    case 0:
        actor->phase++;
        break;
    }
    if (choice->index == menu->index)
        actor->visible = 1;
    else
        actor->visible = 0;
}

void menu_actor_tick_other_rows(int e)
{
    MenuActor *actor = (MenuActor *)e;
    MenuData *menu = &actor->menu;
    MenuChoice *choice = menu->choice;
    switch (actor->phase) {
    case 0:
        actor->phase++;
        menu->row = choice->row;
        actor->x = -120.0f;
        actor->y = (menu_actor_row_y_positions)[menu->row];
        menu->animation = 0;
        break;
    }
    if (choice->index == menu->index) {
        if (choice->row == 4)
            actor->visible = 0;
        else
            actor->visible = 1;
        if (actor->visible == 1) {
            if (menu->row != choice->row) {
                menu->row = choice->row;
                if (menu->row != 4)
                    actor->y = (menu_actor_row_y_positions)[menu->row];
            }
            if (choice->animation == 1) {
                if (choice->animation != menu->animation) {
                    menu->animation = choice->animation;
                    actor->frame = 0;
                    actor->timer = 0;
                }
                if ((signed char)menu_tick_sprite_scale_pulse((int)actor)) {
                    choice->animation = 2;
                    menu->animation = 0;
                    actor->frame = 0;
                    actor->scale_x = 1.0f;
                    actor->scale_y = 1.0f;
                }
            } else if (choice->animation == 0)
                menu_sprite_idle_color_pulse((int)actor);
        }
    } else {
        actor->visible = 0;
    }
}

void menu_actor_tick_row_four(int e)
{
    MenuActor *actor = (MenuActor *)e;
    MenuData *menu = &actor->menu;
    MenuChoice *choice = menu->choice;
    switch (actor->phase) {
    case 0:
        actor->phase++;
        menu->row = choice->row;
        actor->x = 140.0f;
        actor->y = -190.0f;
        menu->animation = 0;
        if (menu->row != 4)
            actor->visible = 0;
        break;
    }
    if (choice->index == menu->index && choice->row == 4) {
        actor->visible = 1;
        if (choice->animation == 1) {
            if (choice->animation != menu->animation) {
                menu->animation = choice->animation;
                actor->frame = 0;
                actor->timer = 0;
            }
            if ((signed char)menu_tick_sprite_scale_pulse((int)actor)) {
                choice->animation = 2;
                menu->animation = 0;
                actor->frame = 0;
                actor->scale_x = 1.0f;
                actor->scale_y = 1.0f;
            }
        } else if (choice->animation == 0)
            menu_sprite_idle_color_pulse((int)actor);
    } else {
        actor->visible = 0;
    }
}

/* manual: special menu row visibility and animation completion. */

/* manual: special row follows the selected column and uses its own pulse reset. */
void profile_editor_button_cursor_tick(int e);

/* manual: four-state prompt lifecycle, including cancellation and delayed destruction. */
void profile_editor_prompt_choice_tick(int e);

void save_metadata_text_prepare(void);
void menu_spawn_diagonal_sprites(void);
int menu_sprite_spawn_with_callback(int, int);
void screen_fade_in_start(int, int, int);
void screen_fade_out_start(int, int, int);
int menu_adjust_keyboard_value(int, int, int);
void text_entry_session_open(int, int, int, int, int);
int text_entry_session_tick(void);
int text_parse_decimal_number(int);
int profile_editor_required_fields_set(void);
void save_metadata_text_commit(void);
void menu_dialog_open_message(int);
void menu_dialog_open_with_cursor(int, int);
void menu_dialog_request_close(int);
extern int menu_adjust_value_with_sound(unsigned char *, unsigned char, unsigned char);
void profile_editor_draw_fields(int);
void *memset(void *, int, unsigned int);
/* The formatter keeps the destination in r4 and the remaining arguments on the stack. */
int runtime_sprintf(char *, const char *, ...);

/* manual: first configuration editor's menu, text fields, confirmation and timed transitions. */
int profile_editor_menu_update(int e);

/* manual: second configuration editor's menu, text fields, confirmation and timed transitions. */
int backup_editor_menu_update(int e);

/* from src/gen_db.c */
void actor_launch_stagger_init(int);
void ADXERR_CallErrFunc(int, ...);
extern void ADXRNA_SetOutPan(int, int, int);
int match_stats_exceed_limits(void);
void vmu_poll_slot_disconnect(void);
void network_setup_dispatch_step(void);
void network_menu_open_id_dial_session(void);
int network_menu_teardown_session_step(void);
void font_text_queue_flush_draw(int);
void render_execute_frame_pass(void);
int model_bank_bind_single_part(int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void object_system_reset_all(void);
void object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
void round_intro_sequence_tick(void);
void camera_slots_set_script_limits(int, int, int);
void camera_stage_bounds_init(int, int, int, int, int);
void matrix_place_rotated_xy(int, int, int, int);
void player_sfx_play(int, int);
void player_voice_play(int, int);
void audio_play_alternating_bank_sound(int, int);
void player_slot_draw_please_wait(int);
void player_slot_draw_press_start(int);
int collision_body_rising(int);
void actor_charge_glide_tick(int);
int actor_target_wait_for_animation(int);
int actor_turn_to_target_with_timer(int, int, int, int);
int actor_update_health_recovery(int);
int actor_end_recovery_on_animation(int);
void actor_partner_strike_turn_blend(int);
void actor_partner_strike_finish_playback(int);
int actor_overlay_velocity_tick(int);
int actor_overlay_heading_tick(int);
void actor_hover_target_entry(int);
void actor_hover_target_steer_tick(int);
void actor_hover_target_recover_tick(int);
void actor_hover_target_finish_tick(int);
void actor_hop_slide_turn_start(int);
void actor_stagger_settle_tick(int);
void actor_hop_drift_wait(int);
void actor_hop_fall_land_tick(int);
void actor_rear_launch_begin_tick(int);
void actor_rear_launch_flight_tick(int);
void actor_rear_launch_recover_tick(int);
void actor_rear_launch_finish_tick(int);
void actor_launch_pitched_upward(int);
void actor_tick_pitched_fall_transition(int);
void actor_tick_pitched_descent(int);
void actor_tick_pitched_land_recover(int);
void actor_launch_popup_init(int);
void actor_launch_popup_air_tick(int);
void actor_launch_popup_bounce_tick(int);
void actor_launch_slam_init(int);
void actor_launch_slam_impact_tick(int);
void actor_launch_slam_air_tick(int);
void actor_launch_slam_bounce_tick(int);
void actor_launch_spiral_init(int);
void actor_launch_stagger_tick(int);
void actor_ability_turnaway_jump_begin(int);
void actor_ability_turnaway_jump_air_tick(int);
void actor_ability_turnaway_jump_bounce_tick(int);
void actor_carried_start(int);
void actor_carried_tick(int);
void actor_target_ride_begin(int);
void actor_target_ride_wait(int);
void actor_target_ride_approach_tick(int);
extern void actor_target_ride_hold_tick(void *);
void actor_bounce_float_start(int);
void actor_bounce_float_tick(int);
void actor_bounce_drop_tick(int);
void actor_drain_gauge(int, int);
int actor_tick_press_counter(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_predicate_always_true(void);
void actor_apply_elevated_jump_velocity(int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
extern void actor_move6_partner_throw_dispatch(void *);
extern void actor_partner_slam_throw_dispatch(void *);
void actor_hit_turn_relaunch(int);
void actor_hit_bounce_tick(int);
int actor_hit_fall_tick(int);
int actor_hit_recover_wait(int);
void actor_track_anim4_drop_begin(int);
int actor_track_fall_anim5(int);
int actor_track_finish_on_anim_end(int);
void actor_stomp_recovery_landing(int);
void actor_stomp_recovery_animation(int);
void actor_stomp_recovery_advance(int);
void actor_state_spin_flight_attack(int);
void actor_state_pillar_storm_flight(int);
extern void actor_special14_turn_fan_states(void *);
void actor_special15_hover_steer_states(int);
void actor_pose6_16_enter(int);
void actor_pose_anim_end_advance(int);
void actor_pose6_9_enter(int);
void actor_pose_alt_anim_end_advance(int);
void actor_homing_leap_start(int);
void actor_homing_leap_airborne(int);
void actor_homing_leap_rebound(int);
void actor_homing_leap_fall(int);
void actor_homing_leap_recover(int);
void actor_spin_bounce_landing_dispatch(int);
void actor_pose6_command_enter(int);
void actor_pose6_command_tick(int);
void actor_pair_ring_burst_states(int);
void actor_pair_particle_burst_states(int);
extern void actor_pair_drift_burst_states(void *);
void actor_spin_lift_dispatch(int);
void actor_turn_launch_substate(int);
void actor_anim6_pose_start(int);
void actor_anim6_pose_tick(int);
void difficulty_rank_apply_delta(int);
void ai_substate_clear(void);
void script_skip_nested_branch(void);
void item_enter_state(int, int, int);
int item_check_floor_drop(int);
void item_throw_launch(int);
void item_throw_flight_tick(int);
void effects_spawn_configured_burst(int, int, int, int);
void scene_wait_then_message31(int);
void scene_message31_then_state3(int);
void scene_menu_pick_message(int);
void shop_scene_menu_category_dispatch(int);
void render_tick_attachment_trail_mesh(int);
int effect_spawn_masked_launch_pair(int, int, int);
int effect_spawn_launch_pair_envelope(int, int, int);
void render_scene_pass_cycle_with_hooks(void);
int matrix_store_paired_bank(int);
int matrix_multiply_current(int);
int matrix_multiply_by_previous_entry(void);
int matrix_pop_and_reload(int);
int matrix_push_and_load(int);
void sys_interrupt_dispatch_ack(int);
int sound_stream_get_play_position(int);
void tcp_service_threads_start(int);
int tcp_disp_api_call(int, int, int);
int packet_driver_transmit_ppp(int, int);
void adxt_service_playback_streams(void);
int thread_context_switch(int, int);
extern void modem_dte_timer_tick();
extern void modem_dte_set_status(void *);
int shinobi_cache_purge_all(void);
void sofdec_adxamp_exec_hndl(int);
void modem_blacklist_reset(void);
void modem_write_dp_ram(int, int, int);
extern void modem_target_control(int);
int modem_scc_modem_status(int);
void modem_pacing_destroy_output_queue(void);
extern int nlsnd_sound_query_param(void *, int, int);
void modem_reset(int);
void modem_set_command_mode(void);
void modem_cmd_diagnose(void);
void modem_session_reset(void);
extern void modem_maintain(int);
int gdFsGetDrvStatG(void);
int gdFsReqDrvStatG(void);
int rand(void);
void audio_send_indexed_command_pair(int, int);
int effect_spawn_masked_projectile(int a4, int a5, int a6);
void tcp_service_threads_tick(void);
void script_branch_on_flag21_clear(void);
void script_branch_on_flag20_clear(void);
void ai_script_copy_record_value(void);
void ai_script_read_record_param16(void);
void script_branch_on_flag21_set(void);
void ai_script_op_load_target_byte(int a4);
void ai_script_load_difficulty_flag(void);
extern void shop_scene_menu_object_update(void *);
int effect_tick_model_frame_cycle(int a4, int a5, int a6, int a7);
int kmyi_initialize_ta_queue(int a4);
void network_menu_start_id_dial_flow(void);
void actor_launch_slam_dispatch(int a4);
extern void actor_target_ride_dispatch(void *);
void actor_stomp_recovery_dispatch(int a4);
void actor_pose_doll_tick(int a4);
void actor_pose6_dispatch(int a4);
void actor_special_mode_dispatch(int a4);
void ai_script_set_record_marker(void);
void ai_script_store_char_id_a(int a4);
void ai_script_store_char_id_b(int a4);
void ai_script_check_level_over_limit(int a4);
extern void actor_activate_initial_state(void *);
void surprise_item_apply_gravity(int a4);
extern int shinobi_gdfs_query_tray_open(void);
int kamui_get_sysbus_revision(void);
void actor_launch_popup_dispatch(int a4);
void actor_combo_mode_dispatch(int a4);
extern void actor_flight_special_mode_dispatch(void *);
void ai_script_clear_record_value(void);
void ai_script_op_load_state_3e(void);
void item_owner_hold_link_tick(int a4);
extern void effect_action26_limb_trail_tick(void *);
int render_tick_owner_attachment(int a4, int a5, int a6, int a7);
void modem_scm_main_init(void);
void network_menu_wait_id_dial_teardown(void);
void actor_owner_special_variant_dispatch(int a4);
extern void actor_special_move_dispatch(void *);
void debug_menu_page2_update(void);
void stage_start_intro_fade(int a4);
extern void debug_effect_preview_update(void *);
int tcp_api_open_channel(int a4, int a5, int a6);
extern void text_entry_update_cursor_position(void *);
void player_env_cue_play_bank3(int a4, int a5);
void actor_partner_strike_rise_begin(int a4);
void actor_carried_update(int a4);
void actor_pose22_hold_wait(int a4);
int actor_grab_barrage_range_choice(void);
extern int actor_grab_throw_range_choice(void *);
void effect_model_pair_sync_second_scale(int a4);
int packet_driver_send_frame(int a4, int a5);
int tcp_open_channel_listener(int a4, int a5, int a6);
extern int nlsnd_sound_get_pan(void *, int);
int menu_actor_sync_index_visibility(int a4);
void actor_press_counter_tail(int a4);
void actor_bounce_float_dispatch(int a4);
void actor_homing_leap_dispatch(int a4);
void item_throw_dispatch(int a4);
int entity_state0_activate_forward(int a4, int a5, int a6, int a7);
int ui_popup_variant_fade_spawn(int a4);
int effect_owner_tag_expire(int a4, int a5, int a6, int a7);
extern void effect_update_owner_attached_aura(void *);
extern void effect_attached_guard_tick(void *);
void sys_interrupt_ack_gdrom(void);
void net_lobby_countdown_delay_tick(void);
void stage_intro_debris_controller_spawn(void);
int system_vblank_service_callback(void);
int actor_charge_mode_dispatch(int a4);
void actor_drop_after_countdown(int a4);
void actor_stomp_recovery_countdown(int a4);
extern void effect_drift_tick(void *);
void ADXT_SetOutPan(int a4, int a5, int a6);
void modem_pacing_finish_static_queues(void);
void actor_partner_strike_kind_variant(int a4);
int actor_dispatch_target_recovery(int a4, int a5, int a6, int a7);
void actor_special_attack_mode_dispatch(int a4);
void actor_aim_mode_dispatch(int a4);
void actor_anim2_start_and_clear_timer(int a4);
void actor_form_special_dispatch(int a4);
void actor_throw_mode_dispatch(int a4);
void actor_anim6_pose_dispatch(int a4);
void actor_stance_launch_dispatch(int a4);
extern void actor_pair_burst_variant_dispatch(void *);
void item_hand_attach_enter_held(int a4);
void stage_anchor_start_camera_turn(int a4);
void stage_entrance_set_camera_limits(int a4);
extern int shinobi_boot_check_disc(void);
void kamui_callback_table_init(int a4);
int nlsnd_stream_get_play_position(int a4);
void matrix_place_entry_batch(int a4, int a5);
void actor_grab_release_countdown_tick(int a4);
int actor_overlay_motion_dispatch(int a4);
void actor_pose24_hold_wait(int a4);
void actor_select_carried_mode(int a4);
void menu_currency_limit_warning_update(int a4);
extern void network_setup_render_frame(void);
extern void actor_hop_slide_state_dispatch(void *);
extern void actor_hover_target_dispatch(void *);
void actor_rear_launch_dispatch(int a4);
void actor_pitched_launch_dispatch(int a4);
void actor_launch_spiral_dispatch(int a4);
void actor_launch_stagger_dispatch(int a4);
void actor_ability_turnaway_jump_dispatch(int a4);
int actor_hit_state_dispatch(int a4);
int actor_track_phase_dispatch(int a4);
void difficulty_rank_apply_random_delta(void);
int scene_tick_group_one_model(int a4, int a5, int a6, int a7);
int scene_tick_group_two_model(int a4, int a5, int a6, int a7);
int scene_tick_group_four_model(int a4, int a5, int a6, int a7);
int scene_tick_group_six_model(int a4, int a5, int a6, int a7);
int scene_tick_group_five_model(int a4, int a5, int a6, int a7);
int scene_tick_group_three_model(int a4, int a5, int a6, int a7);
void player_slot_draw_start_prompt(int a4);
int actor_hop_default_anim4_start(int a4);
extern void actor_partner_throw_variant_dispatch(void *);
int actor_track_default_anim0_start(int a4);
void actor_anim0_group_one_start(int a4);
void actor_start_paired_animation_four(int a4);
void actor_set_kind_anim_pair_zero(int a4);
int actor_mirror_group_one_anim_zero(int a4);
void actor_heading_group_one_anim_zero(int a4);
void stage_item_burst_effect(int a4);
void actor_enter_visible_phase(int a4);
int tcp_api_send_channel_data(int a4, int a5, int a6);
void modem_dp_set_ring_periods(int a4, int a5);
void modem_scc_rx_break(int a4);
void actor_pose6_command_dispatch(int a4);
void render_projection_invert_view_proj(void);
void sofdec_adxamp_exec_server(void);
void network_setup_start_service_threads(void);
extern void stage_intro_prop_tick(void *);
void actor_ability_turnaway_jump_recover(int a4);
void actor_play_held_item_cue(int a4);
int effect_spawn_masked_projectile(int a4, int a5, int a6);
void tcp_service_threads_tick(void);
void script_branch_on_flag21_clear(void);
void script_branch_on_flag20_clear(void);
void ai_script_copy_record_value(void);
void ai_script_read_record_param16(void);
void script_branch_on_flag21_set(void);
void ai_script_op_load_target_byte(int a4);
void ai_script_load_difficulty_flag(void);
extern void shop_scene_menu_object_update(void *);
int effect_tick_model_frame_cycle(int a4, int a5, int a6, int a7);
int kmyi_initialize_ta_queue(int a4);
void network_menu_start_id_dial_flow(void);
void actor_launch_slam_dispatch(int a4);
extern void actor_target_ride_dispatch(void *);
void actor_stomp_recovery_dispatch(int a4);
void actor_pose_doll_tick(int a4);
void actor_pose6_dispatch(int a4);
void actor_special_mode_dispatch(int a4);
void ai_script_set_record_marker(void);
void ai_script_store_char_id_a(int a4);
void ai_script_store_char_id_b(int a4);
void ai_script_check_level_over_limit(int a4);
extern void actor_activate_initial_state(void *);
void surprise_item_apply_gravity(int a4);
extern int shinobi_gdfs_query_tray_open(void);
int kamui_get_sysbus_revision(void);
void actor_launch_popup_dispatch(int a4);
void actor_combo_mode_dispatch(int a4);
extern void actor_flight_special_mode_dispatch(void *);
void ai_script_clear_record_value(void);
void ai_script_op_load_state_3e(void);
void item_owner_hold_link_tick(int a4);
extern void effect_action26_limb_trail_tick(void *);
int render_tick_owner_attachment(int a4, int a5, int a6, int a7);
void modem_scm_main_init(void);
void network_menu_wait_id_dial_teardown(void);
void actor_owner_special_variant_dispatch(int a4);
extern void actor_special_move_dispatch(void *);
void debug_menu_page2_update(void);
void stage_start_intro_fade(int a4);
extern void debug_effect_preview_update(void *);
extern void text_entry_update_cursor_position(void *);
void player_env_cue_play_bank3(int a4, int a5);
void actor_partner_strike_rise_begin(int a4);
void actor_carried_update(int a4);
void actor_pose22_hold_wait(int a4);
int actor_grab_barrage_range_choice(void);
extern int actor_grab_throw_range_choice(void *);
void effect_model_pair_sync_second_scale(int a4);
int packet_driver_send_frame(int a4, int a5);
int tcp_open_channel_listener(int a4, int a5, int a6);
extern int nlsnd_sound_get_pan(void *, int);

void actor_press_counter_tail(int a4);
void actor_bounce_float_dispatch(int a4);
void actor_homing_leap_dispatch(int a4);
void item_throw_dispatch(int a4);
int ui_popup_variant_fade_spawn(int a4);
int effect_owner_tag_expire(int a4, int a5, int a6, int a7);
extern void effect_update_owner_attached_aura(void *);
extern void effect_attached_guard_tick(void *);
void sys_interrupt_ack_gdrom(void);
void net_lobby_countdown_delay_tick(void);
void stage_intro_debris_controller_spawn(void);
int system_vblank_service_callback(void);
int actor_charge_mode_dispatch(int a4);
void actor_drop_after_countdown(int a4);
void actor_stomp_recovery_countdown(int a4);
extern void effect_drift_tick(void *);
void ADXT_SetOutPan(int a4, int a5, int a6);
void modem_pacing_finish_static_queues(void);
void actor_partner_strike_kind_variant(int a4);
int actor_dispatch_target_recovery(int a4, int a5, int a6, int a7);
void actor_special_attack_mode_dispatch(int a4);
void actor_aim_mode_dispatch(int a4);
void actor_anim2_start_and_clear_timer(int a4);
void actor_form_special_dispatch(int a4);
void actor_throw_mode_dispatch(int a4);
void actor_anim6_pose_dispatch(int a4);
void actor_stance_launch_dispatch(int a4);
extern void actor_pair_burst_variant_dispatch(void *);
void item_hand_attach_enter_held(int a4);
void stage_anchor_start_camera_turn(int a4);
void stage_entrance_set_camera_limits(int a4);
extern int shinobi_boot_check_disc(void);
int nlsnd_stream_get_play_position(int a4);
void matrix_place_entry_batch(int a4, int a5);
void actor_grab_release_countdown_tick(int a4);
int actor_overlay_motion_dispatch(int a4);
void actor_pose24_hold_wait(int a4);
void actor_select_carried_mode(int a4);
void menu_currency_limit_warning_update(int a4);
extern void network_setup_render_frame(void);
extern void actor_hop_slide_state_dispatch(void *);
extern void actor_hover_target_dispatch(void *);
void actor_rear_launch_dispatch(int a4);
void actor_pitched_launch_dispatch(int a4);
void actor_launch_spiral_dispatch(int a4);
void actor_launch_stagger_dispatch(int a4);
void actor_ability_turnaway_jump_dispatch(int a4);
int actor_hit_state_dispatch(int a4);
int actor_track_phase_dispatch(int a4);
void difficulty_rank_apply_random_delta(void);
int scene_tick_group_one_model(int a4, int a5, int a6, int a7);
int scene_tick_group_two_model(int a4, int a5, int a6, int a7);
int scene_tick_group_four_model(int a4, int a5, int a6, int a7);
int scene_tick_group_six_model(int a4, int a5, int a6, int a7);
int scene_tick_group_five_model(int a4, int a5, int a6, int a7);
int scene_tick_group_three_model(int a4, int a5, int a6, int a7);
void player_slot_draw_start_prompt(int a4);
extern void actor_partner_throw_variant_dispatch(void *);
void actor_anim0_group_one_start(int a4);
void actor_start_paired_animation_four(int a4);
int actor_mirror_group_one_anim_zero(int a4);
void actor_heading_group_one_anim_zero(int a4);
void stage_item_burst_effect(int a4);
void actor_enter_visible_phase(int a4);
void modem_dp_set_ring_periods(int a4, int a5);
void modem_scc_rx_break(int a4);
void actor_pose6_command_dispatch(int a4);
void render_projection_invert_view_proj(void);
void sofdec_adxamp_exec_server(void);
void network_setup_start_service_threads(void);
extern void stage_intro_prop_tick(void *);
void actor_ability_turnaway_jump_recover(int a4);
void actor_play_held_item_cue(int a4);
