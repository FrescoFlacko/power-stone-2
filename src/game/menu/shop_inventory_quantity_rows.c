/* @unit 0c118ee4-0c11929c @fill 00 -extra=a=400 */
#include "ps2_item.h"
#include "ps2_math.h"

typedef struct Object {
    signed char active, player;
    char pad2[4];
    short flags;
    char pad8[8];
    struct Object *owner;
    char pad14[0x6c - 20];
    float x, y, z;
    char pad78[196 - 120];
    struct Object *models[16];
} Object;

typedef struct {
    char pad0[4];
    signed char kind;
    char pad5[3];
    short start, pad10, offset, count;
} Profile;

extern int shop_inventory_quantity_caps[], shop_inventory_quantity_divisors[],
    shop_inventory_quantity_digit_counts[];
extern int common_model_bank;
extern int model_bank_bind_part_origin(Object *, int, int, int);

void shop_update_inventory_quantity_digits(Object *obj, int value)
{
    Object *owner = obj->owner;
    Profile *profile;
    int count, divisor, seen, number;

    profile = (Profile *)((char *)owner + 1052);
    if (value < 0)
        value = 0;
    if (value > shop_inventory_quantity_caps[profile->kind])
        value = shop_inventory_quantity_caps[profile->kind];

    number = value;
    divisor = shop_inventory_quantity_divisors[profile->kind];
    /* The count lookup independently reads the same signed selector byte. */
    count = shop_inventory_quantity_digit_counts[(signed char)((unsigned char *)profile)[4]];
    seen = 0;
    if (count > 0)
        do {
            int digit;
            digit = number / divisor;
            number = number % divisor;
            divisor = divisor / 10;
            model_bank_bind_part_origin(obj->models[count - 1], digit, 1, common_model_bank);

            if (digit == 0) {
                if (seen != 1 && count != 1) {
                    obj->models[count - 1]->active = 0;
                } else {
                    obj->models[count - 1]->active = 1;
                }
            } else {
                seen = 1;
                obj->models[count - 1]->active = 1;
            }
            obj->models[count - 1]->x = 8.0f + 15.0f * (float)(1 - count);
            obj->models[count - 1]->flags = 15;
        } while (--count > 0);
}

typedef Ang3 VecBits;
typedef struct {
    int x, y, z, w;
} FourBits;
extern VecBits shop_quantity_row_slide_keys[2], shop_quantity_row_alt_slide_keys[2];
extern void ui_object_apply_perspective_scale(void *);
extern void interp_vec3_linear(void *, void *, void *, int, int, int);
extern void vector3_add(void *, void *, void *);
extern void object_destroy_and_unlink(void *);
typedef struct {
    unsigned char active;
    char pad1[5];
    unsigned short flags;
    char pad8[12];
    FourBits color;
    char pad36[72];
    union {
        VecBits bits;
        struct {
            float x, y, z;
        } value;
    } position_bits;
} DigitMesh;

typedef struct DigitRow DigitRow;
struct DigitRow {
    char pad0[2];
    signed char index;
    char pad3[13];
    DigitRow *parent;
    signed char phase;
    char pad21[19];
    VecBits position;
    char pad52[24];
    VecBits alignment;
    char pad88[80];
    signed char visible, priority;
    char pad170[2];
    short flags;
    char pad174[22];
    DigitMesh *parts[8];
    char pad228[1052 - 228];
    Profile profile;
};
extern int item_list_ids[], item_stock_counts[];
extern ItemPrice item_price_table[];
extern FourBits menu_highlight_color, inventory_icon_normal_color[1];

void shop_inventory_quantity_row_update(DigitRow *row)
{
    DigitRow *parent = row->parent;
    Profile *profile = &parent->profile;
    int index;
    int i;
    int offset;
    if (parent->phase == 80)
        row->phase = 99;
    switch (row->phase) {
    case 0:
        if (row->index >= 5) {
            row->phase = 99;
            return;
        }
        if (((profile->start - profile->offset) + row->index) >= profile->count) {
            row->phase = 99;
            return;
        }
        ++row->phase;
        row->visible = 1;
        row->flags = 31;
        row->priority = 33;
    case 1:
        row->position = row->parent->position;
        ui_object_apply_perspective_scale(row);
        if (((profile->start - profile->offset) + row->index) < profile->count) {
            offset = profile->start - profile->offset;
            if (offset < 0)
                offset = 0;
            index = item_list_ids[offset + row->index];
            switch (profile->kind) {
            case 0:
                shop_update_inventory_quantity_digits((Object *)row, item_stock_counts[index]);
                break;
            case 1:
                shop_update_inventory_quantity_digits((Object *)row, item_stock_counts[index]);
                break;
            case 2:
                shop_update_inventory_quantity_digits((Object *)row, item_price_table[index].sell);
                break;
            case 3:
                shop_update_inventory_quantity_digits((Object *)row, item_price_table[index].buy);
                break;
            }
        }
        for (i = 0; i < shop_inventory_quantity_digit_counts[profile->kind]; i++) {
            if (((profile->start - profile->offset) + row->index) < profile->count) {
                if ((profile->kind == 2) || (profile->kind == 3)) {
                    interp_vec3_linear(&row->parts[i]->position_bits,
                                       &shop_quantity_row_alt_slide_keys[1],
                                       &shop_quantity_row_alt_slide_keys[0], row->index, 4, 0);
                } else {
                    interp_vec3_linear(&row->parts[i]->position_bits,
                                       &shop_quantity_row_slide_keys[1],
                                       &shop_quantity_row_slide_keys[0], row->index, 4, 0);
                }
                vector3_add(&row->parts[i]->position_bits, &row->parts[i]->position_bits,
                            &row->alignment);
                row->parts[i]->position_bits.value.x += 12.0f * ((float)(1 - i));
                row->parts[i]->flags |= 0x200;
                if (row->index == profile->offset)
                    row->parts[i]->color = menu_highlight_color;
                else
                    row->parts[i]->color = inventory_icon_normal_color[0];
            } else {
                row->parts[i]->active = 0;
            }
        }
        break;
    case 99:
        object_destroy_and_unlink(row);
        break;
    }
}
