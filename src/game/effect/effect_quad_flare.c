/* @unit 0c143a30-0c143dd8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_object.h"

typedef struct {
    char pad0[6];
    short flags;
    char pad8[16];
    float amount, previous, current;
    char pad24[0x74 - 0x24];
    float y_off;
    char pad78[0x84 - 0x78];
    float sx, sy, sz;
} Part;

typedef ObjectHead OwnerPart;

typedef struct {
    char pad0[1];
    signed char player;
    char pad2[0xc4 - 2];
    OwnerPart *parts[16];
} Owner;

typedef struct {
    Part *p[4];
} PartList;

typedef struct {
    char pad0[1];
    signed char player;
    char pad2[2];
    void (*cb)(void *);
    char pad8[8];
    Owner *owner;
    signed char phase;
    signed char sub;
    char pad16[6];
    short timer;
    short pad1e;
    short frame;
    short frame_timer;
    char pad24[4];
    Vec3 pos;
    int pitch;
    int yaw;
    char pad3c[0x64 - 0x3c];
    float mat[16];
    Vec3 *pos_ptr;
    signed char flag_a8;
    signed char flag_a9;
    short pad_aa;
    short f_ac;
    char pad_ae[0xc4 - 0xae];
    PartList parts;
} Effect;

typedef struct {
    int tex;
    int pad;
} TexEntry;

extern TexEntry player_model_banks_b[];
extern Vec3 effect_quad_flare_positions[];
extern int effect_quad_flare_pitches[];
extern int effect_quad_flare_anchor_parts[];
extern signed char effect_quad_flare_frames[];

extern void object_destroy_and_unlink(Effect *);
extern Effect *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void matrix_extract_translation_vec3(float *, Vec3 *);
extern void vec3_transform_point_with_matrix(Vec3 *, float *);
extern float math_signed_sqrt(float);
extern int math_atan2_angle16(float, float);
extern int model_bank_bind_part_origin(Part *, int, int, int);

void effect_quad_flare_spawn(Owner *owner, int idx);
void effect_quad_flare_set_part_frame(int player, Part *part, int base, int frame);
void effect_part_grow_uniform_scale(Part *p, float d);
typedef struct {
    char reserved[24];
    float amount, previous, current;
} EffectAmount;
void effect_part_fade_amount(EffectAmount *e, float amount);
void effect_quad_flare_tick(register Effect *e);

void effect_quad_flare_spawn(Owner *owner, int idx)
{
    Effect *e;
    int i;
    Part *part;

    if ((e = object_create_with_initializer(5, 0, 4)) == 0)
        return;
    for (i = 0; (unsigned int)i < 4; i++) {
        signed char *frame;
        part = e->parts.p[i];
        frame = &effect_quad_flare_frames[i];
        model_bank_bind_single_part(part, *frame, 8, player_model_banks_b[owner->player].tex);
        part->sx = part->sy = part->sz = 0.0f;
        part->amount = part->previous = part->current = 1.0f;
        part->flags = 0x21f;
    }
    e->cb = (void (*)(void *))effect_quad_flare_tick;
    e->player = owner->player;
    e->f_ac = 15;
    e->flag_a9 = 33;
    e->owner = owner;
    e->pos_ptr = &owner->parts[effect_quad_flare_anchor_parts[idx]]->position;
    e->pos = effect_quad_flare_positions[idx];
    e->pitch = effect_quad_flare_pitches[idx];
}

void effect_quad_flare_set_part_frame(int player, Part *part, int base, int frame)
{
    model_bank_bind_part_origin(part, base + frame, 8, player_model_banks_b[player].tex);
}

void effect_part_grow_uniform_scale(Part *p, float d)
{
    p->sx += d;
    p->sy = p->sz = p->sx;
}

void effect_part_fade_amount(EffectAmount *e, float amount)
{
    e->amount -= amount;
    if (e->amount < 0.0f)
        e->amount = 0.0f;
    e->previous = e->current = e->amount;
}

void effect_quad_flare_tick(register Effect *e)
{
    Vec3 v;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->sub = 0;
        e->parts.p[3]->y_off -= 20.0f;
        e->frame = 0;
        e->frame_timer = 4;
    case 1:
        if (--e->frame_timer <= 0) {
            e->frame_timer = 4;
            e->frame++;
            if (e->frame > 2)
                e->frame = 0;
            effect_quad_flare_set_part_frame(e->player, e->parts.p[0], 0, e->frame);
            effect_quad_flare_set_part_frame(e->player, e->parts.p[1], 3, e->frame);
            effect_quad_flare_set_part_frame(e->player, e->parts.p[2], 6, e->frame);
        }
        switch (e->sub) {
        case 0:
            e->flag_a8 = 1;
            e->timer = 4;
            e->sub++;
        case 1: {
            float s = 0.1f;
            effect_part_grow_uniform_scale(e->parts.p[1], s);
            effect_part_grow_uniform_scale(e->parts.p[2], s);
        }
            if (--e->timer > 0)
                return;
            e->timer = 6;
            e->sub++;
            break;
        case 2:
            effect_part_grow_uniform_scale(e->parts.p[0], 1.0f / 6.0f);
            effect_part_grow_uniform_scale(e->parts.p[3], 1.0f / 6.0f);
            effect_part_fade_amount((EffectAmount *)e->parts.p[3], 1.0f / 26.0f);
            {
                float s = 0.1f;
                effect_part_grow_uniform_scale(e->parts.p[1], s);
                effect_part_grow_uniform_scale(e->parts.p[2], s);
            }
            if (--e->timer > 0)
                return;
            e->timer = 20;
            matrix_extract_translation_vec3(e->mat, &e->pos);
            v.x = v.y = 0.0f;
            v.z = 1.0f;
            vec3_transform_point_with_matrix(&v, e->mat);
            e->yaw = math_atan2_angle16(v.x, v.z);
            {
                register float vz = v.z;
                float vx = v.x;
                e->pitch = math_atan2_angle16(-v.y, math_signed_sqrt(vx * vx + vz * vz));
            }
            e->pos_ptr = 0;
            e->sub++;
            break;
        default:
            effect_part_grow_uniform_scale(e->parts.p[0], 1.0f / 60.0f);
            effect_part_grow_uniform_scale(e->parts.p[1], 0.01f);
            effect_part_grow_uniform_scale(e->parts.p[2], 0.01f);
            effect_part_fade_amount((EffectAmount *)e->parts.p[0], 0.05f);
            effect_part_fade_amount((EffectAmount *)e->parts.p[1], 0.05f);
            effect_part_fade_amount((EffectAmount *)e->parts.p[2], 0.05f);
            effect_part_fade_amount((EffectAmount *)e->parts.p[3], 1.0f / 26.0f);
            if (--e->timer <= 0)
                object_destroy_and_unlink(e);
            break;
        }
        break;
    }
}
