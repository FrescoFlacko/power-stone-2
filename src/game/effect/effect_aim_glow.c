/* @unit 0c1458e8-0c145c74 @fill 00 */
#include "ps2_math.h"
#include "ps2_effect.h"
#include "ps2_render.h"
#include "ps2_actor.h"
/* Aim glow effect: interpolation helpers, the frame transform helper, the glow's per-frame update and its spawn. */
typedef Ang3 Angles;
typedef ColorArgb Color4;

typedef struct Object {
    char field00;
    signed char id, variant;
    char field03;
    void (*update)(struct Object *);
    int field08, field0c;
    struct Object *owner;
    signed char state, sub, step;
    char pad17[4];
    signed char field1b;
    short timer, count, frame, delay;
    char pad24[2];
    char field26;
    char pad27;
    Vec3 position;
    Angles rotation;
    Vec3 scale, velocity;
    char pad58[0x64 - 0x58];
    char matrix[0x40];
    char padA4[4];
    char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color4 color;
    int nmodels;
    EffectModel *models[16];
    char pad104[0x12a - 0x104];
    short hitmask;
    char pad12c[2];
    short hitgroup;
    char pad130;
    char hit;
    char hit2;
} Object;

typedef Vec4 Vector4;
typedef ModelBankRef Resource;
extern Resource player_model_banks_b[];
extern GamePlayer player_table[];
extern char player_table_frame[];
#define RESOURCE_TABLE player_model_banks_b
#define PLAYER_OBJECT(id) ((Object *)(player_table + (id)*0x3938))
#define PLAYER_FRAME(id) (player_table_frame + (id)*0x3938)
extern Vec3 effect_aim_glow_target;
extern Color4 effect_aim_glow_colors;
extern Color4 effect_aim_glow_fade;
extern Vec3 effect_aim_glow_scales[2];
#define AIM_TARGET (&effect_aim_glow_target)
#define GLOW_COLORS (&effect_aim_glow_colors)
#define GLOW_FADE (&effect_aim_glow_fade)
#define GLOW_SCALES effect_aim_glow_scales

extern void object_destroy_and_unlink(Object *);
extern Object *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(EffectModel *, int, int, int);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern void matrix_push_and_load(void *);
extern void matrix_copy_or_load(int, void *);
extern void matrix_transform_point_xyz(Vec3 *, Vec3 *);
extern void matrix_pop_and_reload(int);

void effect_vector_lerp_xyz(Vec3 *a, Vec3 *b, Vec3 *c, int frame, int end, int start)
{
    a->x = c->x + (b->x - c->x) * (float)(frame - start) / (float)(end - start);
    a->y = c->y + (b->y - c->y) * (float)(frame - start) / (float)(end - start);
    a->z = c->z + (b->z - c->z) * (float)(frame - start) / (float)(end - start);
}

void effect_vector_lerp_xyzw(Vector4 *a, Vector4 *b, Vector4 *c, int frame, int end, int start)
{
    a->x = c->x + (b->x - c->x) * (float)(frame - start) / (float)(end - start);
    a->y = c->y + (b->y - c->y) * (float)(frame - start) / (float)(end - start);
    a->z = c->z + (b->z - c->z) * (float)(frame - start) / (float)(end - start);
    a->w = c->w + (b->w - c->w) * (float)(frame - start) / (float)(end - start);
}

void effect_transform_point_in_player_frame(Vec3 *out, Vec3 *in, void *frame)
{
    matrix_push_and_load(frame);
    matrix_copy_or_load(0, frame);
    matrix_transform_point_xyz(in, out);
    matrix_pop_and_reload(1);
}

void effect_aim_glow_update(Object *e)
{
    Vec3 v;
    float d;
    int a;
    switch (e->state) {
    case 0:
        ++e->state;
        model_bank_bind_single_part(e->models[0], 0, 9, RESOURCE_TABLE[e->id].bank);
        e->enabled = 1;
        e->flags = 527;
        e->kind = 33;
        e->color = *GLOW_COLORS;
        e->models[0]->active = 1;
        e->models[0]->flags = 31;
        e->models[0]->position.z = 20.599998f;
        /* fall through */
    case 1:
        v = *AIM_TARGET;
        v.z = 79.4f;
        effect_transform_point_in_player_frame(&e->position, &v, PLAYER_FRAME(e->id));
        v = *AIM_TARGET;
        v.z = 110.0f;
        effect_transform_point_in_player_frame(&v, &v, PLAYER_FRAME(e->id));
        v.x -= e->position.x;
        v.y -= e->position.y;
        v.z -= e->position.z;
        if (v.z == 0.0f)
            v.z = 1e-6f;
        a = math_atan2_angle16(v.x, v.z) & 0xffff;
        if (a - e->rotation.y > 0x8000)
            a -= 0x10000;
        if (a - e->rotation.y < -0x8000)
            a += 0x10000;
        e->rotation.y += a - e->rotation.y;
        e->rotation.y &= 0xffff;
        d = math_signed_sqrt(v.x * v.x + v.z * v.z);
        if (d == 0.0f)
            d = 1e-6f;
        a = math_atan2_angle16(-v.y, d) & 0xffff;
        if (a - e->rotation.x > 0x8000)
            a -= 0x10000;
        if (a - e->rotation.x < -0x8000)
            a += 0x10000;
        e->rotation.x += a - e->rotation.x;
        e->rotation.x &= 0xffff;
        if (e->timer >= 0 && e->timer <= 16)
            effect_vector_lerp_xyz(&e->models[0]->scale, &GLOW_SCALES[1], &GLOW_SCALES[0], e->timer,
                                   16, 0);
        if (e->timer >= 10 && e->timer <= 16)
            effect_vector_lerp_xyzw((Vector4 *)&e->color, (Vector4 *)GLOW_FADE,
                                    (Vector4 *)GLOW_COLORS, e->timer, 16, 10);
        if (++e->timer > 16)
            ++e->state;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_aim_glow_spawn(int id)
{
    Object *o;

    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = id;
        o->update = effect_aim_glow_update;
    }
}
