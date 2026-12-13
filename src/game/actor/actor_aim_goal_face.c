/* @unit 0c0938dc-0c094ad4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Player aim/throw, paired-scale, goal-facing, halt/landing/rise action states and their dispatchers. */
typedef ModelBlend Node;
typedef struct ActorObj {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[19];
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    char pad_18[4];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    char pad_20[8];
    Vec3 position; /* 0x28 */
    int pitch; /* 0x34 */
    int heading; /* 0x38 */
    char pad_3c[16];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x430 - 0x120];
    unsigned short input; /* 0x430 */
    char pad_432[0x375a - 0x432];
    signed char mode; /* 0x375a */
    char pad_375b[0x37b8 - 0x375b];
    float aim_strength; /* 0x37b8 */
    char pad_37bc[0x380c - 0x37bc];
    Vec3 goal; /* 0x380c */
} Actor;
extern char actor_aim_range_query_a[], actor_aim_range_query_b[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_return_to_neutral(Actor *);
extern void actor_set_action(Actor *, int, int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern void actor_drain_gauge(Actor *, int);
extern void effect_spawn_spinning_part_projectile(Actor *, int);
extern void player_voice_play(Actor *, int);
extern void player_sfx_play(int, int);
extern void effect_spawn_aimed_charge_orb(Actor *, int);
extern void effect_spawn_owner_flash_model(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern int actor_predicate_always_true();
extern void effect_spawn_joint_launch_burst(Actor *, int);
extern void effect_spawn_owner_node_pulse(Actor *, int);
extern void effect_spawn_growing_flash_fade(Actor *);
extern void effect_spawn_rising_spin_fade(Actor *);
extern void effect_spawn_owner_action_pulse(Actor *);
extern void effect_spawn_owner_action_spin(Actor *);
extern void effect_spawn_rising_model_pair(Actor *);
extern void effect_spawn_elevated_scale_color(Actor *);

#define INTEGRATE_AIM_MOTION(p)                                   \
    do {                                                          \
        vector3_add_in_place(&(p)->position, &(p)->velocity);     \
        vector3_add_in_place(&(p)->position, &(p)->velocity);     \
        vector3_add_in_place(&(p)->velocity, &(p)->acceleration); \
    } while (0)
#define DAMP_VELOCITY(p, k)                       \
    do {                                          \
        (p)->velocity.x -= (p)->velocity.x / (k); \
        (p)->velocity.y -= (p)->velocity.y / (k); \
        (p)->velocity.z -= (p)->velocity.z / (k); \
    } while (0)
#define RESTORE_PART_SCALES(p)                                                     \
    do {                                                                           \
        (p)->nodes[0]->blend9c = (p)->nodes[0]->blenda0 = (p)->nodes[1]->blend9c = \
            (p)->nodes[1]->blenda0 = 1.0f;                                         \
        (p)->nodes[0]->blend94 = (p)->nodes[1]->blend94 = (p)->nodes[0]->blend98 = \
            (p)->nodes[1]->blend98 = 1.0f;                                         \
    } while (0)
#define AIM_AT_TARGET(p)                                                          \
    do {                                                                          \
        float dx, dy, dz;                                                         \
        int angle;                                                                \
        dx = (p)->goal.x - (p)->position.x;                                       \
        dy = (p)->goal.y - (p)->position.y;                                       \
        dz = (p)->goal.z - (p)->position.z;                                       \
        if (dx == 0.0f)                                                           \
            dx = 1e-6f;                                                           \
        if (dy == 0.0f)                                                           \
            dy = 1e-6f;                                                           \
        if (dz == 0.0f)                                                           \
            dz = 1e-6f;                                                           \
        angle = math_atan_angle16(-dz / dx);                                      \
        if (dx < 0.0f)                                                            \
            angle += 0x8000;                                                      \
        (p)->heading = (unsigned short)(angle + 0x4000);                          \
        if ((p)->mode) {                                                          \
            angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy); \
            if (dy < 0.0f)                                                        \
                angle += 0x8000;                                                  \
            (p)->pitch = -(int)(unsigned short)(angle + 0x4000);                  \
        }                                                                         \
    } while (0)

/* manual: compute heading and optional pitch toward the stored target and enter phase 1. */
void actor_begin_target_aim(Actor *p)
{
    struct Blend {
        char pad[0x94];
        float w;
        float z;
        float y;
        float x;
    };
    struct BlendPair {
        struct Blend *a;
        struct Blend *b;
    };
    struct Actor {
        char pad0[23];
        signed char phase;
        char pad1[56];
        float vertical;
        char pad2[4];
        float vx;
        float vy;
        float vz;
        char pad3[0xb4];
        struct BlendPair blends;
    };
    float dx = (*((float *)((char *)p + 0x380c))) - (*((float *)((char *)p + 40)));
    float dy = (*((float *)(0x3810 + (char *)p))) - (*((float *)((char *)p + 44)));
    float dz = (*((float *)((char *)p + 0x3814))) - (*((float *)(48 + (char *)p)));
    int angle;
    if (dx == 0.0f)
        dx = 0.000001f;
    if (dy == 0.0f)
        dy = 0.000001f;
    if (dz == 0.0f)
        dz = 0.000001f;
    angle = math_atan_angle16((-dz) / dx);
    if (dx < 0.0f)
        angle = angle + 0x8000;
    *((int *)((char *)p + 56)) = (unsigned short)(angle + 0x4000);
    if (*((signed char *)((char *)p + 0x375a))) {
        angle = math_atan_angle16((-math_signed_sqrt((dx * dx) + (dz * dz))) / dy);
        if (0.0f > dy)
            angle = angle + 0x8000;
        *((int *)((char *)p + 52)) = -((int)((unsigned short)(angle + 0x4000)));
    }
    ((struct Actor *)p)->vertical = 0.0f;
    ((struct Actor *)p)->vz = 0.0f;
    ((struct Actor *)p)->vy = 0.0f;
    ((struct Actor *)p)->vx = 0.0f;
    actor_drain_gauge(p, 0);
    if ((*((signed char *)((char *)p + 0x375a))) == 0)
        actor_set_animation_pair(p, *((signed char *)((char *)p + 1)), 1, 14,
                                 *((signed char *)((char *)p + 1)), 1, 14);
    else
        actor_set_animation_pair(p, *((signed char *)((char *)p + 1)), 1, 17,
                                 *((signed char *)((char *)p + 1)), 1, 17);
    {
        struct BlendPair *pair = &((struct Actor *)p)->blends;
        struct Blend *b = pair->b;
        pair->a->y = (pair->a->x = (b->y = (b->x = 1.0f)));
    }
    {
        struct BlendPair *pair = &((struct Actor *)p)->blends;
        struct Blend *a = pair->a;
        a->w = (pair->b->w = (a->z = (pair->b->z = 1.0f)));
    };
    *((short *)((char *)p + 28)) = 0;
    *((short *)((char *)p + 30)) = 0;
    ++((struct Actor *)p)->phase;
}

void actor_aim_windup_tick(Actor *p)
{
    float divisor;
    int angle;
    INTEGRATE_AIM_MOTION(p);
    if (p->mode == 0)
        divisor = 10.0f;
    else
        divisor = 20.0f;
    p->velocity.x -= p->velocity.x / divisor;
    p->velocity.y -= p->velocity.y / divisor;
    p->velocity.z -= p->velocity.z / divisor;
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
    if (++p->timer == 14) {
        float dx = p->goal.x - p->position.x;
        float dy = p->goal.y - p->position.y;
        float dz = p->goal.z - p->position.z;
        if (dx == 0.0f)
            dx = 0.000001f;
        if (dy == 0.0f)
            dy = 0.000001f;
        if (dz == 0.0f)
            dz = 0.000001f;
        angle = math_atan_angle16(-dz / dx);
        if (dx < 0.0f)
            angle += 0x8000;
        p->heading = (unsigned short)(angle + 0x4000);
        if (p->mode) {
            angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
            if (dy < 0.0f)
                angle += 0x8000;
            p->pitch = -(int)(unsigned short)(angle + 0x4000);
        }
        effect_spawn_spinning_part_projectile(p, 0);
        player_voice_play(p, 0);
        player_voice_play(p, 32);
    }
    if (p->timer >= 2 && p->timer <= 22) {
        unsigned int input = p->input;
        if (!(input & 0x200) && !(input & 0x80))
            goto check_release;
        p->timer2 = 1;
    }
check_release:
    if (!p->aim_strength)
        return;
    if (p->timer < 20)
        return;
    if (p->timer2) {
        actor_drain_gauge(p, 0);
        if (p->mode == 0)
            actor_set_animation_pair(p, p->player, 1, 15, p->player, 1, 15);
        else
            actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
        RESTORE_PART_SCALES(p);
        p->timer = 0;
        p->timer2 = 0;
        p->step++;
    }
}

void actor_throw_windup_tick(Actor *p)
{
    float k;
    int t;
    INTEGRATE_AIM_MOTION(p);
    if (p->mode == 0)
        k = 10.0f;
    else
        k = 20.0f;
    DAMP_VELOCITY(p, k);
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
    if (++p->timer == 12) {
        AIM_AT_TARGET(p);
        effect_spawn_spinning_part_projectile(p, 1);
        player_voice_play(p, 0);
        player_voice_play(p, 32);
    }
    t = p->timer;
    if (t >= 2 && t <= 22) {
        unsigned int input = p->input;
        if (!(input & 0x200) && !(input & 0x80))
            goto check_release;
        p->timer2 = 1;
    }
check_release:
    if (p->aim_strength && p->timer >= 17 && p->timer2 != 0) {
        actor_drain_gauge(p, 0);
        if (p->mode == 0)
            actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
        else
            actor_set_animation_pair(p, p->player, 1, 19, p->player, 1, 19);
        RESTORE_PART_SCALES(p);
        p->timer = 0;
        p->timer2 = 0;
        p->step++;
    }
}

void actor_aim_launch_burst_tick(Actor *p)
{
    float k;
    INTEGRATE_AIM_MOTION(p);
    if (p->mode == 0)
        k = 10.0f;
    else
        k = 20.0f;
    DAMP_VELOCITY(p, k);
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
    if (++p->timer == 29) {
        AIM_AT_TARGET(p);
        effect_spawn_joint_launch_burst(p, 2);
        player_voice_play(p, 1);
        player_voice_play(p, 32);
    }
}

void actor_aim_phase_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_begin_target_aim(p);
        break;
    case 1:
        actor_aim_windup_tick(p);
        break;
    case 2:
        actor_throw_windup_tick(p);
        break;
    case 3:
        actor_aim_launch_burst_tick(p);
        break;
    }
}

void actor_paired_scale_action_init(Actor *p)
{
    p->velocity.y = 0;
    p->velocity.z = 0;
    p->velocity.x = 0;
    p->acceleration.y = 0;
    p->acceleration.z = 0;
    p->acceleration.x = 0;
    if (p->mode == 1)
        actor_set_animation_pair(p, p->player, 1, 22, p->player, 1, 22);
    else
        actor_set_animation_pair(p, p->player, 1, 25, p->player, 1, 25);
    p->nodes[0]->blend9c =
        (p->nodes[0]->blenda0 = (p->nodes[1]->blend9c = (p->nodes[1]->blenda0 = 1.0f)));
    p->nodes[0]->blend94 =
        (p->nodes[1]->blend94 = (p->nodes[0]->blend98 = (p->nodes[1]->blend98 = 1.0f)));
    p->timer = 0;
    p->timer2 = 0;
    p->step++;
}

void actor_aim_target_first_frame(Actor *p)
{
    float dx, dy, dz;
    int angle, pitch;
    dx = p->goal.x - p->position.x;
    dy = p->goal.y - p->position.y;
    dz = p->goal.z - p->position.z;
    if (dx == 0.0f)
        dx = 1e-6f;
    if (dy == 0.0f)
        dy = 1e-6f;
    if (dz == 0.0f)
        dz = 1e-6f;
    angle = math_atan_angle16(-dz / dx);
    if (0.0f > dx)
        angle += 0x8000;
    p->heading = (unsigned short)(angle + 0x4000);
    pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (0.0f > dy)
        pitch += 0x8000;
    anim_channels_update_playback(p);
    p->timer++;
    if (p->timer == 1) {
        effect_spawn_aimed_charge_orb(p, 3);
        p->timer = 100;
        p->timer2 = 0;
        p->step++;
    }
}

void actor_aim_goal_face_tick(Actor *a)
{
    float dx, dy, dz;
    int angle, pitch;
    dx = a->goal.x - a->position.x;
    dy = a->goal.y - a->position.y;
    dz = a->goal.z - a->position.z;
    if (dx == 0.0f)
        dx = 1e-6f;
    if (dy == 0.0f)
        dy = 1e-6f;
    if (dz == 0.0f)
        dz = 1e-6f;
    angle = math_atan_angle16(-dz / dx);
    if (dx < 0.0f)
        angle += 0x8000;
    a->heading = (unsigned short)(angle + 0x4000);
    pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (dy < 0.0f)
        pitch += 0x8000;
    anim_channels_update_playback(a);
    if (--a->timer == 0) {
        if (a->mode == 1)
            actor_set_animation_pair(a, a->player, 1, 23, a->player, 1, 23);
        else
            actor_set_animation_pair(a, a->player, 1, 26, a->player, 1, 26);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        a->timer = 0;
        a->timer2 = 0;
        a->step++;
    }
    if (a->timer == 85)
        player_voice_play(a, 10);
    if (a->timer == 27)
        actor_drain_gauge(a, 1);
}

void actor_face_goal_turn_tick(Actor *a)
{
    float dx, dy, dz;
    int angle;

    dx = a->goal.x - a->position.x;
    dy = a->goal.y - a->position.y;
    dz = a->goal.z - a->position.z;
    if (dx == 0.0f)
        dx = 1e-06f;
    if (dy == 0.0f)
        dy = 1e-06f;
    if (dz == 0.0f)
        dz = 1e-06f;
    angle = math_atan_angle16(-dz / dx);
    if (0.0f > dx)
        angle += 0x8000;
    a->heading = (unsigned short)(angle + 0x4000);
    angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (0.0f > dy)
        angle += 0x8000;
    if (anim_channels_update_playback(a)) {
        actor_set_animation_pair(a, a->player, 1, 24, a->player, 1, 24);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        a->step++;
    }
}

void actor_face_goal_finish(Actor *a)
{
    if (anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}

void actor_goal_face_phase_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_paired_scale_action_init(p);
        break;
    case 1:
        actor_aim_target_first_frame(p);
        break;
    case 2:
        actor_aim_goal_face_tick(p);
        break;
    case 3:
        actor_face_goal_turn_tick(p);
        break;
    case 4:
        actor_face_goal_finish(p);
        break;
    }
}

void actor_halt_choose_recoil_move(Actor *a)
{
    a->velocity.y = 0.0f;
    a->velocity.z = 0.0f;
    a->velocity.x = 0.0f;
    a->acceleration.y = 0.0f;
    a->acceleration.z = 0.0f;
    a->acceleration.x = 0.0f;
    actor_drain_gauge(a, 2);
    if (a->mode == 2) {
        actor_set_animation_pair(a, a->player, 1, 34, a->player, 1, 34);
        effect_spawn_owner_node_pulse(a, 2);
        a->timer = 26;
        a->step = 3;
    } else {
        actor_set_animation_pair(a, a->player, 1, 36, a->player, 1, 36);
        effect_spawn_owner_node_pulse(a, 4);
        a->timer = 14;
        a->step++;
    }
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    player_voice_play(a, 11);
}

void actor_drop_after_countdown(Actor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer == 0) {
        p->velocity.y = 0.0f;
        p->acceleration.y = -5.0f;
        p->step++;
    }
}

void actor_fall_land_anim37(Actor *p)
{
    p->position.y += p->velocity.y;
    p->velocity.y += p->acceleration.y;
    anim_channels_update_playback(p);
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 1, 37, p->player, 1, 37);
        p->timer = 2;
        p->step++;
    }
}

void actor_landing_effects_hop(Actor *p)
{
    if (--p->timer == 0) {
        effect_spawn_growing_flash_fade(p);
        effect_spawn_rising_spin_fade(p);
        effect_spawn_owner_action_pulse(p);
        effect_spawn_owner_action_spin(p);
    }
    if (anim_channels_update_playback(p)) {
        p->acceleration.x = p->position.x;
        p->acceleration.y = p->position.y;
        p->acceleration.z = p->position.z;
        actor_set_animation_pair(p, p->player, 1, 35, p->player, 1, 35);
        p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
            1.0f;
        p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
            1.0f;
        player_voice_play(p, 0);
        player_voice_play(p, 36);
        p->velocity.y = 9.0f;
        p->timer = 100;
        p->timer2 = 1;
        p->step++;
    }
}

void actor_rise_warp_launch_tick(Actor *a)
{
    Vec3 v;
    a->position.y += a->velocity.y;
    if (anim_channels_update_playback(a)) {
        actor_set_animation_pair(a, a->player, 1, 35, a->player, 1, 35);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
    }
    if (--a->timer2 == 0) {
        a->timer2 = 10;
        player_sfx_play(a->player, 7);
        effect_spawn_owner_flash_model(a);
    }
    if (--a->timer == 0) {
        actor_set_animation_pair(a, a->player, 1, 31, a->player, 1, 31);
        a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
            1.0f;
        a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
            1.0f;
        anim_channels_update_playback(a);
        player_voice_play(a, 2);
        player_voice_play(a, 38);
        a->pitch = -16201;
        a->position.x = a->acceleration.x;
        a->position.y = a->acceleration.y;
        a->position.z = a->acceleration.z;
        a->acceleration.x = a->acceleration.z = a->acceleration.y = 0.0f;
        a->velocity.y = 30.0f;
        a->acceleration.y = 0.0f;
        effect_spawn_rising_model_pair(a);
        a->timer = 30;
        a->step++;
    }
}

void actor_warp_fall_exit_tick(Actor *p)
{
    anim_channels_update_playback(p);
    p->position.y += p->velocity.y;
    p->velocity.y += p->acceleration.y;
    if (p->timer % 10 == 2)
        effect_spawn_elevated_scale_color(p);
    if (--p->timer == 0) {
        p->pitch = 0;
        p->velocity.y = -1.0f;
        p->acceleration.y = -1.0f;
        actor_set_action(p, 5, 0);
    }
}

void actor_halt_finish_exit(Actor *p)
{
    actor_return_to_neutral(p);
}

void actor_halt_landing_phase_dispatch(Actor *p)
{
    switch (p->step) {
    case 0:
        actor_halt_choose_recoil_move(p);
        break;
    case 1:
        actor_drop_after_countdown(p);
        break;
    case 2:
        actor_fall_land_anim37(p);
        break;
    case 3:
        actor_landing_effects_hop(p);
        break;
    case 4:
        actor_rise_warp_launch_tick(p);
        break;
    case 5:
        actor_warp_fall_exit_tick(p);
        break;
    case 6:
        actor_halt_finish_exit(p);
        break;
    }
}

void actor_aim_mode_dispatch(Actor *p)
{
    switch (p->mode) {
    case 0:
        actor_aim_phase_dispatch(p);
        break;
    case 1:
        actor_goal_face_phase_dispatch(p);
        break;
    case 2:
        actor_halt_landing_phase_dispatch(p);
        break;
    case 3:
        actor_aim_phase_dispatch(p);
        break;
    case 4:
        actor_goal_face_phase_dispatch(p);
        break;
    case 5:
        actor_halt_landing_phase_dispatch(p);
        break;
    }
}

void actor_anim6_reset_scales(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
    p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
        1.0f;
    p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
        1.0f;
    p->phase++;
}

void actor_anim6_wait_advance(Actor *p)
{
    if (anim_channels_update_playback(p))
        p->substep++;
}

void actor_anim6_phase_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_anim6_reset_scales(p);
        break;
    case 1:
        actor_anim6_wait_advance(p);
        break;
    }
}

int actor_aim_range_choice(Actor *p)
{
    if (actor_predicate_always_true(p, actor_aim_range_query_b))
        return 1;
    if (actor_predicate_always_true(p, actor_aim_range_query_a))
        return 0;
    return 99;
}
