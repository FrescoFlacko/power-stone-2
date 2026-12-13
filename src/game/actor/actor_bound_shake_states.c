/* @unit 0c078ff4-0c079244 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef struct Actor Actor;
struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char subphase, phase, b23;
    char pad24[4];
    short timer;
    char pad30[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad64[12];
    Vec3 velocity, acceleration;
    char pad100[0x130 - 0x64];
    signed char b130;
    char pad131[0x42c - 0x131];
    unsigned short w42c;
    char pad42e[0x373f - 0x42e];
    signed char b373f;
    char pad3740[0x3744 - 0x3740];
    signed char b3744[4];
    char pad3748[0x3790 - 0x3748];
    float anchor[2];
    char pad3798[0x382a - 0x3798];
    short w382a;
};
typedef struct {
    int angle;
    char pad[0x2f4];
} StickEntry;
extern StickEntry player_camera_headings[];
extern GamePlayer player_table[];
#define player_table ((char *)player_table) /* this unit's view */
extern unsigned char anim_channels_update_playback(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern float math_signed_sqrt(float);
extern void player_voice_play(Actor *, int);
extern int actor_launch_check_landing(Actor *);
extern void actor_landing_enter_snap(Actor *);
extern void actor_hit_compute_launch_velocity(Actor *);
extern void player_hit_reenter_command_state(void *, int);
extern int actor_tick_press_counter(Actor *, signed char *);
extern void actor_return_to_neutral(Actor *);

void actor_bound_shake_init(Actor *p)
{
    actor_hit_compute_launch_velocity(p);
    p->b3744[2] = 22;
    p->timer = 120;
    player_voice_play(p, 63);
    p->phase++;
}

void actor_bound_shake_settle(Actor *p)
{
    switch (actor_launch_check_landing(p)) {
    case 1:
        p->anchor[0] = p->position.x;
        p->anchor[1] = p->position.z;
        p->w382a = 180;
        p->phase++;
        return;
    case 2:
        actor_landing_enter_snap(p);
        return;
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_bound_shake_tick(Actor *p)
{
    float speed;
    if (math_signed_sqrt((p->position.x - p->anchor[0]) * (p->position.x - p->anchor[0]) +
                         (p->position.z - p->anchor[1]) * (p->position.z - p->anchor[1])) > 10.0f) {
        p->anchor[0] = p->position.x;
        p->anchor[1] = p->position.z;
    }
    if (p->w42c & 0x3c00)
        speed = 4.0f;
    else
        speed = 2.0f;
    if (p->timer & 2)
        speed *= -1.0f;
    p->position.x =
        p->anchor[0] + math_sin_angle16(player_camera_headings[p->player].angle + 0x4000) * speed;
    p->position.z =
        p->anchor[1] + math_cos_angle16(player_camera_headings[p->player].angle + 0x4000) * speed;
    if (--p->timer <= 0)
        player_hit_reenter_command_state(player_table + p->b373f * 0x3938, p->player);
}

void actor_bound_shake_dispatch(Actor *p)
{
    if (p->phase > 0 && p->b130)
        return;
    if (p->phase == 2 && !actor_tick_press_counter(p, &p->b3744[2])) {
        p->w382a = 0;
        actor_return_to_neutral(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_bound_shake_init(p);
        break;
    case 1:
        actor_bound_shake_settle(p);
        break;
    case 2:
        actor_bound_shake_tick(p);
        break;
    }
}
