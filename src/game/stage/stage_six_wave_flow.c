/* @unit 0c0f1a68-0c0f25d8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef struct Obj Obj;
typedef struct {
    char pad0[20];
    signed char phase, step, sub, wave, state;
    char pad19[3];
    short timer;
    short spawned_a;
    short spawned_b;
    char pad22[134];
    signed char visible;
    char pada9[23];
    int count;
    char padc4[856];
    union {
        Obj *objects[32];
        Obj *groups[2][16];
    } u;
    char pad49c[388];
    signed char busy;
    char pad621[207];
    Vec3 points[4];
    float view_x, view_y;
} Stage;
extern Stage stage_control;
extern GameState game_state;
extern GamePlayer player_table[];
extern Vec3 stage_six_camera_points[][4];
extern float stage_six_view_x[];
extern float stage_six_view_y[];
extern unsigned int stage_background_colors[][3][3];
extern signed char stage_six_slot_defs[][48];
extern signed char stage_area;
extern SpawnList stage_six_wave_primary_lists[];
extern SpawnList stage_six_wave_secondary_lists[];
extern const char stage_intro_fade_bounds[];
extern int rand(void);
extern void stage_store_world_position(const unsigned int *);
extern void stage_light_fog_apply_scene_mode(int, int);
extern int stage_spawn_object_list(int, short *, int);
extern void camera_slots_set_script_limits(int, int, int);
void stage_item_pool_add_kind_range(int, int);
void stage_item_pool_remove_kind_range(int, int);
void camera_stage_bounds_init(int, int, int, int, const void *);
extern const char stage_wave_effect_bounds_near[], stage_wave_effect_bounds_mid[],
    stage_wave_effect_bounds_far[];
extern Obj *stage_item_spawn_from_params(int, int, int, signed char *);
extern void object_request_mode_seven(Obj *);
int stage_six_slot_spawn(int arg, signed char *key);

void stage_load_camera_points(int layout)
{
    unsigned int i;
    for (i = 0; i < 4; i++)
        stage_control.points[i] = stage_six_camera_points[layout][i];
}

void stage_shuffle_player_starts()
{
    int order[4];
    int i, a, b, t;
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 10; i++) {
        a = rand() % 4;
        b = rand() % 4;
        t = order[a];
        order[a] = order[b];
        order[b] = t;
    }
    for (i = 0; i < 4; i++)
        player_table[order[i]].position = stage_control.points[i];
}

void stage_six_slots_spawn_all(int arg)
{
    int i;
    if (game_state.boss_kind == 2) {
        for (i = 0; i < 4; i++) {
            stage_control.u.objects[16 + i] = 0;
            stage_six_slot_spawn(arg, stage_six_slot_defs[i]);
        }
    }
}

void stage_select_camera_view(int camera)
{
    game_state.position_set = camera;
    stage_control.view_x = stage_six_view_x[camera];
    stage_control.view_y = stage_six_view_y[camera];
    stage_control.spawned_a = 0;
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
    stage_load_camera_points(camera == 0 ? 0 : 3);
}

void stage_place_players_shuffled(void)
{
    stage_shuffle_player_starts(stage_area);
}

void stage_start_intro_fade(int frames)
{
    switch (stage_area) {
    case 0:
        camera_stage_bounds_init(0x4000, 0x1555, frames, 2, stage_intro_fade_bounds);
        break;
    default:
        camera_slots_set_script_limits(0, 0, frames);
        break;
    }
}

int stage_spawn_primary_list(int index)
{
    int result;
    stage_control.spawned_a = 0;
    result =
        stage_spawn_object_list(stage_six_wave_primary_lists[index].list, &stage_control.spawned_a,
                                stage_six_wave_primary_lists[index].count);
    if (result < 0)
        return -1;
    return 0;
}

int stage_spawn_secondary_list(int index)
{
    int result;
    stage_control.spawned_b = 0;
    result = stage_spawn_object_list(stage_six_wave_secondary_lists[index].list,
                                     &stage_control.spawned_b,
                                     stage_six_wave_secondary_lists[index].count);
    if (result < 0)
        return -1;
    return 0;
}

void stage_update_wave_spawn_pair(int index, int enabled)
{
    switch (index) {
    case 0:
        if (enabled)
            stage_item_pool_remove_kind_range(0, 1);
        else
            stage_item_pool_add_kind_range(0, 1);
        break;
    case 1:
        if (enabled)
            stage_item_pool_remove_kind_range(2, 3);
        else
            stage_item_pool_add_kind_range(2, 3);
        break;
    case 2:
        if (enabled)
            stage_item_pool_remove_kind_range(4, 5);
        else
            stage_item_pool_add_kind_range(4, 5);
        break;
    case 3:
        if (enabled)
            stage_item_pool_remove_kind_range(6, 7);
        else
            stage_item_pool_add_kind_range(6, 7);
        break;
    }
}
void stage_select_wave_effect(int index)
{
    switch (index) {
    case 0:
        camera_stage_bounds_init(0x4000, 0x1555, 10, 2, stage_wave_effect_bounds_near);
        break;
    case 1:
        camera_stage_bounds_init(0x4000, 0x1555, 10, 2, stage_wave_effect_bounds_mid);
        break;
    case 2:
        camera_stage_bounds_init(0x4000, 0x1555, 10, 2, stage_wave_effect_bounds_far);
        break;
    }
}

int stage_six_slot_spawn(int arg, signed char *key)
{
    int i;
    int n;
    for (i = 0; i < 4; i++) {
        n = (((*key) * 4) + i) + 16;
        if (!stage_control.u.objects[n]) {
            stage_control.u.objects[n] =
                stage_item_spawn_from_params(game_state.player, n, arg, key);
            return 1;
        }
    }
    return 0;
}

int stage_six_slot_group_empty(int key)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (stage_control.u.objects[((key * 4) + 16) + i])
            return 0;
    }
    return 1;
}

void stage_six_slots_request_mode_seven(void)
{
    unsigned int i;
    for (i = 0; i < 16; i++) {
        if (stage_control.u.groups[1][i])
            object_request_mode_seven(stage_control.u.groups[1][i]);
    }
}

extern int stage_six_wave_level_thresholds[];
extern signed char stage_six_wave_spawn_indices[][3][8][3][4];
extern signed char (*stage_six_wave_key_tables[])[48];
extern int stage_wave_group_progress[];
extern void adxt_play_track_from_grid(int, int);
extern void adxt_play_track_from_index(int);
extern void adxt_play_track_from_entry(int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void camera_apply_command_variant(int, int);
extern int round_is_active_stage_three(void);
extern void stage_item_pool_clear_slots(void);
extern int round_active_player_skip_pressed(void);
extern void player_audio_trigger_round_cues(void);
extern void actor_set_action(GamePlayer *, int, int);
extern void boss_actor_enter_action_mode(GamePlayer *, int, int);
extern void player_voice_play(GamePlayer *, int);

int stage_six_wave_spawn_groups(int stage)
{
    int i, j, level, finished, index;
    signed char *key;
    int result = 0;
    level = 0;
    for (i = 0; i < 8; i++) {
        if (game_state.rank[0] >= stage_six_wave_level_thresholds[i])
            level = i;
    }
    level &= 7;
    switch (stage_control.state) {
    case 0:
        stage_control.state++;
        stage_wave_group_progress[0] = stage_wave_group_progress[1] = stage_wave_group_progress[2] =
            0;
    case 1:
        finished = 0;
        for (i = 0; i < 3; i++) {
            if (stage_wave_group_progress[i] < 3) {
                if (stage_six_slot_group_empty(i)) {
                    for (j = 0; j < 4; j++) {
                        index = stage_six_wave_spawn_indices[stage][i][level]
                                                            [stage_wave_group_progress[i]][j];
                        if (index >= 0) {
                            key = stage_six_wave_key_tables[stage][index];
                            stage_six_slot_spawn(0, key);
                        }
                    }
                    stage_wave_group_progress[i]++;
                }
            } else {
                finished++;
            }
        }
        if (finished >= 3)
            stage_control.state++;
        break;
    default:
        if (stage_six_slot_group_empty(0) && stage_six_slot_group_empty(1) &&
            stage_six_slot_group_empty(2)) {
            stage_control.state = 0;
            result = 1;
        }
        break;
    }
    return result;
}

int stage_six_finale_active(void)
{
    return game_state.stage == 6 && stage_control.phase > 0 && stage_control.step == 4 &&
                   stage_control.sub > 1
               ? 1
               : 0;
}

void stage_six_flow_tick(void)
{
    int i;
    switch (stage_control.phase) {
    case 0:
        stage_control.phase++;
        stage_control.count = 0;
        stage_control.visible = 0;
        stage_control.step = 0;
    case 1:
        switch (stage_control.step) {
        case 0:
            stage_control.step++;
            stage_control.wave = 0;
            stage_select_camera_view(0);
            adxt_play_track_from_grid(game_state.stage, game_state.position_set);
            stage_spawn_secondary_list(stage_control.wave);
        case 1:
            if (stage_spawn_primary_list(game_state.position_set)) {
                stage_control.step++;
                stage_place_players_shuffled();
            }
            break;
        case 2:
            if (round_is_active_stage_three()) {
                stage_control.step++;
                stage_control.wave = 0;
                stage_control.sub = 0;
                stage_control.state = 0;
            }
            break;
        case 3:
            switch (stage_control.sub) {
            case 0:
                stage_control.timer = 2700;
                stage_control.sub++;
                stage_control.state = 0;
                stage_update_wave_spawn_pair(stage_control.wave, 0);
                if (stage_control.wave) {
                    stage_spawn_secondary_list(stage_control.wave);
                    stage_update_wave_spawn_pair(stage_control.wave - 1, 1);
                    stage_load_camera_points(stage_control.wave);
                }
                stage_select_wave_effect(stage_control.wave);
            case 1:
                if (stage_six_wave_spawn_groups(stage_control.wave))
                    stage_control.timer = 0;
                if (--stage_control.timer <= 0) {
                    stage_control.sub++;
                    stage_six_slots_request_mode_seven();
                }
                break;
            case 2:
                if (++stage_control.wave >= 3) {
                    stage_control.step++;
                    stage_control.sub = 0;
                    stage_update_wave_spawn_pair(2, 1);
                } else {
                    stage_control.sub++;
                    stage_control.timer = 120;
                }
                break;
            case 3:
                if (--stage_control.timer <= 0)
                    stage_control.sub = 0;
                break;
            }
            break;
        case 4:
            switch (stage_control.sub) {
            case 0:
                stage_control.sub++;
                camera_apply_command_variant(25, 7);
                stage_control.timer = 300;
            case 1:
                if (--stage_control.timer <= 0) {
                    stage_control.sub++;
                    stage_control.timer = 300;
                    game_state.phase = 0;
                }
                break;
            case 2:
                if (--stage_control.timer <= 0) {
                    stage_control.sub++;
                    stage_select_camera_view(1);
                    stage_control.busy = 1;
                }
                if (stage_control.timer == 272)
                    adxt_ramp_preset_one_to_zero(30, 0);
                if (stage_control.timer == 240) {
                    adxt_play_track_from_index(14);
                    player_audio_trigger_round_cues();
                }
                break;
            case 3:
                if (stage_spawn_primary_list(game_state.position_set)) {
                    stage_control.sub++;
                    i = 0;
                    for (; i < 4; i++) {
                        if (player_table[i].kind == 13)
                            continue;
                        player_table[i].position.x = -100.0f + 100.0f * (float)i;
                        player_table[i].position.y = 800.0f;
                        player_table[i].position.z = 1000.0f;
                        if (player_table[i].present && player_table[i].health > 0.0f)
                            actor_set_action(&player_table[i], 0, 0);
                    }
                }
                break;
            default:
                stage_control.step++;
                stage_control.sub = 0;
                stage_control.timer = 0;
                boss_actor_enter_action_mode(&player_table[game_state.player], 19, 0);
                break;
            }
            break;
        case 5:
            switch (stage_control.sub) {
            case 0:
                stage_control.sub++;
                if (game_state.boss_kind)
                    camera_apply_command_variant(25, 8);
                stage_control.timer = 600;
                break;
            case 1:
                if (round_active_player_skip_pressed()) {
                    stage_control.sub++;
                } else if (--stage_control.timer < 0) {
                    stage_control.sub = 99;
                } else {
                    break;
                }
                stage_control.wave = 0;
                break;
            case 2:
                switch (stage_control.wave) {
                case 0:
                    stage_control.wave++;
                    boss_actor_enter_action_mode(&player_table[game_state.player], 64, 0);
                    if (game_state.boss_kind)
                        player_voice_play(&player_table[game_state.player], 24);
                    break;
                case 1:
                    stage_control.sub = 99;
                    stage_control.wave = 0;
                    stage_start_intro_fade(0);
                    break;
                }
                break;
            default:
                stage_control.step++;
                stage_control.sub = 0;
                stage_update_wave_spawn_pair(3, 0);
                game_state.phase = 2;
                adxt_play_track_from_grid(game_state.stage, game_state.position_set);
                if (round_is_active_stage_three())
                    adxt_play_track_from_entry(19, 0);
                stage_start_intro_fade(10);
                break;
            }
            break;
        case 6:
            break;
        case 7:
            stage_select_camera_view(game_state.position_set);
            stage_control.step++;
        case 8:
            if (stage_spawn_primary_list(game_state.position_set + 2)) {
                stage_control.step++;
                stage_item_pool_clear_slots();
            }
            break;
        case 9:
            break;
        }
        break;
    }
}

void stage_six_item_init_noop(void)
{
}
