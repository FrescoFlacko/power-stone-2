/* @unit 0c0a6cd0-0c0a6f14 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct Actor {
    char tag;
    signed char player, kind;
    char pad3[19];
    signed char phase;
    char pad17[5];
    short timer;
    char pad1e[10];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[17];
    signed char hit;
    char pad132[3];
    signed char sound;
    char pad136[0x168 - 0x136];
    float floor;
    char pad16c[0x446 - 0x16c];
    signed char turn_flag, move_flag;
    char pad448[0x371c - 0x448];
    signed char held;
    char pad371d[0x374b - 0x371d];
    signed char busy;
} Actor;
typedef struct ActorSlot {
    Actor *actor;
    char pad[0x3938 - 4];
} ActorSlot;
extern ActorSlot player_table_node18[];
extern void matrix_extract_origin_thunk(Vec3 *, Vec3 *);
extern void smoke_puff_spawn_colored_single(int, Vec3 *);
extern void player_env_cue_play_bank0(int, int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void actor_return_to_neutral(Actor *);
extern void actor_item_grab_dispatch(Actor *);
extern int actor_heading_to_goal_point(Actor *);
extern unsigned char anim_channels_update_playback(Actor *);
extern char actor_target_search_table[];
extern int actor_select_nearest_target(Actor *, char *);
extern void actor_set_mirrored_anim_pair(Actor *, int, int, int);
extern void actor_push_along_heading(Actor *, float, signed char);
extern int actor_align_position_to_pole(Actor *, float);

void actor_turn_then_drop_brake(Actor *p)
{
    int step;
    p->busy = 1;
    if (p->timer) {
        step = (unsigned short)(actor_heading_to_goal_point(p) - p->heading) / p->timer;
        p->heading = (unsigned short)(p->heading + step);
        p->timer--;
    }
    if (anim_channels_update_playback(p)) {
        p->phase++;
        p->position.y += 50.0f;
        actor_select_nearest_target(p, actor_target_search_table + p->kind * 120 + 48);
        p->heading = actor_heading_to_goal_point(p);
        actor_push_along_heading(p, 25.0f, 47);
        p->acceleration.y = -1.5f;
        actor_set_mirrored_anim_pair(p, p->player, 2, 9);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
    }
    actor_align_position_to_pole(p, 0.0f);
}

void actor_drop_brake_fall_tick(Actor *p)
{
    Vec3 v;
    int frame;
    matrix_extract_origin_thunk(&player_table_node18[p->player].actor->position, &v);
    v.y = p->floor;
    smoke_puff_spawn_colored_single(p->player, &v);
    frame = p->models[0]->frame;
    switch (frame) {
    case 35:
        player_env_cue_play_bank0(p->player, p->sound);
        break;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
    if (anim_channels_update_playback(p)) {
        actor_set_mirrored_anim_pair(p, p->player, 2, 16);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
    }
}

void actor_drop_brake_finish(Actor *p)
{
    if (anim_channels_update_playback(p))
        actor_return_to_neutral(p);
}

void actor_drop_brake_dispatch(Actor *p)
{
    if (p->held) {
        actor_item_grab_dispatch(p);
        return;
    }
    switch (p->phase) {
    case 0:
        actor_turn_then_drop_brake(p);
        break;
    case 1:
        actor_drop_brake_fall_tick(p);
        break;
    case 2:
        actor_drop_brake_finish(p);
        break;
    }
}
