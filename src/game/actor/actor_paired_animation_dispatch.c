/* @unit 0c0a105c-0c0a12dc @fill 00 -extra=a=400 */
#include "ps2_math.h"
typedef struct CanonModel CanonModel;
struct CanonModel {
    unsigned char _l3p0[0x90];
    Vec3 velocity; /* +0x90 */
    Vec3 acc; /* +0x9C */
};

typedef struct {
    unsigned char prefix;
    signed char player;
    unsigned char pad02[0x1a];
    unsigned short timer;
    unsigned short remaining;
    unsigned short flags;
    unsigned char pad22[0x16];
    int direction;
    unsigned char pad3c[0x10];
    Vec3 velocity;
    Vec3 acceleration;
    unsigned char pad64[0xb4];
    CanonModel *models[2];
    unsigned char pad120[0x3612];
    signed char move;
    signed char kind_3733;
} Actor;

extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);

void actor_start_paired_animation_four(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 4, actor->player, 1, 4);
}

void actor_start_paired_animation_two(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 2, actor->player, 1, 2);
}

void actor_start_paired_animation_five(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 5, actor->player, 1, 5);
}

void actor_start_animation_reset_timers(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 3, actor->player, 1, 3);
    {
        unsigned short zero = 0;
        actor->timer = zero;
        actor->remaining = zero;
        actor->flags = zero;
    }
}

void actor_start_animation_arm_timer(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 6, actor->player, 1, 6);
    actor->timer = 1;
    actor->remaining = 0;
    actor->flags = 0;
}

void actor_start_animation_set_velocity(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 1, 10, actor->player, 1, 10);
    actor->velocity.x = math_sin_angle16(actor->direction) * 15.0f;
    actor->velocity.y = -10.0f;
    actor->velocity.z = math_cos_angle16(actor->direction) * 15.0f;
    actor->acceleration.x = 0.0f;
    actor->acceleration.y = -1.0f;
    actor->acceleration.z = 0.0f;
}

extern void actor_hop_kind_anim_start(Actor *);
extern void actor_hop_turn_begin(Actor *);
extern void actor_hop_launch_begin(Actor *);
extern void actor_hop_generic_anim_start(Actor *);
extern void actor_rear_launch_anim_start(Actor *);
extern void actor_kind_leap_anim_start(Actor *);
extern void actor_hop_leap_windup_begin(Actor *);
extern void actor_item_grab_or_turn_begin(Actor *);
extern void actor_face_target_anim28_begin(Actor *);
extern void (*const actor_paired_animation_start_handlers[])(Actor *);
void actor_dispatch_paired_animation(Actor *p)
{
    switch (p->move) {
    case 0:
    case 1:
    case 10:
    case 11:
    default:
        actor_paired_animation_start_handlers[p->kind_3733](p);
        break;
    case 2:
        actor_start_animation_set_velocity(p);
        break;
    case 3:
        actor_hop_kind_anim_start(p);
        break;
    case 4:
        actor_hop_turn_begin(p);
        break;
    case 5:
        actor_hop_launch_begin(p);
        break;
    case 6:
        actor_start_animation_arm_timer(p);
        break;
    case 7:
        actor_hop_generic_anim_start(p);
        break;
    case 8:
        actor_rear_launch_anim_start(p);
        break;
    case 9:
        actor_kind_leap_anim_start(p);
        break;
    case 12:
        actor_hop_leap_windup_begin(p);
        break;
    case 13:
        actor_item_grab_or_turn_begin(p);
        break;
    case 14:
        actor_face_target_anim28_begin(p);
        break;
    }
    p->models[0]->acc.x = p->models[0]->acc.y = p->models[1]->acc.x = p->models[1]->acc.y = 1.0f;
    p->models[0]->velocity.y = p->models[1]->velocity.y = p->models[0]->velocity.z =
        p->models[1]->velocity.z = 1.0f;
}
