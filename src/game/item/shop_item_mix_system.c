/* @unit 0c10873c-0c109c1c @fill 00 -extra=a=400 */
#include "ps2_item.h"

extern const ItemInfo item_definitions[];
extern const short item_recipe_table[][7];
extern const int shop_recipe_category_bits[];
extern short *shop_mix_recipe_group_lists[];
extern int shop_item_status_bits[];
extern int special_recipe_item_ids[];
extern signed char shop_debug_flags[16][16];
#define shop_debug_flags ((signed char *)shop_debug_flags) /* this unit's view */
extern int item_pick_pool[];
extern int shop_group_candidate_items[];
extern int shop_mix_result_items[];
extern int shop_mix_special_effect_index;
extern int shop_mix_candidate_items[];
extern int shop_mix_bonus_result;
extern int shop_mix_success_boost_state;
extern int shop_mix_result_kind;
extern int shop_mix_special_recipe_hit;
extern int shop_mix_result_flags;
extern int shop_mix_result_last_index;
extern int item_status_flags[];

extern int rand(void);
extern void item_inventory_add_one(int item);
extern void item_inventory_remove_one(int item);

int shop_item_pick_random_in_group(int current, int category)
{
    int previous = current;
    const ItemInfo *cur = &item_definitions[++current];
    int group = cur->category;
    int count = 0;
    int limit = 120;
    int i = 0;
    int copied, index, result;
    if (i <= limit)
        do {
            if (item_definitions[i + 1].category == group &&
                (item_recipe_table[i * 7][3] & shop_recipe_category_bits[category])) {
                shop_group_candidate_items[count] = i;
                count++;
            }
        } while (++i <= limit);
    copied = 0;
    i = 0;
    while (i < count) {
        item_pick_pool[copied] = shop_group_candidate_items[i];
        i = i + 1;
        copied++;
    }
    if (copied > 0) {
        index = rand() % copied;
        result = item_pick_pool[index];
        if (result == previous) {
            index++;
            if (index >= copied)
                index = 0;
            result = item_pick_pool[index];
        }
    } else
        result = -1;
    if (copied == 1)
        return result;
    return result;
}

int item_pool_pick_by_mode_a(int mode, int previous)
{
    int i, n = 0, k, result;
    if (mode) {
        for (i = 0; i <= 120; i++)
            if (item_recipe_table[i * 7][3] & 512) {
                item_pick_pool[n] = i;
                n++;
            }
    } else {
        for (i = 0; i <= 120; i++)
            if (item_recipe_table[i * 7][3] & 8) {
                item_pick_pool[n] = i;
                n++;
            }
    }
    if (n > 0) {
        k = rand() % n;
        result = item_pick_pool[k];
        if (result == previous) {
            k++;
            if (k >= n)
                k = 0;
            result = item_pick_pool[k];
        }
    } else
        result = -1;
    return result;
}

int item_pool_pick_by_mode_b(int mode, int previous)
{
    int i, n = 0, k, result;
    if (mode) {
        for (i = 0; i <= 120; i++)
            if (item_recipe_table[i * 7][3] & 128) {
                item_pick_pool[n] = i;
                n = n + 1;
            }
    } else {
        for (i = 0; i <= 120; i++)
            if (item_recipe_table[i * 7][3] & 16) {
                item_pick_pool[n] = i;
                n = n + 1;
            }
    }
    if (n > 0) {
        k = rand() % n;
        result = item_pick_pool[k];
        if (result == previous) {
            if (++k >= n)
                k = 0;
            result = item_pick_pool[k];
        }
    } else
        result = -1;
    return result;
}

int item_pool_pick_same_category(int current)
{
    int i, n, m, k, result, same[192];
    const ItemInfo *selected;
    if (current < 0 || current > 120)
        return -1;
    n = 0;
    for (i = 0; i <= 120; i++)
        if (item_recipe_table[i * 7][3] & 32) {
            item_pick_pool[n] = i;
            n = n + 1;
        }
    m = 0;
    for (i = 0, selected = &item_definitions[current + 1]; i < n; i++)
        if (selected->rank == item_definitions[item_pick_pool[i] + 1].rank) {
            same[m] = item_pick_pool[i];
            m = m + 1;
        }
    if (m > 0) {
        k = rand() % m;
        result = same[k];
        if (result == current) {
            k++;
            if (k >= m)
                k = 0;
            result = same[k];
        }
    } else
        result = -1;
    return result;
}

int item_pool_pick_other_group(int current)
{
    int i, n, m, k, result;
    int peers[192];
    int attribute = item_definitions[current + 1].category;
    int category = item_definitions[current + 1].rank;

    n = 0;
    switch (category) {
    case 1:
    case 2:
    case 3:
        for (i = 0; i <= 120; i++) {
            if (item_definitions[i + 1].rank == category) {
                peers[n] = i;
                n++;
            }
        }
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        for (i = 0; i <= 120; i++) {
            if (item_definitions[i + 1].rank <= 3) {
                peers[n] = i;
                n++;
            }
        }
        break;
    }

    m = 0;
    for (i = 0; i < n; i++) {
        if (item_definitions[peers[i] + 1].category != attribute) {
            item_pick_pool[m] = peers[i];
            m++;
        }
    }

    if (m > 0) {
        k = rand() % m;
        result = item_pick_pool[k];
        if (result == current) {
            k++;
            if (k >= m)
                k = 0;
            result = item_pick_pool[k];
        }
    } else
        result = -1;
    return result;
}

int item_mix_roll_bonus_flag(int item, int slot, int special)
{
    int flags = item_recipe_table[item * 7 + slot][4];
    int bits[32];
    int n = 0;

    if (!flags)
        return 0;
    if (special == 1) {
        if (flags & 32) {
            bits[n] = 32;
            n++;
        }
    } else {
        if (flags & 1) {
            bits[n] = 1;
            n++;
        }
        if (flags & 2) {
            bits[n] = 2;
            n++;
        }
        if (flags & 4) {
            bits[n] = 4;
            n++;
        }
        if (flags & 8) {
            bits[n] = 8;
            n++;
        }
        if (flags & 16) {
            bits[n] = 16;
            n++;
        }
        if (flags & 128) {
            bits[n] = 128;
            n++;
        }
        if (flags & 256) {
            bits[n] = 256;
            n++;
        }
        if (flags & 512) {
            bits[n] = 512;
            n++;
        }
        if (flags & 1024) {
            bits[n] = 1024;
            n++;
        }
        if (flags & 2048) {
            bits[n] = 2048;
            n++;
        }
    }
    return bits[rand() % n];
}

void shop_item_mix_execute(int a, int b, int effect)
{
    int i, j, k, w, y, x;
    int found, amount, chance, multiply;
    int n, m, category, chosen, special = 0;

    shop_mix_result_items[0] = -1;
    shop_mix_result_items[1] = -1;
    shop_mix_result_items[2] = -1;
    shop_mix_result_items[3] = -1;
    shop_mix_result_kind = 1;
    shop_mix_result_last_index = 0;
    shop_mix_special_recipe_hit = 0;
    shop_mix_special_effect_index = -1;
    shop_mix_bonus_result = 0;

    found = -1;
    amount = 0;
    chance = 0;
    multiply = -1;

    for (i = 0; i <= 120; i++) {
        if (found != -1)
            break;
        for (j = 0; j < 7; j++) {
            switch (item_recipe_table[i * 7 + j][0]) {
            case 192:
            case 193:
            case 194:
                w = item_recipe_table[i * 7 + j][0] - 192;
                for (k = 0; shop_mix_recipe_group_lists[w][k] != -1; k++) {
                    x = shop_mix_recipe_group_lists[w][k];
                    y = item_recipe_table[i * 7 + j][1];
                    if ((x == a && y == b) || (x == b && y == a)) {
                        amount += item_recipe_table[i * 7 + j][5];
                        chance += item_recipe_table[i * 7 + j][6];
                        found = i;
                        break;
                    }
                }
                break;
            }
            if (found != -1)
                break;
            switch (item_recipe_table[i * 7 + j][1]) {
            case 192:
            case 193:
            case 194:
                w = item_recipe_table[i * 7 + j][1] - 192;
                for (k = 0; shop_mix_recipe_group_lists[w][k] != -1; k++) {
                    x = item_recipe_table[i * 7 + j][0];
                    y = shop_mix_recipe_group_lists[w][k];
                    if ((x == a && y == b) || (x == b && y == a)) {
                        amount += item_recipe_table[i * 7 + j][5];
                        chance += item_recipe_table[i * 7 + j][6];
                        found = i;
                        break;
                    }
                }
                break;
            }
            if (found != -1)
                break;
            x = item_recipe_table[i * 7 + j][0];
            y = item_recipe_table[i * 7 + j][1];
            if ((x == a && y == b) || (x == b && y == a)) {
                amount += item_recipe_table[i * 7 + j][5];
                chance += item_recipe_table[i * 7 + j][6];
                found = i;
                break;
            }
        }
    }

    switch (effect) {
    case 151:
        shop_mix_special_effect_index = 0;
        shop_mix_result_items[0] = 182;
        item_inventory_add_one(shop_mix_result_items[0]);
        return;
    case 158:
        shop_mix_special_effect_index = 1;
        if (a < 0 || a > 120)
            break;
        category = 1;
        n = 0;
        for (i = 0; i <= 120; i++) {
            if (item_definitions[a + 1].category == item_definitions[i + 1].category) {
                if (item_definitions[i + 1].rank <= 6) {
                    shop_mix_candidate_items[n] = i;
                    n++;
                    if (item_definitions[i + 1].rank > category)
                        category = item_definitions[i + 1].rank;
                }
            }
        }
        if (n == 0)
            break;
        m = 0;
        for (i = 0; i < n; i++) {
            if (item_definitions[shop_mix_candidate_items[i] + 1].rank == category) {
                item_pick_pool[m] = shop_mix_candidate_items[i];
                m++;
            }
        }
        if (m > 0) {
            k = rand() % m;
            chosen = item_pick_pool[k];
            if (chosen == a) {
                k++;
                if (k >= m)
                    k = 0;
                chosen = item_pick_pool[k];
            }
        } else
            chosen = -1;
        shop_mix_result_items[0] = chosen;
        if (shop_mix_result_items[0] != 0) {
            shop_mix_result_items[0] = chosen;
            shop_mix_result_kind = 0;
            shop_mix_result_flags |= 1;
            item_inventory_add_one(shop_mix_result_items[0]);
            return;
        }
        break;
    case 150:
        shop_mix_special_effect_index = 2;
        shop_mix_result_items[0] = item_pool_pick_same_category(a);
        if (shop_mix_result_items[0] != -1) {
            shop_mix_result_items[3] = a;
            shop_mix_result_kind = 2;
            shop_mix_result_flags |= 1;
            item_inventory_add_one(shop_mix_result_items[0]);
            return;
        }
        break;
    case 154:
        shop_mix_special_effect_index = 3;
        if (found >= 0 && found <= 120) {
            shop_mix_result_items[0] = item_pool_pick_other_group(found);
            shop_mix_result_items[1] = item_pool_pick_other_group(found);
            shop_mix_result_items[2] = item_pool_pick_other_group(found);
        }
        if (shop_mix_result_items[0] != -1 && shop_mix_result_items[1] != -1 &&
            shop_mix_result_items[2] != -1) {
            shop_mix_result_kind = 0;
            shop_mix_result_last_index = 2;
            shop_mix_result_flags |= 1;
            item_inventory_add_one(shop_mix_result_items[0]);
            item_inventory_add_one(shop_mix_result_items[1]);
            item_inventory_add_one(shop_mix_result_items[2]);
            return;
        }
        break;
    case 155:
        shop_mix_special_effect_index = 4;
        shop_mix_result_items[0] = item_pool_pick_by_mode_b(1, -1);
        if (shop_mix_result_items[0] != -1) {
            shop_mix_result_kind = 0;
            shop_mix_result_flags |= 1;
            item_inventory_add_one(shop_mix_result_items[0]);
            return;
        }
        break;
    case 156:
        shop_mix_special_effect_index = 5;
        shop_mix_result_items[0] = item_pool_pick_by_mode_a(1, -1);
        if (shop_mix_result_items[0] != -1) {
            shop_mix_result_kind = 0;
            shop_mix_result_flags |= 1;
            item_inventory_add_one(shop_mix_result_items[0]);
            return;
        }
        break;
    case 152:
        shop_mix_special_effect_index = 6;
        amount += 30;
        break;
    case 153:
        shop_mix_special_effect_index = 7;
        multiply = 2;
        break;
    case 157:
        shop_mix_special_effect_index = 8;
        shop_mix_success_boost_state = 1;
        break;
    }

    for (k = 0, special = 0; special_recipe_item_ids[k] != -1; k++) {
        if (special_recipe_item_ids[k] == found) {
            special = 1;
            break;
        }
    }
    if (special) {
        if (!(item_status_flags[found] & 8192)) {
            shop_mix_special_recipe_hit = 1;
            shop_mix_result_items[0] = 182;
            item_inventory_add_one(shop_mix_result_items[0]);
            switch (multiply) {
            case 2:
                switch (shop_mix_result_last_index) {
                case 0:
                    if (rand() % 2) {
                        shop_mix_result_last_index = 2;
                        shop_mix_result_items[1] = shop_mix_result_items[0];
                        shop_mix_result_items[2] = shop_mix_result_items[0];
                        item_inventory_add_one(shop_mix_result_items[1]);
                        item_inventory_add_one(shop_mix_result_items[2]);
                    } else {
                        shop_mix_result_last_index = 1;
                        shop_mix_result_items[1] = shop_mix_result_items[0];
                        item_inventory_add_one(shop_mix_result_items[1]);
                    }
                    break;
                case 1:
                    if (shop_mix_bonus_result)
                        shop_mix_result_kind = 0;
                    item_inventory_remove_one(shop_mix_result_items[1]);
                    shop_mix_result_items[1] = shop_mix_result_items[0];
                    item_inventory_add_one(shop_mix_result_items[1]);
                    break;
                case 2:
                    if (shop_mix_bonus_result)
                        shop_mix_result_kind = 0;
                    item_inventory_remove_one(shop_mix_result_items[1]);
                    item_inventory_remove_one(shop_mix_result_items[2]);
                    shop_mix_result_items[1] = shop_mix_result_items[0];
                    shop_mix_result_items[2] = shop_mix_result_items[0];
                    item_inventory_add_one(shop_mix_result_items[1]);
                    item_inventory_add_one(shop_mix_result_items[2]);
                    break;
                }
                break;
            default:
                break;
            }
            return;
        }
    }

    if (shop_mix_success_boost_state == 2) {
        shop_mix_success_boost_state = 0;
        if (amount < 99)
            amount = 99;
    }

    if (found != -1) {
        for (;;) {
            if ((rand() % 101 <= amount || shop_debug_flags[4]) && (1 - shop_debug_flags[6])) {
                if (rand() % 101 <= chance || shop_debug_flags[5]) {
                    shop_mix_bonus_result = item_mix_roll_bonus_flag(found, j, 0);
                    switch (shop_mix_bonus_result) {
                    case 0:
                        break;
                    case 1:
                        shop_mix_result_items[3] = found;
                        shop_mix_result_items[0] = shop_item_pick_random_in_group(found, 0);
                        if (shop_mix_result_items[0] != -1) {
                            shop_mix_result_kind = 2;
                            shop_mix_result_flags |= 1;
                            shop_mix_success_boost_state = 0;
                            item_inventory_add_one(shop_mix_result_items[0]);
                        }
                        break;
                    case 2:
                        shop_mix_result_items[3] = found;
                        shop_mix_result_items[0] = shop_item_pick_random_in_group(found, 1);
                        shop_mix_result_items[1] = shop_item_pick_random_in_group(found, 1);
                        if (shop_mix_result_items[0] != -1 && shop_mix_result_items[1] != -1) {
                            shop_mix_result_kind = 2;
                            shop_mix_result_flags |= 1;
                            shop_mix_result_last_index = 1;
                            shop_mix_success_boost_state = 0;
                            item_inventory_add_one(shop_mix_result_items[0]);
                            item_inventory_add_one(shop_mix_result_items[1]);
                        }
                        break;
                    case 4:
                        shop_mix_result_items[3] = found;
                        shop_mix_result_items[0] = shop_item_pick_random_in_group(found, 2);
                        shop_mix_result_items[1] = shop_item_pick_random_in_group(found, 2);
                        shop_mix_result_items[2] = shop_item_pick_random_in_group(found, 2);
                        if (shop_mix_result_items[0] != -1 && shop_mix_result_items[1] != -1 &&
                            shop_mix_result_items[2] != -1) {
                            shop_mix_result_kind = 2;
                            shop_mix_result_flags |= 1;
                            shop_mix_result_last_index = 2;
                            shop_mix_success_boost_state = 0;
                            item_inventory_add_one(shop_mix_result_items[0]);
                            item_inventory_add_one(shop_mix_result_items[1]);
                            item_inventory_add_one(shop_mix_result_items[2]);
                        }
                        break;
                    case 8:
                        shop_mix_result_items[3] = found;
                        shop_mix_result_items[0] = item_pool_pick_by_mode_a(0, found);
                        if (shop_mix_result_items[0] != -1) {
                            shop_mix_result_kind = 2;
                            shop_mix_result_flags |= 1;
                            shop_mix_success_boost_state = 0;
                            item_inventory_add_one(shop_mix_result_items[0]);
                        }
                        break;
                    case 16:
                        shop_mix_result_items[3] = found;
                        shop_mix_result_items[0] = item_pool_pick_by_mode_b(0, found);
                        if (shop_mix_result_items[0] != -1) {
                            shop_mix_result_kind = 2;
                            shop_mix_result_flags |= 1;
                            shop_mix_success_boost_state = 0;
                            item_inventory_add_one(shop_mix_result_items[0]);
                        }
                        break;
                    case 1024:
                        shop_mix_result_items[3] = found;
                        shop_mix_result_items[0] = found;
                        shop_mix_result_items[1] = found;
                        if (shop_mix_result_items[0] != -1 && shop_mix_result_items[1] != -1) {
                            shop_mix_result_kind = 2;
                            shop_mix_result_flags |= 1;
                            shop_mix_result_last_index = 1;
                            shop_mix_success_boost_state = 0;
                            item_inventory_add_one(shop_mix_result_items[0]);
                            item_inventory_add_one(shop_mix_result_items[1]);
                        }
                        break;
                    case 2048:
                        shop_mix_result_items[3] = found;
                        shop_mix_result_items[0] = found;
                        shop_mix_result_items[1] = found;
                        shop_mix_result_items[2] = found;
                        if (shop_mix_result_items[0] != -1 && shop_mix_result_items[1] != -1 &&
                            shop_mix_result_items[2] != -1) {
                            shop_mix_result_kind = 2;
                            shop_mix_result_flags |= 1;
                            shop_mix_result_last_index = 2;
                            shop_mix_success_boost_state = 0;
                            item_inventory_add_one(shop_mix_result_items[0]);
                            item_inventory_add_one(shop_mix_result_items[1]);
                            item_inventory_add_one(shop_mix_result_items[2]);
                        }
                        break;
                    }
                    switch (shop_mix_result_kind) {
                    case 1:
                        if (!shop_mix_success_boost_state) {
                            shop_mix_result_items[0] = 182;
                            item_inventory_add_one(shop_mix_result_items[0]);
                        }
                        return;
                    default:
                        break;
                    }
                    break;
                }
                if (found == -1) {
                    if (!shop_mix_success_boost_state) {
                        shop_mix_result_items[0] = 182;
                        item_inventory_add_one(shop_mix_result_items[0]);
                    }
                    break;
                }
                shop_mix_result_kind = 0;
                shop_mix_result_flags |= 1;
                shop_mix_success_boost_state = 0;
                shop_mix_result_items[0] = found;
                item_inventory_add_one(shop_mix_result_items[0]);
                break;
            }
            if (!shop_mix_success_boost_state) {
                shop_mix_result_items[0] = 182;
                item_inventory_add_one(shop_mix_result_items[0]);
            }
            break;
        }
        switch (multiply) {
        case 2:
            switch (shop_mix_result_last_index) {
            case 0:
                if (rand() % 2) {
                    shop_mix_result_last_index = 2;
                    shop_mix_result_items[1] = shop_mix_result_items[0];
                    shop_mix_result_items[2] = shop_mix_result_items[0];
                    item_inventory_add_one(shop_mix_result_items[1]);
                    item_inventory_add_one(shop_mix_result_items[2]);
                } else {
                    shop_mix_result_last_index = 1;
                    shop_mix_result_items[1] = shop_mix_result_items[0];
                    item_inventory_add_one(shop_mix_result_items[1]);
                }
                break;
            case 1:
                if (shop_mix_bonus_result == 1024 || shop_mix_bonus_result == 2048)
                    shop_mix_result_kind = 0;
                item_inventory_remove_one(shop_mix_result_items[1]);
                shop_mix_result_items[1] = shop_mix_result_items[0];
                item_inventory_add_one(shop_mix_result_items[1]);
                break;
            case 2:
                if (shop_mix_bonus_result == 1024 || shop_mix_bonus_result == 2048)
                    shop_mix_result_kind = 0;
                item_inventory_remove_one(shop_mix_result_items[1]);
                item_inventory_remove_one(shop_mix_result_items[2]);
                shop_mix_result_items[1] = shop_mix_result_items[0];
                shop_mix_result_items[2] = shop_mix_result_items[0];
                item_inventory_add_one(shop_mix_result_items[1]);
                item_inventory_add_one(shop_mix_result_items[2]);
                break;
            }
            break;
        default:
            break;
        }
        return;
    }
    if (!shop_mix_success_boost_state) {
        shop_mix_result_items[0] = 182;
        item_inventory_add_one(shop_mix_result_items[0]);
        switch (multiply) {
        case 2:
            switch (shop_mix_result_last_index) {
            case 0:
                if (rand() % 2) {
                    shop_mix_result_last_index = 2;
                    shop_mix_result_items[1] = shop_mix_result_items[0];
                    shop_mix_result_items[2] = shop_mix_result_items[0];
                    item_inventory_add_one(shop_mix_result_items[1]);
                    item_inventory_add_one(shop_mix_result_items[2]);
                } else {
                    shop_mix_result_last_index = 1;
                    shop_mix_result_items[1] = shop_mix_result_items[0];
                    item_inventory_add_one(shop_mix_result_items[1]);
                }
                break;
            case 1:
                if (shop_mix_bonus_result == 1024 || shop_mix_bonus_result == 2048)
                    shop_mix_result_kind = 0;
                item_inventory_remove_one(shop_mix_result_items[1]);
                shop_mix_result_items[1] = shop_mix_result_items[0];
                item_inventory_add_one(shop_mix_result_items[1]);
                break;
            case 2:
                if (shop_mix_bonus_result == 1024 || shop_mix_bonus_result == 2048)
                    shop_mix_result_kind = 0;
                item_inventory_remove_one(shop_mix_result_items[1]);
                item_inventory_remove_one(shop_mix_result_items[2]);
                shop_mix_result_items[1] = shop_mix_result_items[0];
                shop_mix_result_items[2] = shop_mix_result_items[0];
                item_inventory_add_one(shop_mix_result_items[1]);
                item_inventory_add_one(shop_mix_result_items[2]);
                break;
            }
            break;
        default:
            break;
        }
    }
}

int shop_item_mix_preview_result(int a, int b, int unused_c, int j)
{
    int i, k, w, y, x;
    int found, amount, chance, special;

    amount = 0;
    chance = 0;
    found = -1;

    for (i = 0; i <= 120; i++) {
        if (found != -1)
            break;
        for (j = 0; j < 7; j++) {
            switch (item_recipe_table[i * 7 + j][0]) {
            case 192:
            case 193:
            case 194:
                w = item_recipe_table[i * 7 + j][0] - 192;
                for (k = 0; shop_mix_recipe_group_lists[w][k] != -1; k++) {
                    x = shop_mix_recipe_group_lists[w][k];
                    y = item_recipe_table[i * 7 + j][1];
                    if ((x == a && y == b) || (x == b && y == a)) {
                        amount += item_recipe_table[i * 7 + j][5];
                        chance += item_recipe_table[i * 7 + j][6];
                        found = i;
                        break;
                    }
                }
                break;
            }
            if (found != -1)
                break;
            switch (item_recipe_table[i * 7 + j][1]) {
            case 192:
            case 193:
            case 194:
                w = item_recipe_table[i * 7 + j][1] - 192;
                for (k = 0; shop_mix_recipe_group_lists[w][k] != -1; k++) {
                    x = item_recipe_table[i * 7 + j][0];
                    y = shop_mix_recipe_group_lists[w][k];
                    if ((x == a && y == b) || (x == b && y == a)) {
                        amount += item_recipe_table[i * 7 + j][5];
                        chance += item_recipe_table[i * 7 + j][6];
                        found = i;
                        break;
                    }
                }
                break;
            }
            if (found != -1)
                break;
            x = item_recipe_table[i * 7 + j][0];
            y = item_recipe_table[i * 7 + j][1];
            if ((x == a && y == b) || (x == b && y == a)) {
                amount += item_recipe_table[i * 7 + j][5];
                chance += item_recipe_table[i * 7 + j][6];
                found = i;
                break;
            }
        }
    }

    if (found == -1)
        return 135;
    if (chance < 50) {
        if (item_status_flags[found] & shop_item_status_bits[j])
            return found;
    }

    for (k = 0, special = 0; special_recipe_item_ids[k] != -1; k++) {
        if (special_recipe_item_ids[k] == found) {
            special = 1;
            break;
        }
    }
    if (special && !(item_status_flags[found] & 8192))
        return 134;
    if (special) {
        if (amount < 50)
            return 132;
        if (chance < 50)
            return 131;
        return 133;
    }
    if (amount < 50)
        return 129;
    if (chance < 50)
        return 128;
    return 130;
}
