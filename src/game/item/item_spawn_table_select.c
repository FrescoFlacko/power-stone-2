/* @unit 0c0d052c-0c0d0cc8 @fill 00 -extra=a=400 */
#include "ps2_item_tables.h"
#include "ps2_actor.h"
#include "ps2_item.h"

typedef struct {
    short *items;
    int count;
} CategoryRank;


typedef struct {
    unsigned char pad0[0x62a];
    short special_chance;
    unsigned char pad62c[0x120];
    signed char entries[20][2];
    int count;
    int level;
} StageConfig;


extern void debug_text_draw_string(const char *);
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);
extern int rand(void);
extern int round_is_stage_three_battle_sub(void);
extern int stage_item_pool_pop_queued(void);
extern int item_spawn_relay_seven_args(int, int, int, int, int, int, int);
extern void stage_slot_enqueue_pending_value(int);

extern const char item_table_debug_header_text[];
extern const char item_table_count_format[];
extern float item_spawn_level_chances[];
extern float item_rank_cumulative_weights[1][7];
extern int item_spawn_mode1_kinds[4];
extern float item_spawn_mode1_kind_weights[4];
extern ItemInfo item_definitions[];
extern ItemCategoryColumn item_definition_categories[];
extern short item_category_rank_item_ids[];
extern CategoryRank item_category_rank_lists[8][7];
extern int item_category_totals[7];
extern int item_category_items_total;
extern short item_recent_history[10];
extern int item_recent_history_count;
extern GamePlayer player_table[];
extern StageConfig stage_control;
extern signed char stage_item_queue_count;
extern signed char data_0c5429cb;
extern signed char item_spawn_unlock_table[];

void item_table_debug_print_counts(void)
{
    int category, rank;
    int subtotal;
    int grand_total;

    debug_text_set_cursor(30, 19);
    debug_text_draw_string(item_table_debug_header_text);
    grand_total = 0;
    for (category = 0; category < 8; category++) {
        subtotal = 0;
        for (rank = 0; rank < 7; rank++) {
            debug_text_set_cursor(category * 3 + 30, rank + 20);
            debug_text_printf(item_table_count_format,
                              item_category_rank_lists[category][rank].count);
            subtotal += item_category_rank_lists[category][rank].count;
        }
        debug_text_set_cursor(category * 3 + 30, rank + 21);
        debug_text_printf(item_table_count_format, subtotal);
        grand_total += subtotal;
    }
    debug_text_set_cursor(category * 3 + 30, rank + 21);
    debug_text_printf(item_table_count_format, grand_total);
}

void item_table_rebuild_categories(void)
{
    int category, rank, id, start;
    int n = 0;

    for (category = 0; category < 7; category++) {
        for (rank = 1; rank <= 7; rank++) {
            start = n;
            for (id = 0; id <= 121; id++) {
                if (item_definitions[id].category == category &&
                    item_definitions[id].rank == rank) {
                    if (item_spawn_unlock_table[id]) {
                        item_category_rank_item_ids[n] = id;
                        n++;
                    }
                }
            }
            item_category_rank_lists[category][rank - 1].items =
                &item_category_rank_item_ids[start];
            item_category_rank_lists[category][rank - 1].count = n - start;
        }
    }
    for (category = 0; category < 7; category++) {
        item_category_totals[category] = 0;
        for (rank = 0; rank < 7; rank++) {
            item_category_totals[category] += item_category_rank_lists[category][rank].count;
        }
    }
    item_category_items_total = 0;
    for (category = 0; category < 7; category++) {
        item_category_items_total += item_category_totals[category];
    }
}

void item_recent_history_reset(void)
{
    int i;

    for (i = 0; i < 10; i++) {
        item_recent_history[i] = 0;
    }
    item_recent_history_count = 0;
}

int item_table_roll_weighted_id(float *weights)
{
    float cdf[8];
    float total;
    float sample;
    float r;
    int i;
    int category;
    int rank;
    int idx;
    int item;

    total = 0.0f;
    cdf[0] = weights[0];
    cdf[0] *= (float)item_category_totals[0];
    total += cdf[0];
    for (i = 1; i < 7; i++) {
        cdf[i] = weights[i] - weights[i - 1];
        cdf[i] *= (float)item_category_totals[i];
        total += cdf[i];
    }
    cdf[0] /= total;
    for (i = 1; i < 7; i++) {
        cdf[i] /= total;
        cdf[i] += cdf[i - 1];
    }
    r = ((float)(rand() % 1024) + 1.0f) / 1024.0f;
    for (i = 0; i < 7; i++) {
        if (cdf[i] == 0.0f)
            continue;
        if (i > 0 && cdf[i] == cdf[i - 1])
            continue;
        sample = cdf[i];
        category = i;
        if (sample > r)
            break;
    }

    total = 0.0f;
    cdf[0] = item_rank_cumulative_weights[0][0];
    cdf[0] *= (float)item_category_rank_lists[category][0].count;
    total += cdf[0];
    for (i = 1; i < 7; i++) {
        cdf[i] = item_rank_cumulative_weights[0][i] - item_rank_cumulative_weights[0][i - 1];
        cdf[i] *= (float)item_category_rank_lists[category][i].count;
        total += cdf[i];
    }
    cdf[0] /= total;
    for (i = 1; i < 7; i++) {
        cdf[i] /= total;
        cdf[i] += cdf[i - 1];
    }
    r = ((float)(rand() % 1024) + 1.0f) / 1024.0f;
    for (i = 0; i < 7; i++) {
        if (cdf[i] == 0.0f)
            continue;
        if (i > 0 && cdf[i] == cdf[i - 1])
            continue;
        sample = cdf[i];
        rank = i;
        if (sample > r)
            break;
    }

    idx = rand() % item_category_rank_lists[category][rank].count;
    item = item_category_rank_lists[category][rank].items[idx];
    return item;
}

int item_table_pick_filtered_id(float *weights)
{
    int remaining = 5;
    int item;
    int accept;
    int i;

    for (;;) {
        item = item_table_roll_weighted_id(weights);
        if (round_is_stage_three_battle_sub()) {
            if (item_definitions[item].category == 6)
                continue;
        }
        if (item_definitions[item].model < 0)
            continue;
        if (remaining > 0) {
            remaining--;
            accept = 1;
            for (i = 0; i < 10; i++) {
                if (item_recent_history[i] == item) {
                    accept = 0;
                    break;
                }
            }
        } else {
            accept = 1;
        }
        if (accept != 1)
            continue;
        break;
    }

    item_recent_history[item_recent_history_count] = item;
    item_recent_history_count++;
    if (item_recent_history_count >= 10)
        item_recent_history_count = 0;
    return item;
}

int item_spawn_pick_linked_entry(int *out)
{
    int i;
    int kind;
    float roll;

    roll = ((float)(rand() % 1024) + 1.0f) / 1024.0f;
    for (i = 0; i < stage_control.count; i++) {
        if (i == stage_control.count - 1) {
            kind = stage_control.entries[i][0];
            *out = stage_control.entries[i][1];
            break;
        }
        if ((float)(i + 1) / (float)stage_control.count > roll) {
            kind = stage_control.entries[i][0];
            *out = stage_control.entries[i][1];
            break;
        }
    }
    if (player_table[*out].present == 0) {
        *out = -1;
        kind = 0;
    } else if (player_table[*out].health <= 0.0f) {
        *out = -1;
        kind = 0;
    } else if (player_table[*out].busy == 1) {
        *out = -1;
        kind = 0;
    }
    if (round_is_stage_three_battle_sub() && item_definition_categories[kind].category == 6) {
        *out = -1;
        kind = 0;
    }
    return kind;
}

int item_spawn_roll_mode1_kind(void)
{
    float sample;
    float r;
    int i;
    int kind;

    r = ((float)(rand() % 1024) + 1.0f) / 1024.0f;
    for (i = 0; i < 4u; i++) {
        if (item_spawn_mode1_kind_weights[i] == 0.0f) {
            continue;
        }
        if (i > 0 && item_spawn_mode1_kind_weights[i] == item_spawn_mode1_kind_weights[i - 1]) {
            continue;
        }
        sample = item_spawn_mode1_kind_weights[i];
        kind = item_spawn_mode1_kinds[i];
        if (sample > r) {
            break;
        }
    }
    return kind;
}

int item_spawn_select_and_create(int mode, int arg, int special, int pos, int extra,
                                 float *fallback)
{
    int kind = 0;
    int linked = 0;
    int variant = 0;
    int owner = -1;
    int result;

    int m = mode;
    if (m == 1) {
        kind = item_spawn_roll_mode1_kind();
    } else {
        if (special && stage_item_queue_count > 0) {
            if ((float)(rand() % 256) / 256.0f * 100.0f <
                (float)((StageConfig *)(unsigned int)&stage_control)->special_chance) {
                kind = 193;
                variant = stage_item_pool_pop_queued();
            }
        }
        if (!kind) {
            if (data_0c5429cb != 0) {
                if (((StageConfig *)(unsigned int)&stage_control)->count > 0) {
                    if ((float)(rand() % 1024) / 1024.0f * 100.0f <
                        item_spawn_level_chances
                            [(((StageConfig *)(unsigned int)&stage_control)->level - 1) & 4]) {
                        kind = item_spawn_pick_linked_entry(&owner);
                        if (kind)
                            linked = 1;
                    }
                }
            }
            if (!kind)
                kind = item_table_pick_filtered_id(fallback);
        }
    }
    result = item_spawn_relay_seven_args(kind, variant, arg, linked, pos, extra, owner);
    if (!result) {
        if (kind == 193)
            stage_slot_enqueue_pending_value(variant);
    }
    return result;
}
