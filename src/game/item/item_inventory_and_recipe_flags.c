/* @unit 0c11e20c-0c11e5bc @fill 00 -extra=a=400 */
#include "ps2_types.h"

/* item_recipe_table rows: [0] first ingredient, [1] second, [5]/[6] bonus totals; 192..194 in
   an ingredient slot stands for any item of item_recipe_group_lists[0..2]. */
extern int item_stock_counts[];
extern int item_status_flags[];
extern int item_inventory_new_item_flag;
extern const short item_recipe_table[][7];
extern short *item_recipe_group_lists[];

void item_inventory_add_one(int item)
{
    int *count = &item_stock_counts[item];
    int current;
    if ((++*count, current = *count) > 99)
        item_stock_counts[item] = 99;
    if (item_stock_counts[item] < 0)
        item_stock_counts[item] = 0;
    if (item_stock_counts[item] > 0) {
        if (!(item_status_flags[item] & 0x10)) {
            item_status_flags[item] |= 0x40000;
            if (item >= 0 && item <= 120)
                item_inventory_new_item_flag = 1;
        } else {
            item_status_flags[item] &= ~0x40000;
        }
        item_status_flags[item] |= 0x10;
    }
}

void item_inventory_remove_one(int item)
{
    if (item_stock_counts[item] > 0)
        item_stock_counts[item]--;
    if (!item_stock_counts[item]) {
        u32 *flags = (u32 *)&item_status_flags[item];
        *flags &= ~0x40;
        *flags &= ~0x80;
        {
            const short no_short = -257;
            const short no_long = -513;
            u32 state;
            state = *flags & no_short;
            state &= no_long;
            *flags = state & ~0x20u;
        }
    }
}

void item_recipe_mark_discovered(int item, int first, int second, int selector)
{
    int row, column, index;
    int found;
    int group;
    int a, b;
    int total_a, total_b;
    if (selector != -1 && selector != 152 && selector != 153 && selector != 157)
        return;
    found = -1;
    for (row = 0; row <= 120; row++) {
        if (found != -1)
            break;
        for (column = 0; column < 7; column++) {
            switch (item_recipe_table[row * 7 + column][0]) {
            case 192:
            case 193:
            case 194:
                group = item_recipe_table[row * 7 + column][0] - 192;
                for (index = 0; item_recipe_group_lists[group][index] != -1; index++) {
                    a = item_recipe_group_lists[group][index];
                    b = item_recipe_table[row * 7 + column][1];
                    if ((a == first && b == second) || (a == second && b == first)) {
                        total_a += item_recipe_table[row * 7 + column][5];
                        total_b += item_recipe_table[row * 7 + column][6];
                        found = row;
                        break;
                    }
                }
                break;
            }
            if (found != -1)
                break;
            switch (item_recipe_table[row * 7 + column][1]) {
            case 192:
            case 193:
            case 194:
                group = item_recipe_table[row * 7 + column][1] - 192;
                for (index = 0; item_recipe_group_lists[group][index] != -1; index++) {
                    a = item_recipe_table[row * 7 + column][0];
                    b = item_recipe_group_lists[group][index];
                    if ((a == first && b == second) || (a == second && b == first)) {
                        total_a += item_recipe_table[row * 7 + column][5];
                        total_b += item_recipe_table[row * 7 + column][6];
                        found = row;
                        break;
                    }
                }
                break;
            }
            if (found != -1)
                break;
            a = item_recipe_table[row * 7 + column][0];
            b = item_recipe_table[row * 7 + column][1];
            if ((a == first && b == second) || (a == second && b == first)) {
                total_a += item_recipe_table[row * 7 + column][5];
                total_b += item_recipe_table[row * 7 + column][6];
                found = row;
                break;
            }
        }
    }
    if (found != -1 && found == item) {
        switch (column) {
        case 0:
            item_status_flags[item] |= 0x1;
            break;
        case 1:
            item_status_flags[item] |= 0x2;
            break;
        case 2:
            item_status_flags[item] |= 0x4;
            break;
        case 3:
            item_status_flags[item] |= 0x8;
            break;
        case 4:
            item_status_flags[item] |= 0x8000;
            break;
        case 5:
            item_status_flags[item] |= 0x10000;
            break;
        case 6:
            item_status_flags[item] |= 0x20000;
            break;
        }
    }
}
