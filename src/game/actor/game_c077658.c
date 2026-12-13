/* @unit 0c077658-0c0777ac @fill 00 */
#include "ps2_math.h"
typedef struct Object {
    char pad0[22];
    signed char state;
    char pad23[5];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[4];
    int angle;
    char pad60[16];
    Vec3 velocity;
    Vec3 acceleration;
    char pad100[14048];
    signed char recovery;
    char pad14149[5];
    signed char frames;
    char pad14155[41];
    struct Object *target;
    char pad14200[182];
    short phase;
    char pad14384[28];
    int turn_accel;
    union {
        int word;
        short low;
    } speed;
} Object;
extern int vec_heading_toward(void *, void *);
extern void actor_play_knockdown_pose_primary(void *);
extern int actor_play_cycled_sound(void *);
extern int anim_channels_update_playback(void *);
extern int actor_tick_press_counter(void *, void *);
extern void actor_set_action(void *, int, int);

void actor_spin_float_stun_states(Object *p)
{
    int angle;
    switch (p->state) {
    case 0:
        angle = (unsigned short)(vec_heading_toward(&p->target->position, &p->position) -
                                 p->target->angle);
        p->speed.word = 2730;
        p->turn_accel = -38;
        if (angle & 0x8000) {
            p->speed.word = -p->speed.word;
            p->turn_accel = -p->turn_accel;
        }
        actor_play_knockdown_pose_primary(p);
        actor_play_cycled_sound(p);
        p->position.y = 1000.0f;
        p->phase = 0;
        p->frames = 60;
        p->recovery = 3;
        p->velocity.y = 2.0f;
        p->acceleration.y = -0.11f;
        p->timer = 70;
        p->state++;
        break;
    case 1:
        p->position.y += p->velocity.y;
        if (p->position.y < 1000.0f && p->acceleration.y < 0.0f)
            p->acceleration.y *= -1.0f;
        p->velocity.y += p->acceleration.y;
        anim_channels_update_playback(p);
        p->angle = (unsigned short)(p->angle + p->speed.low);
        p->speed.word += p->turn_accel;
        if (--p->timer == 0 || !actor_tick_press_counter(p, &p->recovery))
            actor_set_action(p, 16, 5);
        break;
    }
}
