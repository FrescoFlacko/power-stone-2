/* @unit 0c0adc9c-0c0ae6da @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ModelBlend Model;
typedef struct {
    char pad[0x78];
    int x, y;
    char pad80[0x10];
} Joint;
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char mode, phase, step, sub;
    char pad18[4];
    short timer, hold;
    char pad20[8];
    Vec3 position;
    int pitch, heading, spin;
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[180];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short buttons;
    char pad130[0x168 - 0x130];
    float floor;
    char pad16c[0x445 - 0x16c];
    signed char released, turn_flag, move_flag;
    char pad448[0x468 - 0x448];
    Joint joints[2][30];
    char pad2628[0x371a - 0x2628];
    signed char airborne;
    char pad371b[0x3728 - 0x371b];
    signed char grabbed;
    char pad3729[0x374b - 0x3729];
    signed char held;
    char pad374c[0x3753 - 0x374c];
    signed char voice_mute;
    char pad3754[0x3770 - 0x3754];
    struct Actor *partner;
    char pad3774[0x3818 - 0x3774];
    unsigned short action;
    char pad381a[0x3830 - 0x381a];
    short mirror_buttons;
} Actor;
extern int actor_predicate_always_true(Actor *, void *);
extern char actor_paired_branch_query_b[], actor_paired_branch_query_a[];
extern float stage_fall_out_y;
extern void actor_return_to_neutral(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern int anim_channels_update_playback(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern void actor_place_attached_in_front(Actor *, signed char, float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
typedef struct {
    char pad[0xf4];
    char *part_f4;
    char pad_f8[0x3938 - 0xf8];
} PlayerSlot;
extern PlayerSlot player_table[];
extern void player_voice_play(Actor *, int);
extern void matrix_extract_origin_thunk(char *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void player_sfx_play_mapped(int, int);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern void effect_spawn_expanding_ring(Actor *, int);
extern void player_sfx_play_on_model_level(Actor *, int, int);
extern void player_voice_play_on_model_level(Actor *, int, int);

int actor_paired_branch_select(Actor *p)
{
    if (actor_predicate_always_true(p, actor_paired_branch_query_b))
        return 1;
    if (actor_predicate_always_true(p, actor_paired_branch_query_a))
        return 0;
    return 99;
}

void actor_paired_launch_init(Actor *p)
{
    float floor_limit, own_floor;
    Vec3 frame_position; /* Original reserves an additional vector-sized local. */

    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    actor_set_animation_pair(p, p->player, 2, 28, p->player, 2, 28);

    p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c = p->models[1]->blenda0 =
        1.0f;
    p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 = p->models[1]->blend98 =
        1.0f;
    actor_set_animation_pair(p->partner, -1, 3, 0xde, -1, 3, 0xde);
    p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
        p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
    p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
        p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
    p->partner->grabbed = 0;
    if (p->floor > (floor_limit = stage_fall_out_y) && p->partner->floor > floor_limit) {
        p->position.y = (own_floor = p->floor) < p->partner->floor ? own_floor : p->partner->floor;
    }
    p->partner->turn_flag = 1;
    p->partner->move_flag = 1;
    actor_place_attached_in_front(p, 0, 100.0f);
    p->partner->mirror_buttons = p->partner->buttons ^ 15;
    p->partner->held = 1;
    p->timer = 0;
    p->hold = 14;
    p->phase++;
}

void actor_paired_launch_tick(Actor *p)
{

    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->timer) {
        if ((unsigned char)anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        return;
    }
    p->partner->mirror_buttons = p->partner->buttons ^ 15;
    p->partner->held = 1;
    if ((unsigned char)anim_channels_update_playback(p)) {
        p->velocity.x = math_cos_angle16(0x14000 - p->heading) * 10.0f;
        p->velocity.z = math_sin_angle16(0x14000 - p->heading) * 10.0f;
        actor_set_animation_pair(p, p->player, 2, 29, p->player, 2, 29);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        actor_set_animation_pair(p->partner, -1, 3, 0xdf, -1, 3, 0xdf);
        p->partner->models[0]->blend9c = p->partner->models[0]->blenda0 =
            p->partner->models[1]->blend9c = p->partner->models[1]->blenda0 = 1.0f;
        p->partner->models[0]->blend94 = p->partner->models[1]->blend94 =
            p->partner->models[0]->blend98 = p->partner->models[1]->blend98 = 1.0f;
        p->hold = 32;
        p->phase++;
    } else {
        actor_place_attached_in_front(p, 0, 0.0f);
        anim_apply_root_motion_delta(p);
        if (--p->hold == 0)
            p->partner->released = 1;
    }
}

void actor_paired_motion_update(Actor *p)
{
    Actor *q;
    Vec3 position;
    p->position.x += p->velocity.x;
    p->position.z += p->velocity.z;
    if (!p->partner) {
        actor_return_to_neutral(p);
        return;
    }
    if (p->timer) {
        if ((unsigned char)anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        anim_apply_root_motion_delta(p);
        return;
    }
    q = p->partner;
    q->mirror_buttons = q->buttons ^ 15;
    p->partner->held = 1;
    anim_channels_update_playback(p);
    if (!--p->hold) {
        player_voice_play(p, 2);
        matrix_extract_origin_thunk(player_table[p->player].part_f4 + 0x28, &position);
        effect_particle_burst_at_transform(&position, &p->pitch, p->player, 1);
        player_sfx_play_mapped(p->partner->player, 3);
        actor_hit_apply_partner_by_index(p, 49);
        actor_hit_launch_partner_by_index(p, 49);
        p->timer = 1;
        p->phase++;
        return;
    }
    anim_apply_root_motion_delta(p);
    actor_place_attached_in_front(p, 0, 0.0f);
}

void actor_vertical_dispatch_update(Actor *p)
{
    p->position.y += -0.1f;
    if ((unsigned char)anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_paired_launch_phase_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_paired_launch_init(p);
        break;
    case 1:
        actor_paired_launch_tick(p);
        break;
    case 2:
        actor_paired_motion_update(p);
        break;
    case 3:
        actor_vertical_dispatch_update(p);
        break;
    }
    p->partner = 0;
}

void actor_paired_launch_state_dispatch(Actor *p)
{
    switch (p->grabbed) {
    case 0:
        actor_paired_launch_phase_dispatch(p);
        break;
    default:
        actor_paired_launch_phase_dispatch(p);
        break;
    }
}

void actor_paired_launch_partner_tick(Actor *p)
{
    if (p->partner->mode != 2) {
        actor_return_to_neutral(p);
        return;
    }
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    p->partner->partner = p;
}

void actor_paired_launch_partner_dispatch(Actor *p)
{
    switch (p->grabbed) {
    case 0:
    default:
        actor_paired_launch_partner_tick(p);
    }
}

void actor_paired_recovery_anim_update(Actor *p)
{
    switch (p->phase) {
    case 0:
        if (p->sub)
            actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
        else
            actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        p->phase++;
        break;
    case 1:
        if ((unsigned char)anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}

void actor_paired_pose_anim_update(Actor *p)
{
    switch (p->phase) {
    case 0:
        switch (p->sub) {
        case 0:
            if (!p->airborne)
                actor_set_animation_pair(p, p->player, 6, 2, p->player, 6, 2);
            else {
                actor_set_animation_pair(p, p->player, 6, 11, p->player, 6, 11);
                p->joints[p->airborne][5].x = +70.0f * 65536.0f / 360.0f;
                p->joints[p->airborne][6].x = +70.0f * 65536.0f / 360.0f;
                p->joints[p->airborne][5].y = -20.0f * 65536.0f / 360.0f;
                p->joints[p->airborne][6].y = +20.0f * 65536.0f / 360.0f;
            }
            break;
        case 1:
            if (!p->airborne) {
                actor_set_animation_pair(p, p->player, 6, 3, p->player, 6, 3);
                effect_spawn_expanding_ring(p, 0);
            } else {
                actor_set_animation_pair(p, p->player, 6, 13, p->player, 6, 13);
                p->joints[p->airborne][5].x = +70.0f * 65536.0f / 360.0f;
                p->joints[p->airborne][6].x = +70.0f * 65536.0f / 360.0f;
                p->joints[p->airborne][5].y = -20.0f * 65536.0f / 360.0f;
                p->joints[p->airborne][6].y = +20.0f * 65536.0f / 360.0f;
            }
            break;
        case 2:
            actor_set_animation_pair(p, p->player, 6, 4, p->player, 6, 4);
            break;
        case 3:
            actor_set_animation_pair(p, p->player, 6, 5, p->player, 6, 5);
            break;
        }
        p->models[0]->blend9c = p->models[0]->blenda0 = p->models[1]->blend9c =
            p->models[1]->blenda0 = 1.0f;
        p->models[0]->blend94 = p->models[1]->blend94 = p->models[0]->blend98 =
            p->models[1]->blend98 = 1.0f;
        anim_channels_update_playback(p);
        p->phase++;
        break;
    case 1:
        anim_channels_update_playback(p);
        break;
    }
}

void actor_paired_action_sfx_voice_play(Actor *e)
{
    if (e->voice_mute == -1)
        return;
    switch (e->action) {
    case 0x100:
        player_sfx_play_on_model_level(e, 5, 7);
        break;
    case 0x101:
        player_sfx_play_on_model_level(e, 9, 8);
        break;
    case 0x102:
        player_sfx_play_on_model_level(e, 8, 9);
        break;
    case 0x103:
        player_sfx_play_on_model_level(e, 13, 10);
        break;
    case 0x10a:
        player_sfx_play_on_model_level(e, 5, 7);
        break;
    case 0x10b:
        player_sfx_play_on_model_level(e, 5, 10);
        break;
    case 0x109:
        player_sfx_play_on_model_level(e, 5, 9);
        break;
    case 0x108:
        player_sfx_play_on_model_level(e, 5, 9);
        break;
    case 0x104:
        player_sfx_play_on_model_level(e, 5, 7);
        break;
    case 0x105:
        player_sfx_play_on_model_level(e, 9, 8);
        break;
    case 0x107:
        player_sfx_play_on_model_level(e, 11, 9);
        break;
    case 0x106:
        player_sfx_play_on_model_level(e, 12, 10);
        break;
    case 0x606:
        player_sfx_play_on_model_level(e, 11, 7);
        player_sfx_play_on_model_level(e, 37, 7);
        player_sfx_play_on_model_level(e, 62, 7);
        break;
    }
    switch (e->action) {
    case 0x100:
        player_voice_play_on_model_level(e, 10, 0);
        break;
    case 0x101:
        player_voice_play_on_model_level(e, 10, 1);
        break;
    case 0x102:
        player_voice_play_on_model_level(e, 8, 2);
        break;
    case 0x103:
        player_voice_play_on_model_level(e, 14, 2);
        break;
    case 0x104:
        player_voice_play_on_model_level(e, 10, 0);
        break;
    case 0x105:
        player_voice_play_on_model_level(e, 10, 1);
        break;
    case 0x107:
        player_voice_play_on_model_level(e, 12, 2);
        break;
    case 0x106:
        player_voice_play_on_model_level(e, 10, 2);
        break;
    case 0x10a:
        player_voice_play_on_model_level(e, 10, 0);
        break;
    case 0x10b:
        player_voice_play_on_model_level(e, 10, 2);
        break;
    case 0x109:
        player_voice_play_on_model_level(e, 10, 2);
        break;
    case 0x108:
        player_voice_play_on_model_level(e, 10, 2);
        break;
    case 0x600:
        player_voice_play_on_model_level(e, 0, 19);
        player_voice_play_on_model_level(e, 10, 52);
        player_voice_play_on_model_level(e, 64, 52);
        break;
    case 0x601:
        player_voice_play_on_model_level(e, 0, 28);
        break;
    case 0x602:
        player_voice_play_on_model_level(e, 0, 19);
        break;
    }
}
