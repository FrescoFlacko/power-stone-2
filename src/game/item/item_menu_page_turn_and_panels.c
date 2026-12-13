/* @unit 0c10f674-0c11296c @fill 00 -extra=a=400 */
#include "ps2_object.h"
#include "ps2_math.h"
#include "ps2_render.h"
typedef struct {
    int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o, p, q;
} F12;
typedef Rgba Color;
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    void *mesh;
    int frame, count;
    float alpha, red, green, blue;
    char pad24[68];
    int timer;
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char area[920];
} Model;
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
    Color colour;
    int model_count;
    struct {
        Model *m[16];
    } models;
};
typedef struct {
    void *mesh;
    char pad4[32];
    Vec3 position;
    Ang3 rotation;
} Part;
typedef struct {
    char pad0[492];
    Part *parts;
} Bank;

typedef struct {
    int slots[4];
    int counts[4];
    int saved[4];
    int previous, selection, timer, duration;
} Page;
extern Page *item_menu_page;
extern Bank *common_model_bank;
extern const Vec3 item_menu_page_turn_position[], item_menu_page_turn_part_x[],
    item_menu_page_turn_scale[], item_menu_page_turn_rotation[];
extern Vec3 item_menu_total_digit_positions[];
extern Color item_menu_fade_colors[2];
extern void *memcpy(void *, const void *, unsigned int);
extern int model_bank_bind_single_part(void *, int, int, void *);
extern void ui_object_apply_perspective_scale(void *), object_destroy_and_unlink(void *);
extern void interp_float4_linear(void *, const Color *, const Color *, int, int, int);
extern void *object_create_with_initializer(int, int, int);
extern int item_catalog_count_by_category(int);

void item_menu_page_turn_tick(Obj *e, int unused1, int unused2, int unused3)
{
    float w[8];
    Vec3 a, b, c, d;
    float t;
    float *v0, *v1, *v2, *v3, *dst, *p;
    int i, k0, k1, k2, k3;
    int *f;
    Model *m;
    Part *part;

    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->position = item_menu_page_turn_position[0];
        e->scale = item_menu_page_turn_scale[0];
        e->rotation = *(Ang3 *)&item_menu_page_turn_rotation[0];
        for (i = 0; i < 8; i++) {
            m = e->models.m[i];
            part = &common_model_bank->parts[i + 3];
            m->mesh = part->mesh;
            m->frame = 0;
            m->count = 0;
            m->timer = 0;
            m->position = part->position;
            m->rotation = part->rotation;
            memcpy((void *)((int)(m->area + 4) & ~7), m->mesh, 912);
            m->mesh = (void *)((int)(m->area + 4) & ~7);
            m->active = 0;
            m->flags = 15;
        }
        m = e->models.m[8];
        part = &common_model_bank->parts[10];
        m->mesh = part->mesh;
        m->frame = 0;
        m->count = 0;
        m->timer = 0;
        m->position = part->position;
        m->rotation = part->rotation;
        memcpy((void *)((int)(m->area + 4) & ~7), m->mesh, 912);
        m->mesh = (void *)((int)(m->area + 4) & ~7);
        m->active = 1;
        m->flags = 15;
        if (e->variant)
            e->models.m[8]->rotation.y = 0;
        else
            e->models.m[8]->position.x = item_menu_page_turn_part_x[0].x;
    case 1:
        p = dst = (float *)e->models.m[8]->mesh + 28;
        (void)((Vec3 *)dst)->x;
        switch (e->subphase) {
        case 0:
            k1 = k0 = 0;
            k2 = 1;
            k3 = 2;
            break;
        case 1:
            k0 = 1;
            k1 = 2;
            k2 = 3;
            k3 = 4;
            break;
        case 2:
            k0 = 2;
            k1 = 3;
            k2 = 4;
            k3 = 5;
            break;
        case 3:
            k0 = 3;
            k1 = 4;
            k2 = 5;
            k3 = 6;
            break;
        case 4:
            k0 = 4;
            k1 = 5;
            k2 = 6;
            k3 = 7;
            break;
        case 5:
            k0 = 5;
            k1 = 6;
            k2 = 7;
            k3 = 7;
            break;
        case 6:
            k0 = 6;
            k1 = 7;
            k2 = 7;
            k3 = 7;
            break;
        }
        v0 = (float *)((char *)e->models.m[k0]->mesh + 112);
        v1 = (float *)((char *)e->models.m[k1]->mesh + 112);
        v2 = (float *)((char *)e->models.m[k2]->mesh + 112);
        v3 = (float *)((char *)e->models.m[k3]->mesh + 112);
        (void)((Vec3 *)v1)->x;
        {
            int t;
            t += 1;
            t -= 1;
            (void)((F12 *)(t))->a;
            (void)((F12 *)(t))->b;
            (void)((F12 *)(t))->c;
            (void)((F12 *)(t))->d;
            (void)((F12 *)(t))->e;
            (void)((F12 *)(t))->f;
            (void)((F12 *)(t))->g;
            (void)((F12 *)(t))->h;
            (void)((F12 *)(t))->i;
            (void)((F12 *)(t))->j;
            (void)((F12 *)(t))->k;
            (void)((F12 *)(t))->l;
            (void)((F12 *)(t))->m;
            (void)((F12 *)(t))->n;
            (void)((F12 *)(t))->o;
            (void)((F12 *)(t))->p;
            (void)((F12 *)(t))->q;
        }
        {
            int u;
            u += 1;
            u -= 1;
            (void)((F12 *)(u))->a;
            (void)((F12 *)(u))->b;
            (void)((F12 *)(u))->c;
            (void)((F12 *)(u))->d;
            (void)((F12 *)(u))->e;
            (void)((F12 *)(u))->f;
            (void)((F12 *)(u))->g;
            (void)((F12 *)(u))->h;
            (void)((F12 *)(u))->i;
            (void)((F12 *)(u))->j;
            (void)((F12 *)(u))->k;
            (void)((F12 *)(u))->l;
            (void)((F12 *)(u))->m;
        }
        (void)((F12 *)(e))->a;
        (void)((F12 *)(e))->b;
        (void)((F12 *)(5))->a;
        for (i = 0; i < 40; i += 8) {
            a.x = v0[i];
            a.y = v0[i + 1];
            a.z = v0[i + 2];
            b.x = v1[i];
            b.y = v1[i + 1];
            b.z = v1[i + 2];
            c.x = v2[i];
            c.y = v2[i + 1];
            c.z = v2[i + 2];
            d.x = v3[i];
            d.y = v3[i + 1];
            d.z = v3[i + 2];
            if (!e->variant) {
                a.x *= -1.0f;
                b.x *= -1.0f;
                c.x *= -1.0f;
                d.x *= -1.0f;
            }
            t = (float)e->timer / 5.0f;
            w[4] = t * t * t;
            w[5] = t * t;
            w[6] = (1.0f - t) * (1.0f - t) * (1.0f - t);
            w[7] = (1.0f - t) * (1.0f - t);
            w[0] = w[6] * 0.16666667f;
            w[1] = w[4] * 0.5f - w[5] + 0.6666667f;
            w[2] = (w[5] - w[4] + t) * 0.5f + 0.16666667f;
            w[3] = w[4] * 0.16666667f;
            p[i] = w[0] * a.x + w[1] * b.x + w[2] * c.x + w[3] * d.x;
            p[i + 1] = w[0] * a.y + w[1] * b.y + w[2] * c.y + w[3] * d.y;
            p[i + 2] = w[0] * a.z + w[1] * b.z + w[2] * c.z + w[3] * d.z;
            f = (int *)(p + i);
            *f |= 1;
            f = (int *)(p + i + 7);
            *f |= 1;
            (void)((F12 *)((int)&w[4]))->a;
            (void)((F12 *)((int)&w[4]))->b;
            (void)((F12 *)((int)&w[1]))->a;
            (void)((F12 *)(e))->a;
            (void)((F12 *)(e))->b;
            (void)((F12 *)(e))->c;
        }
        for (i = 40, p = dst + 40; i < 48; i += 8, p += 8) {
            (void)((Vec3 *)((i + 1) * 4))->x;
            a.x = v0[i + 4];
            a.y = v0[i + 1 + 4];
            a.z = v0[i + 2 + 4];
            b.x = v1[i + 4];
            b.y = v1[i + 1 + 4];
            b.z = v1[i + 2 + 4];
            c.x = v2[i + 4];
            c.y = v2[i + 1 + 4];
            c.z = v2[i + 2 + 4];
            d.x = v3[i + 4];
            d.y = v3[i + 1 + 4];
            d.z = v3[i + 2 + 4];
            if (!e->variant) {
                a.x *= -1.0f;
                b.x *= -1.0f;
                c.x *= -1.0f;
                d.x *= -1.0f;
            }
            t = (float)e->timer / 5.0f;
            w[4] = t * t * t;
            w[5] = t * t;
            w[6] = (1.0f - t) * (1.0f - t) * (1.0f - t);
            w[7] = (1.0f - t) * (1.0f - t);
            w[0] = w[6] * 0.16666667f;
            w[1] = w[4] * 0.5f - w[5] + 0.6666667f;
            w[2] = (w[5] - w[4] + t) * 0.5f + 0.16666667f;
            w[3] = w[4] * 0.16666667f;
            p[4] = w[0] * a.x + w[1] * b.x + w[2] * c.x + w[3] * d.x;
            p[5] = w[0] * a.y + w[1] * b.y + w[2] * c.y + w[3] * d.y;
            p[6] = w[0] * a.z + w[1] * b.z + w[2] * c.z + w[3] * d.z;
            f = (int *)(p + 4);
            *f |= 1;
            (void)((F12 *)(p))->a;
            (void)((F12 *)(p))->b;
            (void)((F12 *)(p))->c;
            (void)((F12 *)(p))->d;
            (void)((F12 *)(p))->e;
            f = (int *)(p + 11);
            *f |= 1;
            (void)((F12 *)((int)&w[0]))->a;
            (void)((F12 *)((int)&w[1]))->a;
            (void)((F12 *)((int)&w[1]))->b;
            (void)((F12 *)((int)&w[2]))->a;
            (void)((F12 *)((int)&w[3]))->a;
            (void)((F12 *)((int)&w[4]))->a;
            (void)((F12 *)((int)&w[5]))->a;
            (void)((F12 *)((int)&w[5]))->b;
            (void)((F12 *)((int)&w[5]))->c;
            (void)((F12 *)(dst))->a;
            (void)((F12 *)(dst))->b;
            (void)((F12 *)(v1))->a;
            (void)((F12 *)(v2))->a;
        }
        for (p = dst + 48, i = 48; i < 192; p += 8, i += 8) {
            a.x = v0[i + 6];
            a.y = v0[i + 1 + 6];
            a.z = v0[i + 2 + 6];
            b.x = v1[i + 6];
            b.y = v1[i + 1 + 6];
            b.z = v1[i + 2 + 6];
            c.x = v2[i + 6];
            c.y = v2[i + 1 + 6];
            c.z = v2[i + 2 + 6];
            d.x = v3[i + 6];
            d.y = v3[i + 1 + 6];
            d.z = v3[i + 2 + 6];
            if (!e->variant) {
                a.x *= -1.0f;
                b.x *= -1.0f;
                c.x *= -1.0f;
                d.x *= -1.0f;
            }
            t = (float)e->timer / 5.0f;
            w[4] = t * t * t;
            w[5] = t * t;
            w[6] = (1.0f - t) * (1.0f - t) * (1.0f - t);
            w[7] = (1.0f - t) * (1.0f - t);
            w[0] = w[6] * 0.16666667f;
            w[1] = w[4] * 0.5f - w[5] + 0.6666667f;
            w[2] = (w[5] - w[4] + t) * 0.5f + 0.16666667f;
            w[3] = w[4] * 0.16666667f;
            p[6] = w[0] * a.x + w[1] * b.x + w[2] * c.x + w[3] * d.x;
            p[7] = w[0] * a.y + w[1] * b.y + w[2] * c.y + w[3] * d.y;
            p[8] = w[0] * a.z + w[1] * b.z + w[2] * c.z + w[3] * d.z;
            *(int *)&p[6] |= 1;
            f = (int *)&p[13];
            *f |= 1;
            (void)((Vec3 *)p)->x;
            (void)((F12 *)((int)&w[0]))->a;
            (void)((F12 *)((int)&w[1]))->a;
            (void)((F12 *)(p))->a;
            (void)((F12 *)(p))->b;
            (void)((F12 *)(p))->c;
            (void)((F12 *)(p))->d;
            (void)((F12 *)(p))->e;
        }
        if (++e->timer >= 5) {
            e->subphase++;
            if (e->subphase == 7) {
                e->phase = 99;
                e->enabled = 0;
            } else {
                e->timer = 0;
            }
        }
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void item_menu_page_turn_create(int variant)
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 2, 9)) != 0) {
        e->id = -1;
        e->head.callback = (void (*)(Obj *))item_menu_page_turn_tick;
        e->variant = variant;
    }
}

void item_menu_total_digits_set(Obj *owner, int value, int large)
{
    int number = value;
    int divisor = 100;
    int seen = 0;
    int index;
    for (index = 3; index > 0; index--) {
        int digit = number / divisor;
        Model *object;
        number = number % divisor;
        divisor /= 10;
        if (large) {
            model_bank_bind_single_part(owner->models.m[index - 1], digit, 6, common_model_bank);
            object = owner->models.m[index - 1];
            object->position = item_menu_total_digit_positions[index - 1];
        } else {
            model_bank_bind_single_part(owner->models.m[index - 1 + 3], digit, 6,
                                        common_model_bank);
            object = owner->models.m[index - 1 + 3];
            object->position = (&item_menu_total_digit_positions[index - 1])[3];
        }
        if (digit == 0) {
            if (seen != 1) {
                if (index != 1)
                    object->active = 0;
                else
                    object->active = 1;
            } else
                object->active = 1;
        } else {
            seen = 1;
            object->active = 1;
        }
    }
}

void item_menu_total_counter_tick(Obj *e)
{
    int count;
    if ((item_menu_page->timer >= 0) && (e->phase != 0))
        e->phase = e->owner->phase;
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->flags = 1567;
        e->kind = 33;
        e->phase = e->owner->phase;
        ui_object_apply_perspective_scale(e);
        item_menu_total_digits_set(e, item_menu_page->counts[item_menu_page->selection] + 1, 1);
        switch (item_menu_page->selection) {
        case 0:
            count = item_catalog_count_by_category(0x2001);
            break;
        case 1:
            count = item_catalog_count_by_category(0x2002);
            break;
        case 2:
            count = item_catalog_count_by_category(0x2004);
            break;
        case 3:
            count = item_catalog_count_by_category(0x2010);
            break;
        }
        item_menu_total_digits_set(e, count, 0);
        break;
    case 1:
        break;
    case 2:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 3:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 4:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(e);
        break;
    }
}

void *item_menu_total_counter_create(Obj *owner)
{
    Obj *e;
    if ((e = object_create_with_initializer(8, 0, 6)) != 0) {
        e->id = -1;
        e->head.callback = item_menu_total_counter_tick;
        e->owner = owner;
        return e;
    }
    return 0;
}


typedef ModelPart S1Model;
typedef struct S1Obj S1Obj;
struct S1Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(S1Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    S1Obj *owner;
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
    Color colour;
    int model_count;
    S1Model *models[16];
    char pad260[792];
    struct {
        Vec3 target;
        float distance;
    } state;
};
extern int item_menu_page_slots[], item_list_ids[], item_stock_counts[];
extern Vec3 item_menu_two_digit_positions[], item_menu_single_digit_positions[];
void menu_item_counter_set_two_digits(S1Obj *owner, int value)
{
    int number = value;
    int divisor = 10;
    int seen = 0;
    int index;
    for (index = 2; index > 0; index--) {
        int digit = number / divisor;
        S1Model *object;
        number = number % divisor;
        divisor /= 10;
        model_bank_bind_single_part(owner->models[index - 1], digit, 7, common_model_bank);
        object = owner->models[index - 1];
        object->position = item_menu_two_digit_positions[index - 1];
        if (digit == 0) {
            if (seen != 1) {
                if (index != 1)
                    object->active = 0;
                else
                    object->active = 1;
            } else
                object->active = 1;
        } else {
            seen = 1;
            object->active = 1;
        }
    }
}

void menu_item_counter_tick(S1Obj *e)
{
    if ((item_menu_page->timer >= 0) && (e->phase != 0))
        e->phase = e->owner->phase;
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->flags = 1567;
        e->kind = 33;
        e->phase = e->owner->phase;
        ui_object_apply_perspective_scale(e);
        {
            int item = item_list_ids[item_menu_page_slots[item_menu_page->selection]];
            menu_item_counter_set_two_digits(e, item_stock_counts[item]);
        }
        break;
    case 1:
        break;
    case 2:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 3:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 4:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(e);
        break;
    }
}

void *menu_item_counter_spawn(S1Obj *owner)
{
    S1Obj *e;
    if ((e = object_create_with_initializer(8, 0, 2)) != 0) {
        e->id = -1;
        e->head.callback = menu_item_counter_tick;
        e->owner = owner;
        return e;
    }
    return 0;
}

void menu_item_counter_set_single_digit(S1Obj *owner, int value)
{
    int number = value;
    int divisor = 1;
    int seen = 0;
    int index;
    for (index = 1; index > 0; index--) {
        int digit = number / divisor;
        S1Model *object;
        number = number % divisor;
        divisor /= 10;
        model_bank_bind_single_part(owner->models[index - 1], digit, 5, common_model_bank);
        object = owner->models[index - 1];
        object->position = item_menu_single_digit_positions[index - 1];
        if (digit != 0) {
            seen = 1;
            object->active = 1;
        } else {
            if (seen != 1) {
                if (index != 1)
                    object->active = 0;
                else
                    object->active = 1;
            } else
                object->active = 1;
        }
    }
}

typedef struct {
    char pad[51];
    signed char kind;
} ItemDef;
extern signed char item_definition_ranks[];
void menu_item_kind_panel_tick(S1Obj *e)
{
    int slot;
    if (item_menu_page->timer >= 0 && e->phase != 0)
        e->phase = e->owner->phase;
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->flags = 0x61f;
        e->kind = 33;
        model_bank_bind_single_part(e->models[1], 4, 10, common_model_bank);
        e->phase = e->owner->phase;
        ui_object_apply_perspective_scale(e);
        slot = item_menu_page_slots[item_menu_page->selection];
        if (slot >= 0)
            slot = item_list_ids[item_menu_page_slots[item_menu_page->selection]];
        menu_item_counter_set_single_digit(
            e, *(signed char *)(item_definition_ranks + (slot + 1) * sizeof(ItemDef)));
        break;
    case 1:
        break;
    case 2:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 3:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 4:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(e);
        break;
    }
}


typedef ModelPart S2Digit;
typedef struct {
    char pad[0xc4];
    S2Digit *digits[3];
} S2DigitOwner;
typedef struct {
    signed char tag, player;
    short pad2;
    void (*callback)(S1Obj *);
    int pad8[2];
    int owner;
} S2DigitObject;
typedef struct S2Panel {
    signed char tag, player;
    short pad2;
    void (*callback)(struct S2Panel *);
    int pad8[2];
    struct S2Panel *owner;
    signed char phase;
    char pad15[0xa8 - 0x15];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color colour;
} S2Panel;
extern Vec3 item_menu_digit_display_positions[];
extern int item_catalog_find_order_index(int);
int digit_display_create(int owner)
{
    S2DigitObject *object;
    if ((object = object_create_with_initializer(8, 0, 2)) != 0) {
        object->player = -1;
        object->callback = menu_item_kind_panel_tick;
        object->owner = owner;
        return (int)object;
    }
    return 0;
}

void digit_display_set_value(char *owner, int value)
{
    int number = value;
    int divisor = 100;
    int seen = 0;
    int index;
    for (index = 3; index > 0; index--) {
        int digit = number / divisor;
        S2Digit *object;
        number = number % divisor;
        divisor /= 10;
        model_bank_bind_single_part(((S2DigitOwner *)owner)->digits[index - 1], digit, 5,
                                    common_model_bank);
        object = ((S2DigitOwner *)owner)->digits[index - 1];
        object->position = item_menu_digit_display_positions[index - 1];
        if (digit == 0) {
            if (seen != 1) {
                if (index != 1)
                    object->active = 0;
                else
                    object->active = 1;
            } else
                object->active = 1;
        } else {
            seen = 1;
            object->active = 1;
        }
    }
}

void item_menu_count_panel_tick(S2Panel *e)
{
    int value;

    if (item_menu_page->timer >= 0 && e->phase != 0)
        e->phase = e->owner->phase;
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->flags = 0x61f;
        e->kind = 33;
        e->phase = e->owner->phase;
        ui_object_apply_perspective_scale(e);
        value = item_catalog_find_order_index(
                    item_list_ids[item_menu_page_slots[item_menu_page->selection]]) +
                1;
        switch (item_menu_page->selection) {
        case 0:
            break;
        case 1:
            value -= 128;
            break;
        case 2:
            value -= 150;
            break;
        case 3:
            value -= 160;
            break;
        }
        digit_display_set_value((char *)e, value);
        break;
    case 1:
        break;
    case 2:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 3:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 4:
        interp_float4_linear(&e->colour, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(e);
        break;
    }
}

int item_menu_count_panel_create(S2Panel *owner)
{
    S2Panel *object;
    if ((object = object_create_with_initializer(8, 0, 3)) != 0) {
        object->player = -1;
        object->callback = item_menu_count_panel_tick;
        object->owner = owner;
        return (int)object;
    }
    return 0;
}


typedef struct {
    float c[4];
} S3Vec4;
typedef struct {
    float first;
    char gap[76];
    float next;
} TintSpan;
extern S3Vec4 item_menu_selection_tints[];
extern int item_status_flags[];
typedef struct {
    char pad0[6];
    short flags;
    char pad8[12];
    union {
        S3Vec4 vector;
        float opacity;
    } tint;
} TintModel;
typedef struct {
    char pad0[16];
    char *owner;
    signed char state, substate;
    char pad22[6];
    short counter, index, pad32, previous_index;
    char pad36[132];
    signed char visible, layer;
    char pad170[2];
    short texture;
    char pad174[22];
    TintModel *model;
} TintTask;
void item_menu_selection_tint_tick(TintTask *t)
{
    int on, was, id, check;

    if (item_menu_page->timer >= 0) {
        if (t->state != 0)
            t->state = ((TintTask *)t->owner)->state;
    }
    check = item_menu_page_slots[item_menu_page->selection];
    if (check >= 0) {
        id = item_menu_page_slots[item_menu_page->selection];
        id = item_list_ids[id];
        on = 0;
        if (item_status_flags[id] & 0x20) {
            t->index = 0;
            on = 1;
        }
        if (item_status_flags[id] & 0x40) {
            t->index = 1;
            on = 1;
        }
        if (item_status_flags[id] & 0x80) {
            on = 1;
            t->index = 2;
        }
        if (item_status_flags[id] & 0x100) {
            on = 1;
            t->index = 3;
        }
        if (item_status_flags[id] & 0x200) {
            t->index = 4;
            on = 1;
        }
    } else {
        on = 1;
    }
    check = item_menu_page_slots[item_menu_page->previous];
    if (check >= 0) {
        int j;
        unsigned int off;
        int *f;
        was = 0;
        j = item_list_ids[item_menu_page_slots[item_menu_page->previous]];
        off = (unsigned int)j;
        if (0U)
            item_status_flags[0] = j + off;
        off <<= 2;
        f = (int *)((char *)item_status_flags + off);
        if (*f & 0x20)
            was = 1;
        if (*f & 0x40)
            was = 1;
        if (*f & 0x80)
            was = 1;
        if (*f & 0x100)
            was = 1;
        if (*f & 0x200)
            was = 1;
    } else {
        was = 0;
    }
    switch (t->state) {
    case 0:
        t->previous_index = t->index;
        t->visible = 1;
        t->texture = 0x41f;
        t->layer = 33;
        ui_object_apply_perspective_scale((char *)t);
        model_bank_bind_single_part((char *)t->model, 15, 4, common_model_bank);
        t->model->flags |= 0x600;
        t->model->tint.vector = item_menu_selection_tints[t->index];
        t->state = ((TintTask *)t->owner)->state;
        /* fall through */
    case 1:
        if (on == 1) {
            if (t->counter <= item_menu_page->timer) {
                t->model->tint.opacity = (float)t->counter / (float)item_menu_page->duration;
                t->counter++;
                if (t->counter <= item_menu_page->timer)
                    break;
                t->counter = item_menu_page->timer;
                if (t->counter >= 0)
                    break;
                goto reset_counter;
            }
        } else if (t->counter < 0) {
            return;
        }
        t->model->tint.opacity = (float)t->counter / (float)item_menu_page->duration;
        t->counter--;
        if (t->counter >= 0)
            break;
        goto reset_counter;
    case 2:
        if (on == 1 && was == 0) {
            t->model->tint.opacity = (float)item_menu_page->timer / (float)item_menu_page->duration;
            t->counter = item_menu_page->timer;
        } else {
        reset_counter:
            t->counter = 0;
        }
        break;
    case 3:
        break;
    case 4:
        switch (t->substate) {
        case 0:
            t->substate++;
            /* fall through */
        case 1:
            if (!(t->model->tint.opacity > 0.01f)) {
            } else {
                const TintSpan *tint;
                int offset = 34;
                offset += (int)t;
                offset = *(const short *)offset;
                tint = (const TintSpan *)&item_menu_selection_tints[offset];
                t->model->tint.opacity -=
                    (tint->first - tint->next) / (float)item_menu_page->duration;
            }
            if (item_menu_page->timer < 0)
                object_destroy_and_unlink((char *)t);
            break;
        }
        break;
    case 99:
        break;
    }
}

typedef struct {
    char pad0;
    signed char player;
    short pad2;
    void (*callback)(TintTask *);
    int pad8[2];
    int owner;
} TintPanel;


int item_menu_selection_tint_create(int owner)
{
    TintPanel *obj;
    if ((obj = object_create_with_initializer(8, 0, 1)) != 0) {
        obj->player = -1;
        obj->callback = item_menu_selection_tint_tick;
        obj->owner = owner;
        return (int)obj;
    }
    return 0;
}


typedef struct S4Model {
    signed char active;
    char pad1[5];
    short flags;
    void *mesh;
    int frame, count;
    Color tint;
} S4Model;
typedef struct S4Obj S4Obj;
struct S4Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(S4Obj *);
    char pad8[8];
    S4Obj *owner;
    signed char phase, subphase;
    char pad22[146];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color colour;
    int model_count;
    S4Model *models[10];
};
extern int item_menu_page_index;
extern Page item_menu_pages[2];
extern int item_menu_category_cursor, item_menu_category_last_index[];
extern int item_menu_layout_part_visibility[][11];
extern void item_catalog_build_list_category(int);
struct S5Obj;
struct S7Panel;
void *item_menu_preview_icon_create(struct S5Obj *);
struct S7Panel *item_menu_slot_panel_create(struct S7Panel *);
struct S7Panel *item_menu_recipe_panel_create(struct S7Panel *);
struct S7Panel *item_menu_material_panel_create(struct S7Panel *);
struct S7Panel *item_menu_text_panel_create(struct S7Panel *);
void item_menu_layout_frame_tick(S4Obj *e)
{
    int i;

    if (item_menu_page->timer >= 0) {
        if (e->phase != 0)
            e->phase = e->owner->phase;
    }
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        ui_object_apply_perspective_scale(e);
        model_bank_bind_single_part(e->models[0], 1, 4, common_model_bank);
        model_bank_bind_single_part(e->models[1], 2, 4, common_model_bank);
        model_bank_bind_single_part(e->models[2], 3, 4, common_model_bank);
        model_bank_bind_single_part(e->models[3], 4, 4, common_model_bank);
        switch (e->variant) {
        case 0:
            model_bank_bind_single_part(e->models[4], 5, 4, common_model_bank);
            model_bank_bind_single_part(e->models[5], 6, 4, common_model_bank);
            model_bank_bind_single_part(e->models[6], 7, 4, common_model_bank);
            model_bank_bind_single_part(e->models[7], 8, 4, common_model_bank);
            model_bank_bind_single_part(e->models[8], 9, 4, common_model_bank);
            model_bank_bind_single_part(e->models[9], 10, 4, common_model_bank);
            break;
        case 1:
            model_bank_bind_single_part(e->models[4], 5, 4, common_model_bank);
            model_bank_bind_single_part(e->models[5], 6, 4, common_model_bank);
            break;
        case 2:
            break;
        }
        for (i = 0; i < 10; i++) {
            e->models[i]->flags |= 0x600;
            e->models[i]->tint = item_menu_fade_colors[1];
        }
        e->phase = e->owner->phase;
        break;
    case 1:
        break;
    case 2:
        for (i = 0; i < 10; i++) {
            int off;
            if (item_menu_layout_part_visibility[item_menu_page->selection][i] == 1 &&
                item_menu_layout_part_visibility[item_menu_page->previous][i] == 0)
                interp_float4_linear(
                    &(*(S4Model **)((char *)e->models + (off = i * sizeof(S4Model *))))->tint,
                    &item_menu_fade_colors[0], &item_menu_fade_colors[1], item_menu_page->timer,
                    item_menu_page->duration, 0);
        }
        break;
    case 3:
        for (i = 0; i < 10; i++) {
            int off;
            if (item_menu_layout_part_visibility[item_menu_page->selection][i] == 0 &&
                item_menu_layout_part_visibility[item_menu_page->previous][i] == 1)
                interp_float4_linear(
                    &(*(S4Model **)((char *)e->models + (off = i * sizeof(S4Model *))))->tint,
                    &item_menu_fade_colors[0], &item_menu_fade_colors[1], item_menu_page->timer,
                    item_menu_page->duration, 0);
        }
        break;
    case 4:
        for (i = 0; i < 10; i++) {
            int off;
            if ((*(S4Model **)((char *)e->models + (off = i * sizeof(S4Model *))))->tint.alpha >
                0.01f)
                (*(S4Model **)((char *)e->models + (off = i * sizeof(S4Model *))))->tint.alpha -=
                    (item_menu_fade_colors[0].alpha - item_menu_fade_colors[1].alpha) /
                    (float)item_menu_page->duration;
        }
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(e);
        break;
    }
}

S4Obj *item_menu_layout_frame_create(S4Obj *owner, int variant)
{
    S4Obj *o;
    if ((o = object_create_with_initializer(8, 0, 10)) != 0) {
        o->id = -1;
        o->callback = item_menu_layout_frame_tick;
        o->owner = owner;
        o->variant = variant;
        return o;
    }
    return 0;
}

void item_menu_page_controller_tick(S4Obj *e)
{
    int i, id;

    switch (e->phase) {
    case 0:
        if (item_menu_page_index != 0)
            item_menu_page_index = 0;
        else
            item_menu_page_index = 1;
        item_menu_page = &item_menu_pages[item_menu_page_index];
        e->phase = 2;
        for (i = 0; i < 4; i++) {
            item_menu_page->slots[i] = item_menu_page_slots[i];
            item_menu_page->saved[i] = item_menu_page_slots[i];
        }
        item_menu_page->selection = item_menu_category_cursor;
        item_menu_page->previous = 4;
        item_menu_page->timer = 0;
        item_menu_page->duration = 10;
        item_menu_page->counts[0] = item_catalog_count_by_category(0x802001) - 1;
        item_menu_page->counts[1] = item_catalog_count_by_category(0x802002) - 1;
        item_menu_page->counts[2] = item_catalog_count_by_category(0x802004) - 1;
        item_menu_page->counts[3] = item_catalog_count_by_category(0x802010) - 1;
        item_menu_category_last_index[0] = item_menu_page->counts[0];
        item_menu_category_last_index[1] = item_menu_page->counts[1];
        item_menu_category_last_index[2] = item_menu_page->counts[2];
        item_menu_category_last_index[3] = item_menu_page->counts[3];
        switch (item_menu_category_cursor) {
        case 0:
            item_catalog_build_list_category(0x802001);
            break;
        case 1:
            item_catalog_build_list_category(0x802002);
            break;
        case 2:
            item_catalog_build_list_category(0x802004);
            break;
        case 3:
            item_catalog_build_list_category(0x802010);
            break;
        }
        id = item_menu_page_slots[item_menu_page->selection];
        if (id >= 0)
            id = item_list_ids[item_menu_page_slots[item_menu_page->selection]];
        if (item_menu_page->counts[item_menu_page->selection] == -1) {
            item_menu_layout_frame_create(e, 2);
            break;
        }
        if ((item_status_flags[id] & 0x4000) && !(item_status_flags[id] & 0x10)) {
            item_menu_layout_frame_create(e, 1);
            item_menu_slot_panel_create((struct S7Panel *)e);
            item_menu_count_panel_create((S2Panel *)e);
            item_menu_total_counter_create((Obj *)e);
            if (item_menu_page->selection == 0)
                digit_display_create((int)e);
        } else {
            item_menu_layout_frame_create(e, 0);
            item_menu_selection_tint_create((int)e);
            item_menu_preview_icon_create((struct S5Obj *)e);
            item_menu_slot_panel_create((struct S7Panel *)e);
            item_menu_count_panel_create((S2Panel *)e);
            item_menu_total_counter_create((Obj *)e);
            if (item_menu_page->selection != 3) {
                menu_item_counter_spawn((S1Obj *)e);
                item_menu_text_panel_create((struct S7Panel *)e);
            }
            if (item_menu_page->selection == 0) {
                item_menu_recipe_panel_create((struct S7Panel *)e);
                digit_display_create((int)e);
            }
            if (item_menu_page->selection == 3)
                item_menu_material_panel_create((struct S7Panel *)e);
        }
        break;
    case 1:
        break;
    case 2:
        if (++item_menu_page->timer > item_menu_page->duration) {
            e->phase = 1;
            item_menu_page->timer = item_menu_page->duration;
        }
        break;
    case 3:
        if (--item_menu_page->timer < 0) {
            e->phase = 2;
            item_menu_page->timer = 0;
        }
        break;
    case 4:
        if (--item_menu_page->timer < 0)
            object_destroy_and_unlink(e);
        break;
    case 99:
        e->phase = 4;
        break;
    }
}


typedef ModelPart S5Model;
typedef struct S5Obj {
    signed char active, player;
    short pad2;
    void *callback;
    int pad8[2];
    struct S5Obj *owner;
    signed char phase;
    char pad15[7];
    short timer;
    char pad1e[10];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 origin;
    char pad58[0xa8 - 0x58];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    S5Model *models[3];
} S5Obj;
extern int model_bank_bind_part_origin(void *, int, int, void *);
extern void interp_vec3_linear(Vec3 *, Vec3 *, Vec3 *, int, int, int);
extern void interp_int3_linear(Ang3 *, Ang3 *, Ang3 *, int, int, int);
extern void interp_angles_shortest_arc(Ang3 *, Ang3 *, Ang3 *, int, int, int);
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern void item_preview_model_configure(S5Obj *, int);
extern Vec3 item_menu_title_emblem_positions[2];
extern Vec3 item_menu_title_emblem_scales[2];
extern Ang3 item_menu_title_emblem_angles[2];
extern float item_menu_title_emblem_radius[];
extern Ang3 item_menu_title_emblem_rotations[4];
extern Vec3 item_preview_rotations[];
extern Vec3 item_menu_preview_icon_origin;
void *item_menu_page_controller_create(void)
{
    S5Obj *o;
    if ((o = object_create_with_initializer(8, 0, 11)) != 0) {
        o->player = -1;
        o->callback = item_menu_page_controller_tick;
        return o;
    }
    return 0;
}

void item_menu_title_emblem_tick(S5Obj *e)
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        model_bank_bind_part_origin(e->models[0], 0, 14, common_model_bank);
        model_bank_bind_part_origin(e->models[1], 1, 14, common_model_bank);
        model_bank_bind_part_origin(e->models[2], 2, 14, common_model_bank);
        e->position = item_menu_title_emblem_positions[0];
        e->scale = item_menu_title_emblem_scales[0];
        e->rotation = item_menu_title_emblem_angles[0];
        break;
    case 1:
        e->models[1]->rotation = item_menu_title_emblem_rotations[0];
        e->models[2]->rotation = item_menu_title_emblem_rotations[1];
        e->models[2]->rotation.x += e->models[1]->rotation.x;
        e->models[2]->rotation.y += e->models[1]->rotation.y;
        e->models[2]->rotation.z += e->models[1]->rotation.z;
        e->models[2]->position.x =
            -(item_menu_title_emblem_radius[0] * math_cos_angle16(e->models[1]->rotation.z));
        e->models[2]->position.y =
            -(item_menu_title_emblem_radius[0] * math_sin_angle16(e->models[1]->rotation.z));
        break;
    case 20:
        e->phase++;
        e->timer = 0;
    case 21:
        if (e->timer >= 0 && e->timer <= 20) {
            interp_vec3_linear(&e->position, &item_menu_title_emblem_positions[1],
                               &item_menu_title_emblem_positions[0], e->timer, 20, 0);
            interp_int3_linear(&e->rotation, &item_menu_title_emblem_angles[1],
                               &item_menu_title_emblem_angles[0], e->timer, 20, 0);
        }
        if (e->timer >= 15 && e->timer <= 40) {
            interp_vec3_linear(&e->scale, &item_menu_title_emblem_scales[1],
                               &item_menu_title_emblem_scales[0], e->timer, 40, 15);
        }
        if (e->timer >= 15 && e->timer <= 40) {
            interp_angles_shortest_arc(&e->models[1]->rotation,
                                       &item_menu_title_emblem_rotations[2],
                                       &item_menu_title_emblem_rotations[0], e->timer, 40, 15);
            interp_angles_shortest_arc(&e->models[2]->rotation,
                                       &item_menu_title_emblem_rotations[3],
                                       &item_menu_title_emblem_rotations[1], e->timer, 40, 15);
            e->models[2]->rotation.x += e->models[1]->rotation.x;
            e->models[2]->rotation.y += e->models[1]->rotation.y;
            e->models[2]->rotation.z += e->models[1]->rotation.z;
            e->models[2]->position.x =
                -(item_menu_title_emblem_radius[0] * math_cos_angle16(e->models[1]->rotation.z));
            e->models[2]->position.y =
                -(item_menu_title_emblem_radius[0] * math_sin_angle16(e->models[1]->rotation.z));
        }
        if (e->timer >= 40)
            e->phase++;
        else
            e->timer++;
        break;
    case 22:
        break;
    case 30:
        e->phase++;
        e->timer = 0;
    case 31:
        if (e->timer >= 20 && e->timer <= 40) {
            interp_vec3_linear(&e->position, &item_menu_title_emblem_positions[0],
                               &item_menu_title_emblem_positions[1], e->timer, 40, 20);
            interp_int3_linear(&e->rotation, &item_menu_title_emblem_angles[0],
                               &item_menu_title_emblem_angles[1], e->timer, 40, 20);
        }
        if (e->timer >= 0 && e->timer <= 25) {
            interp_vec3_linear(&e->scale, &item_menu_title_emblem_scales[0],
                               &item_menu_title_emblem_scales[1], e->timer, 25, 0);
        }
        if (e->timer >= 0 && e->timer <= 25) {
            interp_angles_shortest_arc(&e->models[1]->rotation,
                                       &item_menu_title_emblem_rotations[0],
                                       &item_menu_title_emblem_rotations[2], e->timer, 25, 0);
            interp_angles_shortest_arc(&e->models[2]->rotation,
                                       &item_menu_title_emblem_rotations[1],
                                       &item_menu_title_emblem_rotations[3], e->timer, 25, 0);
            e->models[2]->rotation.x += e->models[1]->rotation.x;
            e->models[2]->rotation.y += e->models[1]->rotation.y;
            e->models[2]->rotation.z += e->models[1]->rotation.z;
            e->models[2]->position.x =
                -(item_menu_title_emblem_radius[0] * math_cos_angle16(e->models[1]->rotation.z));
            e->models[2]->position.y =
                -(item_menu_title_emblem_radius[0] * math_sin_angle16(e->models[1]->rotation.z));
        }
        if (++e->timer > 40)
            e->phase = 1;
        break;
    case 40:
        e->phase = 1;
        e->enabled = 1;
        break;
    case 50:
        e->phase = 1;
        e->enabled = 0;
        break;
    case 99:
        object_destroy_and_unlink(e);
        break;
    }
}

void *item_menu_title_emblem_create(void)
{
    S5Obj *o;
    if ((o = object_create_with_initializer(5, 0, 3)) != 0) {
        o->player = -1;
        o->callback = item_menu_title_emblem_tick;
        return o;
    }
    return 0;
}

void item_menu_preview_icon_place(S5Obj *p)
{
    float s, k;
    p->position = p->origin;
    s = p->position.z + 5.0f;
    s = 640.0f / s;
    k = 1.0f / s;
    p->scale.x = k;
    p->scale.y = k;
    p->scale.z = k;
    p->scale.x *= ((float)item_menu_page->timer / (float)item_menu_page->duration);
    p->scale.y *= ((float)item_menu_page->timer / (float)item_menu_page->duration);
    p->scale.z *= ((float)item_menu_page->timer / (float)item_menu_page->duration);
    item_preview_model_configure(p, p->timer);
    p->position.x = p->position.x / s;
    p->position.y = p->position.y / s;
    p->position.z = -p->position.z + -5.0f;
    *(Vec3 *)&p->rotation = item_preview_rotations[p->timer];
}

void item_menu_preview_icon_tick(S5Obj *e)
{
    int v;
    if (item_menu_page->timer >= 0 && e->phase != 0)
        e->phase = e->owner->phase;
    switch (e->phase) {
    case 0:
        e->enabled = 1;
        e->flags = 31;
        e->kind = 33;
        e->origin = item_menu_preview_icon_origin;
        e->phase = e->owner->phase;
        v = item_menu_page_slots[item_menu_page->selection];
        if (v >= 0)
            v = item_list_ids[item_menu_page_slots[item_menu_page->selection]];
        else
            v = 0;
        e->timer = v;
        break;
    case 1:
        break;
    case 2:
    case 3:
        item_menu_preview_icon_place(e);
        break;
    case 4:
        item_menu_preview_icon_place(e);
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(e);
        break;
    }
}

void *item_menu_preview_icon_create(S5Obj *owner)
{
    S5Obj *o;
    if ((o = object_create_with_initializer(8, 0, 20)) != 0) {
        o->player = -1;
        o->callback = item_menu_preview_icon_tick;
        o->owner = owner;
        return o;
    }
    return 0;
}


typedef struct S6Panel {
    char pad0[16];
    struct S6Panel *owner;
    signed char phase;
    char pad15[7];
    short index;
    char pad1e[10];
    Vec3 position;
    char pad34[168 - 52];
    signed char active, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color tint;
    char padc0[4];
    void *models[16];
} S6Panel;
extern const Vec3 item_menu_slot_panel_position[1];
extern void ui_model_init_tile_uv_reset(void *, int, int, void *);
void item_menu_slot_panel_update(S6Panel *p)
{
    Page *g;
    int value;
    if (item_menu_page->timer >= 0 && p->phase != 0)
        p->phase = p->owner->phase;
    g = item_menu_page;
    switch (p->phase) {
    case 0:
        p->active = 1;
        p->flags = 0x61f;
        p->kind = 33;
        p->phase = p->owner->phase;
        value = item_menu_page_slots[item_menu_page->selection];
        if (value >= 0)
            value = item_list_ids[item_menu_page_slots[item_menu_page->selection]];
        else
            value = 0;
        p->index = value;
        p->position = item_menu_slot_panel_position[0];
        ui_object_apply_perspective_scale(p);
        ui_model_init_tile_uv_reset(p->models[0], p->index, 0, common_model_bank);
        break;
    case 1:
        break;
    case 2:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             g->timer, g->duration, 0);
        break;
    case 3:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             g->timer, g->duration, 0);
        break;
    case 4:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             g->timer, g->duration, 0);
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(p);
        break;
    }
}


typedef struct {
    signed char active;
    char pad01[5];
    short flags;
    char pad08[0x6c - 8];
    Vec3 position;
    char pad78[0x84 - 0x78];
    Vec3 scale;
    Vec3 saved_position;
} S7Model;
typedef struct S7Panel {
    signed char enabled, player, variant;
    char pad03;
    void (*update)(struct S7Panel *);
    char pad08[8];
    struct S7Panel *owner;
    signed char phase, step;
    char pad16[6];
    short timer, wait;
    char pad20[2];
    short item;
    char pad24[0xa8 - 0x24];
    signed char active, kind;
    char padaa[2];
    short flags;
    char padae[2];
    Color tint;
    char padc0[4];
    struct {
        S7Model *models[16];
    } sub;
} S7Panel;
typedef struct {
    short x, y, pad4, duration;
    const char *text;
    int pad12;
} Text;
typedef Vec2 TextOrigin;
extern void text_bank_reset_current(void);
extern void text_bank_print_line_delayed(int, int, int, int, int, int, const char *, const char *);
extern void text_banks_resume(void);
extern void text_banks_hide(void);
extern void text_banks_show(void);
extern void ui_text_box_force_message(int, ...);
extern void vector3_add(Vec3 *, const Vec3 *, const Vec3 *);
extern void audio_voice_play_announcer(int, int);
extern int menu_cursor_step_v_clamp_bank0(int, int);
extern int menu_input_cancel_pressed(void);
extern int menu_input_confirm_pressed(void);
extern int mode_menu_find_pad_pressed(int);
extern int special_recipe_item_ids[];
extern const short item_recipe_table[][7];
extern Vec3 zero_vector;
#define zero_vector ((const Vec3 *)&zero_vector) /* this unit's view */
extern signed char game_settings;
extern ObjectHead *menu_widget_slots[];
extern const Vec3 item_menu_recipe_panel_positions[], item_menu_recipe_part_scale[],
    item_menu_material_panel_positions[];
extern const Vec3 item_menu_prompt_flash_offset[], item_menu_prompt_cursor_offset[];
extern int item_menu_recipe_status_bits[];
extern Color item_menu_prompt_flash_colors[];
extern short item_recipe_group192_items[], item_recipe_group193_items[],
    item_recipe_group194_items[];
extern const Text *item_menu_text_panel_entries[];
extern const TextOrigin item_menu_text_panel_origin[];
extern const char item_menu_text_panel_format[];
void item_menu_recipe_panel_update(S7Panel *);
void item_menu_material_panel_update(S7Panel *);
void item_menu_text_panel_update(S7Panel *);
void item_menu_prompt_flash_update(S7Panel *);
void item_menu_prompt_cursor_update(S7Panel *);
void item_menu_prompt_dialog_update(S7Panel *);
S7Panel *item_menu_slot_panel_create(S7Panel *owner)
{
    S7Panel *p;
    if ((p = object_create_with_initializer(8, 2, 1)) != 0) {
        p->player = -1;
        p->update = (void (*)(S7Panel *))item_menu_slot_panel_update;
        p->owner = owner;
        return p;
    }
    return 0;
}

void item_menu_recipe_panel_update(S7Panel *p)
{
    int value;
    int j;
    if ((item_menu_page->timer >= 0) && (p->phase != 0))
        p->phase = p->owner->phase;
    switch (p->phase) {
    case 0:
        p->active = 1;
        p->flags = 0x61f;
        p->kind = 33;
        p->phase = p->owner->phase;
        ui_object_apply_perspective_scale(p);
        value = item_menu_page_slots[item_menu_page->selection];
        if (value >= 0)
            value = item_list_ids[item_menu_page_slots[item_menu_page->selection]];
        for (j = 0; j < 3; j++) {
            if (item_menu_recipe_status_bits[j] & item_status_flags[value]) {
                if (item_recipe_table[value * 7 + j][0] != (-1) &&
                    item_recipe_table[value * 7 + j][0] >= 0 &&
                    item_recipe_table[value * 7 + j][0] <= 182)
                    ui_model_init_tile_uv_reset(p->sub.models[j],
                                                item_recipe_table[value * 7 + j][0], 0,
                                                common_model_bank);
                if (item_recipe_table[value * 7 + j][1] != (-1) &&
                    item_recipe_table[value * 7 + j][1] >= 0 &&
                    item_recipe_table[value * 7 + j][1] <= 182)
                    ui_model_init_tile_uv_reset(p->sub.models[j + 3],
                                                item_recipe_table[value * 7 + j][1], 0,
                                                common_model_bank);
                if (item_recipe_table[value * 7 + j][0] == 192)
                    if (item_recipe_group192_items[0] != (-1))
                        ui_model_init_tile_uv_reset(p->sub.models[j], item_recipe_group192_items[0],
                                                    0, common_model_bank);
                if (item_recipe_table[value * 7 + j][1] == 192)
                    if (item_recipe_group192_items[0] != (-1))
                        ui_model_init_tile_uv_reset(p->sub.models[j + 3],
                                                    item_recipe_group192_items[0], 0,
                                                    common_model_bank);
                if (item_recipe_table[value * 7 + j][0] == 193)
                    if (item_recipe_group193_items[0] != (-1))
                        ui_model_init_tile_uv_reset(p->sub.models[j], item_recipe_group193_items[0],
                                                    0, common_model_bank);
                if (item_recipe_table[value * 7 + j][1] == 193)
                    if (item_recipe_group193_items[0] != (-1))
                        ui_model_init_tile_uv_reset(p->sub.models[j + 3],
                                                    item_recipe_group193_items[0], 0,
                                                    common_model_bank);
                if (item_recipe_table[value * 7 + j][0] == 194)
                    if (item_recipe_group194_items[0] != (-1))
                        ui_model_init_tile_uv_reset(p->sub.models[j], item_recipe_group194_items[0],
                                                    0, common_model_bank);
                if (item_recipe_table[value * 7 + j][1] == 194)
                    if (item_recipe_group194_items[0] != (-1))
                        ui_model_init_tile_uv_reset(p->sub.models[j + 3],
                                                    item_recipe_group194_items[0], 0,
                                                    common_model_bank);
            } else if (item_recipe_table[value * 7 + j][0] != (-1)) {
                ui_model_init_tile_uv_reset(p->sub.models[j], 185, 0, common_model_bank);
                ui_model_init_tile_uv_reset(p->sub.models[j + 3], 185, 0, common_model_bank);
            }
        }
        if (item_recipe_table[value * 7 + 0][0] != (-1))
            model_bank_bind_single_part(p->sub.models[6], 13, 4, common_model_bank);
        if (item_recipe_table[value * 7 + 1][0] != (-1))
            model_bank_bind_single_part(p->sub.models[7], 13, 4, common_model_bank);
        if (item_recipe_table[value * 7 + 2][0] != (-1))
            model_bank_bind_single_part(p->sub.models[8], 13, 4, common_model_bank);
        if (item_recipe_table[value * 7 + 0][0] == (-1))
            if (item_recipe_table[value * 7 + 1][0] == (-1))
                if (item_recipe_table[value * 7 + 2][0] == (-1)) {
                    ui_model_init_tile_uv_reset(p->sub.models[0], 184, 0, common_model_bank);
                    for (j = 1; j < 9; j++) {
                        p->sub.models[j]->active = 0;
                    }
                }
        for (j = 0; j < 6; j++) {
            p->sub.models[j]->flags = 31;
            p->sub.models[j]->position = item_menu_recipe_panel_positions[j];
            p->sub.models[j]->scale = item_menu_recipe_part_scale[0];
        }
        p->sub.models[6]->position = item_menu_recipe_panel_positions[6];
        p->sub.models[7]->position = item_menu_recipe_panel_positions[7];
        p->sub.models[8]->position = item_menu_recipe_panel_positions[8];
        break;
    case 1:
        break;
    case 2:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 3:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 4:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(p);
        break;
    }
}

S7Panel *item_menu_recipe_panel_create(S7Panel *owner)
{
    S7Panel *p;
    if ((p = object_create_with_initializer(8, 2, 9)) != 0) {
        p->player = -1;
        p->update = item_menu_recipe_panel_update;
        p->owner = owner;
        return p;
    }
    return 0;
}

void item_menu_material_panel_update(S7Panel *p)
{
    int value;
    int j;
    if ((item_menu_page->timer >= 0) && (p->phase != 0))
        p->phase = p->owner->phase;
    switch (p->phase) {
    case 0:
        p->active = 1;
        p->flags = 0x61f;
        p->kind = 33;
        p->phase = p->owner->phase;
        ui_object_apply_perspective_scale(p);
        value = item_menu_page_slots[item_menu_page->selection];
        if (value >= 0)
            value = item_list_ids[item_menu_page_slots[item_menu_page->selection]];
        for (j = 0; j < 3; j++) {
            if (item_recipe_table[value * 7 + j][0] != (-1) &&
                item_recipe_table[value * 7 + j][0] >= 0 &&
                item_recipe_table[value * 7 + j][0] <= 182) {
                if (item_status_flags[special_recipe_item_ids[value - 160]] & 0x2000)
                    ui_model_init_tile_uv_reset(p->sub.models[j],
                                                item_recipe_table[value * 7 + j][0], 0,
                                                common_model_bank);
                else
                    ui_model_init_tile_uv_reset(p->sub.models[j], 185, 0, common_model_bank);
            }
            if (item_recipe_table[value * 7 + j][1] != (-1) &&
                item_recipe_table[value * 7 + j][1] >= 0 &&
                item_recipe_table[value * 7 + j][1] <= 182) {
                if (item_status_flags[special_recipe_item_ids[value - 160]] & 0x2000)
                    ui_model_init_tile_uv_reset(p->sub.models[j + 3],
                                                item_recipe_table[value * 7 + j][1], 0,
                                                common_model_bank);
                else
                    ui_model_init_tile_uv_reset(p->sub.models[j + 3], 185, 0, common_model_bank);
            }
        }
        if (item_recipe_table[value * 7 + 0][0] != (-1))
            model_bank_bind_single_part(p->sub.models[6], 13, 4, common_model_bank);
        if (item_recipe_table[value * 7 + 1][0] != (-1))
            model_bank_bind_single_part(p->sub.models[7], 13, 4, common_model_bank);
        if (item_recipe_table[value * 7 + 2][0] != (-1))
            model_bank_bind_single_part(p->sub.models[8], 13, 4, common_model_bank);
        if (item_recipe_table[value * 7 + 0][0] == (-1))
            if (item_recipe_table[value * 7 + 1][0] == (-1))
                if (item_recipe_table[value * 7 + 2][0] == (-1)) {
                    ui_model_init_tile_uv_reset(p->sub.models[0], 184, 0, common_model_bank);
                    for (j = 1; j < 9; j++) {
                        p->sub.models[j]->active = 0;
                    }
                }
        for (j = 0; j < 6; j++) {
            p->sub.models[j]->position = item_menu_material_panel_positions[j];
        }
        p->sub.models[6]->position = item_menu_material_panel_positions[6];
        p->sub.models[7]->position = item_menu_material_panel_positions[7];
        p->sub.models[8]->position = item_menu_material_panel_positions[8];
        break;
    case 1:
        break;
    case 2:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 3:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        break;
    case 4:
        interp_float4_linear(&p->tint, &item_menu_fade_colors[0], &item_menu_fade_colors[1],
                             item_menu_page->timer, item_menu_page->duration, 0);
        if (item_menu_page->timer < 0)
            object_destroy_and_unlink(p);
        break;
    }
}

S7Panel *item_menu_material_panel_create(S7Panel *owner)
{
    S7Panel *p;
    if ((p = object_create_with_initializer(8, 2, 9)) != 0) {
        p->player = -1;
        p->update = item_menu_material_panel_update;
        p->owner = owner;
        return p;
    }
    return 0;
}

void item_menu_text_panel_update(S7Panel *p)
{
    int i;
    long v;
    const Text *e;
    if ((item_menu_page->timer >= 0) && (p->phase != 0))
        p->phase = p->owner->phase;
    switch (p->phase) {
    case 0:
        switch (p->step) {
        case 0:
            p->step++;
            v = item_menu_page_slots[item_menu_page->selection];
            if (v >= 0)
                v = item_list_ids[item_menu_page_slots[item_menu_page->selection]];
            text_bank_reset_current();
            for (i = 0; item_menu_text_panel_entries[v][i].x != -1; i++) {
                e = &item_menu_text_panel_entries[v][i];
                text_bank_print_line_delayed(
                    (int)(item_menu_text_panel_origin[0].x + ((float)e->x)),
                    (int)(item_menu_text_panel_origin[0].y + ((float)e->y)), 0xf763, 24, 24,
                    e->duration, item_menu_text_panel_format, (const char *)e->text);
            }
            break;
        case 1:
            p->step++;
            break;
        case 2:
            text_banks_resume();
            text_banks_show();
            p->phase = p->owner->phase;
            break;
        }
        break;
    case 1:
        break;
    case 2:
        break;
    case 3:
        ui_text_box_force_message(-1);
        text_banks_hide();
        object_destroy_and_unlink(p);
        break;
    case 4:
        ui_text_box_force_message(-1);
        object_destroy_and_unlink(p);
        break;
    }
}

S7Panel *item_menu_text_panel_create(S7Panel *owner)
{
    S7Panel *p;
    if ((p = object_create_with_initializer(8, 0, 0)) != 0) {
        p->player = -1;
        p->update = item_menu_text_panel_update;
        p->owner = owner;
        return p;
    }
    return 0;
}

void item_menu_prompt_flash_update(S7Panel *p)
{
    const Vec3 *pos;
    Vec3
        frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 17 words */
    switch (p->phase) {
    case 0:
        p->phase++;
        p->active = 1;
        p->flags = 0x61f;
        p->kind = 33;
        ui_object_apply_perspective_scale(p);
        model_bank_bind_single_part(p->sub.models[0], 5, 3, common_model_bank);
        pos = item_menu_prompt_flash_offset;

        vector3_add(&p->sub.models[0]->position, zero_vector, p->variant == 1 ? pos + 1 : pos);
    case 1:
        if (p->timer <= 2) {
            interp_float4_linear(&p->tint, &item_menu_prompt_flash_colors[1],
                                 &item_menu_prompt_flash_colors[0], p->timer, 2, 0);
            p->timer++;
        } else {
            p->phase++;
            p->timer = 0;
            break;
        }
        break;
    case 2:
        if (p->timer <= 8) {
            interp_float4_linear(&p->tint, &item_menu_prompt_flash_colors[0],
                                 &item_menu_prompt_flash_colors[1], p->timer, 8, 0);
            p->timer++;
        } else {
            p->phase = 99;
        }
        break;
    case 99:
        object_destroy_and_unlink(p);
        return;
    }
}

S7Panel *item_menu_prompt_flash_create(int variant)
{
    S7Panel *p;
    if ((p = object_create_with_initializer(8, 1, 1)) != 0) {
        p->player = -1;
        p->update = item_menu_prompt_flash_update;
        p->variant = variant;
        return p;
    }
    return 0;
}

void item_menu_prompt_cursor_update(S7Panel *p)
{
    S7Model *o;
    const Vec3 *pos;
    Vec3
        frame; /* @unused-frame 12 bytes: ROM untouched stack frame (0 reads/writes); plain C without it differs by 18 words */

    switch (p->phase) {
    case 0:
        p->phase++;
        p->active = 1;
        p->flags = 31;
        p->kind = 33;
        ui_object_apply_perspective_scale(p);
        model_bank_bind_single_part(p->sub.models[0], 7, 3, common_model_bank);
        o = p->sub.models[0];
        o->saved_position = o->position;
    case 1:
        o = p->sub.models[0];

        pos = item_menu_prompt_cursor_offset;

        vector3_add(&o->position, &o->saved_position, p->variant == 1 ? pos + 1 : pos);
        break;
    case 80:
        object_destroy_and_unlink(p);
        break;
    case 99:
        p->phase = 80;
        break;
    }
}

S7Panel *item_menu_prompt_cursor_create(void)
{
    S7Panel *p;
    if ((p = object_create_with_initializer(8, 1, 1)) != 0) {
        p->player = -1;
        p->update = item_menu_prompt_cursor_update;
        return p;
    }
    return 0;
}

void item_menu_prompt_dialog_update(S7Panel *p)
{
    int i;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->active = 1;
        p->flags = 31;
        p->kind = 33;
        ui_object_apply_perspective_scale(p);
        switch (p->variant) {
        case 0:
            model_bank_bind_single_part(p->sub.models[0], 16, 4, common_model_bank);
            if (game_settings == 1)
                model_bank_bind_single_part(p->sub.models[1], 10, 3, common_model_bank);
            else
                model_bank_bind_single_part(p->sub.models[1], 9, 3, common_model_bank);
            menu_widget_slots[35] = (ObjectHead *)item_menu_prompt_cursor_create();
            menu_widget_slots[35]->kind = p->timer;
            break;
        case 1:
            model_bank_bind_single_part(p->sub.models[0], 17, 4, common_model_bank);
            menu_widget_slots[35] = (ObjectHead *)item_menu_prompt_cursor_create();
            menu_widget_slots[35]->kind = p->timer;
            break;
        case 2:
            model_bank_bind_single_part(p->sub.models[0], 5, 10, common_model_bank);
            break;
        case 3:
            model_bank_bind_single_part(p->sub.models[0], 18, 4, common_model_bank);
            break;
        }
    case 1:
        switch (p->variant) {
        case 3:
        case 2:
            if (mode_menu_find_pad_pressed(0x3fcf) != 0)
                p->phase = 99;
            break;
        case 0:
        case 1:
            p->timer = menu_cursor_step_v_clamp_bank0(p->timer, 1);
            menu_widget_slots[35]->kind = p->timer;
            if (menu_input_confirm_pressed() != 0) {
            } else if (menu_input_cancel_pressed() != 0) {
                p->timer = 1;
                menu_widget_slots[35]->kind = p->timer;
            } else
                break;
            item_menu_prompt_flash_create(p->timer);
            p->phase++;
            p->wait = 0;
            break;
        }
        break;
    case 2:
        if ((++p->wait) > 10) {
            p->phase = 99;
            menu_widget_slots[35]->phase = 99;
            menu_widget_slots[35] = 0;
            if (p->timer == 0) {
                i = p->item;
                if (p->variant == 0) {
                    audio_voice_play_announcer(28, 0);
                    item_status_flags[i] |= 32;
                } else {
                    audio_voice_play_announcer(29, 0);
                    item_status_flags[i] &= ~32;
                }
            } else
                p->phase = 99;
        }
        break;
    case 10:
        object_destroy_and_unlink(p);
        break;
    case 99:
        p->phase = 10;
        break;
    }
}

S7Panel *item_menu_prompt_dialog_create(int variant, int item)
{
    S7Panel *p;
    if ((p = object_create_with_initializer(8, 0, 6)) != 0) {
        p->player = -1;
        p->update = item_menu_prompt_dialog_update;
        p->variant = variant;
        p->item = item;
        return p;
    }
    return 0;
}
