/* @unit 0c076c3c-0c077048 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_camera.h"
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
    char pad100[180];
    Model *models[2];
    char pad120[0x131 - 0x120];
    signed char hit;
    char pad132[0x372c - 0x132];
    signed char b372c;
    char pad372d[0x3774 - 0x372d];
    Actor *target;
};
typedef CameraHeading AngleEntry;
extern AngleEntry player_camera_headings[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void player_voice_play(Actor *, int);
extern int actor_stick_held(Actor *);
extern int actor_stick_heading(Actor *);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern void particle_effect_spawn_by_kind(Actor *, Vec3 *, int);
extern void player_sfx_play(int, int);
extern void camera_slot_start_shake(int, int, int, int, int, int);
extern int actor_launch_check_landing(Actor *);
extern void actor_landing_enter_snap(Actor *);
extern void actor_set_action(Actor *, int, int);
void actor_steer_heading_toward_stick(Actor *p);

void actor_ability_turnaway_jump_begin(Actor *p)
{
    actor_set_animation_pair(p, -1, 4, 73, -1, 4, 73);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    player_voice_play(p, 63);
    if (p->target)
        p->heading =
            (unsigned short)(vec_heading_toward(&p->position, &p->target->position) + 0x8000);
    else
        p->heading = (unsigned short)(p->heading + 0x8000);
    p->velocity.x = math_sin_angle16(p->heading) * 4.0f;
    p->velocity.z = math_cos_angle16(p->heading) * 4.0f;
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->velocity.y = 25.0f;
    p->acceleration.y = -1.2f;
    p->timer = 0;
    particle_effect_spawn_by_kind(p, &p->position, 3);
    player_sfx_play(p->player, 34);
    p->phase++;
}

void actor_steer_heading_toward_stick(Actor *p)
{
    int diff;
    if (actor_stick_held(p)) {
        diff = (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
        diff = (unsigned short)(diff - p->heading);
        if (diff & 0x8000)
            diff |= 0xffff0000;
        if (diff <= -8192)
            p->heading -= 8192;
        else if (diff >= 8192)
            p->heading += 8192;
        else
            p->heading += diff / 2;
        p->heading &= 0xffff;
        p->velocity.x = math_sin_angle16(p->heading) * 4.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 4.0f;
    }
}

void actor_ability_turnaway_jump_air_tick(Actor *p)
{
    if (anim_channels_update_playback(p) && !p->timer) {
        actor_set_animation_pair(p, -1, 4, 83, -1, 4, 83);
        p->timer++;
    }
    switch (actor_launch_check_landing(p)) {
    case 1:
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        p->velocity.y = 15.0f;
        p->acceleration.y = -1.0f;
        actor_set_animation_pair(p, -1, 4, 75, -1, 4, 75);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->timer = 0;
        actor_steer_heading_toward_stick(p);
        p->phase++;
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_ability_turnaway_jump_bounce_tick(Actor *p)
{
    anim_channels_update_playback(p);
    switch (actor_launch_check_landing(p)) {
    case 1:
        if (++p->timer <= 1) {
            p->velocity.y = 15.0f - p->timer * 5.0f;
            actor_set_animation_pair(p, -1, 4, 75, -1, 4, 75);
            actor_steer_heading_toward_stick(p);
        } else {
            actor_set_animation_pair(p, -1, 4, 42, -1, 4, 42);
            p->b372c = 0;
            p->phase++;
        }
        break;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_ability_turnaway_jump_recover(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_set_action(p, 14, p->b372c);
}

void actor_ability_turnaway_jump_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_ability_turnaway_jump_begin(p);
        break;
    case 1:
        actor_ability_turnaway_jump_air_tick(p);
        break;
    case 2:
        actor_ability_turnaway_jump_bounce_tick(p);
        break;
    case 3:
        actor_ability_turnaway_jump_recover(p);
        break;
    }
}
