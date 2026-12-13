/* @unit 0c133aec-0c1359c4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ModelPart Model;
typedef struct {
    Model *model;
    char pad4[0x3938 - 4];
} PlayerModelSlot;
typedef struct {
    signed char first, second, value;
} ModeLatch;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, mode_kind, subphase, value, state, phase25, step26;
    char pad27;
    short timer, wave, delay, step_timer;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 vel_goal, accel;
    char pad64[168 - 100];
    signed char enabled, prio;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha;
    char padb4[16];
    Model *models[16];
    char pad260[298 - 260];
    short flash[2];
    short hold;
    char pad304[1];
    signed char contact;
    char pad306[0x41c - 306];
    ModeLatch latch;
};
typedef ColorArgb Tint;
#define ALPHA(p) (*(float *)((char *)(p) + 20))
#define RED(p) (*(float *)((char *)(p) + 24))
#define GREEN(p) (*(float *)((char *)(p) + 28))
#define BLUE(p) (*(float *)((char *)(p) + 32))

extern GamePlayer player_table[];
extern PlayerModelSlot player_table_node4[];
extern PlayerModelSlot player_table_node12[];
extern int player_effect_model_banks[];
extern int effect_model_bank;
extern int camera_shake_presets[];
extern int effect_follow_orb_camera_shakes[];
extern Ang3 effect_spinning_ring_zero_rotation;
extern Vec3 effect_spinning_ring_zero_scale;
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern Obj *object_create_with_initializer(int, int, int);
extern void camera_all_slots_apply_shake(int);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern void player_voice_play_at(Obj *, int, Vec3 *);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern int collision_region_list_has_entries(Obj *);
extern int collision_body_rising(Obj *);
extern int actor_heading_to_goal_point(Obj *);
extern void actor_select_player_animation(Obj *, int);
extern void effect_side_burst_spawn(Obj *, int);
extern void effect_spawn_radial_player_burst_ring(Obj *, int);
extern float math_signed_sqrt(float);
extern int math_atan_angle16(float);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern float math_tan_angle16(int);
extern int rand(void);

void effect_orbit_master_tick(Obj *);
void effect_spawn_trail_projectile(Obj *, signed char);
void effect_trail_projectile_tick(Obj *);
void effect_spawn_trail_particle(Obj *, signed char, Vec3 *, Vec3 *);
void effect_trail_particle_tick(Obj *);
void effect_spawn_spinning_ring(Obj *);

void effect_spawn_player_overhead_model_pair(Obj *owner)
{
    Obj *e;
    Model *m;
    int count = model_bank_get_part_count(0, player_effect_model_banks[owner->id]);
    if (e = object_create_with_initializer(1, 0, count)) {
        e->id = owner->id;
        e->head.callback = effect_orbit_master_tick;
        e->scale.x = (e->scale.y = (e->scale.z = 0.10000000149011612f));
        e->owner = owner;
        matrix_extract_origin_thunk(((Model *)player_table_node4[owner->id].model)->transform,
                                    &e->position);
        e->position.y += 100.0f;
        e->variant = 0;
        e->enabled = 1;
        e->flags = 31;
        e->prio = 33;
        model_bank_bind_part_origin(e->models[0], 0, 0, player_effect_model_banks[owner->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        e->models[0]->scale.x = (e->models[0]->scale.y = (e->models[0]->scale.z = 1.0f));
        model_bank_bind_part_origin(e->models[1], 1, 0, player_effect_model_banks[owner->id]);
        e->models[1]->active = 1;
        e->models[1]->flags = 63;
        e->models[1]->scale.x = (e->models[1]->scale.y = (e->models[1]->scale.z = 1.0f));
        collision_body_config_set(e, 1, 50, 0, 256, 0, 0, 240);
        actor_select_player_animation(e, 99);
        {
            signed char *state = &e->latch.first;
            state[1] = 0;
            state[0] = 0;
        }
    }
}

void effect_model_pair_sync_second_scale(Obj *e)
{
    if (!e->variant) {
        e->models[1]->scale.x = e->scale.x;
        e->models[1]->scale.y = e->scale.y;
        e->models[1]->scale.z = e->scale.z;
    }
}

void effect_model_pair_set_variant(Obj *e, int variant)
{
    e->variant = variant;
    if (variant) {
        model_bank_bind_part_origin(e->models[0], 0, 6, player_effect_model_banks[e->id]);
        model_bank_bind_part_origin(e->models[1], 1, 6, player_effect_model_banks[e->id]);
        e->models[1]->flags = 31;
        e->models[0]->scale.x =
            (e->models[0]->scale.y =
                 (e->models[0]->scale.z =
                      (e->models[1]->scale.x =
                           (e->models[1]->scale.y = (e->models[1]->scale.z = 1.0f)))));
        e->models[0]->rotation.x =
            (e->models[0]->rotation.y =
                 (e->models[0]->rotation.z =
                      (e->models[1]->rotation.x =
                           (e->models[1]->rotation.y = (e->models[1]->rotation.z = 0)))));
    } else {
        model_bank_bind_part_origin(e->models[0], 0, 0, player_effect_model_banks[e->id]);
        model_bank_bind_part_origin(e->models[1], 1, 0, player_effect_model_banks[e->id]);
        e->models[1]->flags = 63;
        effect_model_pair_sync_second_scale(e);
    }
}

void effect_model_pair_spin_first(Obj *e)
{
    e->models[0]->rotation.x += 364;
    e->models[0]->rotation.x &= 0xffff;
    e->models[0]->rotation.y += 1820;
    e->models[0]->rotation.y &= 0xffff;
}

void effect_orbit_player_bob_child(Obj *e)
{
    Vec3 target;
    Obj *owner = e->owner;
    matrix_extract_origin_thunk(((Model *)player_table_node4[owner->id].model)->transform, &target);
    e->rotation = owner->rotation;
    target.x -= 50.0f * math_sin_angle16(e->rotation.y);
    target.z -= 50.0f * math_cos_angle16(e->rotation.y);
    target.y += 50.0f + 80.0f * math_sin_angle16(e->wave);
    e->wave += 1024;
    e->position.x += (target.x - e->position.x) / 20.0f;
    e->position.y += (target.y - e->position.y) / 20.0f;
    e->position.z += (target.z - e->position.z) / 20.0f;
}
void effect_orbit_player_bob_follow(Obj *e)
{
    Vec3 target;
    Obj *owner = e->owner;
    matrix_extract_origin_thunk(((Model *)player_table_node4[owner->id].model)->transform, &target);
    e->rotation = owner->rotation;
    target.x -= 50.0f * math_sin_angle16(e->rotation.y);
    target.z -= 50.0f * math_cos_angle16(e->rotation.y);
    target.y += 50.0f + 80.0f * math_sin_angle16(e->wave);
    e->wave += 1024;
    e->position.x += (target.x - e->position.x) / 20.0f;
    e->position.y += (target.y - e->position.y) / 20.0f;
    e->position.z += (target.z - e->position.z) / 20.0f;
}
void effect_orbit_player_raised(Obj *e)
{
    Vec3 target;
    Obj *owner = e->owner;
    matrix_extract_origin_thunk(((Model *)player_table_node4[owner->id].model)->transform, &target);
    target.y += 50.0f;
    e->rotation.y += 1024;
    e->rotation.y &= 0xffff;
    target.x += 120.0f * math_sin_angle16(e->rotation.y);
    target.z += 120.0f * math_cos_angle16(e->rotation.y);
    e->position.x += (target.x - e->position.x) / 20.0f;
    e->position.y += (target.y - e->position.y) / 20.0f;
    e->position.z += (target.z - e->position.z) / 20.0f;
}
void effect_orbit_player_level(Obj *e)
{
    Vec3 target;
    Obj *owner = e->owner;
    matrix_extract_origin_thunk(((Model *)player_table_node4[owner->id].model)->transform, &target);
    e->rotation.y += 1024;
    e->rotation.y &= 0xffff;
    target.x += 100.0f * math_sin_angle16(e->rotation.y);
    target.z += 100.0f * math_cos_angle16(e->rotation.y);
    e->position.x += (target.x - e->position.x) / 20.0f;
    e->position.y += (target.y - e->position.y) / 20.0f;
    e->position.z += (target.z - e->position.z) / 20.0f;
}
void effect_spin_follow_player_model(Obj *e)
{
    Vec3 target;
    Obj *owner = e->owner;
    matrix_extract_origin_thunk(((Model *)player_table_node12[owner->id].model)->transform,
                                &target);
    target.y += 50.0f;
    e->rotation.y += 2048;
    e->rotation.y &= 0xffff;
    target.x += 10.0f * math_sin_angle16(e->rotation.y);
    target.z += 10.0f * math_cos_angle16(e->rotation.y);
    e->position.x += (target.x - e->position.x) / 4.0f;
    e->position.y += (target.y - e->position.y) / 4.0f;
    e->position.z += (target.z - e->position.z) / 4.0f;
}
int effect_latch_player_mode_value(Obj *e)
{
    GamePlayer *pl = (GamePlayer *)e->owner;
    ModeLatch *latch = &e->latch;
    if (pl->action == 26) {
        if (latch->value == 0)
            latch->value = pl->mode_value;
    } else if (pl->action == 33) {
        if (latch->value == 0)
            latch->value = 99;
    } else {
        latch->value = 0;
    }
    return latch->value;
}
int effect_player_mode_latch_changed(Obj *e)
{
    GamePlayer *pl = (GamePlayer *)e->owner;
    ModeLatch *latch = &e->latch;
    int want;
    if (pl->action == 26)
        want = pl->mode_value;
    else if (pl->action == 33)
        want = 99;
    if (latch->value != want) {
        latch->value = 0;
        return 1;
    }
    return 0;
}
int effect_owner_mode32_value(Obj *e)
{
    GamePlayer *pl = (GamePlayer *)e->owner;
    if (pl->action == 32)
        return pl->grab_value;
    return 0;
}
int effect_owner_mode_level_code(Obj *e)
{
    GamePlayer *pl = (GamePlayer *)e->owner;
    if (pl->action == 20) {
        if (pl->state <= 1)
            return 1;
        return 2;
    }
    if (pl->action == 24)
        return 3;
    return 0;
}
void effect_orbit_mode_select_tick(Obj *e)
{
    int v;
    e->flash[0] = e->flash[1] = 0;
    e->hold = 0;
    e->scale.x += (-e->scale.x + 0.1f) / 10.0f;
    e->scale.y += (-e->scale.y + 0.1f) / 10.0f;
    e->scale.z += (-e->scale.z + 0.1f) / 10.0f;
    if ((v = effect_latch_player_mode_value(e)) != 0) {
        e->mode_kind = 1;
        e->subphase = 0;
        e->value = v;
        e->hold = 240;
    } else if ((v = effect_owner_mode32_value(e)) != 0) {
        e->mode_kind = 2;
        e->subphase = 0;
        e->value = v;
    } else if ((v = effect_owner_mode_level_code(e)) != 0) {
        e->mode_kind = 3;
        e->subphase = 0;
        e->value = v;
    }
    effect_orbit_player_bob_child(e);
}
void effect_orbit_launch_burst_tick(Obj *e)
{
    GamePlayer *owner = (GamePlayer *)e->owner;
    switch (e->state) {
    case 0:
        e->state++;
        e->step_timer = 0;
    case 1:
        if (++e->step_timer == 19) {
            e->state++;
            e->step_timer = 60;
            e->accel.x = 20.0f * math_sin_angle16(e->rotation.y);
            e->accel.z = 20.0f * math_cos_angle16(e->rotation.y);
            e->accel.y = 0.0f;
        }
        matrix_extract_origin_thunk(((Model *)player_table_node12[owner->player].model)->transform,
                                    &e->vel_goal);
        e->position.x += (e->vel_goal.x - e->position.x) / 5.0f;
        e->position.y += (e->vel_goal.y - e->position.y) / 5.0f;
        e->position.z += (e->vel_goal.z - e->position.z) / 5.0f;
        break;
    case 2:
        e->vel_goal.x += e->accel.x;
        e->vel_goal.y += e->accel.y;
        e->vel_goal.z += e->accel.z;
        if (e->step_timer % 12 == 0)
            effect_side_burst_spawn(e, 0);
        if (--e->step_timer == 0)
            e->state++;
        e->position.x += (e->vel_goal.x - e->position.x) / 10.0f;
        e->position.y += (e->vel_goal.y - e->position.y) / 10.0f;
        e->position.z += (e->vel_goal.z - e->position.z) / 10.0f;
        break;
    default:
        e->subphase++;
        break;
    }
}

void effect_owner_follow_orb_tick(Obj *o)
{
    Obj *owner = o->owner;
    Vec3 target;
    switch (o->state) {
    case 0:
        o->state++;
        o->step_timer = 0;
    case 1:
        o->step_timer++;
        o->scale.x += 0.02f;
        if (o->scale.x > 0.2f)
            o->scale.x = 0.2f;
        o->scale.y = o->scale.z = o->scale.x;
        if (o->step_timer == 32) {
            o->state++;
            o->vel_goal.z = 0.0f;
            o->vel_goal.x = 0.0f;
            o->accel.z = 0.0f;
            o->accel.x = 0.0f;
            o->vel_goal.y = -10.0f;
            o->accel.y = -5.0f;
        }
        if (o->step_timer < 16) {
            matrix_extract_origin_thunk(((Model *)player_table[owner->id].models[12])->transform,
                                        &target);
            o->vel_goal = owner->position;
            o->vel_goal.y = target.y + 20.0f;
            o->position.x += (o->vel_goal.x - o->position.x) / 5.0f;
            o->position.y += (o->vel_goal.y - o->position.y) / 5.0f;
            o->position.z += (o->vel_goal.z - o->position.z) / 5.0f;
        } else {
            matrix_extract_origin_thunk(((Model *)player_table[owner->id].models[12])->transform,
                                        &target);
            o->position = owner->position;
            o->position.y = target.y + 20.0f;
        }
        break;
    case 2:
        o->scale.x += 0.02f;
        if (o->scale.x > 0.2f)
            o->scale.x = 0.2f;
        if (collision_body_rising(o)) {
            o->state++;
            effect_spawn_radial_player_burst_ring(o, 0);
            player_voice_play_at(owner, 36, &o->position);
            camera_all_slots_apply_shake(effect_follow_orb_camera_shakes[0]);
            o->flash[0] = ~(1 << o->id);
            actor_select_player_animation(o, 99);
            o->scale.x = o->scale.x * 2.0f;
        } else {
            o->vel_goal.y += o->accel.y;
            o->position.y += o->vel_goal.y;
        }
        o->scale.y = o->scale.z = o->scale.x;
        break;
    default:
        o->scale.x += 0.01f;
        if (o->scale.x > 0.1f)
            o->scale.x = 0.1f;
        o->scale.y = o->scale.z = o->scale.x;
        o->flash[0] = 0;
    }
}

void effect_turn_toward_owner_target(Obj *e, int degrees)
{
    Vec3 delta;
    Vec3 *d = &delta;
    int angle, turn, step, applied;
    *d = ((GamePlayer *)e->owner)->aim;
    d->x = d->x - e->position.x;
    d->y = d->y - e->position.y;
    d->z = d->z - e->position.z;
    if (d->x == 0.0f)
        d->x = 0.000001f;
    angle = math_atan_angle16(-d->z / d->x) & 0xffff;
    if (d->x < 0.0f)
        angle += 0x8000;
    angle = (unsigned short)(angle + 0x4000);
    turn = angle;
    turn = (unsigned short)(turn - e->rotation.y);
    if (turn & 0x8000)
        turn |= 0xffff0000;
    step = (int)(((float)degrees * 65536.0f) / 360.0f);
    applied = turn > 0 ? step : -step;
    e->rotation.y = (unsigned short)(e->rotation.y + applied);
    angle = math_atan_angle16(-math_signed_sqrt(d->x * d->x + d->z * d->z) / d->y);
    if (d->y < 0.0f)
        angle += 0x8000;
    angle = (unsigned short)(angle + 0x4000);
    {
        int heading = angle;
        turn = -heading;
    }
    turn = (unsigned short)(turn - e->rotation.x);
    if (turn & 0x8000)
        turn |= 0xffff0000;
    applied = turn > 0 ? step : -step;
    e->rotation.x = (unsigned short)(e->rotation.x + applied);
}


void effect_orbit_turret_burst_tick(Obj *e)
{
    Obj *owner = e->owner;
    Vec3 attachment, scale;
    switch (e->state) {
    case 0:
        e->state++;
        e->phase25 = 0;
        e->step_timer = 0;
    case 1:
        matrix_extract_origin_thunk(((Model *)player_table_node12[owner->id].model)->transform,
                                    &attachment);
        e->vel_goal = owner->position;
        e->vel_goal.y = attachment.y + 100.0f;
        switch (e->phase25) {
        case 0:
            e->scale.z -= 0.01f;
            if (e->scale.z < 0.01f) {
                e->scale.z = 0.01f;
                e->phase25++;
                e->step26 = 0;
                effect_model_pair_set_variant(e, 1);
                e->step_timer = 0;
            }
            e->scale.x = e->scale.y = e->scale.z;
            break;
        case 1:
            e->rotation.y += 0x1555;
            e->rotation.y &= 0xffff;
            e->scale.z += 0.01f;
            e->step_timer++;
            camera_all_slots_apply_shake(camera_shake_presets[0]);
            if (e->scale.z > 0.3f) {
                e->scale.z = 0.3f;
                e->rotation.y = actor_heading_to_goal_point(owner);
                e->rotation.z = 0;
                e->rotation.x = 0;
                e->phase25++;
                e->step26 = 0;
                e->step_timer = 0;
            }
            e->scale.x = e->scale.y = e->scale.z;
            scale.x = scale.y = scale.z = e->scale.x * 0.7f;
            effect_spawn_trail_particle(e, 1, &e->position, &scale);
            break;
        case 2:
            switch (e->step26) {
            case 0:
                e->step26++;
                e->step_timer = 0;
            case 1:
                effect_turn_toward_owner_target(e, 3);
                if (++e->step_timer == 30) {
                    e->step26++;
                    e->step_timer = 0;
                }
                if (e->step_timer % 3 == 0) {
                    scale.x = scale.y = scale.z = 0.2f;
                    effect_spawn_trail_particle(e, 1, &e->position, &scale);
                }
                break;
            case 2:
                e->step_timer++;
                if (e->step_timer % 3 == 0) {
                    scale.x = scale.y = scale.z = 0.2f;
                    effect_spawn_trail_particle(e, 1, &e->position, &scale);
                }
                e->models[1]->rotation.x += 0x222;
                if (e->models[1]->rotation.x >= 0x1555) {
                    e->models[1]->rotation.x = 0x1555;
                    e->step26++;
                    e->step_timer = 0;
                    break;
                } else {
                    break;
                }
            default:
                e->phase25++;
                e->step26 = 0;
                break;
            }
            break;
        case 3:
            switch (e->step26) {
            case 0:
                e->step26++;
                e->delay = 5;
                e->step_timer = 20;
            default:
                effect_turn_toward_owner_target(e, 3);
                if (--e->step_timer == 0) {
                    e->step_timer = 20;
                    if (--e->delay == 0) {
                        e->phase25++;
                        e->step26 = 0;
                    }
                    e->position.x -= math_sin_angle16(e->rotation.y) * 100.0f;
                    e->position.z -= math_cos_angle16(e->rotation.y) * 100.0f;
                    effect_spawn_trail_projectile(e, 0);
                    player_voice_play_at(owner, 38, &e->position);
                }
                if (e->step_timer % 6 == 0) {
                    scale.x = scale.y = scale.z = 0.2f;
                    effect_spawn_trail_particle(e, 1, &e->position, &scale);
                }
                break;
            }
            break;
        case 4:
            e->models[1]->rotation.x -= 0x222;
            if (e->models[1]->rotation.x < 0) {
                e->phase25++;
                e->step26 = 0;
                e->models[1]->rotation.x = 0;
            }
            break;
        case 5:
            e->scale.z -= 0.01f;
            if (e->scale.z < 0.01f) {
                e->scale.z = 0.01f;
                e->phase25++;
                e->step26 = 0;
                effect_model_pair_set_variant(e, 0);
            }
            e->scale.x = e->scale.y = e->scale.z;
            break;
        default:
            e->state++;
            e->phase25 = 0;
            e->step26 = 0;
            break;
        }
        e->position.x += (e->vel_goal.x - e->position.x) / 5.0f;
        e->position.y += (e->vel_goal.y - e->position.y) / 5.0f;
        e->position.z += (e->vel_goal.z - e->position.z) / 5.0f;
        break;
    }
}

void effect_orbit_shrink_return_tick(Obj *e)
{
    Obj *owner = e->owner;
    switch (e->state) {
    case 0:
        e->state++;
        e->step_timer = 60;
    case 1:
        if (--e->step_timer == 0)
            e->state++;
        matrix_extract_origin_thunk(((Model *)player_table_node12[owner->id].model)->transform,
                                    &e->vel_goal);
        e->scale.x -= 0.005f;
        if (e->scale.x < 0.05f)
            e->scale.x = 0.05f;
        e->scale.y = e->scale.z = e->scale.x;
        e->position.x += (e->vel_goal.x - e->position.x) / 5.0f;
        e->position.y += (e->vel_goal.y - e->position.y) / 5.0f;
        e->position.z += (e->vel_goal.z - e->position.z) / 5.0f;
        break;
    default:
        e->subphase++;
        break;
    }
}

void effect_orbit_action_dispatch(Obj *e)
{
    switch (e->subphase) {
    case 0:
        e->subphase++;
        e->state = 0;
        e->delay = 300;
        e->flash[0] = 0;
        e->flash[1] = 0;
        e->hold = 240;
        effect_model_pair_set_variant(e, 0);
    case 1:
        if (effect_player_mode_latch_changed(e)) {
            e->subphase++;
            return;
        }
        switch (e->value) {
        case 3:
            effect_model_pair_spin_first(e);
            effect_orbit_launch_burst_tick(e);
            return;
            break;
        case 1:
            effect_model_pair_spin_first(e);
            effect_owner_follow_orb_tick(e);
            return;
            break;
        case 4:
            effect_model_pair_spin_first(e);
            effect_owner_follow_orb_tick(e);
            return;
            break;
        case 2:
        case 5:
            effect_orbit_turret_burst_tick(e);
            return;
            break;
        case 0:
            effect_model_pair_spin_first(e);
            effect_orbit_shrink_return_tick(e);
            return;
            break;
        default:
            effect_model_pair_spin_first(e);
            e->scale.z -= 0.02f;
            if (e->scale.z < 0.2f)
                e->scale.z = 0.2f;
            e->scale.x = e->scale.y = e->scale.z;
            break;
        }
        break;
    default:
        e->subphase = 0;
        e->mode_kind = 0;
        effect_model_pair_set_variant(e, 0);
    }
    effect_orbit_player_bob_follow(e);
}

void effect_orbit_grab_shrink_tick(Obj *e)
{
    GamePlayer *owner = (GamePlayer *)e->owner;
    switch (e->subphase) {
    case 0:
        e->subphase++;
        e->delay = 10;
        e->flash[0] = 0;
        e->flash[1] = 0;
        e->hold = 0;
        effect_model_pair_set_variant(e, 0);
    case 1:
        if (owner->action != 32 && owner->action != 14)
            e->subphase++;
        e->scale.z -= 0.005f;
        if (e->scale.z < 0.05f)
            e->scale.z = 0.05f;
        e->scale.x = e->scale.y = e->scale.z;
        break;
    default:
        e->subphase = 0;
        e->mode_kind = 0;
        effect_model_pair_set_variant(e, 0);
        break;
    }
}

void effect_orbit_level_mode_tick(Obj *e)
{
    switch (e->subphase) {
    case 0:
        e->subphase++;
        e->delay = 0;
        effect_model_pair_set_variant(e, 0);
    case 1:
        if (!effect_owner_mode_level_code(e))
            e->subphase++;
        switch (e->value) {
        case 1:
            e->scale.x = e->scale.y = e->scale.z = 0.05f;
            effect_orbit_player_raised(e);
            break;
        case 2:
            e->scale.x = e->scale.y = e->scale.z = 0.05f;
            effect_orbit_player_level(e);
            break;
        case 3:
        default:
            e->hold = 0;
            e->scale.x = e->scale.y = e->scale.z = 0.05f;
            effect_spin_follow_player_model(e);
            break;
        }
        break;
    default:
        e->subphase = 0;
        e->mode_kind = 0;
        effect_model_pair_set_variant(e, 0);
        break;
    }
}

void effect_orbit_master_tick(Obj *e)
{
    GamePlayer *owner = (GamePlayer *)e->owner;
    e->enabled = owner->visible;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 60;
    case 1:
        if (!owner->form)
            e->phase++;
        switch (e->mode_kind) {
        case 1:
            effect_orbit_action_dispatch(e);
            break;
        case 2:
            effect_model_pair_spin_first(e);
            effect_orbit_grab_shrink_tick(e);
            break;
        case 3:
            effect_model_pair_spin_first(e);
            effect_orbit_level_mode_tick(e);
            break;
        case 0:
        default:
            effect_model_pair_spin_first(e);
            effect_orbit_mode_select_tick(e);
            break;
        }
        effect_model_pair_sync_second_scale(e);
        break;
    case 2:
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spawn_trail_projectile(Obj *owner, signed char variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(5, player_effect_model_banks[owner->id]))) != 0) {
        e->id = owner->id;
        e->head.callback = effect_trail_projectile_tick;
        e->owner = owner;
        e->variant = variant;
        e->rotation = owner->rotation;
        e->scale.x = e->scale.y = e->scale.z = 0.2f;
        e->position = owner->position;
        e->position.y -= 50.0f;
        e->enabled = 1;
        e->flags = 31;
        e->prio = 33;
        model_bank_bind_part_origin(e->models[0], 0, 5, player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        e->models[0]->scale.x = e->models[0]->scale.y = e->models[0]->scale.z = 1.0f;
        collision_body_config_set(e, 1, 53, 2, 256, ~(1 << e->id), 0, 240);
        actor_select_player_animation(e, 101);
        e->flash[1] = 0;
    }
}
void effect_trail_projectile_tick(Obj *e)
{
    Vec3 scale;
    float speed;
    e->enabled = e->owner->enabled;
    e->models[0]->rotation.x += 5461;
    e->models[0]->rotation.x &= 0xffff;
    e->models[0]->rotation.y += 1820;
    e->models[0]->rotation.y &= 0xffff;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->mode_kind = 0;
        e->timer = 600;
        e->wave = 0;
        speed = 50.0f;
        e->vel_goal.x = math_sin_angle16(e->rotation.y) * math_cos_angle16(e->rotation.x) * speed;
        e->vel_goal.z = math_cos_angle16(e->rotation.y) * math_cos_angle16(e->rotation.x) * speed;
        e->vel_goal.y = -(math_sin_angle16(e->rotation.x) * speed);
    case 1:
        e->wave++;
        if (e->wave <= 5)
            e->hold = 0;
        else
            e->hold = 240;
        if (e->timer % 4 == 0) {
            scale.x = scale.y = scale.z = 0.2f;
            effect_spawn_trail_particle(e, 0, &e->position, &scale);
        }
        if (e->contact || collision_region_list_has_entries(e)) {
            e->phase++;
            effect_spawn_spinning_ring(e);
        } else if (--e->timer == 0)
            e->phase++;
        e->position.x += e->vel_goal.x;
        e->position.z += e->vel_goal.z;
        e->position.y += e->vel_goal.y;
        break;
    case 2:
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_ring_grow_fade_tick(Obj *);
void effect_spawn_trail_particle(Obj *owner, signed char variant, Vec3 *position, Vec3 *scale)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = owner->id;
        e->head.callback = effect_trail_particle_tick;
        e->owner = owner;
        e->scale = *scale;
        e->variant = variant;
        e->rotation = owner->rotation;
        e->position = *position;
        e->delay = 4;
        e->step_timer = rand() % 16;
        e->enabled = 1;
        e->flags = 31;
        e->prio = 33;
        model_bank_bind_part_origin(e->models[0], e->step_timer, 2,
                                    player_effect_model_banks[e->id]);
        e->models[0]->active = 1;
        e->models[0]->flags = 575;
        e->models[0]->scale.x = e->scale.x;
        e->models[0]->scale.y = e->scale.y;
        e->models[0]->scale.z = e->scale.z;
        e->models[0]->alpha = 1.0f;
        e->models[0]->red = 1.0f;
        e->models[0]->green = 1.0f;
        e->models[0]->blue = 1.0f;
    }
}
void effect_advance_trail_frame(Obj *e)
{
    if (++e->step_timer >= 16)
        e->step_timer = 0;
    model_bank_bind_part_origin(e->models[0], e->step_timer, 2, player_effect_model_banks[e->id]);
}
void effect_trail_particle_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        switch (e->variant) {
        case 0:
            e->accel.x = e->accel.z = e->accel.y = 0.0f;
            e->vel_goal.x = e->vel_goal.z = e->vel_goal.y = 0.0f;
            e->timer = 15;
            break;
        case 1:
        default:
            e->timer = 10;
            e->position.y -= 50.0f;
            e->accel.x = e->accel.z = e->accel.y = 0.0f;
            e->vel_goal.x = math_sin_angle16(((int)((float)(rand() % 90) * 65536.0f / 360.0f) +
                                              e->rotation.y - 8192) &
                                             0xffff) *
                            20.0f;
            e->vel_goal.z = math_cos_angle16(((int)((float)(rand() % 90) * 65536.0f / 360.0f) +
                                              e->rotation.y - 8192) &
                                             0xffff) *
                            20.0f;
            e->accel.y = (float)(rand() % 2) + 0.5f;
            e->vel_goal.y = -(math_tan_angle16(e->rotation.x) * 20.0f);
            if (e->vel_goal.y < -10.0f)
                e->vel_goal.y = -10.0f;
            break;
        }
    case 1:
        effect_advance_trail_frame(e);
        switch (e->variant) {
        case 0:
            break;
        case 1:
        default:
            if (e->vel_goal.y > 10.0f) {
                e->vel_goal.y = 10.0f;
                e->accel.y = 0.0f;
            }
            break;
        }
        if (--e->timer == 0) {
            e->phase++;
            e->timer = 15;
            e->vel_goal.x = math_sin_angle16(e->rotation.y) * 2.0f;
            e->vel_goal.z = math_cos_angle16(e->rotation.y) * 2.0f;
            e->vel_goal.y = 2.0f;
        } else {
            e->vel_goal.x += e->accel.x;
            e->vel_goal.y += e->accel.y;
            e->vel_goal.z += e->accel.z;
            e->position.x += e->vel_goal.x;
            e->position.y += e->vel_goal.y;
            e->position.z += e->vel_goal.z;
        }
        break;
    case 2:
        if (--e->timer == 0)
            e->phase++;
        e->models[0]->red -= 0.1f;
        e->models[0]->green -= 0.1f;
        e->models[0]->blue -= 0.1f;
        if (e->models[0]->red < 0.0f)
            e->models[0]->red = 0.0f;
        if (e->models[0]->green < 0.0f)
            e->models[0]->green = 0.0f;
        if (e->models[0]->blue < 0.0f)
            e->models[0]->blue = 0.0f;
        e->position.x += e->vel_goal.x;
        e->position.y += e->vel_goal.y;
        e->position.z += e->vel_goal.z;
        effect_advance_trail_frame(e);
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_ring_grow_fade_tick(Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->accel.y = e->accel.x / 10.0f;
    case 1:
        e->rotation.y += 109;
        e->scale.x += e->accel.y;
        e->scale.y += e->accel.y;
        e->scale.z += e->accel.y;
        switch (e->mode_kind) {
        case 0:
            if (!(e->scale.x < e->accel.x)) {
                e->mode_kind++;
                e->vel_goal.x = 0.1f;
                e->wave = 0;
            }
            break;
        case 1:
            e->wave++;
            if (e->wave == 5)
                *(short *)((char *)e + 298) = 0;
            e->alpha -= e->vel_goal.x;
            if (!(e->alpha > 0.0f))
                e->phase++;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_spinning_ring(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(32, effect_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 32, effect_model_bank);
        e->models[0]->active = 1;
        e->models[0]->flags = 15;
        e->id = owner->id;
        e->head.callback = effect_ring_grow_fade_tick;
        e->alpha = 1.0f;
        e->enabled = 1;
        e->owner = owner;
        e->accel.x = 0.8f;
        e->rotation = effect_spinning_ring_zero_rotation;
        e->scale = effect_spinning_ring_zero_scale;
        e->flags = 1055;
        e->prio = 33;
        collision_body_config_set(e, 1, 54, 2, 256, ~(1 << e->id), 0, 0);
        actor_select_player_animation(e, 102);
        e->position = owner->position;
    }
}
