/* @unit 0c06e974-0c06ea60 @fill 00 */
#include "ps2_math.h"
extern int anim_channels_update_playback(void *);
extern int vector3_add_in_place(void *, void *);
extern void audio_play_alternating_bank_sound(int, void *);

typedef Vec3 Vec;
typedef struct {
    char pad[21];
    signed char state;
    char pad22[12];
    short timer;
    char pad36[4];
    Vec position;
    char pad52[24];
    Vec prior;
    Vec delta;
} Object;

int actor_anim_footstep_sound_tick(Object *p)
{
    anim_channels_update_playback((char *)p);
    switch (p->timer) {
    case 0:
        p->timer = 36;
        audio_play_alternating_bank_sound(2, &p->position);
        break;
    case 18:
        audio_play_alternating_bank_sound(3, &p->position);
        break;
    }
    --p->timer;
    return 34;
}
int actor_anim_integrate_motion_tick(Object *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->prior);
    return vector3_add_in_place(&p->prior, &p->delta);
}
void actor_motion_state0_integrate(Object *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->prior);
    vector3_add_in_place(&p->prior, &p->delta);
}
int actor_motion_state1_anim_only(Object *p)
{
    return anim_channels_update_playback(p);
}
int actor_motion_state2_integrate(Object *p)
{
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->prior);
    return vector3_add_in_place(&p->prior, &p->delta);
}
void actor_motion_state_dispatch(Object *p)
{
    switch (p->state) {
    case 0:
        actor_motion_state0_integrate(p);
        break;
    case 1:
        actor_motion_state1_anim_only(p);
        break;
    case 2:
        actor_motion_state2_integrate(p);
        break;
    }
}
