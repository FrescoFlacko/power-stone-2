/* @unit 0c0a74b0-0c0a7b08 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Tumble and launch actions: the idle notify, the brake into the animation-14 launch, the tumble roll,
   its landing and skid, the launch start (animation 22), the launch glide with side dust, and the
   dispatcher on the state byte +21 (launch set when +0x371c is set). */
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
    char pad288[17];
    signed char hit;
    char pad306[3];
    signed char b135;
    char pad310[0x446 - 310];
    signed char turn_flag, move_flag;
    char pad448[0x371c - 0x448];
    signed char launch;
    char pad371d[0x372c - 0x371d];
    signed char b372c;
    char pad372d[0x3747 - 0x372d];
    signed char action;
};
extern char actor_target_search_table[];
extern float actor_hop_brake_launch_speed[];
#define LAUNCH_SPEED actor_hop_brake_launch_speed[0]
extern int actor_hop_brake_launch_frames[];
#define LAUNCH_FRAMES actor_hop_brake_launch_frames[0]
extern unsigned int game_frame_counter;
extern unsigned char anim_channels_update_playback(Actor *);
extern void player_sfx_play_footstep_variant(int, int);
extern void player_env_cue_play_bank2(int, int, int);
extern void actor_integrate_fall_height(Actor *);
extern void actor_push_along_heading(Actor *, float, signed char);
extern int actor_select_nearest_target(Actor *, char *);
extern int actor_heading_to_goal_point(Actor *);
extern int actor_snap_floor_height_ahead(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern void actor_return_to_neutral(Actor *);
extern void actor_set_mirrored_anim_pair(Actor *, int, int, int);
extern void smoke_puff_spawn_colored_single(int, Vec3 *);
extern void smoke_puff_spawn_quad_burst(int, Vec3 *, int);
extern void smoke_puff_spawn_player_ring(int, Vec3 *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

void actor_play_idle_anim_notify(Actor *p)
{
    actor_set_mirrored_anim_pair(p, -1, 2, 3);
    player_sfx_play_footstep_variant(p->player, 1);
}

void actor_hop_brake_launch_anim14(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        p->subphase++;
        actor_set_mirrored_anim_pair(p, p->player, 2, 14);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120);
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 30.0f, 30);
        p->velocity.y = 0.0f;
        p->acceleration.y = 0.0f;
        p->action = 4;
    }
}

void actor_tumble_roll_tick(Actor *p)
{
    int frame;
    if (!(game_frame_counter & 1))
        smoke_puff_spawn_colored_single(p->player, &p->position);
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    frame = (int)p->models[0]->frame;
    if (frame <= 23) {
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
    }
    switch (frame) {
    case 6:
    case 12:
    case 20:
        player_env_cue_play_bank2(p->player, p->b135, 0);
        break;
    case 9:
    case 16:
        player_env_cue_play_bank2(p->player, p->b135, 1);
        break;
    case 26:
        smoke_puff_spawn_player_ring(p->player, &p->position);
        break;
    }
    if (anim_channels_update_playback(p)) {
        if (actor_landing_check(p, 0, 0)) {
            p->subphase++;
            actor_set_mirrored_anim_pair(p, p->player, 2, 16);
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
            p->velocity.x *= 0.5f;
            p->velocity.z *= 0.5f;
        } else {
            actor_set_mirrored_anim_pair(p, p->player, 2, 15);
            p->subphase = 3;
            p->timer = 120;
            p->w30 = 20;
            p->acceleration.x = -(p->velocity.x / 20.0f);
            p->acceleration.z = -(p->velocity.z / 20.0f);
            p->velocity.y = -3.5f;
            p->acceleration.y = -2.0f;
            p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
                p->models[1]->blenda0 = 1.0f;
            p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
                p->models[1]->blend98 = 1.0f;
        }
    }
}

void actor_tumble_roll_land_tick(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_tumble_skid_tick(Actor *p)
{
    if (actor_landing_check(p, 0, 0) || --p->timer == 0) {
        p->subphase = 2;
        actor_set_mirrored_anim_pair(p, p->player, 2, 16);
        p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
        p->velocity.x = math_sin_angle16(p->heading) * 5.0f;
        p->velocity.y = 0.0f;
        p->velocity.z = math_cos_angle16(p->heading) * 5.0f;
    } else {
        if (p->w30)
            p->w30--;
        else
            p->velocity.x = p->velocity.z = p->acceleration.x = p->acceleration.z = 0.0f;
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        anim_channels_update_playback(p);
    }
}

void actor_launch_ready_tick(Actor *p)
{
    if (!anim_channels_update_playback(p))
        return;
    p->subphase++;
    actor_set_mirrored_anim_pair(p, p->player, 2, 22);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_select_nearest_target(p, actor_target_search_table + p->kind * 120);
    p->heading = actor_heading_to_goal_point(p);
    p->velocity.x = math_sin_angle16(p->heading) * LAUNCH_SPEED;
    p->velocity.y = 0.0f;
    p->velocity.z = math_cos_angle16(p->heading) * LAUNCH_SPEED;
    p->acceleration.x =
        -(math_sin_angle16(p->heading) * LAUNCH_SPEED) / (-(float)LAUNCH_FRAMES + 47.0f);
    p->acceleration.y = 0.0f;
    p->acceleration.z =
        -(math_cos_angle16(p->heading) * LAUNCH_SPEED) / (47.0f - (float)LAUNCH_FRAMES);
}

/* Launch glide: every fourth frame drop dust 40 units to each side of the heading; glide (decelerating
   once the animation passes the launch frames) until frame 47, end the action at the animation end. */
void actor_launch_glide_tick(Actor *p)
{
    Vec3 pos;
    int frame;
    if (!(game_frame_counter & 3)) {
        pos = p->position;
        pos.x += math_sin_angle16(p->heading + 0x4000) * 40.0f;
        pos.z += math_cos_angle16(p->heading + 0x4000) * 40.0f;
        smoke_puff_spawn_quad_burst(p->player, &pos, 2);
        pos = p->position;
        pos.x += math_sin_angle16(p->heading - 0x4000) * 40.0f;
        pos.z += math_cos_angle16(p->heading - 0x4000) * 40.0f;
        smoke_puff_spawn_quad_burst(p->player, &pos, 2);
    }
    actor_snap_floor_height_ahead(p);
    actor_integrate_fall_height(p);
    frame = (int)p->models[0]->frame;
    if (frame <= 47) {
        if (frame < LAUNCH_FRAMES) {
            vector3_add_in_place(&p->position, &p->velocity);
        } else {
            vector3_add_in_place(&p->position, &p->velocity);
            vector3_add_in_place(&p->velocity, &p->acceleration);
        }
    }
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_tumble_launch_dispatch(Actor *p)
{
    if (p->launch) {
        switch (p->subphase) {
        case 0:
            actor_launch_ready_tick(p);
            break;
        case 1:
            actor_launch_glide_tick(p);
            break;
        }
    } else {
        switch (p->subphase) {
        case 0:
            actor_hop_brake_launch_anim14(p);
            break;
        case 1:
            actor_tumble_roll_tick(p);
            break;
        case 2:
            actor_tumble_roll_land_tick(p);
            break;
        case 3:
            actor_tumble_skid_tick(p);
            break;
        }
    }
}
