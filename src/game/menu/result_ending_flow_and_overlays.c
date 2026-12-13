/* @unit 0c11eca4-0c120e24 @fill 00 -extra=a=400 */
#include "ps2_select.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_result.h"
typedef struct {
    signed char status, phase, count;
} ModeState;
typedef struct {
    char reserved[0x34];
    struct {
        signed char new_items[0x90];
        signed char total_items[0x90];
    } items;
    unsigned int total_rounds, round_wins, score_lost, total_score;
    unsigned short unique_count, unique_ids[1000];
    signed char player;
} S2ScoreTable;
typedef struct {
    char reserved[0x34];
    signed char new_items[144], total_items[144];
    unsigned int total_rounds, elapsed, score_delta, total_score;
} S3ScoreTable;
typedef struct {
    signed char b[10];
    int v[10];
    signed char new_items[144];
    signed char total_items[144];
    unsigned int total_rounds, round_wins, score_lost, total_score;
    unsigned short unique_count;
    char pad166[0x936 - 0x166];
    signed char player;
} ResultWork;
#define RW result_score_table.work
enum {
    MODE,
    PHASE,
    STEP,
    SUB,
    AWARD
};
enum {
    TIMER = 2,
    INDEX,
    COUNT,
    TOTAL,
    EXTRA
};
typedef union {
    ModeState current;
    S3ScoreTable record;
    S2ScoreTable table;
    ResultWork work;
} MenuWork;
typedef struct {
    char reserved[0x4c];
    unsigned char items[144];
    char pad_dc[0xdc];
    unsigned int score;
    char pad1bc[0x5e0 - 0x1bc];
    unsigned char stock;
} SavedTotals;
typedef struct {
    char pad0[4];
    unsigned char mode[5];
    char pad9[9];
    short count;
} ResultScene;
typedef struct {
    signed char item, count;
} ItemRecord;
extern MenuWork result_score_table;
extern SavedTotals game_save_data;
extern GameState game_state;
extern ResultScene scene_state;
extern ScreenRenderState screen_render_state;
extern unsigned char active_player_mask;
extern PlayerResultScore player_result_scores[];
extern ItemRecord result_ending_new_items[];
extern signed char item_spawn_unlock_table[];
extern unsigned char result_ending_preview_items[], result_ending_records_items[];
extern Vec3 result_item_popup_scale, result_ending_preview_position, result_ending_preview_scale,
    result_ending_collection_position, result_ending_collection_scale,
    result_ending_collection_panel_position, result_ending_collection_panel_scale,
    result_ending_collection_stats_position, result_ending_collection_score_position,
    result_ending_records_position, result_ending_records_scale,
    result_ending_records_panel_position, result_ending_records_panel_scale,
    result_ending_records_stats_position, result_ending_records_score_position,
    result_ending_award_item_position, result_ending_no_award_position;

extern int resource_scene_bank_dispatch();
extern void camera_all_slots_reset_defaults();
extern void screen_fade_in_start(int, signed char, signed char);
extern void screen_fade_out_start(int, signed char, signed char);
extern int stage_light_fog_apply_scene_mode();
extern int result_pad_confirm_pressed();
extern int adxt_play_track_from_index();
extern int adxt_ramp_preset_one_to_zero();
extern int anim_list_compose_inline_channels();
extern int anim_list_compose_model_channels();
extern int audio_reset_playback_state();
extern int effect_part_fade_in_spawn();
extern int item_bonus_slots_clear();
extern int object_list_update_all();
extern int object_pool_init();
extern int object_system_reset_all();
extern int vib_stop_all_ports();
void score_table_commit_round_totals(void);
int score_table_find_active_player(void);
void score_table_merge_saved_totals(void);
int menu_clear_time_reward_roll();
void menu_item_popup_spawn(signed char flags, int text, int number, Vec3 *position, Vec3 *scale,
                           signed char layer);
void menu_overlay_single_spawn();
void menu_overlay_pair_spawn();
void menu_spawn_scaled_model_group();
void menu_score_counter_spawn();
void menu_record_stats_display_spawn();
void menu_spawn_owner_sprite();
void result_ending_reset_counters(void);
void result_ending_start_round(void);
void result_ending_tick_preview(void);
void result_ending_tick_collection(void);
void result_ending_tick_records(void);
void result_ending_end_round(void);
void result_ending_preview_flow(void);
void result_ending_start_preview(void);
void result_ending_preview_steps(void);
void result_ending_fade_out(void);
void result_ending_collection_flow(void);
void result_ending_start_collection(void);
void result_ending_collection_steps(void);
void result_ending_collection_fade_out(void);
void result_ending_records_flow(void);
void result_ending_start_records(void);
void result_ending_records_steps(void);
void result_ending_records_fade_out(void);
void result_ending_reset_new_items(void);


void result_ending_reset_counters(void)
{
    ResultWork *w = &result_score_table.work;
    w->b[0] = w->b[1] = w->b[2] = w->b[3] = w->b[4] = w->b[5] = w->b[6] = w->b[7] = w->b[8] =
        w->b[9] = 0;
    w->v[0] = w->v[1] = w->v[2] = w->v[3] = w->v[4] = w->v[5] = w->v[6] = w->v[7] = w->v[8] =
        w->v[9] = 0;
}

void result_ending_run_preview(void)
{
    switch (scene_state.mode[2]) {
    case 0:
        scene_state.mode[2]++;
        result_ending_reset_counters();
        vib_stop_all_ports();
    case 1:
        switch (RW.b[MODE]) {
        case 0:
            result_ending_start_round();
        case 1:
            result_ending_tick_preview();
            break;
        default:
            result_ending_end_round();
            break;
        }
        break;
    default:
        scene_state.mode[1]++;
        scene_state.mode[2] = 0;
        break;
    }
}

void result_ending_run_collection(void)
{
    switch (scene_state.mode[2]) {
    case 0:
        scene_state.mode[2]++;
        result_ending_reset_counters();
        item_bonus_slots_clear();
        score_table_commit_round_totals();
        vib_stop_all_ports();
    case 1:
        switch (RW.b[MODE]) {
        case 0:
            result_ending_start_round();
        case 1:
            result_ending_tick_collection();
            break;
        default:
            result_ending_end_round();
            break;
        }
        break;
    default:
        scene_state.mode[1] = 4;
        scene_state.mode[2] = 0;
        break;
    }
}

void result_ending_run_records(void)
{
    switch (scene_state.mode[2]) {
    case 0:
        scene_state.mode[2]++;
        result_ending_reset_counters();
        item_bonus_slots_clear();
        vib_stop_all_ports();
        if (game_state.full_bonus)
            game_save_data.stock += 5;
        else
            game_save_data.stock += game_state.difficulty;
        if (game_save_data.stock > 99)
            game_save_data.stock = 99;
    case 1:
        switch (RW.b[MODE]) {
        case 0:
            result_ending_start_round();
        case 1:
            result_ending_tick_records();
            break;
        default:
            result_ending_end_round();
            break;
        }
        break;
    default:
        score_table_merge_saved_totals();
        active_player_mask = 0;
        object_system_reset_all();
        scene_state.mode[1] = 6;
        scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
        scene_state.count = 0;
        break;
    }
}

void result_ending_start_round(void)
{
    RW.b[MODE]++;
    RW.b[PHASE] = 0;
    screen_render_state.color[0] = 0xff4040f0;
    screen_render_state.color[1] = 0xff4040f0;
    screen_render_state.color[2] = 0xff404080;
    camera_all_slots_reset_defaults();
    object_pool_init();
    audio_reset_playback_state();
    screen_fade_in_start(-1, 0, 30);
    stage_light_fog_apply_scene_mode(3, 0);
}

void result_ending_tick_preview(void)
{
    result_ending_preview_flow();
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_inline_channels(8);
}

void result_ending_tick_collection(void)
{
    result_ending_collection_flow();
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_inline_channels(8);
}

void result_ending_tick_records(void)
{
    result_ending_records_flow();
    object_list_update_all(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_inline_channels(8);
}

void result_ending_end_round(void)
{
    switch (RW.b[PHASE]) {
    case 0:
        RW.b[PHASE]++;
    }
    scene_state.mode[2]++;
    RW.b[MODE] = 0;
}

void result_ending_preview_flow(void)
{
    switch (RW.b[PHASE]) {
    case 0:
        result_ending_start_preview();
    case 1:
        result_ending_preview_steps();
        break;
    default:
        result_ending_fade_out();
        break;
    }
}

void result_ending_start_preview(void)
{
    Vec3 position, scale;
    RW.b[PHASE]++;
    RW.b[STEP] = 0;
    object_system_reset_all();
    resource_scene_bank_dispatch(18);
    stage_light_fog_apply_scene_mode(13, 0);
    adxt_play_track_from_index(18);
    menu_overlay_pair_spawn();
    position = result_ending_preview_position;
    scale = result_ending_preview_scale;
    menu_spawn_scaled_model_group(0, 157, &position, &scale);
}

void result_ending_preview_steps(void)
{
    Vec3 position;
    unsigned char id;
    signed char flags;
    int i;
    switch (RW.b[STEP]) {
    case 0:
        RW.b[STEP]++;
        RW.v[TIMER] = 0;
        RW.v[INDEX] = 0;
    case 1:
        if (--RW.v[TIMER] <= 0) {
            RW.v[TIMER] = 90;
            for (i = 0; i < 4; i++) {
                id = result_ending_preview_items[RW.v[INDEX]];
                switch (item_spawn_unlock_table[id + 1]) {
                case 1:
                    flags = 1;
                    break;
                case 2:
                    flags = 3;
                    break;
                case 0:
                default:
                    flags = 0;
                    break;
                }
                if (id == 255) {
                    RW.b[STEP]++;
                    RW.b[SUB] = 0;
                    break;
                }
                position.x = 140.0f * (float)i - 210.0f;
                position.y = -210.0f;
                menu_item_popup_spawn(flags, id + 1, 99, &position, &result_item_popup_scale, 0);
                RW.v[INDEX]++;
            }
        }
        break;
    default:
        switch (RW.b[SUB]) {
        case 0:
            RW.b[SUB]++;
            RW.v[INDEX] = 300;
        case 1:
            if (--RW.v[INDEX] <= 0)
                RW.b[SUB]++;
            break;
        default:
            RW.b[PHASE]++;
            RW.b[STEP] = 0;
            break;
        }
        break;
    }
}

void result_ending_fade_out(void)
{
    switch (RW.b[STEP]) {
    case 0:
        RW.b[STEP]++;
        RW.b[SUB] = 0;
        RW.v[TIMER] = 33;
        screen_fade_out_start(-1, 0, 30);
        adxt_ramp_preset_one_to_zero(30, 0);
    case 1:
        if (--RW.v[TIMER] <= 0)
            RW.b[STEP]++;
        break;
    default:
        RW.b[MODE]++;
        RW.b[PHASE] = RW.b[STEP] = 0;
        break;
    }
}

void result_ending_collection_flow(void)
{
    switch (RW.b[PHASE]) {
    case 0:
        result_ending_start_collection();
    case 1:
        result_ending_collection_steps();
        break;
    default:
        result_ending_collection_fade_out();
        break;
    }
}

void result_ending_start_collection(void)
{
    Vec3 position, scale;
    RW.b[PHASE]++;
    RW.b[STEP] = 0;
    object_pool_init();
    resource_scene_bank_dispatch(29);
    adxt_play_track_from_index(18);
    menu_overlay_single_spawn();
    position = result_ending_collection_position;
    scale = result_ending_collection_scale;
    menu_spawn_scaled_model_group(1, 13, &position, &scale);
}

void result_ending_collection_steps(void)
{
    Vec3 spot, position, scale;
    unsigned char item;
    int i;
    switch (RW.b[STEP]) {
    case 0:
        RW.b[STEP]++;
        RW.b[SUB] = 0;
        RW.v[TIMER] = 0;
        RW.v[INDEX] = 0;
        RW.v[COUNT] = 0;
        RW.v[TOTAL] = 0;
        RW.v[EXTRA] = 0;
        for (i = 0; i < 144; i++) {
            if (RW.new_items[i]) {
                result_ending_new_items[RW.v[COUNT]].item = i;
                result_ending_new_items[RW.v[COUNT]].count = RW.new_items[i];
                RW.v[COUNT]++;
                if (i <= 121) {
                    RW.v[TOTAL] += RW.new_items[i];
                    if (RW.v[TOTAL] > 999)
                        RW.v[TOTAL] = 999;
                } else if (i <= 143) {
                    RW.v[EXTRA] += RW.new_items[i];
                    if (RW.v[EXTRA] > 999)
                        RW.v[EXTRA] = 999;
                }
            }
        }
        if (RW.v[COUNT])
            RW.b[SUB] = 1;
    case 1:
        switch (RW.b[SUB]) {
        case 0:
            RW.b[STEP]++;
            RW.b[SUB] = 0;
            menu_spawn_owner_sprite(0);
            break;
        default:
            if (--RW.v[TIMER] <= 0) {
                RW.v[TIMER] = 90;
                for (i = 0; i < 4; i++) {
                    item = result_ending_new_items[RW.v[INDEX]].item;
                    spot.x = 140.0f * (float)i - 210.0f;
                    spot.y = -210.0f;
                    menu_item_popup_spawn(-127, item, result_ending_new_items[RW.v[INDEX]].count,
                                          &spot, &result_item_popup_scale, 1);
                    if (++RW.v[INDEX] >= RW.v[COUNT]) {
                        RW.b[STEP]++;
                        RW.b[SUB] = 0;
                        break;
                    }
                }
            }
            break;
        }
        if (result_pad_confirm_pressed()) {
            RW.b[STEP] = 3;
            RW.b[SUB] = 0;
        }
        break;
    case 2:
        switch (RW.b[SUB]) {
        case 0:
            RW.b[SUB]++;
            RW.v[INDEX] = 300;
        default:
            if (--RW.v[INDEX] <= 0) {
                RW.b[STEP]++;
                RW.b[SUB] = 0;
            }
            break;
        }
        if (result_pad_confirm_pressed()) {
            RW.b[STEP] = 3;
            RW.b[SUB] = 0;
        }
        break;
    case 3:
        position = result_ending_collection_panel_position;
        scale = result_ending_collection_panel_scale;
        menu_spawn_scaled_model_group(3, 15, &position, &scale);
        position = result_ending_collection_stats_position;
        menu_record_stats_display_spawn(0, RW.v[TOTAL], RW.v[EXTRA], RW.total_rounds, &position);
        position = result_ending_collection_score_position;
        menu_score_counter_spawn(0, RW.score_lost <= 0 ? 0 : RW.score_lost, &position);
        RW.b[STEP]++;
        RW.b[SUB] = 0;
        break;
    case 4:
        switch (RW.b[SUB]) {
        case 0:
            RW.b[SUB]++;
            RW.v[INDEX] = 480;
        }
        if (result_pad_confirm_pressed())
            RW.v[INDEX] = 0;
        if (--RW.v[INDEX] <= 0) {
            RW.b[STEP]++;
            RW.b[SUB] = 0;
        }
        break;
    default:
        RW.b[PHASE]++;
        RW.b[STEP] = 0;
        break;
    }
}

void result_ending_collection_fade_out(void)
{
    switch (RW.b[STEP]) {
    case 0:
        RW.b[STEP]++;
        RW.b[SUB] = 0;
        RW.v[TIMER] = 33;
        screen_fade_out_start(-1, 0, 30);
        adxt_ramp_preset_one_to_zero(30, 0);
    case 1:
        if (--RW.v[TIMER] <= 0)
            RW.b[STEP]++;
        break;
    default:
        RW.b[MODE]++;
        RW.b[PHASE] = RW.b[STEP] = 0;
        break;
    }
}

void result_ending_records_flow(void)
{
    switch (RW.b[PHASE]) {
    case 0:
        result_ending_start_records();
    case 1:
        result_ending_records_steps();
        break;
    default:
        result_ending_records_fade_out();
        break;
    }
}

void result_ending_start_records(void)
{
    Vec3 position, scale;
    RW.b[PHASE]++;
    RW.b[STEP] = 0;
    object_system_reset_all();
    resource_scene_bank_dispatch(18);
    adxt_play_track_from_index(18);
    stage_light_fog_apply_scene_mode(13, 0);
    menu_overlay_pair_spawn();
    position = result_ending_records_position;
    scale = result_ending_records_scale;
    menu_spawn_scaled_model_group(2, 14, &position, &scale);
}

void result_ending_records_steps(void)
{
    Vec3 spot, position, scale;
    unsigned char item, award;
    signed char flags;
    int i;
    switch (RW.b[STEP]) {
    case 0:
        RW.b[STEP]++;
        RW.b[SUB] = 0;
        RW.v[TIMER] = 0;
        RW.v[INDEX] = 0;
        RW.v[TOTAL] = 0;
        RW.v[EXTRA] = 0;
        for (i = 0; i < 144; i = i + 1) {
            if (RW.total_items[i]) {
                if (i <= 121) {
                    RW.v[TOTAL] += RW.total_items[i];
                    if (RW.v[TOTAL] > 999)
                        RW.v[TOTAL] = 999;
                } else if (i <= 143) {
                    RW.v[EXTRA] += RW.total_items[i];
                    if (RW.v[EXTRA] > 999)
                        RW.v[EXTRA] = 999;
                }
            }
        }
    case 1:
        switch (RW.b[SUB]) {
        case 0:
            if (--RW.v[TIMER] <= 0) {
                RW.v[TIMER] = 80;
                for (i = 0; i < 4; i++) {
                    item = result_ending_records_items[RW.v[INDEX]];
                    flags = RW.total_items[item + 1] ? 129 : 0;
                    if (item == 255) {
                        RW.b[SUB]++;
                        RW.b[AWARD] = 0;
                        break;
                    }
                    spot.x = 140.0f * (float)i - 210.0f;
                    spot.y = -210.0f;
                    menu_item_popup_spawn(flags, item + 1, RW.total_items[item + 1], &spot,
                                          &result_item_popup_scale, 2);
                    RW.v[INDEX]++;
                }
            }
            break;
        default:
            RW.b[STEP]++;
            RW.b[SUB] = 0;
            break;
        }
        if (result_pad_confirm_pressed()) {
            RW.b[STEP] = 3;
            RW.b[SUB] = 0;
        }
        break;
    case 2:
        switch (RW.b[SUB]) {
        case 0:
            RW.b[SUB]++;
            RW.v[INDEX] = 300;
        default:
            if (--RW.v[INDEX] <= 0) {
                RW.b[STEP]++;
                RW.b[SUB] = 0;
            }
            break;
        }
        if (result_pad_confirm_pressed()) {
            RW.b[STEP] = 3;
            RW.b[SUB] = 0;
        }
        break;
    case 3:
        position = result_ending_records_panel_position;
        scale = result_ending_records_panel_scale;
        menu_spawn_scaled_model_group(3, 15, &position, &scale);
        position = result_ending_records_stats_position;
        menu_record_stats_display_spawn(0, RW.v[TOTAL], RW.v[EXTRA], RW.round_wins, &position);
        position = result_ending_records_score_position;
        menu_score_counter_spawn(0, RW.total_score <= 0 ? 0 : RW.total_score, &position);
        award = menu_clear_time_reward_roll();
        if (award) {
            position = result_ending_award_item_position;
            menu_item_popup_spawn(5, award, 0, &position, &result_item_popup_scale, 2);
            RW.total_items[award]++;
        } else {
            position = result_ending_no_award_position;
            effect_part_fade_in_spawn(0, &position);
        }
        RW.b[STEP]++;
        RW.b[SUB] = 0;
        break;
    case 4:
        switch (RW.b[SUB]) {
        case 0:
            RW.b[SUB]++;
            RW.v[INDEX] = 480;
        }
        if (result_pad_confirm_pressed())
            RW.v[INDEX] = 0;
        if (--RW.v[INDEX] <= 0) {
            RW.b[STEP]++;
            RW.b[SUB] = 0;
        }
        break;
    default:
        RW.b[PHASE]++;
        RW.b[STEP] = 0;
        break;
    }
}

void result_ending_records_fade_out(void)
{
    switch (RW.b[STEP]) {
    case 0:
        RW.b[STEP]++;
        RW.b[SUB] = 0;
        RW.v[TIMER] = 33;
        screen_fade_out_start(-1, 0, 30);
        adxt_ramp_preset_one_to_zero(30, 0);
    case 1:
        if (--RW.v[TIMER] <= 0)
            RW.b[STEP]++;
        break;
    default:
        RW.b[MODE]++;
        RW.b[PHASE] = RW.b[STEP] = 0;
        break;
    }
}

void result_ending_reset_new_items(void)
{
    int i;

    for (i = 0; i <= 143; i++)
        result_score_table.table.items.new_items[i] = 0;
    result_score_table.table.total_rounds = 0;
    result_score_table.table.unique_count = 0;
    result_score_table.table.score_lost =
        player_result_scores[score_table_find_active_player()].score;
    result_score_table.table.player = score_table_find_active_player();
}

void result_ending_reset_totals(void)
{
    int i;

    for (i = 0; i <= 143; i++)
        result_score_table.table.items.total_items[i] = 0;
    result_score_table.table.total_score = 0;
    result_score_table.table.round_wins = 0;
    result_ending_reset_new_items();
}
/* ---- score_table_item_tally ---- */
#define ScoreTable S2ScoreTable


extern unsigned char active_player_mask;
extern unsigned short score_unique_item_count;
typedef struct {
    unsigned int count;
} RoundCounter;
extern RoundCounter score_round_counter;

int score_table_find_active_player(void);

void score_table_record_unique_item(int player, int item, unsigned short id)
{
    ScoreTable *table;
    int i;

    if (player == score_table_find_active_player() &&
        ((item > 0 && item <= 121) || (item >= 129 && item <= 143)) &&
        score_unique_item_count < 999) {
        table = &result_score_table.table;
        for (i = 0; i < table->unique_count; i++) {
            if (table->unique_ids[i] == id)
                return;
        }
        table->unique_ids[table->unique_count++] = id;
        table->items.new_items[item]++;
    }
}

void score_table_increment_round_counter(void)
{
    score_round_counter.count++;
}

void score_table_compute_score_delta(void)
{
    ScoreTable *table = &result_score_table.table;
    table->score_lost =
        player_result_scores[*(signed char *)((char *)table + 0x936)].score - table->score_lost;
    if (table->score_lost < 0)
        table->score_lost = 0;
}

void score_table_commit_round_totals(void)
{
    ScoreTable *table;
    int i;

    score_table_compute_score_delta();
    table = &result_score_table.table;
    table->total_score += table->score_lost;
    if (table->total_score >= 99999900u)
        table->total_score = 99999900u;
    table->round_wins += table->total_rounds;
    if (table->round_wins >= 356400u)
        table->round_wins = 356400u;
    for (i = 0; i <= 143; i++) {
        table->items.total_items[i] += table->items.new_items[i];
        if (table->items.total_items[i] >= 99)
            table->items.total_items[i] = 99;
    }
}

int score_table_find_active_player(void)
{
    int player;
    int selected = 0;

    for (player = 0; player < 4; player++) {
        if (active_player_mask & (1 << player)) {
            selected = player;
            break;
        }
    }
    return selected;
}

#undef ScoreTable
/* ---- menu_item_popup_overlays ---- */
typedef struct CanonEffect {
    unsigned char _l3p0[0x2];
    signed char variant; /* +0x02 */
    unsigned char _l3p1[0x11];
    signed char phase; /* +0x14 */
    unsigned char _l3p2[0x93];
    unsigned char visible; /* +0xA8 */
} CanonEffect;
typedef ModelPart CanonModel;
typedef MenuColorModel Model;
typedef struct Object {
    char pad00[2];
    signed char kind, id;
    char pad04[16];
    signed char state, phase, fade_phase;
    char pad17[4];
    signed char speed_kind;
    short timer, angle;
    char pad20[8];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    signed char enabled;
    char pada9[3];
    unsigned short flags;
    char padae[2];
    float fade;
    char padb4[12];
    int model_count;
    Model *models[32];
} Object;
typedef Vec3 F5_Vec3;
typedef struct F5_Model {
    signed char active;
    char pad1[5];
    short flags;
    void *mesh;
    char pad12[8];
    float alpha, red, green, blue;
    char pad24[84];
    Ang3 rotation;
    F5_Vec3 scale;
} F5_Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)();
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    F5_Vec3 position;
    Ang3 rotation;
    F5_Vec3 scale;
    F5_Vec3 velocity, origin;
    char pad100[8];
    F5_Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    unsigned char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    F5_Model *models[16];
    char pad260[792];
    struct {
        F5_Vec3 target;
        float distance;
    } state;
};
typedef Vec3 F6_Vec3;
typedef struct F6_Obj F6_Obj;
struct F6_Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)();
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    F6_Obj *owner;
    signed char phase, subphase;
    char pad16[6];
    short timer, frame, delay, index;
    char pad24[4];
    F6_Vec3 position, rotation, scale;
    char pad4c[32];
    F6_Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[22];
    F6_Obj *models[16];
};
typedef struct MenuObject MenuObject;
typedef ModelPart MenuPart;
struct MenuObject {
    signed char active, id, variant;
    char pad3;
    void (*callback)();
    char pad8[12];
    signed char phase;
    char pad21[19];
    Vec3 position;
    char pad52[12];
    Vec3 scale;
    char pad76[92];
    signed char visible;
    unsigned char kind;
    char pad170[2];
    short mask;
    char pad174[22];
    MenuPart *parts[13];
};
typedef struct {
    int v[6];
} D6;
typedef struct {
    char pad0[0x14];
    signed char phase, state;
    char pad16[0x28 - 0x16];
    Vec3 position;
    char pad34[0xa8 - 0x34];
    signed char visible;
    char padA9[3];
    unsigned short flags;
    char padAE[2];
    float alpha;
} RisingText;
typedef ModelPart F9_Model;
typedef struct F9_Object F9_Object;
struct F9_Object {
    signed char active, id, kind;
    char pad3;
    void (*update)();
    char pad8[12];
    signed char phase;
    char pad15[0x28 - 0x15];
    Vec3 position;
    char pad34[0xa8 - 0x34];
    signed char visible;
    unsigned char mode;
    char padaa[2];
    short flags;
    char padae[22];
    F9_Model *model;
};
typedef ModelPart PopupPart;
typedef struct Popup {
    signed char active, id, flags;
    char pad3;
    void (*update)();
    char pad8[19];
    signed char layer;
    char pad1c[12];
    Vec3 position;
    char pad34[12];
    Vec3 scale;
    char pad4c[93];
    signed char visible;
    char padaa[2];
    short mask;
    char padae[22];
    PopupPart *parts[8];
} Popup;
extern int model_bank_get_part_count();
extern int model_bank_bind_single_part();
extern int model_bank_bind_part_origin();
extern float math_sin_angle16();
extern int mesh_shift_uv_with_wrap();
extern void *object_create_with_initializer();
extern void object_destroy_and_unlink(void *);
extern int rand();
void score_table_merge_saved_totals(void);
int menu_clear_time_reward_roll();
void menu_popup_model_fade_rise_tick();
void menu_popup_pulse_drop_tick();
void menu_popup_update(CanonEffect *);
void menu_item_popup_spawn(signed char flags, int text, int number, Vec3 *position, Vec3 *scale,
                           signed char layer);
void menu_overlay_idle_callback();
void menu_overlay_single_spawn();
void menu_overlay_mesh_tick();
void menu_overlay_pair_spawn();
void menu_overlay_panel_tick();
void menu_spawn_scaled_model_group();
void menu_scale_growth_tick();
void menu_score_counter_spawn();
void menu_record_scale_growth_tick();
void menu_record_stats_display_spawn();
void menu_rising_text_fade_tick();
void menu_spawn_owner_sprite();
void menu_sparkle_recolor_tick();
void menu_spawn_sparkle_at();
extern int common_model_bank, menu_overlay_pair_models[];
extern const Vec3 menu_score_counter_digit_positions[];
extern const Vec3 menu_record_stats_first_row_positions[];
extern const Vec3 menu_record_stats_second_row_positions[];
extern const Vec3 menu_record_stats_digit_positions[];
extern char menu_overlay_mesh_uv_scroll[];
extern signed char clear_time_reward_flag, difficulty_table_variant;
extern unsigned int score_elapsed_frames;
extern const unsigned char clear_time_reward_rows[][8], clear_time_reward_items[][8];
extern const Vec3 menu_popup_pulse_drop_position;
extern int effect_model_bank;
void score_table_merge_saved_totals(void)
{
    unsigned int before;
    unsigned char previous;
    int i;

    before = game_save_data.score;
    for (i = 0; i <= 143; i++) {
        previous = game_save_data.items[i];
        game_save_data.items[i] += result_score_table.record.total_items[i];
        if (game_save_data.items[i] >= 99)
            game_save_data.items[i] = 99;
        if (previous != game_save_data.items[i])
            game_state.changed = 1;
    }
    game_save_data.score += result_score_table.record.total_score;
    if (game_save_data.score >= 99999900)
        game_save_data.score = 99999900;
    if (before != game_save_data.score)
        game_state.changed = 1;
}
int menu_clear_time_reward_roll()
{
    unsigned int elapsed;
    int tier, row;

    if (clear_time_reward_flag) {
        elapsed = score_elapsed_frames;
        if (elapsed <= 28800)
            tier = 7;
        else if (elapsed <= 32400)
            tier = 6;
        else if (elapsed <= 36000)
            tier = 5;
        else if (elapsed <= 39600)
            tier = 4;
        else if (elapsed <= 43200)
            tier = 3;
        else if (elapsed <= 46800)
            tier = 2;
        else if (elapsed <= 50400)
            tier = 1;
        else
            tier = 0;
        row = clear_time_reward_rows[difficulty_table_variant][tier];
        if (row > 0)
            return clear_time_reward_items[row][rand() % 8] + 1;
    }
    return 0;
}
void menu_popup_model_fade_rise_tick(o) Object *o;
{
    int i;
    switch (o->phase) {
    case 0:
        ++o->phase;
        o->fade_phase = 0;
        if (!(o->kind & 1)) {
            for (i = 0; i < o->model_count; ++i) {
                if (i == 0) {
                    o->models[i]->flags |= 0x200;
                    o->models[i]->color.x = o->models[i]->color.y = o->models[i]->color.z = 0.0f;
                } else {
                    o->models[i]->flags |= 0x200;
                    o->models[i]->color.x = o->models[i]->color.y = o->models[i]->color.z = 1.0f;
                }
            }
        }
        o->flags |= 0x400;
        o->fade = 0.0f;
        /* fall through */
    case 1:
        switch (o->fade_phase) {
        case 0:
            o->fade += o->speed_kind == 2 ? 0.05625f : 0.05f;
            if (!(1.0f > o->fade)) {
                o->fade = 1.0f;
                ++o->fade_phase;
            }
            break;
        case 1:
            if (!(1.0f > o->position.y))
                ++o->fade_phase;
            break;
        case 2:
            o->fade -= o->speed_kind == 2 ? 0.05625f : 0.05f;
            if (!(o->fade > 0.0f)) {
                o->fade = 0.0f;
                ++o->fade_phase;
                o->enabled = 0;
            }
            break;
        }
        o->position.y += o->speed_kind == 2 ? 0.01125f : 0.01f;
        if (!(o->position.y < 2.0f))
            ++o->phase;
        break;
    default:
        ++o->state;
        break;
    }
}
#undef RESOURCE
#define RESOURCE common_model_bank
void menu_popup_pulse_drop_tick(object) char *object;
{
    struct {
        char pad_0[20];
        signed char phase;
        signed char subphase;
        signed char sequence;
        char pad_17[9];
        short count;
        short angle_step;
        char pad_24[12];
        float position_z;
        char pad_34[12];
        float scale_x;
        float scale_y;
    } *fields = (void *)object;
    float pulse;
    Vec3 position;
    switch (fields->subphase) {
    case 0:
        fields->subphase++;
        fields->sequence = 0;
        fields->scale_y = 0.009375f;
        fields->scale_x = 0.009375f;
        fields->position_z = 2.0f;
        /* fall through */
    case 1:
        switch (fields->sequence) {
        case 0:
            fields->position_z -= 0.2f;
            if (!(fields->position_z > -5.05f)) {
                fields->position_z = -5.05f;
                fields->sequence++;
                fields->count = 0;
                fields->angle_step = 60;
            }
            break;
        case 1:
            fields->count += 20;
            fields->angle_step--;
            if (fields->count >= 360)
                fields->count -= 360;
            pulse = ((float)fields->angle_step / 100.0f) *
                    math_sin_angle16((int)(((float)fields->count * 65536.0f) / 360.0f));
            fields->scale_x = (1.2f - pulse) * 0.0078125f;
            fields->scale_y = (pulse + 1.2f) * 0.0078125f;
            if (fields->angle_step <= 0) {
                fields->sequence++;
                fields->scale_y = 0.009375f;
                fields->scale_x = 0.009375f;
                position = menu_popup_pulse_drop_position;
                menu_spawn_sparkle_at(0, &position);
            }
            break;
        }
        return;
    default:
        fields->phase++;
        break;
    }
}
#undef RESOURCE
void menu_popup_update(CanonEffect *object)
{
    switch (object->phase) {
    case 0:
        object->phase++;
        object->visible = 1;
        /* fall through */
    case 1:
        if (object->variant & 4) {
            menu_popup_pulse_drop_tick(object);
        } else {
            menu_popup_model_fade_rise_tick(object);
            if (result_score_table.current.phase > 1 || result_score_table.current.count > 2)
                object->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(object);
        break;
    }
}
#undef RESOURCE
#define RESOURCE common_model_bank
void menu_item_popup_spawn(signed char flags, int text, int number, Vec3 *position, Vec3 *scale,
                           signed char layer)
{
    Popup *o;
    PopupPart *part;
    int index, count;

    index = 0;
    count = 0;
    count += (flags & 128) ? 5 : 2;
    count += (flags & 2) ? 1 : 0;
    if (!(flags & 128) && !(flags & 1))
        count++;
    if ((o = object_create_with_initializer(8, 0, count)) == 0)
        return;
    o->id = -1;
    o->flags = flags;
    o->mask = 31;
    o->visible = 33;
    o->update = (void (*)())menu_popup_update;
    o->layer = layer;
    o->position = *position;
    o->position.x /= 128.0f;
    o->position.y /= 128.0f;
    o->position.z = -5.05f;
    o->scale.x = scale->x * 0.0078125f;
    o->scale.y = scale->y * 0.0078125f;
    o->scale.z = scale->z * 0.0015625f;
    part = o->parts[index++];
    part->active = 1;
    if (text < 129) {
        model_bank_bind_part_origin(part, 0, text + 31, common_model_bank);
        part->flags = 15;
    } else {
        model_bank_bind_part_origin(part, text - 129, 81, effect_model_bank);
        part->flags = 31;
        part->scale.x = part->scale.y = part->scale.z = 0.6f;
    }
    part = o->parts[index++];
    model_bank_bind_part_origin(part, 0, 31, common_model_bank);
    part->active = 1;
    part->flags = 15;
    if (flags & 128) {
        part = o->parts[index++];
        model_bank_bind_part_origin(part, 0, 26, common_model_bank);
        part->active = 1;
        part->flags = 15;
        part->position.x = 12.0f;
        part->position.y = -24.0f;
        part = o->parts[index++];
        model_bank_bind_part_origin(part, number / 10, 16, common_model_bank);
        part->active = 1;
        part->flags = 15;
        part->position.x = 26.0f;
        part->position.y = -24.0f;
        part = o->parts[index++];
        model_bank_bind_part_origin(part, number % 10, 16, common_model_bank);
        part->active = 1;
        part->flags = 15;
        part->position.x = 39.0f;
        part->position.y = -24.0f;
    }
    if (flags & 2) {
        part = o->parts[index++];
        model_bank_bind_part_origin(part, 0, 156, common_model_bank);
        part->active = 1;
        part->flags = 15;
        part->position.x = -5.0f;
        part->position.y = 5.0f;
    }
    if (!(flags & 128) && !(flags & 1)) {
        part = o->parts[index];
        model_bank_bind_part_origin(part, 0, 155, common_model_bank);
        part->active = 1;
        part->flags = 15;
        part->position.z += 0.00001f;
    }
}
#undef RESOURCE
void menu_overlay_idle_callback()
{
}
void menu_overlay_single_spawn()
{
    Obj *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(*(e->models + 0), 0, 153, common_model_bank);
        e->enabled = 1;
        e->flags = 15;
        e->kind = 128;
        e->id = -1;
        e->head.callback = (void *)(menu_overlay_idle_callback);
    }
}
void menu_overlay_mesh_tick(e) Obj *e;
{
    switch (e->phase) {
    case 0:
        e->phase++;
        break;
    }
    mesh_shift_uv_with_wrap(e->models[0]->mesh, menu_overlay_mesh_uv_scroll);
}
void menu_overlay_pair_spawn()
{
    Obj *e;
    int i;
    if ((e = object_create_with_initializer(5, 0, 2)) != 0) {
        for (i = 0; (unsigned)i < 2; i++) {
            model_bank_bind_single_part(e->models[i], 0, menu_overlay_pair_models[i],
                                        common_model_bank);
        }
        e->enabled = 1;
        e->flags = 15;
        e->kind = 128;
        e->id = -1;
        e->head.callback = (void *)(menu_overlay_mesh_tick);
    }
}
void menu_overlay_panel_tick(e) Obj *e;
{
    ModeState *mode;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->timer = 600;
        e->enabled = 1;
        e->models[0]->active = 1;
        e->models[1]->active = 1;
        e->position.z = -4.010000228881836f;
    case 1:
        switch (e->subphase) {
        case 0:
            e->position.z -= 0.10000000149011612f;
            if (!(e->position.z > (-5.010000228881836f))) {
                e->subphase++;
                e->position.z = -5.010000228881836f;
            }
            break;
        case 1:
            e->models[1]->scale.z -= 256.0f;
            if (!(e->models[1]->scale.z > 0.0f)) {
                e->subphase++;
                e->models[1]->scale.z = 0.0f;
            }
            break;
        default:
            switch (e->variant) {
            case 0:
            case 1:
            case 2:
            default:
                if (mode = &result_score_table.current, mode->phase > 1 || mode->count > 2)
                    e->phase++;
                break;
            case 3:
                if (result_score_table.current.phase > 1)
                    e->phase++;
                break;
            }
            break;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void menu_spawn_scaled_model_group(player, bank, position, scale) signed char player;
int bank;
F6_Vec3 *position;
F6_Vec3 *scale;
{
    int count = model_bank_get_part_count(bank, common_model_bank);
    F6_Obj *e;
    int i;
    if ((e = object_create_with_initializer(8, 0, count)) != 0) {
        for (i = 0; i < count; i++) {
            F6_Obj *m = e->models[i];
            model_bank_bind_single_part(m, i, bank, common_model_bank);
            m->active = 1;
            m->head.model.flags = 31;
            m->model_position = *position;
            m->model_scale = *scale;
        }
        e->id = -1;
        e->variant = player;
        e->flags = 31;
        e->kind = 33;
        e->head.callback = (void *)(menu_overlay_panel_tick);
        e->scale.x = e->scale.y = 0.0078125f;
        e->scale.z = 1.5624998923158273e-5f;
    }
}
void menu_scale_growth_tick(e) F6_Obj *e;
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->enabled = 1;
        e->flags = 31;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
    case 1:
        e->scale.z += 0.1f;
        if (!(1.0f > e->scale.z)) {
            e->phase++;
            e->scale.z = 1.0f;
        }
        e->scale.x = e->scale.y = e->scale.z;
        break;
    }
}
#undef RESOURCE
#define RESOURCE common_model_bank
void menu_score_counter_spawn(kind, number, position) int kind;
int number;
Vec3 *position;
{
    MenuObject *object;
    MenuPart *child;
    int digits[8], count, i;
    if ((object = object_create_with_initializer(5, 0, 11)) == 0)
        return;
    object->mask = 15;
    object->kind = 128;
    model_bank_bind_single_part(object->parts[0], 0, kind ? 12 : 11, RESOURCE);
    model_bank_bind_single_part(object->parts[1], 0, 10, RESOURCE);
    if (number > 999999)
        model_bank_bind_single_part(object->parts[2], 0, 159, RESOURCE);
    else {
        model_bank_bind_single_part(object->parts[2], 0, 158, RESOURCE);
        if (number < 1000)
            object->parts[2]->active = 0;
        else
            object->parts[2]->active = 1;
    }
    if (number > 99999999)
        number = 99999999;
    if (number >= 10000000)
        count = 8;
    else if (number >= 1000000)
        count = 7;
    else if (number >= 100000)
        count = 6;
    else if (number >= 10000)
        count = 5;
    else if (number >= 1000)
        count = 4;
    else if (number >= 100)
        count = 3;
    else if (number >= 10)
        count = 2;
    else
        count = 1;
    digits[7] = number / 10000000;
    number %= 10000000;
    digits[6] = number / 1000000;
    number %= 1000000;
    digits[5] = number / 100000;
    number %= 100000;
    digits[4] = number / 10000;
    number %= 10000;
    digits[3] = number / 1000;
    number %= 1000;
    digits[2] = number / 100;
    number %= 100;
    digits[1] = number / 10;
    number %= 10;
    digits[0] = number;
    for (i = 0; i < 8; i++) {
        model_bank_bind_single_part(object->parts[i + 3], digits[i], 0, RESOURCE);
        object->parts[i + 3]->position = menu_score_counter_digit_positions[i];
        object->parts[i + 3]->active = (signed char)(count > i ? 1 : 0);
    }
    object->id = -1;
    object->callback = menu_scale_growth_tick;
    object->position = *position;
}
void menu_record_scale_growth_tick(p) MenuObject *p;
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        p->visible = 1;
        p->mask = 31;
        p->scale.x = p->scale.y = p->scale.z = 0.0f;
    case 1:
        if (!(1.0f > (p->scale.z += 0.1f))) {
            ++p->phase;
            p->scale.z = 1.0f;
        }
        p->scale.x = p->scale.y = p->scale.z;
        break;
    }
}
void menu_record_stats_display_spawn(unused, first, second, ticks, position) int unused;
int first;
int second;
int ticks;
Vec3 *position;
{
    MenuObject *object;
    int count, i;
    int digits[6];
    D6 *d;
    if ((object = object_create_with_initializer(5, 0, 13)) == 0)
        return;
    object->mask = 15;
    object->kind = 128;
    model_bank_bind_single_part(object->parts[0], 0, 29, RESOURCE);
    if (first > 999)
        first = 999;
    if (first >= 100)
        count = 3;
    else if (first >= 10)
        count = 2;
    else
        count = 1;
    d = (D6 *)digits;
    d->v[2] = first / 100;
    first %= 100;
    d->v[1] = first / 10;
    first %= 10;
    d->v[0] = first;
    for (i = 0; i < 3; i++) {
        model_bank_bind_single_part(object->parts[i + 1], ((int *)d)[i], 16, RESOURCE);
        object->parts[i + 1]->position = menu_record_stats_first_row_positions[i];
        object->parts[i + 1]->active = (signed char)(count > i ? 1 : 0);
    }
    if (second > 999)
        second = 999;
    if (second >= 100)
        count = 3;
    else if (second >= 10)
        count = 2;
    else
        count = 1;
    d->v[2] = second / 100;
    second %= 100;
    d->v[1] = second / 10;
    second %= 10;
    ((int *)d)[0] = second;
    for (i = 0; i < 3; i++) {
        model_bank_bind_single_part(object->parts[i + 4], ((int *)d)[i], 16, RESOURCE);
        object->parts[i + 4]->position = menu_record_stats_second_row_positions[i];
        object->parts[i + 4]->active = (signed char)(count > i ? 1 : 0);
    }
    if (ticks > 356400)
        ticks = 356400;
    {
        int *p;
        *(p = &d->v[5]) = ticks / 3600;
        ticks %= 3600;
        d->v[4] = *p % 10;
        *p = *p / 10;
        *(p = &d->v[3]) = ticks / 60;
        ticks %= 60;
        d->v[2] = *p % 10;
        *p = *p / 10;
        p = &d->v[1];
        *p = ticks;
        d->v[0] = *p % 10;
        *p = *p / 10;
    }
    {
        const Vec3 *digit_position = menu_record_stats_digit_positions;
        for (i = 0; i < 6; ++i) {
            model_bank_bind_single_part(object->parts[i + 7], ((int *)d)[i], 16, RESOURCE);
            object->parts[i + 7]->position = *digit_position++;
        }
    }
    object->id = -1;
    object->callback = menu_record_scale_growth_tick;
    object->position = *position;
}
#undef RESOURCE
void menu_rising_text_fade_tick(e) RisingText *e;
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->state = 0;
        e->flags |= 0x400;
        e->alpha = 0.0f;
        e->position.y = -240.0f;
    case 1: {
        const float fade_step = 0.05f;
        switch (e->state) {
        case 0:
            e->alpha += fade_step;
            if (!(1.0f > e->alpha)) {
                e->alpha = 1.0f;
                e->state++;
            }
            break;
        case 1:
            if (!(e->position.y < 200.0f)) {
                e->state++;
            }
            break;
        case 2:
            e->alpha -= fade_step;
            if (!(e->alpha > 0.0f)) {
                e->alpha = 0.0f;
                e->state++;
                e->visible = 0;
            }
            break;
        }
        e->position.y += 2.0f;
        if (!(e->position.y < 240.0f)) {
            e->phase++;
        }
        if (result_score_table.current.phase > 1 || result_score_table.current.count > 2) {
            e->phase++;
        }
        break;
    }
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void menu_spawn_owner_sprite(kind) int kind;
{
    F9_Object *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(e->model, 0, 27, common_model_bank);
        e->visible = 1;
        e->flags = 15;
        e->mode = 128;
        e->id = -1;
        e->update = menu_rising_text_fade_tick;
        e->kind = kind;
    }
}
void menu_sparkle_recolor_tick(e) F9_Object *e;
{
    switch (e->phase) {
    case 0:
        e->phase++;
        e->model->flags |= 0x200;
    case 1:
        e->model->red = (float)(rand() % 10) * 0.1f;
        e->model->green = (float)(rand() % 10) * 0.1f;
        e->model->blue = (float)(rand() % 10) * 0.1f;
    }
}
void menu_spawn_sparkle_at(kind, position) int kind;
Vec3 *position;
{
    F9_Object *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(e->model, 0, 28, common_model_bank);
        e->visible = 1;
        e->flags = 15;
        e->mode = 128;
        e->id = -1;
        e->update = menu_sparkle_recolor_tick;
        e->position = *position;
    }
}
