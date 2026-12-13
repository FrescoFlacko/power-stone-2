/* @unit 0c14a314-0c14a4c0 @fill EE:00 */
#include "ps2_math.h"
/* Straight-line functions with calls and guards (batch gen_ai): generated from the code and checked by tests. Calls are
   to the game or library function at the address, with the arguments in r4-r7 and fr4-fr11 as set. */
int text_entry_get_charset_mode(void);
int text_entry_is_kana_mode(void);
int text_entry_is_romaji_mode(void);
int menu_sprite_spawn_with_callback(int, int);
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
int model_bank_bind_single_part(int, int, int, int);
int anim_channels_update_playback(int);
void stage_light_set_slot_distance(int, float);
int stage_light_configure_slot(int, int, int, int, float);
int object_create_with_initializer(int, int, int);
void player_sfx_play(int, int);
void player_voice_play(int, int);
void collision_body_config_set(int, int, int, int, int, int, int, int);
int collision_body_rising(int);
int collision_regions_heading_wall_probe(int, int, int, int, float);
void actor_item_grab_begin(int);
float actor_target_actor_band_distance(int, int, int);
void actor_drain_gauge(int, int);
int vec_heading_toward(int, int);
int actor_heading_to_goal_point(int);
void actor_select_player_animation(int, int);
void actor_set_animation_pair(int, int, int, int, int, int, int);
int actor_stick_heading(int);
void actor_apply_uniform_model_scale(int, float);
void actor_return_to_neutral(int);
void item_apply_type_scale(int);
int item_not_held_by_owner(int);
int item_apply_model_and_clear_masks(int, int);
void item_enter_state(int, int, int);
int item_check_player_interaction(int, int, int);
void item_update_owner_attachment(int);
int item_check_floor_drop(int);
void item_turn_toward_camera(int);
int shop_scene_menu_object_spawn(void);
void shop_mode_enter_five(void);
void effect_spawn_mirrored_anchor_models(int, int);
void object_set_mode_timer(int, int, int);
int smoke_puff_alloc_and_init_effect(int, int, int, int, int, int);
void texture_slot_free(int);
extern void matrix_copy_or_load(void *, void *);
int matrix_store_current(int);
void matrix_load_scalar_bank(int);
int vector3_add_in_place(int, int);
float vector3_add(int, int, int);
float vector3_point_distance(int, int);
float vector3_cross_product(int, int, int);
extern float vector3_normalize_and_get_length(void *);
void render_light_set_direction_vector(int);
int nlsnd_g2_write_u32(int, int);
int nlsnd_g2_copy_words(int, int, int);
int nlsnd_enqueue_command(int);
int access_debug_trace_noop(void);
int network_ppp_serial_status(int);
int channel_check_open(int);
void network_pp_chap_init(int);
void network_pp_lcp_init(int);
void ppp_pap_init(int);
void network_pp_ipcp_init(int);
void modem_write_dp_ram(int, int, int);
int modem_dp_get_tx_bit_rate(void);
extern int modem_dp_get_rx_bit_rate(void);
int modem_target_is_dp_irq_installed(void);
void modem_target_install_dp_irq(int);
int maple_decide_presence(int);
int maple_read_response(int, int);
int maple_read_device_info(int, int, int);
int maple_clear_device_info(int);
int mpdrv_swaplong(int, int);
void modem_v14_initialize_rx(void);
void modem_init_dce_hdlc_rx(void);
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);
int gdFsReopenHn(int, int, int, int);
int kmFreeTexture(int);
int memset(int, int, int);
int rand(void);
int gdFsDaGetInfoG(int a4);
void modem_dp_enter_remote_digital_loop(void);
void menu_mode_selection_sprites_spawn(void);
int deform_extract_flagged_model_vertices(int a4, int a5, int a6);
void actor_hop_fall_tick(int a4);
int actor_can_start_owned_item_action(int a4);
void actor_grow_sequence_variant_begin(int a4);
void actor_turn_projectile_start(int a4);
void actor_dash_face_target_begin(int a4);
void actor_plunge_strike_begin(int a4);
void actor_guard_pulse_turn_begin(int a4);
void actor_anim49_pose_states(int a4);
int item_check_state8_team_mask(int a4, int a5);
void stage_spawn_thrown_debris(int a4, int a5);
void item_wobble_roll_tick(int a4);
void stage_item_blink_and_shrink(int a4);
void shop_scene_stage_four_handler(void);
void effect_action26_homing_missile_spawn(int a4, int a5, int a6, int a7);
int actor_dual_model_effect_spawn(int a4, int a5);
void smoke_puff_spawn_single_sized(int a4, int a5, float f4);
void smoke_puff_spawn_quad_burst(int a4, int a5, int a6);
extern void smoke_puff_spawn_rgb_delayed(void *, float, float, float, float, int);
int effect_spawn_model_frame_cycle(int a4, int a5, int a6, float f4);
extern void matrix_set_upper3x3_cofactors(void *);
int nlsnd_send_track_command(int a4, int a5, int a6, int a7);
void sound_stream_set_channel_header(int a4, int a5);
void render_texture_slot_release(int a4);
int network_ppp_session_init(void);
void kmyiSetScreenSize(int a4);
int maple_update_root(int a4, int a5, int a6, int a7);
void modem_reset_first_tx_queue(void);
int vmu_ready_save_capacity_mask(void);
void stage_light_apply_stage_preset(void);
int menu_spawn_upper_status_label(void);
int menu_spawn_lower_status_label(void);
void actor_grab_frame_cue_counter(int a4);
int actor_try_acquire_link_target(int a4);
int actor_select_nearest_opponent(int a4, int a5);
void actor_setup_target_snap(int a4);
void actor_variant_setup_models_motion(int a4);
void actor_spin_bounce_air_enter(int a4);
int item_attach_to_player_slot(int a4);
extern void item_bounce_select_player_target(void *, int);
void glow_anchor_marker_spawn(int a4);
void stage_anchored_model_spawn(int a4);
void effect_spawn_owner_flash_model(int a4);
int object_mode_blink_in(int a4);
void effect_target_marker_spawn(int a4);
void smoke_puff_spawn_rgb_with_vel(int a4, int a5, float f4, float f5, float f6, float f7);
int nlsnd_free_pack_slot(int a4, int a5, int a6);
int access_tcp_set_sockopt(int a4, int a5, int a6, int a7);

int gdFsDaGetInfoG(int a4);

void modem_dp_enter_remote_digital_loop(void);

void menu_mode_selection_sprites_spawn(void);

int deform_extract_flagged_model_vertices(int a4, int a5, int a6);

void actor_hop_fall_tick(int a4);

int actor_can_start_owned_item_action(int a4);

void actor_grow_sequence_variant_begin(int a4);

void actor_turn_projectile_start(int a4);

void actor_dash_face_target_begin(int a4);

void actor_plunge_strike_begin(int a4);

void actor_guard_pulse_turn_begin(int a4);

void actor_anim49_pose_states(int a4);

void stage_spawn_thrown_debris(int a4, int a5);

void item_wobble_roll_tick(int a4);

void stage_item_blink_and_shrink(int a4);

void shop_scene_stage_four_handler(void);

typedef struct {
    char pad[128];
    int angle;
} EffectModel;
typedef struct {
    char pad[40];
    char position[12];
} Joint;
typedef struct {
    char pad[27];
    signed char active;
    char pad28[200];
    Joint *joint;
} EffectOwner;
typedef struct {
    char pad0[16];
    EffectOwner *owner;
    signed char phase, stage;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3i position;
    char pad52[12];
    float scale_x, scale_y, scale_z;
    char pad76[88];
    char *anchor;
    signed char visible;
    char pad169[7];
    float alpha;
    char pad180[16];
    EffectModel *model1, *model2;
} Effect;
extern Vec3i boss_linked_model_offsets[];
struct ModelTable {
    int model;
    int other;
};
extern struct ModelTable player_model_banks_b[];
void actor_dual_model_effect_tick(char *obj);

int actor_dual_model_effect_spawn(int a4, int a5)
{
    int t0;
    if ((t0 = object_create_with_initializer(0x5, 0x0, 0x2)) != 0) {
        model_bank_bind_single_part(*((int *)(t0 + 0xC4)), 0x0, 0x6,
                                    player_model_banks_b[*((signed char *)(a4 + 1))].model);
        model_bank_bind_single_part(*((int *)(t0 + 0xC8)), 0x0, 0x6,
                                    player_model_banks_b[*((signed char *)(a4 + 1))].model);
        *((unsigned int *)(t0 + 0x4)) = (unsigned int)actor_dual_model_effect_tick;
        *((unsigned char *)(t0 + 0x1)) = *((signed char *)(a4 + 0x1));
        *((unsigned short *)(t0 + 0xAC)) = 0x41F;
        *((unsigned char *)(t0 + 0xA9)) = 0x21;
        ((Effect *)t0)->owner = (EffectOwner *)a4;
        ((Effect *)t0)->anchor = ((EffectOwner *)a4)->joint->position;
        ((Effect *)t0)->position = boss_linked_model_offsets[1];
        ((Effect *)t0)->scale_x = ((Effect *)t0)->scale_y = ((Effect *)t0)->scale_z = 1.0f;
        *((unsigned short *)(t0 + 0x1C)) = a5;
    }
}

void smoke_puff_spawn_single_sized(int a4, int a5, float f4);

void smoke_puff_spawn_quad_burst(int a4, int a5, int a6);

extern void smoke_puff_spawn_rgb_delayed(void *, float, float, float, float, int);

int effect_spawn_model_frame_cycle(int a4, int a5, int a6, float f4);

extern void matrix_set_upper3x3_cofactors(void *);

int nlsnd_send_track_command(int a4, int a5, int a6, int a7);

void sound_stream_set_channel_header(int a4, int a5);

void render_texture_slot_release(int a4);

int network_ppp_session_init(void);

void kmyiSetScreenSize(int a4);

int maple_update_root(int a4, int a5, int a6, int a7);

void modem_reset_first_tx_queue(void);

int vmu_ready_save_capacity_mask(void);

void stage_light_apply_stage_preset(void);

int menu_spawn_upper_status_label(void);

int menu_spawn_lower_status_label(void);

void actor_grab_frame_cue_counter(int a4);

int actor_try_acquire_link_target(int a4);

int actor_select_nearest_opponent(int a4, int a5);

void actor_setup_target_snap(int a4);

void actor_variant_setup_models_motion(int a4);

void actor_spin_bounce_air_enter(int a4);

int item_attach_to_player_slot(int a4);

extern void item_bounce_select_player_target(void *, int);

void glow_anchor_marker_spawn(int a4);

void stage_anchored_model_spawn(int a4);

void effect_target_marker_spawn(int a4);

void smoke_puff_spawn_rgb_with_vel(int a4, int a5, float f4, float f5, float f6, float f7);

int nlsnd_free_pack_slot(int a4, int a5, int a6);

int access_tcp_set_sockopt(int a4, int a5, int a6, int a7);

/* from src/game_c149762.c */
#define B(p, n) (*(signed char *)((char *)(p) + (n)))
#define U(p, n) (*(unsigned char *)((char *)(p) + (n)))
#define H(p, n) (*(short *)((char *)(p) + (n)))
#define I(p, n) (*(int *)((char *)(p) + (n)))
#define F(p, n) (*(float *)((char *)(p) + (n)))
#define P(p, n) (*(char **)((char *)(p) + (n)))
typedef Vec3 Vec;
extern void effect_init_variant_masks(char *, int);
extern void effect_set_mode_timer(char *, int, int);
extern void effect_uniform_scale_integrate(char *);
extern void object_destroy_and_unlink(char *);
extern void item_animation_flags_clear(char *);
extern void item_reveal_blink_tick(char *);
extern void item_dispatch_ground_motion(char *);
extern void item_bobbing_update_model(char *);
extern void item_held_variant_dispatch(char *);
extern void item_recoil_arc_dispatch(char *);
extern void item_floor_anim_kind_dispatch(char *);
extern void item_floor_kind_dispatch(char *);
extern void item_bobbing_enter_state_two(char *);
extern void effect_anchored_model_trio_tick(char *);
extern void matrix_extract_translation_vec3(void *, void *);
extern void player_voice_play_at(char *, int, void *);
extern void vec3_transform_point_with_matrix(void *, void *);
extern void vector3_subtract(void *, void *, void *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void effect_delayed_beam_spawn_attack4(int, int, void *, void *, float);
void effect_mode_wait_hidden(char *obj);
void item_bobbing_tick(char *obj);
void effect_scale_burst_fade_tick(char *obj);
void actor_dual_model_effect_tick(char *obj)
{
    Effect *e = (Effect *)obj;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->stage = 0;
    case 1:
        if (!e->owner->active) {
            object_destroy_and_unlink((char *)e);
            return;
        }
        switch (e->stage) {
        case 0:
            e->visible = 0;
            e->stage++;
        case 1:
            if (--e->timer <= 0) {
                e->visible = 1;
                e->alpha = 1.0f;
                e->scale_x = e->scale_y = 4.0f;
                e->scale_z = 0.3f;
                e->stage++;
            }
            break;
        case 2:
            e->model1->angle += 1092;
            e->model2->angle -= 1092;
            if (!(1.0f > (e->scale_z += 0.07f)))
                e->stage++;
            break;
        case 3:
            e->scale_x -= 0.3f;
            e->scale_y = e->scale_x;
            e->alpha -= 0.1f;
            if (!(e->alpha > 0.0f))
                object_destroy_and_unlink((char *)e);
            break;
        }
    }
}

void effect_anchored_model_trio_spawn(char *owner, int delay);
void effect_beam_aim_and_fire(char *obj);
