/* @unit 0c06d13c-0c06db1c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer, w30, w32, w34;
    char pad36[4];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad64b[0xa4 - 0x64];
    int i0a4;
    char pada8[0x118 - 0xa8];
    Model *models[2];
    char pad120[0x160 - 0x120];
    float f160;
    char pad164[0x430 - 0x164];
    unsigned short w430;
    char pad432[0x3717 - 0x432];
    signed char knock, phase_3718;
    char pad3719[3];
    signed char mode_371c;
    signed char b371d;
    char pad371e[0x3728 - 0x371e];
    signed char landed;
    char pad3729[0x372b - 0x3729];
    signed char b372b;
    char pad372c[0x372d - 0x372c];
    signed char b372d;
    char pad372e[0x3731 - 0x372e];
    signed char b3731;
    char pad3732[0x3741 - 0x3732];
    signed char pose;
    char pad3742[2];
    signed char recovery;
    char pad3745[5];
    signed char frames;
    char pad374b[0x3759 - 0x374b];
    signed char step_3759;
    char pad375a[0x3770 - 0x375a];
    Actor *partner;
    char pad3774[0x378c - 0x3774];
    float height_378c;
    float jump_x, jump_z;
    char pad3798[0x3820 - 0x3798];
    short timer_3820;
    char pad3822[8];
    short timer_382a;
    char pad382c[2];
    short w382e;
    char pad3830[0x3850 - 0x3830];
    int target_heading;
    char pad3854[0x3868 - 0x3854];
    int turn_step;
};
extern int actor_heading_to_target(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern int actor_snap_floor_height_ahead(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_rise_step(Actor *);
extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_return_to_neutral(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern void actor_set_action(Actor *, int, int);
extern void actor_stick_ground_move(Actor *, int);
extern int actor_landing_check(Actor *, int, int);
extern void particle_effect_spawn_by_kind(Actor *, Vec3 *, int);
extern void player_env_cue_play_bank2(int, int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int actor_stick_held(Actor *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void effect_owner_position_spawn(Actor *, int, Vec3 *);
extern void player_sfx_play(int, int);
typedef struct {
    Actor *object;
    char pad[0x3938 - 4];
} PlayerObjectSlot;
extern PlayerObjectSlot player_table_node4[];
extern void (*const actor_partner_strike_finish_handlers[])(Actor *);
extern void (*const actor_partner_strike_variant_handlers[])(Actor *);

typedef struct StrikeSoundEffect {
    char pad0;
    signed char player;
    char pad02[0x1e - 2];
    short frame;
    char pad20[0x118 - 0x20];
    Model *model;
    char pad11c[0x135 - 0x11c];
    signed char sound;
} StrikeSoundEffect;

void actor_partner_strike_turn_blend(Actor *a)
{
    int difference;
    if (a->timer <= 16) {
        difference = (unsigned short)(a->heading - actor_heading_to_target(a));
        if (difference & 0x8000)
            difference |= 0xffff0000;
        if (difference <= -1820 || difference >= 1820) {
            if (difference < 0)
                a->heading += 1820;
            else
                a->heading -= 1820;
            a->heading &= 0xffff;
        }
    }
    if (!a->w30) {
        if (anim_channels_update_playback(a) != 0) {
            actor_set_animation_pair(a, a->player, 0, 0, a->player, 0, 0);
            {
                Model *model = a->models[0];
                model->blend94 = model->blend98 = (float)(signed char)a->timer;
            }
            {
                Model *model = a->models[1];
                model->blend94 = model->blend98 = (float)(signed char)a->timer;
            }
            a->w30 = 1;
        }

    } else {
        anim_channels_update_playback(a);
    }
}

void actor_partner_strike_rise_transition(Actor *a)
{
    actor_snap_floor_height_ahead(a);
    vector3_add_in_place(&a->position, &a->velocity);
    actor_rise_step(a);
    if (anim_channels_update_playback(a)) {
        actor_set_animation_pair(a, -1, 4, 61, -1, 4, 61);
        ++a->b23;
    }
}

void actor_partner_strike_rise_playback(Actor *a)
{
    actor_snap_floor_height_ahead(a);
    vector3_add_in_place(&a->position, &a->velocity);
    actor_rise_step(a);
    anim_channels_update_playback(a);
}

void actor_partner_strike_rise_turn(Actor *a)
{
    int turn;
    if (a->timer) {
        turn = actor_heading_to_target(a) - a->heading;
        if (turn & 0x8000)
            turn |= 0xffff0000;
        turn /= a->timer;
        a->heading = (unsigned short)(a->heading + turn);
        a->timer--;
    }
    actor_snap_floor_height_ahead(a);
    vector3_add_in_place(&a->position, &a->velocity);
    actor_rise_step(a);
    if (anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}

void actor_partner_strike_dispatch_rise(Actor *a)
{
    switch (a->b23) {
    case 0:
        actor_partner_strike_rise_transition(a);
        break;
    case 1:
        actor_partner_strike_rise_playback(a);
        break;
    case 2:
        actor_partner_strike_rise_turn(a);
        break;
    }
}

void actor_partner_strike_finish_playback(Actor *a)
{
    if (anim_channels_update_playback(a))
        actor_return_to_neutral(a);
}

void actor_partner_strike_rise_begin(Actor *a)
{
    a->timer_3820 = 5;
    a->w382e = 0;
    a->frames = 2;
    switch (a->phase) {
    case 0:
        actor_partner_strike_turn_blend(a);
        break;
    case 1:
        actor_partner_strike_dispatch_rise(a);
        break;
    case 2:
        actor_partner_strike_finish_playback(a);
        break;
    }
}

void actor_partner_strike_air_states(Actor *p)
{
    int d;
    int action, phase;
    void (*set_action)(Actor *, int, int) = actor_set_action;
    switch (p->w32) {
    case 0:
    default:
        anim_channels_update_playback(p);
        if (--p->timer <= 0) {
            actor_return_to_neutral(p);
            return;
        }
        d = (unsigned int)p->heading - (unsigned int)actor_heading_to_target(p);
        d = (unsigned short)d;
        if (d & 0x8000)
            d |= 0xffff0000;
        if (d <= -1820 || d >= 1820) {
            p->heading += (d > 0 ? -910 : 910);
            p->heading &= 0xffff;
        }
        break;
    case 4:
    case 9:
        if ((unsigned char)anim_channels_update_playback(p)) {
            phase = 7;
            action = 5;
            goto transition;
        } else {
            actor_stick_ground_move(p, 0);
            goto integrate;
        }
    case 5:
        set_action(p, 27, 1);
        break;
    case 6:
        p->position.y += (1000.0f + -p->position.y) / (float)p->timer;
        if (p->timer)
            p->timer--;
        if ((unsigned char)anim_channels_update_playback(p))
            set_action(p, 27, 1);
        break;
    case 7:
        actor_return_to_neutral(p);
        break;
    case 8:
        anim_channels_update_playback(p);
    integrate:
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
            phase = 0;
            action = 6;
        transition:
            set_action(p, action, phase);
        }
        break;
    }
}

void actor_partner_strike_wait_recover(Actor *a)
{
    anim_channels_update_playback(a);
    if (--a->timer != 0 && (unsigned char)a->recovery > 0)
        return;
    actor_return_to_neutral(a);
}

void actor_partner_strike_recover(Actor *p)
{
    Vec3 pos;

    switch (p->subphase) {
    case 0:
        anim_channels_update_playback(p);
        if (--p->timer != 0 && (unsigned char)p->recovery > 0) {
            goto particles;
        }
        switch (p->kind) {
        case 2:
        case 3:
            actor_set_animation_pair(p, p->player, 3, 1, p->player, 3, 1);
            break;
        case 10:
            if (p->mode_371c) {
                actor_set_animation_pair(p, p->player, 3, 4, p->player, 3, 4);
            } else {
                actor_set_animation_pair(p, p->player, 0, 15, p->player, 0, 15);
            }
            break;
        case 14:
            actor_set_animation_pair(p, p->player, 0, 15, p->player, 0, 15);
            break;
        default:
            actor_set_animation_pair(p, p->player, 3, 2, p->player, 3, 2);
            break;
        }
        p->timer_382a = 1;
        p->recovery = 0;
        p->step_3759 = 0;
        p->subphase++;
        break;
    particles:
        if (p->timer % 20 == 0) {
            pos = p->position;
            pos.y += p->height_378c * 200.0f;
            particle_effect_spawn_by_kind(p, &pos, 6);
        }
        break;
    case 1:
        p->step_3759 = 0;
        if ((unsigned char)anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            p->timer_382a = 1;
            return;
        }
        anim_apply_root_motion_delta(p);
        break;
    }
}

void effect_partner_strike_play_cues(StrikeSoundEffect *e)
{
    if (!(e->model->frame < 15.0f) && e->frame == 0) {
        if (e->sound == 2)
            player_env_cue_play_bank2(e->player, e->sound, 0);
        else
            player_env_cue_play_bank2(e->player, e->sound, 0);
        ++e->frame;
    } else if (!(e->model->frame < 46.0f) && e->frame == 1) {
        if (e->sound == 2)
            player_env_cue_play_bank2(e->player, e->sound, 1);
        else
            player_env_cue_play_bank2(e->player, e->sound, 1);
        ++e->frame;
    }
}

void actor_partner_strike_orbit_cues(Actor *a)
{
    Vec3 pos;
    if (anim_channels_update_playback(a))
        a->w30 = 0;
    effect_partner_strike_play_cues((StrikeSoundEffect *)a);
    if (a->pose == 5 && a->timer % 35 == 0) {
        matrix_extract_origin_thunk(&player_table_node4[a->player].object->position, &pos);
        effect_owner_position_spawn(a, 0, &pos);
        player_sfx_play(a->player, 31);
    }
    a->heading = (unsigned short)(a->heading + 546);
    a->position.x += 3.0f * math_sin_angle16(a->heading);
    a->position.z += 3.0f * math_cos_angle16(a->heading);
    if (--a->timer != 0 && (unsigned char)a->recovery > 0)
        return;
    actor_return_to_neutral(a);
}

void actor_partner_strike_pose_three(Actor *a)
{
    anim_channels_update_playback(a);
    if (--a->timer != 0 && (unsigned char)a->recovery > 0)
        return;
    actor_return_to_neutral(a);
}

void actor_partner_strike_stick_sway(Actor *p)
{
    float radius;
    if (actor_stick_held(p))
        radius = 4.0f;
    else
        radius = 2.0f;
    if (p->timer & 2) {
        p->position.x = math_sin_angle16(p->heading) * radius + p->jump_x;
        p->position.z = math_cos_angle16(p->heading) * radius + p->jump_z;
    } else {
        p->position.x = p->jump_x - math_sin_angle16(p->heading) * radius;
        p->position.z = p->jump_z - math_cos_angle16(p->heading) * radius;
    }
    if (p->timer-- <= 0) {
        p->timer_382a = 0;
        actor_return_to_neutral(p);
    }
}

void actor_partner_strike_pose_seven(Actor *a)
{
    anim_channels_update_playback(a);
    if (--a->timer != 0 && (unsigned char)a->recovery > 0)
        return;
    actor_return_to_neutral(a);
}

void actor_partner_strike_landing_dispatch(Actor *p)
{
    int hit;
    switch (p->pose) {
    case 0:
    case 4:
        actor_partner_strike_wait_recover(p);
        break;
    case 1:
        actor_partner_strike_recover(p);
        break;
    case 2:
    case 5:
        actor_partner_strike_orbit_cues(p);
        break;
    case 3:
        actor_partner_strike_pose_three(p);
        break;
    case 6:
        actor_partner_strike_stick_sway(p);
        break;
    case 7:
        actor_partner_strike_pose_seven(p);
        break;
    }
    if (p->velocity.y < 0.0f && (hit = actor_landing_check(p, 0, 0)) != 0) {
        if (hit == 2) {
            p->knock = 6;
            p->phase_3718 = 1;
            actor_set_action(p, 6, 1);
            return;
        }
        p->velocity.y = 0.0f;
        p->acceleration.y = -2.0f;
    }
    p->position.y += p->velocity.y;
    p->velocity.y += p->acceleration.y;
}

void actor_partner_strike_subphase_drift(Actor *a)
{
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}

void actor_partner_strike_subphase_playback(Actor *a)
{
    anim_channels_update_playback(a);
}

void actor_partner_strike_subphase_slide(Actor *a)
{
    anim_channels_update_playback(a);
    vector3_add_in_place(&a->position, &a->velocity);
    vector3_add_in_place(&a->velocity, &a->acceleration);
}

void actor_partner_strike_subphase_dispatch(Actor *a)
{
    switch (a->subphase) {
    case 0:
        actor_partner_strike_subphase_drift(a);
        break;
    case 1:
        actor_partner_strike_subphase_playback(a);
        break;
    case 2:
        actor_partner_strike_subphase_slide(a);
        break;
    }
}

void actor_partner_strike_kind_finish(Actor *a)
{
    actor_partner_strike_finish_handlers[a->kind](a);
}

void actor_partner_strike_kind_variant(Actor *a)
{
    actor_partner_strike_variant_handlers[a->kind](a);
}
