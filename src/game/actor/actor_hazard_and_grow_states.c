/* @unit 0c06dcfc-0c06e974 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef unsigned char Object;
typedef Vec3 CanonVec3;
extern int anim_channels_update_playback(void *);
extern void anim_apply_root_motion_delta(void *);
extern void actor_set_animation_pair(void *, int, int, int, int, int, int);
extern void actor_set_action(void *, int, int);
extern void actor_return_to_neutral(void *);
extern void vector3_add_in_place(CanonVec3 *, CanonVec3 *);
extern int actor_landing_check(void *, int, int);
extern float math_sin_angle16(int);
extern int actor_snap_floor_height_ahead(void *);
extern void actor_play_slot_animation(void *, int);
extern void actor_stick_ground_move(void *, int);
extern void actor_spawn_heavy_landing_effect(void *);
extern void actor_clear_valid_unless_subtype32(void *);
extern void effect_spawn_pop_shrink(void *, int);
extern void player_hit_apply_suppressed_damage(void *, int, Object *);
extern void actor_hit_start_vibration(void *);
extern void actor_grab_hand_point_cue_tick(void *);
extern int round_is_active_stage_three(void);
extern void actor_release_held_stones(void *, int, int);
extern void player_voice_play(void *, int);
extern int actor_update_animation_flags(void *);
extern char *player_hit_row_tables[];
#define player_hit_row_tables ((Object **)player_hit_row_tables) /* this unit's view */
typedef struct {
    unsigned char pad_0[1];
    signed char field_1;
    unsigned char pad_2[19];
    signed char phase;
    unsigned char pad_16[6];
    short timer;
    short field_1e;
    unsigned char pad_20[44];
    CanonVec3 velocity;
    CanonVec3 acceleration;
    unsigned char pad_64[180];
    Object *field_118;
    Object *field_11c;
} FallenActorBody;
extern float math_cos_angle16(int);
typedef struct {
    unsigned char pad_0[1];
    signed char field_1;
    unsigned char pad_2[19];
    signed char phase;
    signed char subphase;
    signed char step;
    unsigned char pad_18[4];
    short timer;
    unsigned char pad_1e[10];
    CanonVec3 position;
    unsigned char pad_34[4];
    int field_38;
    unsigned char pad_3c[4];
    CanonVec3 scale;
    CanonVec3 velocity;
    CanonVec3 acceleration;
    unsigned char pad_64[202];
    short field_12e;
    unsigned char pad_130[5];
    signed char field_135;
    unsigned char pad_136[42];
    float field_160;
    unsigned char pad_164[4];
    float field_168;
    unsigned char pad16c[0x3740 - 0x16c];
    unsigned char tail_pad0[10];
    signed char frames;
    signed char launch_hold;
    unsigned char tail_padc[1];
    signed char impact_slot;
    unsigned char tail_pade[8];
    signed char done;
    unsigned char tail_pad17[53];
    float model_scale;
    unsigned char tail_pad50[158];
    short hold_382e;
    short mask;
    unsigned char tail_padf2[30];
    int spin;

} ActionActor;

typedef struct CanonActor {
    unsigned char pad0[2];
    signed char kind;
    unsigned char pad3[0x12];
    signed char phase;
    unsigned char pad16[6];
    short timer;
    unsigned char pad1e[10];
    CanonVec3 position;
    unsigned char pad34[0x18];
    CanonVec3 velocity;
    CanonVec3 acceleration;
    unsigned char pad64[0x36d1];
    unsigned char level_3735;
    unsigned char pad3736[0x14];
    signed char frames;
    unsigned char pad374b[0xe3];
    short hold_382e;
} CanonActor;
extern void (*const actor_special_followup_handlers[])(CanonActor *);
extern void (*const actor_special_mode_handlers[])(CanonActor *);

void actor_hazard_action_phase_dispatch(ActionActor *actor)
{
    actor->frames = 10;
    actor->hold_382e = 0;
    switch (actor->phase) {
    case 0:
        switch (actor->subphase) {
        case 0:
            if ((--actor->timer) == 0 || !actor_landing_check(actor, 0, 0)) {
                actor_play_slot_animation(actor, 6);
                actor->velocity.y = 40.0f;
                actor->acceleration.y = -2.0f;
                actor->subphase++;
            }
            actor_snap_floor_height_ahead(actor);
            anim_channels_update_playback(actor);
            vector3_add_in_place(&actor->position, &actor->velocity);
            return;
        case 1:
            anim_channels_update_playback(actor);
            vector3_add_in_place(&actor->position, &actor->velocity);
            vector3_add_in_place(&actor->velocity, &actor->acceleration);
            if (-30.0f > actor->velocity.y)
                actor->velocity.y = -30.0f;
        }
        return;
    case 1:
        switch (actor->subphase) {
        case 0:
            switch (actor->step) {
            case 0:
                if (actor->field_168 + 1000.0f > actor->position.y) {
                    actor_set_animation_pair(actor, -1, 3, 15, -1, 3, 15);
                    actor->velocity.y = -10.0f;
                    actor->acceleration.y = -0.07407407462596893f;
                    actor->step++;
                }
                anim_channels_update_playback(actor);
                vector3_add_in_place(&actor->position, &actor->velocity);
                vector3_add_in_place(&actor->velocity, &actor->acceleration);
                return;
            case 1:
                if (actor_landing_check(actor, 0, 0)) {
                    actor->velocity.x = actor->velocity.z = actor->acceleration.x =
                        actor->acceleration.z = 0.0f;
                    actor_set_action(actor, 6, 0);
                }
                anim_channels_update_playback(actor);
                vector3_add_in_place(&actor->position, &actor->velocity);
                vector3_add_in_place(&actor->velocity, &actor->acceleration);
                actor_stick_ground_move(actor, 0);
            }
            break;
        case 1:
            switch (actor->step) {
            case 0:
                if (!actor_landing_check(actor, 0, 0)) {
                    anim_channels_update_playback(actor);
                    vector3_add_in_place(&actor->position, &actor->velocity);
                    vector3_add_in_place(&actor->velocity, &actor->acceleration);
                    return;
                }
                actor->velocity.x = actor->velocity.z = actor->acceleration.x =
                    actor->acceleration.z = 0.0f;
                actor_spawn_heavy_landing_effect(actor);
                actor_clear_valid_unless_subtype32(actor);
                if (actor->field_135 != 2)
                    effect_spawn_pop_shrink(&actor->position, actor->field_38);
                actor_set_animation_pair(actor, -1, 4, 42, -1, 4, 42);
                player_hit_apply_suppressed_damage(actor, actor->field_1,
                                                   player_hit_row_tables[0] + 420);
                actor_hit_start_vibration(actor);
                if (actor->field_160 > 0.0f)
                    player_voice_play(actor, 5);
                actor->step++;
                anim_channels_update_playback(actor);
                vector3_add_in_place(&actor->position, &actor->velocity);
                vector3_add_in_place(&actor->velocity, &actor->acceleration);
                return;
            case 1:
                if ((unsigned char)anim_channels_update_playback(actor))
                    actor_set_action(actor, 14, 0);
                break;
            }
        }
        return;
    case 2:
        switch (actor->step) {
        case 0:
            actor->launch_hold = 1;
            anim_channels_update_playback(actor);
            actor->field_38 += 1092;
            actor->spin += 1092;
            if (--actor->timer < 0 || actor->spin >= 32768) {
                actor->launch_hold = 0;
                actor->position.y = actor->field_168 + -2.0f;
                actor->step++;
                break;
            }
            return;
        case 1:
            actor_return_to_neutral(actor);
            break;
        }
        return;
    case 3:
        actor->timer++;
        if (actor->timer < 20)
            actor->launch_hold = 1;
        else {
            if (actor->velocity.y < 0.0f && actor_landing_check(actor, 0, 0))
                actor->velocity.y = 0.0f;
            actor->position.y += actor->velocity.y;
            actor->velocity.y = actor->acceleration.y;
        }
        if (actor->timer > 60) {
            actor_return_to_neutral(actor);
            return;
        }
        actor_grab_hand_point_cue_tick(actor);
        anim_channels_update_playback(actor);
        vector3_add_in_place(&actor->position, &actor->velocity);
        return;
    case 4:
    case 5:
        switch (actor->step) {
        case 0:
            if (actor->velocity.y > 0.0f)
                actor->launch_hold = 1;
            if (actor->velocity.y < 0.0f && actor_landing_check(actor, 0, 0)) {
                actor->velocity.x = actor->velocity.z = actor->acceleration.x =
                    actor->acceleration.z = 0.0f;
                actor_play_slot_animation(actor, 8);
                actor->step++;
                anim_channels_update_playback(actor);
                vector3_add_in_place(&actor->position, &actor->velocity);
                vector3_add_in_place(&actor->velocity, &actor->acceleration);
                return;
            }
            anim_channels_update_playback(actor);
            vector3_add_in_place(&actor->position, &actor->velocity);
            vector3_add_in_place(&actor->velocity, &actor->acceleration);
            return;
        case 1:
            if ((unsigned char)anim_channels_update_playback(actor))
                actor_return_to_neutral(actor);
            break;
        }
        return;
    case 6:
        switch (actor->step) {
        case 0:
            if (actor->velocity.y < 0.0f && actor_landing_check(actor, 0, 0)) {
                actor->velocity.x = actor->velocity.z = actor->acceleration.x =
                    actor->acceleration.z = 0.0f;
                actor_play_slot_animation(actor, 8);
                actor->step++;
                anim_channels_update_playback(actor);
                vector3_add_in_place(&actor->position, &actor->velocity);
                vector3_add_in_place(&actor->velocity, &actor->acceleration);
                return;
            }
            anim_channels_update_playback(actor);
            vector3_add_in_place(&actor->position, &actor->velocity);
            vector3_add_in_place(&actor->velocity, &actor->acceleration);
            return;
        case 1:
            if ((unsigned char)anim_channels_update_playback(actor))
                actor_return_to_neutral(actor);
            break;
        }
        return;
    case 7:
        switch (actor->subphase) {
        case 0:
            actor->scale.y = actor->model_scale * (1.0f / (float)actor->timer * 1.0f + 1.0f);
            actor->scale.x = actor->scale.z = actor->model_scale * (float)actor->timer * 0.025f;
            actor->field_38 += 2730;
            if (!(--actor->timer))
                actor->subphase++;
            break;
        case 1:
            actor->done = 1;
            break;
        }
        return;
    case 8:
        anim_channels_update_playback(actor);
        vector3_add_in_place(&actor->position, &actor->velocity);
        return;
    case 9:
    case 10:
        anim_channels_update_playback(actor);
        return;
    case 11:
        switch (actor->step) {
        case 0:
            if (--actor->timer > 0)
                break;
            actor->step++;
            break;
        case 1:
            if (!actor_landing_check(actor, 0, 0)) {
                anim_channels_update_playback(actor);
                vector3_add_in_place(&actor->position, &actor->velocity);
                vector3_add_in_place(&actor->velocity, &actor->acceleration);
                return;
            }
            actor->velocity.x = actor->velocity.z = actor->acceleration.x = actor->acceleration.z =
                0.0f;
            actor_spawn_heavy_landing_effect(actor);
            actor_clear_valid_unless_subtype32(actor);
            if (actor->field_135 != 2)
                effect_spawn_pop_shrink(&actor->position, actor->field_38);
            actor_set_animation_pair(actor, -1, 4, 42, -1, 4, 42);
            player_hit_apply_suppressed_damage(actor, actor->field_1,
                                               player_hit_row_tables[0] + 420);
            actor_hit_start_vibration(actor);
            if (round_is_active_stage_three())
                actor_release_held_stones(actor, actor->impact_slot, 1);
            if (actor->field_160 > 0.0f)
                player_voice_play(actor, 5);
            actor->step++;
            anim_channels_update_playback(actor);
            vector3_add_in_place(&actor->position, &actor->velocity);
            vector3_add_in_place(&actor->velocity, &actor->acceleration);
            return;
        case 2:
            if ((unsigned char)anim_channels_update_playback(actor))
                actor_set_action(actor, 14, 0);
            break;
        }
        return;
    case 12:
        switch (actor->step) {
        case 0:
            actor->launch_hold = 2;
            actor->mask = 0;
            actor->done = 1;
            actor->position.x = 0.0f;
            actor->position.y = -19800.0f;
            actor->position.z = -750.0f;
            if ((--actor->timer) <= 0) {
                actor->timer = 0;
                actor->step++;
                break;
            }
            return;
        case 1:
            if ((++actor->timer) < 20)
                actor->launch_hold = 2;
            anim_channels_update_playback(actor);
            vector3_add_in_place(&actor->position, &actor->velocity);
            vector3_add_in_place(&actor->velocity, &actor->acceleration);
            if (!actor_landing_check(actor, 0, 0))
                return;
            if (actor->field_160 > 0.0f) {
                actor_return_to_neutral(actor);
                return;
            }
            actor->velocity.x = actor->velocity.z = actor->acceleration.x = actor->acceleration.z =
                0.0f;
            actor_spawn_heavy_landing_effect(actor);
            actor_clear_valid_unless_subtype32(actor);
            if (actor->field_135 != 2)
                effect_spawn_pop_shrink(&actor->position, actor->field_38);
            actor_set_action(actor, 14, 0);
            break;
        }
        return;
    case 13:
        switch (actor->step) {
        case 0:
            if ((--actor->timer) <= 0)
                actor_set_action(actor, 5, 7);
            return;
        case 1:
            if ((--actor->timer) > 0)
                return;
            vector3_add_in_place(&actor->position, &actor->velocity);
            vector3_add_in_place(&actor->velocity, &actor->acceleration);
            if (actor_landing_check(actor, 0, 0)) {
                actor_set_action(actor, 14, 0);
                if (actor->field_160 > 0.0f)
                    player_voice_play(actor, 5);
            }
        }
        return;
    case 14:
        actor_return_to_neutral(actor);
        return;
    case 15:
        actor->launch_hold = 2;
        switch (actor->step) {
        case 0:
            anim_channels_update_playback(actor);
            vector3_add_in_place(&actor->position, &actor->velocity);
            if ((++actor->timer) <= 120)
                break;
            actor->step++;
            break;
        case 1:
            break;
        }
        return;
    case 16:
        actor->mask = actor->field_12e ^ 15;
        actor->launch_hold = 1;
        anim_channels_update_playback(actor);
        vector3_add_in_place(&actor->position, &actor->velocity);
        vector3_add_in_place(&actor->velocity, &actor->acceleration);
        if (!actor->timer) {
            if (!(actor->velocity.y > 0.0f) && actor_landing_check(actor, 0, 0))
                actor_set_action(actor, 6, 0);
        } else {
            actor->timer--;
        }
        return;
    case 17:
        switch (actor->subphase) {
        case 0:
            actor->scale.y = actor->model_scale * (1.0f / (float)actor->timer * 1.0f + 1.0f);
            actor->scale.x = actor->scale.z = actor->model_scale * (float)actor->timer * 0.025f;
            actor->field_38 += 2730;
            if (!(--actor->timer))
                actor->subphase++;
            break;
        case 1:
            actor->done = 1;
            break;
        }
        return;
    default:
        actor_return_to_neutral(actor);
        return;
    }
}

void actor_special_followup_dispatch(CanonActor *a)
{
    switch (a->phase) {
    case 0:
        actor_special_followup_handlers[a->kind](a);
        break;
    case 1:
        actor_return_to_neutral(a);
        break;
    }
}

void actor_anim_finish_fall_tick(CanonActor *a)
{
    float zero;
    a->hold_382e = 0;
    a->frames = 2;
    switch (a->phase) {
    case 0:
        if (!(unsigned char)anim_channels_update_playback(a)) {
            if (a->kind != 14 || a->timer <= 60)
                goto ordinary;
        }
        {
            zero = 0.0f;
            a->velocity.y = zero;
            a->acceleration.y = -2.0f;
            a->acceleration.z = zero;
            a->acceleration.x = zero;
            a->velocity.z = zero;
            a->velocity.x = zero;
            if (actor_landing_check(a, 0, 0)) {
                actor_return_to_neutral(a);
                return;
            }
            ++a->phase;
        }
        break;
    ordinary:
        anim_apply_root_motion_delta(a);
        break;
    case 1:
        vector3_add_in_place(&a->position, &a->velocity);
        vector3_add_in_place(&a->velocity, &a->acceleration);
        return;
    }
}

void actor_special_mode_table_dispatch(CanonActor *a)
{
    if (!actor_update_animation_flags(a)) {
        ++a->level_3735;
        actor_special_mode_handlers[a->kind](a);
    }
}

void actor_hover_bob_height_tick(CanonActor *a)
{
    float base;
    a->timer += 364;
    base = 1000.0f + 20.0f * math_sin_angle16(a->timer);
    a->position.y += (base - a->position.y) / 5.0f;
}

extern void actor_rise_step(void *);
typedef ModelBlend GrabPart;
typedef struct {
    char pad0[0x118];
    GrabPart *parts[2];
} GrabActor;
typedef struct {
    short limit;
    short pad;
    float scale[3];
} GrowKey;
extern GrowKey actor_grow_scale_keys[];

void actor_rise_hover_phase_dispatch(ActionActor *a)
{
    switch (a->phase) {
    case 0:
        anim_channels_update_playback(a);
        actor_rise_step(a);
        break;
    case 1:
    case 2:
        anim_channels_update_playback(a);
        vector3_add_in_place(&a->position, &a->velocity);
        actor_hover_bob_height_tick((CanonActor *)a);
        break;
    case 3:
        anim_channels_update_playback(a);
        vector3_add_in_place(&a->position, &a->velocity);
        break;
    }
}

void actor_grow_intro_anim_wait(ActionActor *a)
{
    if ((unsigned char)anim_channels_update_playback(a))
        actor_set_action(a, 7, 9);
}

void actor_grow_scale_keyframe_tick(ActionActor *a)
{
    signed char i;
    float span;
    for (i = 0; actor_grow_scale_keys[i].limit <= a->timer; i++)
        ;
    span = (float)(actor_grow_scale_keys[i].limit - a->timer);
    a->scale.x += (actor_grow_scale_keys[i].scale[0] * a->model_scale - a->scale.x) / span;
    a->scale.y += (actor_grow_scale_keys[i].scale[1] * a->model_scale - a->scale.y) / span;
    a->scale.z += (actor_grow_scale_keys[i].scale[2] * a->model_scale - a->scale.z) / span;
}

void actor_grow_delay_subphase_tick(ActionActor *a)
{
    anim_channels_update_playback(a);
    if (++a->timer >= 10)
        a->subphase++;
}

void actor_grow_transform_setup(ActionActor *a)
{
    actor_set_animation_pair(a, -1, 4, 63, -1, 4, 63);
    ((GrabActor *)a)->parts[0]->blend9c = ((GrabActor *)a)->parts[0]->blenda0 =
        ((GrabActor *)a)->parts[1]->blend9c = ((GrabActor *)a)->parts[1]->blenda0 = 1.0f;
    ((GrabActor *)a)->parts[0]->blend94 = ((GrabActor *)a)->parts[1]->blend94 =
        ((GrabActor *)a)->parts[0]->blend98 = ((GrabActor *)a)->parts[1]->blend98 = 1.0f;
    a->timer = 0;
    ((FallenActorBody *)a)->field_1e = 0;
    a->scale.x = actor_grow_scale_keys[0].scale[0] * a->model_scale;
    a->scale.y = actor_grow_scale_keys[0].scale[1] * a->model_scale;
    a->scale.z = actor_grow_scale_keys[0].scale[2] * a->model_scale;
    a->subphase++;
}

void actor_grow_spiral_scale_tick(ActionActor *a)
{
    a->timer++;
    if (a->timer >= 17 && a->timer <= 60) {
        a->field_38 = (unsigned short)(a->field_38 + 1489);
        a->position.x += 3.57f * math_sin_angle16(a->field_38);
        a->position.z += 3.57f * math_cos_angle16(a->field_38);
    }
    if (++((FallenActorBody *)a)->field_1e == 8)
        player_voice_play(a, 13);
    actor_grow_scale_keyframe_tick(a);
    anim_channels_update_playback(a);
    if (a->timer >= 35)
        actor_return_to_neutral(a);
}

void actor_grow_subphase_dispatch(ActionActor *a)
{
    switch (a->subphase) {
    case 0:
        actor_grow_delay_subphase_tick(a);
        break;
    case 1:
        actor_grow_transform_setup(a);
        break;
    case 2:
        actor_grow_spiral_scale_tick(a);
        break;
    }
}

void actor_grow_phase_dispatch(ActionActor *a)
{
    switch (a->phase) {
    case 0:
        actor_grow_intro_anim_wait(a);
        break;
    case 1:
        actor_grow_subphase_dispatch(a);
        break;
    }
}
