/* @unit 0c0777ac-0c0778d4 @fill 00 */
#include "ps2_types.h"

/* Fighter view: delay (+0x1e) is volatile and +0x3744 has no ps2_actor.h member. */
typedef struct {
    char pad0[22];
    signed char state;
    char pad17[5];
    short timer;
    volatile short delay;
    char pad20[12];
    float y;
    char pad30[8];
    int angle;
    char pad3c[20];
    float vy;
    char pad54[268];
    float strength;
    char pad164[13792];
    signed char recovery;
    char pad3745[263];
    int acceleration;
    union {
        int word;
        short low;
    } speed;
} Object;
extern unsigned int game_frame_counter;
void actor_set_animation_pair(Object *, int, int, int, int, int, int);
int anim_channels_update_playback(Object *);
int actor_tick_press_counter(Object *, signed char *);
void actor_set_action(Object *, int, int);
void actor_spin_drop_stun_states(Object *p)
{
    switch (p->state) {
    case 0:
        if (p->strength)
            actor_set_animation_pair(p, -1, 0, 9, -1, 0, 9);
        else
            actor_set_animation_pair(p, -1, 0, 11, -1, 0, 11);
        p->speed.word = 2730;
        p->acceleration = -18;
        if (game_frame_counter & 1) {
            p->speed.word = -p->speed.word;
            p->acceleration = -p->acceleration;
        }
        p->y = 1000.0f;
        p->recovery = 20;
        p->vy = -3.5f;
        p->timer = 74;
        p->delay = 22;
        p->state++;
        break;
    case 1:
        if (p->delay == 0)
            p->y += p->vy;
        else
            p->delay--;
        anim_channels_update_playback(p);
        p->angle = (unsigned short)(p->angle + p->speed.low);
        p->speed.word += p->acceleration;
        if (--p->timer == 0 || !actor_tick_press_counter(p, &p->recovery))
            actor_set_action(p, 16, 6);
        break;
    }
}
