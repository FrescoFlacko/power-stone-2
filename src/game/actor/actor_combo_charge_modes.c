/* @unit 0c08e94c-0c090e0c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct CanonActor {
    unsigned char _l3p0[0x1];
    signed char player; /* +0x01 */
    unsigned char _l3p1[0x15];
    signed char step; /* +0x17 */
    unsigned char _l3p2[0x4];
    short timer; /* +0x1C */
    short frame; /* +0x1E */
    short delay; /* +0x20 */
    unsigned char _l3p3[0x6];
    Vec3 position; /* +0x28 */
    unsigned char _l3p3b[0x18];
    Vec3 velocity; /* +0x4C */
    Vec3 acceleration; /* +0x58 */
    unsigned char _l3p4[0xB4];
    struct ModelBlend *models[2];
    unsigned char _l3p4b[0x326];
    unsigned char turn_flag; /* +0x446 */
    unsigned char move_flag; /* +0x447 */
    unsigned char _l3p5[0x1220];
    signed char released; /* +0x1668 */
    unsigned char _l3p6[0x20B1];
    signed char variant; /* +0x371A */
    unsigned char _l3p7[0x3F];
    signed char mode_375a; /* +0x375A */
} CanonActor;
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char state;
    signed char phase;
    signed char count17;
    char pad18[4];
    short timer, struck, counter;
    short ready;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[14];
    short facing;
    char pad130;
    signed char hit;
    char pad132[0x17c - 0x132];
    float fall_speed;
    char pad180[0x430 - 0x180];
    unsigned short buttons;
    char pad432[0x446 - 0x432];
    signed char turn_flag, move_flag;
    char pad448[0x468 - 0x448];
    signed char limb_bytes[0x22e0];
    char pad2748[0x371a - 0x2748];
    signed char variant;
    char pad371b;
    signed char locked;
    char pad371d[0x3728 - 0x371d];
    signed char grab_mode;
    char pad3729;
    signed char grab_player;
    char pad372b[0x3731 - 0x372b];
    signed char idle;
    signed char subtype;
    char pad3733[0x374b - 0x3733];
    signed char flag374b;
    char pad374c[0x3760 - 0x374c];
    struct Actor *target;
    char pad3764[4];
    struct Actor *grab_target;
    char pad376c[0x3780 - 0x376c];
    float range;
    char pad3784[0x3830 - 0x3784];
    unsigned short facing_out;
    char pad3832[0x3850 - 0x3832];
    union {
        int angle;
        short heading;
    } steer;
} Actor;
typedef struct Resource {
    char pad[0x8c];
    int *frames;
} Resource;
typedef struct PlayerSlot {
    Actor *actor;
    char pad[0x3938 - 4];
} PlayerSlot;
typedef struct Sub {
    char pad0[6];
    short mode;
    char pad8[0x8c - 8];
    float scale;
    char pad90[720 - 0x90];
} Sub;
typedef struct F1_Actor {
    signed char tag, player, kind;
    char pad3[13];
    struct F1_Actor *owner;
    char pad14[3];
    signed char phase;
    char pad18[4];
    short timer, delay;
    short drift;
    char pad22[6];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x468 - 0x120];
    Sub sub[8];
    char pad1ae8[0x371a - 0x1ae8];
    signed char variant;
    char pad371b[0x3749 - 0x371b];
    signed char charging, landed;
    char pad374b[0x3760 - 0x374b];
    struct F1_Actor *target;
    char pad3764[0x382e - 0x3764];
    short combo;
} F1_Actor;
typedef ModelBlend ModelB;
typedef struct ActorB {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase, b23;
    char pad18[4];
    short timer, w30, w32, w34;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    ModelB *models[2];
    char pad120[0x430 - 0x120];
    unsigned short input;
    char pad432[0x447 - 0x432];
    signed char move_flag;
    char pad448[0x468 - 0x448];
    signed char area[0x371a - 0x468];
    signed char special;
    char pad371b[0x37a0 - 0x371b];
    float fall_gravity;
} ActorB;
typedef struct F2_Actor {
    signed char tag, player, kind;
    char pad3[20];
    signed char phase;
    char pad18[4];
    short timer, step, count;
    char pad22[6];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x446 - 0x120];
    signed char guard_a, guard_b;
    char pad448[0x1668 - 0x448];
    signed char released;
    char pad1669[0x371a - 0x1669];
    signed char variant;
} F2_Actor;
extern int anim_apply_root_motion_delta();
extern int camera_all_slots_start_shake();
extern int actor_kind_leap_anim_start();
extern int actor_item_grab_begin();
extern int actor_item_grab_dispatch();
extern int actor_face_target_anim28_begin();
extern int actor_heading_to_goal_point();
extern int actor_snap_floor_height_ahead();
extern int actor_spawn_landing_surface_effect();
extern int actor_check_tagged_opponent_grab();
extern int actor_turn_toward_goal_point();
extern int actor_align_position_to_pole();
extern int actor_set_action();
extern int actor_return_to_neutral();
extern int actor_move_effect_start();
extern int actor_move_effect_tick();
extern int effect_spawn_guided_projectile();
extern int vector3_add_in_place();
extern int actor_begin_attachment_recovery();
extern int actor_begin_immediate_attachment_attack();
extern int actor_begin_timed_attachment_attack();
extern int actor_drain_gauge();
extern int actor_find_tagged_opponent_b();
extern int actor_hop_state_tick();
extern int actor_hop_turn_begin();
extern int actor_integrate_fall_height();
extern int actor_landing_check();
extern int actor_launch_ballistic_to_target();
extern int actor_pitched_launch_dispatch();
extern int actor_push_along_heading();
extern int actor_scale_grow_spawn();
extern int actor_select_nearest_target();
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern int actor_snap_to_ground_shape();
extern int anim_channels_update_playback();
extern int collision_body_rising();
extern int effect_particle_burst_at_transform();
extern int effect_spawn_action26_shard_cluster();
extern int effect_spawn_homing_scale_projectile();
extern int effect_spawn_landing_spin_column();
extern int effect_wobble_aura_spawn();
extern int falling_pillar_shockwave_spawn();
extern int item_check_player_interaction();
extern float math_cos_angle16();
extern float math_signed_sqrt();
extern float math_sin_angle16();
extern int matrix_extract_origin_thunk();
extern int player_sfx_play();
extern int player_sfx_play_footstep_variant();
extern int player_voice_play();
extern void render_spawn_colored_attachment_effect(signed char, signed char, signed char,
                                                   signed char, short, signed char, char *, char *);
extern void render_spawn_model_attachment_effect(signed char, signed char, signed char, int, short,
                                                 signed char, char *, char *);
extern int smoke_puff_spawn_player_ring();
extern int vec_heading_toward();
void actor_begin_anim3_with_cue();
void actor_turn_launch_anim16();
void actor_turn_launch_land_anim17();
void actor_anim16_finish_tick();
void actor_anim16_turn_launch_dispatch();
void actor_high_jump_start();
void actor_high_jump_tick();
void actor_target_drop_landing_tick();
void actor_high_jump_land_tick();
void actor_high_jump_finish_tick();
void actor_high_jump_dispatch();
void actor_high_jump_mirror_begin();
void actor_delayed_launch_anim10();
void actor_grab_hop_descend_tick();
void actor_grab_hop_turn_finish_tick();
void actor_grab_hop_phase_dispatch();
void actor_hold_start_snap_to_target();
void actor_turn_hop_enter();
void actor_turn_hop_airborne();
void actor_turn_hop_recover();
void actor_turn_hop_state_dispatch();
void actor_anim31_attack_begin();
void actor_anim31_attack_tick();
void actor_begin_action_by_subtype();
void actor_action_subtype_tick();
void actor_stop_and_start_table_animation();
void actor_table_combo_tick();
void actor_table_combo_dispatch();
void actor_charge_windup_anim27();
void actor_charge_launch_tick();
void actor_pursue_owner_until36();
void actor_land_anim29_effects();
void actor_charge_shake_anim30();
void actor_charge_recover_on_anim_end();
void actor_charge_state_dispatch();
void actor_charge_hop_launch();
void actor_charge_hop_enter();
void actor_charge_hop_tick();
void actor_charge_hop_dispatch();
void actor_charge_setup_anim25();
void actor_charge_timed_bursts();
void actor_charge_cooldown();
void actor_charge_dispatch_burst_phase();
void actor_hover_charge_begin();
void actor_hover_charge_tick();
void actor_hover_launch_recover();
void actor_hover_charge_dispatch();
void actor_combo_mode_dispatch();
extern int actor_combo_chain_table[][8];
extern char actor_target_search_table[];
extern Resource *player_effect_model_banks[];
extern PlayerSlot player_table_node4[];
extern char game_effect_0c1c5f68[], game_effect_0c1c5f74[], game_effect_0c1c5f80[],
    game_effect_0c1c5f8c[];
extern char game_effect_0c1c5fc8[], game_effect_0c1c5fd4[], game_effect_0c1c5fe0[],
    game_effect_0c1c5fec[];
#undef RESET_SCALES
#define RESET_SCALES(p)                                                     \
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = \
        p->models[1]->blenda0 = 1.0f;                                       \
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = \
        p->models[1]->blend98 = 1.0f
void actor_begin_anim3_with_cue(p) Actor *p;
{
    actor_set_animation_pair(p, -1, 2, 3, -1, 2, 3);
    player_sfx_play_footstep_variant(p->player, 1);
    anim_channels_update_playback(p);
}
void actor_turn_launch_anim16(p) Actor *p;
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 16, p->player, 2, 16);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->heading = (unsigned short)(p->heading + 0x8000);
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 24);
        p->heading = actor_heading_to_goal_point(p);
        actor_turn_toward_goal_point(p, 0x4000);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 100.0f);
        p->state++;
    }
}
void actor_turn_launch_land_anim17(p) Actor *p;
{
    int landing;
    anim_channels_update_playback(p);
    landing = actor_landing_check(p, 0, 0);
    if (!(p->velocity.y > 0.0f) && landing) {
        if (p->hit && actor_find_tagged_opponent_b(p) || landing == 2) {
            actor_set_action(p, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 2, 17, p->player, 2, 17);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->state++;
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_anim16_finish_tick(p) Actor *p;
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
    }
}
void actor_anim16_turn_launch_dispatch(p) Actor *p;
{
    switch (p->state) {
    case 0:
        actor_turn_launch_anim16(p);
        break;
    case 1:
        actor_turn_launch_land_anim17(p);
        break;
    case 2:
        actor_anim16_finish_tick(p);
        break;
    }
}
void actor_high_jump_start(a) Actor *a;
{
    actor_set_animation_pair(a, a->player, 2, 3, a->player, 2, 3);
    RESET_SCALES(a);
    a->velocity.x = a->velocity.z = a->acceleration.x = a->acceleration.z = 0.0f;
    a->velocity.y = 20.0f;
    a->acceleration.y = -2.8f;
    a->phase = 0;
}
void actor_high_jump_tick(a) Actor *a;
{
    actor_turn_toward_goal_point(a, 0x9f4);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
    if ((unsigned char)anim_channels_update_playback(a)) {
        a->velocity.x = a->velocity.z = a->acceleration.x = a->acceleration.z = 0.0f;
        a->velocity.y = -25.0f;
        a->acceleration.y = -1.0f;
        actor_set_animation_pair(a, a->player, 2, 4, a->player, 2, 4);
        RESET_SCALES(a);
        a->phase++;
        a->struck = 0;
    }
}
void actor_target_drop_landing_tick(p) Actor *p;
{
    int landing;
    actor_turn_toward_goal_point(p, 0x1555);
    anim_channels_update_playback(p);
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
    if (p->hit && actor_find_tagged_opponent_b(p))
        p->struck = 1;
    landing = actor_landing_check(p, 0, 0);
    if (landing) {
        if (landing == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        if (p->struck) {
            actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
            RESET_SCALES(p);
            if (!p->variant) {
                render_spawn_colored_attachment_effect(p->player, 1, 5, 1, 21, 82,
                                                       game_effect_0c1c5f68, game_effect_0c1c5f74);
            } else {
                render_spawn_model_attachment_effect(
                    p->player, 1, 5, *player_effect_model_banks[p->player]->frames, 21, 82,
                    game_effect_0c1c5f80, game_effect_0c1c5f8c);
            }
            p->phase++;
            actor_turn_toward_goal_point(p, 0x78e3);
            actor_spawn_landing_surface_effect(p);
        } else {
            actor_set_animation_pair(p, p->player, 2, 6, p->player, 2, 6);
            RESET_SCALES(p);
            p->phase = 3;
            actor_spawn_landing_surface_effect(p);
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_high_jump_land_tick(a) Actor *a;
{
    actor_turn_toward_goal_point(a, 0x71c);
    if ((unsigned char)anim_channels_update_playback(a)) {
        actor_return_to_neutral(a);
        return;
    }
    anim_apply_root_motion_delta(a);
}
void actor_high_jump_finish_tick(a) Actor *a;
{
    if ((unsigned char)anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}
void actor_high_jump_dispatch(a) Actor *a;
{
    switch (a->phase) {
    case 0:
        actor_high_jump_tick(a);
        break;
    case 1:
        actor_target_drop_landing_tick(a);
        break;
    case 2:
        actor_high_jump_land_tick(a);
        break;
    case 3:
        actor_high_jump_finish_tick(a);
        break;
    }
}
void actor_high_jump_mirror_begin(a) Actor *a;
{
    a->facing_out = a->facing ^ 0x40;
    a->flag374b = 1;
    actor_set_animation_pair(a, a->player, 2, 9, a->player, 2, 9);
    a->timer = 10;
    actor_align_position_to_pole(a, 0.1f);
}
void actor_delayed_launch_anim10(p) Actor *p;
{
    p->flag374b = 1;
    anim_channels_update_playback(p);
    if (--p->timer <= 0) {
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 48);
        p->heading = actor_heading_to_goal_point(p);
        actor_launch_ballistic_to_target(p, 35.0f, -3.5f, 500.0f, 1.0f);
        actor_set_animation_pair(p, p->player, 2, 10, p->player, 2, 10);
        RESET_SCALES(p);
        p->timer = 5;
        p->phase++;
    }
}
void actor_grab_hop_descend_tick(p) Actor *p;
{
    int contact;
    int target;
    signed char player;
    int index;
    Vec3 position;
    if (--p->timer > 0)
        p->flag374b = 1;
    anim_channels_update_playback(p);
    if (p->fall_speed < 0.0f)
        p->velocity.y /= 2.0f;
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->hit = 0;
        if ((target = actor_check_tagged_opponent_grab(p)) != 0) {
            p->grab_player = player = target - 1;
            p->grab_mode = 3;
            actor_set_action(p, 33, 0);
            matrix_extract_origin_thunk(&player_table_node4[index = target - 1].actor->position,
                                        &position);
            effect_particle_burst_at_transform(&position, &p->pitch, player, 2);
            player_sfx_play(index, 24);
            return;
        }
    }
    contact = actor_landing_check(p, 0, 0);
    if (!(p->velocity.y > 0.0f) && contact) {
        if (contact == 2) {
            actor_set_action(p, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 2, 11, p->player, 2, 11);
            RESET_SCALES(p);
            actor_spawn_landing_surface_effect(p);
            p->turn_flag = 1;
            p->timer = 35;
            p->phase++;
        }
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}
void actor_grab_hop_turn_finish_tick(p) Actor *p;
{
    int step;
    if (p->timer < 20 && p->timer) {
        step = (unsigned short)(actor_heading_to_goal_point(p) - p->heading);
        if (step & 0x8000)
            step |= 0xffff0000;
        step /= p->timer;
        p->heading = (unsigned short)(p->heading + step);
    }
    if (p->timer)
        p->timer--;
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_grab_hop_phase_dispatch(p) Actor *p;
{
    switch (p->phase) {
    case 0:
        actor_delayed_launch_anim10(p);
        break;
    case 1:
        actor_grab_hop_descend_tick(p);
        break;
    case 2:
        actor_grab_hop_turn_finish_tick(p);
        break;
    }
}
void actor_hold_start_snap_to_target(p) Actor *p;
{
    if (p->locked) {
        actor_item_grab_begin(p);
    } else {
        if (p->grab_target) {
            if (item_check_player_interaction(p->grab_target, 3, p)) {
                p->heading = vec_heading_toward(&p->position, &p->grab_target->position);
                p->position.x = p->grab_target->position.x;
                p->position.z = p->grab_target->position.z;
            }
        }
        player_sfx_play(p->player, 14);
        p->facing_out = p->facing ^ 0x40;
        p->flag374b = 1;
        p->steer.angle = actor_heading_to_goal_point(p);
        actor_set_animation_pair(p, -1, 2, 30, -1, 2, 30);
        p->timer = 20;
        p->struck = 0;
    }
}
void actor_turn_hop_enter(p) Actor *p;
{
    int step;
    p->flag374b = 1;
    if (p->timer) {
        step = (unsigned short)(p->steer.heading - p->heading);
        step /= p->timer;
        p->heading = (unsigned short)(p->heading + step);
        p->timer--;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->position.y += 50.0f;
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 33.333f, 30);
        p->acceleration.y = 0.0f;
        actor_set_animation_pair(p, p->player, 2, 7, p->player, 2, 7);
        RESET_SCALES(p);
        p->turn_flag = 1;
        p->move_flag = 1;
        p->phase++;
    }
    actor_align_position_to_pole(p, 0.0f);
}
void actor_turn_hop_airborne(p) Actor *p;
{
    int contact;
    if (p->timer) {
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        p->timer--;
    }
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    if ((contact = actor_landing_check(p, 0, 0)) != 0 && contact != 1) {
        actor_set_action(p, 6, 0);
        return;
    }
    if (p->hit && actor_find_tagged_opponent_b(p)) {
        p->hit = 0;
        actor_set_animation_pair(p, p->player, 2, 8, p->player, 2, 8);
        p->turn_flag = 0;
        p->move_flag = 0;
        p->phase++;
        if (!p->variant) {
            render_spawn_colored_attachment_effect(p->player, 1, 5, 1, 48, 82, game_effect_0c1c5f68,
                                                   game_effect_0c1c5f74);
        } else {
            render_spawn_model_attachment_effect(p->player, 1, 5,
                                                 *player_effect_model_banks[p->player]->frames, 48,
                                                 82, game_effect_0c1c5f80, game_effect_0c1c5f8c);
        }
        return;
    }
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_turn_hop_recover(p) Actor *p;
{
    int contact;
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    if ((contact = actor_landing_check(p, 0, 0)) != 0 && contact != 1) {
        actor_set_action(p, 6, 0);
        return;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}
void actor_turn_hop_state_dispatch(p) Actor *p;
{
    if (p->locked) {
        actor_item_grab_dispatch(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_turn_hop_enter(p);
        break;
    case 1:
        actor_turn_hop_airborne(p);
        break;
    case 2:
        actor_turn_hop_recover(p);
        break;
    }
}
void actor_anim31_attack_begin(p) Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 31, p->player, 1, 31);
    p->move_flag = 2;
    p->counter = 0;
}
void actor_anim31_attack_tick(p) Actor *p;
{
    int contact;
    p->counter++;
    if (p->counter == 10) {
        if (!p->variant) {
            render_spawn_colored_attachment_effect(p->player, 1, 10, 1, 26, 66,
                                                   game_effect_0c1c5fc8, game_effect_0c1c5fd4);
        } else {
            render_spawn_model_attachment_effect(p->player, 1, 7,
                                                 *player_effect_model_banks[p->player]->frames, 26,
                                                 66, game_effect_0c1c5fe0, game_effect_0c1c5fec);
        }
    } else if (p->counter == 14) {
        if (!p->variant) {
            render_spawn_colored_attachment_effect(p->player, 1, 5, 1, 28, 82, game_effect_0c1c5f68,
                                                   game_effect_0c1c5f74);
        } else {
            render_spawn_model_attachment_effect(p->player, 1, 5,
                                                 *player_effect_model_banks[p->player]->frames, 28,
                                                 82, game_effect_0c1c5f80, game_effect_0c1c5f8c);
        }
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->move_flag = 0;
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    if ((contact = actor_landing_check(p, 0, 0)) != 0 && contact != 1)
        actor_set_action(p, 6, 0);
}
void actor_begin_action_by_subtype(p) Actor *p;
{
    switch (p->subtype) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_move_effect_start(p);
        break;
    case 2:
        actor_begin_immediate_attachment_attack(p);
        break;
    case 3:
        actor_begin_timed_attachment_attack(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_high_jump_start(p);
        break;
    case 6:
        actor_anim31_attack_begin(p);
        break;
    case 7:
        actor_begin_attachment_recovery(p);
        break;
    case 8:
        actor_begin_anim3_with_cue(p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_high_jump_mirror_begin(p);
        break;
    case 13:
        actor_hold_start_snap_to_target(p);
        break;
    case 14:
        actor_face_target_anim28_begin(p);
        break;
    }
    RESET_SCALES(p);
}
void actor_action_subtype_tick(a) Actor *a;
{
    switch (a->subtype) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_move_effect_tick(a);
        break;
    case 2:
        actor_tick_airborne_attachment_attack(a);
        break;
    case 3:
        actor_tick_timed_attachment_attack(a);
        break;
    case 4:
        actor_hop_state_tick(a);
        break;
    case 5:
        actor_high_jump_dispatch(a);
        break;
    case 6:
        actor_anim31_attack_tick(a);
        break;
    case 7:
        actor_anim14_turn_dispatch(a);
        break;
    case 8:
        actor_anim16_turn_launch_dispatch(a);
        break;
    case 9:
        actor_air_combo_dispatch(a);
        break;
    case 12:
        actor_grab_hop_phase_dispatch(a);
        break;
    case 13:
        actor_turn_hop_state_dispatch(a);
        break;
    case 14:
        actor_pitched_launch_dispatch(a);
        break;
    }
}
void actor_stop_and_start_table_animation(a) Actor *a;
{

    a->velocity.y = 0.0f;
    a->velocity.z = 0.0f;
    a->velocity.x = 0.0f;
    a->acceleration.z = 0.0f;
    a->acceleration.x = 0.0f;
    a->timer = 0;
    a->struck = 0;
    a->counter = 0;
    if (a->idle == 0)
        a->ready = 1;
    else
        a->ready = 0;
    actor_set_animation_pair(a, a->player, 1, actor_combo_chain_table[a->counter][0], a->player, 1,
                             actor_combo_chain_table[a->counter][0]);
    RESET_SCALES(a);
    a->count17++;
    actor_drain_gauge(a, 0);
}
void actor_table_combo_tick(p) Actor *p;
{
    if (p->ready) {
        if (p->timer < 6)
            actor_turn_toward_goal_point(p, 0x1555);
    }
    p->timer++;
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    if (actor_landing_check(p, 0, 0) == 2) {
        actor_set_action(p, 6, 0);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    if (p->timer == actor_combo_chain_table[p->counter][4])
        falling_pillar_shockwave_spawn(p, actor_combo_chain_table[p->counter][5]);
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    if (p->timer >= actor_combo_chain_table[p->counter][1] &&
        p->timer <= actor_combo_chain_table[p->counter][2]) {
        if ((p->buttons & 0x200 || p->buttons & 0x80) && !p->struck) {
            actor_drain_gauge(p, 0);
            p->struck = 1;
            if (p->buttons & 0x200) {
                p->idle = 0;
                p->ready = 1;
            } else {
                p->idle = 2;
                p->ready = 0;
            }
        }
    }
    if (p->timer == actor_combo_chain_table[p->counter][6]) {
        if (!p->variant) {
            render_spawn_colored_attachment_effect(p->player, 1, 5, 1,
                                                   actor_combo_chain_table[p->counter][7], 82,
                                                   game_effect_0c1c5f68, game_effect_0c1c5f74);
        } else {
            render_spawn_model_attachment_effect(p->player, 1, 5,
                                                 *player_effect_model_banks[p->player]->frames,
                                                 actor_combo_chain_table[p->counter][7], 82,
                                                 game_effect_0c1c5f80, game_effect_0c1c5f8c);
        }
        if (p->counter == 4) {
            if (!p->variant) {
                render_spawn_colored_attachment_effect(p->player, 1, 12, 1,
                                                       actor_combo_chain_table[p->counter][7], 66,
                                                       game_effect_0c1c5fc8, game_effect_0c1c5fd4);
            } else {
                render_spawn_model_attachment_effect(p->player, 1, 11,
                                                     *player_effect_model_banks[p->player]->frames,
                                                     actor_combo_chain_table[p->counter][7], 66,
                                                     game_effect_0c1c5fe0, game_effect_0c1c5fec);
            }
        }
    }
    if (p->counter == 4) {
        if (p->timer == 2) {
            p->limb_bytes[0x1200] = 0;
            p->move_flag = 3;
        } else if (p->timer == 69) {
            p->limb_bytes[0x1200] = 1;
            p->move_flag = 0;
        }
    }
    if (p->timer >= actor_combo_chain_table[p->counter][3] && p->struck) {
        p->timer = 0;
        p->struck = 0;
        p->counter++;
        actor_set_animation_pair(p, p->player, 1, actor_combo_chain_table[p->counter][0], p->player,
                                 1, actor_combo_chain_table[p->counter][0]);
        RESET_SCALES(p);
        actor_turn_toward_goal_point(p, 0x71c);
    }
}
void actor_table_combo_dispatch(p) Actor *p;
{
    switch (p->count17) {
    case 0:
        actor_stop_and_start_table_animation(p);
        break;
    case 1:
        actor_table_combo_tick(p);
        break;
    }
}
#undef RESET_SCALES
void actor_charge_windup_anim27(p) F1_Actor *p;
{
    p->phase++;
    actor_set_animation_pair(p, p->player, 1, 27, p->player, 1, 27);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    if (!p->variant) {
        p->sub[1].mode = 31;
        p->sub[1].scale = 2.0f;
    } else {
        p->sub[7].mode = 31;
        p->sub[7].scale = 2.0f;
    }
    p->owner = p->target;
    player_voice_play(p, 11);
    actor_turn_toward_goal_point(p, 0x71c);
    anim_channels_update_playback(p);
    p->charging = 1;
    p->timer = 20;
    p->delay = 3;
}
void actor_charge_launch_tick(p) F1_Actor *p;
{
    if (p->delay > 0)
        p->delay--;
    else if ((unsigned char)anim_channels_update_playback(p))
        actor_set_animation_pair(p, p->player, 1, 27, p->player, 1, 27);
    if (--p->timer <= 0) {
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 6.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 6.0f;
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->velocity.y = 35.0f;
        p->acceleration.y = -1.0f;
        p->timer = 0;
        p->phase++;
        p->owner = p->target;
        actor_drain_gauge(p, 1);
        effect_spawn_action26_shard_cluster(p, 36, 10);
        render_spawn_model_attachment_effect(p->player, 1, 5,
                                             *player_effect_model_banks[p->player]->frames, 36, 80,
                                             game_effect_0c1c5f68, game_effect_0c1c5f74);
        p->charging = 0;
        return;
    }
    actor_turn_toward_goal_point(p, 0x71c);
    p->charging = 1;
}
void actor_pursue_owner_until36(p) F1_Actor *p;
{
    float x, z, speed;
    if (p->timer == 1)
        player_voice_play(p, 35);
    actor_turn_toward_goal_point(p, 0xaaa);
    x = p->position.x - p->owner->position.x;
    z = p->position.z - p->owner->position.z;
    speed = math_signed_sqrt(x * x + z * z);
    if (speed > 50.0f)
        speed = 50.0f;
    speed /= (float)p->timer / 2.0f + 1.0f;
    p->velocity.z = math_cos_angle16(p->heading) * speed;
    p->velocity.x = math_sin_angle16(p->heading) * speed;
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (++p->timer >= 36) {
        actor_set_animation_pair(p, p->player, 1, 28, p->player, 1, 28);
        render_spawn_model_attachment_effect(p->player, 1, 5,
                                             *player_effect_model_banks[p->player]->frames, 17, 0,
                                             game_effect_0c1c5f80, game_effect_0c1c5f8c);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->timer = 19;
        p->acceleration.y = -3.0f;
        p->combo = 0;
        p->phase++;
        return;
    }
    if ((unsigned char)anim_channels_update_playback(p))
        actor_set_animation_pair(p, p->player, 1, 27, p->player, 1, 27);
}
void actor_land_anim29_effects(p) F1_Actor *p;
{
    p->landed = 1;
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0)) {
        actor_snap_to_ground_shape(p);
        actor_set_animation_pair(p, p->player, 1, 29, p->player, 1, 29);
        render_spawn_model_attachment_effect(p->player, 1, 5,
                                             *player_effect_model_banks[p->player]->frames, 16, 66,
                                             game_effect_0c1c5f68, game_effect_0c1c5f74);
        effect_spawn_landing_spin_column(p);
        camera_all_slots_start_shake(2, 20, 256, 30, 0);
        actor_scale_grow_spawn(p);
        actor_spawn_landing_surface_effect(p);
        player_voice_play(p, 36);
        p->drift = 16;
        p->phase++;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
}
void actor_charge_shake_anim30(p) F1_Actor *p;
{
    float z, x;
    p->charging = 1;
    if (p->drift > 0)
        p->drift--;
    z = (float)(p->drift / 2) * math_cos_angle16(p->heading);
    x = (float)(p->drift / 2) * math_sin_angle16(p->heading);
    if (p->drift & 1) {
        p->position.x += x;
        p->position.z += z;
    } else {
        p->position.x -= x;
        p->position.z -= z;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 1, 30, p->player, 1, 30);
        p->models[0]->blend94 = p->models[0]->blend98 = 30.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 30.0f;
        if (!p->variant) {
            p->sub[1].mode = 15;
            p->sub[1].scale = 1.0f;
        } else {
            p->sub[7].mode = 15;
            p->sub[7].scale = 1.0f;
            p->phase++;
        }
    }
}
void actor_charge_recover_on_anim_end(p) F1_Actor *p;
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_charge_state_dispatch(p) F1_Actor *p;
{
    switch (p->phase) {
    case 0:
        actor_charge_windup_anim27(p);
        break;
    case 1:
        actor_charge_launch_tick(p);
        break;
    case 2:
        actor_pursue_owner_until36(p);
        break;
    case 3:
        actor_land_anim29_effects(p);
        break;
    case 4:
        actor_charge_shake_anim30(p);
        break;
    case 5:
        actor_charge_recover_on_anim_end(p);
        break;
    }
}
void actor_charge_hop_launch(p) ActorB *p;
{
    p->velocity.x = p->velocity.z = 0.0f;
    p->velocity.y = 10.0f;
    p->acceleration.y = -0.4f;
    actor_set_animation_pair(p, p->player, 1, 17, p->player, 1, 17);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->timer = 0;
    p->b23 = 1;
}
void actor_charge_hop_enter(p) ActorB *p;
{
    actor_charge_hop_launch(p);
    p->w30 = 0;
    player_voice_play(p, 9);
    actor_drain_gauge(p, 0);
}
void actor_charge_hop_tick(p) ActorB *p;
{
    p->timer++;
    if (p->timer == 1) {
        p->area[0x1200] = 0;
        p->move_flag = 3;
    } else if (p->timer == 9) {
        if (!p->special)
            render_spawn_colored_attachment_effect(p->player, 1, 12, 1, 18, 66,
                                                   game_effect_0c1c5fc8, game_effect_0c1c5fd4);
        else
            render_spawn_model_attachment_effect(p->player, 1, 11,
                                                 *player_effect_model_banks[p->player]->frames, 18,
                                                 66, game_effect_0c1c5fe0, game_effect_0c1c5fec);
        if (!p->special)
            render_spawn_colored_attachment_effect(p->player, 1, 5, 1, 18, 82, game_effect_0c1c5f68,
                                                   game_effect_0c1c5f74);
        else
            render_spawn_model_attachment_effect(p->player, 1, 5,
                                                 *player_effect_model_banks[p->player]->frames, 18,
                                                 82, game_effect_0c1c5f80, game_effect_0c1c5f8c);
    } else if (p->timer == 56) {
        p->area[0x1200] = 1;
        p->move_flag = 0;
    } else if (p->timer != 40) {
        if (p->timer > 30 && (p->input & 0x200))
            if (p->w30 < 4) {
                actor_charge_hop_launch(p);
                actor_drain_gauge(p, 0);
                p->w30++;
            }
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_apply_root_motion_delta(p);
    if (actor_landing_check(p, 0, 0) && p->velocity.y < 0.0f) {
        smoke_puff_spawn_player_ring(p->player, &p->position);
        actor_set_action(p, 6, 0);
        return;
    }
    if (p->timer == 15) {
        effect_spawn_homing_scale_projectile(p);
        p->velocity.y = 10.0f;
        p->acceleration.y = p->fall_gravity;
    }
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_charge_hop_dispatch(p) ActorB *p;
{
    switch (p->b23) {
    case 0:
        actor_charge_hop_enter(p);
        break;
    case 1:
        actor_charge_hop_tick(p);
        break;
    }
}
void actor_charge_setup_anim25(p) F2_Actor *p;
{
    actor_set_animation_pair(p, p->player, 1, 25, p->player, 1, 25);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->count = p->step = p->timer = 0;
    p->guard_a = 2;
    p->guard_b = 3;
    p->released = 0;
    p->phase++;
}
void actor_charge_timed_bursts(p) F2_Actor *p;
{
    p->timer++;
    if (p->timer == 26) {
        if (!p->variant)
            render_spawn_colored_attachment_effect(p->player, 1, 12, 1, 112, 66,
                                                   game_effect_0c1c5fc8, game_effect_0c1c5fd4);
        else
            render_spawn_model_attachment_effect(p->player, 1, 11,
                                                 *player_effect_model_banks[p->player]->frames, 112,
                                                 66, game_effect_0c1c5fe0, game_effect_0c1c5fec);
    }
    if (p->timer == 25) {
        actor_drain_gauge(p, 2);
        effect_wobble_aura_spawn(p, 115);
    }
    if (p->timer > 31 && p->timer < 136 && p->timer % 5 == 0) {
        effect_spawn_guided_projectile(p, p->timer & 3);
        player_voice_play(p, 34);
    }
    if (p->timer == 140) {
        p->released = 1;
        p->guard_a = 0;
        p->guard_b = 0;
        p->phase++;
        p->timer = 60;
    }
    anim_apply_root_motion_delta(p);
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}
void actor_charge_cooldown(p) F2_Actor *p;
{
    if (p->timer) {
        p->timer--;
    } else {
        anim_apply_root_motion_delta(p);
        if ((unsigned char)anim_channels_update_playback(p))
            actor_return_to_neutral(p);
    }
}
void actor_charge_dispatch_burst_phase(p) F2_Actor *p;
{
    switch (p->phase) {
    case 0:
        actor_charge_setup_anim25(p);
        break;
    case 1:
        actor_charge_timed_bursts(p);
        break;
    case 2:
        actor_charge_cooldown(p);
        break;
    }
}
void actor_hover_charge_begin(p) CanonActor *p;
{
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->velocity.y = 0.0f;
    p->acceleration.y = -0.3f;
    actor_set_animation_pair(p, p->player, 1, 26, p->player, 1, 26);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->timer = 0;
    p->frame = 0;
    p->delay = 0;
    p->step++;
    p->turn_flag = 2;
    p->move_flag = 3;
    p->released = 0;
}

void actor_hover_charge_tick(p) CanonActor *p;
{
    p->timer++;
    if (p->timer == 26) {
        if (!p->variant)
            render_spawn_colored_attachment_effect(p->player, 1, 12, 1, 112, 66,
                                                   game_effect_0c1c5fc8, game_effect_0c1c5fd4);
        else
            render_spawn_model_attachment_effect(p->player, 1, 11,
                                                 *player_effect_model_banks[p->player]->frames, 112,
                                                 66, game_effect_0c1c5fe0, game_effect_0c1c5fec);
    }
    p->velocity.y = (p->timer & 32) ? 2.3f : -2.0f;
    vector3_add_in_place(&p->position, &p->velocity);
    if (p->timer == 25) {
        actor_drain_gauge(p, 2);
        effect_wobble_aura_spawn(p, 115);
    }
    if (p->timer > 31 && p->timer < 136 && p->timer % 5 == 0) {
        effect_spawn_guided_projectile(p, p->timer & 3);
        player_voice_play(p, 34);
    }
    if (p->timer == 140) {
        p->released = 1;
        p->turn_flag = 0;
        p->move_flag = 0;
        p->step++;
        p->frame = 60;
    }
    anim_apply_root_motion_delta(p);
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_hover_launch_recover(p) CanonActor *p;
{
    p->timer++;
    if (p->timer < 208) {
        if (p->timer & 32)
            p->velocity.y = 2.3f;
        else
            p->velocity.y = -2.0f;
    } else if (p->timer == 208) {
        p->velocity.y = 19.0f;
        p->acceleration.y = -1.0f;
    } else {
        goto integrate_both;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    goto update_animation;
integrate_both:
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
update_animation:
    if (p->frame)
        p->frame--;
    else {
        anim_apply_root_motion_delta(p);
        if ((unsigned char)anim_channels_update_playback(p))
            actor_return_to_neutral(p);
    }
}

void actor_hover_charge_dispatch(p) CanonActor *p;
{
    switch (p->step) {
    case 0:
        actor_hover_charge_begin(p);
        break;
    case 1:
        actor_hover_charge_tick(p);
        break;
    case 2:
        actor_hover_launch_recover(p);
        break;
    }
}

void actor_combo_mode_dispatch(p) CanonActor *p;
{
    switch (p->mode_375a) {
    case 0:
        actor_table_combo_dispatch((void *)p);
        break;
    case 1:
        actor_charge_dispatch_burst_phase((void *)p);
        break;
    case 2:
        actor_charge_state_dispatch((void *)p);
        break;
    case 3:
        actor_charge_hop_dispatch((void *)p);
        break;
    case 4:
        actor_hover_charge_dispatch(p);
        break;
    case 5:
        actor_charge_state_dispatch((void *)p);
        break;
    }
}
