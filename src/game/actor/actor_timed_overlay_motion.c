/* @unit 0c06db1c-0c06dc74 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Actor {
    char tag;
    signed char player;
    char pad2[18];
    signed char state, phase;
    char pad22[6];
    short timer, frame;
    char pad32[8];
    Vec3 position;
    int angles[3];
    Vec3 scale, velocity, acceleration;
    char pad100[180];
    Model *model;
    char pad284[14224 - 284];
    float speed;
    char pad14228[14412 - 14228];
    short angle_offset;
    char pad14414[2];
    unsigned int direction;
} Actor;
extern int anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *), actor_return_to_neutral(Actor *);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern void effect_spawn_player_model_overlay(signed char, signed char);
extern int actor_heading_to_target(Actor *);
extern float math_sin_angle16(int), math_cos_angle16(int);
void actor_overlay_velocity_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (--p->timer > 0) {
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
    } else {
        p->velocity.x = p->velocity.z = p->velocity.y = p->acceleration.x = p->acceleration.z =
            p->acceleration.y = 0.0f;
        actor_return_to_neutral(p);
    }
    if (p->model->frame == 1.0f)
        effect_spawn_player_model_overlay(p->player, 0);
}
void actor_overlay_heading_tick(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->timer-- != 0) {
        p->angles[1] = actor_heading_to_target(p);
        p->direction = (unsigned short)(p->angles[1] + p->angle_offset);
        p->position.x += math_sin_angle16(p->direction) * p->speed;
        p->position.z += math_cos_angle16(p->direction) * p->speed;
    } else {
        actor_return_to_neutral(p);
        return;
    }
    if (p->model->frame == 1.0f)
        effect_spawn_player_model_overlay(p->player, 0);
}
void actor_overlay_motion_dispatch(Actor *p)
{
    *((signed char *)p + 14154) = 2;
    switch (p->phase) {
    case 0:
        actor_overlay_velocity_tick(p);
        break;
    case 1:
        actor_overlay_heading_tick(p);
        break;
    }
}
