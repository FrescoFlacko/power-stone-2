/* @unit 0c10b0a0-0c10b6a8 @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"
/* Score display object: the digit parts of the main and the two-digit counters, and the slide-in/out phases. */
typedef struct Model {
    signed char active;
    char pad1[0x6c - 0x1];
    Vec3 position;
    char pad78[0x90 - 0x78];
    float speed;
} Model;
typedef struct Obj {
    signed char active, id, variant;
    char pad3[0x14 - 0x3];
    signed char phase;
    char pad15[0x1c - 0x15];
    short value, timer;
    char pad20[0xa8 - 0x20];
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    struct {
        Model *m[16];
    } models;
} Obj;
extern int common_model_bank;
extern int item_list_cursor;
extern int item_list_ids[];
extern ItemPrice item_price_table[];
extern Vec3 menu_score_main_digit_offsets[], menu_score_small_digit_offsets[],
    menu_score_digit_offsets[], zero_vector;
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern void ui_object_apply_perspective_scale(Obj *);
extern void object_destroy_and_unlink(Obj *);

void menu_score_update_main_digits(Obj *o, int value)
{
    int i, digit, seen;
    int div = 10000000;
    int n;
    Model *m;
    Obj *obj;
    if ((obj = o, n = value, seen = 0, value >= 1000))
        obj->models.m[10]->active = 1;
    else
        obj->models.m[10]->active = 0;
    if (value >= 1000000)
        obj->models.m[11]->active = 1;
    else
        obj->models.m[11]->active = 0;
    for (i = 9; i > 1; i--) {
        digit = n / div;
        n = n % div;
        div /= 10;
        model_bank_bind_single_part(obj->models.m[i], digit, 2, common_model_bank);
        m = obj->models.m[i];
        vector3_add(&m->position, &zero_vector, &menu_score_main_digit_offsets[i - 2]);
        if (digit)
            goto on;
        if (seen == 1 || i == 2)
            goto show;
        m->active = 0;
        continue;
    on:
        seen = 1;
    show:
        m->active = 1;
    }
    if (0U) {
        obj->value = n + div + n;
    }
}

void menu_score_update_small_digits(Obj *o, int value)
{
    int i, digit, seen;
    int div, n;
    Model *m;
    div = (n = value, 10);
    seen = 0;
    for (i = 3; i > 1; i--) {
        digit = n / div;
        n = n % div;
        div /= 10;
        model_bank_bind_single_part(o->models.m[(int)(i + 10)], digit, 7, common_model_bank);
        m = o->models.m[(int)(i + 10)];
        vector3_add(&m->position, &zero_vector, &menu_score_small_digit_offsets[i - 2]);
        if (digit)
            goto on;
        if (seen == 1)
            goto show;
        if (i == 2)
            goto show;
        m->active = 0;
        continue;
    on:
        seen = 1;
    show:
        m->active = 1;
    }
}

void menu_score_display_phase_tick(Obj *o)
{
    int i;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->enabled = 1;
        o->flags = 31;
        o->kind = 33;
        ui_object_apply_perspective_scale(o);
        model_bank_bind_single_part(o->models.m[0], 14, 13, common_model_bank);
        model_bank_bind_single_part(o->models.m[1], 10, 2, common_model_bank);
        model_bank_bind_single_part(o->models.m[10], 11, 2, common_model_bank);
        o->models.m[10]->active = 0;
        o->models.m[10]->position = menu_score_digit_offsets[1];
        model_bank_bind_single_part(o->models.m[11], 11, 2, common_model_bank);
        o->models.m[11]->active = 0;
        o->models.m[11]->position = menu_score_digit_offsets[2];
        model_bank_bind_single_part(o->models.m[15], 7, 4, common_model_bank);
        o->models.m[15]->position = menu_score_small_digit_offsets[2];
        {
            Model *m = o->models.m[0];
            m->position.x += 400.0f;
            m->speed = -25.0f;
        }
    case 1:
        o->models.m[0]->position.x += o->models.m[0]->speed;
        vector3_add(&o->models.m[1]->position, &menu_score_digit_offsets[0],
                    &o->models.m[0]->position);
        vector3_add(&o->models.m[10]->position, &menu_score_digit_offsets[1],
                    &o->models.m[0]->position);
        vector3_add(&o->models.m[11]->position, &menu_score_digit_offsets[2],
                    &o->models.m[0]->position);
        vector3_add(&o->models.m[15]->position, &menu_score_small_digit_offsets[2],
                    &o->models.m[0]->position);
        if (!o->variant)
            menu_score_update_main_digits(
                o, o->value * item_price_table[item_list_ids[item_list_cursor]].buy);
        else
            menu_score_update_main_digits(
                o, o->value * item_price_table[item_list_ids[item_list_cursor]].sell);
        for (i = 2; i < 10; i++) {
            vector3_add(&o->models.m[i]->position, &menu_score_main_digit_offsets[i - 2],
                        &o->models.m[0]->position);
        }
        menu_score_update_small_digits(o, o->value);
        for (i = 12; i < 14; i++) {
            vector3_add(&o->models.m[i]->position, &menu_score_small_digit_offsets[i - 12],
                        &o->models.m[0]->position);
        }
        if (++o->timer >= 16) {
            o->phase++;
            o->timer = 0;
        }
        break;
    case 2:
        if (!o->variant)
            menu_score_update_main_digits(
                o, o->value * item_price_table[item_list_ids[item_list_cursor]].buy);
        else
            menu_score_update_main_digits(
                o, o->value * item_price_table[item_list_ids[item_list_cursor]].sell);
        menu_score_update_small_digits(o, o->value);
        break;
    case 10:
        o->phase++;
        {
            Model *m = o->models.m[0];
            m->speed = 25.0f;
        }
        o->timer = 0;
    case 11:
        o->models.m[0]->position.x += o->models.m[0]->speed;
        vector3_add(&o->models.m[1]->position, &menu_score_digit_offsets[0],
                    &o->models.m[0]->position);
        vector3_add(&o->models.m[10]->position, &menu_score_digit_offsets[1],
                    &o->models.m[0]->position);
        vector3_add(&o->models.m[11]->position, &menu_score_digit_offsets[2],
                    &o->models.m[0]->position);
        vector3_add(&o->models.m[15]->position, &menu_score_small_digit_offsets[2],
                    &o->models.m[0]->position);
        if (!o->variant)
            menu_score_update_main_digits(
                o, o->value * item_price_table[item_list_ids[item_list_cursor]].buy);
        else
            menu_score_update_main_digits(
                o, o->value * item_price_table[item_list_ids[item_list_cursor]].sell);
        for (i = 2; i < 10; i++) {
            vector3_add(&o->models.m[i]->position, &menu_score_main_digit_offsets[i - 2],
                        &o->models.m[0]->position);
        }
        menu_score_update_small_digits(o, o->value);
        for (i = 12; i < 14; i++) {
            vector3_add(&o->models.m[i]->position, &menu_score_small_digit_offsets[i - 12],
                        &o->models.m[0]->position);
        }
        if (++o->timer >= 16)
            object_destroy_and_unlink(o);
        break;
    case 99:
        o->phase = 10;
        break;
    }
}
