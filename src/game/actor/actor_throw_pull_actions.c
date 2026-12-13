/* @unit 0c0acc8c-0c0adc9c @fill 00 -extra=a=400 */
#include "ps2_object.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef Vec3 NVec3;
typedef ModelBlend NModel;
typedef struct NActor {
    signed char tag, player;
    char pad2[14];
    struct NActor *target;
    char pad20;
    signed char outer, action, state;
    char pad24[4];
    short timer, timer2;
    char pad32[8];
    NVec3 position;
    int pitch, heading;
    char pad60[16];
    NVec3 velocity, acceleration;
    char pad100[0x118 - 100];
    NModel *models[2];
    char pad120[0x371a - 0x120];
    signed char alternate;
    char pad371b[0x375a - 0x371b];
    signed char aim;
    char pad375b[0x377c - 0x375b];
    struct NActor *goal;
} NActor;
#define NSCALES(p)                                                          \
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = \
        p->models[1]->blenda0 = 1.0f;                                       \
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = \
        p->models[1]->blend98 = 1.0f
extern GamePlayer player_table[];
extern void actor_apply_uniform_model_scale(void *, float);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void effect_spawn_action26_beam_stretch(NActor *, int);
extern void actor_select_player_animation(NActor *, int);
void actor_linked_throw_begin(NActor *);
void actor_linked_throw_timer_tick(NActor *);
void actor_linked_throw_phase_dispatch(NActor *);
void actor_pull_players_swing_tick(NActor *);
void actor_pull_finish_on_motion_end(NActor *);
void actor_pull_state_dispatch(NActor *);
void actor_pose_reset_anim_start(NActor *);
void actor_outer_step_on_motion_end(NActor *);
extern unsigned char anim_channels_update_playback();
extern void actor_set_animation_pair(), player_voice_play(), actor_return_to_neutral(),
    actor_drain_gauge(), actor_set_action(), vector3_add_in_place();
extern int actor_landing_check();

/* ---- actor_aimed_throw_motion.c ---- */
/* Aimed throw action: the start (face the aim point, wind-up animation 14), the wind-up tick that
   releases at frame 16, the fall and face-target ticks of the thrown phase, and the dispatcher on
   the state byte +23. Velocity at +64, acceleration at +76, aim flag +0x375a. */
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define H(p, o) (*(short *)((char *)(p) + (o)))
#define W(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))

typedef ModelBlend AimNode;
typedef struct {
    AimNode *first, *second;
} AimNodes;
typedef struct {
    char pad[0x118];
    AimNodes nodes;
} AimActor;
enum {
    MOTION_HORIZONTAL_AIM = 14,
    MOTION_PITCH_AIM = 14
};
typedef struct {
    char before_phase[23];
    signed char phase;
    char before_position[16];
    Vec3 position;
    char before_velocity[24];
    Vec3 velocity;
    Vec3 acceleration;
    char before_aim[0x375a - 100];
    signed char aim;
} ActorVelocity;

extern void effect_spawn_anchor_offset_pulse(char *, int);
extern void spawn_owner_expanding_flash_burst(char *, int);
extern void effect_spawn_aimed_contact_burst(char *, int);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);

/* Face the stored aim point (+0x380c); with the aim flag +0x375a also pitch toward it. */
#define AIM_AT_POINT(e)                                                       \
    {                                                                         \
        float dx, dy, dz;                                                     \
        int a;                                                                \
        dx = F(e, 0x380c) - F(e, 40);                                         \
        dy = F(e, 0x3810) - F(e, 44);                                         \
        dz = F(e, 0x3814) - F(e, 48);                                         \
        if (dx == 0.0f)                                                       \
            dx = 1e-6f;                                                       \
        if (dy == 0.0f)                                                       \
            dy = 1e-6f;                                                       \
        if (dz == 0.0f)                                                       \
            dz = 1e-6f;                                                       \
        a = math_atan_angle16(-dz / dx);                                      \
        if (dx < 0.0f)                                                        \
            a += 0x8000;                                                      \
        W(e, 56) = (unsigned short)(a + 0x4000);                              \
        if (((ActorVelocity *)e)->aim) {                                      \
            a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy); \
            if (dy < 0.0f)                                                    \
                a += 0x8000;                                                  \
            W(e, 52) = -(int)(unsigned short)(a + 0x4000);                    \
        }                                                                     \
    }

/* manual: faces the aim point, stops, plays sound 9 and starts the throw wind-up (move 14); float compares with epsilon fixes. */
void actor_aimed_throw_start(char *e)
{
    {
        float dx;
        float dy;
        float dz;
        unsigned int a;
        dx = (*((float *)(((char *)e) + 0x380c))) - (*((float *)(((char *)e) + 40)));
        dy = (*((float *)(0x3810 + ((char *)e)))) - (*((float *)(((char *)e) + 44)));
        dz = (*((float *)(((char *)e) + 0x3814))) - (*((float *)(((char *)e) + 48)));
        if (dx == 0.0f)
            dx = 1e-6f;
        if (dy == 0.0f)
            dy = 1e-6f;
        if (dz == 0.0f)
            dz = 1e-6f;
        a = math_atan_angle16((-dz) / dx);
        if (dx < 0.0f)
            a += 0x8000;
        *((int *)(56 + ((char *)e))) = (unsigned short)(a + 0x4000);
        if (*((signed char *)(((char *)e) + 0x375a))) {
            a = math_atan_angle16((-math_signed_sqrt((dx * dx) + (dz * dz))) / dy);
            if (dy < 0.0f)
                a += 0x8000;
            *((int *)(((char *)e) + 52)) = -((int)((unsigned short)(0x4000 + a)));
        }
    };
    ((ObjectHead *)e)->velocity.y = 0.0f;
    ((ObjectHead *)e)->acceleration.z = 0.0f;
    ((ObjectHead *)e)->acceleration.y = 0.0f;
    ((ObjectHead *)e)->acceleration.x = 0.0f;
    actor_drain_gauge(e, 0);
    player_voice_play(e, 9);
    if (B(e, 0x375a) == 0)
        actor_set_animation_pair(e, B(e, 1), 1, MOTION_HORIZONTAL_AIM, B(e, 1), 1,
                                 MOTION_HORIZONTAL_AIM);
    else
        actor_set_animation_pair(e, B(e, 1), 1, MOTION_PITCH_AIM, B(e, 1), 1, MOTION_PITCH_AIM);
    {
        AimNodes *nodes = &((AimActor *)e)->nodes;
        AimNode *a = nodes->second;
        nodes->first->blend9c = nodes->first->blenda0 = a->blend9c = a->blenda0 = 1.0f;
    }
    {
        AimNodes *nodes = &((AimActor *)e)->nodes;
        register AimNode *b = nodes->first;
        register AimNode *a;
        b->blend98 = (a = nodes->second)->blend98 = 1.0f;
        b->blend94 = a->blend94 = 1.0f;
    };
    *((short *)(((char *)e) + 28)) = 0;
    *((short *)(((char *)e) + 30)) = 0;
    ((ObjectHead *)e)->state++;
}

/* manual: wind-up: damps the velocity, re-aims and releases at frame 16, ends the aimed throw at frame 30. */
void actor_aimed_throw_windup_tick(char *e)
{
    float k;
    vector3_add_in_place((char *)&((ActorVelocity *)e)->position,
                         (char *)&((ActorVelocity *)e)->velocity);
    vector3_add_in_place((char *)&((ActorVelocity *)e)->position,
                         (char *)&((ActorVelocity *)e)->velocity);
    vector3_add_in_place((char *)&((ActorVelocity *)e)->velocity,
                         (char *)&((ActorVelocity *)e)->acceleration);
    if (((ActorVelocity *)e)->aim == 0)
        k = 10.0f;
    else
        k = 20.0f;
    ((ActorVelocity *)e)->velocity.x -= ((ActorVelocity *)e)->velocity.x / k;
    ((ActorVelocity *)e)->velocity.y -= ((ActorVelocity *)e)->velocity.y / k;
    ((ActorVelocity *)e)->velocity.z -= ((ActorVelocity *)e)->velocity.z / k;
    if (anim_channels_update_playback(e))
        actor_return_to_neutral(e);
    if (++H(e, 28) == 16) {
        AIM_AT_POINT(e);
        effect_spawn_aimed_contact_burst(e, 0);
        effect_spawn_anchor_offset_pulse(e, 0);
        if (((ActorVelocity *)e)->aim == 0)
            spawn_owner_expanding_flash_burst(e, 0);
    }
    if (((ActorVelocity *)e)->aim && H(e, 28) == 30) {
        W(e, 52) = 0;
        ((ActorVelocity *)e)->acceleration.y = -1.0f;
        ((ActorVelocity *)e)->phase++;
    }
}

/* manual: integrate the motion twice, run the hit check and land (actor_set_action 6) on contact. */
void actor_aimed_throw_fall_tick(char *a4)
{
    vector3_add_in_place(&((GamePlayer *)a4)->position, &((GamePlayer *)a4)->velocity);
    vector3_add_in_place(&((GamePlayer *)a4)->position, &((GamePlayer *)a4)->velocity);
    vector3_add_in_place(&((GamePlayer *)a4)->velocity, &((GamePlayer *)a4)->acceleration);
    anim_channels_update_playback(a4);
    if (actor_landing_check(a4, 0x0, 0x0) != 0) {
        actor_set_action(a4, 0x6, 0x0);
    }
}

/* manual: move, damp velocity by 1/10 (1/20 when flag 0x375a), face the target at +16; hit check; on frame 6 spawn the trail effects. */
void actor_aimed_throw_face_target_tick(char *p)
{
    float d, dx, dy, dz, epsilon;
    int q, a;

    vector3_add_in_place(&((GamePlayer *)p)->position, &((GamePlayer *)p)->velocity);
    vector3_add_in_place(&((GamePlayer *)p)->position, &((GamePlayer *)p)->velocity);
    vector3_add_in_place(&((GamePlayer *)p)->velocity, &((GamePlayer *)p)->acceleration);
    if (((GamePlayer *)p)->mode_value == 0)
        d = 10.0f;
    else
        d = 20.0f;
    ((GamePlayer *)p)->velocity.x -= ((GamePlayer *)p)->velocity.x / d;
    ((GamePlayer *)p)->velocity.y -= ((GamePlayer *)p)->velocity.y / d;
    ((GamePlayer *)p)->velocity.z -= ((GamePlayer *)p)->velocity.z / d;
    q = W(p, 16);
    dx = F(q, 40) - F(p, 40);
    dy = F(q, 44) - F(p, 44);
    dz = F(q, 48) - F(p, 48);
    epsilon = 1e-6f;
    if (dx == 0.0f)
        dx = epsilon;
    if (dy == 0.0f)
        dy = epsilon;
    if (dz == 0.0f)
        dz = epsilon;
    a = math_atan_angle16(-dz / dx);
    if (0.0f > dx)
        a += 0x8000;
    W(p, 56) = (unsigned short)(a + 0x4000);
    if (((GamePlayer *)p)->mode_value != 0) {
        a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (0.0f > dy)
            a += 0x8000;
        W(p, 52) = -(int)(unsigned short)(a + 0x4000);
    }
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
    if (++H(p, 28) == 6) {
        effect_spawn_anchor_offset_pulse(p, 0);
        if (((GamePlayer *)p)->mode_value == 0)
            spawn_owner_expanding_flash_burst(p, 0);
        effect_spawn_aimed_contact_burst(p, 2);
    }
}

/* manual: aimed throw state handler: the state byte +23 selects start, wind-up, fall or face-target. */
void actor_aimed_throw_state_dispatch(char *e)
{
    switch (((ActorVelocity *)e)->phase) {
    case 0:
        actor_aimed_throw_start(e);
        break;
    case 1:
        actor_aimed_throw_windup_tick(e);
        break;
    case 2:
        actor_aimed_throw_fall_tick(e);
        break;
    case 3:
        actor_aimed_throw_face_target_tick(e);
        break;
    }
}
#undef B
#undef H
#undef W
#undef F
#undef AIM_AT_POINT

/* Launch toward the goal actor (+0x377c): stop and face it; aim mode 1 plays anim 16, otherwise fly at 30 units/frame with anim 17. */
void actor_linked_throw_begin(NActor *p)
{
    float dx, dy, dz;
    int a;
    unsigned short heading;

    p->target = p->goal;
    actor_drain_gauge(p, 1);
    player_voice_play(p, 10);
    p->velocity.z = 0.0f;
    p->velocity.y = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.x = 0.0f;
    if (p->aim == 1) {
        dx = p->target->position.x - p->position.x;
        dy = p->target->position.y - p->position.y;
        dz = p->target->position.z - p->position.z;
        if (dx == 0.0f)
            dx = 1e-6f;
        if (dy == 0.0f)
            dy = 1e-6f;
        if (dz == 0.0f)
            dz = 1e-6f;
        a = math_atan_angle16(-dz / dx);
        if (0.0f > dx)
            a = 0x8000 + a;
        heading = (unsigned short)(0x4000 + a);
        p->heading = heading;
        actor_set_animation_pair(p, p->player, 1, 16, p->player, 1, 16);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_apply_uniform_model_scale(p, 1.5f);
        p->timer = 0;
        p->timer2 = 0;
        p->state = 3;
    } else {
        dx = p->target->position.x - p->position.x;
        dy = p->target->position.y - p->position.y;
        dz = p->target->position.z - p->position.z;
        if (dx == 0.0f)
            dx = 1e-6f;
        if (dy == 0.0f)
            dy = 1e-6f;
        if (dz == 0.0f)
            dz = 1e-6f;
        a = math_atan_angle16(-dz / dx);
        if (0.0f > dx)
            a = 0x8000 + a;
        heading = (unsigned short)(0x4000 + a);
        p->heading = heading;
        a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (0.0f > dy)
            a = 0x8000 + a;
        p->pitch = -(int)(unsigned short)(0x4000 + a);
        p->pitch = 0x2000;
        p->velocity.x =
            math_sin_angle16(0x14000 - p->pitch) * math_cos_angle16(0x14000 - p->heading) * 30.0f;
        {
            int ap = 0x14000 - p->pitch;
            p->velocity.y = math_cos_angle16(ap) * 30.0f;
        }
        p->velocity.z =
            math_sin_angle16(0x14000 - p->pitch) * math_sin_angle16(0x14000 - p->heading) * 30.0f;
        actor_set_animation_pair(p, p->player, 1, 17, p->player, 1, 17);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        {
            NModel **models = p->models;
            NModel *left = models[0];
            left->blend94 = models[1]->blend94 = left->blend98 = models[1]->blend98 = 1.0f;
        }
        p->timer2 = 0;
        p->timer = 20;
        p->state++;
    }
}

/* Count the launch timer down; at zero fire effect_spawn_action26_beam_stretch, rearm 60 frames and advance the state. */
void actor_linked_throw_timer_tick(NActor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer == 0) {
        effect_spawn_action26_beam_stretch(p, 0);
        p->timer = 60;
        p->state++;
    }
}

/* ---- actor_reversed_fall_pair_reset.c ---- */
typedef Vec3 Vec3_p1;
typedef ModelBlend Part;
typedef struct {
    signed char active, player;
    char pad2[21];
    signed char phase;
    char pad18[4];
    short timer, frame;
    char pad20[8];
    Vec3_p1 position;
    int angle, ry, rz;
    Vec3_p1 scale, velocity, acceleration;
    char pad64[180];
    Part *parts[2];
    char pad120[0x375a - 0x120];
    signed char fast;
} Actor;
/* merge:  */
void actor_reversed_fall_pair_tick(Actor *p)
{
    p->position.x += p->velocity.x;
    p->position.y -= p->velocity.y;
    p->position.z += p->velocity.z;
    anim_channels_update_playback(p);
    if (!actor_landing_check(p, 0, 0)) {
        if (--p->timer)
            return;
    }
    if (p->timer) {
        p->angle = 0;
        actor_set_animation_pair(p, p->player, 1, 18, p->player, 1, 18);
        p->parts[0]->blend9c = p->parts[0]->blenda0 = p->parts[1]->blend9c = p->parts[1]->blenda0 =
            1.0f;
        p->parts[0]->blend94 = p->parts[1]->blend94 = p->parts[0]->blend98 = p->parts[1]->blend98 =
            1.0f;
        p->phase++;
    } else
        p->phase = 8;
}
void actor_select_pair_wait_timer(Actor *p)
{
    p->timer = p->fast == 1 ? 9 : 36;
    p->frame = 0;
    p->phase++;
}

/* ---- object_empty_callbacks.c ---- */
/* Timed spark-pulse action with its empty sibling callbacks and the end-of-motion check. */
typedef struct {
    char pad_00[0x1c];
    short timer;
    short alternate;
    char pad_20[0x375a - 0x20];
    signed char variant;
} Actor_p2;


void effect_spawn_attached_model_sequence(Actor_p2 *, int);
void effect_spawn_attached_grow_pulse(Actor_p2 *, int);
void spawn_owner_node_spark_fan(Actor_p2 *, int);

void actor_spark_pulse_tick(Actor_p2 *actor)
{
    int t;

    actor->timer++;
    if (actor->timer == 40) {
        player_voice_play(actor, 34);
        if (actor->variant == 1)
            actor_apply_uniform_model_scale(actor, 1.0f);
    }
    t = actor->timer;
    if (t == 38 || t == 47 || t == 56 || t == 65 || t == 74 || t == 83 || t == 92 || t == 101 ||
        t == 110 || t == 119 || t == 128 || t == 137)
        effect_spawn_attached_model_sequence(actor, actor->alternate == 0 ? 0 : 1);
    t = actor->timer;
    if (t == 41 || t == 50 || t == 59 || t == 68 || t == 77 || t == 86 || t == 95 || t == 104 ||
        t == 113 || t == 122 || t == 131 || t == 140) {
        if (!actor->alternate) {
            effect_spawn_attached_grow_pulse(actor, 0);
            spawn_owner_node_spark_fan(actor, 0);
            spawn_owner_node_spark_fan(actor, 1);
            spawn_owner_node_spark_fan(actor, 2);
            actor->alternate = 1;
        } else {
            effect_spawn_attached_grow_pulse(actor, 1);
            spawn_owner_node_spark_fan(actor, 3);
            spawn_owner_node_spark_fan(actor, 4);
            spawn_owner_node_spark_fan(actor, 5);
            actor->alternate = 0;
        }
    }
    if (anim_channels_update_playback(actor))
        actor_return_to_neutral(actor);
}

void actor_spark_empty_callback_a(void)
{
}

void actor_spark_empty_callback_b(void)
{
}

void actor_spark_empty_callback_c(void)
{
}

void actor_finish_on_motion_end(Actor_p2 *actor)
{
    if (anim_channels_update_playback(actor))
        actor_return_to_neutral(actor);
}

/* State dispatcher for the launched throw (state byte +23). */
void actor_linked_throw_phase_dispatch(NActor *e)
{
    switch (e->state) {
    case 0:
        actor_linked_throw_begin(e);
        break;
    case 1:
        actor_linked_throw_timer_tick(e);
        break;
    case 2:
        actor_reversed_fall_pair_tick((void *)e);
        break;
    case 3:
        actor_select_pair_wait_timer((void *)e);
        break;
    case 4:
        actor_spark_pulse_tick((void *)e);
        break;
    case 5:
        actor_spark_empty_callback_a();
        break;
    case 6:
        actor_spark_empty_callback_b();
        break;
    case 7:
        actor_spark_empty_callback_c();
        break;
    case 8:
        actor_finish_on_motion_end((void *)e);
        break;
    }
}

/* ---- entity_linked_initialization.c ---- */
extern int effect_spawn_action26_spin_fade(int, int);
extern int effect_spawn_owner_rising_aura(int, int);
typedef ModelBlend Sub;

typedef struct Ent {
    char pad0[1];
    signed char b1;
    char pad1[14];
    int w10;
    char pad2[3];
    signed char b17;
    char pad3[4];
    short h1c, h1e;
    char pad4[0x30];
    float f50;
    char pad5[4];
    float f58, f5c, f60;
    char pad6[0xb4];
    Sub *p[2];
    char pad7[0x377c - 0x120];
    int w377c;
} Ent;

void entity_init_linked_fields(void *a4)
{
    Ent *e = (Ent *)a4;
    e->w10 = e->w377c;
    e->f50 = 0.0f;
    e->f60 = 0.0f;
    e->f5c = 0.0f;
    e->f58 = 0.0f;
    actor_drain_gauge((int)e, 2);
    player_voice_play((int)e, 11);
    actor_set_animation_pair((int)e, e->b1, 1, 19, e->b1, 1, 19);
    e->p[0]->blend9c = e->p[0]->blenda0 = e->p[1]->blend9c = e->p[1]->blenda0 = 1.0f;
    e->p[0]->blend94 = e->p[1]->blend94 = e->p[0]->blend98 = e->p[1]->blend98 = 1.0f;
    effect_spawn_action26_spin_fade((int)e, 0);
    effect_spawn_owner_rising_aura((int)e, 0);
    e->h1c = 0;
    e->h1e = 0;
    e->b17++;
}

/* ---- actor_motion_dampen.c ---- */
extern void effect_spawn_orbiting_halo_pillar(char *, int);
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define UB(p, o) (*(unsigned char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define US(p, o) (*(unsigned short *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
typedef Vec3 Vec3_p4;
void actor_dampen_motion_and_advance(char *e)
{
    ObjectHead *a = (ObjectHead *)e;
    a->velocity.x -= a->velocity.x / 10.0f;
    a->velocity.y -= a->velocity.y / 10.0f;
    a->velocity.z -= a->velocity.z / 10.0f;
    vector3_add_in_place((char *)&a->position, (char *)&a->velocity);
    vector3_add_in_place((char *)&a->position, (char *)&a->velocity);
    vector3_add_in_place((char *)&a->velocity, (char *)&a->acceleration);
    anim_channels_update_playback((char *)a);
    if (++S(a, 28) == 30) {
        effect_spawn_orbiting_halo_pillar((char *)a, 0);
        effect_spawn_orbiting_halo_pillar((char *)a, 1);
        effect_spawn_orbiting_halo_pillar((char *)a, 2);
        effect_spawn_orbiting_halo_pillar((char *)a, 3);
        effect_spawn_orbiting_halo_pillar((char *)a, 4);
        effect_spawn_orbiting_halo_pillar((char *)a, 5);
        a->state++;
    }
}
#undef B
#undef UB
#undef S
#undef US
#undef F
#undef P

/* Pull nearby players around the actor: damp its motion, then swing each live player in range around it. */
void actor_pull_players_swing_tick(NActor *p)
{
    GamePlayer *e, *cursor;
    float dx, dy, dz, d;
    int ang, a2;

    p->velocity.x -= p->velocity.x / 10.0f;
    p->velocity.y -= p->velocity.y / 10.0f;
    p->velocity.z -= p->velocity.z / 10.0f;
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
    if (p->timer % 10 == 0)
        actor_select_player_animation(p, 102);
    cursor = player_table;
    do {
        e = cursor;
        if (e->kind != 12 && e->kind != 13 && e->present) {
            dx = e->position.x - p->position.x;
            dy = e->position.y - p->position.y;
            dz = e->position.z - p->position.z;
            d = math_signed_sqrt(dx * dx + dz * dz);
            if (dy < 500.0f && dy > -100.0f && d < 310.1f) {
                if (dx == 0.0f)
                    dx = 1e-6f;
                if (dz == 0.0f)
                    dz = 1e-6f;
                ang = math_atan_angle16(-dz / dx);
                if (dx < 0.0f)
                    ang += 0x8000;
                ang += 0x4000;
                {
                    int swing;
                    unsigned short phase;
                    swing = ang + (int)(((300.0f - d) / 20.0f + 2.0f) * 65536.0f / 360.0f);
                    phase = (unsigned short)swing;
                    e->position.x = math_cos_angle16(a2 = 0x14000 - phase) * d + p->position.x;
                    e->position.z = math_sin_angle16(a2) * d + p->position.z;
                }
            }
        }
        cursor = cursor + 1;
    } while (cursor < &player_table[4]);
    if (++p->timer >= 240) {
        actor_set_animation_pair(p, p->player, 1, 20, p->player, 1, 20);
        NSCALES(p);
        p->state++;
    }
}

/* Finish the actor once its motion ends. */
void actor_pull_finish_on_motion_end(NActor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

/* State dispatcher for the pull sequence (state byte +23). */
void actor_pull_state_dispatch(NActor *e)
{
    switch (e->state) {
    case 0:
        entity_init_linked_fields(e);
        break;
    case 1:
        actor_dampen_motion_and_advance((void *)e);
        break;
    case 2:
        actor_pull_players_swing_tick(e);
        break;
    case 3:
        actor_pull_finish_on_motion_end(e);
        break;
    }
}

/* Pick the action dispatcher by the aim mode (+0x375a). */
void actor_throw_mode_dispatch(NActor *e)
{
    switch (e->aim) {
    case 0:
        actor_aimed_throw_state_dispatch((void *)e);
        break;
    case 1:
        actor_linked_throw_phase_dispatch(e);
        break;
    case 2:
        actor_pull_state_dispatch(e);
        break;
    case 3:
        actor_aimed_throw_state_dispatch((void *)e);
        break;
    case 4:
        actor_linked_throw_phase_dispatch(e);
        break;
    case 5:
        actor_pull_state_dispatch(e);
        break;
    }
}

/* Start animation 6 (or 12 with the alternate flag) and reset the part scales. */
void actor_pose_reset_anim_start(NActor *p)
{
    if (p->alternate == 0)
        actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
    else
        actor_set_animation_pair(p, p->player, 6, 12, p->player, 6, 12);
    NSCALES(p);
    p->action++;
}

/* Advance the outer phase once the motion ends. */
void actor_outer_step_on_motion_end(NActor *p)
{
    if (anim_channels_update_playback(p))
        p->outer++;
}

/* Two-state action dispatcher (state byte +22). */
void actor_pose_reset_dispatch(NActor *e)
{
    switch (e->action) {
    case 0:
        actor_pose_reset_anim_start(e);
        break;
    case 1:
        actor_outer_step_on_motion_end(e);
        break;
    }
}
