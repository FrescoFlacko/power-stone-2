/* @unit 0c091084-0c091ed8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
extern signed char game_settings;
extern float stage_fall_out_y;
extern char actor_move6_variant_cues[];
extern const char actor_scripted_variant_query_a[];
extern const char actor_scripted_variant_query_b[];
#define B(p, o) (*(signed char *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

struct Actor;
extern void effect_spawn_owner_debris_tumble(struct Actor *);
extern void action_orbit_shard_spawn(struct Actor *);
extern void actor_move_cue_apply_flags(struct Actor *, char *, int, char *);
extern void effect_spawn_spinning_drop(struct Actor *);
extern void hand_flame_effect_spawn(struct Actor *);
extern void actor_set_animation_pair(struct Actor *, int, int, int, int, int, int);
extern unsigned char anim_channels_update_playback(struct Actor *);
extern void effect_spawn_joint_puff_emitter(struct Actor *, int);
/* This caller passes actor and a ROM descriptor even though the predicate ignores both. */
extern int actor_predicate_always_true(char *, const void *);

typedef ModelBlend Node;
typedef struct Actor Actor;
struct Actor {
    char pad_0[1];
    signed char player; /* 0x01 */
    char pad_2[18];
    signed char kind; /* 0x14 */
    signed char substep; /* 0x15 */
    signed char phase; /* 0x16 */
    signed char step; /* 0x17 */
    signed char mode; /* 0x18 */
    signed char field_19;
    char pad_1a[2];
    short timer; /* 0x1c */
    short timer2; /* 0x1e */
    short field_20; /* 0x20 */
    short field_22; /* 0x22 */
    char pad_24[4];
    Vec3 position; /* 0x28 */
    int rotation[3]; /* 0x34 */
    char pad_40[12];
    Vec3 velocity; /* 0x4c */
    Vec3 acceleration; /* 0x58 */
    char pad_64[0x118 - 0x64];
    Node *nodes[2]; /* 0x118 */
    char pad_120[0x12e - 0x120];
    short facing; /* 0x12e */
    char pad_130;
    signed char pending; /* 0x131 */
    char pad_132[0x168 - 0x132];
    float floor;
    char pad_16c[0x17c - 0x16c];
    float field_17c; /* 0x17c */
    char pad_180[0x445 - 0x180];
    signed char flag_445; /* 0x445 */
    signed char flag_446; /* 0x446 */
    signed char flag_447; /* 0x447 */
    char pad_448[0x371a - 0x448];
    signed char airborne; /* 0x371a */
    char pad_371b[0x3728 - 0x371b];
    signed char field_3728; /* 0x3728 */
    char pad_3729;
    signed char field_372a; /* 0x372a */
    char pad_372b[0x3746 - 0x372b];
    signed char field_3746; /* 0x3746 */
    char pad_3747[0x374a - 0x3747];
    signed char field_374a; /* 0x374a */
    signed char active; /* 0x374b */
    char pad_374c[0x375a - 0x374c];
    signed char mode_375a; /* 0x375a */
    char pad_375b[0x3770 - 0x375b];
    struct Actor *partner; /* 0x3770 */
    char pad_3774[0x37a4 - 0x3774];
    float fall_speed; /* 0x37a4 */
    char pad_37a8[0x380c - 0x37a8];
    Vec3 goal; /* 0x380c */
    char pad_3818[0x3830 - 0x3818];
    short throw_facing; /* 0x3830 */
};

void actor_move6_followup_begin(Actor *actor)
{
    actor_set_animation_pair(actor, actor->player, 6, 6, actor->player, 6, 6);
    actor->flag_446 = 0;
    actor->flag_447 = 1;
    actor->field_20 = 0;
    actor->field_22 = 0;
    actor->nodes[0]->blend9c = actor->nodes[0]->blenda0 = actor->nodes[1]->blend9c =
        actor->nodes[1]->blenda0 = 1.0f;
    actor->nodes[0]->blend94 = actor->nodes[1]->blend94 = actor->nodes[0]->blend98 =
        actor->nodes[1]->blend98 = 1.0f;
    ++actor->phase;
}

typedef struct {
    unsigned char payload[3];
} MoveFrameEntry;
extern MoveFrameEntry actor_move6_followup_cues[];

void actor_move6_followup_tick(Actor *actor)
{
    ++actor->field_20;
    actor_move_cue_apply_flags(actor, (char *)(&actor_move6_followup_cues[actor->field_22]),
                               actor->field_20, (char *)(&actor->field_22));
    if (actor->field_20 == 21)
        effect_spawn_joint_puff_emitter(actor, 78);
    if ((unsigned char)anim_channels_update_playback(actor))
        ++actor->substep;
}

void actor_move6_followup_dispatch(Actor *object)
{
    switch (object->phase) {
    case 0:
        actor_move6_followup_begin(object);
        break;
    case 1:
        actor_move6_followup_tick(object);
        break;
    }
}

void actor_move6_variant_sequence(Actor *e)
{
    int i;
    int mode;
    switch (e->substep) {
    case 0:
        switch (e->step) {
        case 0:
            if (!e->airborne) {
                actor_set_animation_pair(e, e->player, 6, 2, e->player, 6, 2);
                e->flag_447 = 1;
                action_orbit_shard_spawn(e);
                for (i = 12; i != 0; --i)
                    effect_spawn_owner_debris_tumble(e);
            } else
                actor_set_animation_pair(e, e->player, 6, 13, e->player, 6, 13);
            break;
        case 1:
            if (!e->airborne) {
                actor_set_animation_pair(e, e->player, 6, 3, e->player, 6, 3);
                e->flag_446 = 3;
                e->flag_447 = 2;
                ((signed char(*)[0x10e0])((char *)e + 0x468))[e->airborne][0] = 0;
                i = 12;
                while (i != 0) {
                    effect_spawn_owner_debris_tumble(e);
                    --i;
                }
            } else
                actor_set_animation_pair(e, e->player, 6, 13, e->player, 6, 13);
            break;
        case 2:
            actor_set_animation_pair(e, e->player, 6, 4, e->player, 6, 4);
            e->flag_447 = 1;
            break;
        default:
            actor_set_animation_pair(e, e->player, 6, 5, e->player, 6, 5);
            e->flag_447 = 1;
            break;
        }
        *((signed char *)(((char *)e) + 0x738)) = 1;
        *((signed char *)(((char *)e) + 0x1818)) = 1;
        e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
            1.0f;
        e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
            1.0f;
        ++e->substep;
        e->field_19 = 0;
        e->field_20 = 0;
        e->field_22 = 0;
    case 1:
        anim_channels_update_playback(e);
        ++e->field_20;
        mode = game_settings;
        switch (e->step) {
        case 0:
            if (e->airborne == 0) {
                actor_move_cue_apply_flags(e, actor_move6_variant_cues + (e->field_22 * 3),
                                           e->field_20, (char *)(&e->field_22));
                return;
            }
            if (e->field_20 == 30)
                effect_spawn_spinning_drop(e);
            break;
        case 1:
            if (e->airborne == 0) {
                if ((e->field_20 == 159) && (mode != 3)) {
                    if (e->airborne == 0)
                        *((float *)(((char *)e) + 0xa94)) = 0.0f;
                    else
                        *((float *)(((char *)e) + 0x19c4)) = 0.0f;
                }
            } else if (e->field_20 == 30)
                effect_spawn_spinning_drop(e);
            break;
        case 2:
            if (e->field_20 == 34) {
                if (mode != 3)
                    hand_flame_effect_spawn(e);
                if (e->airborne == 0)
                    *((signed char *)(((char *)e) + 0x738)) = 0;
                else
                    *((signed char *)(((char *)e) + 0x1818)) = 0;
            }
            break;
        }
        break;
    }
}

int actor_choose_scripted_variant(Actor *actor)
{
    if (actor_predicate_always_true((char *)actor, actor_scripted_variant_query_b)) {
        return 0x1;
    }
    if (actor_predicate_always_true((char *)actor, actor_scripted_variant_query_a)) {
        return 0x0;
    }
    return 0x63;
}

void actor_sync_lower_height(Actor *a, Actor *b)
{
    float x, y, cutoff = stage_fall_out_y;
    if (cutoff > a->floor)
        x = a->position.y;
    else
        x = a->floor;
    if (cutoff > b->floor)
        y = b->position.y;
    else
        y = b->floor;
    if (y < x)
        x = y;
    a->position.y = x;
    b->position.y = x;
}

typedef struct {
    int frame, type;
} MoveEvent;
typedef struct {
    char pad[0xc4];
    char *part_c4;
    char pad_c8[4];
    char *part_cc;
    char pad_d0[4];
    char *part_d4;
    char pad_d8[0x1c];
    char *part_f4;
    char pad_f8[0x3938 - 0xf8];
} PlayerSlot;
typedef struct {
    char pad[0x8c];
    int *value;
} Resource;
extern MoveEvent actor_move6_partner_throw_events[];
extern GamePlayer player_table[];
#define player_table ((PlayerSlot *)player_table) /* this unit's view */
extern Resource *player_effect_model_banks[];
extern char game_effect_0c1c5f68[], game_effect_0c1c5f74[], game_effect_0c1c5f80[],
    game_effect_0c1c5f8c[];
extern void player_sfx_play(int, int);
extern void player_sfx_play_mapped(int, int);
extern void player_voice_play(Actor *, int);
extern void actor_place_attached_in_front(Actor *, signed char, float);
extern void actor_return_to_neutral(Actor *);
extern void anim_apply_root_motion_delta(Actor *);
extern int actor_landing_check(Actor *, int, int);
extern void actor_snap_to_ground_shape(Actor *);
extern void actor_integrate_fall_height(Actor *);
extern void matrix_extract_origin_thunk(char *, Vec3 *);
extern void effect_particle_burst_at_transform(Vec3 *, int *, int, int);
extern void actor_hit_apply_partner_by_index(Actor *, int);
extern void actor_hit_launch_partner_by_index(Actor *, int);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void actor_set_action(Actor *, int, int);
extern void actor_spawn_heavy_landing_effect(Actor *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void render_spawn_colored_attachment_effect(signed char, signed char, signed char,
                                                   signed char, short, signed char, char *, char *);
extern void render_spawn_model_attachment_effect(signed char, signed char, signed char, int, short,
                                                 signed char, char *, char *);

void actor_move6_partner_throw_begin(Actor *e)
{
    actor_set_animation_pair(e, e->player, 5, 2, e->player, 5, 2);
    e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
        1.0f;
    e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
        1.0f;
    actor_set_animation_pair(e->partner, -1, 5, 1, -1, 5, 1);
    e->partner->nodes[0]->blend9c = e->partner->nodes[0]->blenda0 = e->partner->nodes[1]->blend9c =
        e->partner->nodes[1]->blenda0 = 1.0f;
    e->partner->nodes[0]->blend94 = e->partner->nodes[1]->blend94 = e->partner->nodes[0]->blend98 =
        e->partner->nodes[1]->blend98 = 1.0f;
    e->partner->flag_445 = 1;
    e->partner->flag_446 = 1;
    e->partner->flag_447 = 1;
    e->flag_447 = 1;
    player_sfx_play(e->partner->player, 24);
    actor_place_attached_in_front(e, 0, 120.0f);
    actor_sync_lower_height(e, e->partner);
    e->partner->throw_facing = e->partner->facing ^ 15;
    e->partner->active = 1;
    e->timer = 0;
    e->timer2 = 0;
    ++e->substep;
}

void actor_move6_partner_throw_tick(Actor *e)
{
    Vec3 position;
    int landing;
    if (anim_channels_update_playback(e)) {
        actor_return_to_neutral(e);
        e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
            1.0f;
        e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
            1.0f;
        return;
    }
    anim_apply_root_motion_delta(e);
    landing = actor_landing_check(e, 0, 0);
    if (landing == 2) {
        actor_snap_to_ground_shape(e);
        e->velocity.y = 0.0f;
        e->fall_speed = 0.0f;
    } else
        actor_integrate_fall_height(e);
    ++e->timer;
    if (e->timer == actor_move6_partner_throw_events[e->timer2].frame) {
        switch (actor_move6_partner_throw_events[e->timer2].type) {
        case 0:
            matrix_extract_origin_thunk(player_table[e->partner->player].part_d4 + 40, &position);
            player_sfx_play_mapped(e->partner->player, 7);
            player_sfx_play(e->player, 20);
            player_voice_play(e, 0);
            break;
        case 1:
            matrix_extract_origin_thunk(player_table[e->partner->player].part_c4 + 40, &position);
            player_sfx_play_mapped(e->partner->player, 7);
            player_sfx_play(e->player, 20);
            player_voice_play(e, 0);
            break;
        case 2:
            matrix_extract_origin_thunk(player_table[e->partner->player].part_cc + 40, &position);
            player_sfx_play_mapped(e->partner->player, 7);
            player_sfx_play(e->player, 20);
            player_voice_play(e, 0);
            break;
        }
        effect_particle_burst_at_transform(&position, e->rotation, e->player, 5);
        actor_hit_apply_partner_by_index(e, 48);
        ++e->timer2;
    }
    if (e->timer == 41)
        player_voice_play(e->partner, 3);
    else if (e->timer == 69)
        player_voice_play(e->partner, 4);
    else if (e->timer == 96)
        player_voice_play(e->partner, 3);
    if (e->timer == 138) {
        matrix_extract_origin_thunk(player_table[e->partner->player].part_cc + 40, &position);
        effect_particle_burst_at_transform(&position, e->rotation, e->player, 5);
        e->partner->flag_445 = 1;
        player_sfx_play_mapped(e->partner->player, 10);
        actor_hit_apply_partner_by_index(e, 49);
        actor_hit_launch_partner_by_index(e, 49);
    }
    if (e->timer == 1) {
        matrix_extract_origin_thunk(player_table[e->player].part_f4 + 40, &position);
        effect_particle_burst_at_transform(&position, e->rotation, e->player, 1);
        player_sfx_play_mapped(e->partner->player, 6);
    }
    if (e->timer == 36) {
        if (!e->airborne)
            render_spawn_colored_attachment_effect(e->player, 1, 5, 1, 124, 66,
                                                   game_effect_0c1c5f68, game_effect_0c1c5f74);
        else
            render_spawn_model_attachment_effect(e->player, 1, 5,
                                                 *player_effect_model_banks[e->player]->value, 124,
                                                 66, game_effect_0c1c5f80, game_effect_0c1c5f8c);
    }
}

void actor_move6_partner_throw_dispatch(Actor *e)
{
    switch (e->substep) {
    case 0:
        break;
    default:
        if (e->timer >= 138)
            goto run;
        break;
    }
    if (e->partner == 0) {
        actor_return_to_neutral(e);
        return;
    }
run:
    switch (e->substep) {
    case 0:
        actor_move6_partner_throw_begin(e);
        break;
    default:
        actor_move6_partner_throw_tick(e);
        break;
    }
}

void actor_partner_slam_throw_begin(Actor *e)
{
    actor_set_animation_pair(e, e->player, 2, 12, e->player, 2, 12);
    e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c = e->nodes[1]->blenda0 =
        1.0f;
    e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 = e->nodes[1]->blend98 =
        1.0f;
    actor_set_animation_pair(e->partner, -1, 5, 38, -1, 5, 38);
    e->partner->nodes[0]->blend9c = e->partner->nodes[0]->blenda0 = e->partner->nodes[1]->blend9c =
        e->partner->nodes[1]->blenda0 = 1.0f;
    e->partner->nodes[0]->blend94 = e->partner->nodes[1]->blend94 = e->partner->nodes[0]->blend98 =
        e->partner->nodes[1]->blend98 = 1.0f;
    e->partner->flag_446 = 1;
    e->partner->flag_447 = 1;
    e->partner->flag_445 = 1;
    e->partner->field_3728 = e->field_3728;
    actor_sync_lower_height(e, e->partner);
    e->partner->velocity.x = e->partner->velocity.z = 0.0f;
    e->partner->velocity.y = -10.0f;
    actor_place_attached_in_front(e, 0, 100.0f);
    e->partner->throw_facing = e->partner->facing ^ 15;
    e->partner->active = 1;
    e->partner->phase = 0;
    ++e->phase;
    e->timer = 0;
}

void actor_partner_slam_throw_tick(Actor *e)
{
    anim_channels_update_playback(e);
    anim_apply_root_motion_delta(e);
    ++e->timer;
    if (e->timer == 28)
        player_sfx_play_mapped(e->partner->player, 10);
    if (e->timer == 33)
        player_voice_play(e->partner, 3);
    if (e->timer == 49) {
        ++e->partner->phase;
        actor_hit_apply_partner_by_index(e, 52);
        camera_all_slots_start_shake(2, 20, 1024, 15, 0);
    }
    if (e->timer == 72) {
        e->velocity.z = 0.0f;
        e->velocity.x = 0.0f;
        e->acceleration.z = 0.0f;
        e->acceleration.x = 0.0f;
        ++e->phase;
    }
}

void actor_partner_slam_throw_land_tick(Actor *e)
{
    int landing;
    landing = actor_landing_check(e, 0, 0);
    if (landing) {
        e->velocity.y = 0.0f;
        if (landing == 2)
            actor_snap_to_ground_shape(e);
    }
    vector3_add_in_place(&e->position, &e->velocity);
    vector3_add_in_place(&e->velocity, &e->acceleration);
    if (anim_channels_update_playback(e)) {
        actor_return_to_neutral(e);
        return;
    }
    anim_apply_root_motion_delta(e);
}

void actor_partner_slam_throw_dispatch(Actor *e)
{
    if (e->phase < 2 && e->partner == 0) {
        actor_return_to_neutral(e);
        return;
    }
    switch (e->phase) {
    case 0:
        actor_partner_slam_throw_begin(e);
        break;
    case 1:
        actor_partner_slam_throw_tick(e);
        break;
    default:
        actor_partner_slam_throw_land_tick(e);
        break;
    }
}

void actor_partner_throw_variant_dispatch(Actor *e)
{
    switch (e->field_3728) {
    case 0:
        actor_move6_partner_throw_dispatch(e);
        break;
    case 3:
        actor_partner_slam_throw_dispatch(e);
        break;
    default:
        actor_move6_partner_throw_dispatch(e);
        break;
    }
    e->partner = 0;
}

void actor_thrown_follow_thrower_root_motion(Actor *e)
{
    anim_channels_update_playback(e);
    anim_apply_root_motion_delta(e->partner);
}

void actor_thrown_launch_fall_states(Actor *e)
{
    switch (e->mode) {
    case 0:
        e->velocity.z = 0.0f;
        e->velocity.x = 0.0f;
        e->acceleration.z = 0.0f;
        e->acceleration.x = 0.0f;
        e->velocity.y = 14.0f;
        e->acceleration.y = -1.0f;
        e->field_20 = 0;
        ++e->mode;
        break;
    case 1:
        vector3_add_in_place(&e->position, &e->velocity);
        vector3_add_in_place(&e->velocity, &e->acceleration);
        anim_channels_update_playback(e);
        if (++e->field_20 >= 26) {
            e->velocity.y = -30.0f;
            ++e->mode;
            e->field_20 = 2;
        }
        break;
    case 2:
        --e->field_20;
        if (e->field_20 == 0) {
            e->velocity.y = -30.0f;
            ++e->mode;
        }
        break;
    case 3:
        anim_channels_update_playback(e);
        vector3_add_in_place(&e->position, &e->velocity);
        if (actor_landing_check(e, 0, 0) || e->position.y < e->partner->floor) {
            actor_set_animation_pair(e, -1, 4, 52, -1, 4, 52);
            e->nodes[0]->blend9c = e->nodes[0]->blenda0 = e->nodes[1]->blend9c =
                e->nodes[1]->blenda0 = 1.0f;
            e->nodes[0]->blend94 = e->nodes[1]->blend94 = e->nodes[0]->blend98 =
                e->nodes[1]->blend98 = 1.0f;
            actor_spawn_heavy_landing_effect(e);
            ++e->mode;
        }
        break;
    case 4:
        if (anim_channels_update_playback(e))
            ++e->mode;
        anim_apply_root_motion_delta(e);
    case 5:
        if (e->partner->kind != 2)
            actor_set_action(e, 14, 1);
        return;
    }
    if (e->partner->kind != 2)
        actor_return_to_neutral(e);
}

void actor_thrown_knockdown_states(Actor *e)
{
    int landing;
    e->field_374a = 0;
    switch (e->phase) {
    case 0:
        anim_channels_update_playback(e);
        anim_apply_root_motion_delta(e);
        break;
    case 1:
        actor_spawn_heavy_landing_effect(e);
        actor_set_animation_pair(e, -1, 4, 79, -1, 4, 79);
        ++e->phase;
    case 2:
        landing = actor_landing_check(e, 0, 0);
        if (landing) {
            if (landing == 2)
                actor_snap_to_ground_shape(e);
        } else
            vector3_add_in_place(&e->position, &e->velocity);
        if (anim_channels_update_playback(e)) {
            actor_set_action(e, 14, 1);
            return;
        }
        anim_apply_root_motion_delta(e);
        break;
    }
}

void actor_thrown_victim_dispatch(Actor *e)
{
    if (e->partner == 0 || e->partner->kind != 2) {
        actor_return_to_neutral(e);
        return;
    }
    switch (e->field_3728) {
    case 0:
    case 1:
        actor_thrown_follow_thrower_root_motion(e);
        break;
    case 2:
        actor_thrown_launch_fall_states(e);
        break;
    default:
        actor_thrown_knockdown_states(e);
        break;
    }
    e->partner->partner = e;
}
