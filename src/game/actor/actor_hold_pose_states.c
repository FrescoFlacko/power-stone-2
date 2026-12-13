/* @unit 0c078ea4-0c078ff4 @fill EE */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ModelBlend Node;
typedef struct {
    char pad[0x3938];
} PlayerSlot;
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[20];
    signed char phase; /* 0x16 */
    char pad_17[0x1c - 0x17];
    short timer; /* 0x1c */
    char pad_1e[0x4c - 0x1e];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x373f - 0x120];
    signed char target; /* 0x373f */
    char pad_3740[0x3744 - 0x3740];
    signed char counters[3]; /* 0x3744 */
    char pad_3747[0x382a - 0x3747];
    short field_382a; /* 0x382a */
};
extern GamePlayer player_table[];
#define player_table ((PlayerSlot *)player_table) /* this unit's view */
extern unsigned char anim_channels_update_playback(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void player_voice_play(Actor *, int);
extern void vib_actor_start_pattern(Actor *, int);
extern void player_hit_reenter_command_state(PlayerSlot *, int);
extern int actor_tick_press_counter(Actor *, signed char *);
extern void actor_return_to_neutral(Actor *);

void actor_hold_pose_start(Actor *a)
{
    actor_set_animation_pair(a, -1, 4, 87, -1, 4, 87);
    a->nodes[0]->blend9c = a->nodes[0]->blenda0 = a->nodes[1]->blend9c = a->nodes[1]->blenda0 =
        1.0f;
    a->nodes[0]->blend94 = a->nodes[1]->blend94 = a->nodes[0]->blend98 = a->nodes[1]->blend98 =
        1.0f;
    player_voice_play(a, 63);
    a->velocity.x = a->velocity.z = a->velocity.y = a->acceleration.x = a->acceleration.z =
        a->acceleration.y = 0.0f;
    a->timer = 120;
    a->counters[2] = 25;
    a->field_382a = 130;
    vib_actor_start_pattern(a, 12);
    a->phase++;
}

void actor_hold_pose_tick(Actor *a)
{
    anim_channels_update_playback(a);
    if (--a->timer == 0) {
        player_hit_reenter_command_state(&player_table[a->target], a->player);
    }
}

void actor_hold_pose_update(Actor *a)
{
    if (a->phase && !actor_tick_press_counter(a, &a->counters[2])) {
        a->field_382a = 0;
        actor_return_to_neutral(a);
        return;
    }
    switch (a->phase) {
    case 0:
        actor_hold_pose_start(a);
        break;
    case 1:
        actor_hold_pose_tick(a);
        break;
    }
}
