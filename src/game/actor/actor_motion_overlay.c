/* @unit 0c06cae4-0c06cba8 @fill 00 */
#include "ps2_types.h"

/* Fighter view: +0x3732 is GamePlayer.move; the +0x3735 counter has no ps2_actor.h member. */
typedef struct ActorMotion {
    char pad0;
    signed char slot;
    signed char kind;
    signed char pad3[0x372f];
    signed char mode;
    char pad3733[2];
    signed char timer;
} ActorMotion;

extern int actor_update_animation_flags(ActorMotion *actor);
extern unsigned int game_frame_counter;
extern void effect_spawn_player_model_overlay(int slot, int kind);
extern void actor_air_combo_fall_dispatch(ActorMotion *actor);
extern void actor_dive_drop_dispatch(ActorMotion *actor);
extern int actor_frame_event_motion_dispatch(ActorMotion *actor);
extern int (*const actor_motion_overlay_handlers[])(ActorMotion *actor);

void actor_motion_overlay_dispatch(ActorMotion *actor)
{
    if (actor_update_animation_flags(actor) == 0) {
        switch (actor->mode) {
        case 5:
        case 1:
        case 7:
        case 8:
        case 9:
        case 12:
        case 13:
        case 6:
            if (game_frame_counter % 12u == 0)
                effect_spawn_player_model_overlay(actor->slot, 0);
        }
        actor->timer = actor->timer + 1;
        switch (actor->mode) {
        case 10:
            actor_air_combo_fall_dispatch(actor);
            return;
            break;
        case 11:
            actor_dive_drop_dispatch(actor);
            return;
            break;
        case 15:
            actor_frame_event_motion_dispatch(actor);
            return;
            break;
        default:
            actor_motion_overlay_handlers[actor->kind](actor);
        }
    }
}
