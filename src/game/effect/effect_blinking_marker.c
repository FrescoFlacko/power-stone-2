/* @unit 0c161128-0c1612a4 @fill 00 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_actor.h"
/* Effect object handlers: a glowing part that pulses between table poses, a charge burst sized by the owner's charge, a ring
   of sparks around the owner, a fading smoke puff and its spawner, a blinking marker, a charge gauge over the owner and a
   stage-specific flash spawner. */
extern void pulse_effect_set_variant_timer(int, int, int);

#define B(a) (*(signed char *)(a))
#define UB(a) (*(unsigned char *)(a))
#define H(a) (*(short *)(a))
#define W(a) (*(unsigned int *)(a))
#define F(a) (*(float *)(a))
#define V(a) (*(Vec3 *)(a))
#define V4(a) (*(Vec4 *)(a))
#define ANG(d) (((int)((float)(d)*65536.0f / 360.0f + 0.5f)) & 0xffff)

void object_destroy_and_unlink(int);
int object_create_with_initializer(int, int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
int pulse_effect_advance_variant_timer(int, int, int, int);
void interp_vec3_linear(int, int, int, int, int, int);
void interp_float4_linear(int, int, int, int, int, int);
void vec3_transform_point_by_matrix(int, int, int);
void matrix_extract_translation_vec3(int, int);
void player_sfx_play(int, int);
void effect_spawn_scattered_frame_puff(int);
void effect_spawn_gauge_spark(int, int, int);
int effect_player_ground_marker_tick(int);
int effect_stage_player_status_update(int);
int math_atan2_angle16(float, float);
float math_cos_angle16(int);
float math_sin_angle16(int);
int rand(void);

void effect_player_particle_emitter_tick(int obj);
/* manual: part that steps between two poses of a 96-byte table entry, blinking, until the owner leaves states 5 and 7. */
/* manual: share vector and component fields in their original union layout. */
void pulse_effect_interpolate_pose(int obj, int idx);

/* manual: charge burst on the owner, its size picked from the larger of the player's two charge counters, then scaled up. */
void effect_gauge_tier_burst_tick(int obj);

/* manual: while the player charges in state 41, scatters sparks on a ring of random angle and radius around the owner. */
void effect_gauge_spark_emitter_tick(int obj);

/* manual: smoke puff that rises from its spawn point by random offsets every fifth frame, fades in, holds and fades out. */
void effect_player_particle_emitter_tick(int obj);

/* manual: spawns the smoke puff (kind 0, one part per model entry) or the single-part flash (kind 1) over the owner. */
void effect_spawn_player_particle_pair(int owner, int kind);

/* manual: marker that counts 15 frames in, then 15 frames out while sinking, its two scales cycling through four steps. */
typedef ObjectPosition PlayerAttachment;
typedef struct {
    char pad_00[0xa4];
    Vec3 *position;
} SpawnedMarker;
extern GamePlayer player_table[];
struct mv3 {
    int w[3];
};
extern struct mv3 effect_marker_unit_scale;

void effect_marker_update(int obj);
int effect_marker_spawn(int a4)
{
    int t1;
    int t2;
    signed char owner = a4;
    t1 = model_bank_get_part_count(0x8, (*(int *)0xC4B40CC));
    if ((t2 = object_create_with_initializer(0x5, 0x0, t1)) != 0) {
        model_bank_bind_object_parts(t2, 0x8, (*(int *)0xC4B40CC));
        *(unsigned char *)((t2 + 0x1)) = *(signed char *)&owner;
        *(unsigned char *)((t2 + 0xA8)) = 0x1;
        *(unsigned short *)((t2 + 0xAC)) = 0x41F;
        *(unsigned char *)((t2 + 0xA9)) = 0x21;
        *(unsigned int *)((t2 + 0x4)) = (unsigned int)effect_marker_update;
        *(unsigned int *)((t2 + 0x10)) = (unsigned int)&player_table[*(signed char *)&owner];
        *(float *)((t2 + 0xB0)) = 1.0f;
        *(unsigned int *)((t2 + 0x34)) = 0x4000;
        *(struct mv3 *)((t2 + 0x40)) = effect_marker_unit_scale;
        {
            GamePlayer *player = &player_table[*(signed char *)(t2 + 1)];
            ((SpawnedMarker *)t2)->position = &((PlayerAttachment *)player->models[0])->position;
        }
        *(float *)((t2 + 0x2C)) = 50.0f;
    }
}

typedef struct {
    char pad_00[20];
    signed char state;
    char pad_15[7];
    short timer;
    char pad_1e[34];
    float scale_x, scale_y;
    char pad_48[104];
    float opacity;
} Marker;

void effect_marker_update(int obj)
{
    switch (((Marker *)obj)->state) {
    case 0:
        if (++((Marker *)obj)->timer >= 15) {
            ++((Marker *)obj)->state;
            ((Marker *)obj)->timer = 0;
        }
        goto update_scale;
    case 1:
        if (++((Marker *)obj)->timer >= 15)
            ++((Marker *)obj)->state;
        ((Marker *)obj)->opacity -= 0.071428575f;
    update_scale:
        ((Marker *)obj)->scale_x = (float)(((Marker *)obj)->timer % 4) * 0.25f + 0.5f;
        ((Marker *)obj)->scale_y = (float)(((Marker *)obj)->timer % 4) * 0.25f + 0.5f;
        break;
    default:
        object_destroy_and_unlink(obj);
        return;
    }
}

/* manual: charge gauge over the owner: picks a frame from the owner's counter (three gauge kinds) and plays a tick on change. */
void effect_tick_owner_charge_gauge(int obj);

/* manual: on stages 1 and 6 spawns a flash on the source player's position with a stage-specific height. */
/* manual: use typed object fields at the original offsets. */
void effect_stage_player_status_spawn(int src, int sub);

/* from src/gen_aj.c */
void selection_frame_update_world_scene(void);
extern void font_text_queue_append_string(float, float, float, void *);
void font_text_set_palette(int);
void font_text_set_alpha(float);
void resource_release_bank_by_id(int);
int anim_channels_update_playback(int);
void round_record_cleared_character_unlocks(void);
int round_mode_is_seven(void);
void selection_slots_step_begin(void);
void selection_frame_advance_slots(void);
void selection_team_slots_edit(void);
void selection_team_players_place(void);
void selection_team_versus_mode_check(void);
void selection_team_rule_choice_poll(void);
void selection_team_scene_finish(void);
void vmu_slot_refresh_readiness(void);
void vec3_transform_vector_with_matrix(int, int);
void collision_body_config_set(int, int, int, int, int, int, int, int);
void player_hit_reenter_command_state(int, int);
void actor_drain_gauge(int, int);
int vec_heading_toward(int, int);
int actor_heading_to_goal_point(int);
void actor_select_stage_animation(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_landing_check(int, int, int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
int item_check_player_interaction(int, int, int);
int stage_place_player_at_corner(int, int);
void stage_entrance_place_player_at_point(int, int);
void effect_homing_shot_cluster_spawn(int, int);
int vector3_add_in_place(int, int);
int nlsnd_enqueue_command(int);
extern int network_socket_write(int, void *, int);
int runtime_sprintf(char *, const char *, ...);
void retry_timer_disarm(int);
void link_reset_peer_streams(int);
void link_clear_session_flags(int, int);
void network_chap_respond(int, int, int);
int network_chap_verify(int, int, int);
int network_pp_chap_local(int);
int network_pp_chap_remote(int);
int network_pp_channel_mark_up(int);
int stream_packet_decode_four_byte(int, int);
void network_pp_fsm_reset(int);
void network_pp_fsm_start(int);
int network_lcp_set_accm(int, int);
void channel_set_control_bit_eight(int, int);
int channel_set_format_mode(int, int);
int network_lcp_set_magic(int, int);
int channel_set_frame_limit(int, int);
int channel_set_control_bit_seven(int, int);
void network_lcp_starting(int);
void network_ppp_ready(int);
void ppp_pap_auth_peer_begin(int);
int ppp_pap_auth_with_peer_begin(int);
int net_buffer_trim_length(int, int);
int vmsfs_find_file(int, int, int);
int vmsfs_fat_fetch(int, int);
int vmsfs_dir_slot(int, int);
int kamui_pack_background_polygon(int);
void modem_blacklist_print_delay(void);
int modem_blacklist_check_number(int);
void modem_data_pump_error(int);
int modem_target_is_dp_irq_installed(void);
void modem_target_install_dp_irq(int);
void modem_bd_pointer_init(int);
void modem_message_byte_to_dte(int);
extern void modem_send_message(void *);
void modem_send_cr_lf(void);
void modem_setup_timer(int, int);
extern int modem_timer_expired(int);
void modem_link_made(void);
void modem_drop_the_link(void);
void modem_send_buffered_data(void);
void modem_scrap_srej_buff(void);
void modem_v14_initialize_tx(void);
void modem_init_dce_hdlc_tx(void);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
int gdFsGetStat(int);
extern void *malloc(int);
int memcpy(int, int, int);
int memset(int, int, int);
int strlen(int);
int syTmrDiffCount(int, int);
int syTmrGetCount(void);
void audio_send_indexed_command_pair(int, int);
void effect_spawn_owner_scale_envelope(int a4, int a5);
void effect_spawn_accelerating_spin_pulse(int a4, int a5);
void effect_spawn_owner_vertical_arc(int a4);
int effect_owner_marker_spawn(int a4, int a5);
int effect_marker_spawn(int a4);
int channel_ring_receive(int a4);
int access_mp_init(void);
void network_pp_chap_proc(int a4, int a5);
extern int network_pp_dolcp_open(void *, void *);
int gdFsWaitCompleteReq(int a4);
int gdFsMovePickup(int a4);
int syMalloc_default_calloc(int a4, int a5);
void modem_blacklist_clear_all(void);
int syMmuAddEntry(int a4, int a5, int a6);
int modem_at_dial_restricted(int a4);
void modem_reset_second_tx_queue(void);
void modem_fallback(void);
void modem_rnr(void);
int text_entry_char_width_at(int a4, int a5);
void play_time_overlay_draw(float f4);
void player_request_slots_reset(void);
void selection_team_frame_tick(void);
int effect_spawn_rising_spinner(int a4, int a5);
void actor_hover_fall_motion_tick(int a4);
void actor_spin_drop_tick(int a4);
void actor_charge_blast_tick(int a4);
void actor_command_snap_to_target_start(int a4);
int stage_shuffle_player_corners(void);
void stage_entrance_shuffle_player_points(void);
int effect_spawn_rising_pillar(int a4, int a5);
void object_init_random_position_and_raise(int a4);
int item_catalog_match_rank_mask(int a4, int a5);
void menu_sparkle_recolor_tick(int a4);
void action_orbit_shard_spawn(int a4);
int actor_create_attached_visual(int a4);
int effect_action26_pillar_column_create(int a4, int a5, int a6, int a7);
int effect_spawn_spinning_scale(int a4, int a5);
void nlsnd_stream_set_effect_params(int a4, int a5, int a6);
void network_lcp_opening(int a4);
void kamui_submit_packed_uv_triangle_packet(int a4, int a5, int a6, int a7);
void kamui_submit_packed_uv_color_triangle(int a4, int a5, int a6, int a7);
int vmsfs_check_chain(int a4, int a5);
void modem_blacklist_count_failure(void);
void modem_dp_set_idle(void);
int modem_cmi_construct(int a4);
int text_entry_apply_kana_diacritic(int a4);
void network_profile_send_details(void);
void resource_release_transient_banks(void);
void round_victory_exit_default(void);
void stage_emit_random_ground_effect(int a4);
extern void stage_pillar_drift_tick(void *);
void actor_grow_scale_keyframe_tick(int a4);
void actor_grow_transform_setup(int a4);
void actor_launch_spiral_scale_step(int a4);
void effect_spawn_owner_scale_envelope(int a4, int a5);
void effect_spawn_accelerating_spin_pulse(int a4, int a5);
void effect_spawn_owner_vertical_arc(int a4);
int effect_owner_marker_spawn(int a4, int a5);

int channel_ring_receive(int a4);
int access_mp_init(void);
void network_pp_chap_proc(int a4, int a5);
extern int network_pp_dolcp_open(void *, void *);
int gdFsWaitCompleteReq(int a4);
int gdFsMovePickup(int a4);
int syMalloc_default_calloc(int a4, int a5);
void modem_blacklist_clear_all(void);
int syMmuAddEntry(int a4, int a5, int a6);
int modem_at_dial_restricted(int a4);
void modem_reset_second_tx_queue(void);
void modem_fallback(void);
void modem_rnr(void);
int text_entry_char_width_at(int a4, int a5);
void player_request_slots_reset(void);
void selection_team_frame_tick(void);
int effect_spawn_rising_spinner(int a4, int a5);
void actor_spin_drop_tick(int a4);
void actor_charge_blast_tick(int a4);
void actor_command_snap_to_target_start(int a4);
int stage_shuffle_player_corners(void);
void stage_entrance_shuffle_player_points(void);
int effect_spawn_rising_pillar(int a4, int a5);
void object_init_random_position_and_raise(int a4);
int item_catalog_match_rank_mask(int a4, int a5);
void menu_sparkle_recolor_tick(int a4);
void action_orbit_shard_spawn(int a4);
int effect_action26_pillar_column_create(int a4, int a5, int a6, int a7);
int effect_spawn_spinning_scale(int a4, int a5);
void nlsnd_stream_set_effect_params(int a4, int a5, int a6);
void network_lcp_opening(int a4);
void kamui_submit_packed_uv_triangle_packet(int a4, int a5, int a6, int a7);
void kamui_submit_packed_uv_color_triangle(int a4, int a5, int a6, int a7);
int vmsfs_check_chain(int a4, int a5);
void modem_blacklist_count_failure(void);
void modem_dp_set_idle(void);
int modem_cmi_construct(int a4);
int text_entry_apply_kana_diacritic(int a4);
void resource_release_transient_banks(void);
void round_victory_exit_default(void);
void stage_emit_random_ground_effect(int a4);
extern void stage_pillar_drift_tick(void *);
void actor_grow_scale_keyframe_tick(int a4);
void actor_grow_transform_setup(int a4);
void actor_launch_spiral_scale_step(int a4);
