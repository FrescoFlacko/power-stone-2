/* @unit 0c11e5bc-0c11eae8 @fill 00 -extra=a=400 */
#include "ps2_item.h"
extern int item_catalog_flags[], item_status_flags[], item_stock_counts[];
typedef ItemInfo Item;
extern Item item_definitions[];
int item_catalog_match_category_mask(int index, int requested)
{
    register int result = 0;
    if (requested & 1) {
        if (item_catalog_flags[index] & 1)
            result |= 1;
    }
    if (requested & 2) {
        if (item_catalog_flags[index] & 2)
            result |= 2;
    }
    if (requested & 4) {
        if (item_catalog_flags[index] & 4)
            result |= 4;
    }
    if (requested & 8) {
        if (item_catalog_flags[index] & 8)
            result |= 8;
    }
    if (16 & requested) {
        if (item_catalog_flags[index] & 16)
            result |= 16;
    }
    if (requested & 32) {
        if (item_catalog_flags[index] & 32)
            result |= 32;
    }
    if (64 & requested) {
        if (item_catalog_flags[index] & 64)
            result |= 64;
    }
    if (requested & 128) {
        if (item_catalog_flags[index] & 128)
            result |= 128;
    }
    if (requested & 32768) {
        if (item_status_flags[index] & 64)
            result |= 64;
    }
    if (requested & 65536) {
        if (item_status_flags[index] & 128)
            result |= 128;
    }
    if (requested & 131072) {
        if (item_status_flags[index] & 256)
            result |= 256;
    }
    if (requested & 262144) {
        if (item_status_flags[index] & 512)
            result |= 512;
    }
    if (requested & 16384) {
        if (item_status_flags[index] & 32)
            result |= 32;
    }
    if (requested & 0x200000) {
        if (item_definitions[index + 1].category == 7)
            result |= 0x200000;
    }
    if (requested & 0x400000) {
        if (item_definitions[index + 1].category == 6)
            result |= 0x400000;
    }
    return result;
}

int item_catalog_match_status_mask(int index, int requested)
{
    int count;
    int first, second, third;
    count = 0;
    first = requested & 0x80000;
    if (first)
        count++;
    second = requested & 0x2000;
    if (second)
        count++;
    third = requested & 0x100;
    if (third)
        count++;
    if (!count) {
        count |= 0x80000;
        count |= 0x2000;
        count |= 0x100;
        return count;
    }
    count = 0;
    if (first) {
        if (item_status_flags[index] & 0x400)
            count |= 0x80000;
    }
    if (requested & 0x800000) {
        if (item_status_flags[index] & 0x4000)
            count |= 0x800000;
    }
    if (second) {
        if (item_status_flags[index] & 0x10)
            count |= 0x2000;
    }
    if (third) {
        if (item_stock_counts[index] > 0)
            count |= 0x100;
    }
    return count;
}

extern int item_list_ids[];
extern int item_list_count;

extern const short item_catalog_sort_order[];
#define ITEM_ORDER item_catalog_sort_order
#define ORDER_CAPACITY 192

int item_catalog_match_rank_mask(int index, int requested)
{
    int result = 0;
    if (requested & 1) {
        if (item_definitions[index + 1].rank == 1)
            result = 1;
    }
    if (requested & 2) {
        if (item_definitions[index + 1].rank == 2)
            result |= 2;
    }
    if (requested & 4) {
        if (item_definitions[index + 1].rank == 3)
            result |= 4;
    }
    if (requested & 8) {
        if (item_definitions[index + 1].rank == 4)
            result |= 8;
    }
    if (requested & 16) {
        if (item_definitions[index + 1].rank == 5)
            result |= 16;
    }
    if (requested & 32) {
        if (item_definitions[index + 1].rank == 6)
            result |= 32;
    }
    if (requested & 64) {
        if (item_definitions[index + 1].rank == 7)
            result |= 64;
    }
    if (requested & 128) {
        if (item_definitions[index + 1].rank == 8)
            result |= 128;
    }
    return result;
}

void item_catalog_sort_filtered_list(void)
{
    unsigned char sorted[ORDER_CAPACITY];
    int i, j, count;
    for (i = 0; i < item_list_count; i++)
        sorted[i] = item_list_ids[i];
    count = 0;
    for (i = 0; i < ORDER_CAPACITY; i++) {
        int value = ITEM_ORDER[i];
        if (value == -1)
            break;
        for (j = 0; j < item_list_count; j++) {
            if (value == item_list_ids[j]) {
                sorted[count] = value;
                item_list_ids[j] = -1;
                count++;
            }
        }
    }
    for (i = 0; i < count; i++)
        item_list_ids[i] = sorted[i];
}

int item_catalog_find_order_index(int item)
{
    const short *order;
    int index = 0;
    for (order = ITEM_ORDER; order < ITEM_ORDER + ORDER_CAPACITY;) {

        int value = *order++;
        if (value == -1)
            break;
        if (value == item)
            return index;
        ++index;
    }
    return 0;
}

void item_catalog_build_list_category(int mask)
{
    int item;
    item_list_count = 0;
    for (item = 0; item_catalog_flags[item] != -1; ++item) {
        if (item_catalog_match_category_mask(item, mask)) {
            if (item_catalog_match_status_mask(item, mask)) {
                item_list_ids[item_list_count] = item;
                ++item_list_count;
            }
        }
    }
    item_catalog_sort_filtered_list();
    item_list_ids[item_list_count] = -1;
}

void item_catalog_build_list_rank(int mask, int rank)
{
    int item;
    item_list_count = 0;
    item = 0;
    while (item_catalog_flags[item] != -1) {
        if (item > 182)
            break;
        if (item_catalog_match_rank_mask(item, rank)) {
            if (item_catalog_match_status_mask(item, mask)) {
                item_list_ids[item_list_count] = item;
                ++item_list_count;
            }
        }
        ++item;
    }
    item_catalog_sort_filtered_list();
    item_list_ids[item_list_count] = -1;
}

int item_catalog_count_by_category(int mask)
{
    int count = 0;
    int item;
    for (item = 0; item_catalog_flags[item] != -1; ++item) {
        if (item_catalog_match_category_mask(item, mask)) {
            if (item_catalog_match_status_mask(item, mask))
                ++count;
        }
    }
    return count;
}

int item_catalog_count_by_rank(int mask, int rank)
{
    int count = 0;
    int item;
    for (item = 0; item_catalog_flags[item] != -1; ++item) {
        if (item_catalog_match_rank_mask(item, rank)) {
            if (item_catalog_match_status_mask(item, mask))
                ++count;
        }
    }
    return count;
}
