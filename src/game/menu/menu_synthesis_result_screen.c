/* @unit 0c11a2a8-0c11e1e0 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_effect.h"
extern int common_model_bank;
/* Section-local types carry a _sN suffix; calls across sections use K&R declarations. */
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_part_origin(void *, int, int, int);
extern void interp_vec3_linear(void *, const void *, const void *, int, int, int);
extern void item_preview_model_configure(void *, int);
extern void vec3_bspline_sample_clamped(void *, int, void *, float);
extern void menu_synthesis_preview_item_spawn(void *, int, int);
extern void vector3_add(void *, void *, void *);
extern void audio_fade_effect_channel(int, int, int);
extern void audio_voice_play_announcer(int, int);
extern void camera_all_slots_start_shake(int, int, int, int, int);
void effect_owner_puff_flash_tick();
void effect_spawn_owner_model24();
void effect_spawn_three_frame_blink();
void effect_tick_three_frame_blink();
extern void interp_float4_linear(void *, const void *, const void *, int, int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
void menu_synthesis_particle_spawn();
void menu_synthesis_particle_tick();
void menu_synthesis_result_icon_spawn();
void menu_synthesis_result_icon_tick();
extern void mesh_shift_uv_with_wrap(void *, void *);
extern int model_bank_bind_object_parts(void *, int, int);
extern int model_bank_bind_single_part(void *, int, int, int);
extern void *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(void *);
extern int rand(void);
extern void render_spawn_owner_attachment(signed char, void *, void *, void *, short, signed char,
                                          void *, void *);
void ui_banner_create();
void ui_growing_banner_close();
void ui_growing_banner_create();
void ui_owner_pulse_create();
void ui_spinning_burst_spawn();
void ui_timed_scale_banner_create();
void ui_timed_scale_banner_tick();
/* ---- section 1: menu_synthesis_result_bob_effects.c ---- */
typedef ColorRgba Color_s1;
typedef struct Obj_s1 Obj_s1;
struct Obj_s1 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj_s1 *);
    char pad8[8];
    Obj_s1 *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[0xa8 - 52];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[2];
    Color_s1 color;
    char padc0[4];
    void *parts[1];
};
extern Color_s1 menu_highlight_color, menu_transparent_color[1];


void effect_owner_sparkle_tick(Obj_s1 *e)
{
    float d;
    int a;
    if (e->owner->phase == 80)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_single_part(e->parts[0], e->variant, 35, common_model_bank);
        e->visible = 1;
        e->fade = 527;
        e->s169 = 33;
        e->position = e->owner->position;
        d = (float)(rand() % 16) * 50.0f / 16.0f;
        a = (int)((float)(rand() % 16) * 360.0f / 16.0f * 65536.0f / 360.0f + 0.5f) & 0xffff;
        e->position.x += d * math_cos_angle16(a);
        e->position.y += d * math_sin_angle16(a);
        a = (int)((float)(rand() % 16) * 360.0f / 16.0f * 65536.0f / 360.0f + 0.5f) & 0xffff;
        e->position.z += d * math_sin_angle16(a);
    case 1:
        if (e->timer >= 0 && e->timer <= 10)
            interp_float4_linear(&e->color, &menu_highlight_color, &menu_transparent_color,
                                 e->timer, 10, 0);
        if (e->timer >= 10 && e->timer <= 20)
            interp_float4_linear(&e->color, &menu_transparent_color, &menu_highlight_color,
                                 e->timer, 20, 10);
        if (++e->timer > 20)
            e->phase = 99;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void effect_spawn_owner_sparkle(Obj_s1 *owner, int variant)
{
    Obj_s1 *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = -1;
        o->callback = effect_owner_sparkle_tick;
        o->variant = variant;
        o->owner = owner;
    }
}

#define Model_s1 Model2
#define Obj_s1 Obj2
typedef struct {
    char pad0[6];
    short flags;
    char pad8[12];
    Color_s1 color;
} Model_s1;
typedef struct Obj_s1 Obj_s1;
struct Obj_s1 {
    char pad0[16];
    Obj_s1 *parent;
    signed char state;
    char pad21[7];
    short frame;
    char pad30[10];
    Vec3 position;
    char pad52[116];
    signed char visible;
    signed char priority;
    char pad170[2];
    short mask;
    char pad174[22];
    Model_s1 *models[3];
};
typedef struct {
    int start, end;
} Window_s1;
typedef struct {
    Window_s1 flash_in_0, flash_out_0, flash_in_1, flash_out_1, flash_in_2, flash_out_2;
} Windows_s1;
typedef struct {
    Windows_s1 windows;
    int length;
    struct Range_s1 {
        int count;
    } range;
} FlashTiming_s1;
extern FlashTiming_s1 effect_owner_puff_flash_timing;
extern float effect_owner_puff_radius[];
extern Vec3 effect_owner_puff_offset;

void effect_owner_puff_flash_tick(Obj_s1 *obj)
{
    FlashTiming_s1 *timing;
    float radius;
    const int range_offset = sizeof(Windows_s1) + sizeof(int);
    int angle;
    const int *divisor;
    float angle_turn;
    struct Range_s1 *range;
    if (obj->parent->state == 80)
        obj->state = 99;
    timing = &effect_owner_puff_flash_timing;
    switch (obj->state) {
    case 0:
        obj->state++;
        obj->visible = 1;
        obj->mask = 15;
        obj->priority = 33;
        obj->position = obj->parent->position;
        model_bank_bind_single_part(obj->models[0], 0, 36, common_model_bank);
        model_bank_bind_single_part(obj->models[1], 1, 36, common_model_bank);
        model_bank_bind_single_part(obj->models[2], 2, 36, common_model_bank);
        obj->models[0]->flags |= 512;
        obj->models[1]->flags |= 512;
        obj->models[2]->flags |= 512;
        /* Use the same computed address for two separate loads of the count. */
        radius =
            effect_owner_puff_radius[0] *
            (float)(rand() % (range = (struct Range_s1 *)((char *)timing + range_offset))->count) /
            (float)*(const int *)((char *)timing + range_offset);
        angle = (angle_turn = 360.0f, (int)((float)(rand() % range->count) * angle_turn /
                                                (float)(*(int *)range) * 65536.0f / angle_turn +
                                            0.5f) &
                                          65535);
        obj->position.x += radius * math_cos_angle16(angle);
        obj->position.y += radius * math_sin_angle16(angle);
        divisor = (int *)range;
        angle = (int)((float)(rand() % range->count) * angle_turn / (float)(*(const int *)divisor) *
                          65536.0f / angle_turn +
                      0.5f) &
                65535;
        obj->position.z += 100.0f + 20.0f * math_sin_angle16(angle);
        vector3_add(&obj->position, &obj->position, &effect_owner_puff_offset);
    case 1: {
        int frame;
        const Windows_s1 *window_table = &timing->windows;
        if ((frame = obj->frame) >= window_table->flash_in_0.start &&
            frame <= window_table->flash_in_0.end)
            interp_float4_linear(&obj->models[0]->color, &menu_highlight_color,
                                 &menu_transparent_color, obj->frame, window_table->flash_in_0.end,
                                 window_table->flash_in_0.start);
    }
        {
            int frame;
            const Windows_s1 *window_table = &timing->windows;
            if ((frame = obj->frame) >= window_table->flash_out_0.start &&
                frame <= window_table->flash_out_0.end)
                interp_float4_linear(
                    &obj->models[0]->color, &menu_transparent_color, &menu_highlight_color,
                    obj->frame, window_table->flash_out_0.end, window_table->flash_out_0.start);
        }
        {
            int frame;
            const Windows_s1 *window_table = &timing->windows;
            if ((frame = obj->frame) >= window_table->flash_in_1.start &&
                frame <= window_table->flash_in_1.end)
                interp_float4_linear(&obj->models[1]->color, &menu_highlight_color,
                                     &menu_transparent_color, obj->frame,
                                     window_table->flash_in_1.end, window_table->flash_in_1.start);
        }
        {
            int frame;
            const Windows_s1 *window_table = &timing->windows;
            if ((frame = obj->frame) >= window_table->flash_out_1.start &&
                frame <= window_table->flash_out_1.end)
                interp_float4_linear(
                    &obj->models[1]->color, &menu_transparent_color, &menu_highlight_color,
                    obj->frame, window_table->flash_out_1.end, window_table->flash_out_1.start);
        }
        {
            int frame;
            const Windows_s1 *window_table = &timing->windows;
            if ((frame = obj->frame) >= window_table->flash_in_2.start &&
                frame <= window_table->flash_in_2.end)
                interp_float4_linear(&obj->models[2]->color, &menu_highlight_color,
                                     &menu_transparent_color, obj->frame,
                                     window_table->flash_in_2.end, window_table->flash_in_2.start);
        }
        {
            int frame;
            const Windows_s1 *window_table = &timing->windows;
            if ((frame = obj->frame) >= window_table->flash_out_2.start &&
                frame <= window_table->flash_out_2.end)
                interp_float4_linear(
                    &obj->models[2]->color, &menu_transparent_color, &menu_highlight_color,
                    obj->frame, window_table->flash_out_2.end, window_table->flash_out_2.start);
        }
        if (++obj->frame > timing->length)
            obj->state = 99;
        break;
    case 99:
        object_destroy_and_unlink(obj);
        break;
    }
}
#undef Model_s1
#undef Obj_s1

#define Obj_s1 Obj3
#define effect_owner_puff_flash_tick ((void (*)(Obj_s1 *))effect_owner_puff_flash_tick)
typedef struct Obj_s1 Obj_s1;
struct Obj_s1 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj_s1 *);
    char pad8[8];
    Obj_s1 *owner;
    signed char phase, subphase;
    char pad22[6];
    short timer;
    char pad30[10];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[0xa8 - 76];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[2];
    Color_s1 color;
    char padc0[4];
    void *parts[1];
};
extern Vec3 effect_owner_puff_scales[3];

void effect_spawn_owner_puff(Obj_s1 *owner)
{
    Obj_s1 *o;
    if ((o = object_create_with_initializer(5, 0, 3)) != 0) {
        o->id = -1;
        o->callback = effect_owner_puff_flash_tick;
        o->owner = owner;
    }
}

void effect_owner_puff_tick(Obj_s1 *e)
{
    float d;
    int a;
    if (e->owner->phase == 80)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_single_part(e->parts[0], 0, 50, common_model_bank);
        e->visible = 1;
        e->fade = 543;
        e->s169 = 33;
        e->position = e->owner->position;
        d = (float)(rand() % 16) * 50.0f / 16.0f;
        a = (int)((float)(rand() % 16) * 360.0f / 16.0f * 65536.0f / 360.0f + 0.5f) & 0xffff;
        e->position.x += d * math_cos_angle16(a);
        e->position.y += d * math_sin_angle16(a);
        a = (int)((float)(rand() % 16) * 360.0f / 16.0f * 65536.0f / 360.0f + 0.5f) & 0xffff;
        e->position.z += d * math_sin_angle16(a);
    case 1:
        if (e->timer >= 0 && e->timer <= 10) {
            interp_float4_linear(&e->color, &menu_highlight_color, &menu_transparent_color,
                                 e->timer, 10, 0);
            interp_vec3_linear(&e->scale, &effect_owner_puff_scales[1],
                               &effect_owner_puff_scales[0], e->timer, 10, 0);
        }
        if (e->timer >= 10 && e->timer <= 20) {
            interp_float4_linear(&e->color, &menu_transparent_color, &menu_highlight_color,
                                 e->timer, 20, 10);
            interp_vec3_linear(&e->scale, &effect_owner_puff_scales[2],
                               &effect_owner_puff_scales[1], e->timer, 20, 10);
        }
        if (++e->timer > 20)
            e->phase = 99;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}
#undef Obj_s1
#undef effect_owner_puff_flash_tick

typedef struct Fx_s1 Fx_s1;
struct Fx_s1 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Fx_s1 *);
    char pad8[8];
    Fx_s1 *owner;
    signed char phase;
    char pad21[7];
    short timer, timer2, count, sign;
    char pad36[4];
    Vec3 position, offset, scale, saved;
    char pad88[0xa8 - 88];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    void *parts[7];
    char pade0[0x41c - 0xe0];
    short item;
};
typedef struct {
    int start, end;
} Span_s1;
extern int shop_mix_result_last_index;
extern int shop_mix_result_items[];
extern Vec3 menu_unit_scale, zero_vector;
extern Vec3 item_preview_rotations[], item_preview_offsets[];
extern Vec3 synthesis_item_path_points[], synthesis_item_bob_amplitudes;
extern Vec3 synthesis_reveal_path_points[], synthesis_reveal_bob_amplitudes;
extern Vec3 synthesis_banner_path_points[], synthesis_banner_bob_amplitudes;
extern Span_s1 synthesis_reveal_voice_window[];
extern int synthesis_reveal_puff_interval[];

void effect_spawn_owner_puff_single(Fx_s1 *owner)
{
    Fx_s1 *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = -1;
        o->callback = (void (*)(Fx_s1 *))effect_owner_puff_tick;
        o->owner = owner;
    }
}

void menu_synthesis_result_item_tick(Fx_s1 *e)
{
    short *item = &e->item;
    int base;
    /* @unused-frame 48 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 3 words */
    Vec3 frame[4];
    switch (shop_mix_result_last_index) {
    case 0:
        base = 3;
        break;
    case 1:
        base = 9;
        break;
    case 2:
        base = 0;
        break;
    }
    if (e->owner->timer == e->variant + 1 && e->phase < 10)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->scale = menu_unit_scale;
        e->scale.x = 0.7f;
        e->scale.y = 0.7f;
        e->scale.z = 0.7f;
        e->offset = item_preview_rotations[*item];
        item_preview_model_configure(e, *item);
        e->saved = e->scale;
        break;
    case 1:
        if (e->timer2 == 20 && e->variant == 0)
            audio_voice_play_announcer(0, 0);
        if (e->timer2 >= 0 && e->timer2 <= 30) {
            interp_vec3_linear(&e->position, &synthesis_item_path_points[e->variant * 3 + base + 1],
                               &synthesis_item_path_points[e->variant * 3 + base], e->timer2, 30,
                               0);
            e->position.y +=
                item_preview_offsets[*item].y +
                synthesis_item_bob_amplitudes.x *
                    math_sin_angle16(
                        (int)((float)e->timer2 * 180.0f / 30.0f * 65536.0f / 360.0f + 0.5f) &
                        0xffff);
        }
        if (e->timer2 >= 0 && e->timer2 <= 30)
            interp_vec3_linear(&e->scale, &e->saved, &zero_vector, e->timer2, 30, 0);
        if (++e->timer2 > 30) {
            e->phase++;
            e->timer2 = 0;
        }
        break;
    case 2:
        e->timer2 += 512;
        e->position.y = item_preview_offsets[*item].y +
                        synthesis_item_path_points[e->variant * 3 + base + 1].y +
                        math_sin_angle16(e->timer2) * synthesis_item_bob_amplitudes.y;
        if (e->count % 2 == 0) {
            effect_spawn_owner_sparkle((Obj_s1 *)e, e->sign);
            e->sign = 1 - e->sign;
        }
        e->count++;
        break;
    case 80:
        if (e->timer2 >= 0 && e->timer2 <= 30) {
            interp_vec3_linear(&e->position, &synthesis_item_path_points[e->variant * 3 + base + 2],
                               &e->saved, e->timer2, 30, 0);
            e->position.y +=
                synthesis_item_bob_amplitudes.z *
                math_sin_angle16(
                    (int)((float)e->timer2 * 180.0f / 30.0f * 65536.0f / 360.0f + 0.5f) & 0xffff);
        } else {
            object_destroy_and_unlink(e);
            return;
        }
        e->timer2++;
        break;
    case 99:
        e->timer2 = 0;
        e->saved = e->position;
        e->phase = 80;
        break;
    }
}

Fx_s1 *menu_synthesis_result_item_spawn(owner, item, variant)
Fx_s1 *owner;
int item;
int variant;
{
    Fx_s1 *o;
    short *slot;
    int it = item;
    int v = variant;
    if ((o = object_create_with_initializer(5, 0, 20)) != 0) {
        o->id = -1;
        o->callback = menu_synthesis_result_item_tick;
        slot = &o->item;
        o->owner = owner;
        o->variant = v;
        *slot = it;
        return o;
    }
    return 0;
}

void menu_synthesis_result_reveal_tick(Fx_s1 *e)
{
    int base;
    /* @unused-frame 36 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 3 words */
    Vec3 frame[3];
    switch (shop_mix_result_last_index) {
    case 0:
        base = 3;
        break;
    case 1:
        base = 9;
        break;
    case 2:
        base = 0;
        break;
    }
    if (e->owner->timer == e->variant + 1 && e->phase < 10)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->scale = menu_unit_scale;
        e->scale.x = 0.7f;
        e->scale.y = 0.7f;
        e->scale.z = 0.7f;
        e->offset = item_preview_rotations[shop_mix_result_items[3]];
        item_preview_model_configure(e, shop_mix_result_items[3]);
        e->saved = e->scale;
    case 1:
        if (e->timer == 20 && e->variant == 0)
            audio_voice_play_announcer(2, 0);
        if (e->timer >= 0 && e->timer <= 30) {
            interp_vec3_linear(
                &e->position, &synthesis_reveal_path_points[e->variant * 3 + base + 1],
                &synthesis_reveal_path_points[e->variant * 3 + base], e->timer, 30, 0);
            e->position.y +=
                item_preview_offsets[shop_mix_result_items[3]].y +
                synthesis_reveal_bob_amplitudes.x *
                    math_sin_angle16(
                        (int)((float)e->timer * 180.0f / 30.0f * 65536.0f / 360.0f + 0.5f) &
                        0xffff);
        }
        if (e->timer >= 0 && e->timer <= 30)
            interp_vec3_linear(&e->scale, &e->saved, &zero_vector, e->timer, 30, 0);
        if (++e->timer > 30) {
            e->phase++;
            e->timer = 0;
        }
        break;
    case 2:
        if (e->timer == synthesis_reveal_voice_window[0].start)
            audio_voice_play_announcer(14, 0);
        if (e->timer >= synthesis_reveal_voice_window[0].start &&
            e->timer <= synthesis_reveal_voice_window[0].end) {
            if (e->timer % synthesis_reveal_puff_interval[0] == 0)
                effect_spawn_owner_puff((Obj3 *)e);
        }
        if (++e->timer == 30) {
            e->offset = item_preview_rotations[shop_mix_result_items[e->variant]];
            e->scale.x = 0.7f;
            e->scale.y = 0.7f;
            e->scale.z = 0.7f;
            item_preview_model_configure(e, shop_mix_result_items[e->variant]);
        }
        e->timer2 += 512;
        if (e->timer >= 30)
            e->position.y = item_preview_offsets[shop_mix_result_items[e->variant]].y +
                            synthesis_reveal_path_points[e->variant * 3 + base + 1].y +
                            math_sin_angle16(e->timer2) * synthesis_reveal_bob_amplitudes.y;
        else
            e->position.y = item_preview_offsets[shop_mix_result_items[3]].y +
                            synthesis_reveal_path_points[e->variant * 3 + base + 1].y +
                            math_sin_angle16(e->timer2) * synthesis_reveal_bob_amplitudes.y;
        if (e->count == 40)
            e->count = 0;
        else
            e->count++;
        break;
    case 80:
        if (e->timer2 >= 0 && e->timer2 <= 30) {
            interp_vec3_linear(&e->position,
                               &synthesis_reveal_path_points[e->variant * 3 + base + 2], &e->saved,
                               e->timer2, 30, 0);
            e->position.y +=
                synthesis_reveal_bob_amplitudes.z *
                math_sin_angle16(
                    (int)((float)e->timer2 * 180.0f / 30.0f * 65536.0f / 360.0f + 0.5f) & 0xffff);
        } else {
            object_destroy_and_unlink(e);
            return;
        }
        e->timer2++;
        break;
    case 99:
        e->timer2 = 0;
        e->saved = e->position;
        e->phase = 80;
        break;
    }
}

Fx_s1 *menu_synthesis_result_reveal_spawn(owner, variant)
Fx_s1 *owner;
int variant;
{
    Fx_s1 *o;
    if ((o = object_create_with_initializer(5, 0, 20)) != 0) {
        o->id = -1;
        o->callback = menu_synthesis_result_reveal_tick;
        o->owner = owner;
        o->variant = variant;
        return o;
    }
    return 0;
}

void menu_synthesis_result_banner_tick(Fx_s1 *e)
{
    /* @unused-frame 48 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 35 words */
    Vec3 frame[4];
    if (e->owner->timer == e->variant + 1 && e->phase < 10)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->fade = 15;
        e->s169 = 33;
        model_bank_bind_single_part(e->parts[0], 0, 37, common_model_bank);
        model_bank_bind_single_part(e->parts[1], 0, 38, common_model_bank);
        model_bank_bind_single_part(e->parts[2], 0, 39, common_model_bank);
        model_bank_bind_single_part(e->parts[3], 0, 40, common_model_bank);
        model_bank_bind_single_part(e->parts[4], 0, 41, common_model_bank);
        model_bank_bind_single_part(e->parts[5], 0, 48, common_model_bank);
        model_bank_bind_single_part(e->parts[6], 0, 49, common_model_bank);
        break;
    case 1:
        if (e->timer2 == 20 && e->variant == 0)
            audio_voice_play_announcer(1, 0);
        if (e->timer2 >= 0 && e->timer2 <= 30)
            interp_vec3_linear(&e->position, &synthesis_banner_path_points[1],
                               &synthesis_banner_path_points[0], e->timer2, 30, 0);
        if (e->timer2 >= 0 && e->timer2 <= 30)
            interp_vec3_linear(&e->scale, &e->saved, &zero_vector, e->timer2, 30, 0);
        e->position.y +=
            synthesis_banner_bob_amplitudes.x *
            math_sin_angle16((int)((float)e->timer2 * 180.0f / 30.0f * 65536.0f / 360.0f + 0.5f) &
                             0xffff);
        if (++e->timer2 > 30) {
            e->phase++;
            e->timer2 = 0;
        }
        break;
    case 2:
        e->timer2 += 512;
        e->position.y = synthesis_banner_path_points[1].y +
                        math_sin_angle16(e->timer2) * synthesis_banner_bob_amplitudes.y;
        if (e->count % 4 == 0) {
            effect_spawn_owner_puff_single(e);
            e->sign = 1 - e->sign;
        }
        e->count++;
        break;
    case 80:
        if (e->timer2 >= 0 && e->timer2 <= 30) {
            interp_vec3_linear(&e->position, &synthesis_banner_path_points[2], &e->saved, e->timer2,
                               30, 0);
            e->position.y +=
                synthesis_banner_bob_amplitudes.z *
                math_sin_angle16(
                    (int)((float)e->timer2 * 180.0f / 30.0f * 65536.0f / 360.0f + 0.5f) & 0xffff);
        } else {
            object_destroy_and_unlink(e);
            return;
        }
        e->timer2++;
        break;
    case 99:
        e->timer2 = 0;
        e->saved = e->position;
        e->phase = 80;
        break;
    }
}

Fx_s1 *menu_synthesis_result_banner_spawn(owner)
Fx_s1 *owner;
{
    Fx_s1 *o;
    if ((o = object_create_with_initializer(5, 0, 20)) != 0) {
        o->id = -1;
        o->callback = menu_synthesis_result_banner_tick;
        o->owner = owner;
        return o;
    }
    return 0;
}
/* ---- section 2: menu_synthesis_result_effects.c ---- */
/* The object and model-part fields used by these effect handlers. */
typedef EffectVector Vec3_s2;
typedef EffectColor EffectColor_s2;
typedef EffectPart EffectPart_s2;
typedef struct EffectObject_s2 {
    signed char tag, player, kind, variant;
    void (*callback)(struct EffectObject_s2 *);
    char pad8[8];
    struct EffectObject_s2 *owner;
    signed char phase, subphase, state, mode;
    char pad18[4];
    short frame, timer, counter, delay;
    char pad24[4];
    EffectVector position;
    int rotation_x, rotation_y, rotation_z;
    EffectVector scale, velocity, acceleration;
    char pad64[68];
    signed char visible, priority;
    char padAA[2];
    short flags;
    char padAE[2];
    float opacity;
    EffectVector color;
    int part_count;
    EffectPart_s2 *part[16];
} EffectObject_s2;
typedef struct {
    char prefix[0x46c];
    void **model;
} AttachmentBank_s2;

#define menu_unit_scale (*(EffectVector *)&menu_unit_scale)
extern const EffectVector menu_synthesis_particle_scales[4];
#define menu_highlight_color (*(EffectColor_s2 *)&menu_highlight_color)
extern const EffectColor_s2 menu_synthesis_icon_colors[];
#define menu_transparent_color ((const EffectColor_s2 *)menu_transparent_color)
typedef struct {
    int end, grow_from, grow_to, light_from, light_to, fade_from, fade_to, swell_from, swell_to;
} Timing_s2;
extern const Timing_s2 menu_synthesis_particle_timings[1];
extern const int menu_synthesis_icon_path_frames[1], menu_synthesis_particle_timer_base[1],
    menu_synthesis_particle_spin_step[1];
extern const float menu_synthesis_icon_orbit_params[2], menu_synthesis_particle_angle_range[2];
extern const EffectVector menu_synthesis_icon_path_points[];
void menu_synthesis_result_icon_tick(EffectObject_s2 *e)
{
    Vec3_s2
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 4 words */
    int item;
    float amplitude;
    switch (e->phase) {
    case 0:
        ++e->phase;
        e->visible = 1;
        e->flags = 15;
        e->priority = 33;
        item = e->timer;
        if (e->kind == 0)
            audio_voice_play_announcer(20, 0);
        if (item == 144)
            model_bank_bind_part_origin(e->part[0], 9, 17, common_model_bank);
        if (item == 145)
            model_bank_bind_part_origin(e->part[0], 10, 17, common_model_bank);
        if (item >= 128 && item <= 143)
            model_bank_bind_part_origin(e->part[0], item - 128, 16, common_model_bank);
        if (item >= 146 && item <= 149)
            model_bank_bind_part_origin(e->part[0], item - 146, 16, common_model_bank);
        if (item >= 150 && item <= 158)
            model_bank_bind_part_origin(e->part[0], item - 150, 17, common_model_bank);
        e->part[0]->flags = 1055;
        e->part[0]->scale = menu_unit_scale;
        e->part[0]->color = menu_synthesis_icon_colors[e->kind];
        if (e->frame <= (*(int *)menu_synthesis_icon_path_frames)) {
            vec3_bspline_sample_clamped(menu_synthesis_icon_path_points, 8, &e->position,
                                        ((float)e->frame * 4.0f) /
                                            (float)(*(int *)menu_synthesis_icon_path_frames));
            e->position.x +=
                ((*(float *)((char *)menu_synthesis_icon_orbit_params)) *
                 math_cos_angle16((int)((e->velocity.x * 65536.0f) / 360.0f + 0.5f) & 65535));
            e->position.y +=
                (*(float *)((char *)menu_synthesis_icon_orbit_params)) *
                math_sin_angle16((int)((e->velocity.x * 65536.0f) / 360.0f + 0.5f) & 65535);
        }
    case 1:
        interp_float4_linear(&e->part[0]->color, &menu_synthesis_icon_colors[e->kind],
                             menu_transparent_color, e->frame, 60, 0);
        if (++e->frame > 60) {
            ++e->phase;
            e->frame = 0;
        }
        break;
    case 2:
        e->part[0]->angle_x -= 512;
        if (++e->frame > 32) {
            ++e->phase;
            e->frame = 0;
            if (e->kind == 0)
                audio_voice_play_announcer(21, 0);
        }
        break;
    case 3:
        if (e->frame <= (*(int *)menu_synthesis_icon_path_frames)) {
            vec3_bspline_sample_clamped(menu_synthesis_icon_path_points, 8, &e->position,
                                        ((float)e->frame * 4.0f) /
                                            (float)(*(int *)menu_synthesis_icon_path_frames));
            e->position.x +=
                menu_synthesis_icon_orbit_params[0] *
                math_cos_angle16((int)((e->velocity.x * 65536.0f) / 360.0f + 0.5f) & 65535);
            e->position.y +=
                menu_synthesis_icon_orbit_params[0] *
                math_sin_angle16((int)((e->velocity.x * 65536.0f) / 360.0f + 0.5f) & 65535);
        }
        switch (e->subphase) {
        case 0:
            ++e->subphase;
            break;
        case 1:
            e->velocity.x += menu_synthesis_icon_orbit_params[1] /
                             (float)(*(int *)menu_synthesis_icon_path_frames);
            if (++e->frame > (*(int *)menu_synthesis_icon_path_frames))
                ++e->phase;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
extern const EffectVector synthesis_result_icon_position;
extern const EffectVector synthesis_result_icon_velocity;
void menu_synthesis_result_icon_spawn(item, kind) int item;
int kind;
{
    EffectVector position, velocity;
    EffectObject_s2 *object;
    position = synthesis_result_icon_position;
    velocity = synthesis_result_icon_velocity;
    if ((object = object_create_with_initializer(5, 0, 1)) != 0) {
        object->player = -1;
        object->callback = menu_synthesis_result_icon_tick;
        object->kind = kind;
        object->timer = item;
        menu_synthesis_result_icon_tick(object);
        render_spawn_owner_attachment(
            -1, object->pad64, object, *((AttachmentBank_s2 *)common_model_bank)->model,
            (short)menu_synthesis_icon_path_frames[0], 100, &position, &velocity);
    }
}
void menu_synthesis_particle_tick(register EffectObject_s2 *e)
{
    Vec3_s2
        reserve; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 3 words */
    int angle, degrees;
    float extent = 50.0f;
    register float circle;
    const EffectVector *scale;
    const Timing_s2 *key;
    const EffectVector *sc;
    switch ((circle = 360.0f, scale = menu_synthesis_particle_scales, e->phase)) {
    case 0:
        ++e->phase;
        e->visible = 1;
        e->flags = 31;
        e->priority = 33;
        e->scale = menu_unit_scale;
        model_bank_bind_part_origin(e->part[0], 3, 22, common_model_bank);
        e->part[0]->flags = 575;
        e->part[0]->scale = *(const EffectVector *)scale;
        e->part[0]->color = menu_highlight_color;
        e->part[0]->angle =
            (int)((float)(rand() % 8) * circle / 8.0f * 65536.0f / circle + 0.5f) & 65535;
        degrees = rand() % 32;
    degree_load:
        e->part[0]->position.x =
            math_sin_angle16(
                angle = (int)(((float)((degrees * 360) / 32) * 65536.0f) / circle + 0.5f) & 65535) *
            extent;
        e->part[0]->position.z = math_cos_angle16(angle) * extent;
        e->timer = (*(int *)menu_synthesis_particle_timer_base) + (rand() % 32) * 2048;
    case 1:
        e->velocity.x =
            ((menu_synthesis_particle_angle_range[1] - menu_synthesis_particle_angle_range[0]) /
             circle) *
            (float)e->frame / (float)((menu_synthesis_particle_timings[0].end * e->kind) / 60);
        e->rotation_y = (int)((-(math_sin_angle16(e->timer) * 32768.0f) + 1.0f) * e->velocity.x);
        if (rand() % 20 == 0)
            e->counter = 1 - e->counter;
        if (e->counter)
            e->timer = e->timer + menu_synthesis_particle_spin_step[0];
        else
            e->timer = e->timer - menu_synthesis_particle_spin_step[0];
        if (e->frame <=
            ((key = (const Timing_s2 *)(const char *)menu_synthesis_particle_timings)->end *
             e->kind) /
                60)
            e->position.y =
                ((float)e->frame * 240.0f) / (float)((key->end * e->kind) / 60) + extent;
        sc = (const EffectVector *)&scale[0].x;
        key = menu_synthesis_particle_timings;
        {
            int fr;
            register int k;
            fr = e->frame;
            k = e->kind;
            if (fr >= (key->grow_from * k) / 60 && fr <= (key->grow_to * k) / 60)
                interp_vec3_linear(&e->part[0]->scale, sc + 1, sc, e->frame,
                                   (key->grow_to * e->kind) / 60, (key->grow_from * e->kind) / 60);
        }
        key = menu_synthesis_particle_timings;
        {
            int fr, k;
            if ((fr = e->frame) >= (k = e->kind, (key->swell_from * k) / 60) &&
                fr <= (key->swell_to * k) / 60)
                interp_vec3_linear(&e->scale, scale + 3, scale + 2, e->frame,
                                   (key->swell_to * e->kind) / 60,
                                   (key->swell_from * e->kind) / 60);
        }
        key = menu_synthesis_particle_timings;
        {
            int fr = e->frame, k = e->kind;
            if (fr >= (key->light_from * k) / 60 && fr <= (key->light_to * k) / 60)
                interp_float4_linear(
                    &e->part[0]->color, &menu_highlight_color, menu_transparent_color, e->frame,
                    (key->light_to * e->kind) / 60, (key->light_from * e->kind) / 60);
        }
        {
            int fr, k;
            k = (fr = e->frame, e->kind);
            if (fr >= ((key = &menu_synthesis_particle_timings[0])->fade_from * k) / 60 &&
                fr <= (key->fade_to * k) / 60)
                interp_float4_linear(&e->part[0]->color, menu_transparent_color,
                                     &menu_highlight_color, e->frame, (key->fade_to * e->kind) / 60,
                                     (key->fade_from * e->kind) / 60);
        }
        if (++e->frame > (menu_synthesis_particle_timings[0].end * e->kind) / 60)
            ++e->phase;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
extern const EffectVector menu_synthesis_particle_starts[2];
void menu_synthesis_particle_spawn(side, kind) int side;
int kind;
{
    EffectObject_s2 *object;
    const EffectVector *start;
    if ((object = object_create_with_initializer(5, 0, 1)) != 0) {
        object->player = -1;
        object->callback = menu_synthesis_particle_tick;
        object->kind = kind;
        start = menu_synthesis_particle_starts;
        if (side != 0)
            object->position = start[0];
        else
            object->position = start[1];
    }
}
#undef menu_highlight_color
#undef menu_transparent_color
#undef menu_unit_scale
/* ---- section 3: ui_spinning_burst.c ---- */
typedef ColorRgba Color_s3;
typedef struct {
    signed char flag;
    char pad1[5];
    short mask;
    char pad8[12];
    Color_s3 color;
    char pad36[88];
    int spin;
    char pad128[4];
    Vec3 scale;
} Part_s3;
typedef struct Obj_s3 Obj_s3;
struct Obj_s3 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj_s3 *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short timer, turn;
    char pad32[8];
    Vec3 position;
    char pad52[0xa8 - 52];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part_s3 *parts[1];
};
extern Vec3 ui_spinning_burst_scales[2];
extern int ui_spinning_burst_frames[7];
extern int ui_spinning_burst_spin_step[];
extern Vec3 ui_spinning_burst_positions[2];
#define menu_transparent_color (*(Color_s3 *)&menu_transparent_color)
#define menu_highlight_color (*(Color_s3 *)&menu_highlight_color)


void ui_spinning_burst_tick(Obj_s3 *e)
{
    Vec3
        unused_frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 29 words */
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->fade = 15;
        e->s169 = 33;
        model_bank_bind_single_part(e->parts[0], e->variant, 22, common_model_bank);
        e->parts[0]->mask = 543;
        e->parts[0]->scale = ui_spinning_burst_scales[0];
        e->parts[0]->color = menu_highlight_color;
        e->parts[0]->spin =
            (int)((float)(rand() % 8) * 360.0f / 8.0f * 65536.0f / 360.0f + 0.5f) & 0xffff;
    case 1:
        if (e->timer >= ui_spinning_burst_frames[1] && e->timer <= ui_spinning_burst_frames[2])
            interp_vec3_linear(&e->parts[0]->scale, &ui_spinning_burst_scales[1],
                               &ui_spinning_burst_scales[0], e->timer, ui_spinning_burst_frames[2],
                               ui_spinning_burst_frames[1]);
        if (e->turn)
            e->parts[0]->spin += ui_spinning_burst_spin_step[0];
        else
            e->parts[0]->spin -= ui_spinning_burst_spin_step[0];
        if (e->timer >= ui_spinning_burst_frames[3] && e->timer <= ui_spinning_burst_frames[4])
            interp_float4_linear(&e->parts[0]->color, &menu_highlight_color,
                                 &menu_transparent_color, e->timer, ui_spinning_burst_frames[4],
                                 ui_spinning_burst_frames[3]);
        if (e->timer >= ui_spinning_burst_frames[5] && e->timer <= ui_spinning_burst_frames[6])
            interp_float4_linear(&e->parts[0]->color, &menu_transparent_color,
                                 &menu_highlight_color, e->timer, ui_spinning_burst_frames[6],
                                 ui_spinning_burst_frames[5]);
        if (++e->timer > ui_spinning_burst_frames[0])
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_spinning_burst_spawn(variant, which) int variant;
int which;
{
    Obj_s3 *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = -1;
        o->callback = ui_spinning_burst_tick;
        o->variant = variant;
        if (which)
            o->position = ui_spinning_burst_positions[1];
        else
            o->position = ui_spinning_burst_positions[0];
    }
}
#undef menu_highlight_color
#undef menu_transparent_color
/* ---- section 4: ui_owner_pulse.c ---- */
typedef struct Model_s4 {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    Rgba colour;
    char pad24[4];
    float transform[16];
    void *anchor;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
} Model_s4;
typedef struct Obj_s4 Obj_s4;
struct Obj_s4 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj_s4 *);
    char pad8[8];
    Obj_s4 *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model_s4 *models[16];
};

extern int ui_owner_pulse_frames[8];
extern Vec3 ui_owner_pulse_scales[2];
#define menu_transparent_color (*(Rgba *)&menu_transparent_color)
#define menu_highlight_color (*(Rgba *)&menu_highlight_color)

/* Pulse attached to its owner: scale and colour windows from ui_owner_pulse_frames while the owner is in phase 2. */
void ui_owner_pulse_tick(Obj_s4 *e)
{
    if (e->owner->phase != 2) {
        e->phase = 99;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 0;
        model_bank_bind_single_part(e->models[0], 2, 22, common_model_bank);
        e->enabled = 0;
        e->flags = 15;
        e->kind = 33;
        e->models[0]->flags = 0x21f;
        audio_voice_play_announcer(10, 0);
    case 1:
        e->phase++;
    case 2:
        e->enabled = 1;
        if (e->timer >= ui_owner_pulse_frames[0] && e->timer <= ui_owner_pulse_frames[1]) {
            interp_vec3_linear(&e->models[0]->scale, &ui_owner_pulse_scales[1],
                               &ui_owner_pulse_scales[0], e->timer, ui_owner_pulse_frames[1],
                               ui_owner_pulse_frames[0]);
        }
        if (e->timer >= ui_owner_pulse_frames[4] && e->timer <= ui_owner_pulse_frames[5]) {
            interp_vec3_linear(&e->models[0]->scale, &ui_owner_pulse_scales[0],
                               &ui_owner_pulse_scales[1], e->timer, ui_owner_pulse_frames[5],
                               ui_owner_pulse_frames[4]);
        }
        if (e->timer >= ui_owner_pulse_frames[2] && e->timer <= ui_owner_pulse_frames[3]) {
            interp_float4_linear(&e->models[0]->colour, &menu_highlight_color,
                                 &menu_transparent_color, e->timer, ui_owner_pulse_frames[3],
                                 ui_owner_pulse_frames[2]);
        }
        if (e->timer >= ui_owner_pulse_frames[6] && e->timer <= ui_owner_pulse_frames[7]) {
            interp_float4_linear(&e->models[0]->colour, &menu_transparent_color,
                                 &menu_highlight_color, e->timer, ui_owner_pulse_frames[7],
                                 ui_owner_pulse_frames[6]);
        }
        if (e->timer < ui_owner_pulse_frames[7]) {
            e->timer++;
        }
        break;
    case 99:
        audio_voice_play_announcer(11, 0);
        object_destroy_and_unlink(e);
        break;
    }
}
#undef menu_highlight_color
#undef menu_transparent_color
/* ---- section 5: ui_timed_scale_banner.c ---- */
typedef ModelPart Model_s5;
typedef struct Obj_s5 Obj_s5;
struct Obj_s5 {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj_s5 *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj_s5 *owner;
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
    Model_s5 *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};

typedef ColorArgb Color4_s5;
extern Vec3 ui_timed_scale_banner_scales[3];
#define menu_unit_scale (*(Vec3 *)&menu_unit_scale)
#define menu_transparent_color (*(Color4_s5 *)&menu_transparent_color)
#define menu_highlight_color (*(Color4_s5 *)&menu_highlight_color)
extern int ui_timed_scale_banner_frames[5];
void ui_owner_pulse_create(owner) Obj_s5 *owner;
{
    Obj_s5 *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = -1;
        e->head.callback = (void *)ui_owner_pulse_tick;
        e->owner = owner;
    }
}
void ui_timed_scale_banner_tick(Obj_s5 *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_object_parts(e, 25, common_model_bank);
        e->enabled = 1;
        e->flags = 1055;
        e->kind = 33;
        e->scale = menu_unit_scale;
        if (e->variant)
            e->models[0]->active = 0;
        else
            e->models[1]->active = 0;
        e->timer = 0;
    case 1:
        if (e->timer >= ui_timed_scale_banner_frames[1] &&
            e->timer <= ui_timed_scale_banner_frames[2]) {
            interp_float4_linear((Color4_s5 *)&e->alpha, &menu_highlight_color,
                                 &menu_transparent_color, e->timer, ui_timed_scale_banner_frames[2],
                                 ui_timed_scale_banner_frames[1]);
            interp_vec3_linear(&e->scale, &ui_timed_scale_banner_scales[1],
                               &ui_timed_scale_banner_scales[0], e->timer,
                               ui_timed_scale_banner_frames[2], ui_timed_scale_banner_frames[1]);
        }
        if (e->timer >= ui_timed_scale_banner_frames[3] &&
            e->timer <= ui_timed_scale_banner_frames[4]) {
            interp_float4_linear((Color4_s5 *)&e->alpha, &menu_transparent_color,
                                 &menu_highlight_color, e->timer, ui_timed_scale_banner_frames[4],
                                 ui_timed_scale_banner_frames[3]);
            interp_vec3_linear(&e->scale, &ui_timed_scale_banner_scales[2],
                               &ui_timed_scale_banner_scales[1], e->timer,
                               ui_timed_scale_banner_frames[4], ui_timed_scale_banner_frames[3]);
        }
        if (e->timer < ui_timed_scale_banner_frames[0])
            e->timer++;
        else
            e->phase = 99;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}
void ui_timed_scale_banner_create(owner, variant) Obj_s5 *owner;
int variant;
{
    Obj_s5 *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(25, common_model_bank))) != 0) {
        e->id = -1;
        e->head.callback = ui_timed_scale_banner_tick;
        e->variant = variant;
        e->owner = owner;
    }
}
#undef menu_highlight_color
#undef menu_transparent_color
#undef menu_unit_scale
/* ---- section 6: ui_banner_fade.c ---- */
typedef ModelPart Model_s6;
typedef struct Obj_s6 Obj_s6;
struct Obj_s6 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj_s6 *);
    char pad8[8];
    Obj_s6 *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model_s6 *models[16];
};

#define menu_unit_scale (*(Vec3 *)&menu_unit_scale)
#define menu_transparent_color (*(Rgba *)&menu_transparent_color)
#define menu_highlight_color (*(Rgba *)&menu_highlight_color)

/* Banner that fades in over the first 60 frames and out over the next 60. */
void ui_banner_fade_tick(Obj_s6 *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_single_part(e->models[0], 4, 22, common_model_bank);
        e->enabled = 1;
        e->flags = 0x21f;
        e->kind = 33;
        e->scale = menu_unit_scale;
        audio_voice_play_announcer(27, 0);
    case 1:
        if (e->timer >= 0 && e->timer <= 59) {
            interp_float4_linear(&e->colour, &menu_highlight_color, &menu_transparent_color,
                                 e->timer, 60, 0);
        }
        if (e->timer >= 61 && e->timer <= 120) {
            interp_float4_linear(&e->colour, &menu_transparent_color, &menu_highlight_color,
                                 e->timer, 120, 60);
        }
        if (++e->timer > 120) {
            e->phase = 99;
        }
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_banner_create(owner) Obj_s6 *owner;
{
    Obj_s6 *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = -1;
        o->callback = ui_banner_fade_tick;
        o->owner = owner;
    }
}
#undef menu_highlight_color
#undef menu_transparent_color
#undef menu_unit_scale
/* ---- section 7: ui_growing_banner.c ---- */
typedef ModelPart Model_s7;
typedef struct Obj_s7 Obj_s7;
struct Obj_s7 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj_s7 *);
    char pad8[8];
    Obj_s7 *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Rgba colour;
    int model_count;
    Model_s7 *models[16];
};
extern Obj_s7 *ui_growing_banner_current;
#define current_banner_s7 ui_growing_banner_current

#define menu_highlight_color (*(Rgba *)&menu_highlight_color)
extern Vec3 ui_growing_banner_scales[2];

void ui_growing_banner_tick(Obj_s7 *e)
{
    switch (e->phase) {
    case 0:
        model_bank_bind_object_parts(e, 52, common_model_bank);
        e->enabled = 1;
        e->flags = 0x21f;
        e->kind = 33;
        e->colour = menu_highlight_color;
        e->phase++;
    case 1:
        if (e->timer >= 0 && e->timer <= 240) {
            interp_vec3_linear(&e->scale, &ui_growing_banner_scales[1],
                               &ui_growing_banner_scales[0], e->timer, 240, 0);
        }
        if (++e->timer > 240) {
            e->phase++;
        }
        return;
    case 2:
        return;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void ui_growing_banner_close(void)
{
    Obj_s7 *banner = current_banner_s7;
    banner->phase = 99;
}

void ui_growing_banner_create(owner) Obj_s7 *owner;
{
    Obj_s7 *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->id = -1;
        o->callback = ui_growing_banner_tick;
        o->owner = owner;
        current_banner_s7 = o;
    }
}
#undef menu_highlight_color
/* ---- section 8: effect_random_model_blink.c ---- */
typedef struct Model_s8 {
    signed char active;
    char pad1[5];
    short flags;
    char pad8[12];
    Rgba color;
    char pad24[84];
    Ang3 rotation;
    Vec3 scale;
} Model_s8;
typedef struct Obj_s8 Obj_s8;
struct Obj_s8 {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj_s8 *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj_s8 *owner;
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
    Model_s8 *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};
#define menu_unit_scale (*(Vec3 *)&menu_unit_scale)
#define menu_transparent_color (*(Rgba *)&menu_transparent_color)
#define menu_highlight_color (*(Rgba *)&menu_highlight_color)
void effect_tick_random_model_blink(Obj_s8 *e)
{
    Model_s8 *m;
    if (e->owner->frame >= 500)
        e->phase = 99;
    switch (e->phase) {
    case 0: {
        Model_s8 *first, *second;
        e->phase++;
        e->subphase = 0;
        e->timer = 0;
        e->frame = 0;
        e->delay = rand() % 2;
        model_bank_bind_object_parts(e, 24, common_model_bank);
        e->enabled = 0;
        e->flags = 31;
        e->kind = 33;
        e->scale = menu_unit_scale;
        first = e->models[0];
        second = e->models[1];
        first->flags = 527;
        second->flags = 527;
    }
    case 1:
        e->phase++;
    case 2:
        if (e->timer % 8 == 0) {
            switch (rand() % 3) {
            case 0:
                break;
            case 1:
                audio_voice_play_announcer(17, 0);
                break;
            case 2:
                audio_voice_play_announcer(18, 0);
                break;
            }
        }
        e->enabled = 1;
        if (e->subphase == 2) {
            if (rand() % 4 == 0) {
                e->subphase = 0;
                e->delay = rand() % 2;
            }
        }
        if (e->delay)
            m = e->models[0];
        else
            m = e->models[1];
        switch (e->subphase) {
        case 0:
            if (e->frame <= 6)
                interp_float4_linear(&m->color, &menu_highlight_color, &menu_transparent_color,
                                     e->frame, 6, 0);
            else {
                e->frame = 0;
                e->subphase++;
            }
            break;
        case 1:
            if (e->frame <= 10)
                interp_float4_linear(&m->color, &menu_transparent_color, &menu_highlight_color,
                                     e->frame, 10, 0);
            else {
                e->frame = 0;
                e->subphase++;
            }
            break;
        }
        e->frame++;
        e->timer++;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}
#undef menu_highlight_color
#undef menu_transparent_color
#undef menu_unit_scale
/* ---- section 9: effect_owner_model_blink.c ---- */
typedef ModelPart Model_s9;
typedef struct Obj_s9 Obj_s9;
struct Obj_s9 {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj_s9 *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj_s9 *owner;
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
    char padae[18];
    int model_count;
    Model_s9 *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};

#define menu_unit_scale (*(Vec3 *)&menu_unit_scale)
void effect_spawn_owner_model24(owner) Obj_s9 *owner;
{
    Obj_s9 *e;
    int count = model_bank_get_part_count(24, common_model_bank);
    if ((e = object_create_with_initializer(5, 1, count)) != 0) {
        e->id = -1;
        e->head.callback = (void *)effect_tick_random_model_blink;
        e->owner = owner;
    }
}
void effect_tick_three_frame_blink(Obj_s9 *e)
{
    Model_s9 *model;
    if (e->owner->frame >= 900)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 0;
        model_bank_bind_object_parts(e, 23, common_model_bank);
        e->enabled = 0;
        e->flags = 31;
        e->kind = 33;
        e->scale = menu_unit_scale;
        model = e->models[0];
        model->active = 0;
        model = e->models[1];
        model->active = 0;
        model = e->models[2];
        model->active = 0;
    case 1:
        e->phase++;
    case 2:
        e->enabled = 1;
        if (e->timer % 12 == 0) {
            e->models[0]->active = 1;
            e->models[1]->active = 0;
            e->models[2]->active = 0;
        }
        if (e->timer % 12 == 4) {
            e->models[0]->active = 0;
            e->models[1]->active = 1;
            e->models[2]->active = 0;
        }
        if (e->timer % 12 == 8) {
            e->models[0]->active = 0;
            e->models[1]->active = 0;
            e->models[2]->active = 1;
        }
        e->timer++;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_three_frame_blink(owner) Obj_s9 *owner;
{
    Obj_s9 *e;
    int count = model_bank_get_part_count(23, common_model_bank);
    if ((e = object_create_with_initializer(5, 1, count)) != 0) {
        e->id = -1;
        e->head.callback = effect_tick_three_frame_blink;
        e->owner = owner;
    }
}
#undef menu_unit_scale
/* ---- section 10: ren.c ---- */
typedef ColorRgba Color_s10;
typedef struct Model_s10 {
    signed char active;
    char pad1[5];
    short flags;
    void *mesh;
    char pad0c[96];
    Vec3 base_scale;
    Ang3 rotation;
    char pad84[12];
    Vec3 scale;
} Model_s10;
typedef struct Obj_s10 Obj_s10;
struct Obj_s10 {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj_s10 *);
    char pad8[8];
    Obj_s10 *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[92];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color_s10 color;
    char padc0[4];
    Model_s10 *models[7];
};

#define menu_unit_scale (*(Vec3 *)&menu_unit_scale)
#define menu_transparent_color (*(Color_s10 *)&menu_transparent_color)
#define menu_highlight_color (*(Color_s10 *)&menu_highlight_color)
extern char synthesis_pattern_uv_scroll[];
extern char synthesis_glow_uv_scroll[];
extern float synthesis_machine_jiggle[3];
extern int synthesis_result_delay_range[2];
extern int synthesis_result_banner_timing[6];
extern Obj_s10 *menu_synthesis_models[2];
extern int shop_mix_slot_items[3];
extern int shop_mix_result_kind;
extern int minigame_quiz_active;
void effect_owner_pattern_parts_tick(Obj_s10 *e)
{
    char *pattern;
    if (e->owner->phase != 2)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_object_parts(e, 33, common_model_bank);
        e->enabled = 0;
        e->flags = 31;
        e->kind = 33;
        e->scale = menu_unit_scale;
        e->models[0]->scale = e->models[0]->base_scale;
        e->models[1]->scale = e->models[1]->base_scale;
    case 1:
        e->phase++;
    case 2:
        e->enabled = 1;
        mesh_shift_uv_with_wrap(e->models[0]->mesh, pattern = synthesis_pattern_uv_scroll);
        mesh_shift_uv_with_wrap(e->models[1]->mesh, pattern);
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_owner_pattern_parts_spawn(Obj_s10 *owner)
{
    Obj_s10 *e;
    int count = model_bank_get_part_count(33, common_model_bank);
    if ((e = object_create_with_initializer(5, 1, count)) != 0) {
        e->id = -1;
        e->callback = effect_owner_pattern_parts_tick;
        e->owner = owner;
    }
}
void menu_synthesis_scrolling_glow_tick(Obj_s10 *e)
{
    int t;
    if (e->owner->phase != 2)
        e->phase = 99;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 0;
        model_bank_bind_object_parts(e, 32, common_model_bank);
        e->enabled = 0;
        e->flags = 543;
        e->kind = 33;
        e->scale = menu_unit_scale;
        e->models[0]->scale = e->models[0]->base_scale;
        e->models[1]->scale = e->models[1]->base_scale;
        e->models[2]->scale = e->models[2]->base_scale;
        e->models[3]->scale = e->models[3]->base_scale;
        e->models[4]->scale = e->models[4]->base_scale;
        e->models[5]->scale = e->models[5]->base_scale;
        e->models[6]->scale = e->models[6]->base_scale;
    case 1:
        e->phase++;
    case 2:
        e->enabled = 1;
        if (e->timer < 100)
            interp_float4_linear(&e->color, &menu_highlight_color, &menu_transparent_color,
                                 e->timer, 100, 0);
        mesh_shift_uv_with_wrap(e->models[0]->mesh, synthesis_glow_uv_scroll);
        mesh_shift_uv_with_wrap(e->models[1]->mesh, synthesis_glow_uv_scroll + 24);
        mesh_shift_uv_with_wrap(e->models[2]->mesh, synthesis_glow_uv_scroll + 48);
        mesh_shift_uv_with_wrap(e->models[3]->mesh, synthesis_glow_uv_scroll + 72);
        mesh_shift_uv_with_wrap(e->models[4]->mesh, synthesis_glow_uv_scroll + 96);
        mesh_shift_uv_with_wrap(e->models[4]->mesh, synthesis_glow_uv_scroll + 120);
        mesh_shift_uv_with_wrap(e->models[4]->mesh, synthesis_glow_uv_scroll + 144);
        t = e->timer;
        if (t >= 101 && t <= 200)
            interp_float4_linear(&e->color, &menu_transparent_color, &menu_highlight_color,
                                 e->timer, 200, 100);
        if (e->timer < 200)
            e->timer++;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}
void menu_synthesis_scrolling_glow_spawn(Obj_s10 *owner)
{
    Obj_s10 *e;
    int count = model_bank_get_part_count(32, common_model_bank);
    if ((e = object_create_with_initializer(5, 1, count)) != 0) {
        e->id = -1;
        e->callback = menu_synthesis_scrolling_glow_tick;
        e->owner = owner;
    }
}
#define ANGLE_s10(deg) ((int)((deg)*65536.0f / 360.0f + 0.5f) & 0xffff)
#define JIGGLE_s10(mm, k)                                                                \
    r = rand() % 16;                                                                     \
    m = (mm);                                                                            \
    m->base_scale = m->scale;                                                            \
    m->base_scale.x += math_cos_angle16(a = ANGLE_s10((float)r * 360.0f / 16.0f)) * (k); \
    m->base_scale.y += math_sin_angle16(a) * (k);
#define REST_s10(m) ((m)->base_scale = (m)->scale)
void menu_synthesis_machine_model_tick(Obj_s10 *e)
{
    int r;
    Model_s10 *m;
    int a;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 0;
        model_bank_bind_object_parts(e, 20, common_model_bank);
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->scale = menu_unit_scale;
        m = e->models[0];
        m->scale = m->base_scale;
        m = e->models[1];
        m->scale = m->base_scale;
        m = e->models[2];
        m->scale = m->base_scale;
        m = e->models[3];
        m->scale = m->base_scale;
        m = e->models[5];
        m->scale = m->base_scale;
        m = e->models[4];
        m->scale = m->base_scale;
        m = e->models[6];
        m->scale = m->base_scale;
        break;
    case 1:
        break;
    case 2:
        JIGGLE_s10(e->models[3], synthesis_machine_jiggle[0]);
        JIGGLE_s10(e->models[5], synthesis_machine_jiggle[0]);
        JIGGLE_s10(e->models[4], synthesis_machine_jiggle[0]);
        JIGGLE_s10(e->models[6], synthesis_machine_jiggle[0]);
        break;
    case 3:
        JIGGLE_s10(e->models[3], synthesis_machine_jiggle[1]);
        JIGGLE_s10(e->models[5], synthesis_machine_jiggle[1]);
        JIGGLE_s10(e->models[4], synthesis_machine_jiggle[1]);
        JIGGLE_s10(e->models[6], synthesis_machine_jiggle[1]);
        break;
    case 4:
        JIGGLE_s10(e->models[3], synthesis_machine_jiggle[0]);
        JIGGLE_s10(e->models[5], synthesis_machine_jiggle[0]);
        JIGGLE_s10(e->models[4], synthesis_machine_jiggle[0]);
        JIGGLE_s10(e->models[6], synthesis_machine_jiggle[0]);
        JIGGLE_s10(e->models[1], synthesis_machine_jiggle[2]);
        JIGGLE_s10(e->models[2], synthesis_machine_jiggle[2]);
        break;
    case 5:
        e->phase++;
        e->subphase = 0;
    case 6:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->frame = 0;
            REST_s10(e->models[3]);
            REST_s10(e->models[5]);
            REST_s10(e->models[4]);
            REST_s10(e->models[6]);
            REST_s10(e->models[1]);
            REST_s10(e->models[2]);
        case 1:
            m = e->models[1];
            m->rotation.x = ANGLE_s10((float)e->frame * 90.0f / 60.0f);
            if (++e->frame > 60) {
                e->subphase++;
                camera_all_slots_start_shake(2, 20, 256, 30, 0);
                audio_voice_play_announcer(13, 0);
            }
            break;
        case 2:
            break;
        }
        break;
    case 7:
        e->phase++;
        e->subphase = 0;
    case 8:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->frame = 0;
        case 1:
            m = e->models[1];
            m->rotation.x = ANGLE_s10(90.0f - (float)e->frame * 90.0f / 60.0f);
            if (++e->frame > 60) {
                e->subphase++;
                camera_all_slots_start_shake(2, 20, 256, 30, 0);
                audio_voice_play_announcer(13, 0);
            }
            break;
        case 2:
            break;
        }
        break;
    case 11:
        e->phase++;
        e->subphase = 0;
    case 12:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->frame = 0;
            REST_s10(e->models[3]);
            REST_s10(e->models[5]);
            REST_s10(e->models[4]);
            REST_s10(e->models[6]);
            REST_s10(e->models[1]);
            REST_s10(e->models[2]);
        case 1:
            m = e->models[2];
            m->rotation.y = ANGLE_s10((float)e->frame * 90.0f / 30.0f);
            if (++e->frame > 30)
                e->subphase++;
            break;
        case 2:
            break;
        }
        break;
    case 13:
        e->phase++;
        e->subphase = 0;
    case 14:
        switch (e->subphase) {
        case 0:
            e->subphase++;
            e->frame = 0;
        case 1:
            m = e->models[2];
            m->rotation.y = ANGLE_s10(90.0f - (float)e->frame * 90.0f / 30.0f);
            if (++e->frame > 30)
                e->subphase++;
            break;
        case 2:
            break;
        }
        break;
    case 10:
        object_destroy_and_unlink(e);
        break;
    case 20:
        e->phase = 0;
        e->enabled = 1;
        break;
    case 30:
        e->enabled = 0;
        break;
    case 99:
        e->phase = 10;
        break;
    }
}
void *menu_synthesis_machine_model_spawn(void)
{
    Obj_s10 *e;
    int count = model_bank_get_part_count(20, common_model_bank);
    if ((e = object_create_with_initializer(5, 1, count)) != 0) {
        e->id = -1;
        e->callback = menu_synthesis_machine_model_tick;
        return e;
    }
    return 0;
}
void menu_synthesis_base_model_tick(Obj_s10 *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        model_bank_bind_object_parts(e, 21, common_model_bank);
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->scale = menu_unit_scale;
        break;
    case 1:
    case 2:
        break;
    case 10:
        object_destroy_and_unlink(e);
        break;
    case 20:
        e->phase = 0;
        e->enabled = 1;
        break;
    case 30:
        e->enabled = 0;
        break;
    case 99:
        e->phase = 10;
        break;
    }
}
void *menu_synthesis_base_model_spawn(void)
{
    Obj_s10 *e;
    int count = model_bank_get_part_count(21, common_model_bank);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        e->id = -1;
        e->callback = menu_synthesis_base_model_tick;
        return e;
    }
    return 0;
}
void menu_synthesis_result_sequence_tick(Obj_s10 *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        menu_synthesis_models[0] = menu_synthesis_machine_model_spawn();
        menu_synthesis_models[1] = menu_synthesis_base_model_spawn();
        break;
    case 1:
        break;
    case 2:
        if (e->frame == 0) {
            effect_owner_pattern_parts_spawn(e);
            menu_synthesis_preview_item_spawn(e, shop_mix_slot_items[0], 0);
            menu_synthesis_preview_item_spawn(e, shop_mix_slot_items[1], 1);
        }
        if (e->frame == 0) {
            audio_voice_play_announcer(32, 0);
            audio_fade_effect_channel(32, 1, 1);
            menu_synthesis_models[0]->phase = 2;
        }
        if (e->frame == 1)
            audio_fade_effect_channel(32, 32, 40);
        if (e->frame == 40)
            audio_fade_effect_channel(32, 64, 1);
        if (e->frame >= 60 && e->frame <= 200) {
            if (e->frame == 60)
                audio_voice_play_announcer(8, 0);
            if (e->frame == 200)
                audio_voice_play_announcer(9, 0);
            if (e->frame % 40 == 0) {
                ui_spinning_burst_spawn(0, 0);
                ui_spinning_burst_spawn(0, 1);
            }
        }
        if (shop_mix_slot_items[2] != -1) {
            if (e->frame == 120)
                menu_synthesis_result_icon_spawn(shop_mix_slot_items[2], 0);
            if (e->frame == 124)
                menu_synthesis_result_icon_spawn(shop_mix_slot_items[2], 1);
            if (e->frame == 128)
                menu_synthesis_result_icon_spawn(shop_mix_slot_items[2], 2);
            if (e->frame == 132)
                menu_synthesis_result_icon_spawn(shop_mix_slot_items[2], 3);
        }
        if (e->frame == 120)
            ui_owner_pulse_create(e);
        if (e->frame == 140)
            menu_synthesis_models[0]->phase = 3;
        if (e->frame >= 140 && e->frame <= 300)
            if (e->frame % 2 == 0) {
                menu_synthesis_particle_spawn(0, 60);
                menu_synthesis_particle_spawn(1, 60);
            }
        if (shop_mix_slot_items[2] != -1) {
            if (e->frame == 220)
                menu_synthesis_models[0]->phase = 11;
            if (e->frame == 280)
                menu_synthesis_models[0]->phase = 13;
        }
        if (e->frame == 320)
            menu_synthesis_models[0]->phase = 4;
        if (e->frame == 300) {
            effect_spawn_three_frame_blink(e);
            effect_spawn_owner_model24(e);
            effect_spawn_owner_model24(e);
        }
        if (e->frame >= synthesis_result_banner_timing[0] &&
            e->frame <= synthesis_result_banner_timing[1]) {
            if (e->frame % synthesis_result_banner_timing[2] == synthesis_result_banner_timing[3])
                ui_timed_scale_banner_create(e, 0);
            if (e->frame % synthesis_result_banner_timing[4] == synthesis_result_banner_timing[5])
                ui_timed_scale_banner_create(e, 1);
        }
        if (e->frame >= synthesis_result_banner_timing[0] &&
            e->frame <= synthesis_result_banner_timing[1]) {
            e->delay = synthesis_result_delay_range[0] +
                       (synthesis_result_delay_range[1] - synthesis_result_delay_range[0]) *
                           (e->frame - synthesis_result_banner_timing[0]) /
                           synthesis_result_banner_timing[1];
            if (e->frame == synthesis_result_banner_timing[0])
                audio_voice_play_announcer(16, 0);
            if ((e->frame - synthesis_result_banner_timing[0]) % e->delay == 0) {
                if (rand() % 16 == 0)
                    audio_voice_play_announcer(16, 0);
                else
                    audio_voice_play_announcer(15, 0);
            }
        }
        if (e->frame == 530)
            ui_banner_create(e);
        if (e->frame == 550) {
            audio_voice_play_announcer(22, 0);
            menu_synthesis_models[0]->phase = 5;
            audio_fade_effect_channel(32, 0, 1);
        }
        if (e->frame == 700)
            ui_growing_banner_create(e);
        if (e->frame == 700)
            menu_synthesis_scrolling_glow_spawn(e);
        switch (shop_mix_result_kind) {
        case 0:
            if (e->frame == 670) {
                if (shop_mix_result_items[0] != -1)
                    menu_synthesis_result_item_spawn(e, shop_mix_result_items[0], 0);
                if (shop_mix_result_items[1] != -1)
                    menu_synthesis_result_item_spawn(e, shop_mix_result_items[1], 1);
                if (shop_mix_result_items[2] != -1)
                    menu_synthesis_result_item_spawn(e, shop_mix_result_items[2], 2);
            }
            break;
        case 1:
            if (e->frame == 670)
                menu_synthesis_result_banner_spawn(e);
            break;
        case 2:
            if (e->frame == 670) {
                if (shop_mix_result_items[0] != -1)
                    menu_synthesis_result_reveal_spawn(e, 0);
                if (shop_mix_result_items[1] != -1)
                    menu_synthesis_result_reveal_spawn(e, 1);
                if (shop_mix_result_items[2] != -1)
                    menu_synthesis_result_reveal_spawn(e, 2);
            }
            break;
        }
        if (e->frame == 900)
            menu_synthesis_models[0]->phase = 7;
        if (e->frame < 2000)
            e->frame++;
        if (minigame_quiz_active == 1) {
            ui_growing_banner_close();
            e->phase = 1;
            audio_fade_effect_channel(32, 0, 1);
        }
        break;
    case 10:
        e->phase = 2;
        e->timer = 0;
        e->frame = 0;
        break;
    case 20:
        e->phase = 1;
        menu_synthesis_models[0]->phase = 20;
        menu_synthesis_models[1]->phase = 20;
        break;
    case 30:
        menu_synthesis_models[0]->phase = 30;
        menu_synthesis_models[1]->phase = 30;
        break;
    case 80:
        object_destroy_and_unlink(e);
        break;
    case 99:
        e->phase = 80;
        menu_synthesis_models[0]->phase = 99;
        menu_synthesis_models[1]->phase = 99;
        break;
    }
}
void *menu_synthesis_result_sequence_spawn(void)
{
    Obj_s10 *e;
    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->id = -1;
        e->callback = menu_synthesis_result_sequence_tick;
        return e;
    }
    return 0;
}
#undef menu_highlight_color
#undef menu_transparent_color
#undef menu_unit_scale
