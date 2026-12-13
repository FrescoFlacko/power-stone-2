/* @unit 0c0f56cc-0c0f599c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"

extern int rand(void);
extern void adxt_play_track_from_grid(int, int);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_slots_set_script_limits(int, int, int);
extern int round_is_active_stage_three(void);
extern void stage_item_pool_add_kind_range(int, int);
extern void stage_item_pool_clear_slots(void);

typedef Vec3 Position;


extern GameState game_state;
extern StageControl stage_control;
extern GamePlayer player_table[];
extern Position stage_a_spawn_positions[][4];
extern float stage_a_bound_720[];
extern float stage_a_bound_724[];
extern unsigned int stage_background_colors[][3][3];
extern signed char stage_area;
extern SpawnList stage_a_round_object_lists[];
extern int stage_spawn_object_list(int, short *, int);
extern void stage_store_world_position(const unsigned int *);

void stage_a_load_spawn_positions(void)
{
    unsigned int offset;

    for (offset = 0; offset < sizeof stage_control.point; offset += sizeof(Position)) {
        *(Position *)((char *)stage_control.point + offset) =
            *(Position *)((char *)stage_a_spawn_positions[game_state.position_set] + offset);
    }
}

void stage_a_shuffle_player_spawns()
{
    int order[4];
    int i;
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 10; i++) {
        int a = rand() % 4;
        int b = rand() % 4;
        int t = order[a];
        order[a] = order[b];
        order[b] = t;
    }
    for (i = 0; i < 4; i++)
        player_table[order[i]].position = stage_control.point[i];
}

void stage_a_select_position_set(int position_set)
{
    game_state.position_set = position_set;
    stage_control.camera_a = stage_a_bound_720[position_set];
    stage_control.camera_b = stage_a_bound_724[position_set];
    stage_control.frame = 0;
    if (stage_control.subphase != 4)
        adxt_play_track_from_grid(game_state.stage, game_state.position_set);
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
}

void stage_a_place_players_shuffled(void)
{
    stage_a_shuffle_player_spawns(stage_area);
}

void stage_a_start_camera_turn(int frames)
{
    switch (stage_area) {
    default:
        camera_slots_set_script_limits(-8192, 2730, frames);
        break;
    }
}

void stage_a_start_quick_camera_turn(void)
{
    stage_a_start_camera_turn(10);
}

int stage_a_spawn_round_objects(void)
{
    int result =
        stage_spawn_object_list(stage_a_round_object_lists[stage_area].list, &stage_control.frame,
                                stage_a_round_object_lists[stage_area].count);
    if (result < 0)
        return -1;
    return 0;
}

void stage_a_intro_sequence_tick(void)
{
    switch (stage_control.phase) {
    case 0:
        stage_control.phase++;
        stage_control.model_count = 0;
        stage_control.visible = 0;
        stage_control.subphase = 0;
    case 1:
        stage_a_load_spawn_positions();
        switch (stage_control.subphase) {
        case 0:
            stage_a_select_position_set(0);
            stage_control.subphase++;
        case 1:
            if (stage_a_spawn_round_objects()) {
                stage_control.subphase++;
                stage_a_place_players_shuffled();
            }
            break;
        case 2:
            if (round_is_active_stage_three()) {
                stage_control.subphase++;
                stage_a_start_quick_camera_turn();
                stage_item_pool_add_kind_range(0, 3);
            }
            break;
        case 3:
            break;
        case 4:
            stage_a_select_position_set(stage_area);
            stage_control.subphase++;
        case 5:
            if (stage_a_spawn_round_objects()) {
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

void stage_a_idle_tick(void)
{
}
