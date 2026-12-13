/* @unit 0c06dc74-0c06dcfc @fill 00 */
#include "ps2_actor.h"

extern int anim_channels_update_playback(int);
extern int vector3_add_in_place(int, int);
extern void actor_play_slot_animation(int, int);

/* f3756 is set when the motion finishes (state 4). */
void actor_update_phase_vectors(int actor)
{
    GamePlayer *p = (GamePlayer *)actor;
    switch (p->subphase) {
    case 0:
    case 1:
        anim_channels_update_playback((int)p);
        break;
    case 2:
        anim_channels_update_playback((int)p);
        vector3_add_in_place((int)&p->position, (int)&p->velocity);
        vector3_add_in_place((int)&p->velocity, (int)&p->acceleration);
        break;
    case 3: {
        if ((unsigned char)anim_channels_update_playback((int)p) != 0) {
            actor_play_slot_animation((int)p, 0);
            p->subphase = 0;
        }
        break;
    }
    case 4:
        p->f3756 = 1;
        break;
    }
}
