/* @unit 0c0ae6dc-0c0b141c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_camera.h"
#include "ps2_render.h"
/* unified declarations */
extern float collision_upper_extent(void *);
extern float interval_overlap_signed_depth(float, float, float, float);
extern float math_cos_angle16();
extern float math_log(float);
extern float math_sin_angle16();
extern int ADXPD_Create();
extern int ADXPD_GetStat();
extern int text_entry_prev_char_width(void *, int);
extern int text_entry_match_romaji_entry(int, void *);
extern void text_entry_convert_romaji_tail(int);
extern void text_entry_delete_backward(int);
extern void modem_pad_sync_reset();
extern void render_draw_list_seven_objects();
extern void model_skin_joint_vertices(void *, void *);
extern int lobby_draw_player_score_label();
extern int model_bank_get_part_count();
extern int model_bank_bind_object_parts(void *, int, void *);
extern int model_bank_bind_single_part(void *, int, int, void *);
extern int model_bank_bind_part_origin(void *, int, int, void *);
extern void vmu_player_prefs_clear(int);
extern void selection_player_pick_begin(int);
extern void selection_pick_frame_tick();
extern void selection_team_frame_tick();
extern void selection_frame_tick();
extern void ranking_scene_tick();
extern void round_intro_sequence_tick();
extern void stage_intro_sequence_tick();
extern int interp_vec3_linear();
extern void stage_collision_register_dynamic_shapes(int, int);
extern void collision_shape_world_insert_depth(int, int, float);
extern void collision_body_config_set(void *, int, int, int, int, int, int, int);
extern int collision_body_lower_extent_get();
extern int collision_regions_facing_max_top_y();
extern int collision_regions_heading_wall_probe(int, int, int, int, float);
extern int actor_heading_to_goal_point();
extern int actor_snap_floor_height_ahead();
extern int actor_spawn_landing_surface_effect();
extern void actor_select_stage_animation(void *, int);
extern int actor_check_tagged_opponent_grab();
extern void actor_play_jump_variant_animation(void *, int);
extern void boss_actor_enter_action_mode(void *, int, int);
extern void difficulty_rank_reset_base();
extern void ui_text_box_set_message(int, int);
extern int ui_text_box_get_state();
extern void ui_prompt_cursor_spawn_sfx();
extern void result_ending_reset_counters();
extern void result_ending_run_records();
extern void result_ending_start_round();
extern void result_ending_tick_records();
extern void result_ending_end_round();
extern void effect_homing_shot_cluster_spawn(void *, int);
extern void effect_owner_pulse_envelope_spawn(void *, int);
extern void render_strip_apply_preset(int);
extern void debug_text_set_color(int);
extern int matrix_select_stack();
extern int matrix_multiply_current();
extern int matrix_pop_and_reload();
extern int matrix_push_and_load();
extern int vector3_add_in_place();
extern int nlsnd_wait_pause_command();
extern int nlsnd_wait_arm_ack_set();
extern int nlsnd_wait_memmove_idle();
extern int nlsnd_release_arm_pause();
extern int nlsnd_start_aica_memmove(int, int, int);
extern int nlsnd_validate_pack_unload(int);
extern int nlsnd_free_pack_slot(int, int, void *);
extern int nlsnd_pack_unload_sync(int);
extern void render_submit_line_quad(void *, void *, void *);
extern void render_emit_line_quad_middle(int, int, int, int, float, float);
extern void render_emit_line_point_quad(int, int, int, float);
extern int network_socket_select_poll(int, void *, void *, void *, void *);
extern int network_socket_write(int, void *, int);
extern int kamui_process_vertex_render_state(void *);
extern int kamui_read_register();
extern int actor_begin_immediate_attachment_attack();
extern int actor_command_lookup(void *, void *, void *);
extern int actor_find_partner_opponent(void *);
extern int actor_find_tagged_opponent_b();
extern int actor_held_item_can_continue(void *);
extern int actor_integrate_fall_height();
extern int actor_landing_check();
extern int actor_return_to_neutral();
extern void actor_select_default_animation(void *, int);
extern int actor_select_nearest_target();
extern int actor_select_player_animation();
extern int actor_set_action();
extern int actor_set_animation_pair();
extern int actor_spawn_rotating_model_effect();
extern int actor_stick_heading();
extern int actor_stick_held();
extern int actor_target_attackable_check(int);
extern int anchored_projectile_spawn();
extern int buIsFormat();
extern int channel_check_open();
extern int channel_get_status();
extern int collision_body_region_fetch(void *, void *);
extern int collision_body_rising();
extern int collision_box_cylinder_touching();
extern int collision_shape_push_heading_check(int, int, void *, void *, void *);
extern int deform_model_node_lookup();
extern int effect_spawn_ten_part_burst();
extern int gdFsCreateHnG();
extern int gdFsOpenG();
extern int gdFsSearchName();
extern int gdFsSetGlobalErrG();
extern int item_apply_model_and_clear_masks(void *, int);
extern int item_check_player_interaction();
extern int item_select_weighted_kind();
extern int kamui_is_native_buffer_desc();
extern int kamui_pack_background_polygon();
extern int kmFreeTexture();
extern int kmiWriteRegister();
extern int kmtex_GetTextureLevel();
extern int kmyCopyToTexture();
extern int kmySetupTA();
extern int memcpy();
extern int memset();
extern int menu_reset_button_repeat();
extern int menu_spawn_selection_cursor();
extern int menu_tick_sprite_scale_pulse(void *);
extern int mode_menu_find_pad_pressed();
extern int modem_dce_set_tx_data();
extern int modem_descrambler();
extern int modem_dte_queue_tx_break();
extern int modem_pacing_count_receive_space();
extern int modem_read_dp_ram();
extern int modem_scrambler();
extern int modem_timer_expired();
extern int modem_v25ter_put();
extern int modem_v25ter_put_modulation();
extern int net_control_socket_poll_ready();
extern int network_pp_lcp_monitor();
extern int network_ppp_is_abort();
extern int object_create_with_initializer();
extern int object_spawn_player_bobber();
extern int pad_get_disconnected_player_mask();
extern int player_action_allows_damage_response(void *);
extern int player_apply_hit_damage(void *, int);
extern int player_check_active_slot_status();
extern int player_is_action_seven_flagged();
extern int player_try_trigger_paired_slot_action(void *);
extern int rand();
extern int render_apply_masked_light_profile();
extern int render_spawn_colored_attachment_effect();
extern int render_spawn_model_attachment_effect();
extern void round_clear_inactive_player_mask();
extern int round_mode_is_seven();
extern int round_timer_tick(int);
extern int shop_inventory_count_owned();
extern int smoke_puff_alloc_and_init_effect();
extern int stage_spawn_descending_item();
extern int strcat();
extern int stream_get_buffered_bytes();
extern int stream_ring_free_capacity_for_flags();
extern int strncpy();
extern int syRtcAicaGetCount();
extern int syRtcGetAndCheckCount();
extern int text_entry_dispatch_pending_slot(void *, void *);
extern int text_format_is_digit();
extern int vec3_transform_point_with_matrix();
extern int vec_heading_toward();
extern int vmsfs_fwrite();
extern int vmsfs_fwrite1();
extern int vmsfs_setvolume();
extern int vmsfs_unmount();
extern int vmsfs_write_retry();
extern int vmsfs_write_system_block();
extern int vmsfs_xwrite1();
extern int vmsio_block_write();
extern int vmsio_ismount();
extern int vmsio_isready();
extern unsigned char anim_channels_update_playback();
extern void ADXB_EndDecode();
extern void ADXB_EvokeDecode();
extern void ADXB_ExecOneAdx();
extern void ADXPD_ExecHndl();
extern void ADXPD_Reset();
extern void ADXT_SetLpFlg();
extern void ADX_GetCoefficient();
extern int actor_align_position_to_pole(void *, float);
extern void actor_homing_volley_fire_tick();
extern void oscillating_wave_projectile_spawn_series(int, void *, void *);
extern void actor_anim15_turn_start(void *);
extern void actor_anim52_fall_land_tick(void *);
extern void actor_charge_blast_start();
extern void actor_command_noop_callback();
extern void actor_drain_gauge();
extern void actor_face_target_anim28_begin();
extern void actor_fall_until_landing();
extern void actor_heading_direction_vector();
extern void actor_held_release_by_flags(void *);
extern void actor_hit_spawn_emitter_effect(void *, int);
extern void actor_hop_kind_anim_start();
extern void actor_hop_turn_begin();
extern void actor_item_arc_throw_hold_tick(void *);
extern void actor_kind_leap_anim_start();
extern void actor_knockback_bounce_begin();
extern void actor_launch_ballistic_to_target(void *, float, float, float, float);
extern void actor_leap23_releap_start(void *);
extern void actor_model_offset_world_point();
extern void actor_pair_reset_hover_scales(int);
extern void actor_play_group_four_intro(void *);
extern void actor_play_paired_clip_one();
extern void actor_play_paired_clip_three();
extern void actor_play_paired_clip_two();
extern void actor_play_paired_clip_zero();
extern void actor_play_slot_animation(void *, int);
extern void actor_prepare_targeted_leap();
extern void actor_push_along_heading(void *, float, signed char);
extern void actor_release_held_item_flagged(void *);
extern void actor_release_held_stones(void *, int, int);
extern void actor_reset_command_index();
extern void actor_run_timed_commands();
extern void actor_snap_to_ground_shape();
extern void actor_snap_to_target_anim_begin();
extern void actor_spin_lift_smoke_puff();
extern void actor_start_anim1_9();
extern void actor_start_anim2_3_hop();
extern void actor_start_dive_braking(void *);
extern void actor_targeted_leap_dispatch();
extern void actor_targeted_leap_fall_tick();
extern void actor_tick_targeted_leap();
extern void adxt_start_filename();
extern void adxt_stream_play_track();
extern void adxt_stream_set_channel_volume();
extern void anim_apply_root_motion_delta();
extern void audio_play_default_effect();
extern void audio_send_indexed_command_pair();
extern void effect_linked_scale_follow_tick(void *);
extern void effect_owner_anchored_model_tick();
extern void effect_parts_swing_step();
extern void effect_spawn_anchor_grow_burst();
extern void effect_spawn_anchor_spin_burst();
extern void effect_spawn_counter_rotating_rings();
extern void effect_spawn_launch_panel_sequence();
extern void effect_spawn_moving_scale_pair();
extern void effect_spawn_owner_wave_model();
extern void effect_spawn_player_charge(void *, int);
extern void effect_spawn_spin_scatter_parts();
extern void effect_spawn_spinning_ring();
extern void effect_surface_homing_shot_spawn();
extern void handshake_jump_slot();
extern void handshake_jump_step();
extern void handshake_store_slot();
extern void interp_float4_linear();
extern void item_bonus_slots_clear();
extern void item_bounce_hop_state();
extern void item_enter_state(void *, int, int);
extern void item_hit_variant_recovery_tick();
extern void item_table_rebuild_categories();
extern void kamui_copy_split_texture();
extern void kamui_submit_intensity_triangle();
extern void kamui_submit_packed_background();
extern void kamui_submit_raw_color_triangle();
extern void matrix_extract_origin_thunk();
extern void matrix_project_point_to_screen(float, float, float, void *, void *, void *);
extern void matrix_transform_point_homogeneous();
extern void menu_mode_cursor_sprite_release();
extern void menu_overlay_pair_spawn();
extern void mode_record_entries_text_draw();
extern void mode_text_entry_draw();
extern void modem_analyse_rx_data();
extern void modem_dce_tx_data_done();
extern void modem_dte_send_break();
extern void modem_dte_send_next_break();
extern void modem_fb_char_buff_data();
extern void modem_init_encrypt();
extern void modem_pass_srej_buffer();
extern void modem_reset_2();
extern void modem_scrap_srej_buff();
extern void modem_session_tick_timeout();
extern void modem_tx_unnumbered();
extern void modem_update_line_flags();
extern void modem_v25ter_put_rate();
extern void modem_v25ter_report_ms();
extern void modem_v42_rx_flow_control();
extern void modem_v42_ua();
extern void modem_write_dp_ram();
extern void net_control_packet_dispatch(void *, void *, void *);
extern void net_lobby_save_and_reset_mode();
extern void net_session_reset_player_slots();
extern void network_buffer_zero_bytes();
extern void network_pp_fsm_close();
extern void network_pp_timerproc();
extern void network_profile_command_handle(void *, void *, void *);
extern void network_profile_send_confirmation();
extern void network_profile_send_initial_confirmation();
extern void object_destroy_and_unlink();
extern void object_init_collision_masks();
extern void object_system_reset_all();
extern void pause_menu_disconnect_tick();
extern void player_enter_action_substate(void *, int, int);
extern void player_env_cue_play_bank0();
extern void player_hit_apply_row_damage_only(void *, int, void *);
extern void player_init_health_for_stage_tier(void *, int);
extern void player_part_side_fling_spawn();
extern void player_request_queue_reset(void *);
extern void player_sfx_play();
extern void player_sfx_play_footstep_variant();
extern void player_voice_play();
extern void projectile_anim_state_init();
extern void projectile_beam_trail_spawn();
extern void pulse_effect_emit_fading_parts();
extern void pulse_effect_spawn_fading_part();
extern void render_color_scale_set_both(float, float, float);
extern void render_draw_object_entry(void *, void *);
extern void result_screen_spawn_static_glyphs();
extern void round_player_clear_choices(int);
extern void score_table_commit_round_totals();
extern void score_table_compute_score_delta();
extern void score_table_increment_round_counter();
extern void score_table_merge_saved_totals();
extern void selection_choice_panels_spawn();
extern void selection_disconnect_notice_update();
extern void selection_mode0_phase_dispatch();
extern void selection_mode0_slots_reset();
extern void selection_pad_disconnect_check();
extern void selection_phase5_entry_dispatch();
extern void selection_phase6_subphase_dispatch();
extern void serial_line_apply_config(int);
extern void shop_event_npc_talk_update();
extern void shop_event_rank_comment_dialog();
extern void smoke_puff_spawn_colored_single();
extern void smoke_puff_spawn_double_player_ring();
extern void smoke_puff_spawn_white_single();
extern void stage_dial_change_flash_tick();
extern void stage_intro_banner_spawn();
extern void stage_round_gate_banner_spawn();
extern void stage_spawn_falling_projectile();
extern void startup_draw_build_banner();
extern void startup_draw_scaled_text();
extern void text_glyph_queue_string();
extern void texture_surfaces_free_all();
extern void vib_slots_clear_timers();
extern void vib_stop_all_ports();
extern void vmsfs_c_progress();
extern void vmsfs_c_setfname();
extern void vmu_merge_download_progress();
extern void vmu_slot_advance_result_states();
/* ==== section 1: s1.c ==== */
#define Actor s1_Actor
#define Anim s1_Anim
#define CanonActor s1_CanonActor
#define CanonModel s1_CanonModel
#define CanonVec3 s1_CanonVec3
#define Command s1_Command
#define F1_Actor s1_F1_Actor
#define Part s1_Part
#define Stk3 s1_Stk3
#define TimedActor s1_TimedActor
#define TimedNode s1_TimedNode
#define Vector3 s1_Vector3
typedef Vec3 CanonVec3;
typedef ModelBlend CanonModel;
typedef struct CanonActor {
    char pad0;
    signed char player;
    signed char kind;
    char pad3[0x12];
    signed char phase;
    signed char sequence;
    char pad17[5];
    short timer;
    short frame;
    char pad20[8];
    CanonVec3 position;
    char pad34[4];
    int heading;
    char pad3c[0x10];
    CanonVec3 velocity;
    CanonVec3 acceleration;
    char pad64[0xb4];
    CanonModel *models[2];
    char pad120[0x11];
    signed char hit;
    char pad132[0x3747 - 0x132];
    signed char action_3747;
    char pad3748[0x3760 - 0x3748];
    struct CanonActor *target_3760;
    char pad3764[0x1c];
    float range;
    char pad3784[0x1c];
    float fall_gravity;
} CanonActor;
typedef ModelBlend Anim;
typedef struct {
    unsigned char active;
    char pad[287];
} Part;
typedef struct {
    signed char tag, player;
    char pad02[0x20];
    short command_index;
    char pad24[0x14];
    int heading;
    char pad3c[0x88];
    char *models[2];
    char padcc[0x4c];
    Anim *anim;
    char pad11c[0x34c];
    Part parts[4];
} Actor;
typedef struct {
    float time;
    int kind;
    int arg;
    int extra;
} Command;
typedef Vec3 Vector3;
typedef struct {
    char pad0;
    signed char id;
    char pad2[19];
    signed char stage;
    char pad22[6];
    short target;
    char pad30[10];
    Vector3 position;
    char pad52[4];
    int direction;
    char pad60[16];
    Vector3 velocity;
    Vector3 acceleration;
    char pad100[180];
    ModelBlend *model;
    char pad11c[21];
    signed char pending;
} F1_Actor;
typedef struct {
    int w[3];
} Stk3;
extern char player_table_positions[];
void actor_command_leap_descent();
void actor_command_leap_home();
void actor_command_leap_relaunch(CanonActor *);
extern const Vec3 actor_down_unit_vector;
extern const int actor_offset_point_models[];
extern Command *actor_timed_command_tables[];
void actor_model_offset_world_point(p, which, out) Actor *p;
int which;
Vec3 *out;
{
    *out = actor_down_unit_vector;
    vec3_transform_point_with_matrix(out, p->models[actor_offset_point_models[which]] + 0x28);
}
void actor_heading_direction_vector(p, out) Actor *p;
Vec3 *out;
{
    *out = actor_down_unit_vector;
    out->z = math_cos_angle16(p->heading);
    out->x = math_sin_angle16(p->heading);
    out->y = 0.0f;
}
void actor_reset_command_index(p) Actor *p;
{
    p->command_index = 0;
}
void actor_run_timed_commands(p, table) Actor *p;
int table;
{
    Command *commands = actor_timed_command_tables[table];
    Vec3 position;
    if (commands[p->command_index].time < 0.0f)
        return;
    for (;;) {
        if (commands[p->command_index].time < 0.0f)
            break;
        if (commands[p->command_index].time > p->anim->frame)
            break;
        switch (commands[p->command_index].kind) {
        case 0:
            p->parts[2].active = 0;
            actor_spawn_rotating_model_effect(p, 0, commands[p->command_index].arg,
                                              commands[p->command_index].extra);
            break;
        case 1:
            p->parts[3].active = 0;
            actor_spawn_rotating_model_effect(p, 1, commands[p->command_index].arg,
                                              commands[p->command_index].extra);
            break;
        case 2:
            p->parts[2].active = 1;
            break;
        case 3:
            p->parts[3].active = 1;
            break;
        case 4:
            actor_model_offset_world_point(p, 0, &position);
            anchored_projectile_spawn(p, 0, commands[p->command_index].arg, &position, 0);
            break;
        case 5:
            actor_model_offset_world_point(p, 1, &position);
            anchored_projectile_spawn(p, 1, commands[p->command_index].arg, &position, 0);
            break;
        case 6:
            actor_heading_direction_vector(p, &position);
            anchored_projectile_spawn(p, 0, commands[p->command_index].arg, &position, 0);
            break;
        case 7:
            actor_heading_direction_vector(p, &position);
            anchored_projectile_spawn(p, 1, commands[p->command_index].arg, &position, 0);
            break;
        }
        p->command_index++;
    }
}
void actor_command_noop_callback()
{
}
void actor_play_paired_clip_zero(p) Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 0, p->player, 1, 0);
}
void actor_play_paired_clip_one(p) Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 1, p->player, 1, 1);
}
void actor_play_paired_clip_two(p) Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 2, p->player, 1, 2);
}
void actor_play_paired_clip_three(p) Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 3, p->player, 1, 3);
}
void actor_prepare_targeted_leap(p) F1_Actor *p;
{
    actor_set_animation_pair(p, p->id, 1, 10, p->id, 1, 10);
    p->target = 0;
}
void actor_tick_targeted_leap(actor) F1_Actor *actor;
{
    if (actor->pending) {
        int target = actor_find_tagged_opponent_b(actor);
        if (target > 0)
            actor->target = target;
    }
    if (actor->target > 0 && actor->model->frame >= 13.0f) {
        actor_set_animation_pair(actor, actor->id, 1, 32, actor->id, 1, 32);
        actor->direction = vec_heading_toward(&actor->position, (int)player_table_positions +
                                                                    (actor->target - 1) * 0x3938);
        actor->velocity.z = math_cos_angle16(actor->direction) * 7.0f;
        actor->velocity.x = math_sin_angle16(actor->direction) * 7.0f;
        actor->velocity.y = -(actor->acceleration.y * 15.0f);
        actor->stage++;
        return;
    }
    if (!(actor->velocity.y > 0.0f) && actor_landing_check(actor, 0, 0) != 0) {
        actor_set_action(actor, 6, 0);
        return;
    }
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    if (anim_channels_update_playback(actor) != 0)
        actor_return_to_neutral(actor);
}
void actor_targeted_leap_fall_tick(p) F1_Actor *p;
{
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0) != 0) {
        actor_set_action(p, 6, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p) != 0)
        actor_return_to_neutral(p);
}
void actor_targeted_leap_dispatch(p) F1_Actor *p;
{
    switch (p->stage) {
    case 0:
        actor_tick_targeted_leap(p);
        break;
    default:
        actor_targeted_leap_fall_tick(p);
    }
}
void actor_start_anim1_9(p) F1_Actor *p;
{
    actor_set_animation_pair(p, p->id, 1, 9, p->id, 1, 9);
}
void actor_fall_until_landing(p) F1_Actor *p;
{
    int n;
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    if ((n = actor_landing_check(p, 0, 0)) != 0 && n != 1)
        actor_set_action(p, 6, 0);
}
void actor_start_anim2_3_hop(p) F1_Actor *p;
{
    actor_set_animation_pair(p, p->id, 2, 3, p->id, 2, 3);
    p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.y = 20.0f;
    p->acceleration.y = -2.8f;
}

#define RESTORE_BLEND(e)                                                          \
    (e)->models[0]->blend9c = (e)->models[0]->blenda0 = (e)->models[1]->blend9c = \
        (e)->models[1]->blenda0 = 1.0f;                                           \
    (e)->models[0]->blend94 = (e)->models[1]->blend94 = (e)->models[0]->blend98 = \
        (e)->models[1]->blend98 = 1.0f

void actor_command_leap_descent(CanonActor *e)
{
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (anim_channels_update_playback(e)) {
        e->velocity.y = -15.0f;
        e->acceleration.y = -1.0f;
        actor_set_animation_pair(e, e->player, 2, 4, e->player, 2, 4);
        RESTORE_BLEND(e);
        e->phase++;
    }
}

void actor_command_leap_home(CanonActor *e)
{
    int landing;
    anim_channels_update_playback(e);
    if (collision_body_rising(e->target_3760) && e->position.y > e->target_3760->position.y &&
        e->range < 200.0f) {
        e->position.x += (e->target_3760->position.x - e->position.x) / 6.0f;
        e->position.z += (e->target_3760->position.z - e->position.z) / 6.0f;
    }
    if (e->hit && actor_find_tagged_opponent_b(e)) {
        actor_set_animation_pair(e, e->player, 2, 5, e->player, 2, 5);
        e->phase++;
        actor_reset_command_index((Actor *)e);

        return;
    }
    if ((landing = actor_landing_check(e, 0, 0)) == 0)
        goto integrate;
    switch (landing) {
    case 2:
        actor_set_action(e, 6, 0);
        return;
    }
    actor_set_animation_pair(e, e->player, 2, 7, e->player, 2, 7);
    RESTORE_BLEND(e);
    actor_spawn_landing_surface_effect(e);
    e->phase = 4;
    return;
integrate:
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
}

void actor_command_leap_relaunch(CanonActor *e)
{
    if (anim_channels_update_playback(e)) {
        actor_set_animation_pair(e, e->player, 2, 6, e->player, 2, 6);
        e->acceleration.y = e->fall_gravity * 3.0f;
        e->velocity.y = -(e->acceleration.y * 9.0f);
        e->velocity.x = e->velocity.z = 0.0f;
        e->phase++;
        e->sequence = 0;
        actor_reset_command_index((Actor *)e);
    }
    anim_apply_root_motion_delta(e);
    actor_run_timed_commands((Actor *)e, 0);
}

extern CanonVec3 actor_leap_drop_offset;
extern char actor_target_search_table[];
extern unsigned int game_frame_counter;

void actor_command_leap_projectile_drop(CanonActor *e)
{
    int landing;
    CanonVec3 *offset;
    if (e->position.y > e->target_3760->position.y && e->range < 200.0f) {
        e->position.x += (e->target_3760->position.x - e->position.x) / 6.0f;
        e->position.z += (e->target_3760->position.z - e->position.z) / 6.0f;
    }
    anim_channels_update_playback(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    offset = &actor_leap_drop_offset;
    if (e->sequence == 0) {
        if (e->models[0]->frame >= 9.0f) {
            anchored_projectile_spawn(e, 0, 21, offset, 0);
            e->sequence++;
            e->acceleration.y = e->fall_gravity * 4.0f;
            e->velocity.y = -(e->acceleration.y * 3.0f);
        }
    } else if (e->sequence == 1) {
        if (e->models[0]->frame >= 12.0f) {
            anchored_projectile_spawn(e, 1, 22, offset, 0);
            e->sequence++;
            e->acceleration.y = e->fall_gravity;
            e->velocity.y = -(e->acceleration.y * 6.0f);
        }
    }
    if (e->velocity.y < 0.0f && (landing = actor_landing_check(e, 0, 0)) != 0) {
        {
            if (landing == 2) {
                actor_set_action(e, 6, 0);
                return;
            }
            actor_set_animation_pair(e, e->player, 2, 7, e->player, 2, 7);
            RESTORE_BLEND(e);
            actor_spawn_landing_surface_effect(e);
            e->phase = 4;
            return;
        }
    }
    anim_apply_root_motion_delta(e);
    actor_run_timed_commands((Actor *)e, 1);
}

void actor_command_leap_finish(CanonActor *e)
{
    if (anim_channels_update_playback(e))
        actor_return_to_neutral(e);
}

void actor_command_leap_dispatch(CanonActor *e)
{
    switch (e->phase) {
    case 0:
        actor_command_leap_descent(e);
        break;
    case 1:
        actor_command_leap_home(e);
        break;
    case 2:
        actor_command_leap_relaunch(e);
        break;
    case 3:
        actor_command_leap_projectile_drop(e);
        break;
    case 4:
        actor_command_leap_finish(e);
        break;
    }
}

void actor_start_anim2_33_footstep(CanonActor *e)
{
    actor_set_animation_pair(e, -1, 2, 33, -1, 2, 33);
    player_sfx_play_footstep_variant(e->player, 1);
}

void actor_knockback_turn_launch(CanonActor *e)
{
    if (anim_channels_update_playback(e)) {
        actor_set_animation_pair(e, e->player, 2, 10, e->player, 2, 10);
        RESTORE_BLEND(e);
        e->heading = (unsigned short)(e->heading + 0x8000);
        actor_select_nearest_target(e, actor_target_search_table + e->kind * 120);
        e->heading = actor_heading_to_goal_point(e);
        actor_push_along_heading(e, 20.0f, 44);
        e->velocity.y = 0.0f;
        e->acceleration.y = 0.0f;
        e->action_3747 = 4;
        e->phase++;
        actor_reset_command_index((Actor *)e);
    }
}

void actor_knockback_flight_landing(CanonActor *e)
{
    int landing;
    if (!(game_frame_counter & 3))
        smoke_puff_spawn_colored_single(e->player, &e->position);
    actor_snap_floor_height_ahead(e);
    actor_integrate_fall_height(e);
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (actor_landing_check(e, 0, 0) == 2) {
        actor_set_action(e, 6, 0);
        return;
    }
    actor_run_timed_commands((Actor *)e, 2);
    if (anim_channels_update_playback(e)) {
        landing = actor_landing_check(e, 0, 0);
        if (landing != 0) {
            if (landing == 2) {
                actor_set_action(e, 6, 0);
                return;
            } else {
                actor_set_animation_pair(e, e->player, 2, 13, e->player, 2, 13);
                e->models[0]->blend94 = e->models[0]->blend98 = 5.0f;
                e->models[1]->blend94 = e->models[1]->blend98 = 5.0f;
                e->velocity.x *= 0.5f;
                e->velocity.z *= 0.5f;
                e->phase++;
            }
        } else {
            e->timer = 120;
            e->frame = 20;
            e->acceleration.x = -(e->velocity.x / 20.0f);
            e->acceleration.z = -(e->velocity.z / 20.0f);
            e->velocity.y = -3.5f;
            e->acceleration.y = -2.0f;
            e->phase = 3;
        }
    }
}

/* Player action handlers and state dispatchers. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))

typedef ModelBlend TimedNode;
typedef struct TimedActor {
    char reserved0;
    signed char variant;
    char reserved2[19];
    signed char phase;
    char reserved22[6];
    short timer, motion_timer;
    char reserved32[8];
    float position[3];
    int reserved52;
    int direction;
    char reserved60[16];
    float velocity_x, velocity_y, velocity_z;
    float acceleration_x, acceleration_y, acceleration_z;
    char reserved100[180];
    TimedNode *node_a, *node_b;
} TimedActor;


void actor_integrate_and_transition(char *e)
{
    vector3_add_in_place(e + 40, e + 76);
    if (actor_landing_check(e, 0, 0) == 2) {
        actor_set_action(e, 6, 0);
        return;
    }
    if ((unsigned char)anim_channels_update_playback(e))
        actor_return_to_neutral(e);
}

void actor_timed_motion_tick(char *e)
{
    int r;
    TimedActor *actor = (TimedActor *)e;
    r = actor_landing_check((char *)actor, 0, 0);
    if (r == 0 && --actor->timer != 0)
        goto tick_motion;
    switch (r) {
    case 2:
        actor_set_action((char *)actor, 6, 0);
        return;
    default:
        break;
    }
    actor_set_animation_pair((char *)actor, actor->variant, 2, 13, actor->variant, 2, 13);
    {
        float scale = 5.0f;
        TimedNode *a;
        a = actor->node_a;
        a->blend98 = scale;
        a->blend94 = scale;
        a = actor->node_b;
        a->blend98 = scale;
        a->blend94 = scale;
        actor->velocity_y = 0.0f;
        actor->velocity_x = math_sin_angle16(actor->direction) * scale;
        actor->velocity_z = math_cos_angle16(actor->direction) * scale;
        actor->phase = 2;
    }
    return;
tick_motion:
    if (actor->motion_timer != 0) {
        actor->motion_timer--;
    } else {
        actor->acceleration_z = 0.0f;
        actor->acceleration_x = 0.0f;
        actor->velocity_z = 0.0f;
        actor->velocity_x = 0.0f;
    }
    vector3_add_in_place((char *)actor->position, (char *)&actor->velocity_x);
    vector3_add_in_place((char *)&actor->velocity_x, (char *)&actor->acceleration_x);
    anim_channels_update_playback((char *)actor);
}
void actor_knockback_phase_dispatch(CanonActor *e)
{
    switch (e->phase) {
    case 0:
        actor_knockback_turn_launch(e);
        break;
    case 1:
        actor_knockback_flight_landing(e);
        break;
    case 2:
        actor_integrate_and_transition((char *)e);
        break;
    case 3:
        actor_timed_motion_tick((char *)e);
        break;
    }
}
#undef Actor
#undef Anim
#undef B
#undef CanonActor
#undef CanonModel
#undef CanonVec3
#undef Command
#undef F
#undef F1_Actor
#undef P
#undef Part
#undef RESTORE_BLEND
#undef S
#undef Stk3
#undef TimedActor
#undef TimedNode
#undef Vector3
#undef W
/* ==== section 2: s2.c ==== */
#define Actor s2_Actor
#define ActorModel s2_ActorModel
#define ActorMotion s2_ActorMotion
#define Animation s2_Animation
#define AnimationPair s2_AnimationPair
#define PendingFlag s2_PendingFlag
/* Player action states in the 0c0af5c8 family: a landing turn-and-launch, a timed re-aim and launch,
   a sub-state dispatcher, a stop-and-idle reset and a charge loop with effects. */
#define B(p, o) (*(signed char *)((p) + (o)))
#define H(p, o) (*(short *)((p) + (o)))
#define W(p, o) (*(int *)((p) + (o)))
#define F(p, o) (*(float *)((p) + (o)))

extern void actor_animation_33_start(int);
extern char actor_target_search_table[];

typedef ModelBlend Animation;
typedef struct {
    Animation *a, *b;
} AnimationPair;
typedef struct {
    char reserved0[21];
    signed char state;
    char reserved1[0x118 - 22];
    Animation *models[2];
} Actor;

/* Both animation objects have four blend/scale components to reset. */
#define RESET_BLEND(p)                                                                      \
    {                                                                                       \
        ((Actor *)(p))->models[0]->blend9c = ((Actor *)(p))->models[0]->blenda0 =           \
            ((Actor *)(p))->models[1]->blend9c = ((Actor *)(p))->models[1]->blenda0 = 1.0f; \
        ((Actor *)(p))->models[0]->blend94 = ((Actor *)(p))->models[1]->blend94 =           \
            ((Actor *)(p))->models[0]->blend98 = ((Actor *)(p))->models[1]->blend98 = 1.0f; \
    }

/* manual: on landing play animation 11, turn half round, face the target, launch and wait 2 frames. */
void actor_animation_33_start(int a4)
{
    actor_set_animation_pair(a4, 0xFFFFFFFF, 0x2, 0x21, 0xFFFFFFFF, 0x2, 0x21);
    player_sfx_play_footstep_variant((*(signed char *)((a4 + 0x1))), 0x1);
    anim_channels_update_playback(a4);
}

void actor_landing_turn_launch(int p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, B(p, 1), 2, 11, B(p, 1), 2, 11);
        RESET_BLEND(p);
        W(p, 56) = (unsigned short)(W(p, 56) + 0x8000);
        actor_select_nearest_target(p, (int)(actor_target_search_table + B(p, 2) * 120 + 24));
        W(p, 56) = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target((void *)p, 35.0f, -3.5f, 500.0f, 100.0f);
        ((Actor *)p)->state++;
        H(p, 30) = 2;
    }
}

/* manual: hold flag 0x374b; when the timer runs out re-aim at the target, launch, play animation 11. */

/* manual: dispatch on the action kind 0x3732, the others through the table at 0c25d5d0 by 0x3733; reset the blend. */

/* manual: stop, play animation 14, reset the blend and timers, advance the sub-state and start effect 33. */

/* manual: charge loop: every few frames place the effects (97 / 99 on the last), end effects at 0x22, then landing. */


union PendingFlag {
    signed char byte;
    struct {
        unsigned char value : 8;
    } bits;
};
struct ActorMotion {
    char unused0[21];
    signed char phase;
    char unused1[18];
    float position[3];
    char unused2[24];
    float velocity_x;
    float vertical_speed;
    float velocity_z;
    float acceleration[3];
    char unused3[0x118 - 100];
    ModelBlend *models[2];
    char unused4[0x131 - 0x120];
    union PendingFlag item_pending;
};


void actor_command_airborne_tick(int p)
{
    if ((*((short *)(((char *)p) + 30))) > 0) {
        (*((short *)(((char *)p) + 30)))--;
        if ((*((short *)(((char *)p) + 30))) == 0)
            player_voice_play((int)p, 2);
    }
    anim_channels_update_playback((int)p);
    {
        int r;
        if (((struct ActorMotion *)p)->item_pending.byte && actor_find_tagged_opponent_b((int)p)) {
            int k;
            ((struct ActorMotion *)p)->item_pending.byte = 0;
            if ((k = actor_check_tagged_opponent_grab((int)p)) != 0) {
                *((signed char *)(((char *)p) + 0x372a)) = k - 1;
                *((signed char *)(((char *)p) + 0x3728)) = 3;
                actor_set_action((int)p, 33, 0);
                return;
            }
        }
        r = actor_landing_check((int)p, 0, 0);
        if ((!(((struct ActorMotion *)p)->vertical_speed > 0.0f)) && (r != 0)) {
            if (r == 2) {
                actor_set_action((int)p, 6, 0);
            } else {
                actor_set_animation_pair((int)p, *((signed char *)(((char *)p) + 1)), 2, 7,
                                         *((signed char *)(((char *)p) + 1)), 2, 7);
                ((struct ActorMotion *)p)->models[0]->blend9c =
                    (((struct ActorMotion *)p)->models[0]->blenda0 =
                         (((struct ActorMotion *)p)->models[1]->blend9c =
                              (((struct ActorMotion *)p)->models[1]->blenda0 = 1.0f)));
                ((struct ActorMotion *)p)->models[0]->blend94 =
                    (((struct ActorMotion *)p)->models[1]->blend94 =
                         (((struct ActorMotion *)p)->models[0]->blend98 =
                              (((struct ActorMotion *)p)->models[1]->blend98 = 1.0f)));
                actor_spawn_landing_surface_effect((int)p);
                ((struct ActorMotion *)p)->phase++;
                goto landed;
            landed:
                return;
            }
        } else {
            vector3_add_in_place((int)(&((struct ActorMotion *)p)->position),
                                 (int)(&((struct ActorMotion *)p)->velocity_x));
            vector3_add_in_place((int)(&((struct ActorMotion *)p)->velocity_x),
                                 (int)(&((struct ActorMotion *)p)->acceleration));
        }
    };
}

void actor_command_finish_on_motion(int a4)
{
    if (0 != ((unsigned char)anim_channels_update_playback((int)a4))) {
        actor_return_to_neutral((int)a4);
    }
}

/* Sub-state dispatcher: landing turn-and-launch, airborne tick, finish on motion end. */
void actor_landing_launch_dispatch(int p)
{
    switch (((struct ActorMotion *)p)->phase) {
    case 0:
        actor_landing_turn_launch(p);
        return;
    case 1:
        actor_command_airborne_tick(p);
        return;
    case 2:
        actor_command_finish_on_motion(p);
        return;
    }
}
#undef Actor
#undef ActorModel
#undef ActorMotion
#undef Animation
#undef AnimationPair
#undef B
#undef F
#undef H
#undef PendingFlag
#undef RESET_BLEND
#undef W
/* ==== section 3: s3.c ==== */
#define Actor s3_Actor
#define Model s3_Model
#define MotionSet s3_MotionSet
typedef struct {
    char pad[0x8c];
    float frame;
    float pad90;
    float b94, b98, b9c, ba0;
} Model;
typedef struct Actor {
    signed char tag;
    signed char player;
    signed char kind;
    char pad3[18];
    signed char phase;
    signed char subphase;
    signed char state;
    char pad18[4];
    short timer;
    short effect_timer;
    char pad20[8];
    Vec3 position;
    int pitch;
    int heading;
    char pad3c[16];
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[14];
    short commands;
    char pad130[1];
    signed char pending;
    char pad132[74];
    float ground_delta;
    char pad180[710];
    signed char flag446;
    signed char flag447;
    char pad448[4616];
    int effect_mask;
    char pad1654[8404];
    signed char pickup_mode;
    char pad3729[1];
    signed char pickup_kind;
    char pad372b[28];
    signed char motion;
    char pad3748[3];
    signed char active;
    char pad374c[0x3768 - 0x374c];
    struct Actor *target;
    char pad376c[0x3830 - 0x376c];
    short saved_commands;
    char pad3832[0x3850 - 0x3832];
    int turn_target;
} Actor;
typedef struct {
    char bytes[120];
} MotionSet;
#define actor_target_search_table ((MotionSet *)actor_target_search_table)
void actor_command_reaim_enter(Actor *p)
{
    p->saved_commands = p->commands ^ 0x40;
    p->active = 1;
    actor_set_animation_pair(p, -1, 2, 31, -1, 2, 31);
    p->timer = 10;
    actor_align_position_to_pole(p, 0.1f);
}
void actor_command_reaim_launch(Actor *p)
{
    p->active = 1;
    anim_channels_update_playback(p);
    if (--p->timer > 0)
        return;
    actor_select_nearest_target(p, (char *)&actor_target_search_table[p->kind] + 48);
    p->heading = actor_heading_to_goal_point(p);
    actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 100.0f);
    actor_set_animation_pair(p, p->player, 2, 11, p->player, 2, 11);
    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
    p->timer = 5;
    p->phase++;
}
void actor_command_landing_tick(Actor *p)
{
    if (--p->timer > 0)
        p->active = 1;
    anim_channels_update_playback(p);
    if (p->ground_delta < 0.0f)
        p->velocity.y = p->velocity.y / 2.0f;

    {
        int result;
        if (p->pending && actor_find_tagged_opponent_b(p)) {
            int pickup;
            p->pending = 0;
            if ((pickup = actor_check_tagged_opponent_grab(p)) != 0) {
                p->pickup_kind = pickup - 1;
                p->pickup_mode = 3;
                actor_set_action(p, 33, 0);
                return;
            }
        }
        result = actor_landing_check(p, 0, 0);
        if (!(p->velocity.y > 0.0f)) {
            if (result != 0) {
                if (result == 2) {
                    actor_set_action(p, 6, 0);
                    return;
                } else {
                    actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
                    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 =
                        1.0f;
                    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 =
                        1.0f;
                    actor_spawn_landing_surface_effect(p);
                    p->phase++;
                    return;
                }
            }
        }
        {
            vector3_add_in_place(&p->position, &p->velocity);
            vector3_add_in_place(&p->velocity, &p->acceleration);
            return;
        }
    }
}
void actor_command_reaim_finish_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_command_reaim_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_command_reaim_launch(p);
        return;
    case 1:
        actor_command_landing_tick(p);
        return;
    case 2:
        actor_command_reaim_finish_tick(p);
        return;
    }
}
void actor_command_snap_to_target_start(Actor *p)
{
    if (p->target) {
        if (item_check_player_interaction(p->target, 3, p)) {
            p->heading = vec_heading_toward(&p->position, &p->target->position);
            p->position.x = p->target->position.x;
            p->position.z = p->target->position.z;
        }
    }
    player_sfx_play(p->player, 14);
    p->saved_commands = p->commands ^ 0x40;
    p->active = 1;
    p->turn_target = actor_heading_to_goal_point(p);
    actor_set_animation_pair(p, p->player, 2, 14, p->player, 2, 14);
    p->timer = 20;
}
#undef Actor
#undef Model
#undef MotionSet
#undef actor_target_search_table
/* ==== section 4: s4_mid.c ==== */
#define Actor s4_Actor
#define Model s4_Model
#define PadState s4_PadState
#define TurnAnimations s4_TurnAnimations
typedef struct {
    char pad[0x8c];
    float frame;
    float pad90;
    float b94, b98, b9c, ba0;
} Model;
typedef struct Actor {
    signed char tag;
    signed char player;
    char pad2[19];
    signed char phase;
    signed char subphase;
    signed char state;
    char pad18[4];
    short count;
    short tick;
    short turn;
    short voice_delay;
    char pad24[4];
    Vec3 position;
    int pitch;
    int heading;
    char pad3c[16];
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[806];
    signed char flag446;
    signed char flag447;
    char pad448[13034];
    signed char action;
    signed char action_sub;
    char pad3734[23];
    signed char active;
    char pad374c[204];
    unsigned short animation;
    char pad381a[54];
    int turn_target;
} Actor;
typedef struct {
    int center, left, right, idle;
} TurnAnimations;
typedef CameraHeading PadState;
extern void (*const actor_paired_clip_start_handlers[])(Actor *);
extern const float actor_beam_volley_frames[];
extern const TurnAnimations actor_stick_turn_motions[];
extern PadState player_camera_headings[];

void actor_snap_target_turn_launch(Actor *p)
{
    unsigned short step;
    p->active = 1;
    if (p->count) {
        step = (short)p->turn_target - p->heading;
        step = step / p->count;
        p->heading = (unsigned short)(p->heading + step);
        p->count--;
    }
    if (anim_channels_update_playback(p)) {
        p->position.y += 50.0f;
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 22.0f, 44);
        p->acceleration.y = -3.5f;
        actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
        p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
        p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
        p->flag446 = 1;
        p->flag447 = 1;
        p->phase++;
        actor_reset_command_index(p);
    }
    actor_align_position_to_pole(p, 0.0f);
}

void actor_snap_target_phase_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_snap_target_turn_launch(p);
        break;
    case 1:
        actor_knockback_flight_landing((void *)p);
        break;
    case 2:
        actor_integrate_and_transition((void *)p);
        break;
    case 3:
        actor_timed_motion_tick((void *)p);
        break;
    }
}

void actor_command_action_start_dispatch(Actor *p)
{
    switch (p->action) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_paired_clip_start_handlers[p->action_sub](p);
        break;
    case 2:
        actor_prepare_targeted_leap(p);
        break;
    case 3:
        actor_hop_kind_anim_start(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_start_anim2_3_hop(p);
        break;
    case 6:
        actor_start_anim1_9(p);
        break;
    case 7:
        actor_start_anim2_33_footstep((void *)p);
        break;
    case 8:
        actor_animation_33_start((int)p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_command_reaim_enter((void *)p);
        break;
    case 13:
        actor_command_snap_to_target_start((void *)p);
        break;
    case 14:
        actor_face_target_anim28_begin(p);
        break;
    }
    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
}

void actor_command_action_tick_dispatch(Actor *p)
{
    switch (p->action) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        actor_snap_floor_height_ahead(p);
        actor_integrate_fall_height(p);
        break;
    case 2:
        actor_targeted_leap_dispatch(p);
        break;
    case 3:
        actor_hop_settle_tick(p);
        break;
    case 4:
        actor_hop_state_tick(p);
        break;
    case 5:
        actor_command_leap_dispatch((void *)p);
        break;
    case 6:
        actor_fall_until_landing(p);
        break;
    case 7:
        actor_knockback_phase_dispatch((void *)p);
        break;
    case 8:
        actor_landing_launch_dispatch((int)p);
        break;
    case 9:
        actor_air_combo_dispatch(p);
        break;
    case 12:
        actor_command_reaim_dispatch((void *)p);
        break;
    case 13:
        actor_snap_target_phase_dispatch(p);
        break;
    case 14:
        actor_pitched_launch_dispatch(p);
        break;
    }
}

void actor_beam_volley_enter(Actor *p)
{
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->velocity.y = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->acceleration.y = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
    p->count = 0;
    p->tick = 0;
    p->turn = 1;
    p->state++;
    anim_channels_update_playback(p);
    player_voice_play(p, 33);
}

void actor_beam_volley_tick(Actor *p)
{
    if (!(actor_beam_volley_frames[p->count] > p->models[0]->frame)) {
        if (p->turn > 0) {
            p->turn = 0;
            actor_drain_gauge(p, 1);
        }
        effect_spawn_player_model_glow(p, 0);
        effect_spawn_player_model_glow(p, 1);
        effect_launched_beam_spawn(p, 0);
        effect_launched_beam_spawn(p, 1);
        player_voice_play(p, 34);
        p->count++;
    }
    p->tick++;
    if (p->tick > 8 && p->tick < 33) {
        effect_spawn_ground_wave_puff(p, 0);
        effect_spawn_ground_wave_puff(p, 1);
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_beam_volley_dispatch(Actor *p)
{
    switch (p->state) {
    case 0:
        actor_beam_volley_enter(p);
        break;
    case 1:
        actor_beam_volley_tick(p);
        break;
    }
}

int actor_play_motion_if_changed(Actor *p, int animation)
{
    if (animation >= 0 && p->animation != animation)
        actor_set_animation_pair(p, p->player, 1, animation, p->player, 1, animation);
    return 0;
}

int actor_stick_turn_select_motion(Actor *p, int set)
{
    int difference;
    int limit;
    p->turn = 0;
    if (actor_stick_held(p)) {
        p->turn_target =
            (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
        limit = 910;
        difference = (unsigned short)((short)p->turn_target - p->heading);
        if (difference & 0x8000)
            difference |= 0xffff0000;
        if (difference <= -limit) {
            p->heading -= limit;
            actor_play_motion_if_changed(p, actor_stick_turn_motions[set].left);
            p->turn = 2;
        } else if (difference >= limit) {
            p->heading += limit;
            actor_play_motion_if_changed(p, actor_stick_turn_motions[set].right);
            p->turn = 3;
        } else {
            p->heading += difference / 2;
            actor_play_motion_if_changed(p, actor_stick_turn_motions[set].center);
            p->turn = 1;
        }
    } else {
        actor_play_motion_if_changed(p, actor_stick_turn_motions[set].idle);
    }
    if (p->turn) {
        actor_apply_run_table_velocity(p);
    } else {
        p->velocity.z = 0.0f;
        p->velocity.x = 0.0f;
        p->acceleration.z = 0.0f;
        p->acceleration.x = 0.0f;
    }
    return p->turn;
}

void actor_homing_volley_enter(Actor *p)
{
    actor_stick_turn_select_motion(p, 1);
    p->models[0]->b9c = p->models[0]->ba0 = p->models[1]->b9c = p->models[1]->ba0 = 1.0f;
    p->models[0]->b94 = p->models[1]->b94 = p->models[0]->b98 = p->models[1]->b98 = 1.0f;
    actor_drain_gauge(p, 0);
    p->count = 5;
    p->tick = 0;
    p->voice_delay = 10;
    effect_start_chain_model_links(p, 15);
    effect_start_chain_model_links(p, 18);
    p->state++;
}

void actor_homing_volley_windup_tick(p) Actor *p;
{
    if (anim_channels_update_playback(p)) {
        p->state++;
        actor_stick_turn_select_motion(p, 2);
        p->tick = 1;
        return;
    }
    if (p->voice_delay > 0) {
        p->voice_delay--;
        if (p->voice_delay == 0) {
            player_voice_play(p, 32);
            player_voice_play(p, 9);
        }
    }
    actor_stick_turn_select_motion(p, 0);
    anim_apply_root_motion_delta(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
}

void actor_homing_volley_fire_tick(p) Actor *p;
{
    Vec3 v;
    int result;
    if (p->tick > 0) {
        p->tick--;
        if (p->tick == 0) {
            p->count--;
            actor_model_offset_world_point(p, 0, &v);
            if (p->count != 0)
                effect_surface_homing_shot_spawn(p, 0, 97, &v);
            else
                effect_surface_homing_shot_spawn(p, 0, 99, &v);
            effect_spawn_anchor_spin_burst(p, 0);
            if ((p->count & 1) == 0)
                effect_spawn_anchor_grow_burst(p, 0);
            player_part_side_fling_spawn(p, 0);
            player_part_side_fling_spawn(p, 1);
        }
    }
    if (p->voice_delay > 0) {
        p->voice_delay--;
        if (p->voice_delay == 0) {
            player_voice_play(p, 32);
            player_voice_play(p, 9);
        }
    }
    if (anim_channels_update_playback(p)) {
        if (p->count > 0) {
            int result = actor_landing_check(p, 0, 0);
            if (result != 0) {
                if (result == 2) {
                    actor_set_action(p, 6, 0);
                } else {
                    actor_stick_turn_select_motion(p, 2);
                    p->tick = 1;
                }
            } else {
                actor_set_animation_pair(p, p->player, 1, 29, p->player, 1, 29);
                p->tick = 1;
                p->state = 4;
            }
        } else {
            actor_stick_turn_select_motion(p, 3);
            p->state = 3;
        }
        return;
    }
    actor_stick_turn_select_motion(p, 0);
    anim_apply_root_motion_delta(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
}

void actor_homing_volley_finish_tick(p) Actor *p;
{
    if (anim_channels_update_playback(p)) {
        int result = actor_landing_check(p, 0, 0);
        if (p->turn && result) {
            if (result == 2)
                actor_set_action(p, 6, 0);
            else
                actor_set_action(p, 1, 1);
        } else {
            actor_return_to_neutral(p);
        }
        return;
    }
    anim_apply_root_motion_delta(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
}

void actor_homing_volley_air_fire_tick(p) Actor *p;
{
    Vec3 v;
    int result;
    if (p->tick > 0) {
        p->tick--;
        if (p->tick == 0) {
            p->count--;
            actor_model_offset_world_point(p, 0, &v);
            if (p->count != 0)
                effect_surface_homing_shot_spawn(p, 0, 97, &v);
            else
                effect_surface_homing_shot_spawn(p, 0, 99, &v);
            effect_spawn_anchor_spin_burst(p, 0);
            if ((p->count & 1) == 0)
                effect_spawn_anchor_grow_burst(p, 0);
            player_part_side_fling_spawn(p, 0);
            player_part_side_fling_spawn(p, 1);
        }
    }
    if (p->voice_delay > 0) {
        p->voice_delay--;
        if (p->voice_delay == 0) {
            player_voice_play(p, 32);
            player_voice_play(p, 9);
        }
    }
    if (anim_channels_update_playback(p)) {
        if (p->count > 0) {
            actor_set_animation_pair(p, p->player, 1, 29, p->player, 1, 29);
            p->tick = 1;
        } else {
            actor_set_animation_pair(p, p->player, 1, 17, p->player, 1, 17);
            p->state = 3;
            return;
        }
        return;
    }
    anim_apply_root_motion_delta(p);
    if ((result = actor_landing_check(p, 0, 0)) != 0) {
        if (result == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        p->state = 2;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    actor_integrate_fall_height(p);
}

void actor_homing_volley_dispatch(Actor *p)
{
    switch (p->state) {
    case 0:
        actor_homing_volley_enter(p);
        break;
    case 1:
        actor_homing_volley_windup_tick(p);
        break;
    case 2:
        actor_homing_volley_fire_tick(p);
        break;
    case 3:
        actor_homing_volley_finish_tick(p);
        break;
    case 4:
        actor_homing_volley_air_fire_tick(p);
        break;
    }
}
#undef Actor
#undef Model
#undef PadState
#undef TurnAnimations
/* ==== section 5: s5.c ==== */
#define Actor s5_Actor
#define Part s5_Part
#define Stk2 s5_Stk2
/* Straight-line functions with calls and guards (batch gen_av): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

void actor_phase_five_enter(int a4);


typedef struct Actor {
    char pad0[0x17];
    unsigned char state;
    char pad18[4];
    short status, flag;
    char pad20[2];
    short timer;
    char pad24[4];
    char current[0x24];
    char previous[0x0c];
    char target[0x0c];
    char pad64[0xb4];
    ModelBlend *parts[2];
} Actor;
typedef ModelBlend Part;
void actor_phase_five_enter(int a4)
{
    actor_set_animation_pair(a4, *((signed char *)(a4 + 1)), 1, 28, *((signed char *)(a4 + 1)), 1,
                             28);
    {
        ((Actor *)a4)->parts[0]->blend9c = ((Actor *)a4)->parts[0]->blenda0 =
            ((Actor *)a4)->parts[1]->blend9c = ((Actor *)a4)->parts[1]->blenda0 = 1.0f;
        ((Actor *)a4)->parts[0]->blend94 = ((Actor *)a4)->parts[1]->blend94 =
            ((Actor *)a4)->parts[0]->blend98 = ((Actor *)a4)->parts[1]->blend98 = 1.0f;
    }
    actor_drain_gauge(a4, 0);
    ((Actor *)a4)->status = 5;
    ((Actor *)a4)->flag = 0;
    ((Actor *)a4)->timer = 7;
    ((Actor *)a4)->state = 5;
}


/* from src/gen_n.c */
typedef struct {
    int w[2];
} Stk2;
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
void actor_phase_five_update(int a4);
void actor_phase_five_update(int a4)
{
    int t19;
    if ((unsigned char)anim_channels_update_playback(a4) != 0) {
        ((Actor *)a4)->state = 0x4;
        actor_set_animation_pair(a4, *((signed char *)(a4 + 1)), 1, 29, *((signed char *)(a4 + 1)),
                                 1, 29);
        ((Actor *)a4)->flag = 0x1;
        return;
    }
    if (((int)(((Actor *)a4)->timer)) > 0) {
        ((Actor *)a4)->timer = (((Actor *)a4)->timer) - 1;
        if (!(((Actor *)a4)->timer)) {
            player_voice_play(a4, 0x20);
            player_voice_play(a4, 0x9);
        }
    }
    anim_apply_root_motion_delta(a4);
    if ((t19 = actor_landing_check(a4, 0x0, 0x0)) != 0) {
        if (t19 == 2) {
            actor_set_action(a4, 0x6, 0x0);
            return;
        }
        ((Actor *)a4)->state = 0x1;
        return;
    }
    vector3_add_in_place(a4 + 0x28, a4 + 0x4C);
    vector3_add_in_place((int)&((Actor *)a4)->previous, (int)&((Actor *)a4)->target);
}
#undef Actor
#undef Part
#undef Stk2
/* ==== section 6: s6_0828.c ==== */
void actor_homing_volley_phase_dispatch(object) int object;
{
    switch (((signed char *)object)[0x17]) {
    case 0:
        actor_phase_five_enter(object);
        break;
    case 1:
        actor_homing_volley_windup_tick(object);
        break;
    case 2:
        actor_homing_volley_fire_tick(object);
        break;
    case 3:
        actor_homing_volley_finish_tick(object);
        break;
    case 4:
        actor_homing_volley_air_fire_tick(object);
        break;
    case 5:
        actor_phase_five_update(object);
        break;
    }
}
/* ==== section 7: s7_w323.c ==== */
#define ActionObject s7_ActionObject
#define Actor s7_Actor
#define AngleEntry s7_AngleEntry
#define Model s7_Model
#define ObjectFields s7_ObjectFields
#define Part s7_Part
#define SteeringActor s7_SteeringActor
#define W(a) (*(int *)(a))
#define B(a) (*(signed char *)(a))

extern char player_table_node0[];

typedef struct {
    char pad0;
    signed char index;
    char pad2[0x1e];
    short field20;
    char pad22[0x16];
    int field38;
    char pad3c[0x10];
    float field4c;
    float field50;
    float field54;
    float field58;
    float field5c;
    float field60;
    char pad64[0x37ec];
    unsigned int field3850;
} SteeringActor;
typedef CameraHeading AngleEntry;
#define player_camera_headings ((AngleEntry *)player_camera_headings)

void actor_step_target_angle(int a4, int a5)
{
    int delta;
    ((SteeringActor *)a4)->field20 = 0;
    if (actor_stick_held(a4) != 0) {
        ((SteeringActor *)a4)->field3850 =
            (unsigned short)(player_camera_headings[((SteeringActor *)a4)->index].angle +
                             actor_stick_heading(a4));
        delta = (unsigned short)(*(short *)&((SteeringActor *)a4)->field3850 -
                                 ((SteeringActor *)a4)->field38);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (delta <= -a5)
            ((SteeringActor *)a4)->field38 -= a5;
        else if (delta >= a5)
            ((SteeringActor *)a4)->field38 += a5;
        else
            ((SteeringActor *)a4)->field38 += delta / 2;
    }
}

void actor_set_heading_velocity(int a4)
{
    SteeringActor *actor = (SteeringActor *)a4;
    actor->field4c = math_cos_angle16(0x14000 - actor->field38) * 25.0f;
    actor->field54 = math_sin_angle16(0x14000 - actor->field38) * 25.0f;
    actor->field60 = 0.0f;
    actor->field58 = 0.0f;
    actor->field5c = 0.0f;
    actor->field50 = 0.0f;
}

typedef ModelBlend Part;
typedef struct Actor {
    char pad0;
    signed char player;
    char pad2[0x17 - 2];
    unsigned char state;
    unsigned char mode;
    char pad19[2];
    unsigned char substate;
    short timer;
    short cycle;
    char pad20[0x28 - 0x20];
    Vec3 position;
    int spin_angle;
    int heading;
    char pad3c[0x4c - 0x3c];
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[0x118 - 0x64];
    Part *parts[2];
    char pad120[0x135 - 0x120];
    signed char ground_sound;
    char pad136[0x168 - 0x136];
    float floor_y;
    char pad16c[0x430 - 0x16c];
    unsigned short motion_flags;
    char pad432[0x3747 - 0x432];
    signed char settle;
    char pad3748;
    signed char motion_flag;
    char pad374a[0x3790 - 0x374a];
    float ground;
    char pad3794[0x37a4 - 0x3794];
    float grounded_spin;
} Actor;

int actor_resolve_landing_height(Actor *actor)
{
    float offset;
    int hit;

    if (collision_body_lower_extent_get(actor, &offset) == 0)
        offset = 0.0f;
    actor->ground = actor->position.y + offset;
    hit = collision_regions_facing_max_top_y(actor, &actor->ground, 240, actor->heading, 0x8000);
    if (actor->position.y + offset + 5.0f > actor->ground) {
        actor->position.y = actor->ground - offset;
        goto settled;
    }
    if (hit) {
        if (actor->position.y + offset + 60.0f > actor->ground) {
            if (--actor->settle == 0) {
                actor->position.y = actor->ground - offset;
                actor->settle = 4;
            }
        }
        return 0;
    }
settled:
    actor->settle = 4;
    return 0;
}

void actor_start_landing_recovery(Actor *actor)
{
    actor->state++;
    actor->velocity.y = 0.0f;
    actor->velocity.z = 0.0f;
    actor->velocity.x = 0.0f;
    actor->acceleration.y = 0.0f;
    actor->acceleration.z = 0.0f;
    actor->acceleration.x = 0.0f;
    actor_set_animation_pair(actor, actor->player, 1, 30, actor->player, 1, 30);
    actor->parts[0]->blend9c = actor->parts[0]->blenda0 = actor->parts[1]->blend9c =
        actor->parts[1]->blenda0 = 1.0f;
    actor->parts[0]->blend94 = actor->parts[1]->blend94 = actor->parts[0]->blend98 =
        actor->parts[1]->blend98 = 1.0f;
    actor->mode = 1;
    actor->substate = 0;
    effect_spawn_counter_rotating_rings(actor, 85);
}


void actor_phase_enter_motion33(char *p)
{
    struct ObjectFields {
        char pad_0[1];
        signed char field_1;
        char pad_2[21];
        signed char field_17;
        char pad_18[4];
        short field_1c;
        char pad_1e[250];
        ModelBlend *parts[2];
        char pad_120[13865];
        signed char field_3749;
    };
    ((struct ObjectFields *)p)->field_3749 = 1;
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_drain_gauge(p, 2);
        ((struct ObjectFields *)p)->field_1c = 31;
        effect_spawn_launch_panel_sequence(p, 31);
        player_voice_play(p, 36);
        matrix_extract_origin_thunk(
            (char *)W(player_table_node0 + ((struct ObjectFields *)p)->field_1 * 0x3938) + 40,
            p + 40);
        actor_set_animation_pair(p, ((struct ObjectFields *)p)->field_1, 1, 33,
                                 ((struct ObjectFields *)p)->field_1, 1, 33);
        ((struct ObjectFields *)p)->parts[0]->blend9c =
            ((struct ObjectFields *)p)->parts[0]->blenda0 =
                ((struct ObjectFields *)p)->parts[1]->blend9c =
                    ((struct ObjectFields *)p)->parts[1]->blenda0 = 1.0f;
        ((struct ObjectFields *)p)->parts[0]->blend94 =
            ((struct ObjectFields *)p)->parts[1]->blend94 =
                ((struct ObjectFields *)p)->parts[0]->blend98 =
                    ((struct ObjectFields *)p)->parts[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        ((struct ObjectFields *)p)->field_17++;
        return;
    }
    anim_apply_root_motion_delta(p);
    return;
}

struct ActionObject {
    char pad0[0x17];
    unsigned char state;
    char pad18[4];
    short timer, counter;
    char pad20[2];
    short duration;
    char pad24[20];
    int angle;
    char pad3c[16];
    float vx, vy, vz;
    char pad58[0x3749 - 0x58];
    unsigned char flag;
};

void actor_phase_timed_angle_launch(char *object)
{
    struct ActionObject *p = (struct ActionObject *)object;
    p->flag = 1;
    anim_channels_update_playback((char *)p);
    anim_apply_root_motion_delta((char *)p);
    if (--p->timer <= 0) {
        actor_select_player_animation((char *)p, 100);
        p->vz = math_cos_angle16(p->angle) * 20.0f;
        p->vx = math_sin_angle16(p->angle) * 20.0f;
        p->vy = 0.0f;
        p->timer = 180;
        p->counter = 1;
        p->duration = 10;
        player_voice_play((char *)p, 37);
        p->state++;
    }
}


void actor_spin_bounce_flight_tick(Actor *actor)
{
    int r;
    actor->timer--;
    actor->motion_flag = 0;
    anim_channels_update_playback((char *)actor);
    vector3_add_in_place((int)&actor->position, (int)&actor->velocity);
    vector3_add_in_place((int)&actor->velocity, (int)&actor->acceleration);
    if (--actor->cycle <= 0) {
        actor->cycle = 10;
        actor_select_player_animation((char *)actor, 100);
    }
    if ((actor->timer & 1) && 100.0f > actor->position.y - actor->floor_y)
        effect_spawn_moving_scale_pair((int)actor);
    switch ((signed char)actor->substate) {
    case 16:
        actor->velocity.y = 38.699997f;
        actor->acceleration.y = -2.0f;
        actor->substate++;
        /* fall through */
    case 17:
        actor_step_target_angle((int)actor, 91);
        if (actor->spin_angle >= -8192)
            actor->spin_angle -= 182;
        if (actor->velocity.y < 0.0f && actor_landing_check((int)actor, 0, 0) != 0) {
            actor->acceleration.y = -3.0f;
            actor->velocity.y = -(actor->acceleration.y * 5.0f);
            player_env_cue_play_bank0(actor->player, actor->ground_sound);
            actor->substate++;
        }
        break;
    case 18:
        actor_step_target_angle((int)actor, 364);
        if (actor->spin_angle < 0) {
            actor->spin_angle += 546;
            if (actor->spin_angle > 0)
                actor->spin_angle = 0;
        }
        if (actor->velocity.y < 0.0f && actor_landing_check((int)actor, 0, 0) != 0) {
            if (actor->acceleration.y * 15.0f > actor->velocity.y)
                actor->velocity.y = -(actor->acceleration.y * 5.0f);
            else
                actor->velocity.y = 0.0f;
            actor->substate = 0;
            player_env_cue_play_bank0(actor->player, actor->ground_sound);
        }
        break;
    default:
        if (actor->spin_angle < 0) {
            actor->spin_angle += 546;
            if (actor->spin_angle > 0)
                actor->spin_angle = 0;
        }
        if ((r = actor_landing_check((int)actor, 0, 0)) != 0 && r == 2) {
            actor_snap_to_ground_shape((int)actor);
            actor->grounded_spin = 0.0f;
        }
        if (actor->motion_flags & 0x100)
            actor->substate = 16;
        actor_step_target_angle((int)actor, 1274);
        actor_set_heading_velocity((int)actor);
        actor_resolve_landing_height(actor);
        actor_integrate_fall_height((int)actor);
        if (actor->timer <= 0) {
            actor_set_animation_pair(actor, actor->player, 1, 31, actor->player, 1, 31);
            actor->state++;
            actor->mode = 2;
            actor->spin_angle = 0;
            actor->velocity.x = actor->velocity.y = actor->velocity.z = 0.0f;
        }
    }
}

void actor_special_move_finish_tick(Actor *p)
{
    actor_snap_floor_height_ahead((int)p);
    actor_integrate_fall_height((int)p);
    if ((unsigned char)anim_channels_update_playback((char *)p)) {
        B((char *)p + 0x375a) = 0;
        actor_return_to_neutral((int)p);
        return;
    }
    anim_apply_root_motion_delta((char *)p);
}

void actor_spin_bounce_landing_dispatch(Actor *p)
{
    switch ((signed char)p->state) {
    case 0:
        actor_start_landing_recovery(p);
        return;
    case 1:
        actor_phase_enter_motion33((char *)p);
        return;
    case 2:
        actor_phase_timed_angle_launch((char *)p);
        return;
    case 3:
        actor_spin_bounce_flight_tick(p);
        return;
    case 4:
        actor_special_move_finish_tick(p);
        return;
    }
}

void actor_spin_bounce_air_enter(Actor *actor)
{
    actor->state++;
    actor->velocity.x = actor->velocity.z = actor->velocity.y = 0.0f;
    actor->acceleration.x = actor->acceleration.z = actor->acceleration.y = 0.0f;
    actor->acceleration.y = -2.0f;
    actor_set_animation_pair(actor, actor->player, 1, 30, actor->player, 1, 30);
    actor->timer = 30;
    actor->parts[0]->blend9c = actor->parts[0]->blenda0 = actor->parts[1]->blend9c =
        actor->parts[1]->blenda0 = 1.0f;
    actor->parts[0]->blend94 = actor->parts[1]->blend94 = actor->parts[0]->blend98 =
        actor->parts[1]->blend98 = 1.0f;
    actor->mode = 1;
    actor->substate = 17;
}

void actor_spin_bounce_air_dispatch(Actor *object)
{
    switch ((signed char)object->state) {
    case 0:
        actor_spin_bounce_air_enter(object);
        return;
    case 1:
        actor_phase_enter_motion33((char *)object);
        return;
    case 2:
        actor_phase_timed_angle_launch((char *)object);
        return;
    case 3:
        actor_spin_bounce_flight_tick(object);
        return;
    case 4:
        actor_special_move_finish_tick(object);
        return;
    }
}
#undef ActionObject
#undef Actor
#undef AngleEntry
#undef B
#undef Model
#undef ObjectFields
#undef Part
#undef SteeringActor
#undef W
#undef player_camera_headings
/* ==== section 8: s8_0fe8.c ==== */
void actor_special_move_dispatch(void *object)
{
    switch (((signed char *)object)[0x375a]) {
    case 0:
        actor_homing_volley_dispatch(object);
        break;
    case 1:
        actor_beam_volley_dispatch(object);
        break;
    case 2:
        actor_spin_bounce_landing_dispatch(object);
        break;
    case 3:
        actor_homing_volley_phase_dispatch(object);
        break;
    case 4:
        actor_beam_volley_dispatch(object);
        break;
    case 5:
        actor_spin_bounce_air_dispatch(object);
        break;
    }
}
/* ==== section 9: s9_w364.c ==== */
#define Actor s9_Actor
#define Model s9_Model
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char phase, subphase, sub, mode, mode_phase;
    char pad1a[2];
    short tick, count;
    char pad20[0x118 - 0x20];
    Model *models[2];
    char pad120[0x371a - 0x120];
    signed char alt_variant;
} Actor;
void actor_pose6_command_enter(Actor *p)
{
    if (!p->sub)
        actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
    else
        actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_reset_command_index(p);
    p->phase++;
}
void actor_pose6_command_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
    anim_apply_root_motion_delta(p);
    if (!p->sub)
        actor_run_timed_commands(p, 3);
    else
        actor_run_timed_commands(p, 4);
}
void actor_pose6_command_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_pose6_command_enter(p);
    case 1:
        actor_pose6_command_tick(p);
        break;
    }
}
void actor_pose14_substate_enter(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 14, p->player, 6, 14);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->subphase++;
}
void actor_pose14_substate_wait(Actor *p)
{
    if (anim_channels_update_playback(p))
        p->phase++;
}
void actor_pose14_substate_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_pose14_substate_enter(p);
        break;
    case 1:
        actor_pose14_substate_wait(p);
        break;
    }
}
void actor_pose14_substate_noop()
{
}
void actor_twin_projectile_barrage_tick(Actor *p)
{
    Vec3 v;
    p->tick++;
    if (p->tick > 6) {
        p->tick = 0;
        p->count--;
        if (p->count <= 0)
            p->count = 5;
        actor_model_offset_world_point(p, 0, &v);
        anchored_projectile_spawn(p, 2, -1, &v, 1);
        player_part_side_fling_spawn(p, 0);
        actor_model_offset_world_point(p, 1, &v);
        anchored_projectile_spawn(p, 3, -1, &v, 2);
        player_part_side_fling_spawn(p, 1);
    }
}
void actor_run_command_table_five(Actor *p)
{
    actor_run_timed_commands(p, 5);
}
void actor_substate_three_noop()
{
}
void actor_substate_four_noop()
{
}
void actor_substate_five_noop()
{
}
void actor_pose6_mode_select_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        switch (p->sub) {
        case 0:
            if (!p->alt_variant) {
                p->mode = 0;
                actor_set_animation_pair(p, p->player, 6, 2, p->player, 6, 2);
            } else {
                p->mode = 1;
                actor_set_animation_pair(p, p->player, 6, 13, p->player, 6, 13);
            }
            break;
        case 1:
            if (!p->alt_variant) {
                p->mode = 2;
                actor_set_animation_pair(p, p->player, 6, 3, p->player, 6, 3);
            } else {
                p->mode = 1;
                actor_set_animation_pair(p, p->player, 6, 13, p->player, 6, 13);
            }
            break;
        case 2:
            p->mode = 4;
            actor_set_animation_pair(p, p->player, 6, 4, p->player, 6, 4);
            break;
        default:
            p->mode = 5;
            actor_set_animation_pair(p, p->player, 6, 5, p->player, 6, 5);
            break;
        }
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
        p->mode_phase = 0;
        p->tick = 0;
        p->count = 0;
        actor_reset_command_index(p);
    case 1:
        switch (p->mode) {
        case 0:
            actor_pose14_substate_noop(p);
            break;
        case 1:
            actor_twin_projectile_barrage_tick(p);
            break;
        case 2:
            actor_run_command_table_five(p);
            break;
        case 3:
            actor_substate_three_noop(p);
            break;
        case 4:
            actor_substate_four_noop(p);
            break;
        case 5:
            actor_substate_five_noop(p);
            break;
        }
        anim_channels_update_playback(p);
        break;
    }
}
#undef Actor
#undef Model
