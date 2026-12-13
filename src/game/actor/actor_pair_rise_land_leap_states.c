/* @unit 0c0a5c50-0c0a6cd0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_effect.h"
typedef struct Model {
    char pad0[0x8c];
    float frame;
    char pad90[4];
    float blend94, blend98, blend9c, blenda0;
} Model;
typedef struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char mode, phase, step, sub;
    char pad18[16];
    Vec3 position;
    int rot[3];
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130[0x168 - 0x130];
    float floor;
    char pad16c[0x371c - 0x16c];
    signed char alternate;
    char pad371d[0x3728 - 0x371d];
    signed char state;
    char pad3729[0x374b - 0x3729];
    signed char coupled;
    char pad374c[0x3770 - 0x374c];
    struct Actor *partner;
    char pad3774[0x3830 - 0x3774];
    short throw_facing;
} Actor;
typedef struct {
    char pad0[40];
    float transform[16];
} PlayerModel;
typedef struct {
    PlayerModel *model0;
    PlayerModel *model1;
    PlayerModel *model2;
    char padc[0x3938 - 12];
} PlayerModelSlot;

#define RESET_BLENDS(p)                                                           \
    (p)->models[0]->blend9c = (p)->models[0]->blenda0 = (p)->models[1]->blend9c = \
        (p)->models[1]->blenda0 = 1.0f;                                           \
    (p)->models[0]->blend94 = (p)->models[1]->blend94 = (p)->models[0]->blend98 = \
        (p)->models[1]->blend98 = 1.0f

extern PlayerModelSlot player_table_node12[];
extern float stage_fall_out_y;
extern void actor_set_mirrored_anim_pair(Actor *, int, int, int);
extern void actor_place_attached_in_front(Actor *, signed char, float);
extern unsigned char anim_channels_update_playback(void *);
extern void anim_apply_root_motion_delta(void *);
extern void actor_return_to_neutral(void *);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern void actor_integrate_fall_height(Actor *);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void vector3_add_in_place(Vec3 *, Vec3 *);

void actor_pair_anim_a_setup(Actor *p)
{
    Actor *q;
    float limit;
    p->phase++;
    actor_set_mirrored_anim_pair(p, p->player, 5, 2);
    RESET_BLENDS(p);
    actor_set_mirrored_anim_pair(p->partner, -1, 5, 24);
    RESET_BLENDS(p->partner);
    {
        signed char cleared;
        p->partner->state = (cleared = 0);
        p->partner->sub = cleared;
    }
    p->partner->rot[1] = (unsigned short)(p->rot[1] + 0x8000);
    limit = stage_fall_out_y;
    if (p->floor > limit && p->partner->floor > limit) {
        p->position.y = p->floor < p->partner->floor ? p->floor : p->partner->floor;
    }
    actor_place_attached_in_front(p, 0, 100.0f);
    q = p->partner;
    q->throw_facing = q->facing ^ 15;
    p->partner->coupled = 1;
}

void actor_pair_anim_a_frame_trigger(Actor *p)
{
    Vec3 v;
    anim_channels_update_playback(p);
    if (p->models[0]->frame == 77.0f) {
        p->phase++;
        matrix_extract_origin_thunk(player_table_node12[p->player].model2->transform, &v);
        effect_particle_burst_at_transform(&v, p->rot, p->player, 1);
        p->partner->phase++;
        actor_hit_apply_partner_by_index(p, 41);
        actor_hit_launch_partner_by_index(p, 41);
    }
    anim_apply_root_motion_delta(p);
    if (p->partner)
        p->partner->coupled = 1;
}

void actor_pair_anim_a_finish(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_pair_anim_a_tick(Actor *p)
{
    if (p->phase < 2 && !p->partner) {
        actor_return_to_neutral(p);
        p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
        return;
    }
    switch (p->phase) {
    case 0:
        actor_pair_anim_a_setup(p);
        break;
    case 1:
        actor_pair_anim_a_frame_trigger(p);
        break;
    case 2:
        actor_pair_anim_a_finish(p);
        break;
    }
    p->partner = 0;
    actor_integrate_fall_height(p);
}

void actor_pair_anim_b_setup(Actor *p)
{
    Actor *q;
    float limit;
    p->phase++;
    actor_set_mirrored_anim_pair(p, p->player, 5, 3);
    RESET_BLENDS(p);
    actor_set_animation_pair(p->partner, -1, 5, 45, -1, 5, 45);
    RESET_BLENDS(p->partner);
    p->partner->state = 0;
    p->partner->sub = 1;
    limit = stage_fall_out_y;
    if (p->floor > limit && p->partner->floor > limit) {
        p->position.y = p->floor < p->partner->floor ? p->floor : p->partner->floor;
    }
    actor_place_attached_in_front(p, 1, 100.0f);
    q = p->partner;
    q->throw_facing = q->facing & -16;
    p->partner->coupled = 1;
}

void actor_pair_anim_b_frame_trigger(Actor *p)
{
    anim_channels_update_playback(p);
    if (p->models[0]->frame <= 1.0f) {
        p->phase++;
        p->partner->phase++;
    }
    anim_apply_root_motion_delta(p);
    if (!p->partner)
        p->partner->coupled = 1;
}

void actor_pair_anim_b_finish(Actor *p)
{
    if (anim_channels_update_playback(p)) {
        actor_return_to_neutral(p);
        return;
    }
    anim_apply_root_motion_delta(p);
}

void actor_pair_anim_b_tick(Actor *p)
{
    if (p->phase < 2 && !p->partner) {
        actor_return_to_neutral(p);
        p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
        p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
        return;
    }
    switch (p->phase) {
    case 0:
        actor_pair_anim_b_setup(p);
        break;
    case 1:
        actor_pair_anim_b_frame_trigger(p);
        break;
    case 2:
        actor_pair_anim_b_finish(p);
        break;
    }
    p->partner = 0;
    actor_integrate_fall_height(p);
}

void actor_pair_dispatch_animation_variant(Actor *p);

void actor_pair_link_mode_two_partner(Actor *p);

void actor_pair_launch_with_blend_reset(Actor *p);

void actor_pair_dispatch_animation_variant(Actor *p)
{
    if (p->alternate) {
        switch (p->state) {
        case 0:
        default:
            actor_pair_anim_b_tick(p);
            break;
        }
    } else {
        switch (p->state) {
        case 0:
        default:
            actor_pair_anim_a_tick(p);
            break;
        }
    }
}

void actor_pair_link_mode_two_partner(Actor *p)
{
    if (p->partner->mode != 2) {
        actor_return_to_neutral(p);
    } else {
        anim_channels_update_playback(p);
        anim_apply_root_motion_delta(p);
        p->partner->partner = p;
    }
}

void actor_pair_launch_with_blend_reset(Actor *p)
{
    p->phase++;
    actor_set_animation_pair(p, -1, 4, 47, -1, 4, 47);
    RESET_BLENDS(p);
    p->velocity.x = math_sin_angle16(p->rot[1]) * 20.0f;
    p->velocity.y = 35.0f;
    p->velocity.z = math_cos_angle16(p->rot[1]) * 20.0f;
    p->acceleration.x = 0.0f;
    p->acceleration.y = -2.0f;
    p->acceleration.z = 0.0f;
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

typedef EffectPart RiseModel;
typedef struct RiseActor {
    char tag;
    signed char player;
    char pad2[19];
    signed char phase;
    char pad16[18];
    Vec3 position;
    char pad34[24];
    Vec3 velocity, acceleration;
    char pad64[180];
    RiseModel *models[2];
    char pad120[14124 - 288];
    signed char landed;
} RiseActor;
extern int actor_landing_check(void *, int, int);
extern void smoke_puff_spawn_double_player_ring(int, Vec3 *);
extern void actor_set_action(void *, signed char, signed char);

void actor_anim48_rise_tick(RiseActor *p)
{
    if ((unsigned char)anim_channels_update_playback((Actor *)p)) {
        p->phase++;
        actor_set_animation_pair((Actor *)p, -1, 4, 48, -1, 4, 48);
        p->models[0]->width = p->models[0]->height = 5.0f;
        p->models[1]->width = p->models[1]->height = 5.0f;
        return;
    }
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_anim52_fall_land_tick(RiseActor *p)
{
    anim_channels_update_playback((Actor *)p);
    if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
        p->phase++;
        actor_set_animation_pair((Actor *)p, -1, 4, 52, -1, 4, 52);
        smoke_puff_spawn_double_player_ring(p->player, &p->position);
        return;
    }
    anim_apply_root_motion_delta((Actor *)p);
    vector3_add_in_place(&p->position, &p->velocity);
    vector3_add_in_place(&p->velocity, &p->acceleration);
}

void actor_action14_land_finish(RiseActor *p)
{
    if ((unsigned char)anim_channels_update_playback((Actor *)p)) {
        p->landed = 1;
        actor_set_action(p, 14, p->landed);
    }
}

void actor_pair_rise_land_dispatch(Actor *p)
{
    switch (p->phase) {
    case 0:
        actor_pair_link_mode_two_partner(p);
        break;
    case 1:
        actor_pair_launch_with_blend_reset(p);
        break;
    case 2:
        actor_anim48_rise_tick((RiseActor *)p);
        break;
    case 3:
        actor_anim52_fall_land_tick((RiseActor *)p);
        break;
    case 4:
        actor_action14_land_finish((RiseActor *)p);
        break;
    }
}

#define Actor FallActor
#define Animation FallAnimation
typedef struct {
    char pad[0x8c];
    float frame;
    char pad90[4];
    float blend94, blend98;
} Animation;
typedef struct Actor Actor;
struct Actor {
    signed char tag, player;
    char pad2[18];
    signed char state, phase;
    char pad22[8];
    short owner, zero;
    char pad34[40 - 34];
    Vec3 position;
    char pad52[80 - 52];
    float vy;
    char pad84[92 - 84];
    float ay;
    char pad96[0x118 - 96];
    Animation *model;
    Animation *model2;
    char pad288[0x12e - 288];
    short flags;
    char pad304[0x372c - 304];
    signed char hold;
    char pad372d[0x374b - 0x372d];
    signed char request;
    char pad374c[0x3770 - 0x374c];
    Actor *partner;
    char pad3774[0x37a0 - 0x3774];
    float launch;
    char pad37a4[0x3830 - 0x37a4];
    short request_flags;
};
extern void player_hit_apply_row_damage_only(void *, int, char *);
typedef struct {
    char pad[0x3938];
} Player;
extern Player player_table[];
extern char *actor_partner_landing_hit_rows[];
void actor_link_partner_or_reset(Actor *e)
{
    if (e->partner->state != 2) {
        actor_return_to_neutral(e);
    } else {
        anim_channels_update_playback(e);
        anim_apply_root_motion_delta(e);
        e->partner->partner = e;
        e->owner = e->partner->player;
        e->zero = 0;
    }
}

void actor_wait_animation_then_fall(Actor *e)
{
    if ((unsigned char)anim_channels_update_playback(e)) {
        e->vy = -23.0f;
        e->ay = e->launch;
        ++e->phase;
        return;
    }
    anim_apply_root_motion_delta(e);
    if (e->model->frame < 30.0f) {
        e->request_flags = e->flags & (-16);
        e->request = 1;
    }
}

void actor_partner_fall_land_tick(Actor *e)
{
    int landing;
    anim_channels_update_playback(e);
    if (!(e->vy > 0.0f) && (landing = actor_landing_check(e, 0, 0)) != 0) {
        if (landing == 2) {
            actor_set_action(e, 6, 0);
            return;
        }
        player_hit_apply_row_damage_only(&player_table[e->owner], e->player,
                                         actor_partner_landing_hit_rows[0] + 900);
        e->phase++;
        actor_set_animation_pair(e, -1, 4, 42, -1, 4, 42);
        {
            Vec3 *position = &e->position;
            e->model->blend94 = e->model->blend98 = 5.0f;
            e->model2->blend94 = e->model2->blend98 = 5.0f;
            smoke_puff_spawn_double_player_ring(e->player, position);
        }
        return;
    }
    e->position.y += e->vy;
    e->vy += e->ay;
}

void actor_partner_fall_finish(Actor *e)
{
    if ((unsigned char)anim_channels_update_playback(e)) {
        e->hold = 0;
        actor_set_action(e, 14, e->hold);
    }
}

void actor_partner_fall_dispatch(Actor *e)
{
    switch (e->phase) {
    case 0:
        actor_link_partner_or_reset(e);
        break;
    case 1:
        actor_wait_animation_then_fall(e);
        break;
    case 2:
        actor_partner_fall_land_tick(e);
        break;
    case 3:
        actor_partner_fall_finish(e);
        break;
    }
}

typedef struct {
    char pad0[6];
    short flags;
    char pad8[0x84 - 8];
    float scale_x, scale_y, scale_z;
} ModelPart;
typedef struct {
    ModelPart part[30];
} ModelBank;
typedef struct GrabActor {
    signed char tag, player;
    char pad2[19];
    signed char phase, step, sub;
    char pad18[4];
    unsigned short timer;
    char pad1e[10];
    Vec3 position;
    int rot[3];
    char pad40[12];
    Vec3 velocity, acceleration;
    char pad64[0x118 - 0x64];
    Model *models[2];
    char pad120[0x12e - 0x120];
    short facing;
    char pad130;
    signed char hit;
    char pad132[3];
    signed char cue;
    char pad136[0x468 - 0x136];
    ModelBank banks[2];
    char padBanks[0x371a - 0x468 - 0x10e0 * 2];
    signed char form;
    char pad371b;
    signed char alternate;
    char pad371d[0x3728 - 0x371d];
    signed char state;
    char pad3729;
    signed char combo;
    char pad372b[0x374b - 0x372b];
    signed char coupled;
    char pad374c[0x3768 - 0x374c];
    struct GrabActor *item;
    char pad376c[0x3830 - 0x376c];
    short throw_facing;
} GrabActor;

extern float actor_part_scale_ramp_rates[];
extern float actor_ballistic_leap_params[];
extern void actor_item_grab_begin(GrabActor *);
extern int item_check_player_interaction(GrabActor *, int, GrabActor *);
extern int vec_heading_toward(Vec3 *, Vec3 *);
extern int actor_heading_to_goal_point(GrabActor *);
extern void actor_apply_uniform_model_scale(GrabActor *, float);
extern void actor_select_player_animation(GrabActor *, int);
extern void actor_launch_ballistic_to_actor(GrabActor *, float, float, float, float);
extern void player_sfx_play_footstep_variant(int, int);
extern int actor_find_tagged_opponent_b(GrabActor *);
extern int actor_check_tagged_opponent_grab(GrabActor *);
extern void player_env_cue_play_bank0(int, int);
extern void smoke_puff_spawn_at_position(int, Vec3 *, int);

void actor_pair_rise_or_fall_dispatch(GrabActor *p)
{
    if (p->sub) {
        switch (p->state) {
        case 0:
        default:
            actor_partner_fall_dispatch((void *)p);
            break;
        }
    } else {
        switch (p->state) {
        case 0:
        default:
            actor_pair_rise_land_dispatch((void *)p);
            break;
        }
    }
}

void actor_pose_anim6_play_once(GrabActor *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        actor_set_mirrored_anim_pair((void *)p, p->player, 6, 0);
        RESET_BLENDS(p);
        break;
    case 1:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        break;
    }
}

#define RAMP_PART(p) ((ModelPart *)((char *)&(p)->banks[(p)->form] + 0x480))
void actor_part_scale_ramp_anim(GrabActor *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        actor_set_mirrored_anim_pair((void *)p, p->player, 6, 1);
        RESET_BLENDS(p);
        p->acceleration.x = 0.0f;
        RAMP_PART(p)->flags = 31;
        RAMP_PART(p)->scale_x = 1.0f;
        RAMP_PART(p)->scale_y = 1.0f;
        RAMP_PART(p)->scale_z = 1.0f;
        break;
    case 1:
        if (anim_channels_update_playback(p)) {
            actor_return_to_neutral(p);
            return;
        }
        if (!(p->models[0]->frame > 32.0f))
            p->acceleration.x =
                (actor_part_scale_ramp_rates[1] - actor_part_scale_ramp_rates[0]) / 32.0f;
        else if (!(p->models[0]->frame > 43.0f))
            p->acceleration.x =
                (actor_part_scale_ramp_rates[2] - actor_part_scale_ramp_rates[1]) / 11.0f;
        else if (!(p->models[0]->frame > 54.0f))
            p->acceleration.x =
                (actor_part_scale_ramp_rates[3] - actor_part_scale_ramp_rates[2]) / 11.0f;
        else if (!(p->models[0]->frame > 67.0f))
            p->acceleration.x =
                (actor_part_scale_ramp_rates[4] - actor_part_scale_ramp_rates[3]) / 13.0f;
        else if (!(p->models[0]->frame > 68.0f))
            p->acceleration.x =
                (actor_part_scale_ramp_rates[5] - actor_part_scale_ramp_rates[4]) / 1.0f;
        else
            p->acceleration.x =
                (actor_part_scale_ramp_rates[6] - actor_part_scale_ramp_rates[5]) / 1.0f;
        if (!(p->models[0]->frame < 69.0f))
            RAMP_PART(p)->scale_x = 1.0f;
        else
            RAMP_PART(p)->scale_x += p->acceleration.x;
        break;
    }
}

void actor_pose_anim6_dispatch(GrabActor *p)
{
    if (p->sub)
        actor_pose_anim6_play_once(p);
    else
        actor_part_scale_ramp_anim(p);
}

void actor_variant_anim6_start_and_play(GrabActor *p)
{
    switch (p->phase) {
    case 0:
        if (p->alternate) {
            switch (p->sub) {
            case 0:
                actor_set_animation_pair(p, p->player, 6, 10, p->player, 6, 10);
                break;
            case 1:
                actor_set_animation_pair(p, p->player, 6, 10, p->player, 6, 10);
                break;
            case 2:
                actor_set_animation_pair(p, p->player, 6, 8, p->player, 6, 8);
                break;
            case 3:
                actor_set_animation_pair(p, p->player, 6, 8, p->player, 6, 8);
                break;
            }
        } else {
            switch (p->sub) {
            case 0:
                actor_set_animation_pair(p, p->player, 6, 14, p->player, 6, 14);
                break;
            case 1:
                actor_set_animation_pair(p, p->player, 6, 15, p->player, 6, 15);
                break;
            case 2:
                actor_set_animation_pair(p, p->player, 6, 4, p->player, 6, 4);
                break;
            case 3:
                actor_set_animation_pair(p, p->player, 6, 17, p->player, 6, 17);
                break;
            }
        }
        RESET_BLENDS(p);
        p->phase++;
    case 1:
        anim_channels_update_playback(p);
    }
}

void actor_ballistic_leap_begin(GrabActor *p)
{
    if (p->alternate) {
        actor_set_mirrored_anim_pair((void *)p, p->player, 2, 26);
    } else {
        actor_set_mirrored_anim_pair((void *)p, p->player, 2, 30);
        actor_apply_uniform_model_scale(p, actor_ballistic_leap_params[2]);
        actor_select_player_animation(p, 40);
    }
    anim_channels_update_playback(p);
    p->rot[1] = actor_heading_to_goal_point(p);
    actor_launch_ballistic_to_actor(p, actor_ballistic_leap_params[0],
                                    actor_ballistic_leap_params[1], 800.0f, 100.0f);
    player_sfx_play_footstep_variant(p->player, 1);
}

void actor_ballistic_leap_tick(GrabActor *p)
{
    int n;
    int large;
    switch (p->sub) {
    case 0:
        anim_channels_update_playback(p);
        if (p->hit && actor_find_tagged_opponent_b(p)) {
            p->hit = 0;
            if ((n = actor_check_tagged_opponent_grab(p)) != 0) {
                p->combo = n - 1;
                p->state = 0;
                actor_set_action(p, 33, 0);
                return;
            }
        }
        if (!(p->velocity.y > 0.0f) && actor_landing_check(p, 0, 0)) {
            p->sub++;
            if (p->alternate) {
                actor_set_mirrored_anim_pair((void *)p, p->player, 0, 39);
                p->models[0]->blend94 = p->models[0]->blend98 = 5.0f;
                p->models[1]->blend94 = p->models[1]->blend98 = 5.0f;
                large = 1;
            } else {
                actor_set_mirrored_anim_pair((void *)p, p->player, 2, 13);
                player_env_cue_play_bank0(p->player, 0);
                large = 0;
            }
            smoke_puff_spawn_at_position(p->player, &p->position, large);
            return;
        }
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->acceleration);
        break;
    case 1:
        if (!p->alternate) {
            n = (int)p->models[0]->frame;
            switch (n) {
            case 0:
                player_env_cue_play_bank0(p->player, p->cue);
                break;
            }
        }
        if (anim_channels_update_playback(p))
            actor_return_to_neutral(p);
        break;
    }
}

void actor_item_pickup_face_begin(GrabActor *p)
{
    if (p->alternate) {
        actor_item_grab_begin(p);
    } else {
        if (p->item) {
            if (item_check_player_interaction(p->item, 3, p)) {
                p->rot[1] = vec_heading_toward(&p->position, &p->item->position);
                p->position.x = p->item->position.x;
                p->position.z = p->item->position.z;
            }
        }
        p->throw_facing = p->facing ^ 64;
        p->coupled = 1;
        actor_set_mirrored_anim_pair((void *)p, -1, 2, 30);
        p->timer = 20;
    }
}
