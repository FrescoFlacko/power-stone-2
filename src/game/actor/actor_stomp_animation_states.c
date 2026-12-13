/* @unit 0c09b250-0c09b3dc @fill 00 -extra=a=400 */
#include "ps2_actor.h"

typedef GamePlayer Actor;

typedef struct {
    unsigned int state : 32;
} StompState;

extern int anim_channels_update_playback(Actor *);
extern void actor_return_to_neutral(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern int actor_snap_floor_height_ahead(Actor *);
extern void actor_integrate_fall_height(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern void actor_set_action(Actor *, int, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);

void actor_stomp_clear_state_unless_mode26(Actor *actor)
{
    StompState *state = (StompState *)((char *)actor + 0x38f8);
    if (actor->action != 26)
        state->state = 0;
}

void actor_stomp_start_anim0(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 0, actor->player, 1, 0);
}

void actor_stomp_start_anim1(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 1, actor->player, 1, 1);
}

void actor_stomp_start_anim2(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 2, actor->player, 1, 2);
}

void actor_stomp_start_anim3(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 3, actor->player, 1, 3);
}

void actor_stomp_start_anim8(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 8, actor->player, 1, 8);
}

void actor_stomp_air_landing_tick(Actor *actor)
{
    if ((unsigned char)anim_channels_update_playback(actor)) {
        actor_return_to_neutral(actor);
        return;
    }
    {
        int landing;
        anim_apply_root_motion_delta(actor);
        actor_snap_floor_height_ahead(actor);
        actor_integrate_fall_height(actor);
        if ((landing = actor_landing_check(actor, 0, 0)) != 0) {
            if (landing != 1)
                actor_set_action(actor, 6, 0);
        }
    }
}

void actor_stomp_start_anim9(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 9, actor->player, 1, 9);
}
