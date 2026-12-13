/* @unit 0c06cba8-0c06cecc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Actor Actor;
struct Actor {
    char tag;
    signed char player, variant;
    char pad3[18];
    signed char phase, subphase;
    char pad23[5];
    short timer;
    char pad30[4];
    short triggered, team;
    char pad38[2];
    Vec3 position;
    int pitch, heading, roll;
    char pad64[0x118 - 64];
    Model *parts[2];
    char pad120[0x160 - 0x120];
    float health;
    char pad164[0x41c - 0x164];
    unsigned char type;
    char pad41d[0x374a - 0x41d];
    unsigned char recovery_a;
    char pad374b[11];
    unsigned char recovery_b;
    char pad3757[0x3768 - 0x3757];
    Actor *target, *linked;
    char pad3770[0x382e - 0x3770];
    short recovery_timer;
    char pad3830[0x384c - 0x3830];
    short angle_offset;
};
extern int anim_channels_update_playback(Actor *);
extern void actor_return_to_neutral(Actor *);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern int item_check_player_interaction(Actor *, int, Actor *);
extern void score_table_record_unique_item(int, int, int);
extern void actor_attach_picked_item(Actor *, Actor *);
extern void actor_play_slot_animation(Actor *, int);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void player_sfx_play(int, int);
extern void actor_set_action(Actor *, int, int);
extern void actor_release_held_item_flagged(Actor *);
extern signed char stage_control_recovery_timer;

void actor_turn_to_angle_offset(Actor *p)
{
    if (p->timer) {
        int delta = (unsigned short)(p->angle_offset - p->heading);
        if (delta & 0x8000)
            delta |= 0xffff0000;
        delta /= p->timer;
        p->heading = (unsigned short)(p->heading + delta);
    }
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_target_wait_for_animation(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_turn_to_target_with_timer(Actor *p)
{
    Actor *target = p->target;
    if (target) {
        int heading = vec_heading_toward(&p->position, &target->position);
        heading = (unsigned short)(heading - p->heading);
        if (heading & 0x8000)
            heading |= 0xffff0000;
        p->heading = (unsigned short)(p->heading + heading / p->timer);
        if (--p->timer <= 0) {
            p->phase = 0;
            if (item_check_player_interaction(p->target, 0, p)) {
                score_table_record_unique_item(p->player, p->target->type, p->target->team);
                actor_attach_picked_item(p, target);
            }
            actor_play_slot_animation(p, 10);
            return;
        }
    } else {
        actor_return_to_neutral(p);
    }
    anim_channels_update_playback(p);
}

void actor_update_health_recovery(Actor *p)
{
    switch (p->subphase) {
    case 0:
        if ((unsigned char)anim_channels_update_playback(p)) {
            actor_set_animation_pair(p, -1, 3, 19, -1, 3, 19);
            p->parts[0]->blend94 = p->parts[0]->blend98 = 10.0f;
            p->parts[1]->blend94 = p->parts[1]->blend98 = 10.0f;
            player_sfx_play(p->player, 44);
            p->timer = 0;
            p->triggered = 0;
            ++p->subphase;
        }
        break;
    case 1:
        if ((unsigned char)anim_channels_update_playback(p)) {
            if (p->timer == stage_control_recovery_timer) {
                p->health += 300.0f;
                if (p->health > 1000.0f)
                    p->health = 1000.0f;
                actor_return_to_neutral(p);
            } else {
                actor_set_action(p, 17, 4);
            }
            return;
        }
        if (p->parts[0]->frame < 14.0f)
            return;
        if (p->triggered)
            return;
        if (p->linked) {
            if (p->linked->type == 201) {
                p->timer = p->linked->variant;
                actor_release_held_item_flagged(p);
            }
        }
        p->triggered++;
        break;
    }
}

void actor_end_recovery_on_animation(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_dispatch_target_recovery(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_target_wait_for_animation(p);
        break;
    case 1:
        actor_turn_to_target_with_timer(p);
        break;
    case 2:
        actor_update_health_recovery(p);
        break;
    case 3:
        actor_target_wait_for_animation(p);
        break;
    case 4:
        actor_end_recovery_on_animation(p);
        break;
    }
}

void actor_reset_recovery_counters(Actor *p)
{
    if ((unsigned char)anim_channels_update_playback(p))
        actor_return_to_neutral(p);
    if (p->phase == 2) {
        int frames = 30;
        p->recovery_b = frames;
        p->recovery_a = frames;
        p->recovery_timer = 0;
    }
}
