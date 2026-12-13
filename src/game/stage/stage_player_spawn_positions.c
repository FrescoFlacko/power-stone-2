/* @unit 0c0f5dc4-0c0f6090 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
extern int rand(void);
typedef Vec3 Position;
extern GameState game_state;
extern StageControl stage_control;
extern GamePlayer player_table[];
extern Position stage_set_starting_positions[][4];

void stage_load_starting_positions(void)
{
    unsigned int offset;
    for (offset = 0; offset < sizeof stage_control.point; offset += sizeof(Position)) {
        *(Position *)((char *)stage_control.point + offset) =
            *(Position *)((char *)stage_set_starting_positions[game_state.position_set] + offset);
    }
}

void stage_shuffle_player_spawn_positions()
{
    int order[4];
    int i, a, b, tmp;
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 10; i++) {
        a = rand() % 4;
        b = rand() % 4;
        tmp = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    for (i = 0; i < 4; i++) {
        player_table[order[i]].position = stage_control.point[i];
    }
}

extern signed char stage_area;
extern float stage_set_view_x[];
extern float stage_set_view_y[];
extern unsigned int stage_background_colors[][3][3];
extern SpawnList stage_spawn_positions_object_lists[];
extern void adxt_play_track_from_grid(int, int);
extern void stage_store_world_position(const unsigned int *);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_slots_set_script_limits(int, int, int);
extern int stage_spawn_object_list(int, short *, int);
extern int round_is_active_stage_three(void);
extern void stage_item_pool_add_kind_range(int, int);
extern void stage_item_pool_clear_slots(void);

void stage_select_position_set_view(int set)
{
    game_state.position_set = set;
    stage_control.camera_a = stage_set_view_x[set];
    stage_control.camera_b = stage_set_view_y[set];
    stage_control.frame = 0;
    if (stage_control.subphase != 4)
        adxt_play_track_from_grid(game_state.stage, game_state.position_set);
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
}

void stage_place_players_at_spawn_positions(void)
{
    stage_shuffle_player_spawn_positions(stage_area);
}

void stage_spawn_positions_start_fade(int frames)
{
    switch (stage_area) {
    default:
        camera_slots_set_script_limits(0, 2730, frames);
        break;
    }
}

void stage_spawn_positions_start_fade_10(void)
{
    stage_spawn_positions_start_fade(10);
}

int stage_spawn_positions_object_list(void)
{
    int result;
    result = stage_spawn_object_list(stage_spawn_positions_object_lists[stage_area].list,
                                     &stage_control.frame,
                                     stage_spawn_positions_object_lists[stage_area].count);
    if (result < 0)
        return -1;
    return 0;
}

void stage_spawn_positions_intro_tick(void)
{
    switch (stage_control.phase) {
    case 0:
        stage_control.phase++;
        stage_control.model_count = 0;
        stage_control.visible = 0;
        stage_control.subphase = 0;
    case 1:
        stage_load_starting_positions();
        switch (stage_control.subphase) {
        case 0:
            stage_select_position_set_view(0);
            stage_control.subphase++;
        case 1:
            if (stage_spawn_positions_object_list()) {
                stage_control.subphase++;
                stage_place_players_at_spawn_positions();
            }
            break;
        case 2:
            if (round_is_active_stage_three()) {
                stage_control.subphase++;
                stage_spawn_positions_start_fade_10();
                stage_item_pool_add_kind_range(0, 4);
            }
            break;
        case 3:
            break;
        case 4:
            stage_select_position_set_view(stage_area);
            stage_control.subphase++;
        case 5:
            if (stage_spawn_positions_object_list()) {
                stage_control.subphase++;
                stage_item_pool_clear_slots();
            }
            break;
        case 6:
            break;
        }
        break;
    }
}

void stage_spawn_positions_noop(void)
{
}
