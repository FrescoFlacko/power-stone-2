/* @unit 0c150684-0c150a58 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"


typedef struct {
    float a;
    Vec3 rgb;
} Color4;


typedef struct {
    signed char active;
    char pad_01[5];
    short flags_06;
    char pad_08[12];
    Color4 color;
    char pad_24[72];
    Vec3 pos;
    char pad_78[8];
    int rot_y;
    Vec3 scale;
    Vec3 vel;
    Vec3 acc;
} PuffPart;

typedef struct {
    signed char frame[8];
    signed char timer[8];
    float size;
} MultiWork;

typedef struct {
    signed char frame, timer;
    char pad_02[2];
    float size;
} SingleWork;

typedef struct {
    char pad_00[1];
    signed char owner;
    signed char variant;
    char pad_03[1];
    void (*tick)(void *);
    char pad_08[12];
    signed char phase;
    char pad_15[7];
    short field_1c;
    short field_1e;
    char pad_20[20];
    Vec3 vec_34;
    Vec3 vec_40;
    char pad_4c[92];
    signed char flag_a8;
    signed char flag_a9;
    char pad_aa[2];
    short field_ac;
    char pad_ae[18];
    int count;
    PuffPart *parts[8];
    char pad_e4[824];
    union {
        SingleWork single;
        MultiWork multi;
    } state;
} EffectObj;

extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern int model_bank_bind_part_origin(PuffPart *, int, int, int);
extern void object_destroy_and_unlink(EffectObj *);
extern int effect_model_bank;
extern GameState game_state;
extern const Vec3 smoke_puff_tint_colors[];
extern const signed char smoke_puff_tint_indices[][3][8];
extern void (*const smoke_puff_variant_handlers[])(EffectObj *);

void smoke_puff_single_update_tick(EffectObj *p)
{
    SingleWork *s = &p->state.single;
    PuffPart *n;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->flag_a8 = 1;
        p->parts[0]->active = 1;
        s->frame = 1;
        s->timer = 1;
    case 1:
        n = p->parts[0];
        vector3_add(&n->vel, &n->vel, &n->acc);
        vector3_add(&n->pos, &n->pos, &n->vel);
        if (--s->timer == 0) {
            s->timer = 4;
            model_bank_bind_part_origin(n, s->frame, 7, effect_model_bank);
            if (++s->frame >= 10)
                n->active = 0;
        }
        if (s->frame >= 5)
            n->color.a = ((15.0f - (float)s->frame) * 4.0f + (float)s->timer) / 32.0f;
        n->scale.x = n->scale.y = n->scale.z =
            (s->size + ((float)s->frame * 4.0f - (float)s->timer + 4.0f) / 64.0f) * 0.8f;
        if (!n->active || (p->field_1e && --p->field_1e <= 0))
            p->phase++;
        break;
    case 2:
        p->phase++;
    case 3:
        object_destroy_and_unlink(p);
        break;
    }
}

void smoke_puff_tinted_nodes_tick(EffectObj *p)
{
    MultiWork *s = &p->state.multi;
    int i;
    int active;
    const Vec3 *origin;
    PuffPart *n;

    switch (p->phase) {
    case 0:
        p->phase++;
        p->flag_a8 = 1;
        origin =
            &smoke_puff_tint_colors[smoke_puff_tint_indices[game_state.stage]
                                                           [game_state.position_set][p->field_1c]];
        for (i = 0; i < p->count; i++) {
            s->frame[i] = 1;
            s->timer[i] = 1;
            n = p->parts[i];
            n->active = 1;
            n->color.a = 1.0f;
            n->color.rgb = *origin;
        }
        break;
    case 1:
        active = 0;
        for (i = 0; i < p->count; i++) {
            n = p->parts[i];
            if (n->active) {
                active++;
                vector3_add(&n->vel, &n->vel, &n->acc);
                vector3_add(&n->pos, &n->pos, &n->vel);
                if (--s->timer[i] == 0) {
                    s->timer[i] = 4;
                    model_bank_bind_part_origin(n, s->frame[i], 7, effect_model_bank);
                    if (++s->frame[i] >= 10)
                        n->active = 0;
                }
                if (s->frame[i] >= 5)
                    n->color.a = ((15.0f - (float)s->frame[i]) * 4.0f + (float)s->timer[i]) / 32.0f;
                n->scale.x = n->scale.y = n->scale.z =
                    (s->size + ((float)s->frame[i] * 4.0f - (float)s->timer[i] + 4.0f) / 64.0f) *
                    0.8f;
            }
        }
        if (!active)
            p->phase++;
        break;
    case 2:
        p->phase++;
    case 3:
        object_destroy_and_unlink(p);
        break;
    }
}

void smoke_puff_variant_dispatch(void *effect)
{
    EffectObj *p = (EffectObj *)effect;
    smoke_puff_variant_handlers[p->variant](p);
}
