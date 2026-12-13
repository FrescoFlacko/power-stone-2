/* @unit 0c0a879c-0c0a8a7c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char phase;
    char pad16[6];
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x377c - 0x120];
    char *link;
    char pad3780[0x380c - 0x3780];
    Vec3 anchor;
} Actor;
extern int anim_channels_update_playback(Actor *);
extern int collision_body_rising(char *);
extern float math_signed_sqrt(float);
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void camera_all_slots_apply_shake(int);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern int game_scene_0c241c20[];
extern void anim_apply_root_motion_delta(Actor *);
extern void actor_return_to_neutral(Actor *);
extern void actor_scale_part_in_model_window(Actor *, int, float, float, float);

void actor_start_launch_fall(Actor *p)
{
    actor_scale_part_in_model_window(p, 14, 10.0f, 12.0f, 1.399999976158142f);
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_tick_launch_fall(Actor *p)
{
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if ((unsigned char)anim_channels_update_playback(p) || --p->timer == 0) {
        p->velocity.y = -20.0f;
        p->acceleration.y = -2.0f;
        p->phase++;
    }
}

void actor_launch_drift_land_tick(Actor *p)
{
    int hit;

    anim_channels_update_playback(p);
    if (!*p->link) {
        if (collision_body_rising(p->link) && p->position.y > p->anchor.y &&
            math_signed_sqrt((p->position.x - p->anchor.x) * (p->position.x - p->anchor.x) +
                             (p->position.z - p->anchor.z) * (p->position.z - p->anchor.z)) <
                200.0f) {
            p->position.x += (p->anchor.x - p->position.x) / 6.0f;
            p->position.z += (p->anchor.z - p->position.z) / 6.0f;
        }
    }
    if ((hit = actor_landing_check(p, 0, 0)) != 0) {
        if (hit == 2) {
            actor_set_action(p, 6, 0);
            return;
        }
        actor_set_animation_pair(p, p->player, 2, 4, p->player, 2, 4);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
        p->timer = 28;
        camera_all_slots_apply_shake(game_scene_0c241c20[0]);
        actor_spawn_heavy_landing_effect(p);
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_launch_land_recover_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer <= 0) {
        p->phase++;
        actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
    }
}

void actor_launch_land_finish(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_launch_fall_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_tick_launch_fall(p);
        break;
    case 1:
        actor_launch_drift_land_tick(p);
        break;
    case 2:
        actor_launch_land_recover_tick(p);
        break;
    case 3:
        actor_launch_land_finish(p);
        break;
    }
}
