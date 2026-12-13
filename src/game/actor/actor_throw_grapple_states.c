/* @unit 0c09a4a8-0c09b060 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"


typedef struct Actor Actor;
struct Actor {
    unsigned char pad00[1];
    signed char player;
    unsigned char pad02[18];
    signed char state20;
    signed char subphase;
    signed char sub22;
    signed char variant;
    unsigned char pad18[4];
    short timer_1c;
    short timer_1e;
    short timer_20;
    unsigned char pad22[6];
    Vec3 pos;
    unsigned char pos34[4];
    unsigned int rot_y;
    unsigned char pad3c[0xdc];
    ModelBlend *model[2];
    unsigned char pad120[0x0e];
    short flags_12e;
    unsigned char pad130[5];
    signed char cue_135;
    unsigned char pad136[0x32];
    float height;
    unsigned char pad16c[0x2d9];
    signed char flag_445;
    signed char flag_446;
    signed char flag_447;
    unsigned char pad448[0x32d2];
    signed char flag_371a;
    unsigned char pad371b[0x0d];
    signed char kind_3728;
    unsigned char pad3729[0x22];
    signed char flag_374b;
    unsigned char pad374c[0x24];
    Actor *partner;
    unsigned char pad3774[0xbc];
    short flags_3830;
};

typedef struct PlayerSlot {
    char *ptr;
    unsigned char pad04[0x3934];
} PlayerSlot;

extern char actor_throw_target_query_b[];
extern char actor_throw_target_query_a[];
extern float stage_fall_out_y;
extern int game_scene_0c241c20[];
#define game_scene_0c241c20 ((void **)game_scene_0c241c20) /* this unit's view */
extern PlayerSlot game_player_objects_0c53256c[];

extern unsigned char anim_channels_update_playback(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern void camera_all_slots_apply_shake(void *);
extern void matrix_extract_origin_thunk(void *, float *);
extern void player_sfx_play(int, int);
extern void player_voice_play(Actor *, int);
extern void player_env_cue_play_bank0(int, int);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern void actor_place_attached_in_front(Actor *, int, float);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void actor_set_animation_pair(Actor *, int, int, int, int, int, int);
extern int actor_predicate_always_true(Actor *, void *);
extern void actor_return_to_neutral(Actor *);
extern void effect_particle_burst_at_transform(float *, void *, int, int);

#define RESET_PAIR(a)                                                              \
    do {                                                                           \
        (a)->model[0]->blend9c = (a)->model[0]->blenda0 = (a)->model[1]->blend9c = \
            (a)->model[1]->blenda0 = 1.0f;                                         \
        (a)->model[0]->blend94 = (a)->model[1]->blend94 = (a)->model[0]->blend98 = \
            (a)->model[1]->blend98 = 1.0f;                                         \
    } while (0)

#define CLAMP_LOWER_M1(a)                                                                      \
    do {                                                                                       \
        float lim_ = stage_fall_out_y;                                                         \
        if ((a)->height > lim_ && (a)->partner->height > lim_) {                               \
            (a)->pos.y = ((a)->height < (a)->partner->height) ? ((a)->height - 1.0f)           \
                                                              : ((a)->partner->height - 1.0f); \
        }                                                                                      \
    } while (0)

void actor_throw_prep_enter(Actor *p)
{
    actor_set_animation_pair(p, p->player, 6, 6, p->player, 6, 6);
    RESET_PAIR(p);
    p->sub22++;
    p->variant = 0;
}

void actor_throw_prep_update(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        p->subphase++;
    }
    switch (p->variant) {
    case 0:
        if (p->model[0]->frame == 43.0f) {
            p->variant++;
            player_env_cue_play_bank0(p->player, p->cue_135);
        }
        break;
    }
}

void actor_throw_prep_dispatch(Actor *p)
{
    switch (p->sub22) {
    case 0:
        actor_throw_prep_enter(p);
        break;
    case 1:
        actor_throw_prep_update(p);
        break;
    }
}

int actor_throw_target_predicate(Actor *p)
{
    if (actor_predicate_always_true(p, actor_throw_target_query_b)) {
        return 1;
    }
    if (actor_predicate_always_true(p, actor_throw_target_query_a)) {
        return 0;
    }
    return 99;
}

void actor_throw_long_setup(Actor *p)
{
    if (p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    actor_set_animation_pair(p, p->player, 5, 2, p->player, 5, 2);
    RESET_PAIR(p);
    actor_set_animation_pair(p->partner, -1, 5, 4, -1, 5, 4);
    RESET_PAIR(p->partner);
    p->partner->flag_445 = 1;
    p->partner->kind_3728 = 0;
    CLAMP_LOWER_M1(p);
    p->partner->flags_3830 = p->partner->flags_12e ^ 15;
    p->partner->flag_374b = 1;
    p->partner->flag_446 = 1;
    p->partner->flag_447 = 1;
    actor_place_attached_in_front(p, 0, 150.0f);
    p->timer_1c = 0;
    p->timer_1e = 99;
    p->timer_20 = 82;
    p->subphase++;
}

void actor_throw_long_hold_update(Actor *p)
{
    if (p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    anim_channels_update_playback(p->partner);
    anim_apply_root_motion_delta(p->partner);
    anim_channels_update_playback(p);
    anim_apply_root_motion_delta(p);
    if (--p->timer_20 == 0) {
        actor_set_animation_pair(p, p->player, 5, 3, p->player, 5, 3);
        RESET_PAIR(p);
        actor_set_animation_pair(p->partner, -1, 5, 5, -1, 5, 5);
        RESET_PAIR(p->partner);
        p->partner->flag_445 = 1;
        p->partner->pos = p->pos;
        p->subphase++;
    }
    p->partner->flag_374b = 1;
}

void actor_throw_long_release_update(Actor *p)
{
    float pos[3];

    if (p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    anim_channels_update_playback(p->partner);
    anim_apply_root_motion_delta(p->partner);
    if (anim_channels_update_playback(p)) {
        actor_set_animation_pair(p, p->player, 5, 4, p->player, 5, 4);
        RESET_PAIR(p);
        actor_set_animation_pair(p->partner, -1, 5, 6, -1, 5, 6);
        RESET_PAIR(p->partner);
        p->partner->flag_445 = 1;
        actor_spawn_heavy_landing_effect(p);
        player_sfx_play(p->player, 16);
        player_voice_play(p->partner, 12);
        matrix_extract_origin_thunk(game_player_objects_0c53256c[p->player].ptr + 40, pos);
        effect_particle_burst_at_transform(pos, p->pos34, p->player, 3);
        p->partner->pos = p->pos;
        p->subphase++;
    }
    anim_apply_root_motion_delta(p);
    p->partner->flag_374b = 1;
}

void actor_throw_long_finish_update(Actor *p)
{
    if (p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    if (anim_channels_update_playback(p->partner)) {
        p->timer_1c = 1;
        actor_hit_apply_partner_by_index(p, 49);
        actor_hit_launch_partner_by_index(p, 49);
    }
    anim_apply_root_motion_delta(p->partner);
    if (anim_channels_update_playback(p)) {
        p->rot_y = (unsigned short)(p->rot_y + 0x8000);
        actor_return_to_neutral(p);
        RESET_PAIR(p);
    }
    anim_apply_root_motion_delta(p);
    if (p->partner != 0) {
        p->partner->flag_374b = 1;
    }
}

void actor_throw_long_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_throw_long_setup(p);
        break;
    case 1:
        actor_throw_long_hold_update(p);
        break;
    case 2:
        actor_throw_long_release_update(p);
        break;
    case 3:
        actor_throw_long_finish_update(p);
        break;
    }
    p->partner = 0;
}

void actor_throw_short_setup(Actor *p)
{
    if (p->partner == 0) {
        actor_return_to_neutral(p);
        return;
    }
    actor_set_animation_pair(p, p->player, 5, 2, p->player, 5, 2);
    RESET_PAIR(p);
    actor_set_animation_pair(p->partner, -1, 5, 4, -1, 5, 4);
    RESET_PAIR(p->partner);
    p->partner->flag_445 = 1;
    p->partner->kind_3728 = 0;
    CLAMP_LOWER_M1(p);
    p->partner->flags_3830 = p->partner->flags_12e ^ 15;
    p->partner->flag_374b = 1;
    p->partner->flag_446 = 1;
    p->partner->flag_447 = 1;
    actor_place_attached_in_front(p, 0, 150.0f);
    p->timer_1c = 0;
    p->timer_1e = 100;
    p->timer_20 = 82;
    p->subphase++;
}

void actor_throw_short_update(Actor *p)
{
    float pos[3];

    if (!p->timer_1c) {
        if (p->partner == 0) {
            actor_return_to_neutral(p);
            return;
        }
        if (anim_channels_update_playback(p->partner)) {
            p->timer_1c = 1;
            player_env_cue_play_bank0(p->partner->player, p->partner->cue_135);
            actor_hit_apply_partner_by_index(p, 49);
            actor_hit_launch_partner_by_index(p, 49);
        } else {
            anim_apply_root_motion_delta(p->partner);
        }
        if (p->partner != 0) {
            p->partner->flag_374b = 1;
        }
    }
    if (p->timer_1e != 0) {
        if (p->timer_1e <= 3) {
            p->pos.y -= 2.0f;
        }
        if (--p->timer_1e == 0) {
            camera_all_slots_apply_shake(game_scene_0c241c20[0]);
            if (p->partner != 0) {
                p->partner->flag_445 = 1;
            }
            actor_spawn_heavy_landing_effect(p);
            matrix_extract_origin_thunk(game_player_objects_0c53256c[p->player].ptr + 40, pos);
            effect_particle_burst_at_transform(pos, p->pos34, p->player, 3);
            player_sfx_play(p->player, 16);
            if (p->partner != 0) {
                actor_hit_apply_partner_by_index(p, 48);
            }
        }
    }
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        p->rot_y = (unsigned short)(p->rot_y + 0x8000);
        anim_channels_update_playback(p);
    } else {
        anim_apply_root_motion_delta(p);
    }
}

void actor_throw_short_dispatch(Actor *p)
{
    switch (p->subphase) {
    case 0:
        actor_throw_short_setup(p);
        break;
    case 1:
        actor_throw_short_update(p);
        break;
    }
    p->partner = 0;
}

void actor_throw_short_kind_dispatch(Actor *p)
{
    switch (p->kind_3728) {
    case 0:
    default:
        actor_throw_short_dispatch(p);
        break;
    }
}

void actor_throw_partner_link(Actor *p)
{
    if (p->partner->state20 != 2) {
        actor_return_to_neutral(p);
        return;
    }
    p->partner->partner = p;
}

void actor_throw_partner_link_dispatch(Actor *p)
{
    switch (p->kind_3728) {
    case 0:
    default:
        actor_throw_partner_link(p);
        break;
    }
}

void actor_throw_recover_update(Actor *p)
{
    switch (p->subphase) {
    case 0:
        if (p->variant) {
            actor_set_animation_pair(p, p->player, 6, 0, p->player, 6, 0);
        } else {
            actor_set_animation_pair(p, p->player, 6, 1, p->player, 6, 1);
        }
        RESET_PAIR(p);
        p->subphase++;
    case 1:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
        }
        break;
    }
}

void actor_throw_variant_pose_update(Actor *p)
{
    switch (p->subphase) {
    case 0:
        switch (p->variant) {
        case 0:
            if (p->flag_371a) {
                actor_set_animation_pair(p, p->player, 6, 16, p->player, 6, 16);
            } else {
                actor_set_animation_pair(p, p->player, 6, 12, p->player, 6, 12);
            }
            break;
        case 1:
            if (p->flag_371a) {
                actor_set_animation_pair(p, p->player, 6, 16, p->player, 6, 16);
            } else {
                actor_set_animation_pair(p, p->player, 6, 13, p->player, 6, 13);
            }
            break;
        case 2:
        case 3:
            actor_set_animation_pair(p, p->player, 6, 5, p->player, 6, 5);
            break;
        }
        RESET_PAIR(p);
        p->subphase++;
    case 1:
        anim_channels_update_playback(p);
        break;
    }
}
