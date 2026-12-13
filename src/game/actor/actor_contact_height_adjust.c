/* @unit 0c06ea60-0c06ed36 @fill 00 */
#include "ps2_math.h"
typedef Vec3 Vector;
typedef struct Actor Actor;
typedef struct {
    char pad0[4];
    Actor *owner;
} Target;
struct Actor {
    char pad0[2];
    signed char kind;
    char pad3[19];
    signed char state;
    char pad23[17];
    Vector position;
    char pad52[4];
    int angle;
    char pad60[16];
    Vector velocity;
    char pad88[360 - 88];
    float floor_y;
    char pad364[16];
    float f380;
    char pad384[1068 - 384];
    unsigned short status;
    char pad1070[14101 - 1070];
    signed char action;
    char pad14102[14127 - 14102];
    signed char hang;
    char pad14128[14220 - 14128];
    float reach;
};
extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_play_pole_swing_animation(Actor *, int);
extern Target *actor_find_interactive_pole_node(Actor *, int);
extern int item_query_ground_height(Actor *, float *);
extern int collision_body_lower_extent_get(Actor *, float *);
extern void actor_set_action(Actor *, int, int);
extern void vector3_add_in_place(Vector *, Vector *);
extern int actor_align_position_to_pole(Actor *, float);
extern int round_is_active_stage_four(void);

void actor_input_heading_tick(Actor *p)
{
    int turn;
    if (anim_channels_update_playback(p))
        actor_play_pole_swing_animation(p, 1);
    if (p->status & 0x3000) {
        p->hang = 99;
        p->state = 2;
    }
    if (p->status & 0x800)
        turn = -910;
    else if (p->status & 0x400)
        turn = 910;
    else
        turn = 0;
    p->angle = (unsigned short)(p->angle + turn);
}

void actor_animation_reset_phase(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_play_pole_swing_animation(p, 1);
        p->state = 0;
    }
}

int actor_adjust_contact_height(Actor *p)
{
    Target *target;
    float own_height, target_height, height;
    if (p->status & 0x2000) {
        if (p->hang) {
            if (p->action == 35)
                actor_play_pole_swing_animation(p, 2);
            p->hang = 0;
        }
        p->velocity.y = 5.0f;
        if (!((target = actor_find_interactive_pole_node(p, 3)) &&
              item_query_ground_height(target->owner, &target_height) &&
              item_query_ground_height(p, &own_height)))
            return 0;
        if (target_height > own_height) {
            p->velocity.y = 5.0f;
            p->f380 = 0.0f;
        } else {
            p->velocity.y = 0.0f;
        }
    } else if (p->status & 0x1000) {
        if (p->hang != 1) {
            if (p->action == 35)
                actor_play_pole_swing_animation(p, 2);
            p->hang = 1;
        }
        if (!((target = actor_find_interactive_pole_node(p, 3)) &&
              collision_body_lower_extent_get(target->owner, &height)))
            return 0;
        if (p->position.y + -11.71f > height) {
            p->velocity.y = -11.71f;
        } else {
            p->position.y = p->floor_y + -1.0f;
            p->f380 = 1.0f;
            p->velocity.y = 0.0f;
            return 1;
        }
    }
    return 0;
}

void actor_contact_height_tick(Actor *p)
{
    if (p->status & 0x3000) {
        if (actor_adjust_contact_height(p)) {
            actor_set_action(p, 6, 0);
            return;
        }
    } else {
        actor_play_pole_swing_animation(p, 1);
        p->state = 0;
        return;
    }
    anim_channels_update_playback(p);
    vector3_add_in_place(&p->position, &p->velocity);
}

void actor_input_heading_dispatch(Actor *p)
{
    switch (p->state) {
    case 0:
        actor_input_heading_tick(p);
        break;
    case 1:
        actor_animation_reset_phase(p);
        break;
    case 2:
        actor_contact_height_tick(p);
        break;
    }
    if (p->action == 35) {
        if (p->kind != 8) {
            if (!actor_align_position_to_pole(p, p->reach * 40.0f) && !round_is_active_stage_four())
                return;
        } else {
            if (!actor_align_position_to_pole(p, 30.0f) && !round_is_active_stage_four())
                return;
        }
        actor_set_action(p, 5, 7);
    }
}
