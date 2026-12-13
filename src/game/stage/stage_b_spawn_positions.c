/* @unit 0c0f6090-0c0f6360 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"

extern int rand(void);

typedef Vec3 Position;


typedef struct {
    char reserved[20];
    signed char state;
    signed char phase;
    char reserved2[8];
    short spawn_count;
    char reserved3[136];
    signed char flag_a8;
    char reserved4[23];
    int counter_c0;
    char reserved5[0x6f0 - 0xc4];
    Position starting_position[4];
    float camera_a;
    float camera_b;
} World;


typedef struct {
    void *list;
    int limit;
} SpawnList;

extern GameState game_state;
extern World stage_control;
extern GamePlayer player_table[];
extern Position stage_b_spawn_positions[][4];
extern float stage_b_camera_a[];
extern float stage_b_camera_b[];
extern unsigned int stage_background_colors[][3][3];
extern signed char stage_area;
extern SpawnList stage_b_round_object_lists[];
extern short stage_control_spawn_count;

extern void stage_light_fog_apply_scene_mode(int mode, int variant);
extern void camera_slots_set_script_limits(int a, int b, int c);
extern int stage_spawn_object_list(void *list, short *count, int limit);
extern void stage_item_pool_add_kind_range(int first, int last);
extern int round_is_active_stage_three(void);
extern void adxt_play_track_from_grid(int stage, int set);
extern void stage_item_pool_clear_slots(void);
extern void stage_store_world_position(const unsigned int *);

void stage_b_load_spawn_positions(void)
{
    unsigned int offset;

    for (offset = 0; offset < sizeof stage_control.starting_position; offset += sizeof(Position)) {
        *(Position *)((char *)stage_control.starting_position + offset) =
            *(Position *)((char *)stage_b_spawn_positions[game_state.position_set] + offset);
    }
}

void stage_b_shuffle_player_spawns()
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
        player_table[order[i]].position = stage_control.starting_position[i];
}

void stage_b_apply_position_set(int set)
{
    game_state.position_set = set;
    stage_control.camera_a = stage_b_camera_a[set];
    stage_control.camera_b = stage_b_camera_b[set];
    stage_control.spawn_count = 0;
    if (stage_control.phase != 4)
        adxt_play_track_from_grid(game_state.stage, game_state.position_set);
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
}

void stage_b_shuffle_round_spawns(void)
{
    stage_b_shuffle_player_spawns(stage_area);
}

void stage_b_start_camera_turn(int duration)
{
    /* Stage B uses the default timing for every round mode. */
    switch (stage_area) {
    default:
        camera_slots_set_script_limits(0x2000, 0x1555, duration);
    }
}

void stage_b_start_short_camera_turn(void)
{
    stage_b_start_camera_turn(10);
}

int stage_b_spawn_round_objects(void)
{
    int r = stage_spawn_object_list(stage_b_round_object_lists[stage_area].list,
                                    &stage_control_spawn_count,
                                    stage_b_round_object_lists[stage_area].limit);
    if (r < 0)
        return -1;
    return 0;
}

void stage_b_intro_tick(void)
{
    World *w = &stage_control;

    switch (w->state) {
    case 0:
        w->state++;
        w->counter_c0 = 0;
        w->flag_a8 = 0;
        w->phase = 0;
    case 1:
        stage_b_load_spawn_positions();
        switch (w->phase) {
        case 0:
            stage_b_apply_position_set(0);
            w->phase++;
        case 1:
            if (stage_b_spawn_round_objects()) {
                w->phase++;
                stage_b_shuffle_round_spawns();
            }
            break;
        case 2:
            if (round_is_active_stage_three()) {
                w->phase++;
                stage_b_start_short_camera_turn();
                stage_item_pool_add_kind_range(0, 11);
            }
            break;
        case 3:
            break;
        case 4:
            stage_b_apply_position_set(stage_area);
            w->phase++;
        case 5:
            if (stage_b_spawn_round_objects()) {
                w->phase++;
                stage_item_pool_clear_slots();
            }
            break;
        case 6:
            break;
        }
        break;
    }
}

void stage_b_post_init_noop(void)
{
}
