/* @unit 0c0b4b20-0c0b74bc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
/* Section-local types carry a _sN suffix; calls across sections use K&R declarations. */
extern void anim_apply_root_motion_delta();
extern int round_is_active_stage_three();
extern void camera_all_slots_start_shake();
extern void actor_hit_apply_partner_by_index();
extern void actor_hit_launch_partner_by_index();
extern void player_enter_action_substate();
extern void integer_approach_target();
extern void player_update_hurt_reaction_action();
extern void player_dispatch_paired_spin_action();
extern void player_update_paired_spin_release();
extern void player_dispatch_paired_spin_state();
int boss_difficulty_tier_index();
void boss_actor_enter_action_mode();
int boss_find_grabbable_opponent_slot();
void boss_aim_bones_at_opponents();
void boss_spawn_seven_part_construct();
void boss_phase_zero_action_dispatch();
void boss_idle_reset_and_choose_action();
void boss_arc_intro_animation_tick();
void boss_fixed_gesture_pose_tick();
void boss_gesture_attack_sequence_tick();
int boss_opponent_slot_is_targetable();
void boss_gesture_select_random_target_point();
void boss_special_attack_variant_dispatch();
void boss_limb_behavior_mode_dispatch();
void boss_idle_reset_node_scales_tick();
void boss_group_four_voice_action_tick();
extern void actor_dispatch_grab_variant();
extern void effect_spawn_boss_linked_fade_model();
extern void effect_anchored_model_trio_spawn();
extern void vector3_add_in_place();
extern float vector3_add();
extern void vector3_subtract();
extern void access_os_set_vptr_external();
extern int access_tcp_accept();
extern int access_tcp_accept_now();
extern void actor_begin_component_phase();
void actor_bone_aim_at_target();
extern void actor_counter_38d4_update_thunk();
void actor_dispatch_grab_variant();
extern int actor_dual_model_effect_spawn();
extern void actor_face_target_anim28_begin();
extern int actor_find_tagged_opponent_b();
extern void actor_heading_hop_start();
extern void actor_heading_launch_start();
extern void actor_hit_apply_partner_by_index();
extern void actor_hit_ko_self_by_index();
extern void actor_hit_launch_partner_by_index();
extern void actor_hop_kind_anim_start();
extern void actor_hop_turn_begin();
extern void actor_kind_leap_anim_start();
extern int actor_landing_check();
extern void actor_pair_action_begin();
extern void actor_pair_ballistic_launch();
extern void actor_pair_ballistic_phase_dispatch();
extern void actor_pair_fall_or_pickup();
extern void actor_pair_grab_begin();
extern void actor_pair_land_or_brake_tick();
extern void actor_pair_landing_anim_finish();
extern void actor_pair_leap_dispatch();
extern void actor_pair_leap_recovery_tick();
extern void actor_pair_leap_step_cue();
extern void actor_pair_pickup_landing();
extern void actor_pair_play_hover_step();
extern void actor_pair_reset_hover_scales();
extern void actor_pair_slide_finish_tick();
extern void actor_partner_link_hold();
void actor_play_group_four_intro();
extern void actor_release_held_item_flagged();
extern void actor_return_to_neutral();
void actor_select_carried_mode();
void actor_select_grab_hit_mode();
extern void actor_set_animation_pair();
void actor_spawn_limb_gesture_effects();
void actor_tick_limb_gesture_delay();
extern void actor_tick_limb_motion();
void actor_update_carried_alignment();
void actor_update_flame_charge();
void actor_update_grab_attempt();
extern void actor_update_grab_hit_sequence();
extern void actor_update_limb_timeline();
void actor_update_random_gesture();
extern void actor_update_timed_limb_action();
extern void anim_apply_root_motion_delta();
extern unsigned char anim_channels_update_playback();
extern void camera_all_slots_start_shake();
extern int channel_append_block(int endpoint, void *, short length, int mode, signed char push);
extern int collision_body_rising();
extern void effect_attach_scale_burst_create();
extern void effect_owner_model_trio_spawn();
extern int effect_particle_burst_at_transform();
extern void effect_rising_flame_column_spawn();
extern int effect_seven_part_construct_spawn(int, int, void *, void *, float);
extern void effect_shard_burst_destroy_thunk();
extern void effect_spawn_offset_trail_puff();
extern void effect_spawn_owner_vertical_arc();
extern void effect_spawn_spinning_attachment();
extern void effect_spawn_target_segment_sequence();
extern void effect_spawn_targeting_orb();
extern void effect_spawn_wandering_model();
extern void fog_fill_linear_ramp(int color, float distance, float depth);
extern int math_atan2_angle16(float, float);
extern int math_atan_angle16(float);
extern float math_cos_angle16();
extern float math_signed_sqrt(float);
extern int matrix_extract_origin_thunk();
extern void matrix_extract_translation_vec3();
extern int net_channel_accept_wait();
extern int net_channel_send_block();
extern int net_service_send_batch();
extern int net_udp_send_packet();
extern void object_destroy_and_unlink();
extern int player_count_active_flags();
extern int player_sfx_play_mapped();
extern void player_voice_play();
extern int rand();
extern void render_clear_fog_table();
extern void render_fog_defaults_init();
extern void render_set_fog_color();
extern int render_set_fog_density_float(float distance);
extern void render_set_fog_density_word();
extern void render_upload_fog_table();
extern int round_mode_is_mode1_sub3_ev99();
extern void sound_load_alternate_voice_banks();
extern void sound_load_primary_voice_banks();
extern void sound_load_voice_and_stage_banks();
extern void stage_fog_table_clear_and_disable();
extern void sync_restore_counter_value();
extern void sync_save_counter_value();
extern void sync_sleep_one_frame();
extern void vec3_transform_point_with_matrix();
extern float vector3_length();
extern int vib_actor_start_pattern();
extern void vib_players_start_pattern();
extern int actor_find_tagged_opponent(void *);
extern void actor_hit_spawn_emitter_effect(void *, int);
extern float difficulty_scale_hit_damage(void *, signed char, float);
extern void effect_damage_flash_spawn(void *);
extern void effect_part_attached_facing_spawn(void *, int);
extern void effect_spawn_player_damage_marker(void *);
extern void *stage_spawn_player_effect(int);
/* ---- section 1: s01.c ---- */
extern signed char player_frame_update_counts[];

extern char player_table_character[];
typedef ObjectPosition Model_s1;
typedef struct CanonActor_s1 {
    unsigned char _l3p0[0x1];
    signed char player; /* +0x01 */
    unsigned char _l3p1[0x12];
    signed char phase_14; /* +0x14 */
    unsigned char _l3p2[0x11];
    unsigned char side; /* +0x26 */
    unsigned char _l3p3[0x1];
    Vec3 position; /* +0x28 */
    unsigned char _l3p4[0x78];
    unsigned short flags; /* +0xAC */
    unsigned char _l3p5[0x2];
    Rgba actor_color; /* +0xB0 */
    unsigned char _l3p6[0xd4 - 0xc0];
    Model_s1 *model_d4; /* +0xD4 */
    unsigned char _l3p6b[0x126 - 0xd8];
    unsigned char mode_126; /* +0x126 */
    unsigned char _l3p7[0x5];
    unsigned short angles_1; /* +0x12C */
    short angles_2; /* +0x12E */
    unsigned char _l3p8[0x315];
    unsigned char flag_445; /* +0x445 */
    unsigned char turn_flag; /* +0x446 */
    unsigned char move_flag; /* +0x447 */
    unsigned char _l3p9[0x33D8];
    unsigned short unk_3820; /* +0x3820 */
} CanonActor_s1;
typedef struct AutoS_FUN_0c0b4df6_player_s1 {
    unsigned char _p0[20];
    signed char f_14;
    unsigned char _p1[1];
    signed char f_16;
    unsigned char _p2[14114];
    signed char f_3739;
} AutoS_FUN_0c0b4df6_player_s1;
typedef struct AutoS_FUN_0c0b4b7a_player_s1 {
    unsigned char _p0[352];
    float f_160;
    unsigned char _p1[13745];
    signed char f_3715;
    unsigned char _p2[35];
    signed char f_3739;
} AutoS_FUN_0c0b4b7a_player_s1;


extern char *player_hit_row_tables[];

/* Player damage response, targeting and paired-character state. */
#define B_s1(p, o) (*(unsigned char *)((unsigned int)(p) + (o)))
#define S_s1(p, o) (*(signed char *)((unsigned int)(p) + (o)))
#define W_s1(p, o) (*(short *)((unsigned int)(p) + (o)))
#define I_s1(p, o) (*(int *)((unsigned int)(p) + (o)))
#define L_s1(p, o) (*(unsigned int *)((unsigned int)(p) + (o)))
#define F_s1(p, o) (*(float *)((unsigned int)(p) + (o)))
#define PLAYER_s1(i) ((unsigned int)player_table + (i)*0x3938)
#define PARAM_s1(i) ((unsigned int)damage_tables_s1[i])

/* manual: consumes a selected damage reserve and triggers form transitions when reserves expire. */
extern GameState game_state[];
extern int boss_difficulty_rank_thresholds[];
typedef struct {
    float initial, multiplier, refill;
    int transition;
} DamageAxis_s1;
extern DamageAxis_s1 *boss_damage_tables[];
#define damage_tables_s1 boss_damage_tables
typedef struct {
    char pad0[2];
    signed char character;
    char pad3[0x28 - 3];
    Vec3 position;
    char pad34[0x64 - 0x34];
    float matrix[16];
    char pada4[0xe4 - 0xa4];
    struct GestureLimb_s9 *limb_a;
    char pade8[0x160 - 0xe8];
    float reserve;
    char pad164[4];
    float ground_y;
    char pad16c[0x3714 - 0x16c];
    signed char alive;
    signed char action;
    char pad3716[3];
    signed char team;
    char pad371a[3];
    signed char mode_371d;
    char pad371e[0x3938 - 0x371e];
} ReserveActor_s1;
extern ReserveActor_s1 player_table[];
typedef struct {
    float value[3];
    float cooldown[3];
    char pad18[16];
    short spawn_timer;
    char pad2a[2];
    void *effect;
} DamageMeter_s1;
extern signed char overlay_target_character_flags[];


int boss_difficulty_tier_index(void)
{
    int result = 0;
    int i;
    for (i = 0; i < 8; i++) {
        if (game_state->rank[0] >= boss_difficulty_rank_thresholds[i])
            result = i;
    }
    result &= 7;
    return result;
}

void boss_reserve_init_for_axis(ReserveActor_s1 *actor, int axis)
{
    actor->reserve = damage_tables_s1[boss_difficulty_tier_index()][axis].initial;
}

float boss_damage_meter_apply_hit(CanonActor_s1 *actor, int axis, float damage)
{
    ReserveActor_s1 *player = &player_table[actor->player];
    DamageMeter_s1 *meter = (DamageMeter_s1 *)((char *)player + 0x38f8);

    meter->cooldown[axis] = 90.0f;
    switch (axis) {
    case 0:
        if (player->action != 32) {
            damage *= boss_damage_tables[boss_difficulty_tier_index()][axis].multiplier;
            meter->value[axis] -= damage;
            if (!(meter->value[axis] > 0.0f)) {
                meter->value[0] = boss_damage_tables[boss_difficulty_tier_index()][0].refill;
                meter->cooldown[0] = 0.0f;
                boss_actor_enter_action_mode(
                    &player_table[actor->player], 32,
                    boss_damage_tables[boss_difficulty_tier_index()][axis].transition);
            }
        } else if (((AutoS_FUN_0c0b4b7a_player_s1 *)player)->f_3739 == 1) {
            damage *= boss_damage_tables[boss_difficulty_tier_index()][axis].multiplier;
            meter->value[axis] -= damage;
            if (!(meter->value[axis] > 0.0f)) {
                meter->value[0] = boss_damage_tables[boss_difficulty_tier_index()][0].refill;
                meter->cooldown[0] = 0.0f;
                meter->value[1] = boss_damage_tables[boss_difficulty_tier_index()][1].refill;
                meter->cooldown[1] = 0.0f;
                meter->value[2] = boss_damage_tables[boss_difficulty_tier_index()][2].refill;
                meter->cooldown[2] = 0.0f;
                boss_actor_enter_action_mode(
                    &player_table[actor->player], 32,
                    boss_damage_tables[boss_difficulty_tier_index()][axis].transition);
            }
        } else {
            damage = 0.0f;
        }
        break;
    case 1:
        if (player->action != 32) {
            damage *= boss_damage_tables[boss_difficulty_tier_index()][axis].multiplier;
            meter->value[axis] -= damage;
            if (!(meter->value[axis] > 0.0f)) {
                meter->value[0] = boss_damage_tables[boss_difficulty_tier_index()][0].refill;
                meter->cooldown[0] = 0.0f;
                meter->value[1] = boss_damage_tables[boss_difficulty_tier_index()][1].refill;
                meter->cooldown[1] = 0.0f;
                meter->value[2] = boss_damage_tables[boss_difficulty_tier_index()][2].refill;
                meter->cooldown[2] = 0.0f;
                boss_actor_enter_action_mode(
                    &player_table[actor->player], 32,
                    boss_damage_tables[boss_difficulty_tier_index()][axis].transition);
            }
        } else if (((AutoS_FUN_0c0b4b7a_player_s1 *)player)->f_3739 == 1) {
            damage = 0.0f;
            meter->value[1] = boss_damage_tables[boss_difficulty_tier_index()][1].refill;
            meter->cooldown[1] = 0.0f;
        } else if (((AutoS_FUN_0c0b4b7a_player_s1 *)player)->f_3739 == 2) {
            damage = 0.0f;
            meter->value[1] = boss_damage_tables[boss_difficulty_tier_index()][1].refill;
            meter->cooldown[1] = 0.0f;
            meter->value[2] = boss_damage_tables[boss_difficulty_tier_index()][2].refill;
            meter->cooldown[2] = 0.0f;
        } else {
            damage = 0.0f;
        }
        break;
    case 2:
        if (player->action == 32 && ((AutoS_FUN_0c0b4b7a_player_s1 *)player)->f_3739 == 1) {
            damage *= boss_damage_tables[boss_difficulty_tier_index()][axis].multiplier;
            meter->value[axis] -= damage;
            if (!(meter->value[axis] > 0.0f)) {
                meter->value[1] = boss_damage_tables[boss_difficulty_tier_index()][1].refill;
                meter->cooldown[1] = 0.0f;
                meter->value[2] = boss_damage_tables[boss_difficulty_tier_index()][2].refill;
                meter->cooldown[2] = 0.0f;
                boss_actor_enter_action_mode(
                    &player_table[actor->player], 32,
                    boss_damage_tables[boss_difficulty_tier_index()][axis].transition);
            }
        } else {
            damage = 0.0f;
        }
        break;
    }
    player->reserve -= damage;
    if (!(player->reserve > 0.0f)) {
        player->reserve = 0.0f;
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        if (player_table[actor->player].action != 32 ||
            ((AutoS_FUN_0c0b4b7a_player_s1 *)&player_table[actor->player])->f_3739 != 3)
            boss_actor_enter_action_mode(&player_table[actor->player], 32, 3);
    }
    return damage;
}

typedef struct {
    char pad[0x377c];
    CanonActor_s1 *target;
    char pad3780[0x380c - 0x3780];
    Vec3 aim;
} ActorAim_s1;
typedef struct {
    char pad0[0x15];
    signed char phase;
    char pad16[0x41c - 0x16];
    CanonActor_s1 *lists[3][16];
} TargetWorld_s1;
extern TargetWorld_s1 stage_control;

void boss_aim_target_position_update(CanonActor_s1 *actor)
{
    ReserveActor_s1 *tracked = &player_table[game_state[0].player];
    CanonActor_s1 *candidate;
    Vec3 point;
    float best, distance;
    int i, selected;
    switch (game_state[0].position_set) {
    case 0:
        best = 999999.0f;
        selected = -1;
        i = 0;
        for (; i < 12; i++) {
            candidate = stage_control.lists[1][i];
            if (candidate) {
                vector3_subtract(&point, &candidate->position, &actor->position);
                distance = vector3_length(&point);
                if (best > distance) {
                    best = distance;
                    selected = i;
                }
            }
            continue;
        }
        if (selected >= 0) {
            candidate = stage_control.lists[1][selected];
            ((ActorAim_s1 *)actor)->target = candidate;
            ((ActorAim_s1 *)actor)->aim = candidate->position;
        }
        break;
    default: {
        CanonActor_s1 *target;
        AutoS_FUN_0c0b4df6_player_s1 *p = (AutoS_FUN_0c0b4df6_player_s1 *)tracked;
        if (p->f_14 == 1 && p->f_3739 == 1 && p->f_16 == 2) {
            target = (CanonActor_s1 *)tracked;
            matrix_extract_translation_vec3((char *)p + 0x760, &point);
        } else {
            target = (CanonActor_s1 *)tracked;
            matrix_extract_translation_vec3((char *)p + 0x2650, &point);
        }
        ((ActorAim_s1 *)actor)->target = target;
        ((ActorAim_s1 *)actor)->aim = point;
        break;
    }
    }
}

typedef struct HitInfo_s1 {
    short kind;
    short damage;
    char pad4[16];
} HitInfo_s1;
typedef struct HitSource_s1 {
    signed char active;
    signed char player;
    char pad2[0x134 - 2];
    signed char reflected;
    char pad135[0x414 - 0x135];
    HitInfo_s1 *hit;
} HitSource_s1;
typedef struct HitTarget_s1 {
    char pad0[0x418];
    HitInfo_s1 *hit;
    char pad41c[0x3774 - 0x41c];
    HitSource_s1 *source;
} HitTarget_s1;
extern HitInfo_s1 *anim_command_banks[];

void boss_hit_resolve_and_damage(HitSource_s1 *source, HitTarget_s1 *target)
{
    if (source->reflected == 0) {
        if (source->active == 0)
            target->hit = &anim_command_banks[player_table[source->player].character][1];
        else
            target->hit = &anim_command_banks[24][8];
    } else {
        target->hit = source->hit;
    }
    target->source = source;
    actor_hit_spawn_emitter_effect(target, 0);
    boss_damage_meter_apply_hit(
        (CanonActor_s1 *)target, 0,
        difficulty_scale_hit_damage(target, source->player, (float)target->hit->damage));
}

void boss_actor_initialize_meters(CanonActor_s1 *actor)
{
    DamageMeter_s1 *meter = (DamageMeter_s1 *)((char *)actor + 0x38f8);
    int i;

    actor->angles_2 = -1;
    actor->angles_1 = 0;
    actor->mode_126 = 1;
    actor->flags = 31;
    actor->actor_color.red = actor->actor_color.green = actor->actor_color.blue = 1.0f;
    actor->side = 1;
    actor->unk_3820 = 1;
    effect_part_attached_facing_spawn(actor, 8);
    effect_part_attached_facing_spawn(actor, 12);
    effect_damage_flash_spawn(actor);
    effect_spawn_player_damage_marker(actor);
    meter->effect = stage_spawn_player_effect(actor->player);
    for (i = 0; i < 3; i++) {
        meter->value[i] = boss_damage_tables[boss_difficulty_tier_index()][i].refill;
        meter->cooldown[i] = 0.0f;
    }
    actor->turn_flag = 0;
    actor->move_flag = 0;
    actor->flag_445 = 0;
    actor->flag_445 = 0;
    actor->phase_14 = 0;
    boss_actor_enter_action_mode(actor, 32, 4);
}

typedef struct {
    char pad0[6];
    short flags;
    char pad8[0x74 - 8];
    float height;
    int pitch, yaw;
    char pad80[4];
    float sx, sy, sz;
} MotionNode_s1;
typedef struct ActionActor_s1 {
    signed char active;
    signed char player;
    char pad2[0x14 - 2];
    signed char phase;
    signed char sub;
    signed char state;
    signed char step;
    signed char step2;
    signed char step3;
    char pad1a;
    signed char flag1b;
    char pad1c[0x445 - 0x1c];
    signed char flag_445;
    char pad446[0x468 - 0x446];
    MotionNode_s1 nodes[30];
    char pad1548[0x3715 - 0x468 - 30 * 0x90];
    signed char action;
    signed char prev_action;
    signed char hold;
    char pad3718[0x371d - 0x3718];
    signed char mode_371d;
    char pad371e[0x3729 - 0x371e];
    signed char grab_kind;
    signed char grab_player;
    char pad372b[0x3732 - 0x372b];
    signed char action7_variant;
    char pad3733[0x3739 - 0x3733];
    signed char variant;
    char pad373a[0x3770 - 0x373a];
    struct ActionActor_s1 *partner;
    char pad3774[0x382a - 0x3774];
    short carry_timer;
} ActionActor_s1;

void boss_actor_enter_action_mode(p, mode, variant) ActionActor_s1 *p;
int mode;
int variant;
{
    ActionActor_s1 *other;

    p->phase = 0;
    p->step3 = 0;
    p->step2 = 0;
    p->step = 0;
    p->state = 0;
    p->sub = 0;
    p->flag1b = 0;
    p->prev_action = p->action;
    p->action = mode;
    p->nodes[2].yaw = 0;
    p->nodes[3].yaw = 0;
    p->nodes[4].pitch = 0;
    p->nodes[4].height = 80.42411041259766f;
    p->nodes[5].flags = 15;
    p->nodes[5].sx = p->nodes[5].sy = p->nodes[5].sz = 1.0f;
    p->nodes[5].pitch = 0;
    switch (mode) {
    case 7:
        p->action7_variant = variant;
        break;
    case 32:
        p->phase = 1;
        p->variant = variant;
        p->flag_445 = 1;
        break;
    case 33:
        p->phase = 2;
        p->mode_371d = 0;
        p->grab_kind = variant;
        p->partner = (ActionActor_s1 *)&player_table[p->grab_player];
        p->partner->phase = 3;
        other = p->partner;
        other->step2 = 0;
        other->step = 0;
        other->state = 0;
        other->sub = 0;
        p->partner->partner = p;
        other = p->partner;
        other->prev_action = other->action;
        p->partner->action = 34;
        p->partner->grab_kind = variant;
        p->partner->mode_371d = 0;
        p->partner->hold = 99;
        player_frame_update_counts[p->grab_player]++;
        actor_release_held_item_flagged(p->partner);
        p->partner->carry_timer = 0;
        break;
    }
}

int boss_find_grabbable_opponent_slot(actor)
ReserveActor_s1 *actor;
{
    int slot;
    ReserveActor_s1 *target;
    if ((slot = actor_find_tagged_opponent(actor)) == 0)
        return 0;
    target = &player_table[slot - 1];
    if (!overlay_target_character_flags[target->action * 8])
        return 0;
    if (target->mode_371d == 1)
        return 0;
    if (actor->team != target->team && target->reserve > 0.0f)
        return slot;
    return 0;
}
/* ---- section 2: s02.c ---- */
extern int actor_bone_aim_indices[];
typedef Vec3 Vector_s2;
typedef struct {
    char head[40];
    float matrix[16];
    char pad[16];
    int pitch, yaw;
    char tail[16];
} Bone_s2;
typedef struct {
    char head[1128];
    Bone_s2 bones[1];
} Actor_s2;
void actor_bone_aim_at_target(p, bone, target) void *p;
int bone;
void *target;
{
    Vector_s2 delta, origin;
    float length, x;
    Bone_s2 *node = &((Actor_s2 *)p)->bones[(actor_bone_aim_indices)[bone]];
    int angle, step;
    matrix_extract_translation_vec3(node->matrix, &origin);
    vector3_subtract(&delta, target, &origin);
    angle = math_atan2_angle16(delta.x, delta.z);
    if (angle & 0x8000)
        angle |= 0xffff0000;
    if (angle > 8192)
        angle = 8192;
    if (angle < -8192)
        angle = -8192;
    step = angle - node->yaw;
    if (step > 182)
        step = 182;
    if (step < -182)
        step = -182;
    node->yaw += step;
    x = delta.x;
    length = math_signed_sqrt(x * x + delta.z * delta.z);
    if (length == 0.0f)
        length = 0.00001f;
    angle = math_atan_angle16(-delta.y / length);
    if (angle & 0x8000)
        angle |= 0xffff0000;
    angle -= 5461;
    if (angle > 5461)
        angle = 5461;
    if (angle < -5461)
        angle = -5461;
    step = angle - node->pitch;
    if (step > 182)
        step = 182;
    if (step < -182)
        step = -182;
    node->pitch += step;
}
/* ---- section 3: s03.c ---- */
#define boss_damage_tables ((char *)boss_damage_tables)
typedef struct {
    char pad0[24];
    signed char choices[2];
    signed char active;
    signed char choice;
    Vec3 target;
} AimGesture_s3;
typedef struct {
    char pad0[2];
    signed char character;
    char pad3[0x38f8 - 3];
    AimGesture_s3 gesture;
} AimActor_s3;
/* Player damage response, targeting and paired-character state. */
#define B_s3(p, o) (*(unsigned char *)((unsigned int)(p) + (o)))
#define S_s3(p, o) (*(signed char *)((unsigned int)(p) + (o)))
#define W_s3(p, o) (*(short *)((unsigned int)(p) + (o)))
#define I_s3(p, o) (*(int *)((unsigned int)(p) + (o)))
#define L_s3(p, o) (*(unsigned int *)((unsigned int)(p) + (o)))
#define F_s3(p, o) (*(float *)((unsigned int)(p) + (o)))
#define PLAYER_s3(i) (((unsigned int)player_table) + (i)*0x3938)
#define PARAM_s3(i) L_s3(((unsigned int)boss_damage_tables), (i)*4)


/* manual: handles reserve-driven hurt animations, timed feedback and bouncing knockback. */

/* manual: both outcomes of the variant comparison tail-call the paired handler. */

/* manual: advances the paired-character animation, scale and release state machine. */

/* manual: the original's ignored comparison falls through to a tail call. */

/* manual: consumes a selected damage reserve and triggers form transitions when reserves expire. */

/* manual: picks the nearest active target or copies the selected player's bone position. */

/* manual: changes player mode and establishes both sides of a paired-character transition. */

/* manual: computes yaw and pitch from a target vector with angle and per-frame turn clamps. */

/* manual: selects leftmost and rightmost opponents, then aims both tracked bones. */

/* manual: updates three recovery timers, runs the form handler and refreshes aiming. */


/* manual: computes yaw and pitch from a target vector with angle and per-frame turn clamps. */


/* manual: selects leftmost and rightmost opponents, then aims both tracked bones. */
void boss_aim_bones_at_opponents(p) AimActor_s3 *p;
{
    AimGesture_s3 *g = &p->gesture;
    Vec3 pos;
    float low = 9999.0f, high = -9999.0f;
    int i, left, right;

    for (i = 0; i < 4; i++) {
        if (player_table[i].alive && player_table[i].character != p->character) {
            matrix_extract_translation_vec3(player_table[i].matrix, &pos);
            if (pos.x > high) {
                high = pos.x;
                right = i;
            }
            if (low > pos.x) {
                low = pos.x;
                left = i;
            }
        }
    }
    g->choices[0] = left;
    g->choices[1] = right;
    switch (g->active) {
    case 1:
        matrix_extract_translation_vec3(player_table[g->choice].matrix, &pos);
        actor_bone_aim_at_target(p, 0, &pos);
        actor_bone_aim_at_target(p, 1, &pos);
        break;
    case 2:
        actor_bone_aim_at_target(p, 0, &g->target);
        actor_bone_aim_at_target(p, 1, &g->target);
        break;
    default:
        matrix_extract_translation_vec3(player_table[g->choices[0]].matrix, &pos);
        actor_bone_aim_at_target(p, 0, &pos);
        matrix_extract_translation_vec3(player_table[g->choices[1]].matrix, &pos);
        actor_bone_aim_at_target(p, 1, &pos);
        break;
    }
    g->active = 0;
}
#undef boss_damage_tables
#undef player_table
/* ---- section 4: s04.c ---- */
extern char boss_construct_spawn_offset[];


void boss_spawn_seven_part_construct(p) CanonActor_s1 *p;
{
    DamageMeter_s1 *meter = (DamageMeter_s1 *)((char *)p + 0x38f8);
    Vec3 v;

    meter->spawn_timer = 120;
    v.x = v.y = v.z = 0.0f;
    vec3_transform_point_with_matrix(&v, &p->model_d4->position);
    vector3_add(&v, boss_construct_spawn_offset, &v);
    effect_seven_part_construct_spawn(0, meter->spawn_timer, &p->model_d4->position, &v, 15.0f);
}
/* ---- section 5: s05.c ---- */
/* Player damage response, targeting and paired-character state. */
#define B_s5(p, o) (*(unsigned char *)((unsigned int)(p) + (o)))
#define S_s5(p, o) (*(signed char *)((unsigned int)(p) + (o)))
#define W_s5(p, o) (*(short *)((unsigned int)(p) + (o)))
#define I_s5(p, o) (*(int *)((unsigned int)(p) + (o)))
#define L_s5(p, o) (*(unsigned int *)((unsigned int)(p) + (o)))
#define F_s5(p, o) (*(float *)((unsigned int)(p) + (o)))
#define PLAYER_s5(i) (((unsigned int)player_table) + (i)*0x3938)
#define PARAM_s5(i) L_s5(((unsigned int)boss_damage_tables), (i)*4)


/* manual: handles reserve-driven hurt animations, timed feedback and bouncing knockback. */

/* manual: both outcomes of the variant comparison tail-call the paired handler. */

/* manual: advances the paired-character animation, scale and release state machine. */

/* manual: the original's ignored comparison falls through to a tail call. */

/* manual: consumes a selected damage reserve and triggers form transitions when reserves expire. */

/* manual: picks the nearest active target or copies the selected player's bone position. */

/* manual: changes player mode and establishes both sides of a paired-character transition. */

/* manual: computes yaw and pitch from a target vector with angle and per-frame turn clamps. */

/* manual: selects leftmost and rightmost opponents, then aims both tracked bones. */

/* manual: updates three recovery timers, runs the form handler and refreshes aiming. */


/* manual: updates three recovery timers, runs the form handler and refreshes aiming. */
void boss_actor_tick_meters_and_phase(CanonActor_s1 *p)
{
    DamageMeter_s1 *meter = (DamageMeter_s1 *)((char *)p + 0x38f8);
    int i;

    p->position.x = p->position.y = p->position.z = 0.0f;
    for (i = 0; i < 3; i++) {
        if (!(meter->cooldown[i] > 0.0f)) {
            meter->value[i] += 0.4166666567325592f;
            if (meter->value[i] > boss_damage_tables[boss_difficulty_tier_index()][i].refill)
                meter->value[i] = boss_damage_tables[boss_difficulty_tier_index()][i].refill;
        } else {
            meter->cooldown[i] -= 1.0f;
        }
    }
    switch (p->phase_14) {
    case 0:
        boss_phase_zero_action_dispatch(p);
        break;
    case 1:
        boss_limb_behavior_mode_dispatch(p);
        break;
    case 2:
        actor_dispatch_grab_variant(p);
        break;
    }
    boss_aim_bones_at_opponents(p);
    actor_counter_38d4_update_thunk(p);
}
#undef boss_damage_tables
#undef player_table
/* ---- section 6: s06.c ---- */
/* Hand-written state dispatch, object transitions, and effect updates. */
#define B_s6(p, o) (*(signed char *)((char *)(p) + (o)))
#define U_s6(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define H_s6(p, o) (*(short *)((char *)(p) + (o)))
#define W_s6(p, o) (*(int *)((char *)(p) + (o)))
#define F_s6(p, o) (*(float *)((char *)(p) + (o)))

#define player_table ((int *)player_table)
#undef player_table
#define player_table ((char *)player_table)


/* manual: preserve the timer fallthrough and independent fade-in/fade-out substates. */
/* manual: use typed object fields at the original offsets. */

/* manual: dispatch the repaired function entries using the object's state bytes. */

/* manual: forward each animation substate to its now-catalogued entry. */

/* manual: initialize both model scales and the next state only when animation finishes. */

/* manual: collision and countdown jointly choose the next animation or timeout state. */

/* manual: retain the owner position copy, model reset, and unfinished-animation tail call. */
/* manual: use typed object fields at the original offsets. */

/* manual: the compact dispatcher forwards only the object to each behavior. */

/* manual: route the five behavior families after the boundary split. */

/* manual: both outcomes of the original redundant conditional reach the same tail call. */

/* manual: use named entries for the three substates and leave other states idle. */

/* manual: update the selected effect position with the original separate float operations. */

/* manual: follow the three-stage effect envelope and register its owner on every non-tail path. */
/* manual: use typed object fields at the original offsets. */


/* manual: the compact dispatcher forwards only the object to each behavior. */
void boss_phase_zero_action_dispatch(p) char *p;
{
    switch (B_s6(p, 0x3715)) {
    case 7:
        boss_special_attack_variant_dispatch(p);
        break;
    case 19:
        boss_arc_intro_animation_tick(p);
        break;
    case 20:
        boss_fixed_gesture_pose_tick(p);
        break;
    case 23:
        actor_tick_limb_gesture_delay(p);
        break;
    default:
        boss_idle_reset_and_choose_action(p);
        break;
    }
}
#undef player_table
/* ---- section 7: s07.c ---- */
extern Vec3 boss_fixed_gesture_target;
extern int boss_idle_tier_timers[];
typedef ModelBlend WeightNode_s7;
typedef struct {
    char pad0[26];
    signed char active;
    char pad1b;
    Vec3 target;
    char pad28[4];
    int ready;
} IdleGesture_s7;
typedef struct {
    signed char pad0;
    signed char player;
    char pad2[0x16 - 2];
    signed char state;
    char pad17[0x1c - 0x17];
    short timer;
    char pad1e[0x118 - 0x1e];
    WeightNode_s7 *nodes[2];
    char pad120[0x12c - 0x120];
    short mask;
    char pad12e[0x38f8 - 0x12e];
    IdleGesture_s7 gesture;
} IdleActor_s7;
/* Character action states restored by the function-map catch-up. */
#define B_s7(p, o) (*(signed char *)((char *)(p) + (o)))
#define H_s7(p, o) (*(short *)((char *)(p) + (o)))
#define L_s7(p, o) (*(int *)((char *)(p) + (o)))
#define F_s7(p, o) (*(float *)((char *)(p) + (o)))
#define P_s7(p, o) (*(char **)((char *)(p) + (o)))
typedef Vec3 Vec3_s7;


/* manual: initialize idle weights, then choose an action when the global gate opens. */

/* manual: two successive animations return to the default state after completion. */

/* manual: install the fixed gesture vector while updating the idle animation. */

/* manual: oscillate both limb angles, then fade the three render components in stages. */
/* manual: use typed object fields at the original offsets. */

/* manual: hold the animation for 198 frames before starting the limb-and-fade sequence. */

/* manual: choose one or both gesture targets, capture their position, and launch both phases. */

/* manual: initialize both animation weights and continue updating the idle state. */

/* manual: start the fourth animation variant and return to idle on completion. */

/* manual: coordinate a linked player's timed actions and clear its one-frame reference. */

/* manual: select the linked-action variant from the signed mode byte. */

/* manual: attach to one of the linked player's limbs and copy its current pose. */
/* manual: use typed object fields at the original offsets. */

/* manual: integrate the effect position and retire it after its animation completes. */

/* manual: four-state effect dispatcher including the restored integration state. */

/* manual: dispatch the four substates using the signed animation-state byte. */

/* manual: action dispatcher with an indirect four-entry fallback and weight reset. */

/* manual: keep a reciprocal link while the parent's active state remains two. */

/* manual: uniquely named tail thunk forwards its sole object parameter. */


/* manual: initialize idle weights, then choose an action when the global gate opens. */
void boss_idle_reset_and_choose_action(p) IdleActor_s7 *p;
{
    IdleGesture_s7 *g = &p->gesture;
    int action;

    switch (p->state) {
    case 0:
        actor_set_animation_pair(p, p->player, 0, 0, p->player, 0, 0);
        p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
            1.0f;
        p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
            1.0f;
        p->timer = boss_idle_tier_timers[boss_difficulty_tier_index()];
        p->mask = ~(1 << p->player);
        p->state++;
    case 1:
        anim_channels_update_playback(p);
        if (stage_control.phase < 5)
            return;
        if (!round_is_active_stage_three())
            return;
        if (round_mode_is_mode1_sub3_ev99()) {
            boss_actor_enter_action_mode(p, 7, 8);
        } else if (--p->timer <= 0) {
            switch (action = rand() % 8) {
            case 8:
                break;
            case 4:
                if (g->ready)
                    boss_actor_enter_action_mode(p, 7, 4);
                break;
            default:
                boss_actor_enter_action_mode(p, 7, action);
                break;
            }
            return;
        }
        anim_apply_root_motion_delta(p);
    }
}


/* manual: two successive animations return to the default state after completion. */
void boss_arc_intro_animation_tick(p) IdleActor_s7 *p;
{
    switch (p->state) {
    case 0:
        actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
        p->state++;
        effect_spawn_owner_vertical_arc(p, 0);
    case 1:
        if (anim_channels_update_playback(p)) {
            actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
            p->state++;
            return;
        }
        anim_apply_root_motion_delta(p);
        break;
    case 2:
        if (anim_channels_update_playback(p)) {
            boss_actor_enter_action_mode(p, 0, 0);
            boss_spawn_seven_part_construct(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        break;
    }
}


/* manual: install the fixed gesture vector while updating the idle animation. */
void boss_fixed_gesture_pose_tick(p) IdleActor_s7 *p;
{
    IdleGesture_s7 *g = &p->gesture;

    switch (p->state) {
    case 0:
        actor_set_animation_pair(p, p->player, 0, 0, p->player, 0, 0);
        player_voice_play(p, 11);
        p->state++;
    case 1:
        g->active = 2;
        g->target = boss_fixed_gesture_target;
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
    }
}
/* ---- section 8: s08.c ---- */
/* Character action states restored by the function-map catch-up. */
#define B_s8(p, o) (*(signed char *)((char *)(p) + (o)))
#define H_s8(p, o) (*(short *)((char *)(p) + (o)))
#define L_s8(p, o) (*(int *)((char *)(p) + (o)))
#define F_s8(p, o) (*(float *)((char *)(p) + (o)))
#define P_s8(p, o) (*(char **)((char *)(p) + (o)))
typedef Vec3 Vec3_s8;
typedef struct {
    char pad[124];
    int angle;
    char tail[16];
} Limb_s8;


/* manual: oscillate both limb angles, then fade the three render components in stages. */
/* manual: use typed object fields at the original offsets. */
void actor_tick_limb_gesture_fade(char *p)
{
    float wave;
    struct {
        char pad_0[23];
        signed char field_17;
        char pad_18[8];
        short field_20;
        short field_22;
        char pad_24[136];
        short field_ac;
        char pad_ae[6];
        float field_b4;
        float field_b8;
        float field_bc;
        char pad_c0[936];
        Limb_s8 limb[4];
    } *fields = (void *)p;
    int angle;
    switch (fields->field_17) {
    case 0:
        fields->limb[2].angle = 0;
        fields->limb[3].angle = 0;
        fields->field_20 = 0;
        fields->field_22 = 60;
        ++fields->field_17;
    case 1:
        wave = math_cos_angle16(((int)fields->field_20) << 12);
        angle = (int)(wave * 16384.0f);
        (*(fields->limb + 2)).angle = 16384 - angle;
        fields->limb[3].angle = angle - 16384;
        ++fields->field_20;
        if (fields->field_20 >= 4) {
            player_voice_play((char *)fields, 37);
            ++fields->field_17;
        }
        anim_channels_update_playback((char *)fields);
        anim_apply_root_motion_delta((char *)fields);
        break;
    case 2:
        angle = (wave = math_cos_angle16(((int)fields->field_20) << 12),
                 (int)((((float)fields->field_22 / 60.0f) * wave) * 5461.0f));
        fields->limb[2].angle = 16384 - angle;
        fields->limb[3].angle = angle - 16384;
        ++fields->field_20;
        --fields->field_22;
        if (fields->field_22 < 0) {
            fields->field_22 = 0;
            ++fields->field_17;
            fields->field_ac |= 512;
            fields->field_b4 = fields->field_b8 = fields->field_bc = 1.0f;
        }
        anim_channels_update_playback((char *)fields);
        anim_apply_root_motion_delta((char *)fields);
        break;
    case 3:
        if (anim_channels_update_playback((char *)fields)) {
            ++fields->field_17;
            return;
        }
        anim_apply_root_motion_delta((char *)fields);
        break;
    case 4:
        fields->field_b4 -= 0.020833334f;
        if (!(fields->field_b4 > 0.0f)) {
            fields->field_b4 = 0.0f;
            ++fields->field_17;
        }
        break;
    case 5:
        fields->field_b8 -= 0.013888889f;
        if (!(fields->field_b8 > 0.0f)) {
            fields->field_b8 = 0.0f;
            ++fields->field_17;
        }
        break;
    case 6:
        fields->field_bc -= 0.00625f;
        if (!(fields->field_bc > 0.4f)) {
            fields->field_bc = 0.4f;
            ++fields->field_17;
        }
        break;
    default:
        return;
    }
}

/* manual: hold the animation for 198 frames before starting the limb-and-fade sequence. */
void actor_tick_limb_gesture_delay(p) char *p;
{
    struct {
        char pad0[1];
        signed char id;
        char pad2[20];
        signed char state, phase;
        char pad18[4];
        short timer;
        char pad1e[0x12e - 0x1e];
        short field_12e;
        char pad130[0x445 - 0x130];
        signed char field_445;
        char pad446[0x374b - 0x446];
        signed char field_374b;
        char pad374c[0x3830 - 0x374c];
        short field_3830;
    } *fields = (void *)p;
    switch (fields->state) {
    case 0:
        actor_set_animation_pair((char *)fields, fields->id, 6, 4, fields->id, 6, 4);
        fields->phase = 0;
        ++fields->state;
        fields->timer = 198;
        fields->field_445 = 0;
        fields->field_3830 = 0;
        fields->field_12e = 0;
    case 1:
        fields->field_374b = 1;
        if (fields->timer < 0) {
            actor_tick_limb_gesture_fade((char *)fields);
            return;
        }
        --fields->timer;
        anim_channels_update_playback((char *)fields);
        anim_apply_root_motion_delta((char *)fields);
    }
}

/* from src/game_handwrite55.c */
typedef Vec3 EffectOffset;
typedef struct {
    char pad[28];
    EffectOffset position;
} EffectTarget_s8;
extern EffectOffset boss_hand_orb_offsets[];
void actor_spawn_limb_gesture_effects(parent, side) char *parent;
int side;
{
    char *frame;
    EffectTarget_s8 *target = (EffectTarget_s8 *)(parent + 0x38f8);
    EffectOffset offset;
    frame = (*((char **)(parent + ((side == 0) ? (0xe4) : (0xf4))))) + 40;
    offset = boss_hand_orb_offsets[side];
    effect_spawn_targeting_orb(parent, frame, &offset, (char *)&target->position, 0);
    offset.z += 50.0f;
    effect_spawn_targeting_orb(parent, frame, &offset, (char *)&target->position, 1);
    offset.z -= 130.0f;
    effect_spawn_targeting_orb(parent, frame, &offset, (char *)&target->position, 2);
}
/* ---- section 9: s09.c ---- */
extern int boss_gesture_mode_animations[][2];
/* Character action states restored by the function-map catch-up. */
#define B_s9(p, o) (*(signed char *)((char *)(p) + (o)))
#define H_s9(p, o) (*(short *)((char *)(p) + (o)))
#define L_s9(p, o) (*(int *)((char *)(p) + (o)))
#define F_s9(p, o) (*(float *)((char *)(p) + (o)))
#define P_s9(p, o) (*(char **)((char *)(p) + (o)))
typedef Vec3 Vec3_s9;


/* manual: initialize idle weights, then choose an action when the global gate opens. */

/* manual: two successive animations return to the default state after completion. */

/* manual: install the fixed gesture vector while updating the idle animation. */

/* manual: oscillate both limb angles, then fade the three render components in stages. */
/* manual: use typed object fields at the original offsets. */

/* manual: hold the animation for 198 frames before starting the limb-and-fade sequence. */

/* manual: choose one or both gesture targets, capture their position, and launch both phases. */

/* manual: initialize both animation weights and continue updating the idle state. */

/* manual: start the fourth animation variant and return to idle on completion. */

/* manual: coordinate a linked player's timed actions and clear its one-frame reference. */

/* manual: select the linked-action variant from the signed mode byte. */

/* manual: attach to one of the linked player's limbs and copy its current pose. */
/* manual: use typed object fields at the original offsets. */

/* manual: integrate the effect position and retire it after its animation completes. */

/* manual: four-state effect dispatcher including the restored integration state. */

/* manual: dispatch the four substates using the signed animation-state byte. */

/* manual: action dispatcher with an indirect four-entry fallback and weight reset. */

/* manual: keep a reciprocal link while the parent's active state remains two. */

/* manual: uniquely named tail thunk forwards its sole object parameter. */


/* manual: choose one or both gesture targets, capture their position, and launch both phases. */
typedef struct GestureLimb_s9 {
    char pad0[40];
    Vec3_s9 position;
    char pad34[0x8c - 0x34];
    float pitch;
    char pad90[4];
    float sx;
    float sy;
} GestureLimb_s9;
typedef struct {
    char pad0[24];
    signed char choices[2];
    signed char active;
    signed char choice;
    Vec3_s9 target;
} Gesture_s9;
typedef struct {
    signed char pad0;
    signed char player;
    char pad2[0x16 - 2];
    signed char state;
    signed char step;
    char pad18[0x1b - 0x18];
    signed char stage;
    short timer;
    short timer2;
    short sel;
    char pad22[0xe4 - 0x22];
    GestureLimb_s9 *limb_a;
    char pade8[0xf4 - 0xe8];
    GestureLimb_s9 *limb_b;
    char padf8[0x118 - 0xf8];
    GestureLimb_s9 *node_a;
    GestureLimb_s9 *node_b;
    char pad120[0x38f8 - 0x120];
    Gesture_s9 gesture;
} GestureActor_s9;

void boss_gesture_attack_sequence_tick(p, mode) GestureActor_s9 *p;
int mode;
{
    Gesture_s9 *g = &p->gesture;

    switch (p->state) {
    case 0:
        actor_set_animation_pair(p, p->player, 1, boss_gesture_mode_animations[mode][0], p->player,
                                 1, boss_gesture_mode_animations[mode][0]);
        if (mode < 2)
            g->choice = g->choices[mode];
        else
            g->choice = g->choices[rand() % 2];
        p->state++;
    case 1:
        g->active = 1;
        if (!anim_channels_update_playback(p))
            break;
        p->timer = 15;
        player_voice_play(p, 33);
        switch (mode) {
        case 0:
            effect_spawn_spinning_attachment(p, 0, 60, &p->limb_a->position,
                                             &boss_hand_orb_offsets[0]);
            break;
        case 1:
            effect_spawn_spinning_attachment(p, 1, 60, &p->limb_b->position,
                                             &boss_hand_orb_offsets[1]);
            break;
        case 2:
            effect_spawn_spinning_attachment(p, 0, 60, &p->limb_a->position,
                                             &boss_hand_orb_offsets[0]);
            effect_spawn_spinning_attachment(p, 1, 60, &p->limb_b->position,
                                             &boss_hand_orb_offsets[1]);
            break;
        }
        p->state++;
        return;
    case 2:
        g->active = 1;
        anim_channels_update_playback(p);
        if (--p->timer > 0)
            break;
        p->timer = 15;
        g->target = *(Vec3_s9 *)&player_table[g->choice].position;
        g->target.y = player_table[g->choice].ground_y;
        p->state++;
        return;
    case 3:
        g->active = 1;
        anim_channels_update_playback(p);
        if (--p->timer > 0)
            break;
        p->timer = 30;
        player_voice_play(p, 34);
        switch (mode) {
        case 0:
            actor_spawn_limb_gesture_effects(p, 0);
            break;
        case 1:
            actor_spawn_limb_gesture_effects(p, 1);
            break;
        case 2:
            actor_spawn_limb_gesture_effects(p, 0);
            actor_spawn_limb_gesture_effects(p, 1);
            break;
        }
        p->state++;
        return;
    case 4:
        g->active = 1;
        anim_channels_update_playback(p);
        if (--p->timer <= 0) {
            actor_set_animation_pair(p, p->player, 1, boss_gesture_mode_animations[mode][1],
                                     p->player, 1, boss_gesture_mode_animations[mode][1]);
            p->state++;
            return;
        }
        break;
    default:
        if (anim_channels_update_playback(p)) {
            boss_actor_enter_action_mode(p, 0, 0);
            return;
        }
        break;
    }
    anim_apply_root_motion_delta(p);
}
#undef player_table
#undef boss_hand_orb_offsets
/* ---- section 10: s10.c ---- */


int boss_opponent_slot_is_targetable(index, player)
int index;
int player;
{
    ReserveActor_s1 *a = &player_table[index];

    if (index == player)
        return -1;
    if (!a->alive)
        return -1;
    if (!(a->reserve > 0.0f))
        return -1;
    return 0;
}
#undef player_table
/* ---- section 11: s11.c ---- */
extern Vec3_s9 boss_hand_orb_targets[2][5];
#include "ps2_actor.h"
/* Player action states in the 0c0b49c8 family: a held-by-partner pose, an effect-line burst,
   a multi-phase charge-and-strike sequence and their helpers. */
#define B_s11(p, o) (*(signed char *)((p) + (o)))
#define H_s11(p, o) (*(short *)((p) + (o)))
#define W_s11(p, o) (*(int *)((p) + (o)))
#define F_s11(p, o) (*(float *)((p) + (o)))
#define V_s11(p, o) (*(Vec3_s11 *)((p) + (o)))

typedef Vec3 Vec3_s11;

/* Player blocks: four of them, 0x3938 bytes apart. */
#define PLAYERS_s11 ((unsigned int)player_table)
#define PLAYER_SIZE_s11 0x3938


/* manual: held by the partner at 0x3770 (kind 2): play animation 51, then follow 30 units in front of it. */

/* manual: five effect lines for hand `side` (0/1), from the table at 0c1c6810 to the points at 0c1c6828. */

/* manual: charge sequence: animation, sparks on both hands, lock on a random partner, effect lines, strike. */

/* Both animation objects have four blend/scale components to reset. */
#define RESET_BLEND_s11(p)                            \
    {                                                 \
        int a = W_s11(p, 0x118), b = W_s11(p, 0x11c); \
        F_s11(b, 0xa0) = 1.0f;                        \
        F_s11(b, 0x9c) = 1.0f;                        \
        F_s11(a, 0xa0) = 1.0f;                        \
        F_s11(a, 0x9c) = 1.0f;                        \
        b = W_s11(p, 0x11c);                          \
        a = W_s11(p, 0x118);                          \
        F_s11(b, 0x98) = 1.0f;                        \
        F_s11(a, 0x98) = 1.0f;                        \
        F_s11(b, 0x94) = 1.0f;                        \
        F_s11(a, 0x94) = 1.0f;                        \
    }

/* Above a live target object at 0x377c and within 200 units of the point at 0x380c, close a sixth of the gap. */
#define DRIFT_TO_TARGET_s11(p)                                                            \
    if (*(char *)W_s11(p, 0x377c) == 0 && collision_body_rising(W_s11(p, 0x377c)) &&      \
        F_s11(p, 44) > F_s11(p, 0x3810)) {                                                \
        float dx = F_s11(p, 40) - F_s11(p, 0x380c), dz = F_s11(p, 48) - F_s11(p, 0x3814); \
        if (math_signed_sqrt(dx * dx + dz * dz) < 200.0f) {                               \
            F_s11(p, 40) += (F_s11(p, 0x380c) - F_s11(p, 40)) / 6.0f;                     \
            F_s11(p, 48) += (F_s11(p, 0x3814) - F_s11(p, 48)) / 6.0f;                     \
        }                                                                                 \
    }

/* manual: airborne: move, on landing animation 17 and state 4; drift onto the target; on the trigger animation 5. */

/* manual: on landing go to state 3; drift onto the target; on the trigger animation 6 and a hop (20 up, -1 gravity). */

/* manual: knocked flying: trail effect every 4th frame, move; when the timer ends or it lands, bounce (scale 5, halve speed) or fall back. */
/* manual: use typed fields and retain shared values between calls. */


/* manual: five effect lines for hand `side` (0/1), from the table at 0c1c6810 to the points at 0c1c6828. */
void boss_spawn_hand_targeting_orb_fan(GestureActor_s9 *p, int side)
{
    EffectOffset from;
    Vec3_s9 to;
    GestureActor_s9 *actor = p;
    char *frame = (*(char **)((char *)actor + (side == 0 ? 0xe4 : 0xf4))) + 40;
    Vec3_s9 *pt = boss_hand_orb_targets[side];
    EffectOffset *base_src = &boss_hand_orb_offsets[side];
    EffectOffset *src = base_src;
    int i;

    for (i = 0; i < 5; i++) {
        GestureActor_s9 *target = actor;
        from = *src;
        to = *pt++;
        effect_spawn_targeting_orb(target, frame, &from, &to, 16);
        from.z += 50.0f;
        to.x += 50.0f;
        effect_spawn_targeting_orb(target, frame, &from, &to, 1);
        from.z -= 130.0f;
        to.x += 50.0f;
        effect_spawn_targeting_orb(target, frame, &from, &to, 2);
    }
}


/* manual: charge sequence: animation, sparks on both hands, lock on a random partner, effect lines, strike. */
void boss_dual_hand_orb_charge_tick(p) GestureActor_s9 *p;
{
    Gesture_s9 *g = &p->gesture;
    int mode = 2;
    int i;

    switch (p->state) {
    case 0:
        actor_set_animation_pair(p, p->player, 1, boss_gesture_mode_animations[mode][0], p->player,
                                 1, boss_gesture_mode_animations[mode][0]);
        /* Shared case-0 prologue with sibling boss_gesture_attack_sequence_tick(p, mode); SHCPEP strips the mode<2 branch after SHCGEN sets avoid=R3. */
        if (mode < 2)
            g->choice = g->choices[mode];
        else
            g->choice = g->choices[rand() % 2];
        g->active = 1;
        p->state++;
        p->step = 0;
    case 1:
        switch (p->step) {
        case 0:
            if (anim_channels_update_playback(p)) {
                p->timer = 135;
                p->timer2 = 20;
                player_voice_play(p, 33);
                effect_spawn_spinning_attachment(p, 0, 60, &p->limb_a->position,
                                                 &boss_hand_orb_offsets[0]);
                effect_spawn_spinning_attachment(p, 1, 60, &p->limb_b->position,
                                                 &boss_hand_orb_offsets[1]);
                p->step++;
            }
            break;
        case 1:
            anim_channels_update_playback(p);
            if (--p->timer2 <= 0) {
                p->timer2 = 20;
                effect_spawn_spinning_attachment(p, 0, 60, &p->limb_a->position,
                                                 &boss_hand_orb_offsets[0]);
                effect_spawn_spinning_attachment(p, 1, 60, &p->limb_b->position,
                                                 &boss_hand_orb_offsets[1]);
            }
            if (--p->timer > 0)
                return;
            p->timer = 15;
            p->state++;
            p->step = 0;
            return;
        }
        break;
    case 2:
        g->active = 1;
        anim_channels_update_playback(p);
        if (--p->timer > 0)
            break;
        p->timer = 15;
        g->target = *(Vec3_s9 *)&player_table[g->choice].position;
        g->target.y = player_table[g->choice].ground_y;
        p->state++;
        return;
    case 3:
        g->active = 1;
        anim_channels_update_playback(p);
        if (--p->timer > 0)
            break;
        p->timer = 40;
        player_voice_play(p, 34);
        boss_spawn_hand_targeting_orb_fan(p, 0);
        boss_spawn_hand_targeting_orb_fan(p, 1);
        p->state++;
        return;
    case 4:
        g->active = 1;
        anim_channels_update_playback(p);
        if (--p->timer <= 0) {
            actor_set_animation_pair(p, p->player, 1, boss_gesture_mode_animations[mode][1],
                                     p->player, 1, boss_gesture_mode_animations[mode][1]);
            p->state++;
            for (i = 0; i < 4; i++) {
                if (boss_opponent_slot_is_targetable(i, p->player) == 0)
                    actor_hit_ko_self_by_index(&player_table[i], 18);
            }
            return;
        }
        break;
    default:
        if (!anim_channels_update_playback(p))
            break;
        boss_actor_enter_action_mode(p, 0, 0);
        return;
    }
    anim_apply_root_motion_delta(p);
}
#undef player_table
#undef boss_hand_orb_offsets
/* ---- section 12: s12.c ---- */
extern Vec3_s9 boss_gesture_target_points[];


void boss_gesture_select_random_target_point(p) GestureActor_s9 *p;
{
    Gesture_s9 *g = &p->gesture;

    p->sel = (unsigned int)rand() % 5;
    g->target = boss_gesture_target_points[p->sel];
}
/* ---- section 13: s13.c ---- */
extern int boss_taunt_sweep_animations[][2];
extern char boss_limb_action_durations[];
typedef struct {
    char *part[16];
    char padding[0x3938 - 64];
} PlayerParts_s18;
extern PlayerParts_s18 player_table_node0[];
extern char player_table_node8[];
/* Character action states (third block): staged state machines on the state byte +22 (and
   sub-state +23), frame counters +28/+30/+32/+34, the gesture block at +0x38f8, the limb node
   pointers +0x118/+0x11c and the node array at +0x468 (stride 0x90). */
#define B_s13(p, o) (*(signed char *)((char *)(p) + (o)))
#define H_s13(p, o) (*(short *)((char *)(p) + (o)))
#define W_s13(p, o) (*(int *)((char *)(p) + (o)))
#define F_s13(p, o) (*(float *)((char *)(p) + (o)))
#define P_s13(p, o) (*(char **)((char *)(p) + (o)))

typedef Vec3 Vec3_s13;
typedef struct {
    int a, b;
} Pair_s13;

#define PLAYER_OBJ_P1_s13 \
    ((char *)((unsigned int)player_table_node8)) /* per-player object pointer, stride 0x3938 */
#define PLAYER_OBJ_P0_s13 ((char *)((unsigned int)player_table_node0))
#define MOVE_TABLE_A_s13 ((Pair_s13 *)((unsigned int)boss_taunt_sweep_animations))
#define TIME_TABLE_s13 ((Pair_s13 *)((unsigned int)boss_limb_action_durations))
#define NODE_s13(e, i) ((char *)(e) + 0x468 + (i)*0x90)

/* manual: four-stage taunt: pick a gesture, spin up effects, then loop or finish on the table move. */

/* manual: charge loop: counts up (blinking effect past 125), holds, waits for the arm to reach 91, then winds down. */

/* manual: grab attempt with move a5: on a catch (+0x131 and actor_find_tagged_opponent_b) binds the caught player and starts the hold. */

/* manual: pose with a random gesture, then a timed hold that pulses an effect every 4 frames. */

/* manual: sub-state machine on +23 animating nodes 2..5 of the +0x468 array (sine sweeps, scale pulse). */

/* manual: timed pose: duration from the per-mode table (player_count_active_flags >= 2 picks the second column), node animation, end move. */

/* manual: two-stage recover: move 4/0, then on anim end move 6/4 with the spin cleared and the limb scale set to 60. */


#undef PLAYER_OBJ_P1_s13
#define PLAYER_OBJ_P1_s13 \
    ((char *)((unsigned int)player_table_node8)) /* per-player object pointer, stride 0x3938 */
#undef PLAYER_OBJ_P0_s13
#define PLAYER_OBJ_P0_s13 ((char *)((unsigned int)player_table_node0))
#undef MOVE_TABLE_A_s13
#define MOVE_TABLE_A_s13 ((Pair_s13 *)((unsigned int)boss_taunt_sweep_animations))
#undef TIME_TABLE_s13
#define TIME_TABLE_s13 ((Pair_s13 *)((unsigned int)boss_limb_action_durations))
#undef NODE_s13
#define NODE_s13(e, i) ((char *)(e) + 0x468 + (i)*0x90)

/* manual: four-stage taunt: pick a gesture, spin up effects, then loop or finish on the table move. */
void boss_taunt_and_target_sweep_tick(p) GestureActor_s9 *p;
{
    Gesture_s9 *g = &p->gesture;
    Vec3_s9 v;

    switch (p->state) {
    case 0:
        actor_set_animation_pair(p, p->player, 1, 9, p->player, 1, 9);
        p->timer2 = 5;
        p->sel = 0;
        p->stage = 0;
        g->choice = g->choices[rand() % 2];
        p->state++;
    case 1:
        g->active = 1;
        if (anim_channels_update_playback(p)) {
            actor_set_animation_pair(p, p->player, 1, 10, p->player, 1, 10);
            player_voice_play(p, 35);
            actor_dual_model_effect_spawn(p, 0);
            actor_dual_model_effect_spawn(p, 15);
            actor_dual_model_effect_spawn(p, 30);
            effect_spawn_boss_linked_fade_model(p);
            p->stage = 1;
            p->timer = 60;
            boss_gesture_select_random_target_point(p);
            g->active = 2;
            p->state++;
            effect_spawn_target_segment_sequence(p, 0);
            return;
        }
        break;
    case 2:
        g->active = 2;
        anim_channels_update_playback(p);
        if (--p->timer <= 0) {
            actor_set_animation_pair(p, p->player, 1, boss_taunt_sweep_animations[p->sel][0],
                                     p->player, 1, boss_taunt_sweep_animations[p->sel][0]);
            p->timer = 0;
            effect_anchored_model_trio_spawn(p, p->timer);
            p->state++;
            return;
        }
        break;
    case 3:
        g->active = 2;
        if (p->timer == 0 && p->node_a->pitch >= 15.0f) {
            p->timer = 1;
            matrix_extract_origin_thunk(&player_table[p->player].limb_a->position, &v);
            camera_all_slots_start_shake(2, 20, 256, 30, 0);
            effect_owner_model_trio_spawn(p);
        }
        if (anim_channels_update_playback(p) && p->timer != 0) {
            p->timer2--;
            if (p->timer2 > 0) {
                actor_set_animation_pair(p, p->player, 1, 10, p->player, 1, 10);
                p->node_a->sx = p->node_a->sy = 30.0f;
                p->node_b->sx = p->node_b->sy = 30.0f;
                p->timer = 45;
                boss_gesture_select_random_target_point(p);
                p->state--;
                effect_spawn_target_segment_sequence(p, 0);
            } else {
                actor_set_animation_pair(p, p->player, 1, boss_taunt_sweep_animations[p->sel][1],
                                         p->player, 1, boss_taunt_sweep_animations[p->sel][1]);
                p->state++;
                p->stage = 2;
            }
            return;
        }
        break;
    case 4:
        if (!anim_channels_update_playback(p))
            break;
        boss_actor_enter_action_mode(p, 0, 0);
        return;
    default:
        return;
    }
    anim_apply_root_motion_delta(p);
}
/* ---- section 14: s14.c ---- */
/* Character action states (third block): staged state machines on the state byte +22 (and
   sub-state +23), frame counters +28/+30/+32/+34, the gesture block at +0x38f8, the limb node
   pointers +0x118/+0x11c and the node array at +0x468 (stride 0x90). */
typedef struct {
    signed char padding_00;
    signed char player;
    char padding_02[20];
    signed char state;
    char padding_17[5];
    short timer;
    char padding_1e[0x118 - 0x1e];
    ModelBlend *limb;
    char padding_11c[0x131 - 0x11c];
    signed char contact;
    char padding_132[0x3728 - 0x132];
    signed char grab_move;
    char padding_3729;
    signed char grabbed_player;
    char padding_372b[0x38f8 - 0x372b];
    char gesture_storage;

} ChargeActor;

typedef struct {
    char padding[24];
    signed char choices[2];
    signed char active;
    signed char choice;
} Gesture_s14;


typedef Vec3 Vec3_s14;

#define PLAYER_OBJ_P0_s14 ((char *)((unsigned int)player_table_node0))

/* manual: charge loop: counts up (blinking effect past 125), holds, waits for the arm to reach 91, then winds down. */
void actor_update_flame_charge(e) ChargeActor *e;
{
    switch (e->state) {
    case 0:
        actor_set_animation_pair(e, e->player, 1, 6, e->player, 1, 6);
        e->timer = 0;
        e->state++;
    case 1:
        e->timer++;
        if (e->timer > 125 && (e->timer & 1))
            effect_spawn_offset_trail_puff(e);
        if (anim_channels_update_playback(e)) {
            e->timer = 60;
            e->state++;
            return;
        }
        break;
    case 2:
        if (e->timer > 10 && (e->timer & 1))
            effect_spawn_offset_trail_puff(e);
        anim_channels_update_playback(e);
        if (--e->timer <= 0) {
            actor_set_animation_pair(e, e->player, 1, 7, e->player, 1, 7);
            e->state++;
            return;
        } else {
            break;
        }
    case 3:
        anim_channels_update_playback(e);
        if (e->limb->frame < 91.0f) {
            break;
        } else {
            e->timer = 25;
            effect_rising_flame_column_spawn(e);
            e->state++;
            return;
        }
    case 4:
        anim_channels_update_playback(e);
        if (--e->timer <= 0) {
            actor_set_animation_pair(e, e->player, 1, 8, e->player, 1, 8);
            e->state++;
            return;
        }
        break;
    default:
        if (anim_channels_update_playback(e) != 0) {
            boss_actor_enter_action_mode(e, 0, 0);
            return;
        }
    }
    anim_apply_root_motion_delta(e);
}

/* manual: grab attempt with move a5: on a catch (+0x131 and actor_find_tagged_opponent_b) binds the caught player and starts the hold. */
void actor_update_grab_attempt(e, move) register ChargeActor *e;
register int move;
{
    Vec3_s14 v;
    register int n;
    unsigned int player;

    switch (e->state) {
    case 0:
        actor_set_animation_pair(e, e->player, 5, move, e->player, 5, move);
        e->timer = 0;
        e->state++;
    case 1:
        if (anim_channels_update_playback(e))
            goto restore;
        if (e->contact != 0 && actor_find_tagged_opponent_b(e) != 0) {
            e->contact = 0;
            if (0 != (n = boss_find_grabbable_opponent_slot(e))) {
                player = (unsigned int)n - 1U;
                e->grabbed_player = player;
                e->grab_move = move;
                boss_actor_enter_action_mode(e, 33, 0);
                matrix_extract_origin_thunk(player_table_node0[n - 1].part[0] + 40, &v);
                effect_particle_burst_at_transform(&v, (char *)e + 52, player, 2);
                player_sfx_play_mapped((signed char)player, 0);
                break;
            }
        }
        goto advance;
    case 2:
        if (anim_channels_update_playback(e)) {
        restore:
            boss_actor_enter_action_mode(e, 0, 0);
            return;
        }
    advance:
        anim_apply_root_motion_delta(e);
        return;
    }
}

/* manual: pose with a random gesture, then a timed hold that pulses an effect every 4 frames. */
void actor_update_random_gesture(e) ChargeActor *e;
{
    Gesture_s14 *g = (Gesture_s14 *)((char *)e + 0x38f8);

    switch (e->state) {
    case 0:
        actor_set_animation_pair(e, e->player, 1, 21, e->player, 1, 21);
        g->choice = g->choices[rand() % 2];
        e->state++;
    case 1:
        g->active = 1;
        if (anim_channels_update_playback(e)) {
            e->timer = 20;
            player_voice_play(e, 36);
            e->state++;
            return;
        }
        break;
    case 2:
        g->active = 1;
        anim_channels_update_playback(e);
        anim_apply_root_motion_delta(e);
        if ((e->timer & 3) == 0)
            effect_spawn_wandering_model(e, 0);
        if (--e->timer > 0)
            return;
        actor_set_animation_pair(e, e->player, 1, 22, e->player, 1, 22);
        e->state++;
        return;
    default:
        if (!anim_channels_update_playback(e))
            break;
        boss_actor_enter_action_mode(e, 0, 0);
        return;
    }
    anim_apply_root_motion_delta(e);
}
/* ---- section 15: s15.c ---- */
/* manual: use the object field types and offsets directly. */

/* manual: use the object field types and offsets directly. */

/* manual: use the object field types and offsets directly. */

/* manual: keep the two date records in their native eight-byte layout. */

/* manual: walk the active list with one node and retain the original result. */


void boss_special_attack_variant_dispatch(e) char *e;
{
    switch (e[0x3732]) {
    case 0:
        boss_gesture_attack_sequence_tick(e, 0);
        break;
    case 1:
        boss_gesture_attack_sequence_tick(e, 1);
        break;
    case 2:
        boss_gesture_attack_sequence_tick(e, 2);
        break;
    case 3:
        boss_taunt_and_target_sweep_tick(e);
        break;
    case 4:
        actor_update_flame_charge(e);
        break;
    case 5:
        actor_update_grab_attempt(e, 0);
        break;
    case 6:
        actor_update_grab_attempt(e, 1);
        break;
    case 7:
        actor_update_random_gesture(e);
        break;
    case 8:
        boss_dual_hand_orb_charge_tick(e);
        break;
    }
}
/* ---- section 16: s16.c ---- */
/* Hand-written state dispatch, object transitions, and effect updates. */
#define B_s16(p, o) (*(signed char *)((char *)(p) + (o)))
#define U_s16(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define H_s16(p, o) (*(short *)((char *)(p) + (o)))
#define W_s16(p, o) (*(int *)((char *)(p) + (o)))
#define F_s16(p, o) (*(float *)((char *)(p) + (o)))

#define player_table ((int *)player_table)
#undef player_table
#define player_table ((char *)player_table)


/* manual: preserve the timer fallthrough and independent fade-in/fade-out substates. */
/* manual: use typed object fields at the original offsets. */

/* manual: dispatch the repaired function entries using the object's state bytes. */

/* manual: forward each animation substate to its now-catalogued entry. */

/* manual: initialize both model scales and the next state only when animation finishes. */

/* manual: collision and countdown jointly choose the next animation or timeout state. */

/* manual: retain the owner position copy, model reset, and unfinished-animation tail call. */
/* manual: use typed object fields at the original offsets. */

/* manual: the compact dispatcher forwards only the object to each behavior. */

/* manual: route the five behavior families after the boundary split. */

/* manual: both outcomes of the original redundant conditional reach the same tail call. */

/* manual: use named entries for the three substates and leave other states idle. */

/* manual: update the selected effect position with the original separate float operations. */

/* manual: follow the three-stage effect envelope and register its owner on every non-tail path. */
/* manual: use typed object fields at the original offsets. */


/* manual: route the five behavior families after the boundary split. */
void boss_limb_behavior_mode_dispatch(p) char *p;
{
    switch (B_s16(p, 0x3739)) {
    case 0:
        boss_group_four_voice_action_tick(p);
        break;
    case 1:
        actor_update_timed_limb_action(p);
        break;
    case 2:
        actor_play_group_four_intro(p);
        break;
    case 4:
        boss_idle_reset_node_scales_tick(p);
        break;
    default:
        actor_update_limb_timeline(p);
        break;
    }
}
#undef player_table
/* ---- section 17: s17.c ---- */
/* Character action states restored by the function-map catch-up. */
#define B_s17(p, o) (*(signed char *)((char *)(p) + (o)))
#define H_s17(p, o) (*(short *)((char *)(p) + (o)))
#define L_s17(p, o) (*(int *)((char *)(p) + (o)))
#define F_s17(p, o) (*(float *)((char *)(p) + (o)))
#define P_s17(p, o) (*(char **)((char *)(p) + (o)))


/* manual: initialize idle weights, then choose an action when the global gate opens. */

/* manual: two successive animations return to the default state after completion. */

/* manual: install the fixed gesture vector while updating the idle animation. */

/* manual: oscillate both limb angles, then fade the three render components in stages. */
/* manual: use typed object fields at the original offsets. */

/* manual: hold the animation for 198 frames before starting the limb-and-fade sequence. */

/* manual: choose one or both gesture targets, capture their position, and launch both phases. */

/* manual: initialize both animation weights and continue updating the idle state. */

/* manual: start the fourth animation variant and return to idle on completion. */

/* manual: coordinate a linked player's timed actions and clear its one-frame reference. */

/* manual: select the linked-action variant from the signed mode byte. */

/* manual: attach to one of the linked player's limbs and copy its current pose. */
/* manual: use typed object fields at the original offsets. */

/* manual: integrate the effect position and retire it after its animation completes. */

/* manual: four-state effect dispatcher including the restored integration state. */

/* manual: dispatch the four substates using the signed animation-state byte. */

/* manual: action dispatcher with an indirect four-entry fallback and weight reset. */

/* manual: keep a reciprocal link while the parent's active state remains two. */

/* manual: uniquely named tail thunk forwards its sole object parameter. */


/* manual: initialize both animation weights and continue updating the idle state. */
void boss_idle_reset_node_scales_tick(p) IdleActor_s7 *p;
{
    switch (p->state) {
    case 0:
        actor_set_animation_pair(p, p->player, 0, 0, p->player, 0, 0);
        p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
            1.0f;
        p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
            1.0f;
        p->state++;
    case 1:
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
    }
}


/* manual: start the fourth animation variant and return to idle on completion. */
void boss_group_four_voice_action_tick(p) IdleActor_s7 *p;
{
    switch (p->state) {
    case 0:
        actor_set_animation_pair(p, p->player, 4, 3, p->player, 4, 3);
        player_voice_play(p, 6);
        p->state++;
    case 1:
        if (anim_channels_update_playback(p)) {
            boss_actor_enter_action_mode(p, 0, 0);
            return;
        }
        anim_apply_root_motion_delta(p);
    }
}
/* ---- section 18: s18.c ---- */
typedef struct {
    char pad0[6];
    short flags;
    char pad8[0x74 - 8];
    float height;
    int pitch, yaw;
    char pad80[4];
    float sx, sy, sz;
} MotionNode_s18;
typedef struct CanonActor_s18 {
    unsigned char _l3p0[0x1];
    signed char player; /* +0x01 */
    unsigned char _l3p1[0x14];
    signed char phase_16; /* +0x16 */
    signed char step; /* +0x17 */
    unsigned char _l3p2[0x4];
    short timer; /* +0x1C */
    unsigned char _l3p3[0x2];
    short delay; /* +0x20 */
    short index; /* +0x22 */
    unsigned char _l3p4[0xF4];
    char *models[2]; /* +0x118 */
    unsigned char _l3p5[0xA];
    short angles[3]; /* +0x12A */
    unsigned char _l3p6[0x315];
    signed char flag_445; /* +0x445 */
    unsigned char pad446[0x468 - 0x446];
    MotionNode_s18 nodes[30];
    unsigned char pad1548[0x3728 - 0x468 - 30 * 0x90];
    signed char state; /* +0x3728 */
    signed char kind_3729;
    unsigned char _l3p8[0x46];
    char *partner; /* +0x3770 */
    unsigned char _l3p9[0x158];
    int timeline_events; /* +0x38CC */
    int timeline_index; /* +0x38D0 */
    int timeline_count; /* +0x38D4 */
} CanonActor_s18;
typedef ModelPartMotion CanonModel_s18;
typedef struct {
    int a, b;
} Pair_s18;
extern signed char actor_carried_alignment_parts[];
#define boss_limb_action_durations ((Pair_s18 *)boss_limb_action_durations)
typedef Vec3 F3_Vec3_s18;
#undef B
#undef H
#undef W
#undef F
#undef P
#undef TIME_TABLE
#undef NODE
void actor_tick_limb_motion(e) CanonActor_s18 *e;
{
    float s;

    int a;
    MotionNode_s18 *n5;

    switch ((((CanonActor_s18 *)(e))->step)) {
    default:
        return;
    case 0:
        e->nodes[2].yaw = 0;
        e->nodes[3].yaw = 0;
        e->nodes[4].pitch = 0;
        e->nodes[4].height = 80.42411041259766f;
        (((CanonActor_s18 *)(e))->delay) = 0;
        (((CanonActor_s18 *)(e))->index) = 60;
        e->nodes[5].flags = 31;
        e->nodes[5].pitch = -16384;
        e->nodes[5].sx = e->nodes[5].sy = 1.0f;
        e->nodes[5].sz = 1.0f;
        (((CanonActor_s18 *)(e))->step)++;
    case 1:
        s = math_cos_angle16((((CanonActor_s18 *)(e))->delay) << 12);
        a = (int)(s * 16384.0f);
        e->nodes[2].yaw = 0x4000 - a;
        e->nodes[3].yaw = a + -16384;
        (((CanonActor_s18 *)(e))->delay)++;
        if (e->delay >= 4) {
            player_voice_play(e, 37);
            break;
        }
        return;
    case 2:
        s = math_cos_angle16((((CanonActor_s18 *)(e))->delay) << 12);
        a = (int)((float)(((CanonActor_s18 *)(e))->index) / 60.0f * s * 5461.0f);
        e->nodes[2].yaw = 0x4000 - a;
        e->nodes[3].yaw = a + -16384;
        s = -math_cos_angle16((((CanonActor_s18 *)(e))->delay) << 12);
        e->nodes[4].pitch = (int)(s * 5461.0f);
        e->nodes[4].height =
            80.42411041259766f + (float)(((CanonActor_s18 *)(e))->index) / 60.0f * s * 200.0f;
        n5 = &e->nodes[5];
        n5->sx = n5->sy =
            (1.0f + 1.0f) + (float)(((CanonActor_s18 *)(e))->index) / 60.0f * s * 1.0f;
        (((CanonActor_s18 *)(e))->delay)++;
        (((CanonActor_s18 *)(e))->index)--;
        if ((((CanonActor_s18 *)(e))->delay) < 8)
            return;
        break;
    case 3:
        s = -math_cos_angle16((((CanonActor_s18 *)(e))->delay) << 12);
        e->nodes[4].height =
            280.4241027832031f + (float)(((CanonActor_s18 *)(e))->index) / 60.0f * s * 50.0f;
        n5 = &e->nodes[5];
        n5->sx = n5->sy =
            (1.0f + 1.0f) + (float)(((CanonActor_s18 *)(e))->index) / 60.0f * s * 1.0f;
        (((CanonActor_s18 *)(e))->delay)++;
        (((CanonActor_s18 *)(e))->index)--;
        if ((((CanonActor_s18 *)(e))->index) > 0)
            return;
        break;
    case 4:
        if ((((CanonActor_s18 *)(e))->phase_16) < 3)
            return;
        (((CanonActor_s18 *)(e))->index) = 10;
        break;
    case 5:
        a = (int)((float)(((CanonActor_s18 *)(e))->index) / 10.0f * 16384.0f);
        e->nodes[2].yaw = a;
        e->nodes[3].yaw = -a;
        e->nodes[4].height =
            80.42411041259766f + (float)(((CanonActor_s18 *)(e))->index) / 10.0f * 200.0f;
        n5 = &e->nodes[5];
        n5->sx = n5->sy = (float)(((CanonActor_s18 *)(e))->index) / 10.0f * (1.0f + 1.0f);
        (((CanonActor_s18 *)(e))->index)--;
        if ((((CanonActor_s18 *)(e))->index) > 0)
            return;
        e->nodes[2].yaw = 0;
        e->nodes[3].yaw = 0;
        e->nodes[4].pitch = 0;
        e->nodes[4].height = 80.42411041259766f;
    }
    (((CanonActor_s18 *)(e))->step)++;
}
void actor_update_timed_limb_action(e) char *e;
{
    switch ((((CanonActor_s18 *)(e))->phase_16)) {
    case 0:
        actor_set_animation_pair(e, (((CanonActor_s18 *)(e))->player), 4, 1,
                                 (((CanonActor_s18 *)(e))->player), 4, 1);
        player_voice_play(e, 8);
        (((CanonActor_s18 *)(e))->phase_16)++;
        (((CanonActor_s18 *)(e))->step) = 0;
    case 1:
        if (anim_channels_update_playback(e)) {
            if (player_count_active_flags() >= 2)
                (((CanonActor_s18 *)(e))->timer) =
                    boss_limb_action_durations[boss_difficulty_tier_index()].b;
            else
                (((CanonActor_s18 *)(e))->timer) =
                    boss_limb_action_durations[boss_difficulty_tier_index()].a;
            (((CanonActor_s18 *)(e))->phase_16)++;
        }
        break;
    case 2:
        actor_tick_limb_motion(e);
        anim_channels_update_playback(e);
        if (--((CanonActor_s18 *)e)->timer <= 0) {
            actor_set_animation_pair(e, ((CanonActor_s18 *)e)->player, 4, 2,
                                     ((CanonActor_s18 *)e)->player, 4, 2);
            ((CanonActor_s18 *)e)->phase_16++;
            return;
        } else
            break;
    default:
        actor_tick_limb_motion(e);
        if (anim_channels_update_playback(e)) {
            boss_actor_enter_action_mode(e, 0, 0);
            return;
        } else
            break;
    }
    anim_apply_root_motion_delta(e);
}
#undef B
#undef H
#undef W
#undef F
#undef P
#undef TIME_TABLE
#undef NODE
void actor_play_group_four_intro(e) CanonActor_s18 *e;
{
    switch (e->phase_16) {
    case 0:
        actor_set_animation_pair(e, e->player, 4, 0, e->player, 4, 0);
        player_voice_play(e, 9);
        e->phase_16++;
    case 1:
        if (anim_channels_update_playback(e)) {
            boss_actor_enter_action_mode(e, 0, 0);
            return;
        }
        anim_apply_root_motion_delta(e);
        return;
    }
}
#undef B
#undef H
#undef W
#undef F
#undef P
#undef TIME_TABLE
#undef NODE
void actor_update_limb_timeline(e) char *e;
{
    switch ((((CanonActor_s18 *)(e))->phase_16)) {
    default:
        return;
    case 0:
        actor_set_animation_pair(e, (((CanonActor_s18 *)(e))->player), 4, 0,
                                 (((CanonActor_s18 *)(e))->player), 4, 0);
        (((CanonActor_s18 *)(e))->angles[1]) = 0;
        player_voice_play(e, 10);
        (((CanonActor_s18 *)(e))->phase_16)++;
    case 1:
        (((CanonActor_s18 *)(e))->flag_445) = 1;
        if (anim_channels_update_playback(e)) {
            actor_set_animation_pair(e, (((CanonActor_s18 *)(e))->player), 6, 4,
                                     (((CanonActor_s18 *)(e))->player), 6, 4);
            (((CanonActor_s18 *)(e))->timeline_events) = 0;
            (((CanonActor_s18 *)(e))->timeline_index) = 0;
            (((CanonActor_s18 *)(e))->timeline_count) = 0;
            ((CanonModel_s18 *)((CanonActor_s18 *)e)->models[0])->velocity.y =
                ((CanonModel_s18 *)((CanonActor_s18 *)e)->models[0])->velocity.z = 60.0f;
            ((CanonModel_s18 *)((CanonActor_s18 *)e)->models[1])->velocity.y =
                ((CanonModel_s18 *)((CanonActor_s18 *)e)->models[1])->velocity.z = 60.0f;
            return;
        } else
            break;
    case 2:
        (((CanonActor_s18 *)(e))->flag_445) = 1;
        anim_channels_update_playback(e);
    }
    anim_apply_root_motion_delta(e);
}
#undef B
#undef H
#undef W
#undef F
#undef P
#undef TIME_TABLE
#undef NODE
#undef B
#undef U
#undef H
#undef W
#undef F
void actor_dispatch_grab_variant(p) CanonActor_s18 *p;
{
    switch (p->kind_3729) {
    case 0:
    default:
        actor_select_grab_hit_mode(p);
        break;
    }
}
#undef B
#undef U
#undef H
#undef W
#undef F
#undef B
#undef H
#undef L
#undef F
#undef P
void actor_update_grab_hit_sequence(p, mode) char *p;
int mode;
{
    F3_Vec3_s18 v;
    if ((((CanonActor_s18 *)(p))->phase_16) <= 4 && !(((CanonActor_s18 *)(p))->partner))
        goto release;
    switch (((CanonActor_s18 *)p)->phase_16) {
    case 0:
        player_voice_play(p, 2);
        (((CanonActor_s18 *)(((CanonActor_s18 *)(p))->partner))->state) =
            (((CanonActor_s18 *)(p))->state);
        ++(((CanonActor_s18 *)(p))->phase_16);
    case 1:
        anim_channels_update_playback(p);
        if (!(((CanonModel_s18 *)((CanonActor_s18 *)p)->models[0])->scale.z < 54.0f)) {
            actor_set_animation_pair(p, ((CanonActor_s18 *)p)->player, 5, mode + 2,
                                     ((CanonActor_s18 *)p)->player, 5, mode + 2);
            ++(((CanonActor_s18 *)(p))->phase_16);
            break;
        }
        break;
    case 2:
        anim_channels_update_playback(p);
        if (((CanonModel_s18 *)((CanonActor_s18 *)p)->models[0])->scale.z < 45.0f)
            break;
        player_sfx_play_mapped((((CanonActor_s18 *)(((CanonActor_s18 *)(p))->partner))->player), 7);
        actor_hit_apply_partner_by_index(p, 3);
        goto linked_effect;
    case 3:
        anim_channels_update_playback(p);
        if (((CanonModel_s18 *)((CanonActor_s18 *)p)->models[0])->scale.z < 67.0f)
            break;
        player_sfx_play_mapped((((CanonActor_s18 *)(((CanonActor_s18 *)(p))->partner))->player), 7);
        actor_hit_apply_partner_by_index(p, 4);
    linked_effect:
        matrix_extract_origin_thunk(
            player_table_node0[((CanonActor_s18 *)((CanonActor_s18 *)p)->partner)->player].part[0] +
                40,
            &v);
        effect_particle_burst_at_transform(
            &v, p + 52, (((CanonActor_s18 *)(((CanonActor_s18 *)(p))->partner))->player), 2);
        vib_actor_start_pattern((((CanonActor_s18 *)(p))->partner), 23);
        ++(((CanonActor_s18 *)(p))->phase_16);
        break;
    case 4:
        anim_channels_update_playback(p);
        if (!(((CanonModel_s18 *)((CanonActor_s18 *)p)->models[0])->scale.z < 70.0f)) {
            actor_hit_launch_partner_by_index(p, 4);
            ++(((CanonActor_s18 *)(p))->phase_16);
        }
        break;
    default:
        if (anim_channels_update_playback(p)) {
        release:
            boss_actor_enter_action_mode(p, 0, 0);
            return;
        }
        goto clear;
    }
clear:
    (((CanonActor_s18 *)(p))->partner) = 0;
}
void actor_select_grab_hit_mode(CanonActor_s18 *p)
{
    switch (p->state) {
    case 0:
        actor_update_grab_hit_sequence((char *)p, 0);
        break;
    case 1:
        actor_update_grab_hit_sequence((char *)p, 1);
        break;
    default:
        actor_update_grab_hit_sequence((char *)p, 0);
        break;
    }
}
typedef struct CarryActor_s18 {
    signed char tag, player;
    char pad2[18];
    signed char player_state;
    char pad_15;
    signed char phase;
    char pad_17[33];
    int heading;
    char pad_3c[104];
    char *attachment;
    char pad_a8[0xc4 - 0xa8];
    char *parts[16];
    char pad104[0x12e - 0x104];
    short buttons;
    char pad_130[48];
    float health;
    char pad_164[13767];
    signed char carried;
    char pad_372c[30];
    signed char frames;
    signed char held;
    char pad_374c[36];
    struct CarryActor_s18 *partner;
    char pad_3774[116];
    Vec3 offset;
    char pad_37f4[58];
    short hold_382e;
    short throw_facing;
    char pad_3832[38];
    int rotation[3];
} CarryActor_s18;

void actor_update_carried_alignment(CarryActor_s18 *p, int mode)
{
    if (!p->partner || p->partner->player_state != 2) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_set_animation_pair(p, -1, 5, 51, -1, 5, 51);
        p->throw_facing = p->buttons ^ 15;
        p->hold_382e = 0;
        ++p->phase;
    case 1:
        p->held = 1;
        p->frames = 1;
        p->carried = 1;
        p->attachment = p->partner->parts[actor_carried_alignment_parts[mode]] + 40;
        if (mode == 0) {
            p->offset.x = 50.0f;
            p->rotation[2] = 16384;
        } else {
            p->offset.x = -50.0f;
            p->rotation[2] = -16384;
        }
        p->offset.y = -100.0f;
        p->offset.z = -20.0f;
        p->rotation[0] = 16384;
        p->rotation[1] = 0;
        if (p->health > 0.0f) {
            anim_channels_update_playback(p);
            anim_apply_root_motion_delta(p);
        }
        matrix_extract_origin_thunk(
            player_table_node0[p->partner->player].part[actor_carried_alignment_parts[mode]] + 40,
            (F3_Vec3_s18 *)((char *)p + 40));
        p->heading = p->partner->heading;
        p->partner->partner = p;
    }
}
#undef B
#undef H
#undef L
#undef F
#undef P
void actor_select_carried_mode(CanonActor_s18 *p)
{
    switch (p->state) {
    case 0:
        actor_update_carried_alignment((void *)p, 0);
        break;
    case 1:
        actor_update_carried_alignment((void *)p, 1);
        break;
    default:
        actor_update_carried_alignment((void *)p, 0);
        break;
    }
}
#undef boss_limb_action_durations
