/* @unit 0c163a70-0c164a28 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ColorWords Color;
typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    char pad8[12];
    Color color;
    char pad36[92];
    int angle_z;
    Vec3 scale;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[12];
    signed char state;
    char pad21[7];
    short timer;
    char pad30[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity;
    char pad88[0xa8 - 88];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[8];
    char pad228[0x131 - 228];
    signed char hit_a, hit_b;
    char pad307[0x404 - 307];
    int contact;
};
extern int effect_model_bank;
extern Color effect_masked_pair_envelope_colors[2];
extern int effect_masked_pair_envelope_timings[2];
extern Vec3 effect_masked_pair_envelope_scales[4];
extern Color effect_tri_part_spin_clear_color, effect_masked_pair_white_color;
extern Vec3 effect_quad_emitter_unit_scale;
extern Vec3 effect_tri_part_spin_scales[4];
extern Color effect_tri_part_spin_variant_colors[2];
extern int effect_tri_part_spin_timings[];
extern Color effect_aimed_quad_emitter_colors[2];
extern Vec3 effect_aimed_quad_emitter_scales[5];
extern int effect_aimed_quad_emitter_timings[3];
extern Color effect_homing_quad_emitter_colors[2];
extern Vec3 effect_homing_quad_emitter_scales[5];
extern int effect_homing_quad_emitter_timings[3];
extern Color effect_slow_homing_quad_emitter_colors[2];
extern Vec3 effect_slow_homing_quad_emitter_scales[5];
extern int effect_slow_homing_quad_emitter_timings[3];
extern GamePlayer player_table[];
extern Obj *object_create_with_initializer(int, int, int);
extern void actor_select_default_animation(Obj *, int);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(Color *, Color *, Color *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int collision_body_rising(GamePlayer *);
extern int actor_compute_target_pitch(Obj *, Vec3 *);
extern void actor_transform_elevated_offset(Obj *, float);
extern void smoke_puff_spawn_rgb_single(Vec3 *, float, float, float, float);
extern void actor_track_target_yaw_pitch(Obj *, Vec3 *, int, float);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);

Obj *effect_spawn_kind_masked_pair(int owner, Vec3 *position, Ang3 *rotation, int kind)
{
    Obj *o;
    int mask;
    if ((o = object_create_with_initializer(1, 0, 4)) != 0) {
        switch (kind) {
        case 0:
            actor_select_default_animation(o, 77);
            break;
        case 1:
            actor_select_default_animation(o, 78);
            break;
        case 2:
            actor_select_default_animation(o, 79);
            break;
        }
        mask = ~(1 << owner);
        collision_body_config_set(o, 3, 9, 0, 256, mask, mask, -272);
        o->position = *position;
        o->rotation = *rotation;
        return o;
    }
    return 0;
}

void effect_masked_pair_envelope_tick(Obj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        model_bank_bind_single_part(o->parts[0], 0, 77, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 0, 77, effect_model_bank);
        o->visible = 1;
        o->fade = 15;
        o->s169 = 33;
        o->parts[0]->mask = 543;
        o->parts[0]->color = effect_masked_pair_envelope_colors[0];
        o->parts[1]->mask = 543;
        o->parts[1]->color = effect_masked_pair_envelope_colors[0];
    case 1:
        if (o->timer <= effect_masked_pair_envelope_timings[0]) {
            interp_vec3_linear(&o->parts[0]->scale, &effect_masked_pair_envelope_scales[1],
                               &effect_masked_pair_envelope_scales[0], o->timer,
                               effect_masked_pair_envelope_timings[0], 0);
            interp_vec3_linear(&o->parts[1]->scale, &effect_masked_pair_envelope_scales[3],
                               &effect_masked_pair_envelope_scales[2], o->timer,
                               effect_masked_pair_envelope_timings[0], 0);
        }
        if (o->timer >= effect_masked_pair_envelope_timings[1] &&
            o->timer <= effect_masked_pair_envelope_timings[0]) {
            interp_float4_linear(&o->parts[0]->color, &effect_masked_pair_envelope_colors[1],
                                 &effect_masked_pair_envelope_colors[0], o->timer,
                                 effect_masked_pair_envelope_timings[0],
                                 effect_masked_pair_envelope_timings[1]);
            interp_float4_linear(&o->parts[1]->color, &effect_masked_pair_envelope_colors[1],
                                 &effect_masked_pair_envelope_colors[0], o->timer,
                                 effect_masked_pair_envelope_timings[0],
                                 effect_masked_pair_envelope_timings[1]);
        }
        if (++o->timer > effect_masked_pair_envelope_timings[0])
            o->state = 2;
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void effect_spawn_masked_pair_envelope(signed char owner, Vec3 *position, Ang3 *rotation)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        o->id = owner;
        o->callback = effect_masked_pair_envelope_tick;
        o->position = *position;
        o->rotation = *rotation;
    }
}

void effect_tri_part_spin_tick(Obj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->fade = 15;
        model_bank_bind_single_part(o->parts[0], 0, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 0, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[2], o->variant + 1, 54, effect_model_bank);
        o->parts[0]->mask = 575;
        o->parts[0]->scale = effect_tri_part_spin_scales[0];
        o->parts[0]->color = effect_tri_part_spin_variant_colors[o->variant];
        o->parts[1]->mask = 575;
        o->parts[1]->scale = effect_tri_part_spin_scales[1];
        o->parts[1]->color = effect_tri_part_spin_variant_colors[o->variant];
        o->parts[2]->flag = 0;
        o->parts[2]->mask = 575;
        o->parts[2]->scale = effect_tri_part_spin_scales[2];
        o->parts[2]->color = effect_masked_pair_white_color;
    case 1:
        if (o->timer <= effect_tri_part_spin_timings[0]) {
            interp_vec3_linear(&o->parts[0]->scale, &effect_tri_part_spin_scales[3],
                               &effect_tri_part_spin_scales[0], o->timer,
                               effect_tri_part_spin_timings[0], 0);
            interp_vec3_linear(&o->parts[1]->scale, &effect_tri_part_spin_scales[3],
                               &effect_tri_part_spin_scales[1], o->timer,
                               effect_tri_part_spin_timings[0], 0);
            interp_vec3_linear(&o->parts[2]->scale, &effect_tri_part_spin_scales[3],
                               &effect_tri_part_spin_scales[2], o->timer,
                               effect_tri_part_spin_timings[0], 0);
        }
        if (o->timer <= effect_tri_part_spin_timings[0]) {
            interp_float4_linear(&o->parts[0]->color, &effect_tri_part_spin_clear_color,
                                 &effect_tri_part_spin_variant_colors[o->variant], o->timer,
                                 effect_tri_part_spin_timings[0], 0);
            interp_float4_linear(&o->parts[1]->color, &effect_tri_part_spin_clear_color,
                                 &effect_tri_part_spin_variant_colors[o->variant], o->timer,
                                 effect_tri_part_spin_timings[0], 0);
        }
        o->parts[0]->angle_z += 1024;
        o->parts[1]->angle_z -= 1024;
        o->parts[2]->angle_z += 2048;
        if (++o->timer > effect_tri_part_spin_timings[0]) {
            o->state = 2;
            return;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void effect_spawn_tri_part_spin(Vec3 *position, int kind)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 3)) != 0) {
        o->id = -1;
        o->callback = effect_tri_part_spin_tick;
        o->variant = kind;
        o->position = *position;
    }
}

void effect_aimed_quad_emitter_tick(Obj *o)
{
    GamePlayer *player = &player_table[o->id];
    Vec3 target;
    int angle;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->fade = 15;
        o->scale = effect_quad_emitter_unit_scale;
        model_bank_bind_single_part(o->parts[0], 0, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 0, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[2], 1, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[3], 4, 54, effect_model_bank);
        o->parts[0]->mask = 575;
        o->parts[0]->scale = effect_aimed_quad_emitter_scales[0];
        o->parts[0]->color = effect_aimed_quad_emitter_colors[0];
        o->parts[1]->mask = 575;
        o->parts[1]->scale = effect_aimed_quad_emitter_scales[0];
        o->parts[1]->color = effect_aimed_quad_emitter_colors[0];
        o->parts[2]->mask = 575;
        o->parts[2]->scale = effect_aimed_quad_emitter_scales[0];
        o->parts[2]->color = effect_masked_pair_white_color;
        o->parts[3]->mask = 575;
        o->parts[3]->scale = effect_aimed_quad_emitter_scales[0];
        o->parts[3]->color = effect_aimed_quad_emitter_colors[1];
        if (!collision_body_rising(player)) {
            target = player->aim;
            target.y += 100.0f;
            angle = actor_compute_target_pitch(o, &target);
            if (angle > 0x4000)
                angle = 0;
            else if (angle > 0x38e3)
                angle = 0x38e3;
            else if (angle < 0)
                angle = 0;
            o->rotation.x = angle;
        }
        actor_transform_elevated_offset(o, 20.0f);
    case 1:
        if (o->hit_a) {
            o->state = 2;
            return;
        }
        if (o->hit_b) {
            o->state = 2;
            return;
        }
        if (o->contact) {
            smoke_puff_spawn_rgb_single(&o->position, 1.0f, 1.0f, 1.0f, 1.0f);
            o->state = 2;
            break;
        }
        if (o->timer <= effect_aimed_quad_emitter_timings[1]) {
            interp_vec3_linear(&o->parts[0]->scale, &effect_aimed_quad_emitter_scales[1],
                               &effect_aimed_quad_emitter_scales[0], o->timer,
                               effect_aimed_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[1]->scale, &effect_aimed_quad_emitter_scales[2],
                               &effect_aimed_quad_emitter_scales[0], o->timer,
                               effect_aimed_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[2]->scale, &effect_aimed_quad_emitter_scales[3],
                               &effect_aimed_quad_emitter_scales[0], o->timer,
                               effect_aimed_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[3]->scale, &effect_aimed_quad_emitter_scales[4],
                               &effect_aimed_quad_emitter_scales[0], o->timer,
                               effect_aimed_quad_emitter_timings[1], 0);
        }
        if (o->timer % effect_aimed_quad_emitter_timings[2] == 0)
            effect_spawn_tri_part_spin(&o->position, o->variant);
        o->parts[0]->angle_z += 1024;
        o->parts[1]->angle_z -= 1024;
        o->parts[2]->angle_z += 2048;
        o->parts[3]->angle_z += 2048;
        vector3_add(&o->position, &o->position, &o->velocity);
        if (++o->timer > effect_aimed_quad_emitter_timings[0]) {
            o->state = 2;
            return;
        }
        break;
    case 2:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_homing_quad_emitter_tick(Obj *o)
{
    Vec3 target;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->fade = 15;
        o->scale = effect_quad_emitter_unit_scale;
        model_bank_bind_single_part(o->parts[0], 0, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 0, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[2], 2, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[3], 4, 54, effect_model_bank);
        o->parts[0]->mask = 575;
        o->parts[0]->scale = effect_homing_quad_emitter_scales[0];
        o->parts[0]->color = effect_homing_quad_emitter_colors[0];
        o->parts[1]->mask = 575;
        o->parts[1]->scale = effect_homing_quad_emitter_scales[0];
        o->parts[1]->color = effect_homing_quad_emitter_colors[0];
        o->parts[2]->mask = 575;
        o->parts[2]->scale = effect_homing_quad_emitter_scales[0];
        o->parts[2]->color = effect_masked_pair_white_color;
        o->parts[3]->mask = 575;
        o->parts[3]->scale = effect_homing_quad_emitter_scales[0];
        o->parts[3]->color = effect_homing_quad_emitter_colors[1];
        o->velocity.x = math_sin_angle16(o->rotation.y) * 10.0f;
        o->velocity.y = 0.0f;
        o->velocity.z = math_cos_angle16(o->rotation.y) * 10.0f;
    case 1:
        if (o->hit_a) {
            o->state = 2;
            return;
        }
        if (o->hit_b) {
            o->state = 2;
            return;
        }
        if (o->contact) {
            smoke_puff_spawn_rgb_single(&o->position, 1.0f, 1.0f, 1.0f, 1.0f);
            o->state = 2;
            break;
        }
        if (o->timer <= effect_homing_quad_emitter_timings[1]) {
            interp_vec3_linear(&o->parts[0]->scale, &effect_homing_quad_emitter_scales[1],
                               &effect_homing_quad_emitter_scales[0], o->timer,
                               effect_homing_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[1]->scale, &effect_homing_quad_emitter_scales[2],
                               &effect_homing_quad_emitter_scales[0], o->timer,
                               effect_homing_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[2]->scale, &effect_homing_quad_emitter_scales[3],
                               &effect_homing_quad_emitter_scales[0], o->timer,
                               effect_homing_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[3]->scale, &effect_homing_quad_emitter_scales[4],
                               &effect_homing_quad_emitter_scales[0], o->timer,
                               effect_homing_quad_emitter_timings[1], 0);
        }
        if (o->timer % effect_homing_quad_emitter_timings[2] == 0)
            effect_spawn_tri_part_spin(&o->position, o->variant);
        target = player_table[o->id].aim;
        target.y += 100.0f;
        actor_track_target_yaw_pitch(o, &target, 728, 10.0f);
        o->parts[0]->angle_z += 1024;
        o->parts[1]->angle_z -= 1024;
        o->parts[2]->angle_z += 2048;
        o->parts[3]->angle_z += 2048;
        vector3_add(&o->position, &o->position, &o->velocity);
        if (++o->timer > effect_homing_quad_emitter_timings[0]) {
            o->state = 2;
            return;
        }
        break;
    case 2:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_slow_homing_quad_emitter_tick(Obj *o)
{
    Vec3 target;
    switch (o->state) {
    case 0:
        o->state++;
        o->visible = 1;
        o->fade = 31;
        o->scale = effect_quad_emitter_unit_scale;
        model_bank_bind_single_part(o->parts[0], 0, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[1], 0, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[2], 3, 54, effect_model_bank);
        model_bank_bind_single_part(o->parts[3], 4, 54, effect_model_bank);
        o->parts[0]->mask = 575;
        o->parts[0]->scale = effect_slow_homing_quad_emitter_scales[1];
        o->parts[0]->color = effect_slow_homing_quad_emitter_colors[0];
        o->parts[1]->mask = 575;
        o->parts[1]->scale = effect_slow_homing_quad_emitter_scales[2];
        o->parts[1]->color = effect_slow_homing_quad_emitter_colors[0];
        o->parts[2]->mask = 575;
        o->parts[2]->scale = effect_slow_homing_quad_emitter_scales[3];
        o->parts[2]->color = effect_masked_pair_white_color;
        o->parts[3]->mask = 575;
        o->parts[3]->scale = effect_slow_homing_quad_emitter_scales[4];
        o->parts[3]->color = effect_slow_homing_quad_emitter_colors[1];
        o->velocity.x = math_sin_angle16(o->rotation.y) * 5.0f;
        o->velocity.y = 0.0f;
        o->velocity.z = math_cos_angle16(o->rotation.y) * 5.0f;
    case 1:
        if (o->hit_a) {
            o->state = 2;
            return;
        }
        if (o->hit_b) {
            o->state = 2;
            return;
        }
        if (o->contact) {
            smoke_puff_spawn_rgb_single(&o->position, 1.0f, 1.0f, 1.0f, 1.0f);
            o->state = 2;
            break;
        }
        if (o->timer <= effect_slow_homing_quad_emitter_timings[1]) {
            interp_vec3_linear(&o->parts[0]->scale, &effect_slow_homing_quad_emitter_scales[1],
                               &effect_slow_homing_quad_emitter_scales[0], o->timer,
                               effect_slow_homing_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[1]->scale, &effect_slow_homing_quad_emitter_scales[2],
                               &effect_slow_homing_quad_emitter_scales[0], o->timer,
                               effect_slow_homing_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[2]->scale, &effect_slow_homing_quad_emitter_scales[3],
                               &effect_slow_homing_quad_emitter_scales[0], o->timer,
                               effect_slow_homing_quad_emitter_timings[1], 0);
            interp_vec3_linear(&o->parts[3]->scale, &effect_slow_homing_quad_emitter_scales[4],
                               &effect_slow_homing_quad_emitter_scales[0], o->timer,
                               effect_slow_homing_quad_emitter_timings[1], 0);
        }
        target = player_table[o->id].aim;
        target.y += 100.0f;
        actor_track_target_yaw_pitch(o, &target, 728, 5.0f);
        if (o->timer % effect_slow_homing_quad_emitter_timings[2] == 0)
            effect_spawn_tri_part_spin(&o->position, o->variant);
        o->parts[0]->angle_z += 1024;
        o->parts[1]->angle_z -= 1024;
        o->parts[2]->angle_z += 2048;
        o->parts[3]->angle_z += 2048;
        vector3_add(&o->position, &o->position, &o->velocity);
        if (++o->timer > effect_slow_homing_quad_emitter_timings[0]) {
            o->state = 2;
            return;
        }
        break;
    case 2:
        object_destroy_and_unlink(o);
        break;
    }
}

void effect_spawn_masked_pair_by_kind(int owner, Vec3 *position, Ang3 *rotation, int kind)
{
    Obj *o;
    switch (kind) {
    case 0:
        if ((o = effect_spawn_kind_masked_pair(owner, position, rotation, 0)) != 0) {
            o->callback = effect_aimed_quad_emitter_tick;
            o->variant = kind;
            o->id = owner;
        }
        break;
    case 1:
        if ((o = effect_spawn_kind_masked_pair(owner, position, rotation, 1)) != 0) {
            o->callback = effect_homing_quad_emitter_tick;
            o->variant = kind;
            o->id = owner;
        }
        break;
    case 2:
        if ((o = effect_spawn_kind_masked_pair(owner, position, rotation, 2)) != 0) {
            o->callback = effect_slow_homing_quad_emitter_tick;
            o->variant = kind;
            o->id = owner;
        }
        break;
    default:
        return;
    }
    effect_spawn_masked_pair_envelope(owner, position, rotation);
}
