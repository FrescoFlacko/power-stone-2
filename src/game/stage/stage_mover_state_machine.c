/* @unit 0c0e33cc-0c0e3ccc @fill 00 -extra=a=400 */
#include "ps2_stage_props.h"
#include "ps2_math.h"
#include "ps2_stage.h"
typedef Vec3 Vector;
typedef struct {
    char pad0[6];
    short axis_flags;
    char pad8[112];
    int angles[3];
} StagePart;
typedef struct Obj {
    signed char active, id, variant;
    char pad3[17];
    signed char initialized;
    signed char state, next, phase, pick;
    signed char collision_phase;
    char pad26[2];
    short timer, frames;
    short wave;
    short idle;
    char pad36[4];
    Vector position;
    int rotation;
    char pad56[20];
    Vector velocity;
    Vector anchor;
    char pad100[68];
    signed char visible;
    char pada9[3];
    short flags;
    char padae[18];
    int part_count;
    StagePart *parts[16];
    char pad104[42];
    short collision_flags;
    char pad130[6];
    signed char collision_mode;
} Obj;

extern const signed char stage_mover_variant3_picks[];
extern const Vector stage_mover_collision_configs[];
typedef struct {
    int lo, hi;
} Range;
extern const Range stage_mover_item_kind_ranges[];
extern Obj *stage_anchor_objects[];
extern void vector3_subtract(Vector *, const Vector *, const Vector *);
extern void vec3_scale_components(Vector *, float, float, float);
extern void vector3_add(Vector *, const Vector *, const Vector *);
extern int round_is_active_stage_three(void);
extern int rand(void);
extern void audio_send_indexed_command_pair(int, Vector *);
extern void collision_body_config_copy(Obj *, const Vector *);
extern void effect_spawn_paired_model_child(Obj *, int);
extern void owner_ring_effect_spawn(Obj *);
extern void stage_item_pool_add_kind_range(int, int);
extern void stage_spawn_parent_scale_fade(Obj *);

void stage_mover_set_linear_velocity(Obj *o, const Vector *target, int frames)
{
    float s;
    vector3_subtract(&o->velocity, target, &o->position);
    s = 1.0f / (float)frames;
    vec3_scale_components(&o->velocity, s, s, s);
    o->frames = o->timer = frames;
}

void stage_mover_step_linear_move(Obj *o)
{
    vector3_add(&o->position, &o->position, &o->velocity);
    o->timer--;
    if (o->timer <= 0)
        o->state = o->next;
}

void stage_mover_variant2_idle_noop(void)
{
    Obj **p = stage_anchor_objects;
    if (0)
        *p = 0;
}

void stage_mover_variant3_idle_tick(Obj *o)
{
    switch (o->phase) {
    case 0:
        if (round_is_active_stage_three()) {
            o->idle++;
            if (o->idle >= 360) {
                o->idle = 0;
                o->phase++;
                o->pick = stage_mover_variant3_picks[rand() % 16];
            }
        }
        break;
    case 1:
        o->phase = 0;
        break;
    }
}

void stage_mover_variant_idle_dispatch(Obj *o)
{
    switch (o->variant) {
    case 2:
        stage_mover_variant2_idle_noop();
        break;
    case 3:
        stage_mover_variant3_idle_tick(o);
        break;
    }
}

void stage_mover_drop_sequence_tick(Obj *o)
{
    stage_mover_step_linear_move(o);
    if (o->timer == 80)
        audio_send_indexed_command_pair(65, &o->position);
    if (o->timer == 40) {
        o->velocity.z = 0;
        o->velocity.x = 0;
        o->velocity.y = -13.333333015441895f;
        if (o->variant == 3)
            o->idle = 0;
    }
    if (o->timer == 10) {
        o->velocity.z = 0;
        o->velocity.y = 0;
        o->velocity.x = 0;
        collision_body_config_copy(o, &stage_mover_collision_configs[o->variant - 1] + 3);
    }
    if (o->timer < 20)
        o->rotation -= 45;
    else if (o->timer < 60)
        o->rotation -= -204;
    else if (o->timer > 80 && o->timer < 150)
        if ((o->timer & 7) == 0)
            effect_spawn_paired_model_child(o, 0);
    if (o->timer < 50)
        if ((o->timer & 7) == 0)
            effect_spawn_paired_model_child(o, 0);
    if (o->timer == 50)
        owner_ring_effect_spawn(o);
    if (!o->timer) {
        stage_item_pool_add_kind_range(stage_mover_item_kind_ranges[o->variant - 1].lo,
                                       stage_mover_item_kind_ranges[o->variant - 1].hi);
        stage_spawn_parent_scale_fade(o);
        o->rotation = 0;
        o->position.y = 0;
    }
}

extern StageControl stage_control;
extern const StageAreaPair stage_area_pair_table[];
extern const Vector stage_mover_path_points[];
extern const short stage_mover_variant_waves[];
extern signed char stage_control_subphase;
extern void object_destroy_and_unlink(Obj *);
extern void stage_falling_item_carrier_spawn(Vector *);
extern void stage_item_pool_remove_kind_range(int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void actor_select_stage_animation(Obj *, int);
extern void actor_build_axis_flags(short *, int *);

void stage_mover_rise_trail_tick(register Obj *o)
{
    float y;
    int mask;
    register void (*spawn)(Obj *, int);
    stage_mover_step_linear_move(o);
    spawn = effect_spawn_paired_model_child;
    mask = 7;
    if (o->position.y > -80.0f && (o->timer & mask) == 0)
        spawn(o, 0);
    y = o->position.y;
    if (y > -360.0f && -230.0f > y && (o->timer & mask) == 0)
        spawn(o, 1);
    y = o->position.y;
    if (y > -490.0f && -360.0f > y && (o->timer & mask) == 0)
        spawn(o, 2);
    if (o->state == o->next) {
        o->visible = 0;
        o->timer = 0;
        o->collision_flags = 0;
    }
}

void stage_mover_travel_tick(Obj *o)
{
    stage_mover_step_linear_move(o);
    stage_mover_variant_idle_dispatch(o);
}

void stage_mover_return_travel_tick(Obj *o)
{
    stage_mover_step_linear_move(o);
    stage_mover_variant_idle_dispatch(o);
}

void stage_mover_wait_enter(Obj *o)
{
    const StageAreaPair *pair;
    const int *slots;
    Vector target;
    int kind;
    if (0U)
        o->collision_phase = 0;
    pair = &stage_area_pair_table[stage_control.step];
    slots = pair->ids;
    kind = o->variant;
    if (kind == pair->slots.first || kind == slots[1]) {
        if (0U)
            o->state = slots[0];
        if (o->variant == pair->slots.first) {
            o->position = stage_mover_path_points[6];
            target = stage_mover_path_points[0];
        } else {
            o->position = stage_mover_path_points[7];
            target = stage_mover_path_points[1];
        }
        target.y += 400.0f;
        stage_mover_set_linear_velocity(o, &target, stage_control.timer - 40);
        o->visible = 1;
        o->state = 1;
        o->next = 2;
        o->collision_phase = 0;
        o->rotation = -7281;
        o->timer = o->frames = stage_control.timer;
        collision_body_config_copy(o, &stage_mover_collision_configs[o->variant - 1]);
        o->collision_mode = 0;
        o->collision_flags = -17;
    }
    if (stage_control.subphase >= 17) {
        switch (o->variant) {
        case 1:
            stage_control.controllers[0] = 0;
            break;
        case 2:
            stage_control.controllers[16] = 0;
            break;
        case 3:
            stage_control.controllers[32] = 0;
            break;
        }
        object_destroy_and_unlink(o);
    }
}

void stage_mover_idle_phase_watch(Obj *o)
{
    const Vector *points;
    const StageAreaPair *pair;
    const int *slots;
    Vector target;
    int kind;
    if (0U)
        stage_control.subphase = 0;
    points = stage_mover_path_points;
    pair = &stage_area_pair_table[stage_control.step];
    slots = pair->ids;
    kind = o->variant;
    if (kind != pair->slots.first && kind != slots[1]) {
        if (0U)
            o->state = slots[0];
        target = o->position;
        target.y = o->variant == stage_area_pair_table[stage_control.step].slots.first
                       ? points[2].y
                       : points[3].y;
        stage_mover_set_linear_velocity(o, &target, stage_control.timer);
        audio_send_indexed_command_pair(66, &o->position);
        o->state = 3;
        o->next = 0;
        if (stage_control.subphase == 4 || stage_control.subphase == 12) {
            target = o->position;
            target.z += 3000.0f;
            stage_falling_item_carrier_spawn(&target);
        }
        stage_item_pool_remove_kind_range(stage_mover_item_kind_ranges[o->variant - 1].lo,
                                          stage_mover_item_kind_ranges[o->variant - 1].hi);
    } else if (stage_control.subphase == 8) {
        unsigned int selected = (unsigned int)points;
        int frames = stage_control.timer;
        if (o->variant == pair->slots.first)
            stage_mover_set_linear_velocity(o, (const Vector *)selected + 4, frames);
        else
            stage_mover_set_linear_velocity(o, (const Vector *)selected + 5, frames);
        o->state = 4;
        o->next = 5;
    } else if (stage_control.subphase == 19) {
        o->state = 7;
        o->anchor.x = o->position.x;
    }
    stage_mover_variant_idle_dispatch(o);
}

void stage_mover_wait_return_phase(Obj *o)
{
    if (stage_control.subphase == 10) {
        int frames = stage_control.timer;
        const Vector *points = stage_mover_path_points;
        if (o->variant == stage_area_pair_table[stage_control.step].slots.first)
            stage_mover_set_linear_velocity(o, points, frames);
        else
            stage_mover_set_linear_velocity(o, points + 1, frames);
        o->state = 6;
        o->next = 2;
    }
    stage_mover_variant_idle_dispatch(o);
}

void stage_mover_sway_tick(Obj *o)
{
    ++o->wave;
    o->position.x = o->anchor.x + 10.0f * math_cos_angle16(o->wave << 13);
    if (stage_control_subphase == 20) {
        o->state = 8;
        o->position.x = o->anchor.x;
        o->wave = 40;
    }
    stage_mover_variant_idle_dispatch(o);
}

void stage_mover_sway_settle_tick(Obj *o)
{
    if (o->wave) {
        --o->wave;
        o->position.x = o->anchor.x + math_cos_angle16(o->wave << 13) * ((float)o->wave / 4.0f);
        if (!o->wave)
            o->position.x = o->anchor.x;
    }
    stage_mover_variant_idle_dispatch(o);
}

void stage_mover_state_tick(Obj *o)
{
    switch (o->initialized) {
    case 0: {
        int i;
        o->initialized++;
        o->visible = 1;
        o->wave = stage_mover_variant_waves[o->variant - 1];
        if (o->variant == stage_area_pair_table[stage_control.step].slots.first) {
            o->state = 2;
            o->position = stage_mover_path_points[0];
            stage_item_pool_add_kind_range(stage_mover_item_kind_ranges[o->variant - 1].lo,
                                           stage_mover_item_kind_ranges[o->variant - 1].hi);
            stage_spawn_parent_scale_fade(o);
            owner_ring_effect_spawn(o);
            o->collision_flags = -17;
        } else if (o->variant == stage_area_pair_table[stage_control.step].slots.second) {
            o->state = 2;
            o->position = stage_mover_path_points[1];
            stage_item_pool_add_kind_range(stage_mover_item_kind_ranges[o->variant - 1].lo,
                                           stage_mover_item_kind_ranges[o->variant - 1].hi);
            stage_spawn_parent_scale_fade(o);
            owner_ring_effect_spawn(o);
            o->collision_flags = -17;
        } else {
            o->visible = 0;
            o->state = 0;
            o->position = stage_mover_path_points[2];
            o->collision_flags = 0;
        }
        actor_select_stage_animation(o, 4);
        o->flags = 3;
        for (i = 0; i < o->part_count; ++i) {
            StagePart *child = o->parts[i];
            actor_build_axis_flags(&child->axis_flags, child->angles);
        }
    } break;
    case 1:
        break;
    default:
        return;
    }
    if (o->state < 7) {
        o->position.y += 0.7f * math_sin_angle16(o->wave * 512);
        o->wave++;
    }
    switch (o->state) {
    case 0:
        stage_mover_wait_enter(o);
        return;
    case 1:
        stage_mover_drop_sequence_tick(o);
        return;
    case 2:
        stage_mover_idle_phase_watch(o);
        return;
    case 3:
        stage_mover_rise_trail_tick(o);
        return;
    case 4:
        stage_mover_travel_tick(o);
        return;
    case 5:
        stage_mover_wait_return_phase(o);
        return;
    case 6:
        stage_mover_return_travel_tick(o);
        return;
    case 7:
        stage_mover_sway_tick(o);
        return;
    case 8:
        stage_mover_sway_settle_tick(o);
        return;
    }
}
