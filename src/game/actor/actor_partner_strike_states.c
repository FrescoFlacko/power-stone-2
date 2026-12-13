/* @unit 0c06cecc-0c06d13c @fill 00 */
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
    char pad64b[0xa4 - 0x64];
    int i0a4;
    char pada8[0x118 - 0xa8];
    Model *models[2];
    char pad120[0x160 - 0x120];
    float f160;
    char pad164[0x430 - 0x164];
    unsigned short w430;
    char pad432[0x371d - 0x432];
    signed char b371d;
    char pad371e[0x3728 - 0x371e];
    signed char landed;
    char pad3729[0x372b - 0x3729];
    signed char b372b;
    char pad372c[0x372d - 0x372c];
    signed char b372d;
    char pad372e[0x3731 - 0x372e];
    signed char b3731;
    char pad3732[0x374a - 0x3732];
    signed char b374a;
    char pad374b[0x3770 - 0x374b];
    Actor *partner;
    char pad3774[0x382e - 0x3774];
    short w382e;
    char pad3830[0x3850 - 0x3830];
    int target_heading;
    char pad3854[0x3868 - 0x3854];
    int turn_step;
};
typedef CameraHeading AngleEntry;
extern AngleEntry player_camera_headings[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_set_action(Actor *, signed char, signed char);
extern void actor_return_to_neutral(Actor *);
extern int actor_heading_to_target(Actor *);
extern void player_voice_play(Actor *, int);
extern int actor_stick_held(Actor *);
extern int actor_stick_heading(Actor *);
extern void actor_set_run_velocity_from_heading(Actor *, int);
extern void hud_spawn_radial_scale_pair(Actor *);
extern void player_env_cue_play_bank2(int, int, int);

void actor_partner_release_tick(Actor *p)
{
    if (p->b3731 == 0 && p->b372d) {
        p->turn_step = (unsigned short)(actor_heading_to_target(p) - p->heading);
        if (p->turn_step & 0x8000)
            p->turn_step |= 0xffff0000;
        if (p->b372d > 0)
            p->heading = (unsigned short)(p->heading + p->turn_step / p->b372d);
        p->b372d--;
    }
    if (--p->timer == 0 && !p->landed) {
        p->landed = 1;
        if (p->partner) {
            p->partner->i0a4 = 0;
            p->partner->b372b = 0;
            p->b371d = 0;
            player_voice_play(p, 16);
        }
    }
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_partner_strike_tick(Actor *p)
{
    int diff;
    if (anim_channels_update_playback(p))
        p->w32 = 0;
    if (p->timer) {
        diff = (unsigned short)(p->target_heading - p->heading);
        if (diff & 0x8000)
            diff |= 0xffff0000;
        p->heading = (unsigned short)(p->heading + diff / p->timer);
        p->timer--;
    } else {
        p->heading = p->target_heading;
    }
    if (actor_stick_held(p)) {
        p->target_heading =
            (unsigned short)(player_camera_headings[p->player].angle + actor_stick_heading(p));
        actor_set_run_velocity_from_heading(p, p->target_heading);
        if (p->w430 & 0x3c00)
            p->timer = 10;
    } else {
        p->heading = p->target_heading;
        actor_set_action(p, 0, 0);
        p->models[0]->blend94 = p->models[0]->blend98 = 10.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 10.0f;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    if (!p->w32 && p->models[0]->frame > 11.0f) {
        hud_spawn_radial_scale_pair(p);
        player_env_cue_play_bank2(p->player, 2, p->w34);
        p->w34 ^= 1;
        p->w32++;
    }
}

void actor_partner_strike_recover_tick(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (p->f160) {
        p->w382e = 0;
        p->b374a = 2;
    }
}
