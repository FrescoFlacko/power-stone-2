/* @unit 0c14e730-0c14e7d8 @fill 00 */
#include "ps2_object.h"
#include "ps2_effect.h"

/* Straight-line functions with calls and guards (batch gen_cp): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

int menu_currency_summary_draw(void);
void result_screen_spawn(void);
void game_reset_flags_and_state(void);
void modem_vs_reset_state(void);
int net_control_socket_poll_ready(void);
void net_control_packet_dispatch(int, int, int);
void network_profile_command_handle(int, int, int);
void net_lobby_save_and_reset_mode(void);
void font_glyph_cache_init(int);
extern void font_text_queue_append_string(float, float, float, void *);
void resource_scene_bank_dispatch(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
int object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
void camera_slot_set_timer(int, int);
void camera_all_slots_apply_shake(int);
void screen_fade_in_start(int, int, int);
void player_voice_play(int, int);
void player_env_cue_play_bank0(int, int);
void sound_load_primary_voice_banks(int, int, int, int, int);
void audio_play_player_sound(int, int);
void adxt_stop_active_stream(int);
void adxt_ramp_preset_one_to_two(int, int);
extern void mode_records_display_phase(void);
int input_any_start_pressed(void);
int mode_start_press_return(void);
void scene_fade_start(int);
int collision_shape_group_get(int, int, int);
void collision_point_transform_by_part(int, int, int);
void collision_shape_scale_by_vector(int, int);
void actor_integrate_fall_height(int);
void actor_linked_strike_notify_opponents(int);
void actor_drain_gauge(int, int);
int actor_heading_to_goal_point(int);
int actor_snap_floor_height_ahead(int);
void actor_spawn_heavy_landing_effect(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
void actor_play_slot_animation(int, int);
int actor_stick_heading(int);
int actor_landing_check(int, int, int);
void actor_apply_uniform_model_scale(int, float);
void actor_return_to_neutral(int);
int actor_select_target_from_hold_pose(int, int);
int player_count_active_flags(void);
int stage_select_level_tier(void);
void player_spawn_primary_part_construct_effect(int);
void player_enter_action_substate(int, int, int);
void boss_reserve_init_for_axis(int, int);
float boss_damage_meter_apply_hit(int, int, float);
int player_airborne_opponent_mask(int);
void ai_substate_clear(void);
void item_apply_owner_model_timing(int, int);
void item_enter_state_seven(int, int, int);
int stage_slot_is_claimed(int);
void stage_slot_release_claim(int);
void item_bounce_gravity_fall(int);
void item_bounce_wall_damage(int);
void item_bounce_hop_state(int);
void item_bounce_blink_state(int);
void item_bounce_wing_flap(int);
void item_bounce_track_flight_tick(int);
int effect_spawn_spinning_ring_fade(int, int);
void effect_spawn_spin_variant(int, int, int);
int effect_spawn_owner_spin_aura(int, int, int, int, int, int, int, int);
void effect_spawn_owner_anchor_pair(int);
extern void effect_orbit_reset_charge(void *);
void effect_damage_flash_set_player_parts(int, int);
void smoke_puff_spawn_colored_single(int, int);
int render_spawn_colored_attachment_effect(int, int, int, int, int, int, int, int);
void render_tick_attachment_trail_mesh(int);
int render_spawn_model_attachment_effect(int, int, int, int, int, int, int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int vector3_add_in_place(int, int);
float vector3_add(int, int, int);
int network_socket_read(int, int, int);
int network_socket_write(int, int, int);
int access_tcp_get_errcode(int);
int channel_get_status(int, int);
void modem_blacklist_clear_all(void);
void modem_dump_dial_entries(void);
extern void modem_send_message(void *);
void modem_send_cr_lf(void);
void modem_format_unsigned_radix(int, int, int, int);
void pdKbdInit(void);
void matrix_extract_origin_thunk(int, int);
void audio_send_indexed_command_pair(int, int);
void actor_turn_launch_land_anim12(int a4);
extern void mode_flow_phase_tick(void);
void actor_anim_finish_fall_tick(int a4);
void actor_pose24_hold_enter(int a4);
int actor_visual_fade_in_shrink_tick(int a4, int a5, int a6, int a7);
extern void particle_effect_tick_bouncing_fragments(void *);
void result_spawn_static_panels(int a4, int a5, int a6);
void actor_apply_air_jump_velocity(int a4);
void actor_item_arc_throw_begin(int a4);
void actor_hop_brake_air_tick(int a4);
void actor_pair_grab_launch_air_tick(int a4);
extern void item_bounce_homing_lifecycle(void *);
void effect_triple_puff_spawn(int a4, int a5);
void effect_damage_flash_tick(int a4);
void modem_blacklist_show_status(int a4);
void lobby_entry_reply_poll(void);
extern void stage_event_tick_model_fade(void *);
int actor_tick_timed_attachment_attack(int a4);
void actor_bounce_hop_launch(int a4);
extern void stage_converging_spark_tick(void *);
extern void effect_screen_fade_hold_tick(void *);
void actor_form_pose_begin(int a4);
extern void effect_three_model_motion_tick(void *);
void vram_framebuffer_copy_full(int a4);
void actor_item_toss_begin(int a4);
extern void effect_aura_ring_medium_tick(void *);
void menu_controller_indicator_tick(int a4);
void net_lobby_timeout_disconnect_tick(void);
void actor_item_hurl_begin(int a4);
void actor_leap_land_anim18(int a4);
void actor_script_jump_table_entry(int a4);
extern void effect_tick_attached_grow_pulse(void *);
int render_update_tagged_attachment(int a4, int a5, int a6, int a7);
void menu_reset_reload_and_fade(int a4);
extern void ranking_panel_update_label_scale(void *);
void actor_lookup_frame_cue(int a4, int a5, int a6, int a7);
void actor_rise_burst_finish(int a4);
extern void actor_tick_timed_rotation(void *);
extern void effect_parent_alpha_tick(void *);
int net_channel_query_status(int a4, int a5, int a6, int a7, int a8);
void round_finish_enter(void);
int collision_rebuild_scaled_shape_lists(int a4);
void actor_enter_jump_squat_action(int a4);
extern void player_update_orbit_charge_countdown(void *);

void actor_turn_launch_land_anim12(int a4);

extern void mode_flow_phase_tick(void);

void actor_anim_finish_fall_tick(int a4);

void actor_pose24_hold_enter(int a4);

/* The part grows to full size (scale.x, copied to scale.y), then its colour darkens. */
int actor_visual_fade_in_shrink_tick(int a4, int a5, int a6, int a7)
{
#define a ((ObjectHead *)a4)
    switch (a->phase) {
    case 0:
        a->models[0]->scale.x += 0.0625f;
        if (!(1.0f > a->models[0]->scale.x)) {
            a->models[0]->scale.x = 1.0f;
            a->timer = 10;
            a->phase++;
        }
        a->models[0]->scale.y = a->models[0]->scale.x;
        break;
    case 1:
        a->models[0]->color.rgba.red /= 1.5f;
        a->models[0]->color.rgba.green = a->models[0]->color.rgba.blue =
            a->models[0]->color.rgba.red;
        if (--a->timer <= 0) {
            a->phase++;
        }
        break;
    case 2:
        return object_destroy_and_unlink(a4);
    }
#undef a
}

extern void particle_effect_tick_bouncing_fragments(void *);

void result_spawn_static_panels(int a4, int a5, int a6);

void actor_apply_air_jump_velocity(int a4);

void actor_item_arc_throw_begin(int a4);

void actor_hop_brake_air_tick(int a4);

void actor_pair_grab_launch_air_tick(int a4);

void effect_triple_puff_spawn(int a4, int a5);

void effect_damage_flash_tick(int a4);

void modem_blacklist_show_status(int a4);

extern void stage_event_tick_model_fade(void *);

int actor_tick_timed_attachment_attack(int a4);

void actor_bounce_hop_launch(int a4);

extern void effect_screen_fade_hold_tick(void *);

void actor_form_pose_begin(int a4);

extern void effect_three_model_motion_tick(void *);

void vram_framebuffer_copy_full(int a4);

void actor_item_toss_begin(int a4);

extern void effect_aura_ring_medium_tick(void *);

void menu_controller_indicator_tick(int a4);

void net_lobby_timeout_disconnect_tick(void);

void actor_leap_land_anim18(int a4);

void actor_script_jump_table_entry(int a4);

extern void effect_tick_attached_grow_pulse(void *);

int render_update_tagged_attachment(int a4, int a5, int a6, int a7);

void menu_reset_reload_and_fade(int a4);

void actor_lookup_frame_cue(int a4, int a5, int a6, int a7);

void actor_rise_burst_finish(int a4);

extern void actor_tick_timed_rotation(void *);

extern void effect_parent_alpha_tick(void *);

int net_channel_query_status(int a4, int a5, int a6, int a7, int a8);

void round_finish_enter(void);

int collision_rebuild_scaled_shape_lists(int a4);

void actor_enter_jump_squat_action(int a4);
