/* @unit 0c0f3bb4-0c0f4aac @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_item.h"
typedef struct {
    signed char active;
    char pad1;
    unsigned char frame;
    char pad3[3];
    short flags;
    char pad8[28];
    int link;
    Vec3 position;
    char pad34[100 - 52];
    short tint;
    char pad66[2];
    int *anchor;
    Vec3 offset;
    char pad78[132 - 120];
    Vec3 scale;
} Model;
typedef Ang3s SpinAngles;
typedef struct {
    signed char slot;
    signed char variant;
    signed char target, chase;
    unsigned char chance, weight[3];
    short hit_timer;
    unsigned char reward;
    signed char cue_timer;
} ModeWork;
typedef struct {
    char reserved[21];
    unsigned char mode, substate, reserved23, choice;
} ObjectMode;
typedef struct Object {
    signed char active, player;
    signed char kind, id;
    void (*callback)(struct Object *);
    char pad08[8];
    struct Object *owner;
    signed char state;
    unsigned char mode;
    signed char substate, step;
    char pad18;
    unsigned char choice;
    char pad1a[6];
    short timer;
    char pad22[4];
    signed char solid;
    char pad27;
    Vec3 position;
    int rotation[3];
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad64[0xa4 - 0x64];
    char *anchor;
    signed char blink;
    unsigned char draw_kind;
    signed char collide, layer;
    unsigned short flags;
    char padae[6];
    float red, green, blue;
    int model_count;
    Model *models[20];
    int part_count;
    Model *parts[3];
    char pad124[0x12a - 0x124];
    SpinAngles spin;
    char pad130[2];
    signed char hit;
    char pad133[2];
    signed char cue;
    char pad136[0x160 - 0x136];
    float health;
    char pad164[0x41c - 0x164];
    ModeWork work;
} Object;
typedef struct {
    unsigned char pad[3], a0, b0, pad5, a1, b1;
} Pattern;

extern int aux_model_bank;
extern ItemInfo item_definitions[];
extern Pattern *actor_slot_animation_sets[];
typedef struct {
    signed char pattern;
    char pad01[51];
} PlacementPatternColumn;
extern PlacementPatternColumn item_definition_anim_sets[];
#define PATTERNS actor_slot_animation_sets
extern int model_bank_get_part_count(int, int);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern void anim_channel_start_animation(Object *, int, int, int, int);
extern void item_reset_parts_visibility(Object *);
extern void stage_item_owner_mode_update(Object *);

void stage_item_model_spawn(Object *owner, int slot)
{
    Object *o;
    ItemInfo *p;
    int resource = slot - 1;
    int count = model_bank_get_part_count(resource, aux_model_bank);
    if ((o = object_create_with_initializer(9, 0, count)) != 0) {
        model_bank_bind_object_parts(o, resource, aux_model_bank);
        o->callback = stage_item_owner_mode_update;
        o->player = owner->player;
        o->work.slot = slot;
        o->flags = 31;
        o->draw_kind = 64;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        p = &item_definitions[slot];
        o->position.x = p->offset.x;
        o->position.y = p->offset.y;
        o->position.z = p->offset.z;
        o->rotation[0] = p->rotation.x;
        o->rotation[1] = p->rotation.y;
        o->rotation[2] = p->rotation.z;
        o->anchor = (char *)owner->models[p->anchor] + 40;
        o->owner = owner;
        item_reset_parts_visibility(o);
        {
            SpinAngles *spin = &o->spin;
            spin->z = spin->y = spin->x = 0;
        }
    }
}

void stage_item_pattern_animation(Object *o, signed char n)
{
    Pattern *q;
    int a0, a1, b0, b1;
    int group = item_definition_anim_sets[o->kind].pattern;

    a0 = (q = PATTERNS[group] + n)->a0;
    a1 = q->a1;
    b0 = q->b0;
    b1 = q->b1;
    anim_channel_start_animation(o, 0, -1, a0, b0);
    anim_channel_start_animation(o, 1, -1, a1, b1);
}

int stage_item_health_depleted(Object *o)
{
    if (!(o->health > 0.0f))
        return 1;
    return 0;
}


extern signed char stage_control_subphase;
extern int round_is_active_stage_three(void);
extern void player_env_cue_play_bank2(int, int, int);
extern unsigned char anim_channels_update_playback(Object *);
extern void anim_apply_root_motion_delta(Object *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern float vector3_point_distance(const Vec3 *, const Vec3 *);
extern void actor_step_yaw_toward_target(Object *, const Vec3 *, float, int);
extern int rand(void);

typedef struct {
    Vec3 position;
    char pad0c[0x3938 - 12];
} TargetPoint;
typedef struct {
    float speed;
    int angle;
    float reach;
    int frames;
} ChasePattern;
extern GamePlayer player_table[];
extern TargetPoint player_table_positions[];
extern const ChasePattern stage_item_chase_patterns[];

int stage_item_hit_flash_update(Object *o)
{
    ModeWork *work = &o->work;
    if (o->hit != 0) {
        o->hit = 0;
        work->hit_timer = 5;
    }
    if (work->hit_timer != 0) {
        --work->hit_timer;
        o->flags |= 0x200;
        o->red = 1.0f;
        o->green = 0.0f;
        o->blue = 0.0f;
        if (stage_item_health_depleted(o)) {
            o->mode = 7;
            o->substate = 0;
            o->step = 0;
        }
        return 1;
    } else {
        o->flags = 15;
        return 0;
    }
}

void object_set_mode_two(ObjectMode *e)
{
    e->mode = 2;
    e->substate = 0;
}

void stage_item_scene_exit_check(Object *o)
{
    if (stage_control_subphase > 3) {
        o->mode = 7;
        o->substate = 0;
        o->step = 1;
    }
}

void stage_item_set_mode_choice(ObjectMode *e, int mode, int choice)
{
    e->mode = mode;
    e->substate = 0;
    e->choice = choice;
}

void stage_item_choose_chase_target(Object *o, int nearest)
{
    ModeWork *work = &o->work;
    int i;
    float best;
    if (nearest)
        best = 10000.0f;
    else
        best = 0.0f;
    for (i = 0; i < 4; ++i) {
        GamePlayer *target = &player_table[i];
        if (target->present != 0 && target->kind != 13) {
            float distance = vector3_point_distance(&o->position, &target->position);
            if (nearest) {
                if (best > distance) {
                    best = distance;
                    work->target = i;
                }
            } else {
                if (distance > best) {
                    best = distance;
                    work->target = i;
                }
            }
        }
    }
}

int stage_item_target_in_range(Object *o, float reach)
{
    typedef struct {
        Object *object;
        float cutoff;
        ModeWork *work;
    } RangeCheck;
    RangeCheck args;

    args.object = o;
    args.cutoff = reach;
    args.work = &args.object->work;
    if (vector3_point_distance(&args.object->position,
                               &player_table_positions[(&args)->work->target].position) <
        args.cutoff)
        return 1;
    return 0;
}

void stage_item_chase_cue_tick(Object *o)
{
    ModeWork *work = &o->work;
    if (work->cue_timer == 0) {
        player_env_cue_play_bank2(o->player, o->cue, 0);
        work->cue_timer = 36;
    }
    if (work->cue_timer == 18)
        player_env_cue_play_bank2(o->player, o->cue, 1);
    --work->cue_timer;
}

void stage_item_opening_mode_update(Object *o)
{
    switch (o->substate) {
    case 0:
        ++o->substate;
        o->timer = 180;
        stage_item_pattern_animation(o, 0);
    }
    if (round_is_active_stage_three()) {
        if (--o->timer <= 0) {
            o->mode = 3;
            o->substate = 0;
        }
    }
    if (!stage_item_hit_flash_update(o)) {
        anim_channels_update_playback(o);
        anim_apply_root_motion_delta(o);
    }
    stage_item_scene_exit_check(o);
}

void stage_item_chase_immediate(Object *o)
{
    ModeWork *work = &o->work;
    switch (o->step) {
    case 0:
        ++o->step;
        stage_item_choose_chase_target(o, rand() % 2);
        o->timer = stage_item_chase_patterns[work->chase].frames;
        /* fall through */
    case 1:
        actor_step_yaw_toward_target(o, &player_table_positions[work->target].position,
                                     stage_item_chase_patterns[work->chase].speed,
                                     stage_item_chase_patterns[work->chase].angle);
        if (stage_item_target_in_range(o, stage_item_chase_patterns[work->chase].reach) ||
            --o->timer <= 0)
            stage_item_set_mode_choice((ObjectMode *)o, 5, 0);
        break;
    }
    if (!stage_item_hit_flash_update(o)) {
        anim_channels_update_playback(o);
        anim_apply_root_motion_delta(o);
        vector3_add_in_place(&o->position, &o->velocity);
        vector3_add_in_place(&o->velocity, &o->acceleration);
        stage_item_chase_cue_tick(o);
    }
}

void stage_item_chase_then_settle(Object *o)
{
    ModeWork *work = &o->work;
    int busy = stage_item_hit_flash_update(o);
    switch (o->step) {
    case 0:
        ++o->step;
        o->timer = stage_item_chase_patterns[work->chase].frames;
        stage_item_choose_chase_target(o, rand() % 2);
        /* fall through */
    case 1:
        if (--o->timer <= 0) {
            ++o->step;
            o->timer = stage_item_chase_patterns[work->chase].frames;
        }
        actor_step_yaw_toward_target(o, &player_table_positions[work->target].position,
                                     stage_item_chase_patterns[work->chase].speed,
                                     stage_item_chase_patterns[work->chase].angle);
        break;
    case 2:
        if (stage_item_target_in_range(o, stage_item_chase_patterns[work->chase].reach) ||
            --o->timer <= 0)
            stage_item_set_mode_choice((ObjectMode *)o, 5, 0);
        if (!busy) {
            anim_channels_update_playback(o);
            anim_apply_root_motion_delta(o);
            vector3_add_in_place(&o->position, &o->velocity);
            vector3_add_in_place(&o->velocity, &o->acceleration);
            stage_item_chase_cue_tick(o);
        }
        break;
    }
}

void stage_item_chase_and_flash(Object *o)
{
    ModeWork *work = &o->work;
    switch (o->step) {
    case 0:
        ++o->step;
        o->timer = stage_item_chase_patterns[work->chase].frames;
        stage_item_choose_chase_target(o, rand() % 2);
        /* fall through */
    case 1:
        actor_step_yaw_toward_target(o, &player_table_positions[work->target].position,
                                     stage_item_chase_patterns[work->chase].speed,
                                     stage_item_chase_patterns[work->chase].angle);
        if (stage_item_target_in_range(o, stage_item_chase_patterns[work->chase].reach) ||
            --o->timer <= 0)
            stage_item_set_mode_choice((ObjectMode *)o, 5, 0);
        break;
    }
    stage_item_hit_flash_update(o);
}

void stage_item_chase_dispatch(Object *o)
{
    ModeWork *work = &o->work;
    switch (o->substate) {
    case 0:
        ++o->substate;
        o->step = 0;
        stage_item_pattern_animation(o, 4);
        break;
    }
    switch (work->chase) {
    case 0:
        stage_item_chase_immediate(o);
        break;
    case 1:
        stage_item_chase_then_settle(o);
        break;
    case 2:
    default:
        stage_item_chase_and_flash(o);
        break;
    }
}

extern Pattern stage_item_alt_patterns[];
extern int stage_anchor_objects[];
extern unsigned char stage_item_model_frames[];
extern int item_spawn_by_type(int, int, int, Vec3 *, int);
extern int item_toss_spawn_reward_table(Object *, int, Vec3 *);
extern void item_spawn_random_thrown(Vec3 *, int, int);
extern int collision_body_rising(Object *);
extern void object_destroy_and_unlink(Object *);
extern int model_attach_subpart_pool_a(Object *, int);
extern void collision_body_config_set(Object *, signed char, signed char, signed char, short, short,
                                      short, short);

void stage_item_alt_pattern_animation(Object *o)
{
    Pattern *q;
    int a0, a1, b0, b1;
    int group = item_definition_anim_sets[o->kind].pattern;

    a0 = (q = &stage_item_alt_patterns[group])->a0;
    a1 = q->a1;
    b0 = q->b0;
    b1 = q->b1;
    anim_channel_start_animation(o, 0, -1, a0, b0);
    anim_channel_start_animation(o, 1, -1, a1, b1);
}

void stage_item_pose_play_once(Object *o)
{
    switch (o->step) {
    case 0:
        ++o->step;
        stage_item_alt_pattern_animation(o);
        /* fall through */
    case 1:
        if (!stage_item_hit_flash_update(o)) {
            if (anim_channels_update_playback(o)) {
                o->mode = 2;
                o->substate = 0;
            }
            anim_apply_root_motion_delta(o);
        }
        break;
    }
}

void stage_item_pose_turn_to_target(Object *o)
{
    ModeWork *work = &o->work;
    switch (o->step) {
    case 0:
        ++o->step;
        o->timer = 8;
        stage_item_alt_pattern_animation(o);
        /* fall through */
    case 1:
        if (o->timer) {
            --o->timer;
            actor_step_yaw_toward_target(o, &player_table_positions[work->target].position, 0.0f,
                                         364);
        }
        if (!stage_item_hit_flash_update(o)) {
            if (anim_channels_update_playback(o)) {
                o->mode = 2;
                o->substate = 0;
            }
            anim_apply_root_motion_delta(o);
        }
        break;
    }
}

void stage_item_pose_dispatch(Object *o)
{
    ModeWork *work = &o->work;
    switch (o->substate) {
    case 0:
        ++o->substate;
        o->step = 0;
        break;
    }
    switch (work->chase) {
    case 0:
    case 1:
        stage_item_pose_play_once(o);
        break;
    case 2:
    default:
        stage_item_pose_turn_to_target(o);
        break;
    }
}

void stage_item_hurt_animation(Object *o)
{
    int frames;
    switch (o->substate) {
    case 0:
        ++o->substate;
        frames = 72;
        anim_channel_start_animation(o, 0, -1, 3, frames);
        anim_channel_start_animation(o, 1, -1, 3, frames);
    }
    if (anim_channels_update_playback(o)) {
        if (stage_item_health_depleted(o)) {
            o->mode = 7;
            o->substate = 0;
            o->step = 0;
        } else {
            o->mode = 2;
            o->substate = 0;
        }
    }
    anim_apply_root_motion_delta(o);
}

typedef struct {
    char pad0[20];
    signed char state, phase, subphase, flag;
} ModeSevenObject;
void object_request_mode_seven(ModeSevenObject *object)
{
    if (object->state <= 1) {
        if (object->phase != 7) {
            object->phase = 7;
            object->subphase = 0;
            object->flag = 1;
        }
    }
}

void stage_item_blink_and_shrink(Object *o)
{
    ModeWork *work = &o->work;
    switch (o->substate) {
    case 0:
        ++o->substate;
        o->spin.x = 0;
        o->spin.y = 0;
        o->spin.z = 240;
        o->timer = 30;
        stage_anchor_objects[work->variant] = 0;
        /* fall through */
    case 1:
        o->blink ^= 1;
        if (--o->timer <= 0)
            ++o->substate;
        break;
    default:
        o->scale.z -= 0.05f;
        if (!(o->scale.z > 0.0f)) {
            o->scale.z = 0.0f;
            ++o->state;
            ((ObjectMode *)o)->mode = ((ObjectMode *)o)->substate = 2;
        }
        o->scale.x = o->scale.z;
        break;
    }
}

void stage_item_idle_flash_mode(Object *o)
{
    switch (o->substate) {
    case 0:
        ++o->substate;
        stage_item_pattern_animation(o, 0);
    }
    if (stage_item_hit_flash_update(o)) {
        o->mode = 2;
        o->substate = 0;
    }
}

void stage_item_idle_animate_mode(Object *o)
{
    switch (o->substate) {
    case 0:
        ++o->substate;
        stage_item_pattern_animation(o, 0);
    }
    anim_channels_update_playback(o);
    anim_apply_root_motion_delta(o);
}

void stage_item_grow_in_mode(Object *o)
{
    switch (o->substate) {
    case 0:
        ++o->substate;
        stage_item_pattern_animation(o, 0);
        o->scale.x = 0.0f;
        o->scale.z = 0.0f;
        break;
    }
    if ((o->scale.z += 0.05f) >= 1.0f) {
        o->scale.z = 1.0f;
        o->mode = 2;
        o->substate = 0;
    }
    o->scale.x = o->scale.z;
}

void stage_item_behavior_tick(Object *o)
{
    ModeWork *work = &o->work;
    int pick;
    switch (o->state) {
    case 0:
        ++o->state;
        o->blink = 1;
        stage_item_model_spawn(o, o->kind);
        stage_item_pattern_animation(o, 0);
        anim_channels_update_playback(o);
        o->acceleration.y = -2.0f;
        /* fall through */
    case 1:
        switch ((signed char)o->mode) {
        case 2:
            stage_item_opening_mode_update(o);
            break;
        case 1:
            stage_item_idle_flash_mode(o);
            break;
        case 3:
            stage_item_chase_dispatch(o);
            break;
        case 4:
            break;
        case 5:
            stage_item_pose_dispatch(o);
            break;
        case 6:
            stage_item_hurt_animation(o);
            break;
        case 7:
            stage_item_blink_and_shrink(o);
            break;
        case 8:
            stage_item_idle_animate_mode(o);
            break;
        case 9:
            stage_item_grow_in_mode(o);
            break;
        case 0:
        default:
            object_set_mode_two((ObjectMode *)o);
            break;
        }
        o->position.y += o->velocity.y;
        o->velocity.y += o->acceleration.y;
        if (collision_body_rising(o))
            o->velocity.y = 0.0f;
        break;
    case 2:
        ++o->state;
        item_spawn_by_type(o->kind, 0, 0, &o->position, -1);
        if (o->step)
            break;
        item_toss_spawn_reward_table(o, work->reward, &o->position);
        if (work->chance >= rand() % 101) {
            pick = work->weight[0] + work->weight[1] + work->weight[2];
            pick = rand() % pick;
            if (pick < work->weight[0])
                item_spawn_by_type(18, 0, 8, &o->position, -1);
            else if (pick < work->weight[1])
                item_spawn_by_type(16, 0, 8, &o->position, -1);
            else
                item_spawn_by_type(84, 0, 8, &o->position, -1);
        } else
            item_spawn_random_thrown(&o->position, 0, 0);
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void stage_item_init_model_parts(Object *o)
{
    int i;
    Model *m;
    for (i = 0; i < o->model_count; i++) {
        m = o->models[i];
        m->active = 1;
        m->flags = 15;
        m->frame = stage_item_model_frames[i];
    }
    o->models[0]->flags = 31;
    o->models[0]->scale = o->scale;
    for (i = 0; i < o->part_count; i++) {
        o->parts[i]->tint = 15;
        o->parts[i]->scale.y = o->scale.y * 0.125f + 1.0f;
    }
}

typedef struct {
    int resource, pool;
} SpawnSlot;
extern int player_model_banks[][2];
extern char player_model_banks_b[];
typedef struct {
    signed char chase;
    char pad1[3];
    int health;
    signed char kind;
    char pad9[3];
    Vec3 scale, position;
    int angle;
    unsigned char chance, weight[3], reward;
} SpawnParams;

Object *stage_item_spawn_from_params(int type, int variant, int mode, SpawnParams *params)
{
    Object *o;
    ModeWork *work;
    Model *m;
    int off;
    if (!(o = object_create_with_initializer(
              2, 0,
              model_bank_get_part_count(0, *(int *)(player_model_banks_b + (off = type * 8))))))
        return o;
    work = &o->work;
    model_bank_bind_object_parts(o, 0, ((SpawnSlot *)(off + (char *)player_model_banks))->pool);
    model_attach_subpart_pool_a(o, 2);
    o->models[1]->anchor = &o->parts[1]->link;
    m = o->models[0];
    m->offset.x = m->offset.y = m->offset.z = 0.0f;
    o->callback = stage_item_behavior_tick;
    o->player = type;
    o->flags = 31;
    o->draw_kind = 64;
    o->kind = params->kind;
    work->chase = params->chase;
    o->scale = params->scale;
    o->position = params->position;
    o->health = (float)params->health;
    o->rotation[1] = params->angle;
    work->chance = params->chance;
    work->weight[0] = params->weight[0];
    work->weight[1] = params->weight[1];
    work->weight[2] = params->weight[2];
    work->reward = params->reward;
    stage_item_init_model_parts(o);
    collision_body_config_set(o, 1, 0, 3, 1 << o->player, 0, ~(1 << o->player), 255);
    o->solid = 1;
    o->collide = 1;
    o->layer = 2;
    work->variant = variant;
    switch (mode) {
    case 0:
        o->mode = 9;
        o->scale.x = 1.0f;
        o->scale.z = 1.0f;
        break;
    case 1:
        o->mode = 8;
        break;
    default:
        o->mode = 2;
        break;
    }
    return o;
}
