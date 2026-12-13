/* @unit 0c077a0c-0c07810c @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* Target ride action: begin (animation 48), wait, approach the target over the timer, ride on it,
   the dispatcher, then the second ride (restart, approach, hold), its dispatcher, and the jump-off
   start that restores the saved position +0x37c4. */
typedef ModelBlend Node;
typedef struct {
    char pad[0x3938];
} PlayerSlot;
typedef struct Actor {
    signed char tag, player;
    char pad2[20];
    signed char phase;
    char pad17[5];
    short timer, timer2;
    char pad20[8];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale, velocity, acceleration;
    char pad64[0x118 - 0x64];
    Node *nodes[2];
    char pad120[0x130 - 0x120];
    signed char riding;
    char pad131[0x41d - 0x131];
    signed char mode;
    char pad41e[0x373f - 0x41e];
    signed char target_slot;
    char pad3740[0x374a - 0x3740];
    signed char control, held;
    char pad374c[0x3756 - 0x374c];
    signed char locked;
    char pad3757[0x375d - 0x3757];
    signed char done;
    char pad375e[0x3774 - 0x375e];
    struct Actor *target;
    char pad3778[0x378c - 0x3778];
    float grow;
    char pad3790[0x37c4 - 0x3790];
    Vec3 saved_position;
    char pad37d0[0x382e - 0x37d0];
    short stick, buttons;
} Actor;
extern GamePlayer player_table[];
#define player_table ((PlayerSlot *)player_table) /* this unit's view */
extern char *player_hit_row_tables[];
extern unsigned char anim_channels_update_playback(Actor *);
extern void player_hit_apply_row_with_command(Actor *, int, char *);
extern void player_hit_reenter_command_state(PlayerSlot *, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_play_cycled_sound(Actor *);
extern void actor_return_to_neutral(Actor *);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern float math_signed_sqrt(float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern float vector3_length(Vec3 *);
extern void actor_set_action(Actor *, int, int);

void actor_target_ride_begin(Actor *p)
{
    actor_set_animation_pair(p, -1, 4, 48, -1, 4, 48);
    p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
        1.0f;
    p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
        1.0f;
    p->timer = 1;
    actor_play_cycled_sound(p);
    p->phase++;
}

void actor_target_ride_wait(Actor *object)
{
    if (--object->timer == 0) {
        object->timer = 6;
        ++object->phase;
    }
}

void actor_target_ride_approach_tick(Actor *p)
{
    int angle;
    float dx, dist;

    anim_channels_update_playback(p);
    p->buttons = 0;
    p->held = 1;
    if (p->target) {
        if (p->target->tag == 9 && p->target->mode == 9) {
            angle = vec_heading_toward(&p->position, &p->target->position);
            dist = math_signed_sqrt(
                (p->position.x - p->target->position.x) * (p->position.x - p->target->position.x) +
                (p->position.z - p->target->position.z) * (p->position.z - p->target->position.z));
            p->velocity.x = math_sin_angle16(angle) * dist / (float)p->timer;
            p->velocity.z = math_cos_angle16(angle) * dist / (float)p->timer;
            p->position.x += p->velocity.x;
            p->position.z += p->velocity.z;
            p->position.y += (p->target->position.y - p->position.y) / (float)p->timer;
        } else {
            player_hit_reenter_command_state(&player_table[p->target_slot], p->player);
            return;
        }
    }
    p->scale.x = p->scale.y = p->scale.z = p->grow / 15.0f * p->timer * 0.8f + 0.2f;
    if (--p->timer == 0) {
        p->timer = 76;
        if (p->target)
            p->heading = (unsigned short)(p->target->heading + 0x8000);
        p->locked = 1;
        p->phase++;
    }
}

void actor_target_ride_hold_tick(Actor *p)
{
    p->locked = 1;
    p->held = 1;
    if (p->target) {
        if (p->target->tag == 9 && p->target->mode == 9) {
            p->position.x = p->target->position.x;
            p->position.z = p->target->position.z;
            p->position.y = p->target->position.y;
        } else {
            player_hit_reenter_command_state(&player_table[p->target_slot], p->player);
            return;
        }
    }
    if (--p->timer == 0)
        actor_return_to_neutral(p);
}

void actor_target_ride_dispatch(Actor *p)
{
    if (p->phase > 0 && p->riding)
        return;
    switch (p->phase) {
    case 0:
        actor_target_ride_begin(p);
        break;
    case 1:
        actor_target_ride_wait(p);
        break;
    case 2:
        actor_target_ride_approach_tick(p);
        break;
    case 3:
        actor_target_ride_hold_tick(p);
        break;
    }
}

void actor_target_ride_restart(Actor *p)
{
    actor_set_animation_pair(p, -1, 4, 48, -1, 4, 48);
    p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
        1.0f;
    p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
        1.0f;
    p->timer = 20;
    p->phase++;
}

void actor_approach_target_over_time(Actor *p)
{
    int angle;
    float dx, dist;
    Actor *t;

    anim_channels_update_playback(p);
    if (p->target) {
        angle = vec_heading_toward(&p->position, &p->target->position);
        (void)&t;
        dx = p->position.x - (t = p->target)->position.x;
        dist = math_signed_sqrt(dx * dx +
                                (p->position.z - t->position.z) * (p->position.z - t->position.z));
        p->velocity.x = math_sin_angle16(angle) * dist / (float)p->timer;
        p->velocity.z = math_cos_angle16(angle) * dist / (float)p->timer;
        p->position.x += p->velocity.x;
        p->position.z += p->velocity.z;
        p->position.y += (p->target->position.y - p->position.y) / (float)p->timer;
    }
    if (--p->timer == 0) {
        p->timer = 300;
        if (p->target)
            p->heading = (unsigned short)(p->target->heading + 0x8000);
        p->locked = 1;
        p->phase++;
    }
}

void actor_hold_target_position(Actor *p)
{
    p->locked = 1;
    if (p->target) {
        p->position.x = p->target->position.x;
        p->position.z = p->target->position.z;
        p->position.y = p->target->position.y;
    }
    if (--p->timer == 0)
        player_hit_apply_row_with_command(p, p->player, player_hit_row_tables[0] + 0xa0);
}

/* Second ride: unless riding past state 0, clear the input words, hold the actor and dispatch the state +22. */
void actor_target_ride_hold_dispatch(Actor *p)
{
    if (p->phase > 0 && p->riding)
        return;
    p->buttons = 0;
    p->held = 1;
    p->stick = 0;
    p->control = 2;
    switch (p->phase) {
    case 0:
        actor_target_ride_restart(p);
        break;
    case 1:
        actor_approach_target_over_time(p);
        break;
    case 2:
        actor_hold_target_position(p);
        break;
    }
}

/* Animation 64 on bank 4 with unit node scale, timers 30/16, remember the position in +0x37c4. */
void actor_anim64_save_position_start(Actor *p)
{
    actor_set_animation_pair(p, -1, 4, 64, -1, 4, 64);
    p->nodes[0]->blend9c = p->nodes[0]->blenda0 = p->nodes[1]->blend9c = p->nodes[1]->blenda0 =
        1.0f;
    p->nodes[0]->blend94 = p->nodes[1]->blend94 = p->nodes[0]->blend98 = p->nodes[1]->blend98 =
        1.0f;
    p->timer = 30;
    p->timer2 = 16;
    p->saved_position = p->position;
    p->phase++;
}

/* Follow the target: 50 units out along its reversed heading, 20 above it, until the timer runs out
   or the saved position is out of reach; end via actor_set_action 22. */
void actor_follow_target_until_far(Actor *p)
{
    Vec3 d;
    if (--p->timer2 <= 0)
        p->done = 1;
    anim_channels_update_playback(p);
    if (p->target) {
        p->heading = (unsigned short)(p->target->heading + 0x8000);
        p->position.x = p->target->position.x + 50.0f * math_sin_angle16(p->target->heading);
        p->position.z = p->target->position.z + 50.0f * math_cos_angle16(p->target->heading);
        p->position.y = p->target->position.y + 20.0f;
    }
    d.x = p->saved_position.x - p->position.x;
    d.y = p->saved_position.y - p->position.y;
    d.z = p->saved_position.z - p->position.z;
    if (--p->timer == 0 || vector3_length(&d) > 10000.0f)
        actor_set_action(p, 22, 0);
}

void actor_target_follow_dispatch(Actor *p)
{
    p->stick = 0;
    p->control = 2;
    p->buttons = 0;
    p->held = 1;
    switch (p->phase) {
    case 0:
        actor_anim64_save_position_start(p);
        break;
    case 1:
        actor_follow_target_until_far(p);
        break;
    }
}
