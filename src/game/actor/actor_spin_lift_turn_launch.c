/* @unit 0c0ba1c4-0c0bac3c @data 0c1c6e58-0c1c6e70 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
extern unsigned int game_frame_counter;
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_apply_uniform_model_scale(void *, float);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern unsigned char anim_channels_update_playback(void *);
extern void matrix_extract_translation_vec3(void *, void *);
extern void smoke_puff_spawn_colored_single(int, void *);
extern void vector3_add_in_place(void *, void *);
extern void effect_spawn_charge_by_kind(void *, int);
extern void actor_drain_gauge(void *, int);
extern void actor_return_to_neutral(void *);
#define Actor Actor_s1
#define Model Model_s1
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char step;
    char pad16[6];
    short timer;
    char pad1e[0x38 - 0x1e];
    int heading;
    char pad3c[0x4c - 0x3c];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x375a - 0x120];
    signed char stance;
    char pad375b[0x3850 - 0x375b];
    int turn_target;
} Actor;

void actor_anim16_slide_start(Actor *p)
{
    actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_apply_uniform_model_scale(p, 0.8f);
    if (p->stance == 1) {
        p->velocity.x = math_sin_angle16(p->heading) * 15.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 15.0f;
        p->acceleration.x = -p->velocity.x / 20.0f;
        p->acceleration.z = -p->velocity.z / 20.0f;
        p->timer = 20;
    } else {
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
    }
    p->acceleration.y = 0.0f;
    p->velocity.y = 0.0f;
    p->turn_target = 0x1c71;
    p->step++;
}

#undef Actor
#undef Model
#define Actor Actor_s2
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char step;
    char pad16[6];
    short timer, timer2, timer3, timer4;
    char pad24[4];
    Vec3 position;
    int pitch, heading;
    char pad3c[16];
    Vec3 velocity, acceleration;
    char pad64[0x375a - 0x64];
    signed char stance;
    char pad375b[0x37c8 - 0x375b];
    float base_height;
} Actor;
extern GamePlayer player_table[];

void actor_tick_turn_launch_transition(Actor *p)
{
    Vec3 pos;
    if (p->timer != 0) {
        if (p->stance == 1) {
            if (game_frame_counter % 17u == 0) {
                matrix_extract_translation_vec3(
                    &((Actor_s2 *)player_table[p->player].part_a)->position, &pos);
                pos.y = p->position.y;
                smoke_puff_spawn_colored_single(p->player, &pos);
                matrix_extract_translation_vec3(
                    &((Actor_s2 *)player_table[p->player].models[15])->position, &pos);
                pos.y = p->position.y;
                smoke_puff_spawn_colored_single(p->player, &pos);
            }
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        p->timer--;
    }
    if (anim_channels_update_playback(p)) {
        actor_apply_uniform_model_scale(p, 1.0f);
        p->velocity.y = 10.0f;
        p->acceleration.y = -1.0f;
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        p->timer = 0;
        p->timer2 = 0;
        p->timer3 = 0;
        p->timer4 = 0;
        p->base_height = p->position.y;
        effect_spawn_charge_by_kind(p, 0);
        effect_spawn_charge_by_kind(p, 1);
        effect_spawn_charge_by_kind(p, 2);
        effect_spawn_charge_by_kind(p, 2);
        actor_drain_gauge(p, 1);
        p->step++;
    }
}

#undef Actor
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char step;
    char pad16[6];
    short timer, timer2, timer3, timer4;
    char pad24[4];
    Vec3 position;
    int pitch, heading;
    char pad3c[16];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[5];
    signed char effect_id;
    char pad126[0x168 - 0x126];
    float floor;
    char pad16c[0x3749 - 0x16c];
    signed char landed;
    char pad374a[0x37c8 - 0x374a];
    float base_height;
    char pad37cc[0x382c - 0x37cc];
    short w382c;
    char pad382e[0x3850 - 0x382e];
    int turn_target;
} Actor;

extern int rand(void);
extern void actor_select_player_animation(Actor *, int);
extern void effect_spawn_above_parent(Actor *, int);
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern void actor_spawn_landing_surface_effect(Actor *);

void actor_spin_lift_smoke_puff(Actor *p)
{
    Vec3 pos;
    float r;
    if (game_frame_counter % 10 == 0) {
        r = (float)(rand() % 200) + 100.0f;
        pos.x = p->position.x + r * math_sin_angle16(p->heading);
        pos.z = p->position.z + r * math_cos_angle16(p->heading);
        pos.y = p->floor;
        smoke_puff_spawn_colored_single(p->player, &pos);
    }
}

void actor_spin_lift_tick(Actor *p)
{
    short t[12] = {3, 3, 5, 4, 8, 5, 12, 6, 18, 7, 18, 7};
    short i;
    vector3_add_in_place(&p->position, &p->velocity);
    p->heading = (unsigned short)(p->heading + (short)p->turn_target);
    actor_spin_lift_smoke_puff(p);
    if (++p->timer2 >= 10) {
        p->timer2 = 0;
        p->timer3++;
        p->turn_target += 910;
        if (p->timer3 <= 2) {
            actor_select_player_animation(p, 98);
        } else {
            for (i = 0; i < 5; i++) {
                if (t[i * 2] > p->timer)
                    break;
            }
            if (p->timer3 <= t[i * 2 + 1]) {
                actor_select_player_animation(p, 98);
                if (i == 2)
                    ; /* ROM keeps this compare (cmp/eq #2 in the bra delay slot); it also stops SHC merging the two anim-98 calls */
            } else {
                actor_select_player_animation(p, 99);
                p->acceleration.y = -1.2f;
                p->velocity.x = -(math_sin_angle16(p->heading) * 6.0f);
                p->velocity.z = -(math_cos_angle16(p->heading) * 6.0f);
                p->timer = 3;
                p->step++;
            }
        }
    }
    switch (p->timer4) {
    case 0:
        if (p->position.y < p->base_height)
            return;
        effect_spawn_above_parent(p, 0);
        p->effect_id = 52;
        p->timer4++;
        break;
    case 1:
        if (p->base_height + 200.0f > p->position.y)
            return;
        effect_spawn_above_parent(p, 1);
        p->effect_id = 53;
        p->timer4++;
        break;
    case 2:
        if (p->base_height + 400.0f > p->position.y)
            return;
        effect_spawn_above_parent(p, 2);
        p->effect_id = 54;
        p->timer4++;
        break;
    }
}

void actor_spin_lift_fall_tick(Actor *p)
{
    int n;
    if (p->timer) {
        if (!--p->timer) {
            actor_set_animation_pair(p, p->player, 1, 20, p->player, 1, 20);
            p->models[0]->blend94 = p->models[0]->blend98 = 8.0f;
            p->models[1]->blend94 = p->models[1]->blend98 = 8.0f;
            actor_apply_uniform_model_scale(p, 1.3f);
        }
    } else if (anim_channels_update_playback(p)) {
        actor_set_action(p, 5, 7);
        return;
    }
    p->w382c = 0;
    p->landed = 1;
    if (p->velocity.y < 0.0f && (n = actor_landing_check(p, 0, 0)) != 0) {
        if (n != 1) {
            actor_set_action(p, 6, 0);
            return;
        }
        actor_set_animation_pair(p, p->player, 1, 17, p->player, 1, 17);
        actor_spawn_landing_surface_effect(p);
        p->step++;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_spin_lift_end_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_spin_lift_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_anim16_slide_start((void *)p);
        return;
    case 1:
        actor_tick_turn_launch_transition((void *)p);
        return;
    case 2:
        actor_spin_lift_tick(p);
        return;
    case 3:
        actor_spin_lift_fall_tick(p);
        return;
    case 4:
        actor_spin_lift_end_tick(p);
        return;
    }
}

#undef Actor
#undef Vec3
#undef Model
#define Actor Actor_s3
#define Model Model_s3
/* Turn-in-place launch: start animation 14/15, turn toward the stored heading over a few frames, spawn the
   launch effect once the frame passes its threshold, and the follow-up animation 18 start. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char step;
    char pad16[6];
    short timer;
    char pad1e[2];
    short count;
    char pad22[0x38 - 0x22];
    int heading;
    char pad3c[0x118 - 0x3c];
    Model *models[2];
    char pad120[0x3731 - 0x120];
    signed char grabbed;
    char pad3732[0x375a - 0x3732];
    signed char stance;
    char pad375b[0x3850 - 0x375b];
    int turn_target;
} Actor;
extern int actor_heading_to_goal_point(Actor *);
extern void effect_owner_growth_spawn(Actor *, signed char);
extern void effect_spawn_visual_fade_in_shrink(Actor *, int);
extern void effect_homing_shot_cluster_spawn(Actor *, int);
extern void effect_owner_pulse_envelope_spawn(Actor *, int);

void actor_turn_launch_start(Actor *p)
{
    actor_drain_gauge(p, 0);
    if (p->stance != 3)
        actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
    else
        actor_set_animation_pair(p, p->player, 1, 15, p->player, 1, 15);
    p->models[0]->blend9c =
        (p->models[0]->blenda0 = (p->models[1]->blend9c = (p->models[1]->blenda0 = 1.0f)));
    p->models[0]->blend94 =
        (p->models[1]->blend94 = (p->models[0]->blend98 = (p->models[1]->blend98 = 1.0f)));
    p->timer = 0;
    if (p->grabbed == 0) {
        p->count = 4;
        p->turn_target = actor_heading_to_goal_point(p);
    } else {
        p->count = 0;
    }
    p->step++;
}

void actor_turn_launch_tick(Actor *p)
{
    register long d;
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->count) {
        d = (unsigned short)(((short)p->turn_target) - p->heading);
        if (d & 0x8000)
            d |= 0xffff0000;
        if (p->count > 0)
            p->heading = (unsigned short)(p->heading + (d / p->count));
        p->count--;
    }
    if (p->models[0]->frame < 10.0f)
        return;
    if (!p->timer) {
        effect_owner_growth_spawn(p, 0);
        effect_spawn_visual_fade_in_shrink(p, 0);
        p->timer++;
    }
}

void actor_turn_launch_substate(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_turn_launch_start(p);
        break;
    case 1:
        actor_turn_launch_tick(p);
        break;
    }
}

void actor_turn_launch_followup_start(Actor *p)
{
    actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
    p->models[0]->blend9c =
        (p->models[0]->blenda0 = (p->models[1]->blend9c = (p->models[1]->blenda0 = 1.0f)));
    p->models[0]->blend94 =
        (p->models[1]->blend94 = (p->models[0]->blend98 = (p->models[1]->blend98 = 1.0f)));
    effect_homing_shot_cluster_spawn(p, 0);
    effect_owner_pulse_envelope_spawn(p, 1);
    p->step++;
}


void actor_turn_launch_burst_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->models[0]->frame == 75.0f) {
        effect_homing_shot_cluster_spawn(p, p->stance == 2 ? 1 : 2);
        effect_homing_shot_cluster_spawn(p, 3);
        if (p->stance == 2)
            effect_homing_shot_cluster_spawn(p, 4);
        actor_drain_gauge(p, 2);
    }
    if (!(p->models[0]->frame < 96.0f)) {
        actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->step++;
    }
}

void actor_turn_launch_recover_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->models[0]->frame == 32.0f) {
        int heading = p->heading;
        p->heading += 0x1000;
        if (p->stance == 2)
            effect_homing_shot_cluster_spawn(p, 1);
        else
            effect_homing_shot_cluster_spawn(p, 2);
        p->heading = heading;
    }
}

void actor_turn_launch_followup_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_turn_launch_followup_start(p);
        return;
    case 1:
        actor_turn_launch_burst_tick(p);
        return;
    case 2:
        actor_turn_launch_recover_tick(p);
        return;
    }
}
#undef Actor
#undef Model

#define Actor Actor_s4
#define Model Model_s4
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[19];
    signed char phase;
    signed char step;
    char pad17[0x118 - 0x17];
    Model *models[2];
    char pad120[0x375a - 0x120];
    signed char stance;
} Actor;
extern void anim_apply_root_motion_delta(void *);
void actor_anim6_pose_start(Actor *p);
void actor_anim6_pose_tick(Actor *p);

void actor_stance_launch_dispatch(Actor *p)
{
    switch (p->stance) {
    case 0:
        actor_turn_launch_substate((void *)p);
        break;
    case 1:
        actor_spin_lift_dispatch((void *)p);
        break;
    case 2:
        actor_turn_launch_followup_dispatch((void *)p);
        break;
    case 3:
        actor_turn_launch_substate((void *)p);
        break;
    case 4:
        actor_spin_lift_dispatch((void *)p);
        break;
    case 5:
        actor_turn_launch_followup_dispatch((void *)p);
        break;
    }
}

void actor_anim6_pose_start(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->step++;
}

void actor_anim6_pose_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        p->phase++;
    anim_apply_root_motion_delta(p);
}

void actor_anim6_pose_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_anim6_pose_start(p);
        break;
    case 1:
        actor_anim6_pose_tick(p);
        break;
    }
}
#undef Actor
#undef Model
