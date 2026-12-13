/* @unit 0c169524-0c16ac5c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
extern char effect_follow_owner_bob_offsets[];
extern const int effect_attached_glow_start_frames[];
extern const int effect_attached_glow_parts[];
typedef ModelPart Model;
typedef struct {
    signed char count, frame;
} Work;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase, step, substep, count;
    char pad25[3];
    short timer, timer2;
    short wait, delay;
    char pad36[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, acceleration;
    char pad100[68];
    signed char visible, s169, s170, s171;
    short fade;
    char pad174[6];
    Vec3 color;
    char pad192[4];
    Model *parts[27];
    char pad304;
    signed char hit;
    char pad306[1052 - 306];
    Work work;
};
extern int effect_model_bank;
#define effect_attached_glow_start_frames (effect_attached_glow_start_frames)
#define effect_attached_glow_parts (effect_attached_glow_parts)
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void collision_body_config_set(Obj *, signed char, signed char, signed char, short, short,
                                      short, short);
extern void actor_select_default_animation(Obj *, int);
extern void vec3_transform_vector_with_matrix(Vec3 *, float *);
extern void object_destroy_and_unlink(Obj *);
typedef struct {
    char pad0[352];
    float life;
    char pad356[14348 - 356];
    Vec3 target;
    char pad[14648 - 14360];
} GlowPlayer;
typedef struct {
    Obj *body;
    char pad[14648 - 4];
} GlowPlayerBody;
extern GlowPlayerBody player_table_node4[];
extern GamePlayer player_table[];
#define player_table ((GlowPlayer *)player_table) /* this unit's view */
extern int actor_compute_target_pitch(Obj *, Vec3 *);
extern void actor_transform_elevated_offset(Obj *, float);
extern int collision_body_rising(Obj *);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void effect_spawn_audible_puff(int, Vec3 *, int, float);
extern void effect_variant_burst_spawn(Vec3 *, int, int);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void matrix_extract_origin_thunk(float *, Vec3 *);
extern int rand(void);
extern void actor_track_target_yaw_pitch(Obj *, Vec3 *, int, float);
void effect_homing_orb_tick(Obj *o);
void effect_spinning_shot_tick(Obj *o);
void effect_trail_shot_tick(Obj *o);
void effect_shot_burst_tick(Obj *o);
void effect_shot_spark_tick(Obj *o);
void effect_spawn_shot_burst(Obj *parent, int variant);
void effect_spawn_shot_spark(Obj *parent, int kind, Vec3 *position);

void effect_register_collision_sound(Obj *obj, signed char collide, signed char sound)
{
    collision_body_config_set(obj, 3, collide, 0, 256, ~(1 << obj->id), 0, 240);
    actor_select_default_animation(obj, sound);
}

void effect_add_part_spin(Obj *o, int index, int delta)
{
    o->parts[index]->rotation.z += delta;
}

void effect_glow_frame_timer_set(Obj *o, signed char count, signed char frame)
{
    Work *w = &o->work;
    w->count = count;
    w->frame = frame;
}

int effect_glow_frame_timer_step(Obj *o, signed char count, signed char first, signed char last)
{
    Work *w = &o->work;
    if (--w->count <= 0) {
        w->count = count;
        if (++w->frame > last)
            w->frame = first;
        return 1;
    }
    return 0;
}

void effect_attached_glow_tick(Obj *o)
{
    Vec3 p;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 60;
        p.x = 0.0f;
        p.y = 10.0f;
        p.z = 0.0f;
        vec3_transform_vector_with_matrix(
            &p, o->owner->parts[effect_attached_glow_parts[o->variant]]->transform);
        o->position = p;
        o->rotation.y = o->owner->rotation.y;
        o->rotation.x = -8192;
    case 1:
        if (--o->timer <= 0)
            o->phase = 99;
        switch (o->subphase) {
        case 0:
            o->scale.z += 0.1f;
            if (!(0.5f > o->scale.z)) {
                o->scale.z = 0.5f;
                o->subphase++;
                o->fade |= 0x200;
                o->color.x = o->color.y = o->color.z = 1.0f;
            }
            break;
        case 1:
            o->scale.z += 0.01f;
            o->color.z -= 0.1f;
            if (!(o->color.z > 0.0f)) {
                o->color.z = 0.0f;
                o->subphase++;
            }
            o->color.x = o->color.y = o->color.z;
            break;
        default:
            o->phase++;
            break;
        }
        o->scale.x = o->scale.y = o->scale.z;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_attached_glow(Obj *owner, int variant)
{
    Obj *o;
    int frame, res;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = owner->id;
        o->visible = 1;
        o->fade = 31;
        o->s169 = 33;
        o->callback = effect_attached_glow_tick;
        o->variant = variant;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        res = effect_model_bank;
        frame = effect_attached_glow_start_frames[o->variant];
        model_bank_bind_part_origin(o->parts[0], frame, 75, res);
        o->parts[0]->active = 1;
        o->parts[0]->flags = 15;
        o->owner = owner;
        o->rotation.y = 0x8000;
    }
}

void effect_spinning_shot_tick(Obj *o)
{
    GlowPlayer *pl = &player_table[o->id];
    Vec3 p;
    int a;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 180;
        p = pl->target;
        p.y += 100.0f;
        a = actor_compute_target_pitch(o, &p);
        if (a > 11832)
            a = 11832;
        if (a < 4551)
            a = 4551;
        o->rotation.x = a;
        actor_transform_elevated_offset(o, 20.0f);
    case 1:
        effect_add_part_spin(o, 0, 1820);
        effect_add_part_spin(o, 1, -3640);
        effect_add_part_spin(o, 2, -2730);
        o->scale.z += 0.1f;
        if (o->scale.z > 1.2f)
            o->scale.z = 1.2f;
        o->scale.x = o->scale.y = o->scale.z;
        if (collision_body_rising(o))
            o->phase++;
        else {
            vector3_add_in_place(&o->position, &o->velocity);
            vector3_add_in_place(&o->velocity, &o->acceleration);
        }
        if (--o->timer <= 0)
            o->phase = 99;
        break;
    case 2:
        o->phase++;
        effect_spawn_audible_puff(o->id, &o->position, 2, 0.1f);
        effect_variant_burst_spawn(&o->position, 0, o->id);
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_spinning_shot(Obj *owner, int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             1, 0, model_bank_get_part_count(57, effect_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 57, effect_model_bank);
        o->id = owner->id;
        o->visible = 1;
        o->fade = 31;
        o->s169 = 33;
        o->callback = effect_spinning_shot_tick;
        o->variant = variant;
        matrix_extract_origin_thunk(owner->parts[2]->transform, &o->position);
        o->rotation = owner->rotation;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        o->owner = owner;
        effect_register_collision_sound(o, 41, 97);
    }
}

void effect_trail_shot_tick(Obj *o)
{
    GlowPlayer *pl = &player_table[o->id];
    Vec3 p;
    int a;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 180;
        p = pl->target;
        p.y += 100.0f;
        a = actor_compute_target_pitch(o, &p);
        if (a > 11832)
            a = 11832;
        if (a < 4551)
            a = 4551;
        o->rotation.x = a;
        actor_transform_elevated_offset(o, 30.0f);
    case 1:
        o->scale.z += 0.1f;
        if (o->scale.z > 1.2f)
            o->scale.z = 1.2f;
        o->scale.x = o->scale.y = o->scale.z;
        if (collision_body_rising(o))
            o->phase++;
        else {
            vector3_add_in_place(&o->position, &o->velocity);
            vector3_add_in_place(&o->velocity, &o->acceleration);
        }
        if (--o->timer2 <= 0) {
            o->timer2 = 10;
            effect_spawn_shot_spark(o, 1, &o->position);
        }
        if (--o->timer <= 0)
            o->phase = 99;
        break;
    case 2:
        o->phase++;
        effect_spawn_shot_burst(o, o->variant);
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_trail_shot(Obj *owner, int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(1, 0, 1)) != 0) {
        o->id = owner->id;
        o->visible = 1;
        o->fade = 31;
        o->s169 = 33;
        o->callback = effect_trail_shot_tick;
        o->variant = variant;
        matrix_extract_origin_thunk(owner->parts[2]->transform, &o->position);
        o->rotation = owner->rotation;
        o->rotation.x = 0x1555;
        model_bank_bind_part_origin(o->parts[0], 1, 67, effect_model_bank);
        o->parts[0]->active = 1;
        o->parts[0]->flags = 15;
        o->owner = owner;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        effect_register_collision_sound(o, 41, 98);
    }
}

void effect_shot_burst_tick(Obj *o)
{
    Vec3 p;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 180;
        o->timer2 = 0;
    case 1:
        if (--o->timer <= 0)
            o->phase = 99;
        switch (o->subphase) {
        case 0:
            o->parts[0]->scale.z += 0.1f;
            if (!(1.0f > o->parts[0]->scale.z)) {
                o->parts[0]->scale.z = 1.0f;
                o->subphase++;
            }
            o->parts[0]->scale.x = o->parts[0]->scale.y = o->parts[0]->scale.z;
            break;
        case 1:
            o->parts[1]->scale.z += 0.1f;
            if (!(1.0f > o->parts[1]->scale.z)) {
                o->parts[1]->scale.z = 1.0f;
                o->subphase++;
            }
            o->parts[1]->scale.x = o->parts[1]->scale.y = o->parts[1]->scale.z;
            break;
        case 2:
            o->parts[0]->scale.z -= 0.05f;
            if (!(o->parts[0]->scale.z > 0.0f)) {
                o->parts[0]->scale.z = 0.0f;
                o->subphase++;
            }
            o->parts[0]->scale.x = o->parts[0]->scale.y = o->parts[0]->scale.z;
            break;
        default:
            break;
        }
        if (o->subphase >= 1) {
            if (--o->timer2 <= 0) {
                o->timer2 = 180;
                p.x = (o->position.x + (float)(rand() % 51)) + -50.0f;
                p.y = (o->position.y + (float)(rand() % 51)) + -50.0f;
                p.z = (o->position.z + (float)(rand() % 51)) + -50.0f;
                effect_spawn_shot_spark(o, 0, &p);
            }
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_shot_burst(Obj *parent, int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(1, 0, 2)) == 0)
        return;
    o->id = parent->id;
    o->visible = 1;
    o->fade = 15;
    o->s169 = 33;
    o->callback = effect_shot_burst_tick;
    o->variant = variant;
    o->position = parent->position;
    o->rotation.y = parent->rotation.y;
    o->scale.x = o->scale.y = o->scale.z = 1.0f;
    model_bank_bind_part_origin(o->parts[0], 7, 67, effect_model_bank);
    o->parts[0]->active = 1;
    o->parts[0]->flags = 31;
    o->parts[0]->scale.x = o->parts[0]->scale.y = o->parts[0]->scale.z = 0.0f;
    model_bank_bind_part_origin(o->parts[1], 2, 67, effect_model_bank);
    o->parts[1]->active = 1;
    o->parts[1]->flags = 31;
    o->parts[1]->scale.x = o->parts[1]->scale.y = o->parts[1]->scale.z = 0.0f;
    o->owner = parent;
    effect_register_collision_sound(o, 41, 119);
}

void effect_shot_spark_tick(Obj *o)
{
    Work *w = &o->work;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = o->variant == 0 ? 180 : 30;
    case 1:
        if (--o->timer <= 0)
            o->phase = 99;
        if (effect_glow_frame_timer_step(o, 4, 3, 6))
            model_bank_bind_part_origin(o->parts[0], w->frame, 67, effect_model_bank);
        vector3_add_in_place(&o->position, &o->velocity);
        vector3_add_in_place(&o->velocity, &o->acceleration);
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_shot_spark(Obj *parent, int kind, Vec3 *position)
{
    Obj *e;
    Work *w;
    if ((e = object_create_with_initializer(5, 0, 1)) == 0)
        return;
    e->id = parent->id;
    e->visible = 1;
    e->fade = 33;
    e->s169 = 33;
    e->callback = effect_shot_spark_tick;
    e->variant = kind;
    e->position = *position;
    e->rotation = parent->rotation;
    e->position.y += 100.0f;
    w = &e->work;
    w->frame = 3;
    w->count = 4;
    model_bank_bind_part_origin(e->parts[0], w->frame, 67, effect_model_bank);
    e->parts[0]->active = 1;
    e->parts[0]->flags = 15;
    e->owner = parent;
    if (e->variant) {
        e->velocity.x = -(parent->velocity.x * 0.5f);
        e->velocity.z = -(parent->velocity.z * 0.5f);
        e->velocity.y = -(parent->velocity.y * 0.5f);
        e->position.y += (float)(50 - rand() % 51);
    }
}

void effect_stretch_flash_tick(Obj *o)
{
    Work *w = &o->work;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 60;
    case 1:
        if (--o->timer <= 0)
            o->phase = 99;
        if (effect_glow_frame_timer_step(o, 1, 0, 2))
            model_bank_bind_part_origin(o->parts[0], w->frame, 58, effect_model_bank);
        o->scale.z += 0.05f;
        if (!(1.0f > o->scale.z)) {
            o->scale.z = 1.0f;
            o->phase++;
        }
        o->scale.x = o->scale.z;
        vector3_add_in_place(&o->position, &o->velocity);
        vector3_add_in_place(&o->velocity, &o->acceleration);
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_homing_orb_tick(Obj *o)
{
    GlowPlayer *pl = &player_table[o->id];
    Work *w = &o->work;
    Vec3 p;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 300;
        if (o->variant == 0)
            matrix_extract_origin_thunk(o->owner->parts[2]->transform, &o->position);
        else
            matrix_extract_origin_thunk(o->owner->parts[4]->transform, &o->position);
        effect_glow_frame_timer_set(o, 2, 2);
        o->visible = 1;
        o->parts[1]->flags = 49;
        o->parts[2]->rotation.x = 16384;
        o->parts[3]->rotation.x = 0;
        o->parts[4]->rotation.x = -16384;
        effect_register_collision_sound(o, 41, 99);
    case 1:
        o->scale.z += 0.1f;
        if (o->scale.z > 0.5f)
            o->scale.z = 1.0f;
        o->scale.x = o->scale.y = o->scale.z;
        if (--o->timer <= 0 || o->hit)
            o->phase = 99;
        p = pl->target;
        p.y += 100.0f;
        actor_track_target_yaw_pitch(o, &p, 728, 4.0f);
        o->parts[0]->rotation.y -= 5461;
        o->parts[1]->scale.x = (o->timer & 1) ? 1.0f : 1.5f;
        o->parts[1]->scale.y = o->parts[1]->scale.z = o->parts[1]->scale.x;
        o->parts[2]->rotation.x += 1820;
        o->parts[2]->rotation.y += 7281;
        o->parts[3]->rotation.x += 1820;
        o->parts[3]->rotation.y += 7281;
        o->parts[4]->rotation.x += 1820;
        o->parts[4]->rotation.y += 7281;
        if (effect_glow_frame_timer_step(o, 2, 2, 4)) {
            model_bank_bind_part_origin(o->parts[2], w->frame, 64, effect_model_bank);
            model_bank_bind_part_origin(o->parts[3], w->frame, 64, effect_model_bank);
            model_bank_bind_part_origin(o->parts[4], w->frame, 64, effect_model_bank);
        }
        vector3_add_in_place(&o->position, &o->velocity);
        vector3_add_in_place(&o->velocity, &o->acceleration);
        break;
    case 2:
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_homing_orb(Obj *owner, int variant)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             1, 0, model_bank_get_part_count(64, effect_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 64, effect_model_bank);
        o->id = owner->id;
        o->fade = 31;
        o->s169 = 33;
        o->callback = effect_homing_orb_tick;
        o->variant = variant;
        o->rotation = owner->rotation;
        o->scale.x = o->scale.y = o->scale.z = 0.0f;
        o->owner = owner;
    }
}

extern int actor_heading_to_goal_point(GlowPlayer *);
extern float math_sin_angle16(int);
extern void matrix_load_extension_identity(void);
extern void matrix_rotate_xz_by_angle(int);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern float vector3_point_distance(Vec3 *, Vec3 *);
extern void player_sfx_play_at(int, int, Vec3 *);
typedef struct {
    char pad[1052];
    int spin;
} SpinView;
#define effect_follow_owner_bob_offsets ((Vec3 *)effect_follow_owner_bob_offsets)
extern signed char round_entry_phase;

void effect_turn_toward_owner_heading(Obj *o)
{
    int turn = actor_heading_to_goal_point(&player_table[o->id]);
    if (turn - o->rotation.y > 0x8000)
        turn -= 0x10000;
    if (turn - o->rotation.y < -0x8000)
        turn += 0x10000;
    o->rotation.y += turn - o->rotation.y >= 0 ? 728 : -728;
    o->rotation.y &= 0xffff;
}

void effect_parts_tilt_set(Obj *o, int on)
{
    switch (o->variant) {
    case 0:
    case 1:
        o->parts[0]->rotation.x = on ? 5461 : 0;
        o->parts[1]->rotation.x = on ? -5461 : 0;
        o->parts[2]->rotation.x = on ? -5461 : 0;
        break;
    default:
        o->parts[0]->rotation.x = on ? 5461 : 0;
        o->parts[1]->rotation.x = on ? -5461 : 0;
        o->parts[2]->rotation.x = on ? -5461 : 0;
        o->parts[3]->rotation.x = on ? -5461 : 0;
        o->parts[4]->rotation.x = on ? -5461 : 0;
        break;
    }
}

void effect_side_parts_tilt_set(Obj *o, int on)
{
    switch (o->variant) {
    case 0:
    case 1:
        o->parts[2]->rotation.x = on ? 5461 : 0;
        break;
    default:
        o->parts[2]->rotation.x = o->parts[4]->rotation.x = on ? 5461 : 0;
        break;
    }
}

void effect_parts_swing_step(Obj *o)
{
    int *spin = &((SpinView *)o)->spin;
    int degrees;
    *spin = *spin + 5461;
    degrees = math_sin_angle16(*spin) * 30.0f;
    switch (o->variant) {
    case 0:
    case 1:
        o->parts[3]->rotation.y = degrees * 65536.0f / 360.0f;
        o->parts[4]->rotation.y = -(int)(degrees * 65536.0f / 360.0f);
        break;
    default:
        o->parts[5]->rotation.y = degrees * 65536.0f / 360.0f;
        o->parts[6]->rotation.y = -(int)(degrees * 65536.0f / 360.0f);
        break;
    }
}

void effect_follow_owner_bobbing(Obj *o)
{
    Vec3 offset, target;
    Obj *parent = o->owner;
    matrix_extract_origin_thunk((float *)&player_table_node4[parent->id].body->position, &target);
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(parent->rotation.y);
    matrix_transform_point_xyz(&effect_follow_owner_bob_offsets[o->variant], &offset);
    vector3_add_in_place(&target, &offset);
    target.y += math_sin_angle16(o->timer2) * 80.0f + 100.0f;
    o->timer2 += 1024;
    o->position.x += (target.x - o->position.x) / 20.0f;
    o->position.y += (target.y - o->position.y) / 20.0f;
    o->position.z += (target.z - o->position.z) / 20.0f;
    effect_parts_swing_step(o);
}

void effect_approach_wait_state(Obj *o)
{
    GlowPlayer *player = &player_table[o->id];
    Vec3 target;
    switch (o->step) {
    case 0:
        o->step++;
        switch (o->variant) {
        case 0:
            o->wait = 90;
            break;
        case 1:
            o->wait = 60;
            break;
        default:
            o->wait = 180;
            break;
        }
    case 1:
        effect_turn_toward_owner_heading(o);
        if (o->wait)
            o->wait--;
        if (o->wait <= 0 && round_entry_phase == 2)
            o->step++;
        break;
    case 2:
        effect_turn_toward_owner_heading(o);
        switch (o->variant) {
        case 0:
        case 1:
            target = player->target;
            if (!(vector3_point_distance(&o->position, &target) > 700.0f))
                o->step++;
            break;
        default:
            o->step++;
            break;
        }
        break;
    default:
        o->subphase = 2;
        o->step = 0;
        break;
    }
}

void effect_spinning_shot_volley_state(Obj *o)
{
    switch (o->step) {
    case 0:
        o->step++;
        o->substep = 0;
        o->count = 3;
    case 1:
        switch (o->substep) {
        case 0:
            o->substep++;
            o->delay = 5;
            effect_parts_tilt_set(o, 1);
            effect_side_parts_tilt_set(o, 1);
            effect_spawn_spinning_shot(o, 0);
            effect_spawn_attached_glow(o, 0);
            player_sfx_play_at(o->id, 115, &o->position);
        }
        effect_turn_toward_owner_heading(o);
        if (--o->delay <= 0) {
            if (--o->count <= 0)
                o->step++;
            o->substep = 0;
        }
        return;
    default:
        effect_parts_tilt_set(o, 0);
        o->subphase = 1;
        o->step = 0;
        effect_side_parts_tilt_set(o, 0);
        break;
    }
}

void effect_trail_shot_attack_state(Obj *o)
{
    switch (o->step) {
    case 0:
        o->step++;
        o->substep = 0;
    case 1:
        switch (o->substep) {
        case 0:
            o->substep++;
            o->delay = 20;
            effect_parts_tilt_set(o, 1);
            effect_side_parts_tilt_set(o, 1);
            effect_spawn_trail_shot(o, 0);
            effect_spawn_attached_glow(o, 1);
            player_sfx_play_at(o->id, 102, &o->position);
        case 1:
            if (--o->delay <= 0)
                o->substep++;
            break;
        default:
            o->step++;
            o->substep = 0;
            effect_parts_tilt_set(o, 0);
            break;
        }
        break;
    default:
        o->subphase = 1;
        o->step = 0;
        effect_side_parts_tilt_set(o, 0);
        break;
    }
}

void effect_homing_orb_attack_state(Obj *o)
{
    switch (o->step) {
    case 0:
        o->step++;
        o->substep = 0;
        o->count = 3;
    case 1:
        switch (o->substep) {
        case 0:
            o->substep++;
            o->delay = 60;
            effect_parts_tilt_set(o, 1);
            effect_side_parts_tilt_set(o, 1);
            effect_spawn_homing_orb(o, 0);
            effect_spawn_attached_glow(o, 2);
            player_sfx_play_at(o->id, 117, &o->position);
        case 1:
            if (--o->delay <= 0) {
                effect_spawn_homing_orb(o, 1);
                effect_spawn_attached_glow(o, 3);
                player_sfx_play_at(o->id, 117, &o->position);
                o->substep++;
                o->delay = 10;
            }
            break;
        default:
            if (--o->delay <= 0)
                o->step++;
            break;
        }
        break;
    default:
        effect_parts_tilt_set(o, 0);
        o->subphase = 1;
        o->step = 0;
        effect_side_parts_tilt_set(o, 0);
        break;
    }
}

extern signed char stage_layout_switching;
extern const int effect_attached_glow_helper_models[];
extern int aux_model_bank;

int effect_helper_should_leave(Obj *o)
{
    GlowPlayer *player = &player_table[o->id];
    if (--o->timer <= 0)
        return 1;
    if (!(player->life > 0.0f))
        return 1;
    if (stage_layout_switching)
        return 1;
    return 0;
}

void effect_helper_tick(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
        o->subphase = 0;
        player_sfx_play_at(o->id, 109, &o->position);
    case 1:
        switch (o->subphase) {
        case 0:
            o->subphase++;
            o->timer = 600;
        case 1:
        default:
            effect_approach_wait_state(o);
            break;
        case 2:
            switch (o->variant) {
            case 0:
                effect_spinning_shot_volley_state(o);
                break;
            case 1:
                effect_trail_shot_attack_state(o);
                break;
            default:
                effect_homing_orb_attack_state(o);
                break;
            }
            break;
        }
        if (o->subphase >= 1 && effect_helper_should_leave(o)) {
            o->phase++;
            o->fade |= 16;
            o->scale.x = o->scale.y = o->scale.z = 1.0f;
        }
        effect_follow_owner_bobbing(o);
        break;
    case 2:
        o->scale.y += 0.05f;
        o->scale.z -= 0.1f;
        if (!(o->scale.z > 0.0f)) {
            o->scale.z = 0.0f;
            o->phase++;
        }
        o->scale.x = o->scale.z;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_helper(Obj *owner, int variant)
{
    Obj *o;
    int n = model_bank_get_part_count(effect_attached_glow_helper_models[variant], aux_model_bank);
    if ((o = object_create_with_initializer(1, 0, n)) != 0) {
        model_bank_bind_object_parts(o, effect_attached_glow_helper_models[variant],
                                     aux_model_bank);
        o->id = owner->id;
        o->visible = 1;
        o->fade = 15;
        o->s169 = 33;
        o->callback = effect_helper_tick;
        o->variant = variant;
        o->position = owner->position;
        o->rotation = owner->rotation;
        o->owner = owner;
        o->s170 = 1;
        o->s171 = 2;
    }
}
