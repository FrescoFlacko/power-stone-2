/* @unit 0c08d170-0c08e0ac @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_camera.h"
#include "ps2_render.h"
typedef ModelBlend Node;
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[18];
    signed char state;
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[4];
    Vec3 position; /* 0x28 */
    int pitch; /* 0x34 */
    int heading; /* 0x38 */
    int roll; /* 0x3c */
    char pad_40[12];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x12e - 0x120];
    short field_12e; /* 0x12e */
    char pad_130;
    signed char pending; /* 0x131 */
    char pad_132[0x168 - 0x132];
    float field_168; /* 0x168 */
    char pad_16c[0x17c - 0x16c];
    float field_17c; /* 0x17c */
    char pad_180[0x42c - 0x180];
    unsigned short field_42c; /* 0x42c */
    char pad_42e[0x430 - 0x42e];
    unsigned short buttons;
    char pad_432[0x445 - 0x432];
    signed char triggered;
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x3715 - 0x448];
    signed char field_3715; /* 0x3715 */
    char pad_3716[0x371a - 0x3716];
    signed char airborne; /* 0x371a */
    char pad_371b[0x3728 - 0x371b];
    signed char field_3728; /* 0x3728 */
    char pad_3729;
    signed char field_372a; /* 0x372a */
    char pad_372b[0x3731 - 0x372b];
    signed char blocked;
    char pad_3732[0x3739 - 0x3732];
    signed char field_3739; /* 0x3739 */
    char pad_373a[5];
    signed char field_373f; /* 0x373f */
    char pad_3740[0x3746 - 0x3740];
    signed char field_3746; /* 0x3746 */
    char pad_3747[0x374b - 0x3747];
    signed char active; /* 0x374b */
    char pad_374c[0x375a - 0x374c];
    signed char mode_375a; /* 0x375a */
    char pad_375b[0x3770 - 0x375b];
    Actor *partner;
    char pad_3774[0x378c - 0x3774];
    float field_378c; /* 0x378c */
    char pad_3790[0x37a0 - 0x3790];
    float field_37a0; /* 0x37a0 */
    char pad_37a4[0x37b8 - 0x37a4];
    float gauge;
    char pad_37bc[0x37c0 - 0x37bc];
    float field_37c0; /* 0x37c0 */
    char pad_37c4[0x37dc - 0x37c4];
    Vec3 saved; /* 0x37dc */
    char pad_37e8[0x380c - 0x37e8];
    Vec3 goal; /* 0x380c */
    char pad_3818[0x382a - 0x3818];
    short field_382a; /* 0x382a */
    char pad_382c[4];
    short field_3830; /* 0x3830 */
    char pad_3832[0x3850 - 0x3832];
    int desired_heading;
};
typedef struct {
    Actor *obj;
    char pad4[0x3938 - 4];
} PlayerSlot;
extern PlayerSlot player_table_node2[];
extern void player_voice_play(Actor *, int);
extern int actor_heading_to_goal_point(Actor *);
extern void actor_select_player_animation(Actor *, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int anim_channels_update_playback(Actor *);
extern void effect_homing_shot_cluster_spawn(Actor *, int);
extern void effect_owner_pulse_envelope_spawn(Actor *, int);
extern void effect_owner_charge_aura_spawn(Actor *, int);
extern void actor_drain_gauge(Actor *, int);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void effect_owner_spin_pulse_spawn(Actor *, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern float vector3_point_distance(Vec3 *, Vec3 *);
extern int round_is_active_stage_four(void);

void actor_goal_leap_start(Actor *a)
{
    Vec3 d;
    int angle;

    actor_set_animation_pair(a, a->player, 1, 19, a->player, 1, 19);
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    player_voice_play(a, 34);
    actor_select_player_animation(a, 101);
    a->field_20 = 4;
    a->field_22 = 0;
    a->heading = actor_heading_to_goal_point(a);
    d.x = a->goal.x - a->position.x;
    d.y = a->goal.y - a->position.y + 100.0f;
    d.z = a->goal.z - a->position.z;
    if (!d.y)
        d.y = 1e-05f;
    angle = math_atan_angle16(math_signed_sqrt(d.x * d.x + d.z * d.z) / d.y);
    if (d.y < 0.0f)
        angle += 0x8000;
    a->pitch = angle - 0x4000;
    a->velocity.x = math_sin_angle16(a->heading) * math_cos_angle16(a->pitch) * 36.0f;
    a->velocity.z = math_cos_angle16(a->heading) * math_cos_angle16(a->pitch) * 36.0f;
    a->velocity.y = -(math_sin_angle16(a->pitch) * 36.0f);
}

void actor_goal_leap_prepare(Actor *a)
{
    actor_set_animation_pair(a, a->player, 1, 18, a->player, 1, 18);
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    effect_homing_shot_cluster_spawn(a, 0);
    effect_owner_pulse_envelope_spawn(a, 1);
    a->substep++;
}

void actor_goal_leap_launch_tick(Actor *a)
{
    anim_channels_update_playback(a);
    if (a->nodes[0]->frame < 60.0f)
        return;
    if (a->mode_375a == 1)
        effect_owner_charge_aura_spawn(a, 3);
    actor_drain_gauge(a, 1);
    matrix_extract_origin_thunk((Vec3 *)((char *)player_table_node2[a->player].obj + 40),
                                &a->position);
    actor_goal_leap_start(a);
    effect_owner_spin_pulse_spawn(a, 0);
    a->timer = 25;
    a->saved = a->position;
    vector3_add_in_place(&a->position, &a->velocity);
    a->timer2 = 5;
    a->substep++;
}

void actor_goal_leap_flight_tick(Actor *a)
{
    a->field_3830 = a->field_12e & ~15;
    a->active = 11;
    anim_channels_update_playback(a);
    if (actor_landing_check(a, 0, 0) == 2) {
        actor_set_action(a, 6, 0);
        return;
    }
    a->timer--;
    if ((a->timer <= 0 && !a->field_22) ||
        18.0f > vector3_point_distance(&a->position, &a->saved) ||
        (a->timer < 15 && (a->field_42c & 0x200))) {
        if (--a->timer2 <= 0 || round_is_active_stage_four()) {
            actor_set_animation_pair(a, a->player, 1, 20, a->player, 1, 20);
            a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c =
                a->nodes[1]->blenda0 = 1.0f;
            a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 =
                a->nodes[1]->blend98 = 1.0f;
            a->roll = 0;
            a->pitch = 0;
            a->velocity.x = -(math_sin_angle16(a->heading) * 5.0f);
            a->velocity.z = -(math_cos_angle16(a->heading) * 5.0f);
            a->acceleration.x = a->acceleration.z = 0.0f;
            a->velocity.y = 32.0f;
            a->acceleration.y = a->field_37a0;
            a->timer = 0;
            a->active = 0;
            a->substep = 4;
            return;
        }
        actor_set_animation_pair(a, -1, 4, 61, -1, 4, 61);
        effect_owner_charge_aura_spawn(a, 0);
        effect_owner_charge_aura_spawn(a, 1);
        a->timer = 80;
        a->substep++;
        return;
    }
    if (!a->field_22 && a->field_20) {
        if (a->pending)
            a->field_22 = 1;
    } else if (--a->field_22 <= 0) {
        if (a->field_20) {
            if (--a->field_20 == 0)
                actor_select_player_animation(a, 102);
            else
                actor_select_player_animation(a, 101);
        }
        a->field_22 = 0;
    }
    a->saved = a->position;
    vector3_add_in_place(&a->position, &a->velocity);
}

void actor_goal_leap_relaunch_tick(Actor *a)
{
    short t;

    a->field_3830 = a->field_12e & ~15;
    a->active = 1;
    anim_channels_update_playback(a);
    if (a->timer)
        a->timer--;
    t = a->timer;
    if (!t || (t < 50 && !(a->field_42c & 0x200))) {
        actor_goal_leap_start(a);
        effect_owner_spin_pulse_spawn(a, 0);
        effect_owner_charge_aura_spawn(a, 2);
        a->timer = 25;
        a->saved = a->position;
        vector3_add_in_place(&a->position, &a->velocity);
        a->substep = 2;
    }
}

extern void actor_return_to_neutral(Actor *);
extern int actor_stick_held(Actor *);
extern int actor_stick_heading(Actor *);
extern void actor_spawn_goal_leap_projectile(Actor *, int);

#define RESET_GOAL_ANIMATION(p)      \
    do {                             \
        Node *right = (p)->nodes[1]; \
        Node *left = (p)->nodes[0];  \
        right->sa0 = 1.0f;           \
        right->s9c = 1.0f;           \
        left->sa0 = 1.0f;            \
        left->s9c = 1.0f;            \
        right = (p)->nodes[1];       \
        left = (p)->nodes[0];        \
        right->s98 = 1.0f;           \
        left->s98 = 1.0f;            \
        right->s94 = 1.0f;           \
        left->s94 = 1.0f;            \
    } while (0)

#define RESET_ANIM2(p)                                                             \
    do {                                                                           \
        (p)->nodes[0]->blend9c = (p)->nodes[0]->blenda0 = (p)->nodes[1]->blend9c = \
            (p)->nodes[1]->blenda0 = 1.0f;                                         \
        (p)->nodes[0]->blend94 = (p)->nodes[1]->blend94 = (p)->nodes[0]->blend98 = \
            (p)->nodes[1]->blend98 = 1.0f;                                         \
    } while (0)

void actor_goal_leap_landing_tick(Actor *p)
{
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        actor_set_action(p, 6, 0);
        return;
    }

    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if ((unsigned char)anim_channels_update_playback(p) && p->timer == 0) {
        p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        p->timer++;
    }
}
void actor_goal_leap_state_dispatch(Actor *actor)
{
    switch (actor->substep) {
    case 0:
        actor_goal_leap_prepare(actor);
        break;
    case 1:
        actor_goal_leap_launch_tick(actor);
        break;
    case 2:
        actor_goal_leap_flight_tick(actor);
        break;
    case 3:
        actor_goal_leap_relaunch_tick(actor);
        break;
    case 4:
        actor_goal_leap_landing_tick(actor);
        break;
    }
}

void actor_rapid_shot_start(Actor *p)
{
    actor_drain_gauge(p, 0);
    if (p->mode_375a != 3)
        actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
    else
        actor_set_animation_pair(p, p->player, 1, 15, p->player, 1, 15);
    RESET_ANIM2(p);
    p->timer = 18;
    p->timer2 = 0;
    if (p->blocked == 0) {
        p->field_20 = 4;
        p->desired_heading = actor_heading_to_goal_point(p);
    } else {
        p->field_20 = 0;
    }
    p->substep++;
}

typedef CameraHeading PlayerAngle;
extern PlayerAngle player_camera_headings[];

void actor_rapid_shot_tick(Actor *p)
{
    int delta;

    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->field_20) {
        delta = (unsigned short)((short)p->desired_heading - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        if (p->field_20 > 0)
            p->heading = (unsigned short)(p->heading + delta / p->field_20);
        p->field_20--;
    } else {
        Actor *a = p;
        if (actor_stick_held(a)) {
            p->desired_heading = (unsigned short)(player_camera_headings[p->player].angle +
                                                  actor_stick_heading(p) - p->heading);
            if (p->desired_heading & 0x8000)
                p->desired_heading |= 0xffff0000;
            {
                int step = 364;
                if (p->desired_heading > step || p->desired_heading < -364) {
                    if (p->desired_heading > 0)
                        p->desired_heading = step;
                    else
                        p->desired_heading = -364;
                    p->heading = (unsigned short)(p->heading + (short)p->desired_heading);
                }
            }
        }
    }
    if (--p->timer == 0) {
        effect_owner_pulse_envelope_spawn(p, 3);
        if (!p->timer2)
            player_voice_play(p, 9);
        actor_spawn_goal_leap_projectile(p, p->mode_375a == 3 ? 1 : 0);
        if (p->timer2)
            actor_drain_gauge(p, 0);
        p->timer2++;
    } else if (p->timer < 0 && p->timer2 < 3) {
        if (p->gauge > 0.0f) {
            if (p->buttons & 0x200) {
                if (p->mode_375a != 3)
                    actor_set_animation_pair(p, p->player, 1, 14, p->player, 1, 14);
                else
                    actor_set_animation_pair(p, p->player, 1, 15, p->player, 1, 15);
                RESET_ANIM2(p);
                p->timer = 18;
            }
        }
    }
}
void actor_rapid_shot_state_dispatch(Actor *actor)
{
    switch (actor->substep) {
    case 0:
        actor_rapid_shot_start(actor);
        break;
    case 1:
        actor_rapid_shot_tick(actor);
        break;
    }
}

void actor_charge_blast_start(Actor *p)
{
    actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
    RESET_ANIM2(p);
    effect_homing_shot_cluster_spawn(p, 0);
    effect_owner_pulse_envelope_spawn(p, 0);
    effect_owner_pulse_envelope_spawn(p, 1);
    p->substep++;
}

void actor_charge_blast_tick(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->nodes[0]->frame == 75.0f) {
        effect_homing_shot_cluster_spawn(p, p->mode_375a == 2 ? 1 : 2);
        effect_homing_shot_cluster_spawn(p, 3);
        if (p->mode_375a == 2)
            effect_homing_shot_cluster_spawn(p, 4);
        actor_drain_gauge(p, 2);
    }
}
void actor_charge_blast_state_dispatch(Actor *actor)
{
    switch (actor->substep) {
    case 0:
        actor_charge_blast_start(actor);
        break;
    case 1:
        actor_charge_blast_tick(actor);
        break;
    }
}

void actor_special_attack_mode_dispatch(Actor *p)
{
    switch (p->mode_375a) {
    case 0:
        actor_rapid_shot_state_dispatch(p);
        break;
    case 1:
        actor_goal_leap_state_dispatch(p);
        break;
    case 2:
        actor_charge_blast_state_dispatch(p);
        break;
    case 3:
        actor_rapid_shot_state_dispatch(p);
        break;
    case 4:
        actor_goal_leap_state_dispatch(p);
        break;
    case 5:
        actor_charge_blast_state_dispatch(p);
        break;
    }
}

void actor_special_recovery_start(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
    RESET_ANIM2(p);
    p->phase++;
}

void actor_special_recovery_tick(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        p->substep++;
}

void actor_special_recovery_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_special_recovery_start(p);
        break;
    case 1:
        actor_special_recovery_tick(p);
        break;
    }
}

typedef ObjectPosition Anchor;
typedef struct {
    Anchor *anchor;
    char pad4[0x3938 - 4];
} AnchorRow;

extern int actor_paired_grab_variant_query_b[], actor_paired_grab_variant_query_a[];
extern float stage_fall_out_y;
extern AnchorRow player_table_node12[];

extern int actor_predicate_always_true(Actor *, int *);
extern void anim_apply_root_motion_delta(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_place_attached_in_front(Actor *, int, float);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void player_sfx_play_mapped(int, int);

int actor_paired_grab_select_variant(Actor *actor)
{
    if (actor_predicate_always_true(actor, actor_paired_grab_variant_query_b))
        return 1;
    if (actor_predicate_always_true(actor, actor_paired_grab_variant_query_a))
        return 0;
    return 99;
}

void actor_paired_grab_attacker_start(Actor *p)
{
    float limit;
    if (p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }

    actor_set_animation_pair(p, p->player, 5, 2, p->player, 5, 2);
    p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
        1.0f;
    p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
        1.0f;

    actor_set_animation_pair(p->partner, -1, 5, 0, -1, 5, 0);
    p->partner->nodes[0]->blend9c = p->partner->nodes[0]->blenda0 = p->partner->nodes[1]->blend9c =
        p->partner->nodes[1]->blenda0 = 1.0f;
    p->partner->nodes[0]->blend94 = p->partner->nodes[1]->blend94 = p->partner->nodes[0]->blend98 =
        p->partner->nodes[1]->blend98 = 1.0f;
    p->partner->field_3728 = 0;

    limit = stage_fall_out_y;
    if (p->field_168 > limit && p->partner->field_168 > limit) {
        p->position.y = p->field_168 < p->partner->field_168 ? p->field_168 - 1.0f
                                                             : p->partner->field_168 - 1.0f;
    }
    p->partner->flag_446 = 1;
    p->partner->flag_447 = 1;
    actor_place_attached_in_front(p, 0, 150.0f);
    p->timer = 0;
    p->timer2 = 14;
    p->substep++;
}

void actor_paired_grab_attacker_tick(Actor *p)
{
    Vec3 pos;
    if (p->timer) {
        if (!(unsigned char)anim_channels_update_playback(p)) {
            anim_apply_root_motion_delta(p);
            return;
        }
        actor_return_to_neutral(p);
        return;
    }
    if (p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
    if (--p->timer2 == 0)
        p->partner->triggered = 1;
    switch ((int)p->nodes[0]->frame) {
    case 14:
        actor_hit_apply_partner_by_index(p, 48);
        matrix_extract_origin_thunk(&player_table_node12[p->player].anchor->position, &pos);
        effect_particle_burst_at_transform(&pos, &p->pitch, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 0);
        break;
    case 41:
        actor_hit_apply_partner_by_index(p, 49);
        matrix_extract_origin_thunk(&player_table_node12[p->player].anchor->position, &pos);
        effect_particle_burst_at_transform(&pos, &p->pitch, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 0);
        break;
    case 74:
        matrix_extract_origin_thunk(&player_table_node12[p->player].anchor->position, &pos);
        effect_particle_burst_at_transform(&pos, &p->pitch, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 3);
        p->timer = 1;
        actor_hit_apply_partner_by_index(p, 50);
        actor_hit_launch_partner_by_index(p, 50);
        break;
    }
}

void actor_paired_grab_attacker_dispatch(Actor *p)
{
    switch (p->substep) {
    case 0:
        actor_paired_grab_attacker_start(p);
        break;
    case 1:
        actor_paired_grab_attacker_tick(p);
        break;
    }
    p->partner = 0;
}

void actor_paired_grab_attacker_entry(Actor *p)
{
    switch (p->field_3728) {
    case 0:
    default:
        actor_paired_grab_attacker_dispatch(p);
        break;
    }
}

void actor_paired_grab_victim_tick(Actor *p)
{
    if (p->partner->state != 2) {
        actor_return_to_neutral(p);
        return;
    }
    (unsigned char)anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    p->partner->partner = p;
}

void actor_paired_grab_victim_entry(Actor *p)
{
    switch (p->field_3728) {
    case 0:
    default:
        actor_paired_grab_victim_tick(p);
        break;
    }
}

void actor_paired_grab_finish_tick(Actor *p)
{
    switch (p->substep) {
    case 0:
        if (p->step) {
            actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
        }
        p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
            1.0f;
        p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
            1.0f;
        p->substep++;
        break;
    case 1:
        if ((unsigned char)anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}
