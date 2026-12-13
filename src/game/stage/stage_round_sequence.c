/* @unit 0c0d0cc8-0c0d14e4 @fill 00 -extra=a=400 */
#include "ps2_stage_camera.h"
#include "ps2_math.h"
#include "ps2_stage.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef struct {
    signed char pad0[20];
    signed char state;
} Part;
typedef struct {
    char pad0[4];
    float x;
    char pad8[4];
    float z;
    char pad10[0x30 - 0x10];
} Spark;
typedef struct World {
    char pad0[20];
    signed char phase; /* 0x14 */
    signed char step; /* 0x15 */
    signed char substep; /* 0x16 */
    char pad17[5];
    short timer; /* 0x1c */
    short spawn_index; /* 0x1e */
    short cue; /* 0x20 */
    short cue_time; /* 0x22 */
    char pad24[0xa8 - 0x24];
    signed char flag_a8; /* 0xa8 */
    char pada9[0xc0 - 0xa9];
    int count_c0; /* 0xc0 */
    char padc4[0x430 - 0xc4];
    Part *gate_a; /* 0x430 */
    Part *gate_b; /* 0x434 */
    char pad438[0x59c - 0x438];
    Spark *sparks; /* 0x59c */
    char pad5a0[0x620 - 0x5a0];
    signed char flag_620; /* 0x620 */
    char pad621[0x6f0 - 0x621];
    Vec3 corners[4]; /* 0x6f0 */
    float bound_720; /* 0x720 */
    float bound_724; /* 0x724 */
    char pad728[0x740 - 0x728];
    Vec3 focus; /* 0x740 */
} World;

extern World stage_control;
extern GameState game_state;
extern GamePlayer player_table[];
extern Vec3 stage_player_start_points[];
extern Vec3 stage_round_corner_positions[][4];
extern float stage_round_bound_720[];
extern float stage_round_bound_724[];
extern Vec3 stage_round_focus_dirs[];
extern unsigned int stage_background_colors[][3][3];
extern short stage_round_sequence_durations[];
extern short stage_round_sequence_start_timer[];
extern short stage_round_sequence_cue_times[];
extern Vec3 stage_round_cue_item_positions[];
extern SpawnList stage_round_object_lists[];
extern CameraRequest *stage_round_camera_request_presets[];
extern signed char stage_area;
extern signed char game_mode;
extern int rand(void);
extern void adxt_play_track_from_grid(int, int);
extern void stage_store_world_position(const unsigned int *);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_slots_set_script_limits(int, int, int);
extern int stage_spawn_object_list(int, short *, int);
extern void stage_item_pool_add_kind_range(int, int);
extern void stage_item_pool_remove_kind_range(int, int);
extern void stage_item_pool_clear_slots(void);
extern void stage_particle_field_spawn(int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern int round_is_active_stage_three(void);
extern void audio_fade_banked_sound(int, int, int);
extern void vib_players_start_pattern(int);
extern void actor_set_action(GamePlayer *, int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void adxt_play_track_from_entry(int, int);
extern void player_audio_trigger_round_cues(void);
extern void result_score_digits_spawn(void);
extern int item_spawn_by_type(int, int, int, Vec3 *, int);
extern void camera_all_slots_apply_request(CameraRequest *);
void stage_reshuffle_player_corners(void);

void stage_load_round_corners(void)
{
    int i;
    for (i = 0; i < 4; i++)
        stage_control.corners[i] = stage_round_corner_positions[game_state.position_set][i];
}

void stage_place_player_at_corner(int player, int corner)
{
    player_table[player].position = stage_player_start_points[corner];
}

void stage_shuffle_player_corners(void)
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
        stage_place_player_at_corner(order[i], i);
}

void stage_select_round_layout(int round)
{
    game_state.position_set = round;
    stage_control.bound_720 = stage_round_bound_720[round];
    stage_control.bound_724 = stage_round_bound_724[round];
    stage_control.spawn_index = 0;
    if (stage_control.step != 13)
        adxt_play_track_from_grid(game_state.stage, game_state.position_set);
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
    stage_control.focus = stage_round_focus_dirs[game_state.position_set];
}

void stage_reshuffle_player_corners(void)
{
    stage_shuffle_player_corners();
}

void stage_start_round_camera_turn(int duration)
{
    if (stage_area == 1)
        camera_slots_set_script_limits(0x2000, 0x1555, duration);
    else
        camera_slots_set_script_limits(0, 0x1555, duration);
}

void stage_start_quick_camera_turn(void)
{
    stage_start_round_camera_turn(10);
}

int stage_spawn_round_objects(void)
{
    int result = stage_spawn_object_list(stage_round_object_lists[stage_area].list,
                                         &stage_control.spawn_index,
                                         stage_round_object_lists[stage_area].count);
    if (result < 0)
        return -1;
    return 0;
}

void stage_round_sequence_tick(void)
{
    int i;
    CameraRequest banner;
    switch (stage_control.phase) {
    case 0:
        stage_control.phase++;
        stage_control.count_c0 = 0;
        stage_control.step = stage_control.flag_a8 = 0;
    case 1:
        stage_load_round_corners();
        switch (stage_control.step) {
        case 0:
            stage_select_round_layout(0);
            stage_control.step++;
        case 1:
            if (stage_spawn_round_objects()) {
                stage_control.step++;
                stage_reshuffle_player_corners();
                stage_item_pool_add_kind_range(0, 5);
                audio_send_indexed_command_pair(88, 0);
                stage_particle_field_spawn(0);
                stage_particle_field_spawn(1);
            }
            break;
        case 2:
            if (round_is_active_stage_three()) {
                stage_control.step++;
                stage_start_quick_camera_turn();
                audio_fade_banked_sound(88, 64, 120);
                stage_control.timer = stage_round_sequence_durations[0];
            }
            break;
        case 3:
            if (--stage_control.timer < 0)
                stage_control.step++;
            break;
        case 4:
            if (stage_control.gate_a->state == 2) {
                stage_control.step++;
                vib_players_start_pattern(31);
                stage_control.timer = stage_round_sequence_durations[1];
                stage_item_pool_remove_kind_range(0, 1);
            }
            break;
        case 5:
            if (--stage_control.timer < 0)
                stage_control.step++;
            break;
        case 6:
            if (stage_control.gate_b->state == 2) {
                stage_control.step++;
                vib_players_start_pattern(31);
                stage_item_pool_remove_kind_range(2, 3);
                stage_control.timer = stage_round_sequence_durations[2];
                audio_fade_banked_sound(88, 127, 420);
            }
            break;
        case 7:
            if (!round_is_active_stage_three())
                break;
            if (--stage_control.timer < 0) {
                stage_control.step++;
                vib_players_start_pattern(13);
                stage_control.timer = stage_round_sequence_durations[3];
                for (i = 0; i < 4; i++) {
                    if (player_table[i].health > 0.0f)
                        actor_set_action(&player_table[i], 23, 0);
                }
                adxt_ramp_preset_one_to_zero(stage_control.timer, 0);
                adxt_play_track_from_entry(2, 0);
            }
            break;
        case 8:
            if (!round_is_active_stage_three())
                break;
            if (--stage_control.timer < 0) {
                stage_item_pool_remove_kind_range(4, 5);
                stage_control.flag_620 = 1;
                stage_select_round_layout(1);
                stage_control.step = 9;
                audio_send_indexed_command_pair(66, 0);
                audio_send_indexed_command_pair(67, 0);
                game_state.phase = 0;
                audio_fade_banked_sound(88, 0, 1);
                player_audio_trigger_round_cues();
            }
            break;
        case 9:
            stage_control.step++;
            stage_control.substep = 0;
            stage_reshuffle_player_corners();
            stage_start_quick_camera_turn();
            stage_control.timer = stage_round_sequence_start_timer[0];
            stage_item_pool_clear_slots();
            stage_item_pool_add_kind_range(6, 8);
            for (i = 0; i < 4; i++)
                actor_set_action(&player_table[i], 27, 0);
            audio_send_indexed_command_pair(89, 0);
            if (!game_state.flag)
                stage_control.cue = 0;
            else
                stage_control.cue = 1;
            result_score_digits_spawn();
            game_state.phase = 2;
        case 10:
            switch (stage_control.substep) {
            case 0:
                stage_control.cue_time = stage_control.timer * (short)13;
                if (stage_control.timer == stage_round_sequence_cue_times[stage_control.cue]) {
                    item_spawn_by_type(25, 0, 0, &stage_round_cue_item_positions[stage_control.cue],
                                       -1);
                    stage_control.cue++;
                }
                for (i = 6; i <= 8; i++) {
                    stage_control.sparks[i].x = ((float)(rand() % 64) / 64.0f - 0.5f) * 1000.0f;
                    stage_control.sparks[i].z = ((float)(rand() % 64) / 64.0f - 0.5f) * 1000.0f;
                }
                if (--stage_control.timer < 0) {
                    stage_control.substep++;
                    stage_item_pool_clear_slots();
                    stage_control.timer = 120;
                    game_state.phase = 0;
                    banner = *stage_round_camera_request_presets[0];
                    banner.b7 = 3;
                    camera_all_slots_apply_request(&banner);
                }
                break;
            default:
                if (--stage_control.timer < 0) {
                    stage_control.flag_620 = 1;
                    stage_select_round_layout(2);
                    stage_control.step = 11;
                    audio_fade_banked_sound(89, 0, 1);
                    player_audio_trigger_round_cues();
                    game_state.phase = 0;
                }
                {
                    int timer = stage_control.timer;
                    if (timer < 30)
                        adxt_ramp_preset_one_to_zero(timer, 0);
                }
                break;
            }
            break;
        case 11:
            if (stage_spawn_round_objects()) {
                stage_control.step++;
                stage_reshuffle_player_corners();
                stage_start_quick_camera_turn();
                stage_control.timer = 0;
                stage_item_pool_clear_slots();
                if (game_mode == 2)
                    stage_item_pool_add_kind_range(9, 14);
                else
                    stage_item_pool_add_kind_range(9, 18);
                audio_send_indexed_command_pair(90, 0);
                audio_fade_banked_sound(90, 64, 180);
                banner = *stage_round_camera_request_presets[0];
                banner.b7 = 2;
                camera_all_slots_apply_request(&banner);
                for (i = 0; i < 4; i++) {
                    if (player_table[i].present) {
                        player_table[i].position.y += 4000.0f;
                        actor_set_action(&player_table[i], 23, 1);
                    }
                }
                game_state.phase = 2;
            }
            break;
        case 12:
            break;
        case 13:
            if (game_state.position_set == 1)
                game_state.position_set = 0;
            stage_select_round_layout(game_state.position_set);
            stage_control.step = 14;
            audio_send_indexed_command_pair(76, 0);
        case 14:
            if (stage_spawn_round_objects()) {
                stage_control.step = 15;
                stage_item_pool_clear_slots();
                stage_particle_field_spawn(0);
                stage_particle_field_spawn(1);
            }
            break;
        case 15:
            break;
        }
    }
}

void stage_round_sequence_stub(void)
{
}
