/* @unit 0c0956ac-0c095a1c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
/* Track a target: halt into animation 3, drop with animation 4, drift toward a lower target until landing into
   animation 6, fall into animation 5, then finish; actor_track_anim15_start starts animation 15. */
typedef ModelBlend Model;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[19];
    signed char phase;
    char pad17[17];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char hit;
    char pad132[0x3760 - 0x132];
    struct Actor *target;
    char pad3764[0x3780 - 0x3764];
    float range;
} Actor;
extern unsigned char anim_channels_update_playback(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern int collision_body_rising(Actor *);
extern int actor_find_tagged_opponent_b(Actor *);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);

extern void actor_return_to_neutral(Actor *);
extern void player_sfx_play_footstep_variant(int, int);

void actor_track_anim3_halt(Actor *p)
{
    actor_set_animation_pair(p, p->player, 2, 3, p->player, 2, 3);
    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    p->acceleration.z = 0.0f;
    p->acceleration.x = 0.0f;
    p->velocity.z = 0.0f;
    p->velocity.x = 0.0f;
    p->velocity.y = 0.0f;
    p->acceleration.y = 0.0f;
}

void actor_track_anim4_drop_begin(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 2, 4, p->player, 2, 4);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->velocity.y = -10.0f;
        p->acceleration.y = -1.0f;
        p->hit = 0;
        p->phase++;
    }
}

void actor_track_land_anim6(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (collision_body_rising(p->target) && p->position.y > p->target->position.y &&
        p->range < 200.0f) {
        p->position.x += (p->target->position.x - p->position.x) / 6.0f;
        p->position.z += (p->target->position.z - p->position.z) / 6.0f;
    }
    if (p->hit) {
        p->hit = 0;
        if (actor_find_tagged_opponent_b(p)) {
            p->phase++;
            return;
        }
    }
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 6, p->player, 2, 6);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase = 3;
    }
}

void actor_track_fall_anim5(Actor *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (actor_landing_check(p, 0, 0)) {
        actor_set_animation_pair(p, p->player, 2, 5, p->player, 2, 5);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
    }
}

void actor_track_finish_on_anim_end(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_track_phase_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_track_anim4_drop_begin(p);
        break;
    case 1:
        actor_track_land_anim6(p);
        break;
    case 2:
        actor_track_fall_anim5(p);
        break;
    case 3:
        actor_track_finish_on_anim_end(p);
        break;
    }
}

void actor_track_anim15_start(Actor *p)
{
    actor_set_animation_pair(p, p->player, 2, 15, p->player, 2, 15);
    player_sfx_play_footstep_variant(p->player, 1);
}
