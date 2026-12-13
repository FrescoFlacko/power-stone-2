/* @unit 0c14c008-0c14c1b4 @fill 00 */
#include "ps2_math.h"
extern char effect_ring_grow_fade_collision_config[];
/* Straight-line functions with calls and guards (batch gen_af): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */

int ADX_DecodeMonoFloat(int, int, int, int, int, int);
extern int ADX_DecodeSteFloat(void *, int, void *, void *, void *, void *, int, int);
void net_session_reset_player_slots(void);
void net_session_round_substate_tick(void);
int model_header_release_group_textures(int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int model_bank_bind_part_origin(int, int, int, int);
int anim_channels_update_playback(int);
void anim_apply_root_motion_delta(int);
void player_vertex_records_reset(int);
void stage_light_fog_apply_scene_mode(int, int);
void camera_light_update_intensities(void);
int object_create_with_initializer(int, int, int);
int round_mode_is_seven(void);
void ranking_scene_tick(void);
int effect_spawn_rising_spinner(int, int);
void overlay_fade_sprite_spawn(void);
int scene_timed_graphic_spawn(void);
int scene_spawn_fading_graphic(void);
void scene_spawn_route_motion_sprites(void);
void scene_spawn_route_growth_sprites(void);
void ui_vmu_spawn_summary_sprite(void);
void camera_slots_update_all(void);
void player_voice_play(int, int);
int mode_menu_find_pad_pressed(int);
void collision_body_config_copy(int, int);
void player_clear_timer_entries(int);
void player_palette_apply(int);
void actor_grow_scale_keyframe_tick(int);
void actor_landing_enter_snap(int);
void vib_players_tick_timers(void);
int actor_heading_to_goal_point(int);
void actor_spawn_landing_surface_effect(int);
void actor_select_player_animation(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_landing_check(int, int, int);
void actor_apply_uniform_model_scale(int, float);
void actor_set_action(int, int, int);
void actor_return_to_neutral(int);
void player_init_health_for_stage_tier(int, int);
void ai_substate_clear(void);
int item_apply_model_and_clear_masks(int, int);
void item_enter_state(int, int, int);
int actor_kind_column_lookup(int, int);
void stage_store_world_position(int);
void stage_swing_step_angle(int, int, int);
void selection_scene_frame_tick(void);
void scene_goto_state3(int);
void ui_text_box_set_message(int, ...);
int ui_text_box_get_state(void);
void ui_prompt_cursor_spawn_sfx(void);
extern void effect_spawn_targeting_orb(void *, void *, void *, void *, int);
float math_signed_sqrt(float);
float math_cos_angle16(int);
float math_sin_angle16(int);
void matrix_load_extension_identity(void);
int vector3_add_in_place(int, int);
int nlsnd_send_stream_command(int, int, int);
void render_draw_line_list0_second(int, int, int);
void render_set_line_width(float);
int access_os_htons(int);
int access_tcp_default_mss(void);
void retry_timer_disarm(int);
int stream_packet_decode_four_byte(int, int);
void ppp_pap_auth_done(int, int);
int ppp_pap_handle_auth_request(int, int, int);
int ppp_pap_read_reply_message(int, int, int);
int net_buffer_trim_length(int, int);
void pd_peripheral_reset_state(int);
int kamui_mem_copy(int, int, int);
int vmsfs_find_file(int, int, int);
int vmsfs_load_caches(int);
int vmsfs_check_name(void);
int kamui_dispatch_event_callback(int);
int kamui_is_native_buffer_address(int);
extern void modem_dp_init_data_pump(void);
void modem_dp_off_hook(void);
void modem_li_set_hook(void);
void modem_li_set_rj11(void);
int kamui_is_native_buffer_desc(int);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
void adxpd_error(void);
int buIsFormat(int);
int kdGetDeviceInfo(int);
int kdInitSystem(int, int);
int kmyGetRenderPacket(int, int);
int kmyiInitializeNativeBuffer(int, int, int, int);
int memset(int, int, int);
int rand(void);
extern void vmsfs_c_progress(int, int, int, int);
int vmsfs_unmount(int);
int vmsio_ismount(int);
int vmsio_isready(int);
int player_flash_tracker_create(int a4);
void effect_drift_spawn(int a4, int a5);
void pdInitPeripheral(int a4, int a5, int a6);
int kmSetPaletteBank(int a4, int a5, int a6);
void modem_init_on_line(void);
void net_session_active_dispatch(void);
void stage_spawn_pillar_drifters(void);
void audio_tick_sound_fades(void);
void collision_world_entries_insert_sorted(int a4, int a5, int a6, float f4);
void actor_launch_stagger_tick(int a4);
void actor_paired_scale_action_init(int a4);
void effect_phase_tick_scale_advance(int a4);
void ai_script_step_wait_timer(int a4);
void stage_item_placement_countdown(int a4, int a5, int a6, int a7);
void stage_actor_d7104_hidden_placement(int a4, int a5, int a6);
void stage_actor_d7950_hidden_placement(int a4, int a5, int a6);
void stage_actor_daa94_hidden_placement(int a4, int a5, int a6);
void scene_message31_then_state3(int a4);
int effect_spawn_part_anchor_pair(int a4, int a5);
int effect_spawn_four_rotated_models(int a4, int a5);
int effect_ring_grow_fade_spawn(int a4);
void effect_spawn_raised_owner_marker(int a4);
void effect_spawn_status_aura(int a4);
void collision_debug_draw_floor_grid(void);
int kmyRegisterNativeBuffer(int a4, int a5, int a6, int a7, int a8);
int kmiFLWCTRLCheckVBufOverflow(int a4, int a5, int a6, int a7);
int kamui_adjust_render_buffer_end(int a4, int a5, int a6);
int model_get_pose_joint_matrix(int a4, int a5, int a6, int a7);
void player_resource_release_slot(int a4);
void stage_spawn_projection_parts(void);
void stage_spawn_opening_effects(void);
int collision_body_region_add_other(int a4, int a5, int a6);
void player_reset_round_state(int a4);
void actor_grow_spiral_scale_tick(int a4);
void actor_air_combo_fall_tick(int a4);
void actor_hand_carried_attach(int a4);
void actor_spinning_hop_enter_alt(int a4);
void actor_spawn_limb_gesture_effects(int a4, int a5);
int player_nearest_opponent_distance(int a4);
void item_apply_pickup_timing(int a4, int a5);
extern int item_spawn_roll_mode1_kind(void);
void stage_swing_tick_alternation(int a4);
int effect_spawn_impact_ring_burst(int a4);
int access_tcp_parse_options(int a4, int a5, int a6, int a7);
void ppp_pap_input(int a4, int a5);
void syMalloc_default_free(int a4);
int vmsfs_mount2(int a4);
int vmsfs_fgetsize(int a4, int a5);
int modem_ties_read_command_argument(int a4, int a5);
void ADXPD_ExecHndl(int a4);

void effect_drift_spawn(int a4, int a5);

void pdInitPeripheral(int a4, int a5, int a6);

int kmSetPaletteBank(int a4, int a5, int a6);

void modem_init_on_line(void);

void net_session_active_dispatch(void);

void stage_spawn_pillar_drifters(void);

void audio_tick_sound_fades(void);

void collision_world_entries_insert_sorted(int a4, int a5, int a6, float f4);

void actor_launch_stagger_tick(int a4);

void actor_paired_scale_action_init(int a4);

void effect_phase_tick_scale_advance(int a4);

void ai_script_step_wait_timer(int a4);

void stage_item_placement_countdown(int a4, int a5, int a6, int a7);

void stage_actor_d7104_hidden_placement(int a4, int a5, int a6);

void stage_actor_d7950_hidden_placement(int a4, int a5, int a6);

void stage_actor_daa94_hidden_placement(int a4, int a5, int a6);

void scene_message31_then_state3(int a4);

int effect_spawn_part_anchor_pair(int a4, int a5);

int effect_spawn_four_rotated_models(int a4, int a5);

void effect_ring_grow_fade_update(int obj);
typedef struct {
    int value;
    int unused;
} Entry;
extern Entry player_model_banks_b[];

typedef struct Effect {
    char pad00;
    signed char player, kind;
    char pad03;
    void (*update)(int);
    char pad08[8];
    int owner;
    signed char state, phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    float x, y, z;
    char pad34[12];
    float sx, sy, sz;
    char pad4c[92];
    signed char active, style;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha;
    char padb4[16];
    int part;
    char padc8[98];
    unsigned short mask;
} Effect;

int effect_ring_grow_fade_spawn(int a4)
{
    int t0;
    if ((t0 = object_create_with_initializer(1, 0, 1)) != 0) {
        model_bank_bind_single_part(((Effect *)t0)->part, 1, 9,
                                    player_model_banks_b[((Effect *)a4)->player].value);
        ((Effect *)t0)->player = ((Effect *)a4)->player;
        ((Effect *)t0)->kind = 13;
        ((Effect *)t0)->flags = 31;
        ((Effect *)t0)->style = 33;
        ((Effect *)t0)->owner = a4;
        ((Effect *)t0)->update = effect_ring_grow_fade_update;
        ((Effect *)t0)->sx = ((Effect *)t0)->sy = ((Effect *)t0)->sz = 0.0f;
        ((Effect *)t0)->x = ((Effect *)a4)->x;
        ((Effect *)t0)->y = 800.0f;
        ((Effect *)t0)->z = ((Effect *)a4)->z + -10.0f;
        actor_select_player_animation(t0, 6);
        collision_body_config_copy(t0, ((unsigned int)effect_ring_grow_fade_collision_config));
        {
            unsigned short *mask = &((Effect *)t0)->mask;
            *mask = *mask & ~(1 << ((Effect *)t0)->player);
        }
    }
}

void effect_spawn_raised_owner_marker(int a4);

void effect_spawn_status_aura(int a4);

void collision_debug_draw_floor_grid(void);

int kmyRegisterNativeBuffer(int a4, int a5, int a6, int a7, int a8);

int kmiFLWCTRLCheckVBufOverflow(int a4, int a5, int a6, int a7);

int kamui_adjust_render_buffer_end(int a4, int a5, int a6);

int model_get_pose_joint_matrix(int a4, int a5, int a6, int a7);

void player_resource_release_slot(int a4);

void stage_spawn_projection_parts(void);

void stage_spawn_opening_effects(void);

int collision_body_region_add_other(int a4, int a5, int a6);

void player_reset_round_state(int a4);

void actor_grow_spiral_scale_tick(int a4);

void actor_air_combo_fall_tick(int a4);

void actor_hand_carried_attach(int a4);

void actor_spinning_hop_enter_alt(int a4);

int player_nearest_opponent_distance(int a4);

void item_apply_pickup_timing(int a4, int a5);

extern int item_spawn_roll_mode1_kind(void);

int effect_spawn_impact_ring_burst(int a4);

void ppp_pap_input(int a4, int a5);

void syMalloc_default_free(int a4);

int vmsfs_mount2(int a4);

int vmsfs_fgetsize(int a4, int a5);

int modem_ties_read_command_argument(int a4, int a5);

/* from src/game_c14b84a.c */
#define B(a) (*(signed char *)(a))
#define H(a) (*(short *)(a))
#define W(a) (*(unsigned int *)(a))
#define F(a) (*(float *)(a))
#define V(a) (*(Vec3 *)(a))
void object_destroy_and_unlink(int);
void vec3_transform_vector_with_matrix(int, int);
void matrix_extract_translation_vec3(int, int);
void vec3_transform_point_with_matrix(int, int);
void vec3_scale_components(int, float, float, float);
int math_atan2_angle16(float, float);
void vector3_add(int, int, int);
void vector3_subtract(int, int, int);
float vector3_length(int);
float vector3_normalize_and_get_length(int);
void effect_spawn_falling_debris_pair(int);
void effect_spawn_scatter_particle(int);
void effect_spawn_random_drifter(int, int);
void effect_spawn_spinning_attachment(int, int, int, int, int);
void effect_orb_set_part_frame(int, int, int, int);
void collision_body_config_set(int, int, int, int, int, int, int, int);
void effect_spawn_orb_impact_burst(int);
void effect_orb_travel_tick(int obj);
void effect_tick_orb_impact_burst(int obj);
void effect_tick_target_segment_sequence(int obj);
void effect_part_attached_facing_tick(int obj);
void effect_rising_flame_column_update(int obj);
void effect_ring_grow_fade_update(int obj)
{
    Effect *e = (Effect *)obj;
    switch (e->state) {
    case 0:
        e->active = 1;
        e->timer = 20;
        e->phase = 0;
        ++e->state;
    case 1:
        switch (e->phase) {
        case 0:
            effect_spawn_falling_debris_pair((int)e);
            e->sy = e->sz = (e->sx += 0.1f);
            if (--e->timer <= 0) {
                e->timer = 20;
                e->flags |= 0x400;
                e->alpha = 1.0f;
                e->mask = 0;
                ++e->phase;
            }
            break;
        case 1:
            e->sx += 0.025f;
            e->sz = e->sx;
            e->sy -= 0.05f;
            e->alpha -= 0.05f;
            if (--e->timer <= 0)
                object_destroy_and_unlink((int)e);
            break;
        }
        break;
    }
}

void effect_orb_travel_tick(int obj);
