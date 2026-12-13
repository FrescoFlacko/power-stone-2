/* @unit 0c05d1a0-0c05e110 @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
#include "ps2_menu.h"
extern char player_slot_credit_labels[];
typedef struct {
    short min;
    short sec;
    short frame;
} RaceTime;

typedef struct {
    signed char pad0;
    signed char phase;
    signed char step;
    signed char cursor;
    signed char letter;
    char pad5[4];
    signed char index;
    short timer;
    char padc[6];
    RaceTime times[2];
    char pad1e[2];
    unsigned int score;
    char pad24[32];
    short count;
    char pad46[3];
    signed char flag;
    char pad4a[2];
    unsigned char b76;
    char pad4d[27];
    signed char initials[4];
    unsigned int buttons;
    char pad70[8];
    int identity;
    char pad7c[152 - 124];
} Player;

typedef struct {
    char pad0[92];
    signed char f92;
    signed char f93;
    char pad5e;
    signed char f95;
    char pad60;
    signed char f97;
    char pad62[2];
    signed char f100;
    char pad65[3];
    union {
        unsigned int bits;
        unsigned char level;
    } f104;
    char pad6c[3];
    signed char flags_a[10];
    signed char initials_a[10][4];
    char pada1[3];
    unsigned int scores_a[10];
    signed char flags_b[10];
    signed char initials_b[10][4];
    char padfe[2];
    unsigned int scores_b[10];
    char pad128[388 - 296];
    signed char badges_a[10];
    signed char badges_b[10];
} RankTable;


typedef struct {
    unsigned int value;
    unsigned int f4;
    unsigned int f8;
    unsigned int pad;
} RecordEntry;

typedef struct {
    char pad0[40];
    RecordEntry entries[4];
    char pad68[108 - 104];
    int f108;
} RecordTable;

typedef struct {
    int state;
    char pad[12];
} PlayerState;

typedef struct {
    unsigned short pressed;
    char pad[38];
} PadState;


typedef struct {
    float x;
    float y;
    int text;
} TextPos;

typedef struct {
    const char *from;
    const char *to;
} NameSwap;

extern RankTable game_state;
extern Player player_selection_slots[4];
extern SceneState scene_state;
extern signed char data_0c542254[];
extern struct {
    signed char v;
} data_0c542257;
extern signed char data_0c542256;
extern RecordTable credit_board;
extern PlayerState result_player_states[];
extern PadState result_pad_states[];
extern ControllerPadState controller_port_inputs[];
extern char result_text_buffer[];

extern const signed char player_slot_initials_alphabet[];
#define ALPHABET player_slot_initials_alphabet
extern const TextPos player_slot_coin_message_layouts[];
#define TEXT_FLAT player_slot_coin_message_layouts
extern const char player_slot_please_wait_text[];
extern const char player_slot_no_challenge_text[];
extern const char player_slot_time_format[];
extern const char player_slot_time_format_right[];
extern const char player_slot_challenger_text[];
extern const char player_slot_wins_format[];
extern const char player_slot_wins_format_right[];
extern const char player_slot_win_format[];
extern const char player_slot_win_format_right[];
extern const char player_slot_credits_to_start_format[];
extern const char player_slot_credit_format[];
extern const char player_slot_credit_count_format[];
extern const char player_slot_the_end_text[];
#define TEXTBUF ((char *)((unsigned int)result_text_buffer))
#define PLURAL ((const char *const *)((unsigned int)player_slot_credit_labels))
extern const NameSwap player_slot_banned_initials[];
#define NAME_SWAPS player_slot_banned_initials

extern int text_place_scaled_eight(int, float, float, int, float, float);
extern int runtime_sprintf(char *, const char *, ...);
extern int mode_text_page_count(void);
extern void audio_play_player_sound(int, int);
extern void *memset(void *, int, int);
extern int options_menu_is_default_config(void);

void player_slot_draw_please_wait(char idx);
void player_slot_draw_no_challenge(char idx);
void player_slot_draw_join_prompt(Player *p);
void player_slot_draw_start_prompt(Player *p);
void player_slot_draw_match_record(Player *p);
void player_slot_wait_hint_phase_three(Player *p);
int player_slot_opponent_bit_set(Player *p);
void player_slot_status_update(Player *p);
void menu_phase_begin(char *p);
void player_slot_draw_coin_message(unsigned char idx, int sel);
void player_slot_draw_credits_to_start(char idx);
void player_slot_draw_credit_count(char idx);
void player_slot_draw_coin_status(char idx);
void player_slot_setup_noop();
void menu_phase_one_noop();
void player_slot_draw_press_start(unsigned char idx);
void player_slot_leave_match_phase(Player *p);
void results_phase_three_noop();
int name_entry_confirm_pressed(Player *p);
void player_slot_phase_four_noop();
void player_slot_game_over_countdown(Player *p);

void player_slot_draw_please_wait(char idx)
{
    text_place_scaled_eight((int)player_slot_please_wait_text, (float)(idx * 27 + 1) * 16.0f, 16.0f,
                            0, 1.0f, 1.0f);
}

void player_slot_draw_no_challenge(char idx)
{
    if ((data_0c542257.v & (idx + 1)) == 0)
        text_place_scaled_eight((int)player_slot_no_challenge_text, (float)(idx * 26 + 1) * 16.0f,
                                16.0f, 0, 1.0f, 1.0f);
}

void player_slots_update_all(void)
{
    int i;

    if (!scene_state.saved) {
        for (i = 0; i < 4; i++) {
            player_selection_slots[i].index = i;
            player_slot_status_update(&player_selection_slots[i]);
        }
    }
}

void player_slot_draw_join_prompt(Player *p)
{
    if (game_state.f93 || game_state.f92)
        player_slot_draw_please_wait(p->index);
    else
        player_slot_draw_coin_status(p->index);
}

void player_slot_draw_start_prompt(Player *p)
{
    if (game_state.f93 || game_state.f92)
        player_slot_draw_please_wait(p->index);
    else
        player_slot_draw_press_start(p->index);
}

void player_slot_draw_match_record(Player *p)
{
    RaceTime *a, *b;
    short min, sec, frame;

    if (((unsigned char *)&scene_state)[4] != 5)
        return;
    switch (game_state.f97) {
    case 1:
    case 2:
        if (game_state.f95 - 1 != p->index)
            return;
        frame = p->times[0].frame + p->times[1].frame;
        sec = p->times[0].sec + p->times[1].sec;
        min = p->times[0].min + p->times[1].min;
        if (frame >= 60) {
            frame -= 60;
            sec++;
        }
        if (sec >= 60) {
            sec -= 60;
            min++;
        }
        runtime_sprintf(result_text_buffer,
                        !p->index ? player_slot_time_format : player_slot_time_format_right, min,
                        sec, (int)((float)frame * 1.66666603f));
        break;
    case 3:
    default:
        if (!game_state.f100)
            return;
        if (game_state.f100 == p->index + 1) {
            text_place_scaled_eight((int)player_slot_challenger_text,
                                    (float)(p->index == 0 ? 1 : 29) * 16.0f, 16.0f, 0, 1.0f, 1.0f);
            return;
        } else if (!p->count)
            return;
        if (p->count > 1)
            runtime_sprintf(result_text_buffer,
                            !p->index ? player_slot_wins_format : player_slot_wins_format_right,
                            p->count);
        else
            runtime_sprintf(result_text_buffer,
                            p->index == 0 ? player_slot_win_format : player_slot_win_format_right,
                            p->count);
        break;
    }
    text_place_scaled_eight((int)result_text_buffer, (float)(p->index * 19 + 1) * 16.0f, 16.0f, 0,
                            1.0f, 1.0f);
}

void player_slot_wait_hint_phase_three(Player *p)
{
    if (game_state.f93 || game_state.f92)
        player_slot_draw_please_wait(p->index);
}

void player_slot_wait_hint_variant_b(Player *p)
{
    if (game_state.f93 || game_state.f92)
        player_slot_draw_please_wait(p->index);
}

void player_slot_wait_hint_variant_c(Player *p)
{
    if (game_state.f93 || game_state.f92)
        player_slot_draw_please_wait(p->index);
}

int player_slot_opponent_bit_set(Player *p)
{
    if (scene_state.team_flag)
        return 0;
    else if ((game_state.f95 | game_state.f97) & (1 << (1 - p->index)))
        return 1;
    else
        return 0;
}

void player_slot_status_update(Player *p)
{
    if (player_slot_opponent_bit_set(p)) {
        if (scene_state.phase < 7)
            player_slot_draw_no_challenge(p->index);
        return;
    }
    if (data_0c542256)
        return;
    switch (p->phase) {
    case 0:
        menu_phase_begin((char *)p);
        if (scene_state.phase < 7)
            player_slot_draw_join_prompt(p);
        break;
    case 1:
        menu_phase_one_noop(p);
        if (scene_state.phase < 7)
            player_slot_draw_start_prompt(p);
        break;
    case 2:
        player_slot_leave_match_phase(p);
        if (scene_state.phase < 7)
            player_slot_draw_match_record(p);
        break;
    case 3:
        results_phase_three_noop(p);
        if (scene_state.phase < 7)
            player_slot_wait_hint_phase_three(p);
        break;
    case 4:
        player_slot_phase_four_noop(p);
        break;
    case 5:
        player_slot_game_over_countdown(p);
        break;
    }
}

void menu_phase_begin(char *p)
{
    p[1] = 1;
}

void player_slot_draw_coin_message(unsigned char idx, int sel)
{
    text_place_scaled_eight(TEXT_FLAT[idx * 4 + sel].text, TEXT_FLAT[idx * 4 + sel].x,
                            TEXT_FLAT[idx * 4 + sel].y, 0, 1.0f, 1.0f);
}

void player_slot_draw_credits_to_start(char idx)
{
    int n = mode_text_page_count();

    if (n > 1) {
        runtime_sprintf(result_text_buffer, player_slot_credits_to_start_format, n);
        text_place_scaled_eight((int)result_text_buffer, (float)(idx == 0 ? 1 : 21) * 16.0f, 16.0f,
                                0, 1.0f, 1.0f);
    }
}

void player_slot_draw_credit_count(char idx)
{
    signed char k;
    unsigned int v;

    if (scene_state.sync)
        return;
    k = credit_board.f108 == 0 ? 0 : idx;
    if (credit_board.entries[k].f8 == 1) {
        RecordEntry *e1;
        runtime_sprintf(TEXTBUF, ((const char *)((unsigned int)player_slot_credit_format)),
                        PLURAL[e1->value > 1 ? 1 : 0],
                        (e1 = (RecordEntry *)((char *)credit_board.entries + k * 16))->value);
    } else if (credit_board.entries[k].f4 == 0) {
        RecordEntry *e2;
        runtime_sprintf(TEXTBUF, ((const char *)((unsigned int)player_slot_credit_format)),
                        PLURAL[e2->value > 1 ? 1 : 0],
                        (e2 = (RecordEntry *)((char *)credit_board.entries + k * 16))->value);
    } else {
        RecordEntry *e3;
        runtime_sprintf(TEXTBUF, player_slot_credit_count_format, PLURAL[v > 1 ? 1 : 0],
                        v = e3->value, e3->f4,
                        (e3 = (RecordEntry *)((char *)credit_board.entries + k * 16))->f8);
    }
    text_place_scaled_eight((int)TEXTBUF, (float)idx * 160.0f, 16.0f, 0, 1.0f, 1.0f);
}

void player_slot_draw_coin_status(char idx)
{
    if (game_state.f92)
        return;
    if (game_state.f93)
        return;
    if (!(game_state.f104.bits & 16))
        return;
    if (scene_state.sync)
        player_slot_draw_coin_message(idx, 0);
    else
        switch (result_player_states[(unsigned char)idx].state) {
        case 0:
            if (mode_text_page_count() > 1u) {
                if (game_state.f104.level >= 85u) {
                    if (game_state.f104.level >= 170u)
                        player_slot_draw_credit_count(idx);
                    else
                        player_slot_draw_credits_to_start(idx);
                } else
                    player_slot_draw_coin_message(idx, 1);
            } else {
                if (game_state.f104.level >= 127u)
                    player_slot_draw_credit_count(idx);
                else
                    player_slot_draw_coin_message(idx, 1);
            }
            return;
            break;
        case 1:
            if (mode_text_page_count() > 1u) {
                if (game_state.f104.level >= 85u) {
                    if (game_state.f104.level >= 170u)
                        player_slot_draw_credit_count(idx);
                    else
                        player_slot_draw_credits_to_start(idx);
                } else
                    player_slot_draw_coin_message(idx, 2);
            } else {
                if (game_state.f104.level < 127u)
                    player_slot_draw_coin_message(idx, 2);
                else
                    player_slot_draw_credit_count(idx);
            }
            break;
        case 2:
            player_slot_draw_coin_message(idx, 3);
            break;
        }
}

void player_slot_setup_noop()
{
}

void menu_phase_one_noop()
{
}

void player_slot_draw_press_start(unsigned char idx)
{
    if (!(game_state.f104.bits & 16))
        return;
    if (game_state.f92)
        return;
    if (game_state.f93)
        return;
    player_slot_draw_coin_message(idx, scene_state.sync ? 0 : 3);
}

void player_slot_leave_match_phase(Player *p)
{
    if (data_0c542257.v & (p->index + 1))
        return;
    p->phase = (scene_state.phase >= 7 || scene_state.display == 0) ? 4 : 3;
    p->step = 0;
    p->cursor = 0;
    p->letter = 0;
}

void results_phase_three_noop()
{
}

void name_entry_reset_initials(Player *p)
{
    p->initials[0] = ALPHABET[0];
    p->initials[1] = ALPHABET[42];
    p->initials[2] = ALPHABET[42];
    p->initials[3] = ALPHABET[42];
}


int ranking_find_slot_mode_a(Player *player)
{
    int rank;
    for (rank = 0; rank < 5; rank++) {
        if (!(game_state.scores_a[rank] > player->score))
            break;
    }
    return rank;
}

int ranking_count_higher_players_a(Player *player)
{
    int i, rank = 0;
    for (i = 0; i < 4; i++) {
        if (player_selection_slots[i].identity != player->identity) {
            if (player_selection_slots[i].score >= player->score)
                rank++;
        }
    }
    return rank;
}


void ranking_insert_entry_mode_a(Player *player)
{
    int rank, i;

    if ((rank = ranking_find_slot_mode_a(player)) >= 5)
        return;
    for (i = 9; i > rank; --i) {
        game_state.initials_a[i][0] = game_state.initials_a[i - 1][0];
        game_state.initials_a[i][1] = game_state.initials_a[i - 1][1];
        game_state.initials_a[i][2] = game_state.initials_a[i - 1][2];
        game_state.initials_a[i][3] = game_state.initials_a[i - 1][3];
        game_state.scores_a[i] = game_state.scores_a[i - 1];
        game_state.flags_a[i] = game_state.flags_a[i - 1];
        game_state.badges_a[i] = game_state.badges_a[i - 1];
    }
    game_state.initials_a[rank][0] = player->initials[0];
    game_state.initials_a[rank][1] = player->initials[1];
    game_state.initials_a[rank][2] = player->initials[2];
    game_state.initials_a[rank][3] = player->initials[3];
    game_state.scores_a[rank] = player->score;
    game_state.flags_a[rank] = player->flag;
    game_state.badges_a[rank] = options_menu_is_default_config();
}

int ranking_find_slot_mode_b(Player *player)
{
    int rank;
    for (rank = 0; rank < 5; rank++) {
        if (!(game_state.scores_b[rank] > player->score))
            break;
    }
    return rank;
}

int ranking_count_higher_players_b(Player *player)
{
    int i, rank = 0;
    for (i = 0; i < 4; i++) {
        if (player_selection_slots[i].identity != player->identity) {
            if (player_selection_slots[i].score >= player->score)
                rank++;
        }
    }
    return rank;
}

void ranking_insert_entry_mode_b(Player *player)
{
    int rank, i;

    if ((rank = ranking_find_slot_mode_b(player)) >= 5)
        return;
    for (i = 9; i > rank; --i) {
        game_state.initials_b[i][0] = game_state.initials_b[i - 1][0];
        game_state.initials_b[i][1] = game_state.initials_b[i - 1][1];
        game_state.initials_b[i][2] = game_state.initials_b[i - 1][2];
        game_state.initials_b[i][3] = game_state.initials_b[i - 1][3];
        game_state.scores_b[i] = game_state.scores_b[i - 1];
        game_state.flags_b[i] = game_state.flags_b[i - 1];
        game_state.badges_b[i] = game_state.badges_b[i - 1];
    }
    game_state.initials_b[rank][0] = player->initials[0];
    game_state.initials_b[rank][1] = player->initials[1];
    game_state.initials_b[rank][2] = player->initials[2];
    game_state.initials_b[rank][3] = player->initials[3];
    game_state.scores_b[rank] = player->score;
    game_state.flags_b[rank] = player->flag;
    game_state.badges_b[rank] = options_menu_is_default_config();
}

void name_entry_censor_initials(Player *p)
{
    int i;

    for (i = 0; i < 21; i++) {
        if (NAME_SWAPS[i].from[0] == p->initials[0] && NAME_SWAPS[i].from[1] == p->initials[1] &&
            NAME_SWAPS[i].from[2] == p->initials[2]) {
            const char *const *t = &NAME_SWAPS[i].to;
            p->initials[0] = (*t)[0];
            p->initials[1] = (*t)[1];
            p->initials[2] = (*t)[2];
            return;
        }
    }
}

int name_entry_confirm_pressed(Player *p)
{
    return ((result_pad_states[p->index].pressed & 0x200) ||
            (result_pad_states[p->index].pressed & 0x80) ||
            (result_pad_states[p->index].pressed & 0x100))
               ? 1
               : 0;
}

void name_entry_handle_input(Player *p)
{
    int i;

    switch (p->cursor) {
    case 0:
        if (p->buttons & 0x800) {
            audio_play_player_sound(p->index, 5);
            if (--p->letter < 0)
                p->letter = 43;
        } else if (p->buttons & 0x400) {
            audio_play_player_sound(p->index, 5);
            if (++p->letter > 43)
                p->letter = 0;
        }
        {
            signed char *s = &p->phase;
            p->initials[s[2]] = ALPHABET[s[3]];
        }
        if (!name_entry_confirm_pressed(p))
            break;
        audio_play_player_sound(p->index, 3);
        if (p->letter == 43) {
            p->timer = 1;
            break;
        }
        p->cursor++;
        break;
    case 1:
    case 2:
        if (p->buttons & 0x800) {
            audio_play_player_sound(p->index, 5);
            if (--p->letter < 0)
                p->letter = 44;
        } else if (p->buttons & 0x400) {
            audio_play_player_sound(p->index, 5);
            if (++p->letter > 44)
                p->letter = 0;
        }
        {
            signed char *s = &p->phase;
            p->initials[s[2]] = ALPHABET[s[3]];
        }
        if (!name_entry_confirm_pressed(p))
            break;
        if (p->letter == 43) {
            p->timer = 1;
            audio_play_player_sound(p->index, 3);
        } else if (p->letter == 44) {
            p->initials[p->cursor] = ALPHABET[42];
            p->cursor--;
            for (i = 0; i <= 44; i++)
                if (p->initials[p->cursor] == ALPHABET[i])
                    p->letter = i;
            audio_play_player_sound(p->index, 4);
        } else {
            audio_play_player_sound(p->index, 3);
            p->cursor++;
            if (p->cursor == 3)
                p->letter = 43;
        }
        break;
    case 3:
        if (p->buttons & 0xc00) {
            audio_play_player_sound(p->index, 5);
            if (p->letter == 44)
                p->letter = 43;
            else
                p->letter = 44;
        }
        {
            signed char *s = &p->phase;
            p->initials[s[2]] = ALPHABET[s[3]];
        }
        if (!name_entry_confirm_pressed(p))
            break;
        if (p->letter == 43) {
            p->timer = 1;
            audio_play_player_sound(p->index, 2);
        } else if (p->letter == 44) {
            p->initials[p->cursor] = ALPHABET[42];
            p->cursor--;
            for (i = 0; i <= 44; i++)
                if (p->initials[p->cursor] == ALPHABET[i])
                    p->letter = i;
            audio_play_player_sound(p->index, 4);
        }
        break;
    case 4:
        p->timer = 1;
        p->letter = 42;
        p->initials[3] = ALPHABET[p->letter];
        break;
    }
}

void player_slot_phase_four_noop()
{
}

void player_slot_game_over_countdown(Player *p)
{
    int m;
    signed char k;

    m = ((unsigned char *)&scene_state)[4];
    if (m == 7 || m == 8)
        return;
    switch (p->step) {
    case 0:
        p->step++;
        p->timer = 180;
        break;
    case 1:
        if (p->timer)
            p->timer--;
        if (p->timer == 0 && !data_0c542254[0]) {
            k = p->index;
            memset(p, 0, sizeof(Player));
            p->index = k;
            p->phase = 0;
            break;
        }
        text_place_scaled_eight((int)player_slot_the_end_text, (float)(p->index * 31 + 1) * 16.0f,
                                16.0f, 0, 1.0f, 1.0f);
        break;
    }
}

void player_slot_setup(int i, int v)
{
    Player *p = &player_selection_slots[i];

    p->index = i;
    p->b76 = v;
    player_slot_setup_noop(p, v);
}

int player_entry_flag_high_bit(int i)
{
    return (controller_port_inputs[i].pressed & 0x8000) ? 1 : 0;
}

int free_play_bump_play_counters(void)
{
    for (;;) {
        goto L;
    L:
        if (scene_state.sync) {
            scene_state.c100++;
            scene_state.c76++;
            scene_state.c88++;
            scene_state.c64++;
        }
        return 1;
    }
}
