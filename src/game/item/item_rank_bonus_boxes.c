/* @unit 0c121200-0c1213c4 @fill 00 */
#include "ps2_math.h"
#include "ps2_actor.h"
extern const char item_availability_debug_format[];
typedef struct {
    signed char type;
    signed char grades[8];
} GradeGroup;
typedef struct {
    char start[3];
    GradeGroup g[2];
    char tail;
} RankItem;
extern GamePlayer player_table[];
extern signed char game_mode;
extern struct {
    unsigned int count;
} score_round_counter;
extern signed char boss_battle_kind;
extern signed char difficulty_table_variant;
extern signed char difficulty_tier_rate_column;
extern unsigned char item_availability_bytes[];
extern const RankItem difficulty_tier_rates[5][5];
extern int round_stage_compute_view_point(int, Vec3 *);
extern void *item_box_spawn(Vec3 *, int, int, int, int);
extern void debug_text_set_cursor(int, int);
extern int debug_text_printf(const char *, ...);

void item_rank_bonus_box_spawn(void)
{
    if (game_mode == 2) {
        const RankItem *table;
        const signed char *alt;
        const signed char *p;
        Vec3 position;
        unsigned int time;
        int rank;
        int a, b, c, d;
        (void)&table;
        round_stage_compute_view_point(50, &position);
        position.y += 500.0f;
        if (!boss_battle_kind) {
            if (score_round_counter.count < 3000)
                rank = 7;
            else if (score_round_counter.count < 3600)
                rank = 6;
            else if (score_round_counter.count < 5400)
                rank = 5;
            else if (score_round_counter.count < 6600)
                rank = 4;
            else if (score_round_counter.count < 7800)
                rank = 3;
            else if (score_round_counter.count < 9000)
                rank = 2;
            else if (score_round_counter.count < 10200)
                rank = 1;
            else
                rank = 0;
        } else {
            if (score_round_counter.count < 5400)
                rank = 7;
            else if (score_round_counter.count < 6600)
                rank = 6;
            else if (score_round_counter.count < 7800)
                rank = 5;
            else if (score_round_counter.count < 9000)
                rank = 4;
            else if (score_round_counter.count < 10200)
                rank = 3;
            else if (score_round_counter.count < 11400)
                rank = 2;
            else if (score_round_counter.count < 12600)
                rank = 1;
            else
                rank = 0;
        }
        {
            const signed char *q;
            p = (const signed char *)&difficulty_tier_rates[difficulty_table_variant]
                                                           [difficulty_tier_rate_column];
            table = (const RankItem *)p;
            p += 3;
            q = p;
            a = *q;
            b = ((const GradeGroup *)q)->grades[rank];
            p += 9;
            alt = p;
            c = *p;
            d = ((const GradeGroup *)alt)->grades[rank];
            item_box_spawn(&position, a, b, c, d);
        }
        if (0U) {
            game_mode = table->start[0];
        }
    }
}

void item_bonus_slots_clear(void)
{
    int i;
    for (i = 0; i < 4; i++)
        player_table[i].visible = 0;
}

void item_availability_debug_print(void)
{
    int d1, row, x, index;
    int tmp;
    if (0U)
        d1 = 1;
    for (row = 0; row < 10; row++) {
        index = row * 10;
        for (x = 5; x < 53; x += 3) {
            debug_text_set_cursor(x, row + 10);
            debug_text_printf(item_availability_debug_format,
                              ((unsigned char *)item_availability_bytes)[index]);
            if (0U)
                tmp = index;
            index++;
        }
    }
    if (0U) {
        debug_text_set_cursor(index + index + 53 + d1, 53);
    }
}
