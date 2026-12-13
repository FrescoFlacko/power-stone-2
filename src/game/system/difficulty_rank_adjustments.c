/* @unit 0c0bb534-0c0bb70c @fill 00 -extra=a=400 */
#include "ps2_main_state.h"

typedef struct {
    char pad0[14112];
    signed char locked;
} Player;

extern GameState game_state;
extern signed char difficulty_table_variant;
extern unsigned char difficulty_rank_base_table[][6];
extern unsigned char difficulty_rank_min_table[][6];
extern unsigned char difficulty_rank_max_table[][6];
extern signed char difficulty_rank_random_deltas[16];
extern int rand(void);

void difficulty_rank_clamp_and_scale(void);
void difficulty_rank_apply_delta(signed char delta);
void difficulty_rank_step_plus_four(void);
void difficulty_rank_player_plus_eight(Player *p);
void difficulty_rank_player_plus_two(Player *p);
void difficulty_rank_player_hit_step_a(Player *p);
void difficulty_rank_player_hit_step_b(Player *p);
void difficulty_rank_player_hit_step_c(Player *p);
void difficulty_rank_player_minus_eight(Player *p);
void difficulty_rank_drop_sixty_four(void);
void difficulty_rank_apply_random_delta(void);

void difficulty_rank_clamp_and_scale(void)
{
    difficulty_rank_drop_sixty_four();
    if (game_state.rank[0] >
        difficulty_rank_base_table[difficulty_table_variant][game_state.difficulty])
        game_state.rank[0] =
            difficulty_rank_base_table[difficulty_table_variant][game_state.difficulty];
    if (game_state.rank[0] <
        difficulty_rank_min_table[difficulty_table_variant][game_state.difficulty])
        game_state.rank[0] =
            difficulty_rank_min_table[difficulty_table_variant][game_state.difficulty];
    game_state.rank[1] = game_state.rank[0] * 8;
}

void difficulty_rank_apply_delta(signed char delta)
{
    if (game_state.rank[1] < -delta) {
        game_state.rank[1] = 0;
        delta = 0;
    }
    if (255 - game_state.rank[1] < delta) {
        game_state.rank[1] = 255;
        delta = 0;
    }
    game_state.rank[1] = delta + game_state.rank[1];
    if (game_state.rank[1] >
        difficulty_rank_max_table[difficulty_table_variant][game_state.difficulty] * 8)
        game_state.rank[1] =
            difficulty_rank_max_table[difficulty_table_variant][game_state.difficulty] * 8;
    if (game_state.rank[1] <
        difficulty_rank_min_table[difficulty_table_variant][game_state.difficulty] * 8)
        game_state.rank[1] =
            difficulty_rank_min_table[difficulty_table_variant][game_state.difficulty] * 8;
    game_state.rank[0] = (int)game_state.rank[1] / 8;
}

void difficulty_rank_step_plus_four(void)
{
    difficulty_rank_apply_delta(4);
}
void difficulty_rank_player_plus_eight(Player *p)
{
    if (!p->locked)
        difficulty_rank_apply_delta(8);
}
void difficulty_rank_player_plus_two(Player *p)
{
    if (!p->locked)
        difficulty_rank_apply_delta(2);
}
void difficulty_rank_player_hit_step_a(Player *p)
{
    if (!p->locked)
        difficulty_rank_apply_delta(1);
}
void difficulty_rank_player_hit_step_b(Player *p)
{
    if (!p->locked)
        difficulty_rank_apply_delta(1);
}
void difficulty_rank_player_hit_step_c(Player *p)
{
    if (!p->locked)
        difficulty_rank_apply_delta(1);
}
void difficulty_rank_player_minus_eight(Player *p)
{
    if (!p->locked)
        difficulty_rank_apply_delta(-8);
}
void difficulty_rank_drop_sixty_four(void)
{
    difficulty_rank_apply_delta(-64);
}
void difficulty_rank_apply_random_delta(void)
{
    difficulty_rank_apply_delta(difficulty_rank_random_deltas[rand() % 16]);
}
