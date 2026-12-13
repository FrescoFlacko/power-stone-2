/* @unit 0c119c18-0c11a2a8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct {
    int word[4];
} PreviewParams;
typedef struct {
    int sway_1, sway_2, wave, sway_4;
} SwayRates;
typedef struct Obj Obj;
struct Obj {
    char pad0;
    signed char kind;
    char pad2[2];
    void (*callback)(Obj *);
    char pad8[8];
    int style;
    signed char phase;
    char pad21[7];
    short timer;
    short wave;
    short sway;
    char pad34[6];
    Vec3 position;
    Vec3 angle;
    Vec3 scale;
    Vec3 base_scale;
    char pad88[80];
    signed char visible, priority;
    char pad170[2];
    unsigned short mask;
    char pad174[2];
    PreviewParams params;
    char pad192[860];
    short variant;
};

extern int common_model_bank;
extern Vec3 synthesis_backdrop_position;
extern Vec3 synthesis_preview_positions[];
extern int synthesis_preview_grow_frames[];
extern SwayRates synthesis_preview_sway_rates[];
extern float synthesis_preview_item_amplitudes[];
extern Vec3 item_preview_rotations[];
extern Vec3 item_preview_offsets[];
extern Vec3 menu_unit_scale;
extern ColorRgba menu_highlight_color;
#define menu_highlight_color (*(PreviewParams *)&menu_highlight_color) /* this unit's view */
extern int model_bank_bind_object_parts(Obj *, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int model_bank_get_part_count(int, int);
extern Obj *object_create_with_initializer(int, int, int);
extern void audio_voice_play_announcer(int, int);
extern void item_preview_model_configure(Obj *, int);
extern float math_cos_angle16(int);
extern float math_trunc(float);
extern float math_sin_angle16(int);

void menu_synthesis_backdrop_tick(Obj *obj)
{
    switch (obj->phase) {
    case 0:
        obj->phase++;
        model_bank_bind_object_parts(obj, 15, common_model_bank);
        obj->visible = 1;
        obj->mask = 0x40f;
        obj->priority = 33;
        obj->position = synthesis_backdrop_position;
        obj->params = menu_highlight_color;
    case 20:
        obj->visible = 1;
        break;
    case 30:
        obj->visible = 0;
        break;
    case 99: {
        Obj *o = obj;
        object_destroy_and_unlink(o);
    }
        return;
    }
}

Obj *menu_synthesis_backdrop_spawn(void)
{
    Obj *obj;

    if ((obj = object_create_with_initializer(
             5, 0, model_bank_get_part_count(15, common_model_bank))) != 0) {
        obj->kind = -1;
        obj->callback = menu_synthesis_backdrop_tick;
        return obj;
    }
    return 0;
}

void vec3_bspline_sample_clamped(Vec3 *points, int count, float position, Vec3 *result)
{
    float w[8];
    float pad
        [24]; /* @unused-frame 96 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 1 words */
    int span;
    int last;
    float t;

    w[0] = math_trunc(position);
    span = (int)w[0];
    last = count - 4;
    if (span == 0) {
        t = position / 2.0f;
    } else if (span == 1) {
        t = (position - w[0]) / 2.0f + 0.5f;
        span = 0;
    } else {
        span--;
        t = position - w[0];
        if (span == count - 4) {
            t = t / 2.0f;
        } else if (span == count - 3) {
            t = t / 2.0f + 0.5f;
            span--;
        }
    }
    w[4] = t * t * t;
    w[5] = t * t;
    w[6] = (1.0f - t) * (1.0f - t) * (1.0f - t);
    w[7] = (1.0f - t) * (1.0f - t);
    if (span == 0) {
        w[0] = w[6];
        w[1] = 1.75f * w[4] - 4.5f * w[5] + 3.0f * t;
        w[2] = 1.5f * w[5] - 0.9166666865348816f * w[4];
        w[3] = 0.1666666716337204f * w[4];
    } else if (span == count - 4) {
        w[0] = 0.1666666716337204f * w[6];
        w[1] = 1.5f * w[7] - 0.9166666865348816f * w[6];
        w[2] = 1.75f * w[6] - 4.5f * w[7] + 3.0f * (1.0f - t);
        w[3] = w[4];
    } else if (span == 1) {
        w[0] = 0.25f * w[6];
        w[1] = 0.5833333134651184f * w[4] - 1.25f * w[5] + t * 0.25f + 0.5833333134651184f;
        w[2] = 0.5f * w[5] - 0.5f * w[4] + t * 0.5f + 0.1666666716337204f;
        w[3] = 0.1666666716337204f * w[4];
    } else if (span == last - 1) {
        w[0] = 0.1666666716337204f * w[6];
        w[1] = 0.5f * w[7] - 0.5f * w[6] + (1.0f - t) * 0.5f + 0.1666666716337204f;
        w[2] = 0.5833333134651184f * w[6] - 1.25f * w[7] + (1.0f - t) * 0.25f + 0.5833333134651184f;
        w[3] = 0.25f * w[4];
    } else {
        w[0] = 0.1666666716337204f * w[6];
        w[1] = 0.5f * w[4] - w[5] + 0.6666666865348816f;
        w[2] = 0.1666666716337204f + 0.5f * (w[5] - w[4] + t);
        w[3] = 0.1666666716337204f * w[4];
    }
    result->x = points[span].x * w[0] + points[span + 1].x * w[1] + points[span + 2].x * w[2] +
                points[span + 3].x * w[3];
    result->y = points[span].y * w[0] + points[span + 1].y * w[1] + points[span + 2].y * w[2] +
                points[span + 3].y * w[3];
    result->z = points[span].z * w[0] + points[span + 1].z * w[1] + points[span + 2].z * w[2] +
                points[span + 3].z * w[3];
}

void menu_synthesis_preview_item_tick(Obj *obj)
{
    Vec3 pad
        [4]; /* @unused-frame 48 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 3 words */
    short *variant = &obj->variant;
    SwayRates *rates = synthesis_preview_sway_rates;
    float *amounts = synthesis_preview_item_amplitudes;

    switch (obj->phase) {
    case 0:
        obj->phase++;
        obj->scale = menu_unit_scale;
        obj->angle = item_preview_rotations[*variant];
        item_preview_model_configure(obj, *variant);
        obj->base_scale = obj->scale;
        break;
    case 1:
        obj->sway += (short)rates->sway_1;
        obj->position.y = item_preview_offsets[*variant].y + synthesis_preview_positions[0].y +
                          math_sin_angle16(obj->sway) * amounts[0];
        if (++obj->timer > 140) {
            obj->phase++;
        }
        break;
    case 2:
        obj->sway += (short)rates->sway_2;
        obj->position.y = item_preview_offsets[*variant].y + synthesis_preview_positions[0].y +
                          math_sin_angle16(obj->sway) * amounts[1];
        obj->wave += synthesis_preview_sway_rates->wave;
        obj->scale.x = obj->base_scale.x + (-math_cos_angle16(obj->wave) + 1.0f) / 2.0f *
                                               obj->base_scale.x * amounts[2];
        obj->scale.y = obj->base_scale.y + (-math_cos_angle16(obj->wave) + 1.0f) / 2.0f *
                                               obj->base_scale.y * amounts[2];
        obj->scale.z = obj->base_scale.z + (-math_cos_angle16(obj->wave) + 1.0f) / 2.0f *
                                               obj->base_scale.z * amounts[2];
        if (++obj->timer > 200) {
            obj->phase++;
        }
        break;
    case 3:
        obj->phase++;
        obj->sway = 0;
        obj->wave = 0;
        obj->base_scale.x = obj->scale.x / (float)synthesis_preview_grow_frames[0];
        obj->base_scale.z = obj->scale.z / (float)synthesis_preview_grow_frames[0];
        obj->base_scale.y = obj->scale.y / (float)synthesis_preview_grow_frames[0];
        audio_voice_play_announcer(12, 0);
    case 4:
        obj->sway += (short)synthesis_preview_sway_rates->sway_4;
        obj->position.y += amounts[3];
        obj->scale.x -= obj->base_scale.x;
        obj->scale.z -= obj->base_scale.z;
        obj->scale.y += amounts[4];
        if (++obj->wave > synthesis_preview_grow_frames[0]) {
            obj->phase = 99;
        }
        break;
    case 99: {
        Obj *o = obj;
        object_destroy_and_unlink(o);
    }
        return;
    }
}

void menu_synthesis_preview_item_spawn(int style, int variant, int alternate)
{
    Obj *obj;
    short *slot;

    if ((obj = object_create_with_initializer(5, 0, 20)) != 0) {
        obj->kind = -1;
        obj->callback = menu_synthesis_preview_item_tick;
        obj->style = style;
        slot = &obj->variant;
        *slot = variant;
        if (alternate) {
            obj->position = synthesis_preview_positions[1];
        } else {
            obj->position = synthesis_preview_positions[0];
        }
    }
}
