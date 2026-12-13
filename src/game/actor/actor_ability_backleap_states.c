/* @unit 0c077048-0c077658 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_camera.h"
/* Ability backleap action (begin, air, recover, fall-to-land) with its dispatcher, and the second
   ability sequence (start from the owner's position, airborne tick, two animation-end states)
   with its dispatcher; both dispatchers skip while riding (+0x130) past state 0. */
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
    char pad120[0x130 - 0x120];
    signed char riding, hit;
    char pad132[3];
    signed char b135;
    char pad136[0x372c - 0x136];
    signed char b372c;
    char pad372d[0x3741 - 0x372d];
    signed char b3741;
    char pad3742[2];
    signed char b3744;
    char pad3745[0x3774 - 0x3745];
    Actor *target;
};
extern CameraHeading player_camera_headings[];
typedef struct {
    Actor *obj;
    char pad4[0x3938 - 4];
} PlayerSlot;
extern PlayerSlot player_table_node2[];
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern int actor_hit_try_tech_recovery(Actor *);
extern void actor_hit_compute_launch_velocity(Actor *);
extern int collision_body_rising(Actor *);
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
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
extern int actor_heading_to_target(Actor *);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void actor_clear_valid_unless_subtype32(Actor *);
extern void effect_spawn_pop_shrink(Vec3 *, int);

void actor_ability_backleap_begin(Actor *p)
{
    int angle;
    p->heading = actor_heading_to_target(p);
    angle = (unsigned short)(p->heading + 0x8000);
    actor_set_animation_pair(p, -1, 4, 74, -1, 4, 74);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->velocity.y = 60.8f;
    p->acceleration.y = -2.6f;
    p->velocity.x = math_sin_angle16(angle) * 150.0f / 46.0f;
    p->velocity.z = math_cos_angle16(angle) * 150.0f / 46.0f;
    p->acceleration.x = p->acceleration.z = 0.0f;
    p->phase++;
}

void actor_ability_backleap_air_tick(Actor *p)
{
    switch (actor_launch_check_landing(p)) {
    case 1:
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32(p);
        if (p->b135 != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        actor_set_animation_pair(p, -1, 4, 77, -1, 4, 77);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->timer = 180;
        p->b3744 = 30;
        p->phase++;
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    anim_channels_update_playback(p);
}

void actor_ability_backleap_recover_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer == 0) {
        actor_set_animation_pair(p, -1, 4, 78, -1, 4, 78);
        p->velocity.y = 12.3f;
        p->acceleration.y = -0.94f;
        p->velocity.x = math_sin_angle16(p->heading) * 200.0f / 26.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 200.0f / 26.0f;
        p->acceleration.x = p->acceleration.z = 0.0f;
        p->timer = 6;
        p->phase++;
    }
}

/* Wait out the timer +28; then fall, landing (actor_set_action 6) on downward contact. */
void actor_backleap_fall_land_tick(Actor *p)
{
    if (p->timer) {
        anim_channels_update_playback(p);
        p->timer--;
    } else {
        if (p->velocity.y < 0.0f && actor_landing_check(p, 0, 0)) {
            actor_set_action(p, 6, 0);
            return;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        anim_channels_update_playback(p);
    }
}

/* Backleap handler: skip while riding past state 0; dispatch the state +22, then actor_hit_try_tech_recovery once started. */
void actor_ability_backleap_dispatch(Actor *p)
{
    if (p->phase > 0 && p->riding)
        return;
    switch (p->phase) {
    case 0:
        actor_ability_backleap_begin(p);
        break;
    case 1:
        actor_ability_backleap_air_tick(p);
        break;
    case 2:
        actor_ability_backleap_recover_tick(p);
        break;
    case 3:
        actor_backleap_fall_land_tick(p);
        break;
    }
    if (p->phase && actor_hit_try_tech_recovery(p))
        return;
}

/* Start: with collision_body_rising set, sound 63 and end via actor_set_action 17; otherwise snap to the owner slot, animation 39. */
void actor_ability_snap_start(Actor *p)
{
    if (collision_body_rising(p)) {
        player_voice_play(p, 63);
        actor_set_action(p, 17, p->b3741);
    } else {
        actor_hit_compute_launch_velocity(p);
        player_voice_play(p, 63);
        matrix_extract_origin_thunk(&player_table_node2[p->player].obj->position, &p->position);
        actor_set_animation_pair(p, -1, 4, 39, -1, 4, 39);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        if (p->b3741 == 3)
            p->b3741 = 0;
        p->w34 = 0;
        p->phase++;
    }
}

/* Airborne: landing result 1 starts animation 42, 2 hands over to actor_landing_enter_snap; on the way down animation 41 once. */
void actor_ability_snap_air_tick(Actor *p)
{
    switch (actor_launch_check_landing(p)) {
    case 1:
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_spawn_heavy_landing_effect(p);
        actor_clear_valid_unless_subtype32(p);
        if (p->b135 != 2)
            effect_spawn_pop_shrink(&p->position, p->heading);
        p->b372c = 0;
        actor_set_animation_pair(p, -1, 4, 42, -1, 4, 42);
        p->phase++;
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    default:
        if (p->velocity.y < 0.0f && !p->w34) {
            actor_set_animation_pair(p, -1, 4, 41, -1, 4, 41);
            p->models[0]->blend94 = p->models[0]->blend98 = 8.0f;
            p->models[1]->blend94 = p->models[1]->blend98 = 8.0f;
            p->w34++;
        }
        anim_channels_update_playback(p);
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        return;
    }
}

/* Animation end: start animation 55 and advance. */
void actor_ability_snap_anim55_tick(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, -1, 4, 55, -1, 4, 55);
        p->phase++;
    }
}

/* Animation end: finish through actor_set_action 17 with the mode byte +0x3741. */
void actor_ability_snap_finish_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_set_action(p, 17, p->b3741);
}

/* Second ability handler: skip while riding past state 0; dispatch the state +22. */
void actor_ability_snap_dispatch(Actor *p)
{
    if (p->phase > 0 && p->riding)
        return;
    switch (p->phase) {
    case 0:
        actor_ability_snap_start(p);
        break;
    case 1:
        actor_ability_snap_air_tick(p);
        break;
    case 2:
        actor_ability_snap_anim55_tick(p);
        break;
    case 3:
        actor_ability_snap_finish_tick(p);
        break;
    }
}
