/* @unit 0c05c538-0c05c5f0 @fill EE */
typedef struct {
    unsigned char char0, char1, char2, char3;
} RankName;
typedef struct {
    char pad0[0x6f];
    unsigned char first_ids[10];
    RankName first_names[10];
    int first_scores[10];
    unsigned char second_ids[10];
    RankName second_names[10];
    int second_scores[10];
} Rankings;

extern Rankings game_state;
extern const signed char *ranking_default_first_names[], *ranking_default_second_names[];
extern const int ranking_default_scores[];

void ranking_initialize_defaults(void)
{
    int i;
    for (i = 0; i < 10; i++) {
        game_state.first_names[i].char0 = ranking_default_first_names[i][0];
        game_state.first_names[i].char1 = ranking_default_first_names[i][1];
        game_state.first_names[i].char2 = ranking_default_first_names[i][2];
        game_state.second_names[i].char0 = ranking_default_second_names[i][0];
        game_state.second_names[i].char1 = ranking_default_second_names[i][1];
        game_state.second_names[i].char2 = ranking_default_second_names[i][2];
        game_state.first_scores[i] = ranking_default_scores[i];
        game_state.first_ids[i] = i;
        game_state.second_scores[i] = ranking_default_scores[i];
        game_state.second_ids[i] = i;
    }
}
