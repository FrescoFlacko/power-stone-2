/* @unit 0c145c74-0c14767c @fill 00 -extra=a=400 */
#include "ps2_effect.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
/* Straight-line functions with calls and guards (batch gen_y): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

typedef struct {
    int w[1];
} Stk1;
int ADXRNA_GetTime(int, int, int);
int text_entry_get_charset_mode(void);
void text_entry_set_charset_mode(int);
int text_entry_is_kana_mode(void);
int text_entry_is_romaji_mode(void);
void text_entry_toggle_romaji_mode(void);
void text_entry_enable_romaji_mode(void);
void menu_mode_selection_sprites_spawn(void);
void text_entry_release_sprites(void);
int network_menu_teardown_session_step(void);
void credit_counter_queue_glyph_row(int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
extern void *object_list_insert_end(int, int);
void object_destroy_and_unlink(int);
void *object_create_with_initializer(int, int, int);
void collision_body_config_set(int, int, int, int, int, int, int, int);
void actor_launch_ballistic_to_target(int, float, float, float, float);
int actor_smoke_puff_scatter(int);
int actor_landing_enter_snap(int);
int actor_select_nearest_target(int, int);
int actor_heading_to_goal_point(int);
void actor_select_stage_animation(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_landing_check(int, int, int);
void actor_release_held_item_flagged(int);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
int actor_held_item_can_continue(int);
void actor_spawn_held_attachment_effect(int, int);
int input_combo_action_type(int);
void item_enter_state(int, int, int);
void shop_scene_begin_open(void);
int menu_shop_root_object_spawn(void);
int menu_actor_set_mode(int);
int actor_set_matched_animation_pair(int, int, int, int);
float math_signed_sqrt(float);
int math_atan_angle16(float);
float math_cos_angle16(int);
float math_exp(float);
float math_log(float);
float math_sin_angle16(int);
int vector3_add_in_place(int, int);
float vector3_add(int, int, int);
float vector3_length(int);
float vector3_subtract(int, int, int);
extern int network_socket_close(int);
extern int network_socket_write(int, void *, int);
int access_debug_trace_noop(void);
int access_tcp_tcb_delete(int);
int access_tcp_output(int);
int network_initialize_main_with_trace(void);
void handshake_wait_ready(void);
int network_ppp_ini_recv_buff(void);
extern void *modem_dte_set_rx_transfer(void *);
int adxsjd_get_sample_rate(int);
int adxsjd_get_output_bit_depth(int);
int adxsjd_get_total_samples(int);
void modem_blacklist_subtract_time(Stk1, Stk1);
int modem_scc_send_int(int, int);
int maple_driver_set_mode_seven(int);
int maple_driver_set_mode_eight(int);
int shinobi_mpdrv_autoflash(int);
int kamui_is_native_buffer_desc(int);
int modem_send_dc_cr_lf(void);
int modem_message_byte_to_dte(int);
int modem_format_unsigned_radix(int, int);
int modem_cmd_resp_to_host(int);
int modem_reconfigure_dce(void);
int modem_add_node_decoder(void);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
int gdFsReopenHn(int, int, int, int);
int kmiWriteRegister(int, int);
int kmyResetRenderer(void);
int memcpy(int, int, int);
int mpdrv_debugmode(int);
int mpdrv_dreqcount(int);
int mpdrv_nopcount(int);
int mpdrv_optimize(int);
int mpdrv_speed(int);
int mpdrv_swapmode(int);
int mpdrv_timeout(int);
int syChainMasterHandler(int);
int actor_spawn_attached_model(int a4);
extern void deform_find_closer_radius_neighbors(void *);
void mode_record_entries_label_draw(void);
int actor_smoke_hold_fall_tick(int a4);
int actor_item_pose_start(int a4);
void actor_held_combo_final_hit_tick(int a4);
void actor_stomp_hop_air_tick(int a4);
void actor_dash_strike_launch_tick(int a4);
void menu_shop_scene_step(void);
void menu_spawn_horizontal_selection_panel(int a4, int a5);
void menu_spawn_vertical_selection_panel(int a4, int a5);
int access_session_initialize(void);
int channel_stop(int a4);
int gdFsDaStopG(void);
void ADXT_GetTime(int a4, int a5, int a6);
int syChainClx1Handler(int a4, int a5, int a6, int a7);
void modem_scc_tx_prio_char_buffer(int a4);
int kmyStartRender(int a4, int a5);
void text_entry_key_cycle_mode_rev(void);
void result_decoration_pulse_tick(int a4);
int collision_box_sphere_overlap(int a4, int a5);
int collision_box_volume_overlap(int a4, int a5);
extern void actor_carry_throw_followthrough(void *);
int actor_paired_grab_finish_tick(int a4);
void actor_paired_grab_anim6_pose_states(int a4);
int actor_dash_combo_try_start(int a4, int a5);
void actor_turnaround_leap_begin_tick(int a4);
int stage_spawn_object_from_desc(int a4);
int stage_particle_field_spawn(int a4);
int effect_spawn_position_variant(int a4, int a5);
int effect_debris_update(int a4);
int menu_actor_mode_six_tick(void);
void vector_write_direction_angles(int a4, int a5);
float math_ldexp(int a4, float f4);
void math_pow(float f4, float f5);
int kdSetDriverMode(int a4, int a5);
int modem_blacklist_calls_expired(void);
int modem_send_conf_to_dte(int a4, int a5, int a6);
int modem_link_made(void);
int modem_decoder_search_dictionary_tm(void);
int menu_lobby_exit_handshake_tick(void);
void player_request_update_pad_repeat(int a4);

int actor_spawn_attached_model(int a4);

extern void deform_find_closer_radius_neighbors(void *);

void mode_record_entries_label_draw(void);

int actor_item_pose_start(int a4);

void actor_held_combo_final_hit_tick(int a4);

void actor_stomp_hop_air_tick(int a4);

void actor_dash_strike_launch_tick(int a4);

void menu_shop_scene_step(void);

void menu_spawn_horizontal_selection_panel(int a4, int a5);

void menu_spawn_vertical_selection_panel(int a4, int a5);

int access_session_initialize(void);

int gdFsDaStopG(void);

void ADXT_GetTime(int a4, int a5, int a6);

int syChainClx1Handler(int a4, int a5, int a6, int a7);

void modem_scc_tx_prio_char_buffer(int a4);

int kmyStartRender(int a4, int a5);

void text_entry_key_cycle_mode_rev(void);

int collision_box_sphere_overlap(int a4, int a5);

int collision_box_volume_overlap(int a4, int a5);

extern void actor_carry_throw_followthrough(void *);

int actor_paired_grab_finish_tick(int a4);

void actor_paired_grab_anim6_pose_states(int a4);

void actor_turnaround_leap_begin_tick(int a4);

int stage_spawn_object_from_desc(int a4);

int stage_particle_field_spawn(int a4);

int effect_spawn_position_variant(int a4, int a5);

int menu_actor_mode_six_tick(void);

void vector_write_direction_angles(int a4, int a5)
{
    float u1;
    int t5;
    int t8;
    float u14;
    int t10;
    float u13;
    int t23;
    int t18;
    int t21;
    u1 = 0.000001f;
    if ((*((float *)(a5 + 0x0))) == 0.0f) {
        *((float *)(a5 + 0x0)) = u1;
    }
    t5 = 0xffff & math_atan_angle16((-(*((float *)(a5 + 0x8)))) / (*((float *)(0x0 + a5))));
    t8 = t5;
    if ((*((float *)(a5 + 0x0))) < 0.0f) {
        t8 += 0x8000;
    }
    t10 = *((int *)(a4 + 0x4));
    t8 = (unsigned short)(0x4000 + t8);
    t8 -= t10;
    t10 += t8;
    *((unsigned int *)(a4 + 0x4)) = (unsigned short)t10;
    if ((*((float *)(a5 + 0x4))) == 0.0f) {
        *((float *)(a5 + 0x4)) = u1;
    }
    u13 = *((float *)(a5 + 0x0));
    u14 = *((float *)(a5 + 0x8));
    t18 = math_atan_angle16((-math_signed_sqrt((u13 * u13) + (u14 * u14))) /
                            (*((float *)(a5 + 0x4))));
    t21 = t18;
    if ((*((float *)(a5 + 0x4))) < 0.0f) {
        t21 += 0x8000;
    }
    t21 = (unsigned short)(0x4000 + t21);
    t23 = *((int *)(a4 + 0x0));
    t21 = -t21;
    t21 -= t23;
    t23 += t21;
    *((unsigned int *)(a4 + 0x0)) = (unsigned short)t23;
    return;
}

float math_ldexp(int a4, float f4);

void math_pow(float f4, float f5);

int kdSetDriverMode(int a4, int a5);

int modem_blacklist_calls_expired(void);

int modem_decoder_search_dictionary_tm(void);

void player_request_update_pad_repeat(int a4);

/* from src/gen_s.c */
void pad_buttons_from_peripheral(int, int);
void pad_stick_direction_bits(int, int, int);
void anim_matrix_apply_channel_components(int, int, int, int);
int round_is_active_stage_four(void);
void camera_script_install(int, int);
void camera_script_update_dispatch(int);
void camera_broadcast_local_preset(int, int);
int interp_vec3_linear(int, int, int, int, int, int);
int interp_float4_linear(int, int, int, int, int, int);
void audio_play_default_positioned_effect(int, int);
int selection_scene_init_state(void);
float collision_shape_top_y(int);
int collision_body_rising(int);
int collision_regions_heading_wall_probe(int, int, int, int, float);
void actor_input_heading_tick(int);
void actor_animation_reset_phase(int);
int actor_contact_height_tick(int);
extern void actor_push_along_heading(void *, float, int);
void actor_drain_gauge(int, int);
int actor_find_tagged_opponent_b(int);
int actor_heading_to_target(int);
void actor_rise_step(int);
extern void actor_turn_toward_goal_point(void *, int);
int actor_align_position_to_pole(int, float);
int ai_target_relative_heading(int);
void ai_substate_clear(void);
int item_surface_contact_kind(int);
void item_advance_timed_launch(int);
void menu_ring_excess_digits_update(int, int);
void ui_object_apply_perspective_scale(int);
int smoke_puff_spawn_rgb_single(int, float, float, float, float);
int smoke_puff_alloc_and_init_effect(int, int, int, int, int, int);
int effect_spawn_silent_puff(int, int, int, float);
int matrix_transform_point_xyz(int, int);
int matrix_store_current(int);
extern int matrix_load_scalar_bank();
int matrix_multiply_current(int);
void matrix_set_bank_translation(int);
int matrix_load_extension_identity(void);
int vector3_normalize_in_place(int);
int nlsnd_enqueue_command(int);
int network_descriptor_index_by_handle(int);
int access_os_htonl(int);
int network_channel_get_open_slot(int);
int tcp_channel_query_status(int, int, int, int);
int tcp_request_channel_info(int, int, int, int);
void modem_scc_close_rx_buffer(int, int);
int modem_dce_record_overrun(void);
int modem_first_queue_delta(void);
int modem_second_queue_delta(void);
int text_format_is_digit(int, int);
int text_parse_format_number(int, int);
void kmytex_FBDeQueueEntry(int, int, int);
void kmytex_FBEnQueueEntry(int, int, int);
int kmytex_GetfreememEx(int, int);
int kmytex_TXalloc(int, int, int, int);
int kmytex_TXalloc2(int, int, int, int);
int pdGetPeripheral(int);
int rand(void);
int vmsfs_c_progress(int);
int vmsio_block_read(int, int, int);
void effect_spawn_attached_guard(int a4, int a5);
int effect_spawn_falling_debris_pair(int a4);
int kmyAllocateArea(int a4, int a5, int a6);
void actor_guard_pulse_begin(int a4);
void item_kind_launch_tick(int a4);
int effect_spawn_quad_part_children(int a4, int a5);
void vmu_menu_label_spawn(int a4);
int effect_spawn_spinning_drop(int a4);
void effect_orbit_spark_ring_spawn(int a4, int a5);
int effect_orbit_set_level_flash(int a4, int a5, int a6, int a7);
void actor_update_maximum_scale(int a4, int a5);
int smoke_puff_spawn_double_fixed_ring(int a4, float f4);
int effect_tick_owner_part_envelopes(int a4);
void effect_bone_shard_emitter_create(int a4);
void effect_screen_banner_zoom_spawn(int a4);
void effect_flash_scale_fade_tick(int a4, int a5, int a6, int a7);
int access_icmp_network(int a4);
int modem_scc_check_char(int a4, int a5);
void modem_scc_enqueue_rx_data(int a4, int a5, int a6);
int modem_dce_open_rx_buffer(void);
void pad_state_poll_ports(void);
extern void stage_camera_mode_preset_pan_tick(void *);
void camera_broadcast_pullback_preset(void);
void collision_primary_world_groups_add(int a4, int a5, int a6);
extern void actor_grab_neutral_drift_tick(void *);
int actor_input_heading_dispatch(int a4);
void actor_ability_backleap_begin(int a4);
void actor_guard_dash_begin(int a4);
void actor_model_phase_init(int a4);
int ai_script_wait_target_heading_gate(int a4);
void item_refresh_interaction_flags(int a4);
int item_bounce_reflect_wall_velocity(int a4);
int item_home_reset_countdown_tick(int a4);
extern void menu_ring_excess_counter_tick(void *);
void effect_spawn_ground_shockwave(int a4, int a5);
int nlsnd_send_stream_command(int a4, int a5, int a6);
int network_check_peer_slot_available(int a4, int a5);
int vmsfs_read_retry(int a4, int a5, int a6);
void kamui_fb_sort_by_address(int a4, int a5);
int text_read_numeric_field(int a4, int a5, int a6);
extern void anim_channel_compose_with_inline_base(void *, void *);
int selection_scene_main_tick(void);
void effect_spawn_attached_guard(int a4, int a5);
int effect_spawn_falling_debris_pair(int a4);
void actor_guard_pulse_begin(int a4);
void item_kind_launch_tick(int a4);
int effect_spawn_quad_part_children(int a4, int a5);
void vmu_menu_label_spawn(int a4);
int effect_spawn_spinning_drop(int a4);
void effect_orbit_spark_ring_spawn(int a4, int a5);
int effect_orbit_set_level_flash(int a4, int a5, int a6, int a7);
typedef struct {
    char pad[0x40];
    float x, y, z;
} ScaleOwner;

void actor_update_maximum_scale(int a4, int a5)
{
    struct {
        float x, y, z;
    } scale;
    float maximum;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    if (*(unsigned short *)(a4 + 0xac) & 0x10) {
        scale.x *= ((ScaleOwner *)a4)->x;
        scale.y *= ((ScaleOwner *)a4)->y;
        scale.z *= ((ScaleOwner *)a4)->z;
    }
    if (*(unsigned short *)(a5 + 0x06) & 0x10) {
        scale.x *= *(float *)(a5 + 0x84);
        scale.y *= *(float *)(a5 + 0x88);
        scale.z *= *(float *)(a5 + 0x8c);
    }
    if (scale.x > scale.y) {
        if (scale.x > scale.z)
            maximum = scale.x;
        else
            maximum = scale.z;
    } else {
        if (scale.y > scale.z)
            maximum = scale.y;
        else
            maximum = scale.z;
    }
    *(float *)(a5 + 0x24) = maximum;
    return;
}

int smoke_puff_spawn_double_fixed_ring(int a4, float f4);
void effect_bone_shard_emitter_create(int a4);
void effect_screen_banner_zoom_spawn(int a4);
int access_icmp_network(int a4);
int modem_scc_check_char(int a4, int a5);
void modem_scc_enqueue_rx_data(int a4, int a5, int a6);
int modem_dce_open_rx_buffer(void);
void pad_state_poll_ports(void);
extern void stage_camera_mode_preset_pan_tick(void *);
void camera_broadcast_pullback_preset(void);
void collision_primary_world_groups_add(int a4, int a5, int a6);
extern void actor_grab_neutral_drift_tick(void *);
int actor_input_heading_dispatch(int a4);
void actor_ability_backleap_begin(int a4);
void actor_guard_dash_begin(int a4);
int ai_script_wait_target_heading_gate(int a4);
void item_refresh_interaction_flags(int a4);
int item_bounce_reflect_wall_velocity(int a4);
int item_home_reset_countdown_tick(int a4);
void effect_spawn_ground_shockwave(int a4, int a5);
int nlsnd_send_stream_command(int a4, int a5, int a6);
int network_check_peer_slot_available(int a4, int a5);
int vmsfs_read_retry(int a4, int a5, int a6);
void kamui_fb_sort_by_address(int a4, int a5);
int text_read_numeric_field(int a4, int a5, int a6);
extern void anim_channel_compose_with_inline_base(void *, void *);
int selection_scene_main_tick(void);

typedef struct {
    float x, y, z, d;
    int id;
} Plane;
extern Plane plane_clip_planes[];
typedef ModelBankRef Resource;
extern Resource player_model_banks_b[];
extern EffectVector effect_spin_burst_zero_scale, effect_spin_burst_unit_scale;
extern ColorRgba effect_color_clear;
extern ColorRgba effect_color_white;
#define effect_color_white (*(EffectColor *)&effect_color_white) /* this unit's view */

int plane_clip_segment_endpoint(Vec3 *out, Vec3 *pa, Vec3 *pb, Plane *pl)
{
    Vec3 a, b;
    float nx, ny, nz, nd;
    float da, db, s;
    nx = pl->x;
    ny = pl->y;
    nz = pl->z;
    nd = pl->d;
    a = *pa;
    b = *pb;
    da = nx * a.x + ny * a.y + nz * a.z + nd;
    if (da < 0.0f) {
    }
    da = nx * a.x + ny * a.y + nz * a.z + nd;
    db = nx * b.x + ny * b.y + nz * b.z + nd;
    if (da > 0.0f)
        return 0;
    da = -da;
    if (da + db == 0.0f) {
        da = 1.0f;
        db = 1.0f;
    }
    s = 1.0f / (da + db);
    out->x = (da * b.x + db * a.x) * s;
    out->y = (da * b.y + db * a.y) * s;
    out->z = (da * b.z + db * a.z) * s;
    return pl->id;
}

int plane_list_clip_segment(Vec3 *out, Vec3 *in, Vec3 *b)
{
    int i, r;
    Plane *planes;
    planes = plane_clip_planes;
    r = 0;
    i = 0;
    *out = *in;
    for (; planes[i].x < 100.0f; i++)
        r |= plane_clip_segment_endpoint(out, out, b, &planes[i]);
    return r;
}

void effect_spin_scale_fade_tick(EffectObject *o)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 38 words */
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->visible = 1;
        o->flags = 15;
        o->priority = 33;
        model_bank_bind_single_part((int)o->part[0], 0, 12, player_model_banks_b[o->kind].bank);
        o->part[0]->flags = 543;
        o->part[0]->scale = effect_spin_burst_zero_scale;
        o->part[0]->color = effect_color_white;
        /* fall through */
    case 1:
        if (o->frame >= 0 && o->frame <= 10)
            interp_vec3_linear((int)&o->part[0]->scale, (int)&effect_spin_burst_unit_scale,
                               (int)&effect_spin_burst_zero_scale, o->frame, 10, 0);
        o->part[0]->angle_z += 2048;
        if (o->frame >= 10 && o->frame <= 20)
            interp_float4_linear((int)&o->part[0]->color, (int)&effect_color_clear,
                                 (int)&effect_color_white, o->frame, 20, 10);
        o->part[0]->flags |= 4096;
        actor_update_maximum_scale((int)o, (int)o->part[0]);
        if (++o->frame > 20)
            ++o->phase;
        break;
    default:
        object_destroy_and_unlink((int)o);
        break;
    }
}

extern EffectVector effect_burst_shard_scales[2];
extern long effect_burst_shard_params[7];
extern float effect_burst_shard_radii[3];
extern int effect_burst_shard_spin[];
typedef struct {
    int pad[5];
    unsigned int period;
    unsigned int fall_period;
    int count;
} BurstRate;
extern BurstRate effect_burst_emitter_rate;
extern unsigned int game_frame_counter;
extern unsigned int effect_burst_emitter_period[];
int math_atan2_angle16(float, float);
void effect_burst_shard_tick(EffectObject *);

void effect_spin_fade_spawn(signed char kind, signed char player, EffectVector *position,
                            EffectVector *rotation)
{
    EffectObject *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->player = player;
        o->kind = kind;
        o->callback = (int)effect_spin_scale_fade_tick;
        o->position = *position;
        *(EffectVector *)&o->rotation_x = *rotation;
    }
}

void effect_burst_shard_tick(EffectObject *o)
{
    EffectVector v;
    float degrees, radius, length;
    int angle;
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->visible = 1;
        o->flags = 31;
        o->scale = effect_burst_shard_scales[0];
        o->priority = 33;
        model_bank_bind_single_part((int)o->part[0], rand() % 2 + 1, 12,
                                    player_model_banks_b[o->kind].bank);
        o->part[0]->flags = 527;
        o->part[0]->scale = effect_spin_burst_zero_scale;
        o->part[0]->color = effect_color_white;
        angle = (int)((float)(rand() % (int)effect_burst_shard_params[6]) * 360.0f /
                          (float)effect_burst_shard_params[6] * 65536.0f / 360.0f +
                      0.5f) &
                65535;
        radius = effect_burst_shard_radii[0] +
                 (float)(rand() % effect_burst_shard_params[5]) * effect_burst_shard_radii[1];
        o->part[0]->position.x = math_sin_angle16(angle) * radius;
        o->part[0]->position.y = math_cos_angle16(angle) * radius;
        o->part[0]->position.z = effect_burst_shard_radii[2];
        v = o->part[0]->position;
        if (v.x == 0.0f)
            v.x = 0.000001f;
        o->part[0]->angle_z = math_atan2_angle16(v.y, v.x) & 65535;
        o->part[0]->angle_z += 49152;
        o->part[0]->angle_z &= 65535;
        length = math_signed_sqrt(v.x * v.x + v.y * v.y);
        if (length == 0.0f)
            length = 0.000001f;
        o->part[0]->angle_x = math_atan2_angle16(v.z, length) & 65535;
        /* fall through */
    case 1:
        o->part[0]->angle_z += effect_burst_shard_spin[0];
        if (o->frame >= effect_burst_shard_params[1] && o->frame <= effect_burst_shard_params[2])
            interp_vec3_linear((int)&o->scale, (int)&effect_burst_shard_scales[1],
                               (int)&effect_burst_shard_scales[0], o->frame,
                               effect_burst_shard_params[2], effect_burst_shard_params[1]);
        if (o->frame >= effect_burst_shard_params[3] && o->frame <= effect_burst_shard_params[4])
            interp_float4_linear((int)&o->part[0]->color, (int)&effect_color_clear,
                                 (int)&effect_color_white, o->frame, effect_burst_shard_params[4],
                                 effect_burst_shard_params[3]);
        o->part[0]->flags |= 4096;
        actor_update_maximum_scale((int)o, (int)o->part[0]);
        if (++o->frame > effect_burst_shard_params[0])
            ++o->phase;
        break;
    default:
        object_destroy_and_unlink((int)o);
        break;
    }
}

void effect_burst_shard_spawn(signed char player, signed char kind, EffectVector *position,
                              EffectVector *rotation)
{
    EffectObject *o;
    if ((o = object_create_with_initializer(5, 0, 16)) != 0) {
        o->player = player;
        o->kind = kind;
        o->callback = (int)effect_burst_shard_tick;
        o->position = *position;
        *(EffectVector *)&o->rotation_x = *rotation;
    }
}

void effect_burst_emitter_tick(EffectObject *o)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 31 words */
    int i, *n;
    switch (o->phase) {
    case 0:
        ++o->phase;
        if (game_frame_counter % effect_burst_emitter_rate.period == 0)
            for (i = 0, n = &effect_burst_emitter_rate.count; i < *n; i++)
                effect_burst_shard_spawn(o->player, o->kind, &o->position,
                                         (EffectVector *)&o->rotation_x);
        if (game_frame_counter % effect_burst_emitter_period[0] == 0)
            effect_spin_fade_spawn(o->kind, o->player, &o->position,
                                   (EffectVector *)&o->rotation_x);
        break;
    default:
        object_destroy_and_unlink((int)o);
        break;
    }
}

void effect_burst_spark_tick(EffectObject *o)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 3 words */
    float degrees;
    int angle;
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->visible = 1;
        o->flags = 15;
        o->priority = 33;
        model_bank_bind_single_part((int)o->part[0], rand() % 2 + 3, 11,
                                    player_model_banks_b[o->kind].bank);
        o->part[0]->flags = 575;
        o->part[0]->scale = effect_spin_burst_zero_scale;
        o->part[0]->color = effect_color_white;
        degrees = (float)(rand() % 16) * 360.0f / 16.0f;
        rand();
        o->velocity.x = math_sin_angle16((int)(degrees * 65536.0f / 360.0f + 0.5f) & 65535) * 10.0f;
        o->velocity.y = (float)(rand() % 10) + 14.0f;
        o->velocity.z = math_cos_angle16((int)(degrees * 65536.0f / 360.0f + 0.5f) & 65535) * 10.0f;
        o->acceleration.y = -1.0f;
        /* fall through */
    case 1:
        if (o->frame >= 0 && o->frame <= 1)
            interp_vec3_linear((int)&o->part[0]->scale, (int)&effect_spin_burst_unit_scale,
                               (int)&effect_spin_burst_zero_scale, o->frame, 1, 0);
        if (o->frame >= 10 && o->frame <= 20)
            interp_float4_linear((int)&o->part[0]->color, (int)&effect_color_clear,
                                 (int)&effect_color_white, o->frame, 20, 10);
        vector3_add_in_place((int)&o->position, (int)&o->velocity);
        vector3_add_in_place((int)&o->velocity, (int)&o->acceleration);
        o->part[0]->flags |= 4096;
        actor_update_maximum_scale((int)o, (int)o->part[0]);
        if (++o->frame > 20)
            ++o->phase;
        break;
    default:
        object_destroy_and_unlink((int)o);
        break;
    }
}

extern EffectVector effect_spark_flash_scales[2];
extern float effect_spark_flash_height;
extern long effect_spark_flash_timings[5];
extern EffectVector effect_spin_ring_scales[2];
extern long effect_spin_ring_timings[5];
extern int effect_spin_ring_spin_step[];
extern long effect_scatter_shard_params[11];
extern float effect_scatter_shard_speeds[9];
extern int effect_scatter_shard_counter[];
extern EffectVector effect_scatter_shard_scales[2];
extern EffectColor effect_scatter_shard_colors[4];
extern int effect_model_bank;
typedef struct {
    int pad[5];
    unsigned int flash_period;
    unsigned int spark_period;
    unsigned int shard_period;
    int shard_count;
} BurstEmitterRate;
extern BurstEmitterRate effect_spark_burst_emitter_rates[];
extern GameState game_state;
typedef struct {
    char pad[0x41c];
    float factor;
} EffectFactor;

void effect_spark_flash_tick(EffectObject *o);
void effect_spin_ring_tick(EffectObject *o);
void effect_scatter_shard_tick(EffectObject *o);

void effect_burst_spark_spawn(signed char kind, signed char player, EffectVector *position)
{
    EffectObject *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->player = player;
        o->kind = kind;
        o->callback = (int)effect_burst_spark_tick;
        o->position = *position;
    }
}

void effect_spark_flash_tick(EffectObject *o)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 9 words */
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->visible = 1;
        o->flags = 15;
        o->priority = 33;
        model_bank_bind_single_part((int)o->part[0], 2, 11, player_model_banks_b[o->kind].bank);
        o->part[0]->flags = 543;
        o->part[0]->scale = effect_spark_flash_scales[0];
        o->part[0]->position.y = effect_spark_flash_height;
        o->part[0]->color = effect_color_white;
        /* fall through */
    case 1:
        if (o->frame >= effect_spark_flash_timings[1] && o->frame <= effect_spark_flash_timings[2])
            interp_vec3_linear((int)&o->part[0]->scale, (int)&effect_spark_flash_scales[1],
                               (int)&effect_spark_flash_scales[0], o->frame,
                               effect_spark_flash_timings[2], effect_spark_flash_timings[1]);
        if (o->frame >= effect_spark_flash_timings[3] && o->frame <= effect_spark_flash_timings[4])
            interp_float4_linear((int)&o->part[0]->color, (int)&effect_color_clear,
                                 (int)&effect_color_white, o->frame, effect_spark_flash_timings[4],
                                 effect_spark_flash_timings[3]);
        o->part[0]->flags |= 4096;
        actor_update_maximum_scale((int)o, (int)o->part[0]);
        if (++o->frame > effect_spark_flash_timings[4])
            ++o->phase;
        break;
    default:
        object_destroy_and_unlink((int)o);
        break;
    }
}

void effect_spark_flash_spawn(signed char kind, signed char player, EffectVector *position)
{
    EffectObject *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->player = player;
        o->kind = kind;
        o->callback = (int)effect_spark_flash_tick;
        o->position = *position;
    }
}

void effect_spin_ring_tick(EffectObject *o)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 9 words */
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->visible = 1;
        o->flags = 15;
        o->priority = 33;
        model_bank_bind_single_part((int)o->part[0], o->timer, 11,
                                    player_model_banks_b[o->kind].bank);
        o->part[0]->flags = 543;
        o->part[0]->scale = effect_spin_ring_scales[0];
        o->part[0]->color = effect_color_white;
        o->part[0]->angle =
            (int)((float)(rand() % 8) * 360.0f / 8.0f * 65536.0f / 360.0f + 0.5f) & 65535;
        /* fall through */
    case 1:
        if (o->frame >= effect_spin_ring_timings[1] && o->frame <= effect_spin_ring_timings[2])
            interp_vec3_linear((int)&o->part[0]->scale, (int)&effect_spin_ring_scales[1],
                               (int)&effect_spin_ring_scales[0], o->frame,
                               effect_spin_ring_timings[2], effect_spin_ring_timings[1]);
        if (o->timer)
            o->part[0]->angle += effect_spin_ring_spin_step[0];
        else
            o->part[0]->angle -= effect_spin_ring_spin_step[0];
        if (o->frame >= effect_spin_ring_timings[3] && o->frame <= effect_spin_ring_timings[4])
            interp_float4_linear((int)&o->part[0]->color, (int)&effect_color_clear,
                                 (int)&effect_color_white, o->frame, effect_spin_ring_timings[4],
                                 effect_spin_ring_timings[3]);
        o->part[0]->flags |= 4096;
        actor_update_maximum_scale((int)o, (int)o->part[0]);
        if (++o->frame > effect_spin_ring_timings[0])
            ++o->phase;
        break;
    default:
        object_destroy_and_unlink((int)o);
        break;
    }
}

void effect_spin_ring_spawn(signed char kind, signed char player, EffectVector *position,
                            int direction)
{
    EffectObject *o;
    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        o->player = player;
        o->kind = kind;
        o->callback = (int)effect_spin_ring_tick;
        o->position = *position;
        o->timer = direction;
    }
}

void effect_scatter_shard_tick(EffectObject *o)
{
    EffectVector position, scale;
    EffectColor color;
    int n;
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->visible = 1;
        o->flags = 15;
        o->priority = 33;
        o->rotation_y = (int)((float)(rand() % (int)effect_scatter_shard_params[6]) * 360.0f /
                                  (float)effect_scatter_shard_params[6] * 65536.0f / 360.0f +
                              0.5f) &
                        65535;
        o->velocity.x =
            math_sin_angle16(o->rotation_y) *
            (effect_scatter_shard_speeds[0] +
             (float)(rand() % (int)effect_scatter_shard_params[7]) *
                 effect_scatter_shard_speeds[4] / (float)effect_scatter_shard_params[7]);
        n = rand() % (int)effect_scatter_shard_params[7];
        o->velocity.y =
            effect_scatter_shard_speeds[6] * (float)n / (float)effect_scatter_shard_params[7];
        o->velocity.z =
            math_cos_angle16(o->rotation_y) *
            (effect_scatter_shard_speeds[0] +
             (float)(rand() % (int)effect_scatter_shard_params[7]) *
                 effect_scatter_shard_speeds[4] / (float)effect_scatter_shard_params[7]);
        o->acceleration.x = math_sin_angle16(o->rotation_y) * effect_scatter_shard_speeds[3];
        o->acceleration.y =
            effect_scatter_shard_speeds[7] * (float)n / (float)effect_scatter_shard_params[7];
        o->acceleration.z = math_cos_angle16(o->rotation_y) * effect_scatter_shard_speeds[3];
        o->part[0]->scale = effect_scatter_shard_scales[0];
        o->part[0]->color = effect_scatter_shard_colors[0];
        o->part[1]->position = o->position;
        o->counter = effect_scatter_shard_counter[0];
        o->position.x +=
            math_sin_angle16(o->rotation_y) *
            (effect_scatter_shard_speeds[5] +
             (float)(rand() % (int)effect_scatter_shard_params[8]) *
                 effect_scatter_shard_speeds[8] / (float)effect_scatter_shard_params[8]);
        o->position.z +=
            math_cos_angle16(o->rotation_y) *
            (effect_scatter_shard_speeds[5] +
             (float)(rand() % (int)effect_scatter_shard_params[8]) *
                 effect_scatter_shard_speeds[8] / (float)effect_scatter_shard_params[8]);
        /* fall through */
    case 1:
        position = o->part[0]->position;
        scale = o->part[0]->scale;
        color = o->part[0]->color;
        model_bank_bind_single_part((int)o->part[0], o->timer, 7, effect_model_bank);
        o->part[0]->flags = 1599;
        o->part[0]->position = position;
        o->part[0]->scale = scale;
        o->part[0]->color = color;
        if (!effect_scatter_shard_params[5])
            ++o->timer;
        else if (o->frame % effect_scatter_shard_params[5] == 0)
            ++o->timer;
        if (o->frame >= effect_scatter_shard_params[1] &&
            o->frame <= effect_scatter_shard_params[2])
            interp_vec3_linear((int)&o->part[0]->scale, (int)&effect_scatter_shard_scales[1],
                               (int)&effect_scatter_shard_scales[0], o->frame,
                               effect_scatter_shard_params[2], effect_scatter_shard_params[1]);
        if (o->frame >= effect_scatter_shard_params[9] &&
            o->frame <= effect_scatter_shard_params[10])
            interp_float4_linear((int)&o->part[0]->color, (int)&effect_scatter_shard_colors[1],
                                 (int)&effect_scatter_shard_colors[0], o->frame,
                                 effect_scatter_shard_params[10], effect_scatter_shard_params[9]);
        if (o->frame >= effect_scatter_shard_params[3] &&
            o->frame <= effect_scatter_shard_params[4])
            interp_float4_linear((int)&o->part[0]->color, (int)&effect_scatter_shard_colors[3],
                                 (int)&effect_scatter_shard_colors[2], o->frame,
                                 effect_scatter_shard_params[4], effect_scatter_shard_params[3]);
        vector3_add_in_place((int)&o->position, (int)&o->velocity);
        vector3_add_in_place((int)&o->velocity, (int)&o->acceleration);
        ++o->frame;
        o->part[0]->flags |= 4096;
        actor_update_maximum_scale((int)o, (int)o->part[0]);
        if (o->timer > 9) {
            ++o->phase;
            o->visible = 0;
        }
        break;
    default:
        object_destroy_and_unlink((int)o);
        break;
    }
}

void effect_scatter_shard_spawn(signed char player, EffectVector *position)
{
    EffectObject *o;
    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        o->player = player;
        o->callback = (int)effect_scatter_shard_tick;
        o->position = *position;
    }
}

void effect_spark_burst_emitter_tick(EffectObject *o)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 8 words */
    int i, *n;
    BurstEmitterRate *rate;
    switch (o->phase) {
    case 0:
        ++o->phase;
        model_bank_bind_single_part((int)o->part[0], 2, 11, player_model_banks_b[o->kind].bank);
        o->visible = 1;
        o->flags = 15;
        o->priority = 33;
        o->part[0]->flags = 543;
        /* fall through */
    case 1:
        if (game_state.frame % effect_spark_burst_emitter_rates[0].flash_period == 0)
            effect_spark_flash_spawn(o->kind, o->player, &o->position);
        if (game_state.frame % effect_spark_burst_emitter_rates[0].flash_period == 0)
            effect_spin_ring_spawn(o->kind, o->player, &o->position, o->frame & 1);
        if (game_state.frame % effect_spark_burst_emitter_rates[0].spark_period == 0)
            effect_burst_spark_spawn(o->kind, o->player, &o->position);
        rate = effect_spark_burst_emitter_rates;
        if (game_state.frame % rate->shard_period == 0)
            for (i = 0, n = &rate->shard_count; i < *n; i++)
                effect_scatter_shard_spawn(o->player, &o->position);
        break;
    default:
        break;
    }
    object_destroy_and_unlink((int)o);
}

void effect_spark_burst_emitter_spawn(signed char kind, signed char player, EffectVector *position,
                                      float factor)
{
    EffectObject *o;
    float *f;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->player = player;
        o->kind = kind;
        o->callback = (int)effect_spark_burst_emitter_tick;
        o->position = *position;
        f = &((EffectFactor *)o)->factor;
        *f = factor;
    }
}

typedef EffectVector LinkVector;
typedef ModelPart LinkedPart;
typedef struct {
    char pad0[0xd0];
    LinkedPart *part;
} LinkedOwner;
typedef struct {
    signed char tag, player, member;
    char pad3;
    void (*update)();
    char pad8[8];
    LinkedOwner *owner;
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    LinkVector position;
    char pad34[12];
    LinkVector scale;
    char pad4c[0xac - 0x4c];
    short flags;
    char padAE[0x41c - 0xae];
    float factor;
} LinkEffect;

extern LinkVector effect_linked_scale_base;
extern LinkVector effect_hand_point_offset[];
extern PlayerMatrixColumn player_table_hand_matrix[];

extern int vec3_transform_point_by_matrix(LinkVector *, LinkVector *, void *);
extern void actor_select_player_animation(LinkEffect *, int);

void effect_linked_scale_follow_tick(LinkEffect *effect)
{
    float *factor = &effect->factor;
    switch (effect->phase) {
        LinkVector position;
    case 0:
        ++effect->phase;
        effect->flags = 31;
        effect->scale = effect_linked_scale_base;
        effect->scale.x *= *factor;
        effect->scale.y *= *factor;
        effect->scale.z *= *factor;
    case 1:
        position = effect_hand_point_offset[0];
        vec3_transform_point_by_matrix(&position, &position,
                                       &player_table_hand_matrix[effect->player]);
        interp_vec3_linear((int)&effect->position, (int)&effect->owner->part->scale, (int)&position,
                           effect->timer, 16, 0);
        if (30 < (++effect->timer))
            effect->phase = 99;
        break;
    case 99:
        object_destroy_and_unlink((int)effect);
        break;
    }
}

LinkEffect *effect_linked_scale_follow_spawn(signed char player, signed char variant, char *parent,
                                             float scale)
{
    LinkEffect *effect;
    char *link;
    float *factor;
    if ((effect = object_create_with_initializer(1, 0, 1)) != 0) {
        effect->player = variant;
        effect->member = player;
        effect->update = (void (*)())effect_linked_scale_follow_tick;
        effect->owner = (LinkedOwner *)parent;
        factor = &effect->factor;
        *factor = scale;
        link = ((char *)effect->owner) + 0x41c;
        actor_select_player_animation(effect, *((int *)(link + 4)));
        collision_body_config_set((int)effect, 1, *((int *)(link + 8)), 0, 256,
                                  ~(1 << effect->member), 0, 0);
        return effect;
    }
    return 0;
}

typedef struct {
    char pad0[0x9a0];
    char hand[0x3938 - 0x9a0];
} BeamPlayer;
extern GamePlayer player_table[];
#define player_table ((BeamPlayer *)player_table) /* this unit's view */
extern signed char boss_player_index;
extern void player_voice_play(BeamPlayer *, int);
extern float math_trunc(float);

/* Six-phase beam: follow the hand, clip the beam against the planes, grow, retract, then retire. */
void effect_hand_beam_tick(EffectObject *o)
{
    EffectVector v;
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes), as in effect_spark_burst_emitter_tick */
    float *factor = &((EffectFactor *)o)->factor;
    int hit;
    float length;
    v = effect_hand_point_offset[0];
    vec3_transform_point_by_matrix(&v, &v, player_table[o->kind].hand);
    o->position = v;
    if (o->phase <= 2)
        interp_vec3_linear((int)&o->part[3]->position, (int)&o->part[2]->position,
                           (int)&o->part[2]->scale, o->frame, 60, 0);
    else
        o->part[3]->position = o->part[2]->position;
    if (!(hit = plane_list_clip_segment((Vec3 *)&o->part[3]->scale, (Vec3 *)&o->part[3]->position,
                                        (Vec3 *)&o->position)))
        o->part[3]->scale = o->part[3]->position;
    o->part[3]->scale.y = 0.0f;
    vector3_subtract((int)&v, (int)&o->part[3]->scale, (int)&v);
    vector_write_direction_angles((int)&o->rotation_x, (int)&v);
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->visible = 1;
        o->flags = 15;
        o->scale = effect_spin_burst_unit_scale;
        o->priority = 33;
        model_bank_bind_single_part((int)o->part[0], 3, 10, player_model_banks_b[o->kind].bank);
        o->part[0]->active = 0;
        o->part[0]->flags = 31;
        o->part[0]->scale = effect_hand_point_offset[3];
        o->part[0]->scale.x *= *factor;
        o->part[0]->scale.y *= *factor;
        player_voice_play(&player_table[boss_player_index], 37);
        /* fall through */
    case 1:
        ++o->phase;
        o->part[0]->active = 1;
        break;
    case 2:
        o->part[0]->angle_z += 6144;
        vector3_subtract((int)&v, (int)&o->part[3]->scale, (int)&o->position);
        length = vector3_length((int)&v) / 4000.0f;
        o->part[0]->scale.z = length;
        if (o->frame % 8 == 0)
            effect_linked_scale_follow_spawn(o->player, o->kind, (char *)o, *factor);
        if (hit & 1)
            effect_spark_burst_emitter_spawn(o->kind, o->player, &o->part[3]->scale, *factor);
        else if (hit & 2)
            effect_spark_burst_emitter_spawn(o->kind, o->player, &o->part[3]->scale, *factor);
        o->part[0]->flags |= 0x1000;
        actor_update_maximum_scale((int)o, (int)o->part[0]);
        if (++o->frame > 60) {
            ++o->phase;
            o->frame = math_trunc(o->part[0]->scale.z / 0.08f);
        }
        break;
    case 3:
        if (--o->frame >= 0) {
            o->part[0]->scale.z -= 0.08f;
            o->part[0]->position.z += 320.0f;
        } else {
            ++o->phase;
            o->frame = 0;
            o->visible = 0;
            player_voice_play(&player_table[boss_player_index], 38);
        }
        o->part[0]->flags |= 0x1000;
        actor_update_maximum_scale((int)o, (int)o->part[0]);
        break;
    case 4:
        if (++o->frame > 40)
            o->phase = o->phase + 1;
        break;
    case 5:
        object_destroy_and_unlink((int)o);
        break;
    }
}
