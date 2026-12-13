/* @unit 0c0b1c5c-0c0b4b20 @fill 00 -extra=a=400 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
/* Section-local types carry a _sN suffix; calls across sections use K&R declarations. */
void player_dispatch_group0_action();
void player_update_taunt_intro_action();
void player_update_reset_pose_action();
void player_update_idle_ai_action();
void player_update_guard_pose_action();
void player_update_leap_slam_action();
void player_update_orbit_charge_countdown();
void player_update_damage_pose_action();
void player_dispatch_action7_mode();
void player_update_super_beam_action();
extern void player_update_hurt_reaction_action();
extern void player_dispatch_paired_spin_action();
extern float matrix_invert_lu_in_place();
extern void matrix_pop_and_reload();
extern void matrix_push_and_load();
extern void vector3_add_in_place();
extern void vector3_add();
extern void vector3_subtract();
extern void actor_counter_38d4_update_thunk();
extern void actor_hit_ko_self_by_index();
extern int actor_landing_check();
extern void actor_linked_strike_notify_opponents();
extern void actor_release_held_item_flagged();
extern void actor_rise_step();
extern void actor_set_animation_pair();
extern void anim_apply_root_motion_delta();
extern unsigned char anim_channels_update_playback();
extern void camera_all_slots_start_shake();
extern void effect_aim_glow_spawn();
extern void effect_attached_visual_spawn();
extern void effect_delayed_beam_spawn_attack4(char, char, void *, void *, float);
extern int effect_mode_object_spawn();
extern void effect_orbit_reset_charge();
extern int effect_orbit_spawn();
extern void effect_seven_part_construct_spawn(int, int, void *, void *, float);
extern void effect_spawn_player_overlay_controller();
extern int math_acos_angle16(float);
extern int math_atan2_angle16(float, float);
extern int math_atan_angle16(float);
extern float math_cos_angle16(int);
extern float math_signed_sqrt(float);
extern float math_sin_angle16(int);
extern void matrix_extract_origin_thunk();
extern void matrix_extract_translation_vec3();
extern void matrix_transform_direction();
extern int object_spawn_player_bobber();
extern int player_action_spawn_attachment_effect();
int player_count_active_flags();
void player_enter_action_substate();
int player_find_nearest_forward_target();
extern void player_flash_tracker_create();
void player_select_best_weighted_target();
int player_select_distant_steering_target();
extern void player_sfx_play_mapped();
void player_spawn_primary_part_construct_effect();
float player_target_facing_angle();
int player_try_trigger_paired_slot_action();
void player_update_damage_blend_state();
void player_update_height_channel_weights();
void player_update_held_aim_state();
void player_update_neutral_transition();
void player_update_spin_action_state();
int player_validate_living_target();
extern void player_voice_play();
extern int rand();
extern int round_mode_is_mode1_sub3_ev99();
int stage_select_level_tier();
extern void turret_spawn_for_owner();
extern float vec2_cosine_similarity(float, float, float, float);
extern void vec3_cross_product();
extern void vec3_transform_point_with_matrix();
extern void vec3_transform_vector_with_matrix();
extern float vector3_length();
extern float vector3_normalize_and_get_length();
extern void vib_players_start_pattern_filtered();
/* ---- section 1: player_action_damage_and_targeting.c ---- */
extern int stage_level_tier_thresholds[];
extern unsigned char active_player_mask;
typedef struct Player_s1 {
    signed char tag, slot;
    char pad02[38];
    float x, y, z;
    int pitch, heading, spin;
    char pad40[0xd4 - 0x40];
    char *transform;
    char padD8[0x134 - 0xd8];
    signed char grabbing;
    char pad135[43];
    float health;
    char pad164[13744];
    signed char active;
    char pad3715[75];
    struct Player_s1 *owner;
    char pad3764[468];
} Player_s1;
extern Player_s1 player_table[];

extern GameState game_state;
int player_count_active_flags(void)
{
    int i, count = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & active_player_mask)
            count++;
    }
    return count;
}
void player_shuffle_slot_order(int *order)
{
    int i, j, k, t;
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 10; i++) {
        j = rand() % 4;
        k = rand() % 4;
        t = order[j];
        order[j] = order[k];
        order[k] = t;
    }
}
int stage_select_level_tier(void)
{
    int i, selected = 0;
    for (i = 0; i < 8; i++)
        if (game_state.rank[0] >= stage_level_tier_thresholds[i])
            selected = i;
    selected &= 7;
    return selected;
}
int player_validate_living_target(index, other)
int index;
int other;
{
    Player_s1 *p = &player_table[index];
    if (index == other)
        return -1;
    if (!p->active)
        return -1;
    if (!(p->health > 0.0f))
        return -1;
    return 0;
}

/* Player_s1 facing angle toward the target, and the gate where a zero result suppresses the damage response. */
typedef Vec3 Vec3_s1;
typedef struct Actor_s1 {
    int reserved_00[4];
    struct Actor_s1 *target;
    int reserved_14[5];
    Vec3_s1 pos;
    short reserved_34[2];
    int angle;
} Actor_s1;
typedef struct {
    signed char reserved_00[0x16];
    signed char phase;
    signed char reserved_17[0x3715 - 0x17];
    signed char action;
    signed char reserved_3716[0x3732 - 0x3716];
    signed char flag;
    signed char reserved_3733[6];
    signed char guard;
} PlayerState_s1;

float player_target_facing_angle(object)
Actor_s1 *object;
{
    Vec3_s1 delta;
    Vec3_s1 dir;

    dir.z = math_cos_angle16(object->angle);
    dir.x = math_sin_angle16(object->angle);
    vector3_subtract(&delta, &object->target->pos, &object->pos);
    vector3_normalize_and_get_length(&delta);
    return vec2_cosine_similarity(dir.x, dir.z, delta.x, delta.z);
}

/* Keep the historical non-prototype call form. The selector supplies zero
   in R5, while this definition consumes only the player pointer in R4. */
int player_action_allows_damage_response(player)
PlayerState_s1 *player;
{
    if (player->action == 32)
        goto suppressed;
    if (player->action == 14)
        goto suppressed;
    if (player->action == 16)
        goto suppressed;
    if (player->action == 33)
        goto suppressed;
    if (player->action == 5 && player->phase >= 2 && player->phase <= 4)
        goto suppressed;
    if (player->action != 7 || player->flag != 0)
        goto eligible;
suppressed:
    return 0;
eligible:
    return 1;
}
int player_select_damage_response(PlayerState_s1 *player)
{
    if (player_action_allows_damage_response(player, 0))
        return 0;
    if (player->action == 32)
        switch (player->guard) {
        case 1:
            return 3;
        case 2:
            return 2;
        case 0:
            return 0;
        }
    if (player->action == 14)
        switch (player->guard) {
        case 1:
            return 3;
        case 2:
            return 2;
        case 0:
            return 0;
        }
    if (player->action == 16)
        switch (player->guard) {
        case 1:
            return 3;
        case 2:
            return 2;
        case 0:
            return 0;
        }
    if (player->action == 33)
        return 0;
    if (player->action == 5) {
        if (player->phase >= 2 && player->phase <= 4)
            return 2;
        return 0;
    }
    if (player->action == 7)
        switch (player->flag) {
        case 0:
            return 2;
        case 1:
        case 2:
        case 3:
            return 0;
        }
    return 2;
}

typedef struct {
    char prefix[100];
    char matrix[64];
} TargetAnchor_s1;

typedef struct {
    char pad0[16];
    TargetAnchor_s1 *transform;
    char pad14[0x28 - 0x14];
    float reserve;
    char pad2c[8];
    signed char target_index, steering;
    short distance;
} TargetState_s1;
typedef struct {
    float health, damage_scale;
} HealthTier_s1;
typedef struct {
    Vec3_s1 pos;
    char padding[0x3938 - sizeof(Vec3_s1)];
} PlayerPosition_s1;
extern PlayerPosition_s1 player_table_positions[];
extern Vec3_s1 player_forward_target_origin;
extern HealthTier_s1 *player_health_tier_tables[];
extern signed char boss_player_index;

int player_select_distant_steering_target(player)
Player_s1 *player;
{
    TargetState_s1 *state = (TargetState_s1 *)((char *)player + 0x38f8);
    int order[4];
    Vec3_s1 pos, face, delta, cross;
    float best, len, dot;
    int i, angle;
    state->target_index = -1;
    player_shuffle_slot_order(order);
    best = 0.0f;
    matrix_extract_translation_vec3(state->transform->matrix, &pos);
    face.z = math_cos_angle16(player->heading);
    face.x = math_sin_angle16(player->heading);
    face.y = 0.0f;
    for (i = 0; i < 4; i++) {
        if (player_validate_living_target(order[i], player->slot))
            continue;
        vector3_subtract(&delta, &player_table_positions[order[i]].pos, &pos);
        len = vector3_normalize_and_get_length(&delta);
        dot = vec2_cosine_similarity(face.x, face.z, delta.x, delta.z);
        if (dot > 0.9397f)
            continue;
        if (1000.0f > len)
            continue;
        if (len > best) {
            state->target_index = order[i];
            best = len;
            angle = math_acos_angle16(dot);
            vec3_cross_product(&cross, &face, &delta);
            if (!(cross.y < 0.0f)) {
                angle -= 0x1555;
                if (angle < 3640)
                    angle = 3640;
            } else {
                angle *= -1.0f;
                angle += 0x1555;
                if (angle > -3640)
                    angle = -3640;
            }
            {
                int s = -angle;
                s >>= 8;
                state->steering = s;
            }
            state->distance = (int)best;
        }
    }
    return state->target_index;
}

int player_find_nearest_forward_target(actor)
register Player_s1 *actor;
{
    Player_s1 *player = actor;
    int order[4];
    Vec3_s1 origin, facing, delta;
    int i, best = -1;
    float nearest, height, distance, cosine;
    player_shuffle_slot_order(order);
    nearest = 999999.0f;
    origin = player_forward_target_origin;
    vec3_transform_vector_with_matrix(&origin, player->transform + 40);
    height = origin.y;
    origin.y = 0.0f;
    facing.z = math_cos_angle16(player->heading);
    facing.x = math_sin_angle16(player->heading);
    for (i = 0; i < 4; i++) {
        if (player_validate_living_target(order[i], player->slot))
            continue;
        if (height < player_table[order[i]].y)
            continue;
        vector3_subtract(&delta, (Vec3_s1 *)&player_table[order[i]].x, &origin);
        distance = vector3_normalize_and_get_length(&delta);
        cosine = vec2_cosine_similarity(facing.x, facing.z, delta.x, delta.z);
        if (0.0f > cosine)
            continue;
        if (cosine < 0.7071f) {
            if (distance > 400.0f)
                continue;
        }
        if (50.0f > distance)
            continue;
        if (distance > 700.0f)
            continue;
        if (nearest > distance) {
            nearest = distance;
            best = i;
        }
    }
    return best;
}

void player_init_health_for_stage_tier(Player_s1 *player, int kind)
{
    player->health = player_health_tier_tables[stage_select_level_tier()][kind].health;
}

int player_check_active_slot_status(void)
{
    Player_s1 *player = &player_table[boss_player_index];
    TargetState_s1 *state = (TargetState_s1 *)((char *)player + 0x38f8);
    if (((PlayerState_s1 *)player)->action == 32 && !((PlayerState_s1 *)player)->guard)
        return 2;
    if (!(state->reserve > 0.0f))
        return 1;
    return 0;
}

typedef ModelPart Model_s1;
typedef struct {
    char pad[27];
    signed char state;
} SlotObject_s1;
typedef struct {
    SlotObject_s1 *objects[4];
    char pad10[20];
    float height;
    float reserve;
    float cooldown;
    char pad30[16];
} ActionSlots_s1;
typedef struct {
    char pad[120];
    int weight;
    char pad7c[16];
    float blend;
} Channel_s1;
typedef struct Fighter_s1 {
    signed char tag;
    signed char slot;
    char pad002[0xe];
    struct Fighter_s1 *target;
    signed char mode;
    signed char response;
    signed char phase;
    signed char step;
    signed char sub;
    signed char sub2;
    char pad01a[0xe];
    Vec3_s1 pos;
    char pad034[0x4];
    int heading;
    char pad03c[0x88];
    Model_s1 *models[5];
    char pad0d8[0x88];
    float health;
    char pad164[0x2e1];
    signed char defeated;
    char pad446[0x22];
    struct {
        Channel_s1 chan[8];
    } bank;
    char pad8e8[0x1db8];
    int timer_a;
    int timer_b;
    char pad26a8[0x106d];
    signed char action;
    signed char prev_action;
    signed char action_tag;
    char pad3718[0x5];
    signed char link_step;
    char pad371e[0xb];
    signed char link_sub;
    signed char partner_slot;
    char pad372b[0x7];
    signed char flag;
    char pad3733[0x6];
    signed char guard;
    char pad373a[0x36];
    struct Fighter_s1 *partner;
    char pad3774[0xc];
    float score;
    char pad3784[0x1c];
    float fall;
    char pad37a4[0x86];
    short link_timer;
    char pad382c[0xcc];
    ActionSlots_s1 slots;
} Fighter_s1;

#define FIGHTERS_s1 ((Fighter_s1 *)player_table)


int player_is_action_seven_flagged(void)
{
    Fighter_s1 *player = &FIGHTERS_s1[boss_player_index];
    if (player->action == 7 && player->flag == 4)
        return 1;
    return 0;
}

float player_apply_scaled_action_damage(Fighter_s1 *object, int kind, float damage)
{
    Fighter_s1 *player = &FIGHTERS_s1[object->slot];
    ActionSlots_s1 *state = &player->slots;
    int saved;
    if (!player_is_action_seven_flagged()) {
        switch (player_check_active_slot_status()) {
        case 0:
            damage *= player_health_tier_tables[stage_select_level_tier()][kind].damage_scale;
            player->health -= damage;
            state->cooldown = 90.0f;
            if (!((state->reserve -= damage) > 0.0f) &&
                player_action_allows_damage_response(player, 0)) {
                state->reserve = 200.0f;
                state->cooldown = 0.0f;
                player_enter_action_substate(player, 32, 0);
            }
            break;
        case 1:
            damage *= player_health_tier_tables[stage_select_level_tier()][kind].damage_scale;
            state->cooldown = 90.0f;
            state->reserve -= damage;
            if (player_action_allows_damage_response(player, 0)) {
                state->reserve = 200.0f;
                state->cooldown = 0.0f;
                player_enter_action_substate(player, 32, 0);
            }
        case 2:
            damage = 0.0f;
            break;
        }
    }
    if (!(player->health > 0.0f)) {
        player->health = 0.0f;
        player->defeated = 1;
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        if (player->action != 32 || player->guard != 3) {
            saved = player_select_damage_response((PlayerState_s1 *)player);
            player_enter_action_substate(player, 32, 3);
            player->response = saved;
        }
    }
    return damage;
}

int player_try_trigger_paired_slot_action(object)
Fighter_s1 *object;
{
    ActionSlots_s1 *state = &object->slots;
    int i, count, mask;
    if (!player_action_allows_damage_response(object, 0))
        return 0;
    if (player_is_action_seven_flagged())
        return 0;
    if (player_check_active_slot_status() == 2)
        return 0;
    count = 0;
    mask = 0;
    for (i = 0; i < 4; i++) {
        if (state->objects[i]->state == 2) {
            mask |= 1 << i;
            count++;
        }
    }
    if (count >= 2) {
        if ((mask & 5) == 5) {
            player_enter_action_substate(object, 32, 1);
            return 1;
        } else if ((mask & 10) == 10) {
            player_enter_action_substate(object, 32, 2);
            return 1;
        } else {
            player_enter_action_substate(object, 32, rand() % 2 + 1);
        }
        return 1;
    }
    return 0;
}

#define Vec3_s1 Vec3_b
#define Target_s1 Target_b
#define ActionState_s1 ActionState_b
#define player_table ((Target_s1 *)player_table)
typedef Vec3 Vec3_s1;
typedef struct Target_s1 Target_s1;
typedef struct {
    Target_s1 *companions[4];
    char pad10[8];
    Target_s1 *secondary;
    Target_s1 *tertiary;
} ActionState_s1;
struct Target_s1 {
    char pad[21];
    signed char phase;
    char pad16[5];
    signed char state;
    char pad1c[12];
    Vec3_s1 position;
    char pad34[48];
    Vec3_s1 model_position;
    char pad70[0xc4 - 0x70];
    Target_s1 *models[5];
    char padd8[0x377c - 0xd8];
    Target_s1 *aim_target;
    char pad3780[0x380c - 0x3780];
    Vec3_s1 aim_position;
    char pad3818[0x38f8 - 0x3818];
    ActionState_s1 action;
    char pad3918[0x3938 - 0x3918];
};
extern const Vec3_s1 player_aim_target_probe_point;
extern const Vec3_s1 player_action_aim_point;

void player_select_action_aim_target(Target_s1 *object)
{
    Vec3_s1 point, delta, target_position, position;
    float distance, nearest;
    Target_s1 *target;
    Target_s1 *player = &player_table[boss_player_index];
    ActionState_s1 *action = &player->action;
    int best, i;
    target = action->tertiary;
    if (target->phase == 3) {
        matrix_extract_translation_vec3(&target->model_position, &point);
        vector3_subtract(&delta, &point, &object->position);
        distance = vector3_length(&delta);
        if (distance < 300.0f)
            goto selected;
    }
    target = action->secondary;
    {
        int phase = target->phase;
        if (phase == 3 || phase == 4) {
            matrix_extract_translation_vec3(&target->model_position, &point);
            vector3_subtract(&delta, &point, &object->position);
            distance = vector3_length(&delta);
            if (distance < 300.0f)
                goto selected;
        }
    }
    target = object;
    point = player_aim_target_probe_point;
    vec3_transform_vector_with_matrix(&point, &player->models[4]->position);
    vector3_subtract(&delta, &point, &target->position);
    distance = vector3_length(&delta);
    if (!(distance < 600.0f)) {
        goto search;
    }
    goto selected;
search:

    i = 0;
    best = -1;
    nearest = 999999.0f;
    for (; i < 4; ++i) {
        Target_s1 *companion = action->companions[i];
        if (companion->state < 2) {
            matrix_extract_translation_vec3(&companion->model_position, &target_position);
            target_position.y = 0.0f;
            position = object->position;
            position.y = 0.0f;
            vector3_subtract(&delta, &target_position, &position);
            distance = vector3_length(&delta);
            if (nearest > distance) {
                best = i;
                nearest = distance;
            }
        }
    }
    if (best >= 0) {
        target = action->companions[best];
        point = player_action_aim_point;
        vec3_transform_vector_with_matrix(&point, &target->model_position);
    selected:
        object->aim_target = target;
    } else {
        matrix_extract_translation_vec3(&player->models[0]->position, &point);
        object->aim_target = player;
    }
    object->aim_position = point;
}

#undef Vec3_s1
#undef Target_s1
#undef ActionState_s1
#undef player_table

#define Vec3_s1 Vec3_c
#define ActionState_s1 ActionState_c
/* Player_s1 target selection, damage response, and action state setup. */
#define B_s1(a) (*(signed char *)(a))
#define U_s1(a) (*(unsigned char *)(a))
#define H_s1(a) (*(short *)(a))
#define W_s1(a) (*(int *)(a))
#define F_s1(a) (*(float *)(a))
typedef Vec3 Vec3_s1;
typedef struct {
    int slots[4];
    int primary;
    int reserved;
    int secondary;
    int tertiary;
    int unused[4];
    float scale;
    int reserved2;
    short timer;
} ActionState_s1;

/* manual: select the nearest eligible shuffled slot through height, facing, and distance gates. */

/* manual: damage scales by difficulty and action state, then triggers reserve depletion or defeat. */

/* manual: nearby active companions take priority over a planar nearest-target search and owner fallback. */

/* manual: initialize player action resources and timers, retaining the seven-argument animation call. */
void player_action_state_init(int object)
{
    ActionState_s1 *state = (ActionState_s1 *)(object + 0x38f8);
    int i;
    *((short *)(object + 0x3820)) = 1;
    *((float *)(object + 0x37b0)) = 1.0f;
    state->timer = 1800;
    state->scale = 1.0f;
    for (i = 0; i < 4; i++) {
        state->slots[i] = effect_orbit_spawn(object, i);
        effect_attached_visual_spawn(object, i);
    }
    state->primary = player_action_spawn_attachment_effect(object);
    state->secondary = object_spawn_player_bobber(object, 0);
    state->tertiary = effect_mode_object_spawn(object, 0);
    player_flash_tracker_create(object);
    effect_spawn_player_overlay_controller(object);
    turret_spawn_for_owner(object, 4);
    turret_spawn_for_owner(object, 5);
    *((float *)(object + 0x37b0)) = 1.0f;
    actor_set_animation_pair(object, B_s1(object + 1), 0, 0, B_s1(object + 1), 0, 0);
    *((short *)(object + 0x12e)) = 16;
    *((short *)(object + 0x12c)) = 0;
    *((signed char *)(object + 0x126)) = 0;
    *((short *)(object + 0xac)) = 15;
    *((signed char *)(object + 0x445)) = 0;
    *((int *)(object + 0x26a4)) = 0;
    *((int *)(object + 0x26a0)) = 0;
    *((short *)(object + 28)) = 180;
}

/* manual: action 33 links two players and resets the partner, while other actions reset only the caller. */

/* manual: height motion biases five weights, clamps each around its baseline, then balances the sixth. */

/* manual: facing-weighted comparison stores the raw distance after each winning candidate. */

/* manual: reserve recovery and periodic difficulty scaling precede collision and action dispatch. */

#undef Vec3_s1
#undef ActionState_s1
#undef B_s1
#undef U_s1
#undef H_s1
#undef W_s1
#undef F_s1

extern int player_construct_effect_parts[];
extern Vec3_s1 player_part_construct_effect_offsets[];
extern int player_height_channel_weights[];
extern PlayerModelColumn player_table_node0[];
extern signed char player_frame_update_counts[];

void player_spawn_all_part_construct_effects(Fighter_s1 *object)
{
    Vec3_s1 position;
    Vec3_s1 *offset = player_part_construct_effect_offsets;
    int *part = player_construct_effect_parts;
    do {
        position.x = position.y = position.z = 0.0f;
        vec3_transform_point_with_matrix(&position, object->models[*part]->transform);
        vector3_add(&position, offset, &position);
        effect_seven_part_construct_spawn(0, 240, object->models[*part++]->transform, &position,
                                          62.5f);
        offset++;
    } while (part < player_construct_effect_parts + 5);
}

void player_spawn_primary_part_construct_effect(object) Fighter_s1 *object;
{
    Vec3_s1 position;
    Vec3_s1 *offset = player_part_construct_effect_offsets;
    int *part = player_construct_effect_parts;
    position.x = position.y = position.z = 0.0f;
    vec3_transform_point_with_matrix(&position, object->models[*part]->transform);
    vector3_add(&position, offset, &position);
    effect_seven_part_construct_spawn(0, 180, object->models[*part]->transform, &position, 62.5f);
}

void player_enter_action_substate(object, action, substate) Fighter_s1 *object;
int action;
int substate;
{
    Fighter_s1 *partner;
    object->mode = 0;
    object->action = action;
    object->sub2 = 0;
    object->sub = 0;
    object->step = 0;
    object->phase = 0;
    object->prev_action = object->action;
    object->action = action;
    object->fall = -2.0f;
    switch (action) {
    case 7:
        object->flag = substate;
        break;
    case 32:
        object->mode = 1;
        object->guard = substate;
        object->defeated = 1;
        break;
    case 33:
        object->mode = 2;
        object->link_step = 0;
        object->link_sub = substate;
        object->partner = &FIGHTERS_s1[object->partner_slot];
        object->partner->mode = 3;
        partner = object->partner;
        partner->sub = 0;
        partner->step = 0;
        partner->phase = 0;
        partner->response = 0;
        object->partner->partner = object;
        partner = object->partner;
        partner->prev_action = partner->action;
        object->partner->action = 34;
        object->partner->link_sub = substate;
        object->partner->link_step = 0;
        object->partner->action_tag = 99;
        player_frame_update_counts[object->partner_slot]++;
        actor_release_held_item_flagged(object->partner);
        object->partner->link_timer = 0;
        return;
    }
    object->bank.chan[1].blend = 1.0f;
    object->bank.chan[0].weight = 0;
    object->timer_b = 0;
    object->timer_a = 0;
}

void player_update_height_channel_weights(object) Fighter_s1 *object;
{
    Vec3_s1 position;
    ActionSlots_s1 *state = &object->slots;
    int i, value, sum;
    int *weight;
    float bias;
    matrix_extract_origin_thunk(player_table_node0[object->slot].model->transform, &position);
    bias = 0.0f;
    if (state->height + -3.0f > position.y)
        bias = -0.05f;
    else if (position.y > state->height + 3.0f)
        bias = 0.05f;
    state->height = position.y;
    sum = 0;
    for (i = 2; i < 7; i++) {
        value = player_height_channel_weights[i - 2];
        weight = &object->bank.chan[i].weight;
        *weight += (int)((float)value * bias);
        if (value < 0)
            value = -value;
        if (*weight > 6553 + value)
            *weight = 6553 + value;
        else if (*weight < 6553 - value)
            *weight = 6553 - value;
        if (*weight > 6553)
            *weight -= 18;
        else
            *weight += 18;
        sum += *weight;
    }
    object->bank.chan[7].weight = 32768 - sum;
}

void player_select_best_weighted_target(actor) register Fighter_s1 *actor;
{
    Fighter_s1 *object = actor;
    int order[4];
    int i, best = object->slot;
    Vec3_s1 origin, facing, delta;
    float distance, cosine, score;
    player_shuffle_slot_order(order);
    score = 999999.0f;
    origin = *(const Vec3_s1 *)&player_aim_target_probe_point;
    vec3_transform_vector_with_matrix(&origin, object->models[4]->transform);
    facing.z = math_cos_angle16(object->heading);
    facing.x = math_sin_angle16(object->heading);
    for (i = 0; i < 4; i++) {
        if (player_validate_living_target(order[i], object->slot))
            continue;
        vector3_subtract(&delta, &FIGHTERS_s1[order[i]].pos, &origin);
        distance = vector3_normalize_and_get_length(&delta);
        cosine = vec2_cosine_similarity(facing.x, facing.z, delta.x, delta.z);
        cosine -= 1.0f;
        if (0.7071f - 1.0f > cosine)
            cosine *= -5.0f;
        else
            cosine = 1.0f;
        cosine *= distance;
        if (score > cosine) {
            best = order[i];
            score = distance;
        }
    }
    object->target = &FIGHTERS_s1[best];
    object->score = score;
}
/* ---- section 2: _a.c ---- */
/* Player action substates: reserve/difficulty upkeep, the action-group dispatcher and its taunt, charge,
   AI-idle, guard-pose, leap-slam, orbit-reset and damage-pose states. */
typedef struct {
    char pad[0x90];
    float scale, s94, s98;
} Node_s2;
typedef struct {
    char pad[0x1b];
    signed char kind;
} Orbit_s2;
typedef struct {
    Orbit_s2 *orbits[4];
    char pad10[0x28 - 0x10];
    float reserve;
    float guard;
    float strength;
    char pad34[4];
    short regen;
    char pad3a[6];
} Reserve_s2;
typedef struct Fighter_s2 {
    signed char tag, slot;
    char pad02[14];
    struct Fighter_s2 *target;
    signed char group;
    char pad15;
    signed char phase;
    char pad17[5];
    short timer;
    char pad1e[2];
    short countdown;
    char pad22[6];
    Vec3 pos;
    int pitch, heading;
    char pad3c[4];
    Vec3 size;
    Vec3 vel;
    Vec3 acc;
    char pad64[0xac - 0x64];
    short hold;
    char padae[0x118 - 0xae];
    Node_s2 *nodes[2];
    char pad120[6];
    signed char flash;
    char pad127[7];
    short blink;
    char pad130[0x160 - 0x130];
    float health;
    char pad164[0x445 - 0x164];
    signed char voice_ack;
    char pad446[0x3715 - 0x446];
    signed char action;
    char pad3716[0x3732 - 0x3716];
    signed char mode;
    char pad3733[6];
    signed char variant;
    char pad373a[0x378c - 0x373a];
    float base_size;
    char pad3790[0x37a0 - 0x3790];
    float lift;
    float fall;
    char pad37a8[8];
    float anim_scale;
    char pad37b4[0x3850 - 0x37b4];
    int aim;
    char pad3854[0x3868 - 0x3854];
    int turn;
    char pad386c[0x38f8 - 0x386c];
    Reserve_s2 reserve;
} Fighter_s2;
typedef struct {
    int solo, duo;
} TierTimer_s2;
extern signed char round_entry_phase;
extern float player_action_tier_increments[];
extern TierTimer_s2 player_orbit_charge_countdowns[];
extern Vec3 player_super_beam_anchor[];
extern char player_super_beam_start_offset[];
extern char player_super_beam_end_offset[];
#define player_table ((Fighter_s2 *)player_table)

void player_update_action_group(Fighter_s2 *p)
{
    Reserve_s2 *r = &p->reserve;
    float increment;
    int lv;
    if (!(r->guard > 0.0f)) {
        r->reserve += 0.4166666567325592f;
        if (r->reserve > 200.0f)
            r->reserve = 200.0f;
    }
    r->regen--;
    if (r->regen < 0) {
        r->regen = 300;
        lv = game_state.rank[0] >> 2;
        if (2.3f + (float)(lv & 7) * 0.1f > r->strength) {
            increment = player_action_tier_increments[stage_select_level_tier()] - 1.0f;
            r->strength = r->strength + increment / 12.0f;
        }
    }
    if (actor_landing_check(p, 0, 0))
        p->fall = 0.0f;
    else
        actor_rise_step(p);
    player_update_height_channel_weights(p);
    player_try_trigger_paired_slot_action(p);
    switch (p->group) {
    case 0:
        player_dispatch_group0_action(p);
        break;
    case 1:
        player_update_hurt_reaction_action(p);
        break;
    case 2:
        player_dispatch_paired_spin_action(p);
        break;
    }
    actor_counter_38d4_update_thunk(p);
}

void player_dispatch_group0_action(Fighter_s2 *p)
{
    switch (p->action) {
    case 3:
        player_update_guard_pose_action(p);
        break;
    case 5:
        player_update_leap_slam_action(p);
        break;
    case 7:
        player_dispatch_action7_mode(p);
        break;
    case 19:
        player_update_taunt_intro_action(p);
        break;
    case 20:
        player_update_reset_pose_action(p);
        break;
    case 14:
        player_update_orbit_charge_countdown(p);
        break;
    case 16:
        player_update_damage_pose_action(p);
        break;
    default:
        player_update_idle_ai_action(p);
        break;
    }
}

void player_update_taunt_intro_action(Fighter_s2 *p)
{
    switch (p->phase) {
    case 0:
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 6, 0, p->slot, 6, 0);
        player_voice_play(p, 0);
        p->timer = 80;
        ++p->phase;
    case 1:
        if (anim_channels_update_playback(p)) {
            player_enter_action_substate(p, 0, 0);
            return;
        }
        anim_apply_root_motion_delta(p);
        if (--p->timer <= 0) {
            player_voice_play(p, 1);
            p->timer = 60;
            ++p->phase;
        }
        break;
    case 2:
        if (anim_channels_update_playback(p)) {
            player_enter_action_substate(p, 0, 0);
            return;
        }
        anim_apply_root_motion_delta(p);
        if (--p->timer <= 0) {
            player_voice_play(p, 2);
            p->timer = 9999;
        }
        break;
    }
}

void player_update_reset_pose_action(Fighter_s2 *p)
{
    Orbit_s2 **orbits = p->reserve.orbits;
    int i, n;

    switch (p->phase) {
    case 0:
        p->hold = 15;
        p->size.x = p->size.y = p->size.z = p->base_size;
        p->blink = 16;
        p->flash = 0;
        p->voice_ack = 0;
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 0, 0, p->slot, 0, 0);
        player_voice_play(p, 17);
        player_voice_play(p, 4);
        n = 0;
        for (i = 0;;) {
            if (orbits[i]->kind == 2)
                n++;
            if (++i >= 4)
                break;
        }
        if (n >= 2) {
            effect_orbit_reset_charge(orbits[0]);
            effect_orbit_reset_charge(orbits[1]);
            effect_orbit_reset_charge(orbits[2]);
            effect_orbit_reset_charge(orbits[3]);
        }
        ++p->phase;
    case 1:
        if (anim_channels_update_playback(p)) {
            player_enter_action_substate(p, 0, 0);
            return;
        }
        anim_apply_root_motion_delta(p);
        break;
    }
}

void player_update_idle_ai_action(Fighter_s2 *p)
{

    switch (p->phase) {
    case 0:
        p->timer = 30;
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 0, 0, p->slot, 0, 0);
        p->anim_scale = p->reserve.strength;
        p->nodes[1]->scale = p->nodes[0]->scale = p->anim_scale;
        ++p->phase;
    case 1:
        player_select_best_weighted_target(p);
        anim_channels_update_playback(p);
        if (round_entry_phase >= 2) {
            if (round_mode_is_mode1_sub3_ev99()) {
                player_enter_action_substate(p, 7, 4);
            } else if (--p->timer <= 0) {
                if (player_find_nearest_forward_target(p) >= 0 && rand() % 16 < 14) {
                    if (rand() % 16 < 12) {
                        player_enter_action_substate(p, 7, 1);
                        return;
                    }
                    p->timer = 60;
                    return;
                }
                if (player_target_facing_angle(p) > 0.866f) {
                    if (rand() % 16 < 12) {
                        player_enter_action_substate(p, 3, 0);
                        return;
                    }
                    p->timer = 60;
                    break;
                }
                if (rand() % 16 < 8) {
                    if (player_select_distant_steering_target(p) >= 0 && rand() % 16 < 12) {
                        player_enter_action_substate(p, 7, 3);
                        break;
                    }
                    if (p->target->tag == 0 && p->target->pos.y > p->pos.y + 800.0f &&
                        rand() % 16 < 8) {
                        player_enter_action_substate(p, 7, 2);
                        break;
                    }
                    player_enter_action_substate(p, 7, 0);
                    break;
                }
                if (rand() % 16 < 8) {
                    player_enter_action_substate(p, 5, 0);
                    return;
                }
                p->timer = 60;
            }
        }
        anim_apply_root_motion_delta(p);
        break;
    }
}

void player_update_guard_pose_action(Fighter_s2 *p)
{
    switch (p->phase) {
    case 0:
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 0, 1, p->slot, 0, 1);
        p->anim_scale = p->reserve.strength;
        p->nodes[1]->scale = p->nodes[0]->scale = p->anim_scale;
        p->phase++;
    case 1:
        if (anim_channels_update_playback(p)) {
            p->phase++;
            p->anim_scale = 1.0f;
            actor_set_animation_pair(p, p->slot, 0, 2, p->slot, 0, 2);
            p->anim_scale = p->reserve.strength;
            p->nodes[1]->scale = p->nodes[0]->scale = p->anim_scale;
            return;
        }
        anim_apply_root_motion_delta(p);
        break;
    case 2:
        if (anim_channels_update_playback(p)) {
            player_enter_action_substate(p, 0, 0);
            return;
        }
        anim_apply_root_motion_delta(p);
        return;
    }
}

void player_update_leap_slam_action(Fighter_s2 *p)
{
    Vec3 v;
    float len;

    switch (p->phase) {
    case 0:
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 0, 7, p->slot, 0, 7);
        p->anim_scale = p->reserve.strength;
        p->nodes[1]->scale = p->nodes[0]->scale = p->anim_scale;
        p->lift = 0.0f;
        p->phase++;
    case 1:
        player_select_best_weighted_target(p);
        if (!anim_channels_update_playback(p)) {
            anim_apply_root_motion_delta(p);
            break;
        }
        p->phase++;
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 0, 8, p->slot, 0, 8);
        p->acc.y = -0.2f;
        p->vel.y = -(p->acc.y * 70.0f);
        p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
        p->timer = 30;
        break;
    case 2:
        player_select_best_weighted_target(p);
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        vector3_add_in_place(&p->pos, &p->vel);
        vector3_add_in_place(&p->vel, &p->acc);
        if (--p->timer > 0)
            break;
        p->timer = 40;
        vector3_subtract(&v, &p->target->pos, &p->pos);
        len = vector3_length(&v);
        if (len != 0.0f) {
            vector3_normalize_and_get_length(&v);
        } else {
            v.x = 0.707f;
            v.z = 0.707f;
            v.y = 0.0f;
        }
        p->aim = math_atan2_angle16(v.x, v.z);
        p->aim &= 0xffff;
        p->heading &= 0xffff;
        p->turn = p->aim - p->heading;
        if (p->turn >= 0x8000)
            p->turn -= 0x10000;
        if (p->turn <= -0x8000)
            p->turn += 0x10000;
        p->turn /= p->timer;
        p->phase++;
        break;
    case 3:
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        vector3_add_in_place(&p->pos, &p->vel);
        vector3_add_in_place(&p->vel, &p->acc);
        p->heading += p->turn;
        if (--p->timer <= 0)
            p->phase++;
        break;
    case 4:
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        if (!(p->vel.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            p->phase++;
            camera_all_slots_start_shake(2, 40, 256, 60, 0);
            player_voice_play(p, 33);
            p->anim_scale = 1.0f;
            actor_set_animation_pair(p, p->slot, 0, 9, p->slot, 0, 9);
            p->anim_scale = p->reserve.strength;
            p->nodes[1]->scale = p->nodes[0]->scale = p->anim_scale;
            actor_linked_strike_notify_opponents(p, 8);
            vib_players_start_pattern_filtered(18);
        } else {
            vector3_add_in_place(&p->pos, &p->vel);
            vector3_add_in_place(&p->vel, &p->acc);
        }
        break;
    default:
        if (anim_channels_update_playback(p))
            player_enter_action_substate(p, 0, 0);
        else
            anim_apply_root_motion_delta(p);
        break;
    }
}

void player_update_orbit_charge_countdown(Fighter_s2 *p)
{
    Orbit_s2 **orbits = p->reserve.orbits;

    switch (p->phase) {
    case 0:
        player_spawn_primary_part_construct_effect(p);
        if (player_count_active_flags() >= 2)
            p->countdown = player_orbit_charge_countdowns[stage_select_level_tier()].duo;
        else
            p->countdown = player_orbit_charge_countdowns[stage_select_level_tier()].solo;
        p->phase++;
    case 1:
        if (!(p->health > 0.0f))
            return;
        if (--p->countdown >= 0)
            return;
        effect_orbit_reset_charge(orbits[0]);
        effect_orbit_reset_charge(orbits[1]);
        effect_orbit_reset_charge(orbits[2]);
        effect_orbit_reset_charge(orbits[3]);
        player_enter_action_substate(p, 16, 0);
        break;
    }
}

void player_update_damage_pose_action(Fighter_s2 *p)
{
    switch (p->variant) {
    case 1:
    case 2:
        switch (p->phase) {
        case 0:
            if (p->variant == 1) {
                p->anim_scale = 1.0f;
                actor_set_animation_pair(p, p->slot, 4, 2, p->slot, 4, 2);
            } else {
                p->anim_scale = 1.0f;
                actor_set_animation_pair(p, p->slot, 4, 3, p->slot, 4, 3);
            }
            p->anim_scale = p->reserve.strength;
            p->nodes[1]->scale = p->nodes[0]->scale = p->anim_scale;
            player_voice_play(p, 34);
            p->voice_ack = 0;
            p->phase++;
        case 1:
            if (anim_channels_update_playback(p)) {
                player_enter_action_substate(p, 0, 0);
                return;
            }
            anim_apply_root_motion_delta(p);
            break;
        }
        break;
    case 0:
        p->voice_ack = 0;
        player_enter_action_substate(p, 0, 0);
        break;
    }
}

void player_dispatch_action7_mode(Fighter_s2 *p)
{
    switch (p->mode) {
    case 0:
        player_update_spin_action_state(p);
        break;
    case 1:
        player_update_held_aim_state(p);
        break;
    case 2:
        player_update_damage_blend_state(p);
        break;
    case 3:
        player_update_neutral_transition(p);
        break;
    case 4:
        player_update_super_beam_action(p);
        break;
    }
}
#undef player_table
/* ---- section 3: player_spin_action_state.c ---- */
typedef struct {
    char pad0[0x8c];
    float height;
    float scale;
} SpinNode_s3;

typedef struct {
    char pad0;
    signed char variant;
    char pad02[0x14];
    signed char step;
    char pad17[5];
    short spin_frames;
    short voice_frames;
    short spin_duration;
    char pad22[0x16];
    int heading;
    char pad3c[0xdc];
    SpinNode_s3 *nodes[2];
    char pad120[0x3690];
    float scale;
    char pad37b4[0x174];
    float animation_scale;
} SpinActor_s3;

extern short player_spin_tier_frames[];
#define SET_NODE_SCALE_s3(e)           \
    (e)->scale = (e)->animation_scale; \
    (e)->nodes[1]->scale = (e)->nodes[0]->scale = (e)->scale

void player_update_spin_action_state(e) SpinActor_s3 *e;
{

    switch (e->step) {
    case 0:
        e->scale = 1.0f;
        actor_set_animation_pair(e, e->variant, 1, 2, e->variant, 1, 2);
        SET_NODE_SCALE_s3(e);
        player_voice_play(e, 34);
        player_voice_play(e, 7);
        e->voice_frames = 40;
        e->step++;
    case 1:
        if (e->voice_frames > 0) {
            e->voice_frames--;
            if (e->voice_frames == 0)
                player_voice_play(e, 34);
        }
        anim_channels_update_playback(e);
        if (!(e->nodes[0]->height < 120.0f)) {
            e->step++;
            {
                int lv = game_state.rank[0] >> 1;
                if (lv > 15)
                    lv = 15;
                e->spin_duration = e->spin_frames =
                    player_spin_tier_frames[stage_select_level_tier()];
            }
        }
        goto update_actor;
    case 2:
        e->heading += (float)(e->spin_duration - e->spin_frames) / (float)e->spin_duration *
                      math_sin_angle16(e->spin_frames << 14) * 364.0f;
        e->spin_frames--;
        if (e->spin_frames <= 0)
            e->step++;
        return;
    case 3:
        if (!(unsigned char)anim_channels_update_playback(e)) {
            goto update_actor;
        }
        e->step++;
        e->spin_frames = 60;
        e->voice_frames = 20;
        e->scale = 1.0f;
        actor_set_animation_pair(e, e->variant, 1, 3, e->variant, 1, 3);
        SET_NODE_SCALE_s3(e);
        player_voice_play(e, 41);
        return;
    case 4:
        e->heading += 0x71c;
        if (--e->voice_frames <= 0) {
            player_voice_play(e, 41);
            e->voice_frames = 20;
        }
        anim_channels_update_playback(e);
        if (--e->spin_frames > 0) {
            goto update_actor;
        }
        e->scale = 1.0f;
        actor_set_animation_pair(e, e->variant, 1, 4, e->variant, 1, 4);
        SET_NODE_SCALE_s3(e);
        player_voice_play(e, 34);
        e->voice_frames = 40;
        e->step++;
        return;
    default:
        if (e->voice_frames > 0) {
            e->voice_frames--;
            if (e->voice_frames == 0)
                player_voice_play(e, 34);
        }
        if ((unsigned char)anim_channels_update_playback(e))
            player_enter_action_substate(e, 0, 0);
        else
            goto update_actor;
        return;
    }
update_actor:
    anim_apply_root_motion_delta(e);
}
/* ---- section 4: player_aim_and_recovery.c ---- */
/* Player damage response, targeting and paired-character state. */
#define B_s4(p, o) (*(unsigned char *)((unsigned int)(p) + (o)))
#define S_s4(p, o) (*(signed char *)((unsigned int)(p) + (o)))
#define W_s4(p, o) (*(short *)((unsigned int)(p) + (o)))
#define I_s4(p, o) (*(int *)((unsigned int)(p) + (o)))
#define L_s4(p, o) (*(unsigned int *)((unsigned int)(p) + (o)))
#define F_s4(p, o) (*(float *)((unsigned int)(p) + (o)))


#define P_s4(p, o) (*(char **)((char *)(p) + (o)))

void angle16_wrap_and_clamp_signed(int *angle, int upper, int lower)
{
    int turn = 0x10000;
    if (*angle >= 0x8000)
        *angle -= turn;
    if (*angle <= -0x8000)
        *angle += turn;
    if (*angle >= upper)
        *angle = upper;
    if (*angle <= lower)
        *angle = lower;
}

void integer_approach_target(int *value, int target, int step)
{
    if (*value > target) {
        if (*value - target >= step)
            *value -= step;
        else
            *value = target;
    } else {
        if (*value - target <= -step)
            *value += step;
        else
            *value = target;
    }
}

typedef struct {
    char head[6];
    short frame;
    char pad8[32];
    float matrix[16];
    char pad68[28];
    float width, height, extend;
} Bone_s4;
typedef Vec3 Vec3_s4;
typedef ObjectPosition ActorPosition_s4;
typedef struct {
    signed char tag, player;
    char pad02[14];
    char *owner;
    char pad14[2];
    signed char phase_16;
    char pad17[5];
    short timer, frame;
    char pad20[0x18];
    int heading;
    char pad3c[0x98];
    char *aim_target;
    char padd8[0x468 - 0xd8];
    union {
        Bone_s4 bones[2];
        struct {
            char pad00[0x78];
            int sweep;
        } aim;
    } parts;
    char pad588[0x26a0 - 0x588];
    int pitch, yaw;
    char pad26a8[0x37b0 - 0x26a8];
    float blend;
    char pad37b4[0x3850 - 0x37b4];
    int target_heading;
    char pad3854[0x14];
    int turn_step;
} AimActor_s4;

#define BONE_s4(e) ((Bone_s4 *)((char *)(e)->parts.bones + stride))


void player_update_held_aim_state(e) AimActor_s4 *e;
{
    int a_;
    Vec3_s4 v, w;
    enum {
        PARTS = 0x468
    };
    const short stride = 0x90;


    switch (e->phase_16) {
    case 0:
        e->blend = 1.0f;
        actor_set_animation_pair(e, e->player, 1, 0, e->player, 1, 0);
        BONE_s4(e)->frame = 31;
        {
            Bone_s4 *pair = BONE_s4(e);
            pair->width = pair->height = 1.0f;
        }
        BONE_s4(e)->extend = 0.0f;
        player_voice_play(e, 5);
        e->phase_16++;
    case 1:
        player_select_best_weighted_target(e);
        e->parts.aim.sweep += 0x111;
        if (e->parts.aim.sweep >= 0x2000) {
            e->parts.aim.sweep = 0x2000;
            e->frame = (e->timer = 48);
            ++e->phase_16;
        }
        goto advance;
    case 2: {
        float x_, z_, d_;
        matrix_extract_translation_vec3(e->aim_target + 40, &v.x);
        vector3_subtract(&v.x, &((ActorPosition_s4 *)e->owner)->position, &v.x);
        vector3_normalize_and_get_length(&v.x);
        e->target_heading = math_atan2_angle16(v.x, v.z);
        e->target_heading &= 0xffff;
        e->heading &= 0xffff;
        e->turn_step = e->target_heading - e->heading;
        angle16_wrap_and_clamp_signed(&e->turn_step, 0x2000, -0x2000);
        integer_approach_target(&e->yaw, e->turn_step, 455);
        matrix_push_and_load(BONE_s4(e)->matrix);
        matrix_invert_lu_in_place(0);
        matrix_transform_direction((float *)&v, (float *)&w);
        matrix_pop_and_reload(1);
        x_ = w.x;
        z_ = w.z;
        d_ = math_signed_sqrt(x_ * x_ + z_ * z_);
        if (d_ == 0.0f)
            d_ = 1e-05f;
        a_ = (unsigned short)math_atan_angle16(-w.y / d_);
        angle16_wrap_and_clamp_signed(&a_, 0xaaa, -0x2000);
        integer_approach_target(&e->pitch, a_, 0x111);
    }
        anim_channels_update_playback(e);
        if (--e->timer > 0)
            goto final_update;
        else {
            player_voice_play(e, 40);
            e->timer = 3;
            e->phase_16++;
            return;
        }
    case 3: {
        float x_, z_, d_;
        matrix_extract_translation_vec3(e->aim_target + 40, &v.x);
        vector3_subtract(&v.x, &((ActorPosition_s4 *)e->owner)->position, &v.x);
        vector3_normalize_and_get_length(&v.x);
        e->target_heading = math_atan2_angle16(v.x, v.z);
        e->target_heading &= 0xffff;
        e->heading &= 0xffff;
        e->turn_step = e->target_heading - e->heading;
        angle16_wrap_and_clamp_signed(&e->turn_step, 0x2000, -0x2000);
        integer_approach_target(&e->yaw, e->turn_step, 910);
        matrix_push_and_load(BONE_s4(e)->matrix);
        matrix_invert_lu_in_place(0);
        matrix_transform_direction((float *)&v, (float *)&w);
        matrix_pop_and_reload(1);
        x_ = w.x;
        z_ = w.z;
        d_ = math_signed_sqrt(x_ * x_ + z_ * z_);
        if (d_ == 0.0f)
            d_ = 1e-05f;
        a_ = (unsigned short)math_atan_angle16(-w.y / d_);
        angle16_wrap_and_clamp_signed(&a_, 0x2000, -0x2000);
        integer_approach_target(&e->pitch, a_, 546);
    }
        if ((++e->timer & 3) == 0)
            effect_aim_glow_spawn(e->player);
        BONE_s4(e)->extend += 1.0f;
        if (!(8.0f > BONE_s4(e)->extend)) {
            BONE_s4(e)->extend = 8.0f;
            e->timer = 3;
            e->phase_16++;
        }
        goto advance;
    case 4:
        anim_channels_update_playback(e);
        if (--e->timer > 0) {
            goto final_update;
        }
        e->timer = 10;
        e->phase_16++;
        return;
    case 5:
        anim_channels_update_playback(e);
        if (--e->timer > 0) {
            goto final_update;
        }
        e->blend = 1.0f;
        actor_set_animation_pair(e, e->player, 1, 1, e->player, 1, 1);
        e->phase_16++;
        return;
    case 6:
        BONE_s4(e)->extend -= 1.0f;
        if (!(BONE_s4(e)->extend > 0.0f)) {
            BONE_s4(e)->extend = 0.0f;
            e->timer = 30;
            e->phase_16++;
        }
        goto advance;
    case 7:
        integer_approach_target(&e->yaw, 0, 910);
        integer_approach_target(&e->pitch, 0, 910);
        e->parts.aim.sweep -= 0x111;
        if (e->parts.aim.sweep <= 0) {
            e->parts.aim.sweep = 0;
            e->phase_16++;
        }
    advance:
        anim_channels_update_playback(e);
        goto final_update;
    default:
        if (!(unsigned char)anim_channels_update_playback(e))
            goto final_update;
        player_enter_action_substate(e, 0, 0);
        return;
    }
final_update:
    anim_apply_root_motion_delta(e);
}

typedef struct {
    char pad90[0x90];
    float scale;
} Limb_s4;
typedef struct {
    signed char tag, player;
    char pad2[0x14];
    signed char phase_16;
    char pad17[5];
    short timer;
    char pad1e[0xfa];
    Limb_s4 *limb[2];
    char pad120[0x3690];
    float blend;
    char pad37b4[0x174];
    float damage_blend;
} CanonActor_s4;

void player_update_damage_blend_state(actor) CanonActor_s4 *actor;
{
    switch (actor->phase_16) {
    case 0:
        actor->blend = 1.0f;
        actor_set_animation_pair(actor, actor->player, 0, 3, actor->player, 0, 3);
        actor->blend = actor->damage_blend;
        actor->limb[1]->scale = actor->limb[0]->scale = actor->blend;
        player_voice_play(actor, 34);
        player_voice_play(actor, 8);
        actor->timer = 180;
        actor->phase_16++;
    case 1:
        anim_channels_update_playback(actor);
        anim_apply_root_motion_delta(actor);
        if (--actor->timer > 0)
            return;
        player_enter_action_substate(actor, 0, 0);
        return;
    }
}

void player_update_neutral_transition(actor) CanonActor_s4 *actor;
{
    switch (actor->phase_16) {
    case 0:
        actor->blend = 1.0f;
        actor_set_animation_pair(actor, actor->player, 0, 0, actor->player, 0, 0);
        actor->phase_16++;
    case 1:
        if ((unsigned char)anim_channels_update_playback(actor)) {
            player_enter_action_substate(actor, 0, 0);
            return;
        }
        anim_apply_root_motion_delta(actor);
        return;
    }
}
/* ---- section 5: _b.c ---- */
/* Player action substates: reserve/difficulty upkeep, the action-group dispatcher and its taunt, charge,
   AI-idle, guard-pose, leap-slam, orbit-reset and damage-pose states. */
typedef struct {
    char pad[0x90];
    float scale, s94, s98;
} Node;
typedef struct {
    char pad[0x1b];
    signed char kind;
} Orbit_s5;
typedef struct {
    Orbit_s5 *orbits[4];
    char pad10[0x28 - 0x10];
    float reserve;
    float guard;
    float strength;
    char pad34[4];
    short regen;
    char pad3a[6];
} Reserve_s5;
typedef struct Fighter_s5 {
    signed char tag, slot;
    char pad02[14];
    struct Fighter_s5 *target;
    signed char group;
    char pad15;
    signed char phase;
    char pad17[5];
    short timer;
    char pad1e[2];
    short countdown;
    char pad22[6];
    Vec3 pos;
    int pitch, heading;
    char pad3c[4];
    Vec3 size;
    Vec3 vel;
    Vec3 acc;
    char pad64[0xac - 0x64];
    short hold;
    char padae[0x118 - 0xae];
    Node *nodes[2];
    char pad120[6];
    signed char flash;
    char pad127[7];
    short blink;
    char pad130[0x160 - 0x130];
    float health;
    char pad164[0x445 - 0x164];
    signed char voice_ack;
    char pad446[0x3715 - 0x446];
    signed char action;
    char pad3716[0x3732 - 0x3716];
    signed char mode;
    char pad3733[6];
    signed char variant;
    char pad373a[0x378c - 0x373a];
    float base_size;
    char pad3790[0x37a0 - 0x3790];
    float lift;
    float fall;
    char pad37a8[8];
    float anim_scale;
    char pad37b4[0x3850 - 0x37b4];
    int aim;
    char pad3854[0x3868 - 0x3854];
    int turn;
    char pad386c[0x38f8 - 0x386c];
    Reserve_s5 reserve;
} Fighter_s5;
typedef struct {
    int solo, duo;
} TierTimer_s5;


#define player_orbit_charge_countdowns ((TierTimer_s5 *)player_orbit_charge_countdowns)


#define player_table ((Fighter_s5 *)player_table)


void player_update_super_beam_action(p) Fighter_s5 *p;
{
    float t;
    int i;

    switch (p->phase) {
    case 0:
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 0, 8, p->slot, 0, 8);
        p->nodes[0]->s94 = p->nodes[0]->s98 = 10.0f;
        p->nodes[1]->s94 = p->nodes[1]->s98 = 10.0f;
        p->reserve.strength = 3.0f;
        p->anim_scale = p->reserve.strength;
        p->nodes[1]->scale = p->nodes[0]->scale = p->anim_scale;
        p->blink = 0;
        p->flash = 1;
        player_voice_play(p, 34);
        p->lift = 0.0f;
        p->acc.y = -3.6f;
        p->vel.y = -(p->acc.y * 30.0f);
        p->acc.x = p->acc.z = 0.0f;
        t = -p->vel.y -
            math_signed_sqrt(p->vel.y * p->vel.y -
                             p->acc.y * (player_super_beam_anchor->y - p->pos.y) * 4.0f);
        t /= p->acc.y * 2.0f;
        p->timer = (short)t;
        p->vel.x = (player_super_beam_anchor->x - p->pos.x) / t;
        p->vel.z = (player_super_beam_anchor->z - p->pos.z) / t;
        p->heading &= 0xffff;
        if (p->heading > 0x8000)
            p->heading -= 0x10000;
        p->turn = math_atan2_angle16(-player_super_beam_anchor->x, -player_super_beam_anchor->z);
        p->phase++;
    case 1:
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        vector3_add_in_place(&p->pos, &p->vel);
        vector3_add_in_place(&p->vel, &p->acc);
        p->heading += 3640;
        if (p->heading > p->turn)
            p->heading = p->turn;
        if (--p->timer > 0)
            return;
        p->pos = *player_super_beam_anchor;
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 0, 9, p->slot, 0, 9);
        p->anim_scale = p->reserve.strength;
        p->nodes[1]->scale = p->nodes[0]->scale = p->anim_scale;
        camera_all_slots_start_shake(2, 40, 256, 60, 0);
        player_voice_play(p, 33);
        p->phase++;
        break;
    case 2:
        if (!anim_channels_update_playback(p)) {
            anim_apply_root_motion_delta(p);
            return;
        }
        p->anim_scale = 1.0f;
        actor_set_animation_pair(p, p->slot, 0, 0, p->slot, 0, 0);
        effect_delayed_beam_spawn_attack4(p->slot, p->slot, player_super_beam_start_offset,
                                          player_super_beam_end_offset, 10.0f);
        p->timer = 85;
        player_voice_play(p, 42);
        p->phase++;
        break;
    case 3:
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        if (--p->timer > 0)
            return;
        for (i = 0; i < 4; i++) {
            if (!player_validate_living_target(i, p->slot))
                actor_hit_ko_self_by_index(&player_table[i], 17);
        }
        p->phase++;
        break;
    default:
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        break;
    }
}
#undef player_table
#undef player_orbit_charge_countdowns
/* ---- section 6: player_hurt_and_paired_hold_states.c ---- */
/* Hurt reactions by damage kind, and the paired spin-release and held-by-partner states. */
typedef Vec3 Vec3_s6;
typedef ModelBlend Node_s6;
typedef struct Actor_s6 {
    char pad0[0x1];
    signed char slot;
    char pad2[0x12];
    signed char mode;
    signed char sub;
    signed char phase;
    char pad17[0x5];
    short timer;
    short bounces;
    char pad20[0x8];
    Vec3_s6 pos;
    char pad34[0xc];
    Vec3_s6 scale;
    Vec3_s6 vel;
    Vec3_s6 acc;
    char pad64[0xb4];
    Node_s6 *node_a;
    Node_s6 *node_b;
    char pad120[0x6];
    signed char blend;
    char pad127[0x7];
    short facing;
    char pad130[0x315];
    signed char hit_lock;
    char pad446[0x22];
    union {
        Bone_s4 bones[2];
        struct {
            char pad00[0x78];
            int sweep;
        } aim;
    } parts;
    char pad588[0x2118];
    int pitch;
    int yaw;
    char pad26a8[0x1080];
    signed char state;
    signed char hit_variant;
    char pad372a[0xf];
    signed char kind;
    char pad373a[0x10];
    signed char coupled;
    signed char couple_mode;
    char pad374c[0x24];
    struct Actor_s6 *partner;
    char pad3774[0x3c];
    float anim_speed;
    char pad37b4[0x7a];
    short throw_timer;
    short throw_facing;
    char pad3832[0xc6];
    float reserve[12];
} Actor_s6;
extern void vib_players_start_pattern();
extern void actor_hit_apply_partner_by_index();
extern void actor_hit_launch_partner_by_index();
extern void effect_attach_scale_burst_create();
extern void actor_return_to_neutral();

/* Hurt reaction for damage kinds 0-3: pick the hurt animation, then play it out or bounce. */
void player_update_hurt_reaction_action(Actor_s6 *p)
{
    float *reserve = p->reserve;
    switch (p->kind) {
    case 0:
        switch (p->phase) {
        case 0:
            p->anim_speed = 1.0f;
            actor_set_animation_pair(p, p->slot, 4, 4, p->slot, 4, 4);
            p->facing = 16;
            p->blend = 0;
            p->hit_lock = 1;
            player_voice_play(p, 22);
            p->phase++;
        case 1:
            if (anim_channels_update_playback(p)) {
                player_enter_action_substate(p, 16, 0);
                return;
            }
            anim_apply_root_motion_delta(p);
            return;
        }
        break;
    case 1:
    case 2:
        switch (p->phase) {
        case 0:
            if (p->kind == 1) {
                p->anim_speed = 1.0f;
                actor_set_animation_pair(p, p->slot, 4, 0, p->slot, 4, 0);
            } else {
                p->anim_speed = 1.0f;
                actor_set_animation_pair(p, p->slot, 4, 1, p->slot, 4, 1);
            }
            p->facing = 16;
            p->blend = 0;
            p->bounces = 126;
            p->hit_lock = 1;
            player_voice_play(p, 22);
            reserve[10] = 200.0f;
            reserve[11] = 0.0f;
            p->phase++;
        case 1:
            if (p->bounces > 0) {
                p->bounces--;
                if (p->bounces == 0) {
                    camera_all_slots_start_shake(2, 40, 256, 60, 0);
                    player_voice_play(p, 33);
                    vib_players_start_pattern(19);
                }
            }
            if (anim_channels_update_playback(p)) {
                player_enter_action_substate(p, 14, 0);
                return;
            }
            anim_apply_root_motion_delta(p);
            return;
        }
        break;
    case 3:
        switch (p->sub) {
        case 0:
        case 1:
            switch (p->phase) {
            case 0:
                if (p->sub == 1) {
                    p->anim_speed = 1.0f;
                    actor_set_animation_pair(p, p->slot, 4, 0, p->slot, 4, 0);
                } else {
                    p->anim_speed = 1.0f;
                    actor_set_animation_pair(p, p->slot, 4, 1, p->slot, 4, 1);
                }
                p->facing = 16;
                p->blend = 0;
                p->bounces = 126;
                p->hit_lock = 1;
                player_voice_play(p, 18);
                p->phase++;
            case 1:
                if (p->bounces > 0) {
                    p->bounces--;
                    if (p->bounces == 0) {
                        camera_all_slots_start_shake(2, 40, 256, 60, 0);
                        player_voice_play(p, 33);
                        vib_players_start_pattern(19);
                    }
                }
                anim_channels_update_playback(p);
                anim_apply_root_motion_delta(p);
                return;
            }
            break;
        default:
            switch (p->phase) {
            case 0:
                if (p->sub == 3) {
                    p->anim_speed = 1.0f;
                    actor_set_animation_pair(p, p->slot, 4, 2, p->slot, 4, 2);
                } else {
                    p->anim_speed = 1.0f;
                    actor_set_animation_pair(p, p->slot, 4, 3, p->slot, 4, 3);
                }
                p->facing = 16;
                p->blend = 0;
                p->node_a->blend94 = p->node_a->blend98 = 30.0f;
                p->node_b->blend94 = p->node_b->blend98 = 30.0f;
                p->timer = 30;
                p->bounces = 2;
                p->hit_lock = 1;
                player_voice_play(p, 18);
                p->acc.y = -2.0f;
                p->vel.y = -(p->acc.y * 30.0f);
                p->vel.x = p->vel.z = p->acc.x = p->acc.z = 0.0f;
                p->phase++;
            case 1:
                anim_channels_update_playback(p);
                anim_apply_root_motion_delta(p);
                if (--p->timer <= 0)
                    p->phase++;
            case 2:
                vector3_add_in_place(&p->pos, &p->vel);
                vector3_add_in_place(&p->vel, &p->acc);
                if (p->vel.y > 0.0f)
                    return;
                if (!actor_landing_check(p, 0, 0))
                    break;
                if (p->bounces > 0) {
                    p->bounces--;
                    p->vel.y = -(p->vel.y * 2.0f) / 5.0f;
                } else
                    p->phase++;
                camera_all_slots_start_shake(2, 40, 256, 60, 0);
                if (p->bounces != 0) {
                    player_voice_play(p, 33);
                    vib_players_start_pattern(19);
                }
                break;
            }
            break;
        }
        break;
    }
}
void player_update_paired_spin_release();
void player_dispatch_paired_spin_state();
void player_update_held_by_partner();

/* Both hit variants run the paired spin-release dispatch. */
void player_dispatch_paired_spin_action(Actor_s6 *p)
{
    switch (p->hit_variant) {
    case 0:
    default:
        player_dispatch_paired_spin_state(p);
        break;
    }
}

/* Paired spin release: wind the sweep up and down, hit and launch the partner, then recover. */
void player_update_paired_spin_release(p) Actor_s6 *p;
{
    const short stride = 0x90;
    if (p->phase < 5 && p->partner == 0) {
        player_enter_action_substate(p, 0, 0);
        return;
    }
    switch (p->phase) {
    case 0:
        p->partner->state = p->state;
        p->anim_speed = 1.0f;
        actor_set_animation_pair(p, p->slot, 1, 1, p->slot, 1, 1);
        p->phase++;
    case 1:
        BONE_s4(p)->extend -= 1.0f;
        if (!(BONE_s4(p)->extend > 0.0f)) {
            BONE_s4(p)->extend = 0.01f;
            p->phase++;
            p->timer = 30;
            p->partner->phase++;
        }
        break;
    case 2:
        integer_approach_target(&p->yaw, 0, 910);
        integer_approach_target(&p->pitch, 0, 910);
        p->timer--;
        p->parts.aim.sweep -= 273;
        if (p->parts.aim.sweep > 0)
            break;
        p->parts.aim.sweep = 0;
        goto release;
    case 3:
        p->parts.aim.sweep += 546;
        if (p->parts.aim.sweep >= 8192) {
            p->parts.aim.sweep = 2730;
            goto advance;
        }
        break;
    case 4:
        p->parts.aim.sweep -= 546;
        if (p->parts.aim.sweep > 0)
            break;
        p->parts.aim.sweep = 0;
        p->timer = 20;
    release:
        player_sfx_play_mapped(p->partner->slot, 7);
        actor_hit_apply_partner_by_index(p, 6);
        goto advance;
    case 5:
        p->parts.aim.sweep += 546;
        if (p->parts.aim.sweep < 8192)
            break;
        p->parts.aim.sweep = 8192;
        actor_hit_apply_partner_by_index(p, 7);
        actor_hit_launch_partner_by_index(p, 7);
        effect_attach_scale_burst_create(p, 0);
        p->timer = 20;
        goto advance;
    case 6:
        if (--p->timer <= 0) {
        advance:
            p->phase++;
        }
        break;
    default:
        p->parts.aim.sweep -= 273;
        if (p->parts.aim.sweep > 0)
            break;
        p->parts.aim.sweep = 0;
        player_enter_action_substate(p, 0, 0);
        return;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
}

/* Every state byte runs the spin release (the second argument is unused). */
void player_dispatch_paired_spin_state(Actor_s6 *p)
{
    switch (p->state) {
    case 0:
        player_update_paired_spin_release(p, 0);
        break;
    default:
        player_update_paired_spin_release(p, 0);
        break;
    }
}

/* Held by the partner: follow 30 units in front of its second bone, shrunk to 0.1 from state 2. */
void player_update_held_by_partner(p) Actor_s6 *p;
{
    Vec3_s6 v;
    Actor_s6 *q = p->partner;
    if (q == 0 || q->mode != 2) {
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        p->anim_speed = 1.0f;
        actor_set_animation_pair(p, -1, 5, 51, p->slot, 5, 51);
        p->throw_facing = p->facing ^ 15;
        p->throw_timer = 0;
        p->phase++;
    case 1:
        p->couple_mode = 2;
        p->coupled = 1;
        v.x = v.y = 0.0f;
        v.z = 30.0f;
        vec3_transform_vector_with_matrix(&v, p->partner->parts.bones[1].matrix);
        p->pos = v;
        break;
    case 2:
        p->couple_mode = 2;
        p->coupled = 1;
        v.x = v.y = 0.0f;
        v.z = 30.0f;
        vec3_transform_vector_with_matrix(&v, p->partner->parts.bones[1].matrix);
        p->pos = v;
        p->scale.x = p->scale.y = p->scale.z = 0.1f;
        break;
    }
    p->partner->partner = p;
}

/* Every state byte runs the held-by-partner update (the second argument is unused). */
void player_dispatch_held_by_partner_state(Actor_s6 *p)
{
    switch (p->state) {
    case 0:
        player_update_held_by_partner(p, 0);
        break;
    default:
        player_update_held_by_partner(p, 0);
        break;
    }
}
