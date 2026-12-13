/* @unit 0c0f5264-0c0f56cc @fill 00 -extra=a=400 */
extern int stage_gate_floor_heights[];
/* Object state handlers and effect creation. */
typedef unsigned char u8;
typedef struct {
    int word[3];
} Vec3;
#define B(p, o) (*(u8 *)((char *)(p) + (o)))
#define SB(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
extern int rand(void);
extern int stage_item_hit_flash_update(char *);
extern void stage_item_choose_chase_target(char *, int);
extern int stage_item_target_in_range(char *, float);
extern void stage_item_set_mode_choice(char *, int, int);
extern void stage_item_chase_cue_tick(char *);
extern int anim_channels_update_playback(char *);
extern void anim_apply_root_motion_delta(char *);
extern void vector3_add_in_place(char *, char *);
extern void actor_step_yaw_toward_target(void *, void *, float, int);
extern void stage_a_load_spawn_positions(void);
extern void stage_a_select_position_set(int);
extern int stage_a_spawn_round_objects(void);
extern void stage_a_place_players_shuffled(void);
extern void stage_a_start_quick_camera_turn(void);
extern int round_is_active_stage_three(void);
extern void stage_item_pool_add_kind_range(int, int);
extern void stage_item_pool_clear_slots(void);
extern void stage_item_model_spawn(char *, int);
extern void stage_item_pattern_animation(char *, int);
extern void stage_item_opening_mode_update(char *);
extern void stage_item_idle_flash_mode(char *);
extern void stage_item_chase_dispatch(char *);
extern void stage_item_pose_dispatch(char *);
extern void stage_item_hurt_animation(char *);
extern void stage_item_blink_and_shrink(char *);
extern void stage_item_idle_animate_mode(char *);
extern void stage_item_grow_in_mode(char *);
extern void object_set_mode_two(char *);
extern int collision_body_rising(char *);
extern int item_spawn_by_type(int, int, int, char *, int);
extern int item_toss_spawn_reward_table(char *, int, char *);
extern void item_spawn_random_thrown(char *, int, int);
extern void object_destroy_and_unlink(char *);
extern int model_bank_get_part_count(int, int);
extern char *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(char *, int, int);
extern int model_attach_subpart_pool_a(char *, int);
extern void stage_item_init_model_parts(char *);
extern void collision_body_config_set(char *, int, int, int, int, int, int, int);
extern void audio_send_indexed_command_pair(int, char *);
extern void smoke_puff_spawn_oriented_ring(Vec3 *, float, float, float, float, float);
extern int model_bank_bind_single_part(char *, int, int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void item_enter_state(char *, int, int);
extern int item_apply_model_and_clear_masks(char *, int);
extern void item_animation_flags_clear(char *);
extern void item_action_blink_respawn(char *);
extern void item_action_place_wait(char *, char *, int);
extern void object_action_two_noop(void);
extern int item_check_floor_drop(char *);
extern void item_attach_to_player_slot(char *);
extern void item_held_variant_dispatch(char *);
extern void item_floor_anim_kind_dispatch(char *);
extern void item_action_flash_blink(char *);
extern void actor_select_stage_animation(char *, int);
extern void vib_players_start_pattern(int);

extern void camera_all_slots_start_shake(int, int, int, int, int);

/* manual: animate a three-stage descent, shaking the model and emitting periodic effects. */
struct Float3 {
    float x, y, z;
};
typedef struct {
    signed char active;
    char pad1[39];
    struct Float3 world;
    char pad34[56];
    struct Float3 position;
} Model;
typedef struct {
    signed char active;
    char pad1[19];
    signed char phase, step, sub;
    char pad17[5];
    short stage, shake, pulse;
    char pad22[6];
    struct Float3 position;
    char pad34[24];
    struct Float3 velocity;
    char pad58[80];
    signed char visible;
    char pada9[27];
    Model *parts[2];
    char padcc[94];
    short guard;
} Gate;
#define GATE_FLOOR (stage_gate_floor_heights)
extern signed char stage_control_mode;
extern signed char stage_area;
#define GATE_WAVE stage_control_mode
#define GATE_OPEN stage_area

void matrix_extract_translation_vec3(void *, void *);
void smoke_puff_spawn_rgb_with_vel(struct Float3 *, struct Float3 *, float, float, float, float);

/* Copies the first part's world vector, then steps x by the counter minus 500,
   y by 20 and z by -50. The counter runs 0, 111, ... while it stays below 1110.
   Nothing is returned. */
void stage_gate_emit_dust_row(Gate *object)
{
    struct Float3 step;
    struct Float3 extra;
    struct Float3 origin;
    int along;
    matrix_extract_translation_vec3(&object->parts[0]->world, &origin);
    for (along = 0; along < 1110; along += 111) {
        step = origin;
        step.x += (float)along - 500.0f;
        step.y += 20.0f;
        step.z -= 50.0f;
        extra.x = 0.0f;
        extra.y = 1.0f;
        extra.z = object->velocity.z;
        smoke_puff_spawn_rgb_with_vel(&step, &extra, 0.63f, 0.58f, 0.44f, 3.0f);
    }
}

void stage_gate_descent_tick(Gate *object)
{
    Model *model;
    switch (object->phase) {
    case 0:
        object->phase++;
        object->visible = 1;
        object->position.y = 0.0f;
        object->position.x = 0.0f;
        object->position.z = 7750.0f;
        object->parts[1]->position.z = 0.0f;
        object->guard = 0;
        object->stage = 0;
        /* fall through */
    case 1:
        switch (object->step) {
        case 0:
            if (GATE_WAVE > object->stage) {
                object->step++;
                object->sub = 0;
            }
            object->parts[1]->position.z += 30.0f;
            if (!(object->parts[1]->position.z < 0.0f)) {
                object->parts[1]->position.z = 0.0f;
                object->guard = 0;
            }
            break;
        case 1:
            object->step++;
            object->shake = 120;
            object->pulse = 30;
            actor_select_stage_animation((char *)object, 1);
            object->guard = -81;
            audio_send_indexed_command_pair(72, (char *)&object->position);
            audio_send_indexed_command_pair(77, (char *)&object->position);
            vib_players_start_pattern(22);
            break;
        case 2:
            if (object->shake & 2)
                object->parts[0]->position.x += 1.5f;
            else
                object->parts[0]->position.x -= 1.5f;
            if (object->shake & 4)
                object->parts[0]->position.y += 1.5f;
            else
                object->parts[0]->position.y -= 1.5f;
            if (--object->shake <= 0) {
                object->step++;
                object->shake = 0;
                model = object->parts[0];
                model->position.x = model->position.y = 0.0f;
            }
            object->parts[1]->position.z -= 5.0f;
            if (!(object->parts[1]->position.z > -300.0f))
                object->parts[1]->position.z = -300.0f;
            object->velocity.z = -1.25f;
            object->position.z += object->velocity.z;
            if (--object->pulse <= 0) {
                object->pulse = 30;
                actor_select_stage_animation((char *)object, 1);
                object->guard = -81;
                audio_send_indexed_command_pair(72, (char *)&object->position);
                stage_gate_emit_dust_row(object);
            }
            break;
        case 3:
            object->shake++;
            if (object->shake & 2)
                object->parts[0]->position.x += 1.5f;
            else
                object->parts[0]->position.x -= 1.5f;
            if (object->shake & 4)
                object->parts[0]->position.y += 1.5f;
            else
                object->parts[0]->position.y -= 1.5f;
            object->parts[1]->position.z -= 5.0f;
            if (!(object->parts[1]->position.z > -300.0f))
                object->parts[1]->position.z = -300.0f;
            object->velocity.z = -5.0f;
            object->position.z += object->velocity.z;
            if (--object->pulse <= 0) {
                object->pulse = 30;
                actor_select_stage_animation((char *)object, 1);
                object->guard = -81;
                audio_send_indexed_command_pair(72, (char *)&object->position);
                stage_gate_emit_dust_row(object);
            }
            if (!(object->position.z > (float)GATE_FLOOR[object->stage])) {
                object->position.z = (float)GATE_FLOOR[object->stage];
                model = object->parts[0];
                model->position.x = model->position.y = 0.0f;
                audio_send_indexed_command_pair(74, (char *)&object->position);
                camera_all_slots_start_shake(2, 30, 256, 30, 0);
                object->stage++;
                if (object->stage >= 3)
                    object->step++;
                else
                    object->step = 0;
            }
            break;
        case 4:
            if (GATE_OPEN > 0) {
                object->step++;
                object->stage = 2;
            }
            break;
        default:
            if (--object->stage <= 0) {
                object->phase++;
                object->step = 0;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink((char *)object);
        break;
    }
}

/* manual: spawn a radial group of debris pieces with resource-defined count and velocities. */
void effect_spawn_radial_debris(int type, char *position);

/* manual: initialize a placed prop, dispatch its behavior, and blink it out on expiry. */
extern void stage_item_retire_dispatch(char *object);

/* manual: dispatch the object's live action and choose its weighted reward on destruction. */
void stage_item_behavior_tick(char *object);

/* manual: allocate the action object and populate its model, collision and per-instance parameters. */
char *stage_item_spawn_from_params(int type, int variant, int mode, char *parameters);

/* manual: advance a timed target-following action, then settle the object when it stops. */
void stage_item_chase_then_settle(char *object);

/* manual: drive the shared scene transition through its setup, waits and completion callbacks. */
void stage_a_intro_sequence_tick(void);

/* from src/gen_v.c */
void result_slide_pair_spawn(void);
int resource_load_asset_to_buffer_alt(int, int);
void player_resource_release_slot(int);
void player_archive_load_standard_character(int, int, int);
void player_archive_load_boss_character(int, int, int);
void player_archive_load_compact_character(int, int, int);
void anim_list_compose_model_channels(int);
void player_vertex_flag_clear(int);
int vmu_net_slot_mask(void);
extern void object_list_update_all(int);
void camera_slot_set_timer(int, int);
void camera_slot_start_shake(int, int, int, int, int, int);
void matrix_extract_translation_vec3(void *, void *);
void adxt_play_track_from_index(int);
void player_sfx_play_at(int, int, int);
void player_voice_play(int, int);
void player_voice_play_at(int, int, int);
void player_env_cue_play_bank0(int, int);
void audio_play_default_effect(int);
void audio_reset_playback_state(void);
void adxt_ramp_preset_zero_to_one(int, int);
void adxt_ramp_preset_one_to_zero(int, int);
void debug_text_draw_entry(int, int, int, int);
void debug_text_draw_list(int, int);
float collision_upper_extent(int);
int collision_body_region_fetch(int, int);
int collision_shape_push_heading_check(int, int, int, int, int);
void player_reload_form_model(int);
void actor_clear_valid_unless_subtype32(int);
int actor_launch_check_landing(int);
void actor_landing_enter_snap(int);
void actor_release_held_stones(int, int, int);
void actor_drain_gauge(int, int);
int actor_heading_to_goal_point(int);
void actor_spawn_landing_surface_effect(int);
void actor_spawn_heavy_landing_effect(int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_stick_heading(int);
int FUN_0c07ec9a(int);
int FUN_0c07ecc6(int, int, int);
void actor_set_run_velocity_from_heading(int, int);
void actor_release_held_item_flagged(int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void actor_move_cue_apply_flags(int, int, int, int);
void actor_set_mirrored_anim_pair(int, int, int, int);
int stage_select_level_tier(void);
void player_init_health_for_stage_tier(int, int);
extern void stage_slot_enqueue_pending_value(int);
int menu_input_any_bank0_or_repeat(int);
int FUN_0c10de48(int);
void shop_event_npc_set_mode(int, int);
void ui_text_box_set_message(int, ...);
int ui_text_box_get_state(void);
void ui_prompt_cursor_spawn_sfx(void);
void item_inventory_remove_one(int);
void entity_init_collision_masks(int, int);
void entity_set_mode_and_timer(int, int, int);
void smoke_puff_spawn_quad_burst(int, int, int);
void smoke_puff_spawn_rgb_with_vel(struct Float3 *, struct Float3 *, float, float, float, float);
int effect_spawn_pop_shrink(int, int);
void effect_spawn_layered_spark_models(int);
int render_spawn_colored_attachment_effect(int, int, int, int, int, int, int, int);
int render_spawn_model_attachment_effect(int, int, int, int, int, int, int, int);
void effect_spawn_attached_glow(int, int);
void effect_spawn_trail_shot(int, int);
void effect_parts_tilt_set(int, int);
void effect_side_parts_tilt_set(int, int);
void texture_set_slot_base(int);
int matrix_multiply_current(int);
int render_projection_load_matrix(void);
int material_load_all_direct(int, int);
void network_socket_event_notify(int, int, int, int);
int modem_dp_get_rate_sequence(void);
void modem_scc_close_tx_buffer(int);
int modem_scc_swap_byte(int, int);
void modem_setup_timer(int, int);
extern int modem_timer_expired(int);
void modem_dce_discard_long_frames(void);
void modem_scrap_srej_buff(void);
int modem_lest_get_max_rate(void);
int modem_lest_get_max_rx_rate(void);
void lapm_post_rej_frame(void);
int modem_lmon_step_receive_rate(int, int);
int memcpy(int, int, int);
void matrix_extract_origin_thunk(int, int);
extern void vmsfs_c_progress(int, int, int, int);
int vmsio_get_media_info(int, int);
void effect_spawn_owner_spark(int a4, int a5);
void effect_owner_position_spawn(int a4, int a5, int a6);
void effect_trail_shot_attack_state(int a4);
void syintchk_serial_putchar(int a4);
int model_header_bind_group_textures(int a4, int a5, int a6);
void player_character_archive_load(int a4, int a5);
void vmu_slot_refresh_readiness(void);
extern void selection_disconnect_notice_update(void);
extern int collision_regions_facing_max_top_y(void *, void *, int, int, int);
void actor_end_launch_form(int a4);
void actor_launch_flatten_init(int a4);
void actor_launch_blowback_bounce_tick(int a4);
int actor_move6_effect_frame_tick(int a4);
void actor_spin_attack_begin(int a4);
void actor_lunge_move_tick(int a4);
void actor_jump_fall_land_tick(int a4);
void actor_turn_burst_anim15_start(int a4);
int player_highest_collision_top(int a4, int a5, int a6);
int item_animation_type_one_complete(int a4);
void item_collision_place_ahead(int a4);
void item_timeout_place_ahead(int a4);
void effect_beam_gate_spawn(void);
void stage_item_chase_and_flash(int a4);
void shop_event_npc_enter_update(int a4);
void effect_spawn_attached_model_sequence(int a4, int a5);
void player_part_side_fling_tick(int a4);
void render_projection_set_frustum_lh(float f4, float f5, float f6, float f7, float f8, float f9);
int access_udp_icmp_unreachable(int a4, int a5, int a6);
int vmsfs_mediainfo_retry(int a4, int a5);
int modem_pacing_stage_scc_tx_buffer(int a4);
int mpdrv_check_port(int a4);
int modem_track_cadence(int a4, int a5);
void modem_rej(void);
int modem_lmon_select_higher_rate(void);
void main_reset_menu_defaults(void);
void debug_menu_cursor_update(int a4, int a5, int a6);
void actor_enter_roll_action(int a4);
int stage_spawn_slot_offset_effect(int a4, int a5);
void menu_ring_spend_items_tick(int a4);
void effect_spawn_joint_puff_emitter(int a4, int a5);
void turret_mode_destroyed_blink(int a4);
void effect_attachment_set_state(int a4, int a5, int a6);
void syintchk_serial_putchar(int a4);
int model_header_bind_group_textures(int a4, int a5, int a6);
void player_character_archive_load(int a4, int a5);
void vmu_slot_refresh_readiness(void);
extern void selection_disconnect_notice_update(void);
extern int collision_regions_facing_max_top_y(void *, void *, int, int, int);
void actor_end_launch_form(int a4);
void actor_launch_flatten_init(int a4);
void actor_launch_blowback_bounce_tick(int a4);
int actor_move6_effect_frame_tick(int a4);
void actor_spin_attack_begin(int a4);
void actor_lunge_move_tick(int a4);
void actor_jump_fall_land_tick(int a4);
void actor_turn_burst_anim15_start(int a4);
int player_highest_collision_top(int a4, int a5, int a6);
void item_collision_place_ahead(int a4);
void item_timeout_place_ahead(int a4);
void effect_beam_gate_spawn(void);

void shop_event_npc_enter_update(int a4);
void player_part_side_fling_tick(int a4);
void render_projection_set_frustum_lh(float f4, float f5, float f6, float f7, float f8, float f9);
int access_udp_icmp_unreachable(int a4, int a5, int a6);
int vmsfs_mediainfo_retry(int a4, int a5);
int modem_pacing_stage_scc_tx_buffer(int a4);
int mpdrv_check_port(int a4);
int modem_track_cadence(int a4, int a5);
void modem_rej(void);
int modem_lmon_select_higher_rate(void);
void main_reset_menu_defaults(void);
void debug_menu_cursor_update(int a4, int a5, int a6);
void actor_enter_roll_action(int a4);
int stage_spawn_slot_offset_effect(int a4, int a5);
void menu_ring_spend_items_tick(int a4);
void effect_spawn_joint_puff_emitter(int a4, int a5);
void turret_mode_destroyed_blink(int a4);
