/* @unit 0c038980-0c0389dc @fill 00 -extra=a=400 */
#include "ps2_actor.h"

extern int actor_timeline_cycle_index;
extern int actor_cycled_voice_ids[];
extern int actor_cycled_voice_ids_alt[];
extern int player_voice_play(GamePlayer *, int);
int actor_play_cycled_sound(GamePlayer *p)
{
    int *cycle;
    int index;
    if (p->health > 0.0f) {
        cycle = &actor_timeline_cycle_index;
        *cycle = *cycle + 1;
        *cycle = *cycle & 3;
        index = *cycle;
        if ((10 == p->kind) && p->form)
            return player_voice_play(p, (actor_cycled_voice_ids_alt)[index & 1]);
        else
            return player_voice_play(p, (actor_cycled_voice_ids)[index]);
    }
}
