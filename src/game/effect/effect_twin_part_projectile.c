/* @unit 0c12fa44-0c12fed4 @fill 00:EE -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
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
    char pad300[728];
    int hit;
};

extern float _builtin_sqrtf(float), math_cos_angle16(int), math_sin_angle16(int);
extern int math_atan2_angle16(float, float);
extern void effect_spawn_random_angle_model(Vec3 *, int), effect_spawn_ten_part_burst(Vec3 *, int),
    vector3_add_in_place(Vec3 *, Vec3 *), object_destroy_and_unlink(Obj *);
void effect_compute_aimed_velocity(Vec3 *out, float speed, Vec3 *from, Vec3 *to, int yaw)
{
    Vec3 delta;
    float horizontal;
    int angle;
    float cp;
    float cy;
    float sp;
    float sy;
    delta.x = to->x - from->x;
    delta.y = to->y - from->y;
    delta.z = to->z - from->z;
    horizontal = _builtin_sqrtf((delta.x * delta.x) + (delta.z * delta.z));
    angle = math_atan2_angle16(delta.y, horizontal);
    if ((angle > 10923) && (angle < 54613)) {
        if ((angle > 10923) && (angle < 16384))
            angle = 10923;
        else if ((angle > 49152) && (angle < 54613))
            angle = 54613;
        else
            angle = 0;
    }
    cp = math_cos_angle16(angle);
    cy = math_cos_angle16(yaw);
    sp = math_sin_angle16(angle);
    sy = math_sin_angle16(yaw);
    out->x = (speed * cp) * sy;
    out->y = speed * sp;
    out->z = (speed * cp) * cy;
}

void effect_twin_part_pulse_tick(Obj *e)
{
    unsigned i, clamp_offset;
    float pulse;
    switch (e->phase) {
    case 0:
        if (((--e->delay) <= 0) || (e->hit != 0)) {
            e->phase++;
            e->timer = 0;
            effect_spawn_random_angle_model(&e->position, e->id);
            e->mask = 0;
            e->models[1]->active = 0;
            return;
        }
        if ((e->variant == 0) && ((e->timer % 5) == 0))
            effect_spawn_ten_part_burst(&e->position, e->id);
        e->timer++;
        pulse =
            (.5f +
             (.5f * math_sin_angle16(((int)((((float)(e->timer * 30)) * 65536.0f) / 360.0f + .5f)) &
                                     65535))) *
            .5f;

        e->models[1]->scale.x = 1.0f + pulse;
        e->models[1]->scale.y = 1.0f + pulse;
        e->models[1]->scale.z = 1.0f + pulse;
        e->models[1]->red = 1.0f - pulse;
        e->models[1]->green = 1.0f - pulse;
        e->models[1]->blue = 1.0f - pulse;
        vector3_add_in_place(&e->position, &e->velocity);
        {
            int pitch_step;
            clamp_offset = 0;
            pitch_step = 5461;
            for (i = 0; i < 8; clamp_offset += 4, i += 4) {
                (*(Model **)((char *)&e->models[0] + i))->rotation.x += pitch_step;
                (*(Model **)((char *)&e->models[0] + i))->rotation.z += 1820;
                if ((*(Model **)((char *)&e->models[0] + i))->rotation.z >= 32768)
                    (*(Model **)((char *)&e->models[0] + clamp_offset))->rotation.z = 32768;
            }
        }
        break;
    default:
        e->enabled = e->timer % 2;
        if (++e->timer >= 20)
            object_destroy_and_unlink(e);
    }
}


/* Stored world-space aim point, as in actor_pitched_launch_motion.c. */
typedef struct {
    char pad[0x380c];
    Vec3 target;
} EffectAimOwner;

extern char *player_effect_model_banks[];
extern Vec3 effect_twin_part_pulse_offset, effect_twin_part_pulse_scale;
extern Obj *object_create_with_initializer(int, int, int);
extern int model_bank_get_part_count(int, char *);
extern int model_bank_bind_object_parts(Obj *, int, char *);
extern void collision_body_config_set(Obj *, int, int, int, int, int, int, int);
extern void actor_select_player_animation(Obj *, int);

void effect_spawn_twin_part_pulse(Obj *parent, signed char variant, signed char sound)
{
    Obj *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(2, player_effect_model_banks[parent->id]))) == 0)
        return;
    model_bank_bind_object_parts(e, 2, player_effect_model_banks[parent->id]);
    e->id = parent->id;
    e->variant = variant;
    e->enabled = 1;
    e->flags = 5;
    e->kind = 33;
    e->subphase = e->phase = 0;
    e->timer = 0;
    e->frame = 0;
    e->delay = 300;
    e->head.callback = effect_twin_part_pulse_tick;
    e->owner = parent;
    e->position = parent->position;
    e->position.x += effect_twin_part_pulse_offset.x * math_sin_angle16(parent->rotation.y);
    e->position.y += effect_twin_part_pulse_offset.y;
    e->position.z += effect_twin_part_pulse_offset.z * math_cos_angle16(parent->rotation.y);
    e->rotation = parent->rotation;
    e->scale = effect_twin_part_pulse_scale;
    effect_compute_aimed_velocity(&e->velocity, 30.0f, &parent->position,
                                  &((EffectAimOwner *)parent)->target, parent->rotation.y);
    collision_body_config_set(e, 1, 50, 0, 256, ~(1 << e->id), 0, 240);
    actor_select_player_animation(e, (sound == 1 && variant == 2) ? 96 : 97);
    e->models[0]->active = 1;
    e->models[0]->flags = 11;
    e->models[0]->rotation.z = 16384;
    e->models[1]->active = 1;
    e->models[1]->flags = 539;
    e->models[1]->red = 0.5f;
    e->models[1]->green = 0.5f;
    e->models[1]->blue = 0.5f;
    e->models[1]->rotation.z = 16384;
}
