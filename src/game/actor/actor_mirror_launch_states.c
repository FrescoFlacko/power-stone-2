/* @unit 0c0ab248-0c0ab4b4 @fill 00 */
#include "ps2_object.h"
#include "ps2_math.h"

int anim_channels_update_playback(ObjectHead *);
void anim_apply_root_motion_delta(ObjectHead *);
void player_sfx_play_footstep_variant(int, int);
void actor_set_animation_pair(ObjectHead *, int, int, int, int, int, int);
void actor_set_action(ObjectHead *, int, int);
void actor_return_to_neutral(ObjectHead *);
extern void _builtin_ld_ext(float (*)[4]);
extern void _builtin_st_ext(float (*)[4]);
void actor_mirror_group_one_anim_two(ObjectHead *a4);
void actor_mirror_group_one_anim_three(ObjectHead *a4);
void vector3_add_in_place(float *, float *);
void actor_mirror_group_one_anim_one(ObjectHead *a4);
float math_cos_angle16(int);
float math_sin_angle16(int);
void actor_mirror_launch_damp(ObjectHead *a4);
int actor_landing_check(ObjectHead *, int, int);
void actor_mirror_hop_tick(ObjectHead *a4);
void actor_mirror_launch_start(ObjectHead *a4);
void actor_mirror_hop_start(ObjectHead *a4);
void actor_mirror_group_two_anim_seven(ObjectHead *a4);
void actor_mirror_group_one_anim_zero(ObjectHead *a4);
void actor_mirror_group_one_anim_zero(ObjectHead *a4)
{

    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x0, ((a4->player)), 0x1, 0x0));
    return;
}

void actor_mirror_group_one_anim_one(ObjectHead *a4)
{

    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x1, ((a4->player)), 0x1, 0x1));
    return;
}

void actor_mirror_group_one_anim_two(ObjectHead *a4)
{

    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x2, ((a4->player)), 0x1, 0x2));
    return;
}

void actor_mirror_group_one_anim_three(ObjectHead *a4)
{

    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x3, ((a4->player)), 0x1, 0x3));
    return;
}

void actor_mirror_launch_start(ObjectHead *a4)
{
    float u1;

    u1 = 10.0f;
    a4->velocity.x = ((math_cos_angle16(((-(a4->rotation.y)) + 0x14000))) * u1);
    a4->velocity.z = ((math_sin_angle16(((-(a4->rotation.y)) + 0x14000))) * u1);
    (actor_set_animation_pair(a4, (a4->player), 0x1, 0x9, ((a4->player)), 0x1, 0x9));
    return;
}

void actor_mirror_launch_damp(ObjectHead *a4)
{
    float divisor;
    a4->position.x += a4->velocity.x;
    a4->position.z += a4->velocity.z;
    divisor = 20.0f;
    a4->velocity.x -= a4->velocity.x / divisor;
    a4->velocity.z -= a4->velocity.z / divisor;
    if ((unsigned char)anim_channels_update_playback(a4)) {
        actor_return_to_neutral(a4);
        return;
    }
    anim_apply_root_motion_delta(a4);
}

void actor_mirror_hop_start(ObjectHead *a4)
{

    actor_set_animation_pair(a4, (a4->player), 0x1, 0xA, ((a4->player)), 0x1, 0xA);
    a4->velocity.y = (5.0f);
    a4->acceleration.y = (-0.4000000059604645f);
    return;
}

void actor_mirror_hop_tick(ObjectHead *a4)
{
    if (!(a4->velocity.y > 0.0f)) {
        if (actor_landing_check(a4, 0, 0)) {
            actor_set_action(a4, 6, 0);
            return;
        }
    }
    vector3_add_in_place(&a4->position.x, &a4->velocity.x);
    vector3_add_in_place(&a4->velocity.x, &a4->acceleration.x);
    if ((unsigned char)anim_channels_update_playback(a4))
        actor_return_to_neutral(a4);
}

void actor_mirror_group_two_anim_seven(ObjectHead *a4)
{

    actor_set_animation_pair(a4, (a4->player), 0x2, 0x7, ((a4->player)), 0x2, 0x7);
    player_sfx_play_footstep_variant((a4->player), 0x1);
    return;
}
