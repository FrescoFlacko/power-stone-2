/* @unit 0c1377a8-0c137f0c @fill 00 -extra=a=400 */
#include "ps2_effect_tables.h"
#include "ps2_stage_camera.h"
#include "ps2_math.h"
typedef Ang3 Angles;
typedef struct {
    signed char active;
    char pad01[5];
    short flags;
    char pad08[12];
    EffectTint tint;
    char pad24[0x6c - 0x24];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
} Model;
typedef struct Object {
    char active;
    signed char id, variant;
    char pad03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state, phase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad58[0xa8 - 0x58];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[16];
    char pad104[0x168 - 0x104];
    float height;
    char pad16c[0x3715 - 0x16c];
    signed char action;
} Object;

typedef struct {
    Object object;
    char tail[0x3938 - sizeof(Object)];
} Player;
extern Player player_table[];
extern PlayerAimTarget player_aim_targets[];
extern int player_effect_model_banks[];
extern EffectTint effect_action26_pulse_white_tint;
extern EffectTint effect_aim_three_models_tint;
extern Vec3 effect_aim_three_models_scales[];
extern Angles effect_aim_three_models_spin_rates[];
extern int effect_action26_pulse_timings[];
extern Vec3 effect_action26_pulse_scales[];
extern int effect_action26_pulse_model_yaw[];
extern EffectTint effect_action26_pulse_clear_tint;

extern void object_destroy_and_unlink(Object *);
extern void *object_create_with_initializer(int, int, int);
extern void effect_action26_frame_cycle_tick(Object *);
extern void effect_aim_three_models_update(Object *);

extern int model_bank_bind_single_part(Model *, int, int, int);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_float4_linear(EffectTint *, EffectTint *, EffectTint *, int, int, int);
extern int math_atan2_angle16(float, float);
extern float math_signed_sqrt(float);

/* Spawns the owner's effect object (update effect_action26_frame_cycle_tick) at a position, with a rotation for the object and for model 3. */
void effect_owner_model_rotation_spawn(signed char owner, Vec3 *position, Angles *rotation,
                                       Angles *part_rotation)
{
    register Object *effect;
    if (!((effect = object_create_with_initializer(5, 0, 4)) != 0))
        return;
    effect->id = owner;
    effect->update = effect_action26_frame_cycle_tick;
    effect->position = *position;
    effect->rotation = *rotation;
    (*(effect->models + 3))->rotation = *part_rotation;
}

/* Follows the owner, aims the three models at the owner's target, alternates their scales and spins them until the owner leaves action 26 or its phase passes 2. */
void effect_aim_three_models_update(Object *e)
{
    float dx, dz;
    Vec3 delta;
    float length;
    int angle;
    int i;
    int (*init)(Model *, int, int, int);
    EffectTint *tint;
    e->position = player_table[e->id].object.position;
    switch (e->state) {
    case 0:
        ++e->state;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        tint = &effect_aim_three_models_tint;
        init = model_bank_bind_single_part;
        if (0U)
            e->update = (void (*)(struct Object *))init;
        if (0U)
            e->field08 = 0x21f;
        for (i = 0; i < 3; ++i) {
            init(e->models[i], 0, 8, player_effect_model_banks[e->id]);
            e->models[i]->flags = 0x21f;
            e->models[i]->tint = *tint;
        }
    case 1:
        delta = player_aim_targets[e->id].position;
        delta.x = delta.x - e->position.x;
        delta.y = delta.y - e->position.y;
        delta.z = delta.z - e->position.z;
        if (delta.z == 0.0f)
            delta.z = 0.000001f;
        angle = math_atan2_angle16(delta.x, delta.z) & 0xffff;
        if (0U)
            angle = 0xffff;
        if (angle - e->rotation.y > 0x8000)
            angle -= 0x10000;
        if (angle - e->rotation.y < -0x8000)
            angle += 0x10000;
        e->rotation.y += angle - e->rotation.y;
        e->rotation.y &= 0xffff;
        dx = delta.x;
        dz = delta.z;
        length = math_signed_sqrt(dx * dx + dz * dz);
        if (length == 0.0f)
            length = 0.000001f;
        if (0U)
            length = dx + dx + dz;
        angle = math_atan2_angle16(-delta.y, length) & 0xffff;
        if (angle - e->rotation.x > 0x8000)
            angle -= 0x10000;
        if (angle - e->rotation.x < -0x8000)
            angle += 0x10000;
        e->rotation.x += angle - e->rotation.x;
        e->rotation.x &= 0xffff;
        for (i = 0; (unsigned long)i < sizeof(e->models[0]) * 3; i += sizeof(e->models[0])) {
            (*(Model **)((char *)e->models + i))->scale =
                effect_aim_three_models_scales[e->timer & 1];
            if (0U)
                e->field08 = i;
        }
        for (i = 0; i < 3; ++i) {
            e->models[i]->rotation.x += effect_aim_three_models_spin_rates[i].x;
            e->models[i]->rotation.y += effect_aim_three_models_spin_rates[i].y;
            e->models[i]->rotation.z += effect_aim_three_models_spin_rates[i].z;
        }
        ++e->timer;
        if (player_table[e->id].object.action != 26) {
            ++e->state;
            return;
        }
        if (player_table[e->id].object.phase > 2)
            ++e->state;
        return;
    default:
        object_destroy_and_unlink(e);
    }
}

/* Spawns the aiming three-model effect for an owner at a position. */
void effect_aim_three_models_spawn(signed char owner, Vec3 *position)
{
    Object *effect;
    if ((effect = object_create_with_initializer(5, 0, 4)) != 0) {
        effect->id = owner;
        effect->update = effect_aim_three_models_update;
        effect->position = *position;
    }
}

/* Follows the owner during action 26 and interpolates model 0's scale and tint inside two timer windows, then expires. */
void effect_action26_pulse_update(Object *e)
{
    e->position = (&player_table[e->id].object)->position;
    if ((&player_table[e->id].object)->action != 26) {
        object_destroy_and_unlink(e);
        return;
    }
    switch (e->state) {
    case 0:
        ++e->state;
        e->enabled = 1;
        e->flags = 15;
        e->kind = 33;
        model_bank_bind_single_part(e->models[0], 0, 2, player_effect_model_banks[e->id]);
        e->models[0]->flags = 0x21f;
        e->models[0]->scale = effect_action26_pulse_scales[0];
        e->models[0]->tint = effect_action26_pulse_white_tint;
    case 1:
        if ((e->timer >= effect_action26_pulse_timings[1]) &&
            (e->timer <= effect_action26_pulse_timings[2]))
            interp_vec3_linear(&e->models[0]->scale, &effect_action26_pulse_scales[1],
                               &effect_action26_pulse_scales[0], e->timer,
                               effect_action26_pulse_timings[2], effect_action26_pulse_timings[1]);
        if ((e->timer >= effect_action26_pulse_timings[3]) &&
            (e->timer <= effect_action26_pulse_timings[4]))
            interp_float4_linear(&e->models[0]->tint, &effect_action26_pulse_clear_tint,
                                 &effect_action26_pulse_white_tint, e->timer,
                                 effect_action26_pulse_timings[4],
                                 effect_action26_pulse_timings[3]);
        e->models[0]->rotation.y = effect_action26_pulse_model_yaw[0];
        if ((++e->timer) > effect_action26_pulse_timings[0])
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
    }
}

extern Angles effect_action26_orbit_rotations[];
extern Vec3 effect_action26_orbit_scale[];
extern int effect_action26_orbit_spawn_period[];
extern int effect_action26_orbit_second_period[];
extern void player_voice_play(Player *, int);
extern void actor_select_player_animation(Object *, int);

void effect_action26_pulse_spawn(signed char id, Vec3 *position)
{
    Object *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = id;
        e->update = effect_action26_pulse_update;
        e->position = *position;
    }
}

void effect_action26_orbit_update(Object *e)
{
    Vec3 position;
    int i;
    e->position = (&player_table[e->id].object)->position;
    switch (e->state) {
    case 0:
        if (0U)
            e->field08 = 12;
        ++e->state;
        player_voice_play(&player_table[e->id], 33);
        e->position = (&player_table[e->id].object)->position;
        e->scale = effect_action26_orbit_scale[0];
        e->flags = 15;
        position = e->position;
        position.y += 60.0f;
        for (i = 0; i < 3; i++) {
            e->models[i]->rotation.x = effect_action26_orbit_rotations[i + 3].x;
            e->models[i]->rotation.y = effect_action26_orbit_rotations[i + 3].y;
            e->models[i]->rotation.z = effect_action26_orbit_rotations[i + 3].z;
        }
        effect_aim_three_models_spawn(e->id, &position);
    case 1:
        if (e->timer % 7 == 0)
            actor_select_player_animation(e, 48);
        for (i = 0; i < 3; i++) {
            e->models[i]->rotation.x += effect_action26_orbit_rotations[i].x;
            e->models[i]->rotation.y += effect_action26_orbit_rotations[i].y;
            e->models[i]->rotation.z += effect_action26_orbit_rotations[i].z;
        }
        if (e->timer % effect_action26_orbit_spawn_period[0] == 0) {
            for (i = 0; i < 3; i++) {
                position = e->position;
                position.y += 60.0f;
                effect_owner_model_rotation_spawn(e->id, &position,
                                                  &((position.y, e)->models[i])->rotation,
                                                  &effect_action26_orbit_rotations[i]);
            }
        }
        if (e->timer % effect_action26_orbit_second_period[0] == 0)
            effect_action26_pulse_spawn(e->id, &e->position);
        ++e->timer;
        if ((&player_table[e->id].object)->action != 26) {
            ++e->state;
            return;
        }
        if ((&player_table[e->id].object)->phase > 2)
            ++e->state;
        return;
    case 2:
        ++e->state;
        return;
    default:
        player_voice_play(&player_table[e->id], 34);
        object_destroy_and_unlink(e);
        break;
    }
}
