/* @unit 0c142e70-0c14349c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ModelPart Model;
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
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[38];
    short mask;
    char pad300[10];
    signed char charge_state;
    char pad311[65];
    Vec3 contact;
    char pad388[640];
    int hit;
};

extern void *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, int), player_effect_model_banks[],
    effect_launched_beam_hand_parts[];
extern Vec3 effect_launched_beam_scales[];
extern Vec3 effect_launched_beam_offsets[], effect_launched_beam_velocities[];
extern void model_bank_bind_object_parts(Obj *, int, int), effect_launched_beam_tick(Obj *),
    vec3_transform_vector_with_matrix(Vec3 *, void *),
    vec3_transform_point_with_matrix(Vec3 *, void *);
extern float math_signed_sqrt(float), vector3_normalize_and_get_length(Vec3 *),
    vector3_dot_product(Vec3 *, Vec3 *);
extern int math_atan2_angle16(float, float), math_atan_angle16(float);
extern void actor_select_player_animation(Obj *, int),
    collision_body_config_set(Obj *, int, int, int, int, int, int, int);
void effect_launched_beam_spawn(register Obj *owner, int flags)
{
    int i;
    Model *part;
    void *attach;
    Vec3 velocity;
    float length;
    register Obj *e;
    flags &= 1;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(0, player_effect_model_banks[owner->id]))) == 0)
        return;
    model_bank_bind_object_parts(e, 0, player_effect_model_banks[owner->id]);
    for (i = 0; i < e->model_count; i++) {
        part = e->models[i];
        part->flags = 31;
        part->scale = (&effect_launched_beam_scales[i])[1];
    }
    e->head.callback = effect_launched_beam_tick;
    e->id = owner->id;
    e->flags = 15;
    e->kind = owner->kind;
    e->owner = owner;
    e->scale = effect_launched_beam_scales[0];
    attach = owner->models[effect_launched_beam_hand_parts[flags]]->transform;
    e->position = effect_launched_beam_offsets[flags];
    vec3_transform_vector_with_matrix(&e->position, attach);
    velocity = effect_launched_beam_velocities[flags];
    vec3_transform_point_with_matrix(&velocity, attach);
    e->velocity = velocity;
    length = math_signed_sqrt((velocity.x * velocity.x) + (velocity.z * velocity.z));
    e->rotation.y = math_atan2_angle16(velocity.x, velocity.z);
    {
        float y = velocity.y;
        if (length == 0.0f) {
            if (!(y < 0.0f))
                e->rotation.x = -16384;
            else
                e->rotation.x = 16384;
        } else
            e->rotation.x = math_atan_angle16((-y) / length);
    }
    actor_select_player_animation(e, 98);
    collision_body_config_set(e, 1, 65, 0, 256, ~((1 << e->id) | 256), 0, -272);
}

void effect_launched_beam_advance_phase(Obj *e)
{
    if ((--e->frame) <= 0) {
        e->phase = 2;
        e->subphase = 0;
    } else {
        e->subphase = 2;
        e->mask = 0;
        e->timer = 45;
    }
}

void effect_launched_beam_check_impact(Obj *e)
{
    Vec3 normal;
    Vec3 velocity;
    if (e->delay != 0)
        e->delay--;
    else if (e->hit != 0) {
        normal = e->contact;
        if (vector3_normalize_and_get_length(&normal) != 0.0f) {
            velocity = e->velocity;
            if (vector3_normalize_and_get_length(&velocity) != 0.0f) {
                if ((-.5f) > vector3_dot_product(&normal, &velocity)) {
                    effect_launched_beam_advance_phase(e);
                    return;
                }
            }
        }
    }
    if ((--e->timer) <= 0)
        effect_launched_beam_advance_phase(e);
}

extern GamePlayer player_table[];
extern void object_destroy_and_unlink(Obj *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void player_voice_play_at(GamePlayer *, int, Vec3 *);

void effect_launched_beam_tick(Obj *obj)
{
    GamePlayer *player = &player_table[obj->id];
    int i;
    int s;
    const short player_mask = 256;
    Model *part;
    float len;
    Vec3 aim;
    Model **m;
    switch (obj->phase) {
    case 0:
        ++obj->phase;
        obj->subphase = 0;
        obj->enabled = 1;
        obj->timer = 16;
        obj->frame = 5;
        obj->delay = 5;
        part = obj->models[3];
        part->flags |= 0x200;
        part->blue = 0.0f;
        part->green = 0.0f;
        part->red = 0.0f;
        obj->mask = ~((1 << obj->id) | player_mask);
        obj->charge_state = 0;
        if (0U) {
            obj->timer = obj->enabled = 1;
            obj->delay = 1;
        }
    case 1:
        s = player_table[obj->id].phase;
        if ((s == 1) || (s == 3)) {
            object_destroy_and_unlink(obj);
            return;
        }
        for (i = 0; i < obj->model_count; i++)
            obj->models[i]->rotation.z += 0x18e3;
        switch (obj->subphase) {
        case 0:
            vector3_add(&obj->position, &obj->position, &obj->velocity);
            part = obj->models[1];
            part->scale.y += 0.2f;
            part->scale.x = part->scale.y;
            part = obj->models[2];
            part->scale.y += 0.2f;
            part->scale.x = part->scale.y;
            part = obj->models[3];
            part->red += 0.1f;
            part->scale.z += 0.2f;
            if (!(1.0f > part->scale.z)) {
                Model *left = (m = obj->models)[1];
                Model *right = m[2];
                right->scale.x = 1.0f;
                right->scale.y = 1.0f;
                left->scale.x = 1.0f;
                left->scale.y = 1.0f;
                part->scale.z = 1.0f;
                part->red = 1.0f;
                obj->subphase = 1;
                if (0U)
                    part = m[0] + (int)m;
            }
            part->green = (part->blue = part->red);
            effect_launched_beam_check_impact(obj);
            break;
        case 1:
            part = obj->models[3];
            part->red += 0.1f;
            if (!(1.0f > part->red))
                part->red = 1.0f;
            part->green = (part->blue = part->red);
            if (0U)
                part->red = 1.0f;
            vector3_add(&obj->position, &obj->position, &obj->velocity);
            effect_launched_beam_check_impact(obj);
            break;
        case 2:
            part = obj->models[3];
            part->scale.z -= 0.05f;
            if (!(part->scale.z > 0.0f))
                part->scale.z = 0.0f;
            part->red -= 0.022222223f;
            if (!(part->red > 0.0f))
                part->red = 0.0f;
            part->green = (part->blue = part->red);
            part = obj->models[1];
            part->scale.y -= 0.1f;
            if (!(part->scale.y > 0.0f))
                part->scale.y = 0.0f;
            part->scale.x = part->scale.y;
            part = obj->models[2];
            part->scale.y -= 0.1f;
            if (!(part->scale.y > 0.0f))
                part->scale.y = 0.0f;
            part->scale.x = part->scale.y;
            if ((--obj->timer) > 0)
                return;
            obj->timer = 16;
            obj->delay = 5;
            obj->subphase = 0;
            obj->mask = ~((1 << obj->id) | player_mask);
            obj->charge_state = 0;
            aim = player->aim;
            vector3_subtract(&obj->velocity, &aim, &obj->position);
            vector3_normalize_and_get_length(&obj->velocity);
            vec3_scale_components(&obj->velocity, 27.0f, 27.0f, 27.0f);
            len = math_signed_sqrt((obj->velocity.x * obj->velocity.x) +
                                   (obj->velocity.z * obj->velocity.z));
            obj->rotation.y = math_atan2_angle16(obj->velocity.x, obj->velocity.z);
            if (len == 0.0f) {
                if (!(0.0f > obj->velocity.y))
                    obj->rotation.x = -0x4000;
                else
                    obj->rotation.x = 0x4000;
            } else {
                obj->rotation.x = math_atan_angle16((-obj->velocity.y) / len);
            }
            if (0U)
                math_signed_sqrt(obj->velocity.z);
            player_voice_play_at(&player_table[obj->id], 35, &obj->position);
            break;
        }
        break;
    case 2:
    default:
        object_destroy_and_unlink(obj);
        break;
    }
}
