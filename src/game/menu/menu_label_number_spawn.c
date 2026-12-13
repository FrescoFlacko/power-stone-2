/* @unit 0c1000c4-0c1002f4 @fill EE -extra=a=400 */
#include "ps2_math.h"
typedef struct {
    signed char flag;
    char pad1[107];
    float x;
} Part;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(Obj *);
    char pad8[20];
    short timer, value;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    char pad64[0xa8 - 64];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[0xc4 - 174];
    Part *parts[8];
};
typedef struct {
    int res, numbers;
    int pad[3];
} Display;
typedef struct {
    int first, second;
} NumberPair;
extern Display menu_label_table[];
extern NumberPair menu_label_number_pairs[];
extern int menu_model_bank;
extern int model_bank_get_part_count(int, int);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(Obj *, int, int);
extern int model_bank_bind_single_part(Part *, int, int, int);
extern void menu_label_hold_while_focused(Obj *);
void menu_number_digits_spawn(int timer, int value, float x, float y);

void menu_label_spawn_with_numbers(int idx)
{
    Obj *o;
    int count = model_bank_get_part_count(menu_label_table[idx].res, menu_model_bank);
    if ((o = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(o, menu_label_table[idx].res, menu_model_bank);
        o->visible = 1;
        o->fade = 15;
        o->s169 = 128;
        o->id = -1;
        o->callback = menu_label_hold_while_focused;
        o->timer = idx;
        if (menu_label_table[idx].numbers >= 0) {
            menu_number_digits_spawn(
                idx, menu_label_number_pairs[menu_label_table[idx].numbers].first, -90.0f, 1.0f);
            if (menu_label_number_pairs[menu_label_table[idx].numbers].second >= 0)
                menu_number_digits_spawn(
                    idx, menu_label_number_pairs[menu_label_table[idx].numbers].second, -90.0f,
                    -24.0f);
        }
    }
}

void menu_number_digits_spawn(int timer, int value, float x, float y)
{
    int digits[4];
    int n, count;
    int i;
    Obj *o;
    Part *part;
    n = 0;
    do {
        int *digit = &digits[n];
        *digit = value % 10;
        if (*digit == 0)
            break;
        value /= 10;
        ++n;
    } while (1);
    count = n;
    if ((o = object_create_with_initializer(5, 0, count)) != 0) {
        o->visible = 1;
        o->fade = 15;
        o->s169 = 128;
        o->id = -1;
        o->callback = menu_label_hold_while_focused;
        o->position.x = x;
        o->position.y = y;
        o->position.z = 5.0f;
        o->rotation.x = o->rotation.y = o->rotation.z = 0;
        o->timer = timer;
        o->value = value;
        for (i = 0; i < count; i++) {
            part = o->parts[i];
            model_bank_bind_single_part(part, 0, digits[i] + 32, menu_model_bank);
            if (digits[i] < 0 || digits[i] > 9)
                part->flag = 0;
            part->x = -(((float)i) * 20.0f);
            if (0U) {
                part = o->parts[i];
            }
        }
    }
}
