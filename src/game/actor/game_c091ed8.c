/* @unit 0c091ed8-0c09209c @fill 00 */
#include "ps2_math.h"
typedef struct {
    signed char pad0, kind;
    char pad2[38];
    Vec3 pos;
    int pad52, angle;
    char pad60[16];
    Vec3 vel;
} Object;
int actor_set_animation_pair(Object *, int, int, int, int, int, int);
float math_cos_angle16(int);
float math_sin_angle16(int);
int anim_channels_update_playback(Object *);
int actor_return_to_neutral(Object *);
int anim_apply_root_motion_delta(Object *);
int player_sfx_play_footstep_variant(int, int);

int actor_hop_default_anim4_start(Object *a4)
{
    return (actor_set_animation_pair(a4, a4->kind, 0x1, 0x4, a4->kind, 0x1, 0x4));
}

int actor_hop_default_anim5_start(Object *a4)
{
    return (actor_set_animation_pair(a4, a4->kind, 0x1, 0x5, a4->kind, 0x1, 0x5));
}

int actor_hop_default_anim6_start(Object *a4)
{
    return (actor_set_animation_pair(a4, a4->kind, 0x1, 0x6, a4->kind, 0x1, 0x6));
}

int actor_hop_default_anim7_start(Object *a4)
{
    return (actor_set_animation_pair(a4, a4->kind, 0x1, 0x7, a4->kind, 0x1, 0x7));
}

int actor_hop_lunge_start(Object *a4)
{
    float u1;

    u1 = 10.0f;
    a4->vel.x = ((math_cos_angle16(((-a4->angle) + 0x14000))) * u1);
    a4->vel.z = ((math_sin_angle16(((-a4->angle) + 0x14000))) * u1);
    return (actor_set_animation_pair(a4, a4->kind, 0x1, 0x21, a4->kind, 0x1, 0x21));
}

int actor_hop_lunge_tick(Object *p)
{
    p->pos.x += p->vel.x;
    p->pos.z += p->vel.z;
    p->vel.x -= p->vel.x / 20.0f;
    p->vel.z -= p->vel.z / 20.0f;
    if ((unsigned char)anim_channels_update_playback(p) != 0)
        return actor_return_to_neutral(p);
    return anim_apply_root_motion_delta(p);
}

int actor_hop_anim15_footstep_start(Object *p)
{
    actor_set_animation_pair(p, p->kind, 2, 15, p->kind, 2, 15);
    anim_channels_update_playback(p);
    return player_sfx_play_footstep_variant(p->kind, 1);
}
