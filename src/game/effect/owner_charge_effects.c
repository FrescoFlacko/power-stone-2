/* @unit 0c0f2ff4-0c0f3398 @fill 00 */
#include "ps2_effect.h"

extern void stage_part_hit_flash_tick(void *);
extern void stage_item_burst_hide(void *);
#define BYTE(p, o) (*(signed char *)((char *)(p) + (o)))
#define UBYTE(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define HALF(p, o) (*(short *)((char *)(p) + (o)))
#define WORD(p, o) (*(int *)((char *)(p) + (o)))
#define REAL(p, o) (*(float *)((char *)(p) + (o)))
#define PTR(p, o) (*(char **)((char *)(p) + (o)))
extern void stage_tertiary_event_tick(void *);
extern void actor_begin_tertiary_phase(void *);
extern void object_destroy_and_unlink(void *);
extern void stage_spawn_quad_part_actor(void);
extern int stage_part_forward_hit_to_parent(void *);
extern int stage_part_hit_flash_start(void *);
extern void stage_load_starting_positions(void);
extern void stage_select_position_set_view(int);
extern int stage_spawn_positions_object_list(void);
extern void stage_place_players_at_spawn_positions(void);
extern void stage_spawn_positions_start_fade_10(void);
extern void stage_b_load_spawn_positions(void);
extern void stage_b_apply_position_set(int);
extern int stage_b_spawn_round_objects(void);
extern void stage_b_shuffle_round_spawns(void);
extern void stage_b_start_short_camera_turn(void);
extern int round_is_active_stage_three(void);
extern void stage_item_pool_add_kind_range(int, int);
extern void stage_item_pool_clear_slots(void);
extern char *object_create_with_initializer(int, int, int);
extern void collision_body_config_set(void *, int, int, int, int, int, int, int);
extern int model_bank_bind_part_origin(void *, int, int, int);
extern int rand(void);
extern void stage_item_choose_chase_target(void *, int);
extern void actor_step_yaw_toward_target(void *, void *, float, int);
extern int stage_item_target_in_range(void *, float);
extern void stage_item_set_mode_choice(void *, int, int);
extern int stage_item_hit_flash_update(void *);
extern int anim_channels_update_playback(void *);
extern void anim_apply_root_motion_delta(void *);
extern void vector3_add_in_place(void *, void *);
extern void stage_item_chase_cue_tick(void *);
extern void item_enter_state(void *, int, int);
extern int item_apply_model_and_clear_masks(void *, int);
extern void item_animation_flags_clear(void *);
extern void item_reveal_blink_tick(void *);
extern void item_hidden_placement_tick(void *, void *, int);
extern void item_dispatch_ground_motion(void *);
extern void item_attach_to_player_slot(void *);
extern void item_held_variant_dispatch(void *);
extern void item_recoil_arc_dispatch(void *);
extern void item_floor_anim_kind_dispatch(void *);
extern void item_floor_kind_dispatch(void *);
extern void stage_item_quiet_hide(void *);
extern void player_sfx_play(int, int);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void effect_spawn_projectile_pulse(Vec3 *, int, int, int);
extern void item_reset_parts_visibility(void *);
extern void stage_part_hit_flash_tick(void *);
extern void stage_item_burst_hide(void *);

/* manual: timed reveal copies child angles, fades their scale, then follows parent state. */
void stage_timed_reveal_tick(void *object);


/* manual: grow and pulse a child effect, emitting alternate particles every four frames. */
/* manual: use typed fields and retain shared values between calls. */

void effect_debris_piece_spawn(Vec3 *, int, int, int);

/* The byte at +22 is the state. The short at +32 counts pulses and the short at +34
   is the 60-frame delay. The owner pointer is the word at +16. The copied vector
   is at +100, twelve bytes after the named acceleration field. */
void owner_charge_spark_emitter_tick(EffectObject *object)
{
    EffectObject *owner;
    Vec3 position;
    owner = object->owner;
    switch (object->state) {
    case 0:
        object->counter = 0;
        object->delay = 60;
        player_sfx_play(object->player, 78);
        object->state++;
    case 1:
        if (--object->delay <= 0)
            object->state++;
        matrix_extract_translation_vec3((char *)object + 100, &position);
        position.x += 76.0f * (math_sin_angle16(owner->rotation_y) * owner->scale.x);
        position.y += 12.4f * owner->scale.y;
        position.z += 76.0f * (math_cos_angle16(owner->rotation_y) * owner->scale.z);
        if (object->counter % 6 == 0)
            effect_debris_piece_spawn(&position, owner->rotation_y, owner->player,
                                      object->counter % 12 == 0);
        object->counter++;
        break;
    default:
        owner = object->owner;
        if (owner->phase != 1 || owner->subphase != 5) {
            object->subphase = 0;
            object->state = 0;
        }
        break;
    }
}

void owner_charge_ring_pulse_tick(void *object)
{
    EffectObject *e = (EffectObject *)object;
    EffectObject *parent = e->owner;
    Vec3 point;
    switch (e->state) {
    case 0:
        e->state++;
        e->part[1]->active = 1;
        e->part[1]->position.x = 0.0f;
        e->part[1]->position.y = 13.0f;
        e->part[1]->position.z = 110.0f;
        e->part[1]->scale.x = 0.2f;
        e->part[1]->scale.y = 0.2f;
        e->part[1]->scale.z = 0.2f;
        e->mode = 0;
        e->timer = 60;
        e->counter = 0;
        e->delay = 0;
        player_sfx_play(e->player, 71);
        e->state++;
    case 1:
        if (--e->timer <= 0)
            e->state++;
        e->part[1]->angle_z += 12743;
        switch (e->mode) {
        case 0:
            e->part[1]->scale.x += 0.2f;
            e->part[1]->scale.y += 0.2f;
            e->part[1]->scale.z += 0.2f;
            if (++e->delay >= 3) {
                e->mode++;
                e->delay = 0;
            }
            break;
        case 1:
            e->part[1]->scale.x = 1.0f + 0.5f * math_sin_angle16(e->delay * 30);
            e->part[1]->scale.y = 1.0f + 0.5f * math_sin_angle16(e->delay * 30);
            e->part[1]->scale.z = 1.0f + 0.25f * math_sin_angle16(e->delay * 15);
            if (++e->delay >= 12)
                e->delay = 0;
            break;
        }
        matrix_extract_translation_vec3((char *)e + 100, &point);
        point.x += 76.0f * (math_sin_angle16(parent->rotation_y) * parent->scale.x);
        point.y += 8.4f * parent->scale.y;
        point.z += 76.0f * (math_cos_angle16(parent->rotation_y) * parent->scale.z);
        if (e->counter % 4 == 0)
            effect_spawn_projectile_pulse(&point, parent->rotation_y, parent->player,
                                          e->counter % 8 == 0);
        e->counter++;
        break;
    default:
        parent = e->owner;
        if (!(parent->phase == 1 && parent->subphase == 5)) {
            e->subphase = 0;
            e->state = 0;
            item_reset_parts_visibility(e);
        }
        break;
    }
}

/* manual: select a target, pursue it until proximity or timeout, then perform common motion updates. */
void stage_item_chase_immediate(void *object);

/* manual: initialise the type-195 object and dispatch its twelve behaviour modes. */
extern void stage_item_hidden_dispatch(void *object);

/* manual: first menu sequence advances through show, wait, transition and return states. */
void stage_spawn_positions_intro_tick(void);

/* manual: sibling menu sequence uses its own helpers and transition mode eleven. */
void stage_b_intro_tick(void);

/* manual: allocate and configure six render children, then place the parent above a point. */
extern void effect_multipart_flash_update(void *);
/* manual: use typed fields and retain shared values between calls. */
void *stage_spawn_elevated_effect(int variant, int angle, Vec3 *position);

/* from src/game_c0ee7d2.c */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define U(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define V(p, o) (*(Vec3 *)((char *)(p) + (o)))
int model_bank_get_part_count(int, int);
int model_bank_bind_object_parts(int, int, int);
void actor_select_stage_animation(int, int);
void collision_body_config_copy(int, int);
void boss_reserve_init_for_axis(int, int);
void stage_beacon_pulse(int, int);
void actor_charge_glow_arc_update(int);
int stage_six_slot_group_empty(int);
int stage_six_slot_spawn(int, int);
int effect_spawn_falling_impact(int owner, int variant);
int stage_spawn_player_effect(int player);
extern void stage_beacon_tick(int object);
int stage_six_wave_spawn_groups(int stage);

void actor_reset_subphase_timer(int, int);
void actor_charge_glow_mode_tick(int);
int actor_block_ready_predicate(int);
void player_sfx_play_at(int, int, Vec3 *);
void vec3_transform_vector_with_matrix(Vec3 *, int);
int math_atan2_angle16(float, float);
float math_signed_sqrt(float);
void vector3_add(Vec3 *, Vec3 *, Vec3 *);
void audio_send_indexed_command_pair(int, Vec3 *);
void effect_spawn_radial_debris(int, Vec3 *);
void actor_charge_glow_arc_update(int object);
void stage_select_camera_view(int);
void adxt_play_track_from_grid(int, int);
int stage_spawn_secondary_list(int);
int stage_spawn_primary_list(int);
void stage_update_wave_spawn_pair(int, int);
void stage_load_camera_points(int);
void stage_select_wave_effect(int);
void stage_six_slots_request_mode_seven(void);
void camera_apply_command_variant(int, int);
void adxt_ramp_preset_one_to_zero(int, int);
void adxt_play_track_from_index(int);
void player_audio_trigger_round_cues(void);
void actor_set_action(int, int, int);
void boss_actor_enter_action_mode(int, int, int);
int round_active_player_skip_pressed(void);
void player_voice_play(int, int);
void adxt_play_track_from_entry(int, int);
void stage_six_flow_tick(void);
