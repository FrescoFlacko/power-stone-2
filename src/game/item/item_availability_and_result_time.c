/* @unit 0c120f18-0c121200 @fill 00 -extra=a=400 */
#include "ps2_item.h"

typedef struct {
    char pad0[11];
    signed char level, mode;
} Mode;
extern ItemInfo item_definitions[];
extern Mode game_settings;
extern signed char item_spawn_unlock_table[144];
extern unsigned char item_availability_bytes[144];
extern signed char round_rule_extra_items;
extern signed char result_confirm_port;
#define UNLOCK ((unsigned char *)item_availability_bytes)
#define SPECIAL round_rule_extra_items

/* Fills the item availability table: 0 locked, 1 available, 2 newly available at the current level. */
void item_availability_table_build(int unlocked)
{
    int i;
    signed char level;
    ItemInfo *item;
    if (unlocked) {
        if (game_settings.mode == 2) {
            i = 0;
            do {
                item = &item_definitions[i];
                if (item->rank > 2 && !UNLOCK[i] && i < 129)
                    goto unavailable2;
                if (item->model >= 0 && item->category != 7)
                    item_spawn_unlock_table[i] = 1;
                else {
                unavailable2:
                    item_spawn_unlock_table[i] = 0;
                }
                i = i + 1;
            } while (i <= 143);
        } else {
            i = 0;
            do {
                item = &item_definitions[i];
                if (item->rank > game_settings.level + 2 && (!SPECIAL || !UNLOCK[i]))
                    goto unavailable;
                if (item->model >= 0 && item->category != 7 && item->category != 8)
                    item_spawn_unlock_table[i] = 1;
                else {
                unavailable:
                    item_spawn_unlock_table[i] = 0;
                }
            } while (++i <= 143);
        }
    } else {
        i = 0;
        do {
            item = &item_definitions[i];
            if (item->rank <= game_settings.level + 2 && item->category != 7) {
                item_spawn_unlock_table[i] = 1;
                if ((level = game_settings.level) && item_definitions[i].rank == level + 2)
                    item_spawn_unlock_table[i] = 2;
            } else {
                item_spawn_unlock_table[i] = 0;
            }
        } while (++i <= 121);
    }
}

typedef struct {
    char pad0[0x154];
    int round_time;
    int bonus_time;
} MatchClock;
typedef struct {
    unsigned short pressed;
    char pad[38];
} PadState;

extern MatchClock result_score_table;
extern char result_text_buffer[];
extern PadState result_pad_states[];
extern const char result_total_time_format[];
extern const char result_stage_time_format[];
extern int runtime_sprintf(char *, const char *, ...);
extern void mode_text_queue_at_cell(float x, char *text, float z);

void time_split_hms_digits(int seconds, int *digits)
{
    int *pair;
    *(pair = digits + 5) = seconds / 3600;
    seconds %= 3600;
    digits[4] = *pair % 10;
    *pair = *pair / 10;
    *(pair = digits + 3) = seconds / 60;
    seconds %= 60;
    digits[2] = *pair % 10;
    *pair = *pair / 10;
    *(pair = digits + 1) = seconds;
    digits[0] = seconds % 10;
    *pair = *pair / 10;
}

/* Prints the total (bonus + round) time and the round time as h:mm:ss into the result text. */
void result_time_text_draw(void)
{
    int digits[6];

    time_split_hms_digits(result_score_table.bonus_time + result_score_table.round_time,
                          &digits[0]);
    runtime_sprintf(result_text_buffer, result_total_time_format, digits[5], digits[4], digits[3],
                    digits[2], digits[1], digits[0]);
    mode_text_queue_at_cell(1.0f, result_text_buffer, 2.0f);
    time_split_hms_digits(result_score_table.round_time, &digits[0]);
    runtime_sprintf(result_text_buffer, result_stage_time_format, digits[5], digits[4], digits[3],
                    digits[2], digits[1], digits[0]);
    mode_text_queue_at_cell(1.0f, result_text_buffer, 3.0f);
}

int result_pad_confirm_pressed(void)
{
    return (result_pad_states[result_confirm_port].pressed & 0x8040) ? 1 : 0;
}
