/* @unit 0c0bb244-0c0bb534 @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef struct {
    char pad0[5];
    signed char mode;
    signed char arena;
    char pad7[5];
    signed char rule;
    char pad13[86];
    signed char defend_bonus;
    signed char attack_bonus;
} Session;
typedef struct {
    unsigned char weight[2];
    char pad2[19];
    unsigned char chance;
} ChoiceRates;
extern GameState game_state;
extern Session game_settings[];
extern signed char difficulty_table_variant;
extern signed char round_rule_attack_level;
extern signed char round_rule_defense_level;
extern GamePlayer player_table[4];
extern ChoiceRates difficulty_tier_rates[][5];
extern unsigned char difficulty_rank_base_table[][6];
extern unsigned char difficulty_rank_max_table[][6];
extern float difficulty_arena_damage_scales[];
extern float difficulty_grade_attack_scales[];
extern float difficulty_grade_defence[];
extern float difficulty_character_damage_scales[];
extern float difficulty_form_damage_scales[];
extern float difficulty_attack_bonus_scales[];
extern float difficulty_defense_bonus_scales[];
extern int rand(void);
int difficulty_roll_weighted_tier(void);
int difficulty_roll_chance_check(void);
float difficulty_scale_hit_damage(GamePlayer *p, signed char other, float damage);
void difficulty_rank_reset_base(void);
void difficulty_rank_clamp_bounds(void);

int difficulty_roll_weighted_tier(void)
{
    int roll = (rand() % 100) + 1;
    int choice;
    if (roll <= difficulty_tier_rates[difficulty_table_variant][game_state.difficulty].weight[0])
        choice = 1;
    else if (roll <=
             difficulty_tier_rates[difficulty_table_variant][game_state.difficulty].weight[0] +
                 difficulty_tier_rates[difficulty_table_variant][game_state.difficulty].weight[1])
        choice = 2;
    else
        choice = 3;
    return choice;
}

int difficulty_roll_chance_check(void)
{
    register int roll = rand() % 101;
    return (difficulty_tier_rates[difficulty_table_variant][game_state.difficulty].chance > roll)
               ? (1)
               : (0);
}

float difficulty_scale_hit_damage(GamePlayer *p, signed char other, float damage)
{
    signed char locked = p->busy;
    signed char form = 0;
    float base;
    float attack;
    float defence;
    float character;
    float ownerfactor;
    float atkbonus;
    float defbonus;
    float *t;
    if (other >= 0 && other <= 3)
        form = player_table[other].busy;
    base = difficulty_arena_damage_scales[game_settings[0].arena];
    if (form)
        attack = difficulty_grade_attack_scales[game_state.rank[0]] * 1.0f;
    else
        attack = 1.0f;
    if (locked) {
        if (other < 0 || other > 3)
            defence = difficulty_grade_defence[game_state.rank[0]] * 0.5f;
        else if (form)
            defence = difficulty_grade_defence[game_state.rank[0]] * 0.5f;
        else
            defence = difficulty_grade_defence[game_state.rank[0]] * 1.0f;
    } else
        defence = 1.0f;
    if (other >= 0 && other <= 3)
        character = difficulty_character_damage_scales[player_table[other].stones];
    else
        character = 1.0f;

    if (p->player >= 0 && p->player <= 3)
        ownerfactor = difficulty_form_damage_scales[p->kind];
    else
        ownerfactor = 1.0f;
    if (other >= 0 && other <= 3) {
        if (player_table[other].power_change) {
            t = difficulty_attack_bonus_scales;
            atkbonus = game_settings[0].rule != 2 ? t[round_rule_attack_level] : t[1];
        } else
            atkbonus = 1.0f;
    } else
        atkbonus = 1.0f;
    if (p->player >= 0 && p->player <= 3) {
        if (p->power_change) {
            t = difficulty_defense_bonus_scales;
            defbonus = game_settings[0].rule != 2 ? t[round_rule_defense_level] : t[1];
        } else
            defbonus = 1.0f;
    } else
        defbonus = 1.0f;
    damage = damage * base * attack;
    damage = damage * defence * character * ownerfactor * defbonus;
    damage *= atkbonus;
    if (0.0f > damage)
        damage = 0.0f;
    return damage;
}

void difficulty_rank_reset_base(void)
{
    GameState *s = &game_state;
    s->rank[0] = difficulty_rank_base_table[difficulty_table_variant][s->difficulty];
    s->rank[1] = s->rank[0] * 8;
}

void difficulty_rank_clamp_bounds(void)
{
    if (game_state.rank[0] <
        difficulty_rank_base_table[difficulty_table_variant][game_state.difficulty])
        game_state.rank[0] =
            difficulty_rank_base_table[difficulty_table_variant][game_state.difficulty];
    if (game_state.rank[0] >
        difficulty_rank_max_table[difficulty_table_variant][game_state.difficulty])
        game_state.rank[0] =
            difficulty_rank_max_table[difficulty_table_variant][game_state.difficulty];
    game_state.rank[1] = game_state.rank[0] * 8;
}
