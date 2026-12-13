/* @unit 0c096bd0-0c09818c @fill 00 -extra=a=400 */
#include "ps2_actor_tables.h"
#include "ps2_math.h"
#include "ps2_render.h"
extern char actor_hitter_glow_offset2[];
extern char actor_owner_anim25_glow_origin2[];
extern char actor_hitter_glow_offset1[];
extern char actor_owner_anim25_glow_origin1[];
extern char actor_hitter_glow_offset0[];
extern char actor_owner_anim25_glow_origin0[];
extern int anim_channels_update_playback(void *);
void player_voice_play(void *, int);
void actor_set_animation_pair(void *, int, int, int, int, int, int);
void actor_select_player_animation(void *, int);
float math_signed_sqrt(float);
typedef struct {
    char pad[0x40];
    ModelPartRgba *p40;
    char pad2[4];
    ModelPartRgba *p48;
} SS;
typedef struct {
    char p0[0x17];
    char cnt;
    char p1[4];
    short f1c;
    short f1e;
    char p2[0x2c];
    float f4c, f50, f54, f58, f5c, f60;
    char p3[0x60];
    SS sub;
} SA;
void vector3_add_in_place(void *, void *);
typedef ModelBlend Model;
typedef ModelPart Part;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[13];
    struct Actor *owner;
    char pad14[3];
    signed char phase;
    char pad18[4];
    short timer, sub_state;
    char pad20[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0xc4 - 0x64];
    Part *parts[21];
    Model *models[2];
    char pad120[0x3731 - 0x120];
    signed char grounded;
    char pad3732[0x377c - 0x3732];
    struct Actor *hitter;
} Actor;
extern int math_atan_angle16(float);
extern void actor_drain_gauge(void *, int);
extern void effect_spawn_part_anchor_pair(Actor *, int);
extern void render_spawn_colored_attachment_effect(signed char, signed char, signed char,
                                                   signed char, short, signed char, char *, char *);
int actor_landing_check(Actor *, int, int);
void actor_set_action(Actor *, int, int);
void effect_spawn_owner_sine_glow(Actor *, int);
void actor_owner_aim_anim25_setup(Actor *p);
void actor_owner_anim25_spawn_effects(Actor *p);
void actor_owner_anim25_finish_effects(Actor *p);
void effect_phase_tick_scale_advance(SA *s);
void effect_phase_tick_timeout_reset(SA *s);
void actor_owner_effect_landing_tick(Actor *p);
void actor_owner_effect_dispatch_phase(Actor *p);
void actor_owner_anim23_setup(Actor *p);

extern char actor_hitter_glow_origin0[], actor_hitter_glow_origin1[], actor_hitter_glow_origin2[];
extern void actor_return_to_neutral(void *);

void actor_hitter_aim_setup(Actor *p)
{
    Actor *owner;
    float dx, dy, dz;
    int pitch;
    p->owner = p->hitter;
    actor_drain_gauge(p, 0);
    p->velocity.x = p->velocity.y = p->velocity.z = 0.0f;
    p->acceleration.x = p->acceleration.y = p->acceleration.z = 0.0f;
    owner = p->owner;
    dx = owner->position.x - p->position.x;
    dy = owner->position.y - p->position.y;
    dz = owner->position.z - p->position.z;
    {
        float epsilon = 1e-6f;
        if (dx == 0.0f)
            dx = epsilon;
        if (dy == 0.0f)
            dy = epsilon;
        if (dz == 0.0f)
            dz = epsilon;
    }
    pitch = (int)owner;
    if (!p->grounded) {
        int yaw = math_atan_angle16(-dz / dx);
        if (0.0f > dx)
            yaw += 0x8000;
        yaw += 0x4000;
        p->heading = (unsigned short)yaw;
        pitch = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
        if (0.0f > dy)
            pitch = pitch + 0x8000;
        pitch += 0x4000;
        pitch = (unsigned short)pitch;
    }
    {
        void (*set_pair)(void *, int, int, int, int, int, int) = actor_set_animation_pair;
        if (pitch > 0x8000 || pitch < 0xaaa) {
            set_pair(p, p->player, 1, 18, p->player, 1, 18);
            p->sub_state = 0;
        } else if (pitch < 0x1555) {
            set_pair(p, p->player, 1, 30, p->player, 1, 30);
            p->sub_state = 2;
        } else {
            set_pair(p, p->player, 1, 19, p->player, 1, 19);
            p->sub_state = 1;
        }
    }
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->timer = 0;
    p->phase++;
}

void actor_hitter_glow_tick(Actor *p)
{
    anim_channels_update_playback(p);
    switch (p->sub_state) {
    case 0:
        if (p->timer++ == 9)
            goto spawn;
        break;
    case 1:
    case 2:
        if (p->timer++ == 11) {
        spawn:
            p->parts[13]->flags = 31;
            p->parts[13]->scale.y = 1.0f;
            p->parts[15]->flags = 31;
            p->parts[15]->scale.y = 1.0f;
            effect_spawn_part_anchor_pair(p, 0);
            render_spawn_colored_attachment_effect(
                p->player, 0, 13, 5, 60, 0, actor_hitter_glow_origin0, actor_hitter_glow_offset0);
            render_spawn_colored_attachment_effect(
                p->player, 0, 14, 5, 60, 0, actor_hitter_glow_origin1, actor_hitter_glow_offset1);
            render_spawn_colored_attachment_effect(
                p->player, 0, 15, 5, 60, 0, actor_hitter_glow_origin2, actor_hitter_glow_offset2);
            player_voice_play(p, 9);
            player_voice_play(p, 32);
            p->phase++;
        }
        break;
    }
}
void actor_paired_scale_expand_tick(Actor *actor)
{
    anim_channels_update_playback(actor);
    actor->parts[13]->scale.y += 0.6f;
    actor->parts[15]->scale.y = 1.0f / actor->parts[13]->scale.y;
    switch (actor->sub_state) {
    case 0:
        if (actor->timer++ == 17)
            actor->phase++;
        break;
    case 1:
        if (actor->timer++ == 19)
            ++actor->phase;
        break;
    case 2:
        if (actor->timer++ == 19)
            ++actor->phase;
        break;
    }
}
void actor_paired_scale_contract_tick(Actor *actor)
{
    anim_channels_update_playback(actor);
    actor->parts[13]->scale.y -= 0.6f;
    actor->parts[15]->scale.y = 1.0f / actor->parts[13]->scale.y;
    switch (actor->sub_state) {
    case 0:
        if (actor->timer++ == 25)
            actor->phase++;
        break;
    case 1:
        if (actor->timer++ == 27)
            ++actor->phase;
        break;
    case 2:
        if (actor->timer++ == 27)
            ++actor->phase;
        break;
    }
}
void actor_paired_scale_finalize_tick(Actor *actor)
{
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor->parts[13]->flags = 15;
        actor->parts[15]->flags = 15;
        actor->phase++;
    }
}
void actor_paired_scale_reset(Actor *actor)
{
    actor_return_to_neutral(actor);
}

void actor_hitter_effect_dispatch_phase(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_hitter_aim_setup(p);
        return;
    case 1:
        actor_hitter_glow_tick(p);
        return;
    case 2:
        actor_paired_scale_expand_tick(p);
        return;
    case 3:
        actor_paired_scale_contract_tick(p);
        return;
    case 4:
        actor_paired_scale_finalize_tick(p);
        return;
    case 5:
        actor_paired_scale_reset(p);
        return;
    }
}


void actor_owner_aim_anim25_setup(Actor *p)
{
    float dx, dy, dz;
    int angle;
    p->owner = p->hitter;
    actor_drain_gauge(p, 0);
    p->velocity.x = p->velocity.y = p->velocity.z = 0.0f;
    p->acceleration.x = p->acceleration.y = p->acceleration.z = 0.0f;
    dx = p->owner->position.x - p->position.x;
    dy = p->owner->position.y - p->position.y;
    dz = p->owner->position.z - p->position.z;
    {
        float epsilon = 1e-6f;
        if (dx == 0.0f)
            dx = epsilon;
        if (dy == 0.0f)
            dy = epsilon;
        if (dz == 0.0f)
            dz = epsilon;
    }
    angle = math_atan_angle16(-dz / dx);
    if (0.0f > dx)
        angle += 0x8000;
    {
        int h = angle + 0x4000;
        p->heading = (unsigned short)h;
    }
    angle = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
    if (0.0f > dy)
        angle += 0x8000;
    angle += 0x4000;
    angle = (unsigned short)angle;
    if (angle < 0x8000 || angle > 0xf555) {
        actor_set_animation_pair(p, p->player, 1, 20, p->player, 1, 20);
        p->sub_state = 0;
    } else if (angle > 0xeaaa) {
        actor_set_animation_pair(p, p->player, 1, 31, p->player, 1, 31);
        p->sub_state = 2;
    } else {
        actor_set_animation_pair(p, p->player, 1, 21, p->player, 1, 21);
        p->sub_state = 1;
    }
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->timer = 0;
    p->phase++;
}
void actor_owner_anim25_spawn_effects(Actor *p)
{
    anim_channels_update_playback(p);
    switch (p->sub_state) {
    case 0:
        if (p->timer++ == 20)
            goto spawn_effects;
        break;
    case 1:
    case 2:
        if (p->timer++ == 20) {
        spawn_effects:
            p->parts[16]->flags = 31;
            p->parts[16]->scale.y = 1.0f;
            p->parts[18]->flags = 31;
            p->parts[18]->scale.x = 1.0f;
            p->parts[18]->scale.y = 1.0f;
            p->parts[18]->scale.z = 1.0f;
            effect_spawn_part_anchor_pair(p, 1);
            render_spawn_colored_attachment_effect(p->player, 0, 16, 5, 60, 0,
                                                   actor_owner_anim25_glow_origin0,
                                                   actor_hitter_glow_offset0);
            render_spawn_colored_attachment_effect(p->player, 0, 17, 5, 60, 0,
                                                   actor_owner_anim25_glow_origin1,
                                                   actor_hitter_glow_offset1);
            render_spawn_colored_attachment_effect(p->player, 0, 18, 5, 60, 0,
                                                   actor_owner_anim25_glow_origin2,
                                                   actor_hitter_glow_offset2);
            player_voice_play(p, 9);
            player_voice_play(p, 32);
            p->phase++;
        }
        break;
    }
}
void actor_owner_anim25_finish_effects(Actor *p)
{
    anim_channels_update_playback(p);
    p->parts[16]->scale.y += 1.0f;
    p->parts[18]->scale.x = 1.0f / p->parts[16]->scale.y;
    p->parts[18]->scale.y = 1.0f / p->parts[16]->scale.y;
    p->parts[18]->scale.z = 1.0f / p->parts[16]->scale.y;
    switch (p->sub_state) {
    case 0:
        if (p->timer++ == 24)
            goto advance;
        break;
    case 1:
    case 2:
        if (p->timer++ == 24) {
        advance:
            p->phase++;
        }
        break;
    }
}
void effect_phase_tick_scale_advance(SA *s)
{
    anim_channels_update_playback(s);
    s->sub.p40->scale.y -= 1.0f;
    {
        SS *q = &s->sub;
        q->p48->scale.x = 1.0f / q->p40->scale.y;
    }
    {
        SS *q = &s->sub;
        q->p48->scale.y = 1.0f / q->p40->scale.y;
    }
    {
        SS *q = &s->sub;
        q->p48->scale.z = 1.0f / q->p40->scale.y;
    }
    switch (s->f1e) {
    case 0:
        if (s->f1c++ == 28) {
            s->cnt++;
        }
        break;
    case 1:
        if (s->f1c++ == 28) {
            s->cnt++;
        }
        break;
    case 2:
        if (s->f1c++ == 28) {
            s->cnt++;
        }
        break;
    }
}
void effect_phase_tick_timeout_reset(SA *s)
{
    anim_channels_update_playback(s);
    if (s->f1c++ == 48) {
        s->sub.p40->flags = 15;
        s->sub.p48->flags = 15;
        s->f54 = 0.0f;
        s->f50 = 0.0f;
        s->f4c = 0.0f;
        s->f58 = 0.0f;
        s->f5c = -0.5f;
        s->f60 = 0.0f;
        s->cnt++;
    }
}
void actor_owner_effect_landing_tick(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
    if (actor_landing_check(p, 0, 0))
        actor_set_action(p, 6, 0);
}
void actor_owner_effect_dispatch_phase(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_owner_aim_anim25_setup(p);
        break;
    case 1:
        actor_owner_anim25_spawn_effects(p);
        break;
    case 2:
        actor_owner_anim25_finish_effects(p);
        break;
    case 3:
        effect_phase_tick_scale_advance((SA *)p);
        break;
    case 4:
        effect_phase_tick_timeout_reset((SA *)p);
        break;
    case 5:
        actor_owner_effect_landing_tick(p);
        break;
    }
}
void actor_owner_anim23_setup(Actor *p)
{
    p->owner = p->hitter;
    p->velocity.x = p->velocity.y = p->velocity.z = 0.0f;
    p->acceleration.x = p->acceleration.y = p->acceleration.z = 0.0f;
    actor_set_animation_pair(p, p->player, 1, 23, p->player, 1, 23);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    effect_spawn_owner_sine_glow(p, 0);
    p->timer = 0;
    p->phase++;
}

#undef Vec3
#define Model HoverModel
#define Part HoverPart
#define Actor HoverActor
extern char actor_hover_glow_origin0[];
extern char actor_hover_glow_offset0[];
extern char actor_hover_glow_origin1[];
extern char actor_hover_glow_offset1[];
/* After the animation ends, play 24, arm the effect parts and two bursts, then hover; frame-4 cues. */
typedef ModelBlend Model;
typedef struct Part {
    char pad0[6];
    short mode;
    char pad8[0x88 - 8];
    float scale;
} Part;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[20];
    signed char phase;
    char pad18[4];
    short timer, step;
    char pad20[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0xc4 - 0x64];
    Part *parts[13];
    char padf8[0x118 - 0xf8];
    Model *models[2];
} Actor;


void actor_hover_after_anim24(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 1, 24, p->player, 1, 24);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_select_player_animation(p, 100);
        p->parts[6]->mode = 31;
        p->parts[10]->mode = 31;
        p->parts[8]->mode = 31;
        p->parts[12]->mode = 31;
        p->parts[6]->scale = 5.0f;
        p->parts[10]->scale = 5.0f;
        p->parts[8]->scale = 1.0f / p->parts[6]->scale;
        p->parts[12]->scale = 1.0f / p->parts[10]->scale;
        render_spawn_colored_attachment_effect(p->player, 0, 7, 1, 300, 98,
                                               actor_hover_glow_origin0, actor_hover_glow_offset0);
        render_spawn_colored_attachment_effect(p->player, 0, 11, 1, 300, 98,
                                               actor_hover_glow_origin1, actor_hover_glow_offset1);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.1f;
        p->timer = 120;
        p->step = 0;
        p->phase++;
    } else if (++p->timer == 4) {
        actor_drain_gauge(p, 1);
        player_voice_play(p, 11);
        player_voice_play(p, 33);
    }
}

#undef Model
#undef Part
#undef Actor
#define Part SpinPart
#define Actor SpinActor
typedef struct {
    char p[6];
    short mode;
    char p1[128];
    float scale;
} Part;
typedef struct {
    char p[23];
    signed char phase;
    char p1[4];
    short timer, acceleration, other;
    char p2[6];
    char position[12];
    char p3[4];
    int heading;
    char p4[16];
    float velocity[3], force[3];
    char p5[96];
    Part *part[16];
} Actor;
void actor_update_accelerating_spin(Actor *actor)
{
    anim_channels_update_playback(actor);
    vector3_add_in_place(actor->position, actor->velocity);
    vector3_add_in_place(actor->position, actor->velocity);
    vector3_add_in_place(actor->velocity, actor->force);
    if (++actor->acceleration > 37)
        actor->acceleration = 37;
    actor->heading += (int)((float)actor->acceleration * 65536.0f / 360.0f);
    if (actor->timer % 4 == 0)
        actor_select_player_animation(actor, 100);
    if (actor->timer == 4)
        actor_select_player_animation(actor, 101);
    if (--actor->timer == 0) {
        actor->part[6]->mode = 15;
        actor->part[10]->mode = 15;
        actor->part[8]->mode = 15;
        actor->part[12]->mode = 15;
        actor->part[6]->scale = 1.0f;
        actor->part[10]->scale = 1.0f;
        actor->part[8]->scale = 1.0f / actor->part[6]->scale;
        actor->part[12]->scale = 1.0f / actor->part[10]->scale;
        actor->velocity[1] = 0.0f;
        actor->force[1] = -1.5f;
        actor->timer = 37;
        actor->other = 17;
        ++actor->phase;
    }
}

#undef Part
#undef Actor
typedef ModelBlend SpinModel;
typedef struct {
    signed char tag, player;
    char p2[21];
    signed char phase;
    char p1[4];
    short timer, acceleration, other;
    char p2b[6];
    char position[12];
    char p3[4];
    int heading;
    char p4[16];
    float velocity[3], force[3];
    char p5[0x118 - 0x64];
    SpinModel *models[2];
    char p6[0x3749 - 0x120];
    signed char released;
} SpinDownActor;

void actor_decelerating_spin_tick(SpinDownActor *actor)
{
    anim_channels_update_playback(actor);
    vector3_add_in_place(actor->position, actor->velocity);
    vector3_add_in_place(actor->position, actor->velocity);
    vector3_add_in_place(actor->velocity, actor->force);
    if (--actor->other < 0)
        actor->released = 1;
    if (--actor->acceleration < 0)
        actor->acceleration = 0;
    actor->heading += (int)((float)actor->acceleration * 65536.0f / 360.0f);
    if (--actor->timer == 0) {
        actor_set_animation_pair(actor, actor->player, 1, 25, actor->player, 1, 25);
        actor->models[0]->blend9c = actor->models[0]->blenda0 = actor->models[1]->blend9c =
            actor->models[1]->blenda0 = 1.0f;
        actor->models[0]->blend94 = actor->models[1]->blend94 = actor->models[0]->blend98 =
            actor->models[1]->blend98 = 1.0f;
        actor->phase++;
        actor->phase++;
    }
}

void actor_wait_animation_advance_phase(SpinDownActor *actor)
{
    if ((unsigned char)anim_channels_update_playback(actor))
        actor->phase++;
}

void actor_spin_sequence_finish(SpinDownActor *actor)
{
    actor_return_to_neutral(actor);
}

void actor_spin_sequence_dispatch_phase(SpinDownActor *actor)
{
    switch (actor->phase) {
    case 0:
        actor_owner_anim23_setup((void *)actor);
        break;
    case 1:
        actor_hover_after_anim24((void *)actor);
        break;
    case 2:
        actor_update_accelerating_spin((void *)actor);
        break;
    case 3:
        actor_decelerating_spin_tick(actor);
        break;
    case 4:
        actor_wait_animation_advance_phase(actor);
        break;
    case 5:
        actor_spin_sequence_finish(actor);
        break;
    }
}

#undef Vec3
#undef Model
#undef Actor
#define Model A26Model
#define Actor A26Actor
/* Stop all motion, adopt the stored owner, play animation 26 and start the spin, scale and pulse effects. */
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player;
    char pad2[14];
    Actor *owner;
    char pad14[3];
    signed char phase;
    char pad18[4];
    short timer;
    char pad1e[0x38 - 0x1e];
    int heading;
    char pad3c[0x4c - 0x3c];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x42c - 0x120];
    unsigned short buttons;
    char pad42e[0x377c - 0x42e];
    Actor *stored_owner;
};
extern int actor_heading_to_goal_point(Actor *);
extern void effect_spawn_owner_variant_spin(Actor *, int);
extern void effect_spawn_owner_scale_envelope(Actor *, int);
extern void effect_spawn_accelerating_spin_pulse(Actor *, int);
extern void effect_spawn_lofted_radial_pair(Actor *, int);

void actor_stop_adopt_owner_anim26(Actor *p)
{
    p->owner = p->stored_owner;
    p->velocity.z = 0.0f;
    p->velocity.y = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.x = 0.0f;
    if ((p->buttons & 0x3c00) == 0)
        actor_set_animation_pair(p, p->player, 1, 26, p->player, 1, 26);
    else
        actor_set_animation_pair(p, p->player, 1, 26, p->player, 1, 26);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->heading = actor_heading_to_goal_point(p);
    effect_spawn_owner_variant_spin(p, 0);
    effect_spawn_owner_scale_envelope(p, 0);
    effect_spawn_accelerating_spin_pulse(p, 0);
    p->timer = 0;
    p->phase++;
}

void actor_anim26_radial_burst_tick(Actor *p)
{
    int t;
    if (p->timer == 20) {
        actor_drain_gauge(p, 2);
        player_voice_play(p, 10);
        player_voice_play(p, 35);
    }
    t = p->timer;
    if (t == 54 || t == 60 || t == 66 || t == 72 || t == 78 || t == 84 || t == 90 || t == 96) {
        effect_spawn_lofted_radial_pair(p, (p->timer - 54) / 3);
        effect_spawn_lofted_radial_pair(p, (p->timer - 54) / 3 + 1);
    }
    if ((unsigned char)anim_channels_update_playback(p))
        p->phase++;
    p->timer++;
}

void actor_anim26_finish_action(Actor *p)
{
    actor_return_to_neutral(p);
}

void actor_anim26_phase_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_stop_adopt_owner_anim26(p);
        break;
    case 1:
        actor_anim26_radial_burst_tick(p);
        break;
    case 2:
        actor_anim26_finish_action(p);
        break;
    }
}

/* Stop all motion, adopt the stored owner, play animation 27 and start the owner spin effect. */
extern void effect_spawn_aimed_radial_pair(Actor *, int);

void actor_stop_adopt_owner_anim27(Actor *p)
{
    p->owner = p->stored_owner;
    p->velocity.z = 0.0f;
    p->velocity.y = 0.0f;
    p->velocity.x = 0.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.y = 0.0f;
    p->acceleration.x = 0.0f;
    if ((p->buttons & 0x3c00) == 0)
        actor_set_animation_pair(p, p->player, 1, 27, p->player, 1, 27);
    else
        actor_set_animation_pair(p, p->player, 1, 27, p->player, 1, 27);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->heading = actor_heading_to_goal_point(p);
    effect_spawn_owner_variant_spin(p, 1);
    p->timer = 0;
    p->phase++;
}

void actor_anim27_radial_burst_tick(Actor *p)
{
    int t;
    if (p->timer == 20) {
        actor_drain_gauge(p, 2);
        player_voice_play(p, 10);
        player_voice_play(p, 35);
    }
    t = p->timer;
    if (t == 54 || t == 60 || t == 66 || t == 72 || t == 78 || t == 84 || t == 90 || t == 96) {
        effect_spawn_aimed_radial_pair(p, (p->timer - 54) / 3);
        effect_spawn_aimed_radial_pair(p, (p->timer - 54) / 3 + 1);
    }
    if ((unsigned char)anim_channels_update_playback(p))
        p->phase++;
    p->timer++;
}

void actor_anim27_finish_action(Actor *p)
{
    actor_return_to_neutral(p);
}

void actor_anim27_phase_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_stop_adopt_owner_anim27(p);
        break;
    case 1:
        actor_anim27_radial_burst_tick(p);
        break;
    case 2:
        actor_anim27_finish_action(p);
        break;
    }
}

#undef Model
#undef Actor
#define Model SlamModel
#define Actor SlamActor
/* Special-move variant dispatch on +0x375a, the anim-6 pose pair and the partner slam throw (grab, hold, burst launch). */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char mode;
    signed char phase;
    signed char pose_phase;
    signed char step;
    char pad24[4];
    short wait, timer;
    char pad32[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity;
    char pad88[0x118 - 88];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130[0x168 - 0x130];
    float floor;
    char pad16c[0x445 - 0x16c];
    signed char release;
    signed char held[2];
    char pad448[0x3728 - 0x448];
    signed char state;
    char pad3729[0x374b - 0x3729];
    signed char coupled;
    char pad374c[0x375a - 0x374c];
    signed char variant;
    char pad375b[0x3770 - 0x375b];
    struct Actor *partner;
    char pad3774[0x3830 - 0x3774];
    short throw_facing;
} Actor;
typedef ModelPart PlayerModel;
extern PlayerModelColumn player_table_node18[];
extern float stage_fall_out_y;
extern char actor_slam_throw_range_query_b[];
extern char actor_slam_throw_range_query_a[];
extern void anim_apply_root_motion_delta(void *);
extern int actor_predicate_always_true();
extern void actor_place_attached_in_front(void *, signed char, float);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void player_sfx_play_mapped(int, int);
extern void actor_hit_apply_partner_by_index(void *, int);
extern void actor_hit_launch_partner_by_index(void *, int);

#define RESET_BLENDS(p)                                                           \
    (p)->models[0]->blend9c = (p)->models[0]->blenda0 = (p)->models[1]->blend9c = \
        (p)->models[1]->blenda0 = 1.0f;                                           \
    (p)->models[0]->blend94 = (p)->models[1]->blend94 = (p)->models[0]->blend98 = \
        (p)->models[1]->blend98 = 1.0f

void actor_owner_special_variant_dispatch(Actor *p)
{
    switch (p->variant) {
    case 0:
        actor_hitter_effect_dispatch_phase((void *)p);
        break;
    case 1:
        actor_spin_sequence_dispatch_phase((void *)p);
        break;
    case 2:
        actor_anim26_phase_dispatch((void *)p);
        break;
    case 3:
        actor_owner_effect_dispatch_phase((void *)p);
        break;
    case 4:
        actor_spin_sequence_dispatch_phase((void *)p);
        break;
    case 5:
        actor_anim27_phase_dispatch((void *)p);
        break;
    }
}

void actor_anim6_pose_pair_setup(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
    RESET_BLENDS(p);
    p->pose_phase++;
}

void actor_anim6_pose_wait_advance(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        p->phase++;
}

void actor_anim6_pose_phase_dispatch(Actor *p)
{
    switch (p->pose_phase) {
    case 0:
        actor_anim6_pose_pair_setup(p);
        break;
    case 1:
        actor_anim6_pose_wait_advance(p);
        break;
    }
}

int actor_slam_throw_range_choice(Actor *p)
{
    if (actor_predicate_always_true(p, actor_slam_throw_range_query_b))
        return 1;
    if (actor_predicate_always_true(p, actor_slam_throw_range_query_a))
        return 0;
    return 99;
}

void actor_slam_throw_start(Actor *p)
{
    float limit;
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 3 words */
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    actor_set_animation_pair(p, p->player, 5, 2, p->player, 5, 2);
    RESET_BLENDS(p);
    actor_set_animation_pair(p->partner, -1, 5, 3, -1, 5, 3);
    RESET_BLENDS(p->partner);
    p->partner->state = 0;
    limit = stage_fall_out_y;
    if (p->floor > limit && p->partner->floor > limit) {
        p->position.y = p->floor < p->partner->floor ? p->floor : p->partner->floor;
    }
    p->partner->held[0] = 1;
    p->partner->held[1] = 1;
    actor_place_attached_in_front(p, 0, 150.0f);
    p->partner->throw_facing = p->partner->facing ^ 15;
    p->partner->coupled = 1;
    p->wait = 0;
    p->timer = 14;
    p->phase++;
}

void actor_slam_throw_hold_burst(Actor *p)
{
    Vec3 v;
    if (p->partner) {
        if (p->wait) {
            if ((unsigned char)anim_channels_update_playback(p))
                goto done;
            anim_apply_root_motion_delta(p);
            return;
        }
        p->partner->throw_facing = p->partner->facing ^ 15;
        p->partner->coupled = 1;
        if ((unsigned char)anim_channels_update_playback(p))
            goto done;
        goto hold;
    }
done:
    actor_return_to_neutral(p);
    return;
hold:
    anim_apply_root_motion_delta(p);
    if (--p->timer == 0)
        p->partner->release = 1;
    switch ((int)p->models[0]->frame) {
    case 97:
        player_voice_play(p, 2);
        matrix_extract_origin_thunk(player_table_node18[p->player].model->transform, &v);
        effect_particle_burst_at_transform(&v, &p->pitch, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 3);
        actor_hit_apply_partner_by_index(p, 49);
        actor_hit_launch_partner_by_index(p, 49);
        p->wait = 1;
        break;
    }
}

void actor_slam_throw_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_slam_throw_start(p);
        break;
    case 1:
        actor_slam_throw_hold_burst(p);
        break;
    }
    p->partner = 0;
}

void actor_slam_throw_state_entry(Actor *p)
{
    switch (p->state) {
    case 0:
        actor_slam_throw_dispatch(p);
        break;
    default:
        actor_slam_throw_dispatch(p);
        break;
    }
}

void actor_slam_partner_link_hold(Actor *p)
{
    if (p->partner->mode != 2) {
        actor_return_to_neutral(p);
        return;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    p->partner->partner = p;
}

void actor_slam_partner_link_entry(Actor *p)
{
    switch (p->state) {
    case 0:
    default:
        actor_slam_partner_link_hold(p);
    }
}
