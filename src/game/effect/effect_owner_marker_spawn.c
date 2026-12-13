/* @unit 0c1614c8-0c161578 @fill 00 -extra=a=400 */
extern char effect_tick_owner_charge_gauge[];
/* Straight-line functions with calls and guards (batch gen_aj): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

void selection_frame_update_world_scene(void);
extern void font_text_queue_append_string(float, float, float, void *);
void font_text_set_palette(int);
void font_text_set_alpha(float);
void resource_release_bank_by_id(int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
int anim_channels_update_playback(int);
void object_destroy_and_unlink(int);
char *object_create_with_initializer(int, int, int);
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
void player_sfx_play(int, int);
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
float math_sin_angle16(int);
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
int rand(void);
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

typedef struct SubFx {
    char on;
    char pad1[5];
    short life;
    char pad2[0x7C];
    float s0, s1, s2;
} SubFx;

typedef struct Fx {
    char pad0;
    char kind;
    char arg;
    char pad3;
    int cb;
    char pad4[8];
    int owner;
    char pad5[8];
    short x;
    short y;
    char pad6[0x20];
    float f0, f1, f2;
    char pad7[0x5C];
    char b0, b1;
    char pad8[2];
    short w;
    char pad9[0x16];
    SubFx *sub;
} Fx;

typedef struct Src {
    char pad[1];
    char kind;
    char pad2[0x22];
    short x;
} Src;

int effect_owner_marker_spawn(int a4, int a5)
{
    int slot;
    Fx *obj;
    SubFx *sub;

    slot = model_bank_get_part_count(0x66, (*(int *)0xC4B40D0));
    if (slot >= 0) {
        if ((obj = (Fx *)object_create_with_initializer(0x5, 0x0, slot)) != 0) {
            obj->kind = ((Src *)a4)->kind;
            obj->arg = a5;
            obj->cb = ((unsigned int)effect_tick_owner_charge_gauge);
            obj->b0 = 0;
            obj->w = 0xF;
            obj->b1 = 0x21;
            obj->f0 = obj->f1 = obj->f2 = 1.0f;
            obj->x = ((Src *)a4)->x;
            obj->y = 0;
            obj->owner = a4;
            sub = obj->sub;
            model_bank_bind_single_part((int)sub, 0x0, 0x66, (*(int *)0xC4B40D0));
            sub->on = 1;
            sub->life = 0x30;
            sub->s0 = sub->s1 = sub->s2 = 3.0f;
        }
    }
}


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
