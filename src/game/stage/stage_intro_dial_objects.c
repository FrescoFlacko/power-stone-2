/* @unit 0c0f94cc-0c0fa5dc @fill 00 -extra=a=400 */
#include "ps2_effect.h"
#include "ps2_math.h"
#include "ps2_main_state.h"
typedef Vec3 IntroVec;
typedef struct IntroPart {
    char pad0[108];
    IntroVec pos;
    char pad78[128 - 120];
    int angle;
} IntroPart;
typedef struct IntroLogo IntroLogo;
struct IntroLogo {
    signed char active, id;
    char pad2[2];
    void (*callback)(IntroLogo *);
    char pad8[12];
    signed char phase, subphase, sequence;
    char pad23[5];
    short timer, counter, count, step;
    char pad24[4];
    float x, y, z;
    char pad34[12];
    float scale_x, scale_y, fade;
    char pad4c[168 - 76];
    signed char visible, attr;
    char padaa[2];
    short mask;
    char padae[18];
    int model_count;
    IntroPart *models[4];
};
extern int common_model_bank;
extern unsigned char scene_state_mode7;
#define scene_state_mode7 \
    ((signed char *)&scene_state_mode7) /* this unit's view */ /* skip the intro animation */
extern unsigned char scene_state_mode8[]; /* intro finished */
extern IntroVec stage_intro_logo_positions[];
extern float math_sin_angle16(int);
extern void object_destroy_and_unlink(void *);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_single_part(void *, int, int, int);
extern void stage_anchored_model_spawn();
extern void *stage_periodic_flash_spawn();
extern void stage_glow_flash_overlay_spawn();
void stage_dial_spawn(void);

/* Intro logo: grow in, wobble its scale with a decaying sine, then spawn the stage objects;
   the second model swings back and forth meanwhile. */
void stage_intro_logo_tick(IntroLogo *e)
{
    float f;

    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->sequence = 0;
        e->visible = 1;
    case 1:
        if (scene_state_mode7[0] && e->subphase < 16)
            e->subphase = 16;
        switch (e->subphase) {
        case 0:
            e->timer = 60;
            e->subphase++;
        case 1:
            e->timer--;
            e->scale_x = (float)e->timer * 0.25f + 1.0f;
            e->x = (float)e->timer / 60.0f * 2.8125f;
            e->y = (float)e->timer / 60.0f * 4.5703125f;
            e->scale_x /= 128.0f;
            e->scale_y = e->scale_x;
            if (e->timer <= 0) {
                e->timer = 30;
                e->counter = 0;
                e->count = 120;
                e->subphase++;
                e->sequence = 1;
                e->step = 0xaaa;
            }
            break;
        case 2:
            e->timer--;
            e->counter++;
            e->count--;
            f = (float)e->count / 960.0f * math_sin_angle16(e->counter << 13);
            e->scale_x = f + 1.0f;
            e->scale_y = 1.0f - f;
            e->scale_x *= 0.0078125f;
            e->scale_y *= 0.0078125f;
            e->models[1]->pos.x = (float)e->timer / 30.0f * 3000.0f;
            if (e->timer > 0)
                break;
            e->timer = 30;
            e->subphase++;
            break;
        case 3:
            e->timer--;
            {
                int a = (int)((float)e->timer / 30.0f * 32768.0f);
                f = math_sin_angle16(a) * 0.5f;
            }
            e->scale_x = 1.0f - f;
            e->scale_y = f + 1.0f;
            e->scale_x *= 0.0078125f;
            e->scale_y *= 0.0078125f;
            if (e->timer > 0)
                break;
            e->timer = 60;
            e->counter = 0;
            e->subphase++;
            e->sequence = 1;
            e->step = 0xe38;
            break;
        case 4:
            e->timer--;
            e->counter++;
            f = (float)e->timer * 0.1f / 60.0f * math_sin_angle16(e->counter << 13);
            e->scale_x = f + 1.0f;
            e->scale_y = 1.0f - f;
            e->scale_x *= 0.0078125f;
            e->scale_y *= 0.0078125f;
            if (e->timer <= 30)
                e->subphase++;
            break;
        case 5:
            e->timer--;
            e->counter++;
            f = (float)e->timer * 0.1f / 60.0f * math_sin_angle16(e->counter << 13);
            e->scale_x = 1.0f - f;
            e->scale_y = f + 1.0f;
            e->scale_x *= 0.0078125f;
            e->scale_y *= 0.0078125f;
            e->y += 0.01875f;
            if (e->timer <= 0)
                goto done;
            break;
        case 16:
            e->x = 0.0f;
            e->y = 0.5625f;
            e->scale_x = 0.0078125f;
            e->scale_y = 0.0078125f;
            e->models[1]->pos.x = 0.0f;
            e->sequence = 1;
            e->step = 0;
        done:
            stage_anchored_model_spawn(e);
            stage_glow_flash_overlay_spawn(stage_periodic_flash_spawn(e));
            scene_state_mode8[0] = 1;
            stage_dial_spawn();
            e->subphase = 99;
            break;
        }
        switch (e->sequence) {
        case 0:
            e->models[2]->angle = 0x6aaa;
            e->step = 0;
        case 1:
            e->step -= 18;
            e->models[2]->angle += e->step;
            if (e->step <= -273) {
                e->step = -273;
                e->sequence++;
            }
            break;
        case 2:
            e->step += 18;
            e->models[2]->angle += e->step;
            if (e->step >= 273) {
                e->step = 273;
                e->sequence = 1;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

/* Spawn the intro logo and place its models from the position table. */
void stage_intro_logo_spawn(void)
{
    IntroLogo *e;
    int i;

    if ((e = object_create_with_initializer(8, 0, 3)) != 0) {
        for (i = 0; i < e->model_count; i++) {
            model_bank_bind_single_part(e->models[i], 0, i, common_model_bank);
            e->models[i]->pos = stage_intro_logo_positions[i];
        }
        e->id = -1;
        e->callback = stage_intro_logo_tick;
        e->x = 0.1875f;
        e->y = 0.3046875f;
        e->z = -5.0f;
        e->scale_x = e->scale_y = 0.125f;
        e->fade = 0.0015625f;
        e->mask = 31;
        e->attr = 33;
    }
}

#define Obj GlowObj
#define Part GlowPart
extern char stage_glow_pulse_uv_scroll[];
typedef struct Part {
    char pad0[6];
    unsigned short flags;
    int handle;
    char pad12[8];
    EffectColor color;
    char pad36[0x7c - 0x24];
    int angle;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id;
    char pad2[2];
    void (*callback)(Obj *);
    char pad8[8];
    Obj *owner;
    signed char phase, subphase, sequence, variant;
    char pad24[4];
    short timer, counter, count, step;
    char pad36[0xa4 - 36];
    char *target;
    signed char visible;
    unsigned char priority;
    char padaa[2];
    unsigned short flags;
    char padae[6];
    float scale_x, scale_y, scale_z;
    char padc0[8];
    Part *part_1, *part_2;
    char padd0[4];
    Part *glow, *tint;
};
extern EffectColor stage_glow_pulse_palette[2];
#define PALETTE stage_glow_pulse_palette
extern int common_model_bank;
extern void mesh_shift_uv_with_wrap(int, void *);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(void *, int, int);

void stage_glow_pulse_object_tick(Obj *e)
{
    float t;
    EffectColor *a, *b;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 255;
        e->counter = 60;
        e->count = 0;
        e->step = 0;
        e->subphase = 0;
        e->tint->flags |= 0x200;
        e->glow->flags |= 0x400;
        e->tint->color = PALETTE[0];
        e->glow->color.value[0] = 0.0f;
    }
    mesh_shift_uv_with_wrap(e->part_2->handle, (void *)stage_glow_pulse_uv_scroll);
    e->part_1->angle += 18;
    e->part_2->angle += 18;
    e->sequence = e->subphase;
    switch (e->subphase) {
    case 0:
        e->timer--;
        if (e->timer < 0) {
            e->timer = 0;
            e->subphase = 1;
        }
        break;
    case 1:
        e->timer += 8;
        e->glow->color.value[0] = (float)e->timer / 256.0f;
        if (e->timer >= 256) {
            e->glow->color.value[0] = 1.0f;
            e->timer = 256;
            e->subphase = 2;
        }
        break;
    case 2:
        e->timer -= 8;
        e->glow->color.value[0] = (float)e->timer / 256.0f;
        if (e->timer <= 0) {
            e->glow->color.value[0] = 0.0f;
            e->timer = e->counter;
            e->counter /= 2;
            if (e->counter < 20)
                e->counter = 90;
            e->subphase = 0;
        }
        break;
    }
    if (e->subphase != e->sequence) {
        if (e->subphase == 1)
            e->variant = 1;
    }
    switch (e->variant) {
    case 0:
        break;
    case 1:
        e->step += 3;
        if (e->step > 64)
            e->step = 64;
        t = (float)e->step / 64.0f;
        a = &PALETTE[0];
        b = &PALETTE[1];
        e->tint->color.value[1] = a->value[1] + (b->value[1] - a->value[1]) * t;
        e->tint->color.value[2] = a->value[2] + (b->value[2] - a->value[2]) * t;
        e->tint->color.value[3] = a->value[3] + (b->value[3] - a->value[3]) * t;
        if (e->step >= 64) {
            e->variant++;
            e->tint->color = *b;
        }
        break;
    default:
        e->step--;
        if (e->step < 0)
            e->step = 0;
        t = (float)e->step / 64.0f;
        a = &PALETTE[0];
        b = &PALETTE[1];
        e->tint->color.value[1] = a->value[1] + (b->value[1] - a->value[1]) * t;
        e->tint->color.value[2] = a->value[2] + (b->value[2] - a->value[2]) * t;
        e->tint->color.value[3] = a->value[3] + (b->value[3] - a->value[3]) * t;
        if (e->step <= 0) {
            e->variant = 0;
            e->tint->color = *a;
        }
        break;
    }
}

void stage_glow_pulse_object_spawn(void)
{
    Obj *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(3, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 3, common_model_bank);
        o->visible = 1;
        o->flags = 15;
        o->priority = 128;
        o->id = -1;
        o->callback = stage_glow_pulse_object_tick;
    }
}

void stage_model_phase_once_tick(Obj *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
    }
}

typedef struct {
    char pad[100];
    int anchor;
} Anchor;
extern unsigned char game_country_code;
void stage_anchored_model_spawn(Anchor *target)
{
    Obj *o;
    int n;
    if (game_country_code == 0)
        n = 4;
    else
        n = 5;
    if ((o = object_create_with_initializer(
             8, 0, model_bank_get_part_count(n, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, n, common_model_bank);
        o->visible = 1;
        o->flags = 15;
        o->priority = 128;
        o->id = -1;
        o->callback = stage_model_phase_once_tick;
        o->target = (char *)&target->anchor;
    }
}

void stage_glow_flash_scale_tick(Obj *e)
{
    Obj *p = e->owner;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->scale_x = e->scale_y = e->scale_z = 0.0f;
        e->timer = 30;
        e->visible = 0;
    }
    if (p->subphase != p->sequence) {
        if (p->subphase == 1) {
            e->visible = 1;
            e->subphase = 1;
        }
    }
    switch (e->subphase) {
    case 0:
        return;
    case 1:
        e->scale_x += 0.1f;
        if (!(1.0f > e->scale_x)) {
            e->scale_x = 1.0f;
            e->subphase++;
        }
        break;
    default:
        e->scale_x -= 0.022222222f;
        if (!(e->scale_x > 0.0f)) {
            e->scale_x = 0.0f;
            e->timer = 150;
            e->visible = e->subphase = 0;
        }
        break;
    }
    e->scale_y = e->scale_z = e->scale_x;
}
#undef Obj
#undef Part

#define Obj FlashObj
typedef struct Obj {
    unsigned char flags;
    signed char player;
    char pad2[2];
    void (*update)(struct Obj *);
    char pad8[8];
    struct Obj *owner;
    signed char phase, step, saved;
    char pad17[5];
    short timer, period, toggle, count;
    char pad24[0x40 - 0x24];
    float sx, sy, sz;
    char pad4c[0x64 - 0x4c];
    char pos64[0xa4 - 0x64];
    char *anchor;
    unsigned char visible, attr;
    char padaa[2];
    short mask;
    char padae[6];
    float fade, fade2, fade3;
    int model_count;
    void *models[4];
} Obj;
typedef struct {
    int index, resource;
} Pair;
extern const Pair stage_glow_flash_overlay_model;
extern int rand(void);

void stage_glow_flash_overlay_spawn(Obj *owner)
{
    Obj *e;
    struct {
        const Pair *a;
    } s;

    if ((e = object_create_with_initializer(8, 0, 1)) != 0) {
        s.a = &stage_glow_flash_overlay_model;
        model_bank_bind_single_part(e->models[0], s.a->index, s.a->resource, common_model_bank);
        e->visible = 1;
        e->mask = 0x20f;
        e->attr = 128;
        e->player = -1;
        e->update = (void (*)(Obj *))stage_glow_flash_scale_tick;
        e->anchor = owner->owner->pos64;
        e->owner = owner;
    }
}

void stage_periodic_flash_tick(Obj *e)
{
    int r;

    switch (e->phase) {
    case 0:
        e->phase++;
        e->fade = e->fade2 = e->fade3 = 0.0f;
        e->timer = 30;
    }
    e->saved = e->step;
    switch (e->step) {
    case 0:
        e->timer--;
        if (e->timer < 0) {
            r = rand() % 2;
            model_bank_bind_object_parts(e, r + 7, common_model_bank);
            if (r == 0) {
                e->toggle++;
                if (e->toggle & 1)
                    e->sx = -1.0f;
                else
                    e->sx = 1.0f;
            } else {
                e->count++;
                if (e->count & 1)
                    e->sx = -1.0f;
                else
                    e->sx = 1.0f;
            }
            e->timer = 0;
            e->step = 1;
            e->visible = 1;
        }
        break;
    case 1:
        e->timer += 64;
        e->fade = (float)e->timer / 256.0f;
        if (e->timer >= 256) {
            e->fade = 1.0f;
            e->timer = 256;
            e->step = 2;
        }
        e->fade2 = e->fade3 = e->fade;
        break;
    case 2:
        e->timer -= 8;
        e->fade = (float)e->timer / 256.0f;
        if (e->timer <= 0) {
            e->fade = 0.0f;
            e->timer = e->period;
            e->period /= 2;
            if (e->period < 20)
                e->period = 90;
            e->step = 0;
            e->visible = 0;
        }
        e->fade2 = e->fade3 = e->fade;
        break;
    }
}

void *stage_periodic_flash_spawn(Obj *owner)
{
    Obj *e;

    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(7, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 7, common_model_bank);
        e->visible = 1;
        e->mask = 0x21f;
        e->attr = 128;
        e->player = -1;
        e->update = stage_periodic_flash_tick;
        e->owner = owner;
        e->sx = e->sy = e->sz = 1.0f;
    }
    return e;
}
#undef Obj

typedef struct StageModel {
    signed char visible;
    char pad1[5];
    short mask;
    char pad8[12];
    EffectColor color;
    char pad24[112 - 36];
    float y;
    char pad74[120 - 116];
    int angle;
} StageModel;
typedef struct StageDial {
    char pad0[20];
    signed char phase, blink, change, shown, delay;
    char pad25[3];
    short timer, value, prev, last;
    char pad24[168 - 36];
    signed char visible, flags;
    char padaa[2];
    short mask;
    char padae[2];
    EffectColor scale;
    char padc0[4];
    StageModel *models[4];
} StageDial;
extern EffectColor stage_dial_clear_color, stage_dial_white;
extern EffectColor stage_dial_flash_colors[2];
extern int stage_dial_flash_frames[2];
extern int stage_dial_values[];
extern int menu_model_bank;
extern SceneState scene_state;
extern signed char game_settings;
extern unsigned int screen_clear_colors[3];
extern void interp_float4_linear(EffectColor *, EffectColor *, EffectColor *, int, int, int);
extern void heading_step_toward_angle(int *, int, int, int);
extern int main_network_status_ok(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_all_slots_reset_defaults(void);

/* Flash played when the dial changes: interpolate the scale color out, then back. */
void stage_dial_change_flash_tick(StageDial *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->mask = 0x60f;
        e->flags = 33;
        model_bank_bind_single_part(e->models[0], 0, 17, menu_model_bank);
    case 1:
        if (e->timer <= stage_dial_flash_frames[0]) {
            interp_float4_linear(&e->scale, &stage_dial_flash_colors[1],
                                 &stage_dial_flash_colors[0], e->timer, 2, 0);
            e->timer++;
        } else {
            e->phase++;
            e->timer = 0;
            break;
        }
        break;
    case 2:
        if (e->timer <= stage_dial_flash_frames[1]) {
            interp_float4_linear(&e->scale, &stage_dial_flash_colors[0],
                                 &stage_dial_flash_colors[1], e->timer, 8, 0);
            e->timer++;
        } else
            e->phase = 99;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

/* Spawn the dial change flash. */
void stage_dial_change_flash_spawn(void)
{
    IntroLogo *e;

    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        e->id = -1;
        e->callback = (void (*)(IntroLogo *))stage_dial_change_flash_tick;
    }
}

/* Stage dial: turn the needle toward the selected position, flash on a change and
   blink the label while the selection is locked. */
void stage_dial_tick(StageDial *e)
{
    int step, top, rate, v, n;

    if (game_settings == 0) {
        top = 8;
        step = -3640;
        rate = 455;
    } else {
        top = 7;
        step = -4096;
        rate = 512;
    }
    switch (e->phase) {
    case 0:
        e->phase++;
        e->visible = 1;
        e->mask = 15;
        model_bank_bind_single_part(e->models[0], 0, 6, menu_model_bank);
        e->models[0]->y = -115.0f;
        model_bank_bind_single_part(e->models[1], 0, 7, menu_model_bank);
        model_bank_bind_single_part(e->models[2], 0, 8, menu_model_bank);
        e->models[2]->mask = 1039;
        e->models[2]->color = stage_dial_clear_color;
        e->timer = 0;
        e->prev = -1;
        e->value = scene_state.selection;
        e->models[3]->angle = e->value * step;
        e->models[0]->angle = e->value * step;
    case 1:
        e->last = e->value;
        e->value = scene_state.selection;
        e->models[3]->angle = e->value * step;
        if (e->last == top && e->value == 0)
            e->models[0]->angle -= 0x8000;
        else if (e->last == 0 && e->value == top)
            e->models[0]->angle += 0x8000;
        heading_step_toward_angle(&e->models[0]->angle, e->models[3]->angle, e->models[0]->angle,
                                  rate);
        v = e->models[0]->angle - e->models[3]->angle;
        if ((unsigned short)v & 0x8000) {
            /* needle still behind the target: nothing to do */
        }
        switch (e->change) {
        case 0:
            if (e->value != e->shown) {
                e->change = 1;
                e->delay = 4;
            }
            break;
        case 1:
            if (--e->delay <= 0) {
                stage_dial_change_flash_spawn();
                e->change = 0;
                e->shown = e->value;
            }
            break;
        }
        switch (e->blink) {
        case 0:
            if (e->value != e->prev)
                e->blink = 1;
            else if (scene_state.locked != 0)
                e->blink = 16;
            break;
        case 1:
            interp_float4_linear(&e->models[2]->color, &stage_dial_white, &stage_dial_clear_color,
                                 e->timer, 8, 0);
            if (--e->timer < 0) {
                e->blink++;
                e->timer = 0;
            }
            break;
        case 2:
            e->blink++;
            e->prev = e->value;
            n = e->prev;
            if (n < 0)
                n = 0;
            if (n > 8)
                n = 8;
            v = stage_dial_values[n];
            if (v == 15 && game_settings == 0) {
                if (main_network_status_ok()) {
                    /* online: keep the network label */
                } else
                    v = 16;
            }
            model_bank_bind_single_part(e->models[2], 0, v, menu_model_bank);
            e->models[2]->mask = 1039;
        case 3:
            interp_float4_linear(&e->models[2]->color, &stage_dial_white, &stage_dial_clear_color,
                                 e->timer, 8, 0);
            if (e->value != e->prev)
                e->blink = 1;
            else if (scene_state.locked != 0)
                e->blink = 16;
            else if (++e->timer > 8) {
                e->blink = 0;
                e->timer = 8;
            }
            break;
        case 16:
            e->models[2]->color = stage_dial_white;
            e->models[2]->visible = 0;
            e->timer = 16;
            e->blink++;
        case 17:
            e->timer--;
            e->models[2]->visible = (e->timer & 4) >> 2;
            if (e->timer <= 0) {
                e->models[2]->color = stage_dial_white;
                e->models[2]->visible = 1;
                e->blink = 0;
            }
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}

/* Spawn the stage dial. */
void stage_dial_spawn(void)
{
    IntroLogo *e;

    if ((e = object_create_with_initializer(5, 0, 5)) != 0) {
        e->id = -1;
        e->callback = (void (*)(IntroLogo *))stage_dial_tick;
    }
}

/* Set the stage fog and light mode, then play the intro (skip == 0) or go straight to the dial. */
void stage_intro_setup(int skip)
{
    screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff212b33;
    stage_light_fog_apply_scene_mode(9, 0);
    camera_all_slots_reset_defaults();
    if (skip == 0) {
        stage_intro_logo_spawn();
        stage_glow_pulse_object_spawn();
    } else {
        scene_state_mode8[0] = 1;
        stage_dial_spawn();
    }
}
