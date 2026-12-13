/* @unit 0c15bff8-0c15c344 @fill 00 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef Ang3 Angles;
typedef ModelPart Model;
typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state;
    char pad15[7];
    short frame, timer, delay;
    char pad22[6];
    Vec3 position;
    Angles rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled;
    char pada9[0xc4 - 0xa9];
    Model *model;
    char padc8[0x3715 - 0xc8];
    signed char action;
    char pad3716[0x3741 - 0x3716];
    signed char phase;
    char pad3742[0x378c - 0x3742];
    float strength;
} Object;
typedef struct {
    Object *object;
    char pad[0x3938 - 4];
} PlayerPart;
extern PlayerPart player_table_node2[], player_table_node4[];
extern PlayerAimTarget player_aim_targets[];
extern int effect_model_bank, particle_aimed_flare_frames[][2];
extern void matrix_extract_origin_thunk(void *, Vec3 *);
extern void vector3_normalize_in_place(Vec3 *);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void object_destroy_and_unlink(Object *);
extern float math_sin_angle16(int);

/* manual: follow the owner target, cycle animation frames, then grow and shrink the effect. */
void particle_effect_tick_aimed_flare_pulse(Object *o)
{
    Object *owner = o->owner;
    Model *model;
    Vec3 d;
    if (o->variant == 12 && o->delay) {
        o->delay--;
        return;
    }
    matrix_extract_origin_thunk(&player_table_node2[o->id].object->position, &o->position);
    d = player_aim_targets[owner->id].position;
    d.x -= owner->position.x;
    d.y -= owner->position.y;
    d.z -= owner->position.z;
    vector3_normalize_in_place(&d);
    o->position.x -= d.x * owner->strength * 200.0f;
    o->position.z -= d.z * owner->strength * 200.0f;
    o->position.y -= d.y * owner->strength * 200.0f;
    model = o->model;
    if (++o->frame >= 8)
        o->frame = 0;
    model_bank_bind_part_origin(model, particle_aimed_flare_frames[o->frame][o->variant - 11], 18,
                                effect_model_bank);
    model->rotation.z -= 728;
    switch (o->state) {
    case 0:
        model->scale.x += 0.06f;
        model->scale.y = model->scale.z = model->scale.x;
        if (model->scale.x > 1.0f) {
            o->timer = 6;
            o->state++;
        }
        break;
    case 1:
        if (--o->timer <= 0)
            o->state++;
        break;
    case 2:
        model->scale.x -= 0.08f;
        if (!(model->scale.x > 0.0f)) {
            model->scale.x = 0.0f;
            o->state++;
        }
        model->scale.y = model->scale.z = model->scale.x;
        break;
    case 3:
        object_destroy_and_unlink(o);
        break;
    }
}

/* manual: track the owner anchor and pulse the effect until its action or phase changes. */
void particle_effect_tick_charge_aim_glow(Object *o)
{
    Object *owner;
    Vec3 d, anchor;
    switch (o->state) {
    case 0:
        o->enabled = 1;
        o->state++;
    case 1:
        owner = o->owner;
        d = player_aim_targets[owner->id].position;
        matrix_extract_origin_thunk(&player_table_node4[o->id].object->position, &anchor);
        d.x -= anchor.x;
        d.y -= anchor.y;
        d.z -= anchor.z;
        vector3_normalize_in_place(&d);
        o->position.x = anchor.x + d.x * owner->strength * 150.0f;
        o->position.z = anchor.z + d.z * owner->strength * 150.0f;
        o->position.y = anchor.y + d.y * owner->strength * 150.0f;
        o->frame += 5;
        o->scale.x = o->scale.y = o->scale.z =
            math_sin_angle16((int)((float)o->frame * 65536.0f / 360.0f)) * 0.1f +
            owner->strength * 1.5f;
        if (owner->action != 17 || owner->phase != 5)
            object_destroy_and_unlink(o);
        break;
    case 2:
        object_destroy_and_unlink(o);
        break;
    }
}
