/* @unit 0c078c48-0c078ea4 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"


typedef struct {
    char before_sequence[0x16];
    signed char sequence;
    char before_timer[5];
    short timer;
    char before_position[10];
    Vec3 position;
    int pitch, heading;
    char before_velocity[16];
    Vec3 velocity, acceleration;
    char before_parts[0x118 - 0x64];
    ModelBlend *parts[2];
    char before_variant[0x135 - 0x120];
    signed char variant;
    char before_landing_mode[0x372c - 0x136];
    signed char landing_mode;
} Actor;

extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern int anim_channels_update_playback(Actor *);
extern int actor_launch_check_landing(Actor *);
extern void camera_slot_start_shake(int, int, int, int, int, int);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void actor_clear_valid_unless_subtype32(Actor *);
extern void actor_landing_enter_snap(Actor *);
extern void actor_set_action(Actor *, int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void effect_spawn_pop_shrink(Vec3 *, int);

#define RESET_PART_SCALE(actor)                                                                \
    do {                                                                                       \
        (actor)->parts[0]->blend9c = (actor)->parts[0]->blenda0 = (actor)->parts[1]->blend9c = \
            (actor)->parts[1]->blenda0 = 1.0f;                                                 \
        (actor)->parts[0]->blend94 = (actor)->parts[1]->blend94 = (actor)->parts[0]->blend98 = \
            (actor)->parts[1]->blend98 = 1.0f;                                                 \
    } while (0)

void actor_delayed_leap_begin(Actor *actor)
{
    actor_set_animation_pair(actor, -1, 4, 81, -1, 4, 81);
    RESET_PART_SCALE(actor);
    actor->velocity.x = actor->velocity.z = actor->velocity.y = actor->acceleration.x =
        actor->acceleration.z = actor->acceleration.y = 0.0f;
    actor->timer = 75;
    actor->sequence++;
}

void actor_delayed_leap_wait(Actor *actor)
{
    anim_channels_update_playback(actor);
    if (--actor->timer == 0) {
        actor->acceleration.y = -2.5f;
        actor->sequence++;
    }
}

void actor_delayed_leap_launch(Actor *actor)
{
    anim_channels_update_playback(actor);
    switch (actor_launch_check_landing(actor)) {
    case 1:
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor->velocity.y = 16.0f;
        actor->acceleration.y = -2.0f;
        actor->landing_mode = 0;
        actor_set_animation_pair(actor, -1, 4, 66, -1, 4, 66);
        RESET_PART_SCALE(actor);
        actor_spawn_heavy_landing_effect(actor);
        actor_clear_valid_unless_subtype32(actor);
        if (actor->variant != 2) {
            effect_spawn_pop_shrink(&actor->position, actor->heading);
        }
        actor->sequence++;
        return;
    case 2:
        actor_landing_enter_snap(actor);
        return;
    default:
        vector3_add_in_place(&actor->position, &actor->velocity);
        vector3_add_in_place(&actor->velocity, &actor->acceleration);
        return;
    }
}

void actor_delayed_leap_land(Actor *actor)
{
    if (actor_launch_check_landing(actor)) {
        camera_slot_start_shake(3, 1, 20, 10, 20, 0);
        actor_set_action(actor, 14, actor->landing_mode);
        return;
    }
    vector3_add_in_place(&actor->position, &actor->velocity);
    vector3_add_in_place(&actor->velocity, &actor->acceleration);
    anim_channels_update_playback(actor);
}

void actor_delayed_leap_dispatch(Actor *actor)
{
    switch (actor->sequence) {
    case 0:
        actor_delayed_leap_begin(actor);
        return;
    case 1:
        actor_delayed_leap_wait(actor);
        return;
    case 2:
        actor_delayed_leap_launch(actor);
        return;
    case 3:
        actor_delayed_leap_land(actor);
        return;
    }
}
