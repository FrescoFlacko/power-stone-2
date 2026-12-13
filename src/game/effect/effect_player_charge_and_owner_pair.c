/* @unit 0c165560-0c16619e @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
typedef Ang3 Angles;
typedef struct Model {
    char pad0[40];
    Vec3 position;
    char pad52[52];
    Vec3 *anchor;
    Vec3 motion;
    Angles rotation;
} Model;
typedef struct Effect {
    signed char pad0, player, subtype, pad3;
    void (*update)(struct Effect *);
    char pad8[8];
    void *owner;
    signed char phase, step;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 accel;
    char pad100[68];
    signed char active, type;
    char pad170[2];
    short kind;
    char pad174[22];
    Model *model0, *model1;
    char pad204[101];
    signed char tagged;
} Effect;
extern int model_bank_bind_single_part(void *, int, int, int);
extern void object_destroy_and_unlink(void *);
extern void matrix_extract_origin_thunk(void *, void *);
extern int effect_model_bank;
extern unsigned int game_frame_counter;
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern int math_atan_angle16(float);
extern float math_signed_sqrt(float);
extern int actor_find_tagged_opponent_b(Effect *);
extern void smoke_puff_spawn_colored_single(int, Vec3 *);
void effect_spawn_player_charge();

typedef Vec3 Vector3;
typedef struct ChargeModel {
    signed char visible;
    char pad1[39];
    Vector3 position;
    char pad52[56];
    Vector3 motion;
    int pitch, yaw, roll;
} ChargeModel;
typedef struct ChargeEffect ChargeEffect;
struct ChargeEffect {
    char pad0;
    signed char player, slot, pad3;
    void (*update)(ChargeEffect *);
    char pad8[8];
    ChargeEffect *owner;
    signed char phase;
    char pad21[7];
    short timer, spin;
    char pad32[8];
    Vector3 position;
    char pad52[116];
    signed char active;
    char pad169[27];
    ChargeModel *models[6];
};
typedef struct ActorSlot {
    ChargeEffect *actor;
    char pad4[0x3934];
} ActorSlot;
extern GamePlayer player_table[];
extern ActorSlot game_player_objects_0c53256c[];
extern int effect_model_bank;
extern void player_sfx_play(int, int);
extern int rand(void);

void effect_update_direct_owner_pair(Effect *obj)
{
    int r;
    Vec3 v;
    switch (obj->phase) {
    case 0:
        obj->active = 1;
        obj->tagged = 0;
        ++obj->phase;
        obj->step = 0;
        break;
    case 1:
        if (obj->tagged && (r = actor_find_tagged_opponent_b(obj)) != 0) {
            obj->tagged = 0;
            effect_spawn_player_charge(obj, r + 255);
            ++obj->phase;
            obj->step = 0;
            return;
        }
        if ((game_frame_counter & 3) == 0) {
            v = obj->position;
            v.y += 30.0f;
            smoke_puff_spawn_colored_single(obj->player, &v);
        }
        switch (obj->step) {
        case 0:
            obj->velocity.x = math_sin_angle16(0x14000 - obj->rotation.x) *
                              math_cos_angle16(0x14000 - obj->rotation.y) * 10.0f;
            obj->velocity.y = math_cos_angle16(0x14000 - obj->rotation.x) * 10.0f;
            obj->velocity.z = math_sin_angle16(0x14000 - obj->rotation.x) *
                              math_sin_angle16(0x14000 - obj->rotation.y) * 10.0f;
            obj->accel.x = 0.0f;
            obj->accel.y = 0.0f;
            obj->accel.z = 0.0f;
            obj->timer = 10;
            ++obj->step;
            break;
        case 1:
            obj->position.x += obj->velocity.x;
            obj->position.y -= obj->velocity.y;
            obj->position.z += obj->velocity.z;
            obj->velocity.x += obj->accel.x;
            obj->velocity.y += obj->accel.y;
            obj->velocity.z += obj->accel.z;
            if (--obj->timer == 0) {
                obj->accel.x = math_sin_angle16(0x14000 - obj->rotation.x) *
                               math_cos_angle16(0x14000 - obj->rotation.y) * 1.0f;
                obj->accel.y = math_cos_angle16(0x14000 - obj->rotation.x) * 1.0f;
                obj->accel.z = math_sin_angle16(0x14000 - obj->rotation.x) *
                               math_sin_angle16(0x14000 - obj->rotation.y) * 1.0f;
                obj->timer = 120;
                ++obj->step;
            }
            break;
        case 2:
            obj->position.x += obj->velocity.x;
            obj->position.y -= obj->velocity.y;
            obj->position.z += obj->velocity.z;
            obj->velocity.x += obj->accel.x;
            obj->velocity.y += obj->accel.y;
            obj->velocity.z += obj->accel.z;
            if (--obj->timer == 0) {
                ++obj->phase;
                obj->step = 0;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(obj);
        break;
    }
}

void effect_update_parent_linked_pair(Effect *obj)
{
    int a;
    float dx, dy, dz;
    Vec3 target;
    Vec3 v;
    switch (obj->phase) {
    case 0:
        obj->active = 1;
        goto clear;
    case 1:
        matrix_extract_origin_thunk(
            &game_player_objects_0c53256c[((Effect *)obj->owner)->player].actor->position, &target);
        if (obj->tagged && actor_find_tagged_opponent_b(obj)) {
        clear:
            obj->tagged = 0;
            goto next;
        }
        if ((game_frame_counter & 3) == 0) {
            v = obj->position;
            v.y += 30.0f;
            smoke_puff_spawn_colored_single(obj->player, &v);
        }
        switch (obj->step) {
        case 0:
            obj->velocity.x = math_sin_angle16(0x14000 - obj->rotation.x) *
                              math_cos_angle16(0x14000 - obj->rotation.y) * 10.0f;
            obj->velocity.y = math_cos_angle16(0x14000 - obj->rotation.x) * 10.0f;
            obj->velocity.z = math_sin_angle16(0x14000 - obj->rotation.x) *
                              math_sin_angle16(0x14000 - obj->rotation.y) * 10.0f;
            obj->accel.x = 0.0f;
            obj->accel.y = 0.0f;
            obj->accel.z = 0.0f;
            obj->timer = 10;
            ++obj->step;
            return;
        case 1:
            obj->position.x += obj->velocity.x;
            obj->position.y -= obj->velocity.y;
            obj->position.z += obj->velocity.z;
            obj->velocity.x += obj->accel.x;
            obj->velocity.y += obj->accel.y;
            obj->velocity.z += obj->accel.z;
            if (--obj->timer == 0) {
                obj->timer = 120;
                ++obj->step;
            }
            return;
        case 2:
            dx = target.x - obj->position.x;
            dy = target.y - obj->position.y;
            dz = target.z - obj->position.z;
            if (dx == 0.0f)
                dx = 1e-6f;
            if (dy == 0.0f)
                dy = 1e-6f;
            if (dz == 0.0f)
                dz = 1e-6f;
            a = math_atan_angle16(-dz / dx);
            if (0.0f > dx)
                a += 0x8000;
            a += 0x4000;
            a &= 0xffff;
            if ((a - obj->rotation.y) & 0x8000) {
                if (((obj->rotation.y - a) & 0xffff) > 1092)
                    obj->rotation.y -= 1092;
                else
                    obj->rotation.y = a;
            } else {
                if (((a - obj->rotation.y) & 0xffff) > 1092)
                    obj->rotation.y += 1092;
                else
                    obj->rotation.y = a;
            }
            a = math_atan_angle16(-math_signed_sqrt(dx * dx + dz * dz) / dy);
            if (0.0f > dy)
                a += 0x8000;
            a += 0x4000;
            a &= 0xffff;
            obj->rotation.x = -a;
            obj->accel.x = math_sin_angle16(0x14000 - obj->rotation.x) *
                           math_cos_angle16(0x14000 - obj->rotation.y) * 2.0f;
            obj->accel.y = math_cos_angle16(0x14000 - obj->rotation.x) * 2.0f;
            obj->accel.z = math_sin_angle16(0x14000 - obj->rotation.x) *
                           math_sin_angle16(0x14000 - obj->rotation.y) * 2.0f;
            obj->position.x += obj->velocity.x;
            obj->position.y -= obj->velocity.y;
            obj->position.z += obj->velocity.z;
            obj->velocity.x -= obj->velocity.x / 30.0f;
            obj->velocity.y -= obj->velocity.y / 30.0f;
            obj->velocity.z -= obj->velocity.z / 30.0f;
            obj->velocity.x += obj->accel.x;
            obj->velocity.y += obj->accel.y;
            obj->velocity.z += obj->accel.z;
            if (--obj->timer == 0) {
            next:
                ++obj->phase;
                obj->step = 0;
            }
            return;
        }
        return;
    default:
        object_destroy_and_unlink(obj);
        return;
    }
}


void effect_update_player_charge(ChargeEffect *obj)
{
    ChargeModel *p;
    matrix_extract_origin_thunk(&game_player_objects_0c53256c[obj->slot].actor->position,
                                &obj->position);
    switch (obj->phase) {
    case 0:
        obj->owner->owner = (ChargeEffect *)&player_table[obj->slot];
        obj->player = obj->owner->owner->player;
        p = obj->models[0];
        model_bank_bind_single_part(p, 0, 56, effect_model_bank);
        p->visible = 1;
        p->motion.y = 60.0f;
        p = obj->models[1];
        model_bank_bind_single_part(p, 1, 56, effect_model_bank);
        p->visible = 1;
        p->motion.y = -60.0f;
        p = obj->models[2];
        model_bank_bind_single_part(p, 2, 56, effect_model_bank);
        p->visible = 0;
        p->roll = 0x5555;
        p = obj->models[3];
        model_bank_bind_single_part(p, 2, 56, effect_model_bank);
        p->visible = 0;
        p->roll = 0xaaaa;
        p = obj->models[4];
        model_bank_bind_single_part(p, 2, 56, effect_model_bank);
        p->visible = 0;
        p->roll = 0x10000;
        p = obj->models[5];
        model_bank_bind_single_part(p, 3, 56, effect_model_bank);
        p->visible = 0;
        obj->active = 1;
        player_sfx_play(obj->player, 106);
        obj->timer = 60;
        obj->spin = -1638;
        ++obj->phase;
        break;
    case 1:
        p = obj->models[0];
        if (obj->timer > 30)
            p->motion.x += 2.0f;
        else
            p->motion.x -= 2.0f;
        p->motion.y -= 1.0f;
        if (rand() % 20 == 0) {
            switch (rand() % 4) {
            case 0:
                obj->spin = -1092;
                break;
            case 1:
                obj->spin = -1638;
                break;
            case 2:
                obj->spin = 1092;
                break;
            case 3:
                obj->spin = 1638;
                break;
            }
        }
        p = obj->models[1];
        p->roll += obj->spin;
        if (obj->timer > 30)
            p->motion.x -= 2.0f;
        else
            p->motion.x += 2.0f;
        p->motion.y += 1.0f;
        if (--obj->timer == 0) {
            p = obj->models[2];
            p->visible = 1;
            p->motion.x -= 86.6f;
            p->motion.y -= 50.0f;
            p = obj->models[3];
            p->visible = 1;
            p->motion.x += 86.6f;
            p->motion.y -= 50.0f;
            p = obj->models[4];
            p->visible = 1;
            p->motion.x += 0.0f;
            p->motion.y += 100.0f;
            obj->timer = 10;
            ++obj->phase;
        }
        break;
    case 2:
        p = obj->models[2];
        p->motion.x += 8.66f;
        p->motion.y += 5.0f;
        p = obj->models[3];
        p->motion.x -= 8.66f;
        p->motion.y += 5.0f;
        p = obj->models[4];
        p->motion.x -= 0.0f;
        p->motion.y -= 10.0f;
        if (--obj->timer == 0) {
            p = obj->models[5];
            p->visible = 1;
            p->motion.x += 150.0f;
            obj->timer = 10;
            ++obj->phase;
        }
        break;
    case 3:
        p = obj->models[5];
        p->motion.x -= 10.0f;
        if (--obj->timer == 0) {
            p = obj->models[0];
            p->visible = 0;
            p = obj->models[1];
            p->visible = 0;
            p = obj->models[2];
            p->visible = 0;
            p = obj->models[3];
            p->visible = 0;
            p = obj->models[4];
            p->visible = 0;
            player_sfx_play(obj->player, 107);
            obj->timer = 10;
            ++obj->phase;
        }
        break;
    default:
        if (obj->owner->owner == 0)
            object_destroy_and_unlink(obj);
        break;
    }
}

extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Effect *, int, int);
extern int model_bank_get_part_count(int, int);
extern void actor_select_default_animation(Effect *, int);
extern void collision_body_config_set(Effect *, signed char, signed char, signed char, short, short,
                                      short, short);
extern int aux_model_bank;
extern struct Mode {
    char pad[14];
    signed char value;
} effect_owner_pair_anims[];
void effect_spawn_direct_owner_pair(Effect *owner, Vec3 *position, Angles *rotation)
{
    register Effect *obj;
    Model *model;
    if (!((obj = object_create_with_initializer(1, 0, 2)) != 0))
        return;
    obj->update = effect_update_direct_owner_pair;
    obj->player = owner->player;
    obj->owner = owner;
    obj->active = 0;
    obj->kind = 31;
    obj->type = 33;
    model = obj->model0;
    model_bank_bind_single_part(model, 1, 33, aux_model_bank);
    model->rotation.y = 0x4000;
    model = obj->model1;
    model_bank_bind_single_part(model, 0, 55, effect_model_bank);
    model->anchor = &obj->model0->position;
    model->rotation.y = -16384;
    model->motion.x += 80.0f;
    obj->position = *position;
    obj->rotation = *rotation;
    obj->scale.x = (obj->scale.y = (obj->scale.z = 1.0f));
    actor_select_default_animation(obj, effect_owner_pair_anims[0].value);
    collision_body_config_set(obj, 1, 9, 0, 256, ~(1 << obj->player), 0, 240);
}

void effect_spawn_parent_linked_pair(Effect *owner, Vec3 *position, Angles *rotation)
{
    register Effect *obj;
    Model *model;
    if (!((obj = object_create_with_initializer(1, 0, 2)) != 0))
        return;
    obj->update = effect_update_parent_linked_pair;
    obj->player = owner->player;
    obj->owner = owner->owner;
    obj->active = 0;
    obj->kind = 31;
    obj->type = 33;
    model = obj->model0;
    model_bank_bind_single_part(model, 1, 33, aux_model_bank);
    model->rotation.y = 0x4000;
    model = obj->model1;
    model_bank_bind_single_part(model, 0, 55, effect_model_bank);
    model->anchor = &obj->model0->position;
    model->rotation.y = -16384;
    model->motion.x += 80.0f;
    obj->position = *position;
    obj->rotation = *rotation;
    obj->scale.x = (obj->scale.y = (obj->scale.z = 1.0f));
    actor_select_default_animation(obj, effect_owner_pair_anims[0].value);
    collision_body_config_set(obj, 1, 9, 0, 256, ~(1 << obj->player), 0, 240);
}

void effect_spawn_player_charge(Effect *owner, signed char subtype)
{
    register Effect *obj;
    model_bank_get_part_count(56, effect_model_bank);
    if (!((obj = object_create_with_initializer(5, 0, 6)) != 0))
        return;
    model_bank_bind_object_parts(obj, 56, effect_model_bank);
    obj->active = 0;
    obj->kind = 63;
    obj->type = 33;
    obj->update = (void (*)(Effect *))effect_update_player_charge;
    obj->player = owner->player;
    obj->owner = owner->owner;
    obj->subtype = subtype;
    obj->rotation.x = (obj->rotation.y = (obj->rotation.z = 0));
    obj->scale.x = (obj->scale.y = (obj->scale.z = 2.0f));
}

void effect_spawn_owner_pair(Effect *owner, Vec3 *position, Angles *rotation)
{
    if (owner->owner == 0)
        effect_spawn_direct_owner_pair(owner, position, rotation);
    else
        effect_spawn_parent_linked_pair(owner, position, rotation);
}
