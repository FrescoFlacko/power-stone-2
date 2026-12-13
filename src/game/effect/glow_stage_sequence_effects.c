/* @unit 0c0f6cac-0c0f78e8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
typedef ColorArgb Color4;
typedef struct Part {
    char pad0[6];
    short flags;
    char pad8[12];
    Color4 color;
} Part;
typedef struct Holder {
    char pad0[8];
    int key;
    char padc[96];
    float angle_f;
    char pad70[12];
    int angle;
    int angle2;
} Holder;
typedef struct Owner {
    char pad0[100];
    float x, y, z;
} Owner;
typedef struct Model {
    char pad0[0x6c];
    float pos[3];
} Model;
typedef struct {
    int kind;
    char data[28];
} SetItem;
typedef struct {
    SetItem *items;
    int count;
} ModelSet;
typedef struct {
    int a, b;
} Pair;
typedef struct Object {
    char pad0;
    signed char slot;
    char pad2[2];
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *parent;
    signed char state, phase, prev_phase, fade;
    char pad18[4];
    short timer, period, pad20, counter;
    char pad24[4];
    float x, y, z;
    char pad34[12];
    float sx, sy, sz;
    char pad4c[0xa4 - 0x4c];
    float *target;
    signed char visible;
    unsigned char alpha;
    char padaa[2];
    short layer;
    char padae[6];
    float scale, scale_y, scale_z;
    int nparts;
    struct Model *parts[1];
    Holder *spin_a;
    Holder *spin_b;
    char padd0[4];
    Part *glow;
    Part *body;
} Object;
extern ModelSet glow_stage_model_sets[];
extern Vec3 glow_stage_sequence_part_positions[];
extern Pair glow_attached_ring_model[];
extern unsigned char scene_state_mode7;
extern unsigned int screen_clear_colors[3];
extern void text_glyph_queue_string(void *, int);
extern int model_bank_bind_single_part(void *, int, int, int);
extern void object_destroy_and_unlink(Object *);
extern float math_sin_angle16(int);
extern int rand(void);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_all_slots_reset_defaults(void);
void glow_stage_sequence_tick(Object *o);
void glow_anchor_marker_spawn(Owner *owner);
void glow_spawn_attached_ring(Object *parent);
Object *glow_spawn_stage_flash(Object *parent);
void glow_pulse_effect_spawn(void);
extern Color4 glow_pulse_colors[];
extern char glow_pulse_uv_scroll[];
extern int common_model_bank;
extern char game_settings;
extern void mesh_shift_uv_with_wrap(int, char *);
extern int model_bank_get_part_count(int, int);
extern int model_bank_bind_object_parts(Object *, int, int);
extern Object *object_create_with_initializer(int, int, int);


void glow_load_stage_model_set(void)
{
    int k;
    int idx;
    int i;
    ModelSet *set;
    k = game_settings;
    if (k == 0 || k == 3 || k == 2 || k == 4)
        idx = 0;
    else
        idx = 1;
    for (i = 0; i < glow_stage_model_sets[idx].count; i++)
        text_glyph_queue_string(glow_stage_model_sets[idx].items[i].data,
                                glow_stage_model_sets[idx].items[i].kind);
}

void glow_stage_sequence_tick(Object *o)
{
    float s;
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
        o->prev_phase = 0;
        o->visible = 1;
    case 1:
        switch (o->phase) {
        case 0:
            o->timer = 60;
            o->phase++;
        case 1:
            o->timer--;
            o->sx = (float)o->timer * 0.25f + 1.0f;
            o->x = (float)o->timer / 60.0f * 2.8125f;
            o->y = (float)o->timer / 60.0f * 4.5703125f;
            o->sx /= 128.0f;
            o->sy = o->sx;
            if (o->timer <= 0) {
                o->timer = 30;
                o->period = 0;
                o->pad20 = 120;
                o->phase++;
                o->prev_phase = 1;
                o->counter = 2730;
            }
            break;
        case 2:
            o->timer--;
            o->period++;
            o->pad20--;
            s = (float)o->pad20 / 960.0f * math_sin_angle16(o->period << 13);
            o->sx = s + 1.0f;
            o->sy = 1.0f - s;
            o->sx *= 0.0078125f;
            o->sy *= 0.0078125f;
            o->spin_a->angle_f = (float)o->timer / 30.0f * 3000.0f;
            if (o->timer <= 0) {
                o->timer = 30;
                o->phase++;
            }
            break;
        case 3:
            o->timer--;
            s = math_sin_angle16((int)((float)o->timer / 30.0f * 32768.0f)) * 0.5f;
            o->sx = 1.0f - s;
            o->sy = s + 1.0f;
            o->sx *= 0.0078125f;
            o->sy *= 0.0078125f;
            if (o->timer <= 0) {
                o->timer = 60;
                o->period = 0;
                o->phase++;
                o->prev_phase = 1;
                o->counter = 3640;
            }
            break;
        case 4:
            o->timer--;
            o->period++;
            s = (float)o->timer * 0.1f / 60.0f * math_sin_angle16(o->period << 13);
            o->sx = s + 1.0f;
            o->sy = 1.0f - s;
            o->sx *= 0.0078125f;
            o->sy *= 0.0078125f;
            if (o->timer <= 30)
                o->phase++;
            break;
        case 5:
            o->timer--;
            o->period++;
            s = (float)o->timer * 0.1f / 60.0f * math_sin_angle16(o->period << 13);
            o->sx = 1.0f - s;
            o->sy = s + 1.0f;
            o->sx *= 0.0078125f;
            o->sy *= 0.0078125f;
            o->y += 0.01875f;
            if (o->timer <= 0) {
                glow_anchor_marker_spawn((Owner *)o);
                glow_spawn_attached_ring(glow_spawn_stage_flash(o));
                o->phase++;
            }
            break;
        }
        switch (o->prev_phase) {
        case 0:
            o->spin_b->angle2 = 27306;
            o->counter = 0;
        case 1:
            o->counter -= 18;
            o->spin_b->angle2 += o->counter;
            if (o->counter <= -273) {
                o->counter = -273;
                o->prev_phase++;
            }
            break;
        case 2:
            o->counter += 18;
            o->spin_b->angle2 += o->counter;
            if (o->counter >= 273) {
                o->counter = 273;
                o->prev_phase = 1;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void glow_spawn_stage_sequence(void)
{
    Object *o;
    int i;
    if ((o = object_create_with_initializer(8, 0, 3)) != 0) {
        for (i = 0; i < o->nparts; i++) {
            model_bank_bind_single_part(o->parts[i], 0, i, common_model_bank);
            *(Vec3 *)o->parts[i]->pos = glow_stage_sequence_part_positions[i];
        }
        o->slot = -1;
        o->update = glow_stage_sequence_tick;
        o->x = 0.1875f;
        o->y = 0.3046875f;
        o->z = -5.0f;
        o->sx = o->sy = 0.125f;
        o->sz = 0.00156250002f;
        o->layer = 31;
        o->alpha = 33;
    }
}

void glow_pulse_effect_update(Object *p)
{
    float t;
    Color4 *from, *to;
    switch (p->state) {
    case 0:
        p->state++;
        p->timer = 255;
        p->period = 60;
        p->pad20 = 0;
        p->counter = 0;
        p->phase = 0;
        p->body->flags |= 0x200;
        p->glow->flags |= 0x400;
        p->body->color = glow_pulse_colors[0];
        p->glow->color.a = 0.0f;
    }
    mesh_shift_uv_with_wrap(p->spin_b->key, glow_pulse_uv_scroll);
    p->spin_a->angle += 18;
    p->spin_b->angle += 18;
    p->prev_phase = p->phase;
    switch (p->phase) {
    case 0:
        p->timer--;
        if (p->timer < 0) {
            p->timer = 0;
            p->phase = 1;
        }
        break;
    case 1:
        p->timer += 16;
        p->glow->color.a = (float)p->timer / 256.0f;
        if (p->timer >= 256) {
            p->glow->color.a = 1.0f;
            p->timer = 256;
            p->phase = 2;
        }
        break;
    case 2:
        p->timer -= 5;
        p->glow->color.a = (float)p->timer / 256.0f;
        if (p->timer <= 0) {
            p->glow->color.a = 0.0f;
            p->timer = p->period;
            p->period /= 2;
            if (p->period < 20)
                p->period = 90;
            p->phase = 0;
        }
        break;
    }
    if (p->phase != p->prev_phase) {
        if (p->phase == 1)
            p->fade = 1;
    }
    switch (p->fade) {
    case 0:
        break;
    case 1:
        p->counter += 3;
        if (p->counter > 64)
            p->counter = 64;
        t = (float)p->counter / 64.0f;
        from = &glow_pulse_colors[0];
        to = &glow_pulse_colors[1];
        p->body->color.r = from->r + (to->r - from->r) * t;
        p->body->color.g = from->g + (to->g - from->g) * t;
        p->body->color.b = from->b + (to->b - from->b) * t;
        if (p->counter >= 64) {
            p->fade++;
            p->body->color = *to;
        }
        break;
    default:
        p->counter--;
        if (p->counter < 0)
            p->counter = 0;
        t = (float)p->counter / 64.0f;
        from = &glow_pulse_colors[0];
        to = &glow_pulse_colors[1];
        p->body->color.r = from->r + (to->r - from->r) * t;
        p->body->color.g = from->g + (to->g - from->g) * t;
        p->body->color.b = from->b + (to->b - from->b) * t;
        if (p->counter <= 0) {
            p->fade = 0;
            p->body->color = *from;
        }
        break;
    }
}

void glow_pulse_effect_spawn(void)
{
    Object *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(3, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 3, common_model_bank);
        o->visible = 1;
        o->layer = 15;
        o->alpha = 128;
        o->slot = -1;
        o->update = glow_pulse_effect_update;
    }
}

void glow_anchor_marker_start(Object *p)
{
    switch (p->state) {
    case 0:
        p->state++;
        break;
    }
}

void glow_anchor_marker_spawn(Owner *owner)
{
    int kind;
    Object *o;
    if (!game_settings)
        kind = 4;
    else
        kind = 5;
    if ((o = object_create_with_initializer(
             8, 0, model_bank_get_part_count(kind, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, kind, common_model_bank);
        o->visible = 1;
        o->layer = 15;
        o->alpha = 128;
        o->slot = -1;
        o->update = glow_anchor_marker_start;
        o->target = &owner->x;
    }
}

void glow_ring_scale_update(Object *p)
{
    Object *parent = p->parent;
    switch (p->state) {
    case 0:
        p->state++;
        p->scale = p->scale_y = p->scale_z = 0.0f;
        p->timer = 30;
        p->visible = 0;
    }
    if (parent->phase != parent->prev_phase) {
        if (parent->phase == 1) {
            p->visible = 1;
            p->phase = 1;
        }
    }
    switch (p->phase) {
    case 0:
        return;
    case 1:
        p->scale += 0.1f;
        if (p->scale >= 1.0f) {
            p->scale = 1.0f;
            p->phase++;
        }
        break;
    default:
        p->scale -= 0.022222223f;
        if (p->scale <= 0.0f) {
            p->scale = 0.0f;
            p->timer = 120;
            p->phase = 0;
            p->visible = 0;
        }
        break;
    }
    p->scale_y = p->scale_z = p->scale;
}

void glow_spawn_attached_ring(Object *parent)
{
    Object *o;
    Pair *p;
    if ((o = object_create_with_initializer(8, 0, 1)) != 0) {
        p = &glow_attached_ring_model[0];
        model_bank_bind_single_part(o->parts[0], (*((Pair(*)[1])p))[0].a, (*((Pair(*)[1])p))[0].b,
                                    common_model_bank);
        o->visible = 1;
        o->layer = 0x20f;
        o->alpha = 128;
        o->slot = -1;
        o->update = glow_ring_scale_update;
        o->target = &((Owner *)parent->parent)->x;
        o->parent = parent;
    }
}

void glow_stage_flash_tick(Object *p)
{
    int r;

    switch (p->state) {
    case 0:
        p->state++;
        p->scale = p->scale_y = p->scale_z = 0.0f;
        p->timer = 30;
    }
    p->prev_phase = p->phase;
    switch (p->phase) {
    case 0:
        p->timer--;
        if (p->timer >= 0)
            return;
        r = rand() % 2;
        model_bank_bind_object_parts(p, r + 7, common_model_bank);
        if (r == 0) {
            p->pad20++;
            if (p->pad20 & 1)
                p->sx = -1.0f;
            else
                p->sx = 1.0f;
        } else {
            p->counter++;
            if (p->counter & 1)
                p->sx = -1.0f;
            else
                p->sx = 1.0f;
        }
        p->timer = 0;
        p->phase = 1;
        p->visible = 1;
        return;
    case 1:
        p->timer += 64;
        p->scale = (float)p->timer / 256.0f;
        if (p->timer >= 256) {
            p->scale = 1.0f;
            p->timer = 256;
            p->phase = 2;
        }
        break;
    case 2:
        p->timer -= 8;
        p->scale = (float)p->timer / 256.0f;
        if (p->timer <= 0) {
            p->scale = 0.0f;
            p->timer = p->period;
            p->period /= 2;
            if (p->period < 20)
                p->period = 90;
            p->phase = 0;
            p->visible = 0;
        }
        break;
    default:
        return;
    }
    p->scale_y = p->scale_z = p->scale;
}

Object *glow_spawn_stage_flash(Object *parent)
{
    Object *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(7, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 7, common_model_bank);
        o->visible = 1;
        o->layer = 0x21f;
        o->alpha = 128;
        o->slot = -1;
        o->update = glow_stage_flash_tick;
        o->parent = parent;
        o->sx = o->sy = o->sz = 1.0f;
    }
    return o;
}

void glow_start_stage_sequence(void)
{
    switch (scene_state_mode7) {
    case 0:
        scene_state_mode7++;
        glow_spawn_stage_sequence();
        glow_pulse_effect_spawn();
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff212b33;
        stage_light_fog_apply_scene_mode(9, 0);
        camera_all_slots_reset_defaults();
        break;
    case 1:
        break;
    }
}
