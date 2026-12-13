/* @unit 0c05b794-0c05c158 @fill 00 -extra=a=400 */
#include "ps2_main_state.h"
#include "ps2_menu.h"

typedef struct {
    char pad0[4];
    unsigned char mode[6];
    char pad10[8];
    short timer[2];
} Scene;


extern Scene scene_state;
extern GameState game_state;
extern PlayerSelectSlot player_selection_slots[];
extern MenuPad player_pad_inputs[];
extern signed char game_mode;
extern signed char data_0c5429cf;
extern unsigned int screen_clear_colors[3];
extern unsigned char requested_player_mask;
extern unsigned char active_player_mask;
extern int round_start_player_mask;
extern signed char data_0c542254;
extern unsigned char selection_saved_player_mask;

extern void object_system_reset_all(void);
extern void audio_reset_playback_state(void);
extern void screen_fade_clear(void);
extern void camera_all_slots_reset_defaults(void);
extern void audio_restore_requested_stereo_volume(void);
extern void vib_slots_clear_timers(void);
extern void selection_pick_frame_tick(void);
extern void selection_team_frame_tick(void);
extern void selection_frame_tick(void);
extern void ranking_scene_tick(void);
extern void round_intro_sequence_tick(void);
extern void stage_intro_sequence_tick(void);
extern void selection_scene_frame_tick(void);
extern void result_ending_run_collection(void);
extern void result_ending_run_records(void);
extern void vib_players_tick_timers(void);
extern void vmu_menu_reset_state_for_screen(int);
extern void vmu_menu_screen_update(void);
extern void scene_fade_start(int);
extern void round_player_clear_choices(int);
extern void difficulty_rank_reset_base(void);
extern void item_availability_table_build(int);
extern void item_table_rebuild_categories(void);
extern void result_ending_reset_totals(void);
extern void round_stage_main_dispatch(void);
extern void player_input_frame_update(void);
extern void anim_blend_active_player_poses(void);
extern void anim_compose_all_player_channels(void);
extern void object_list_update_all(int);
extern void anim_list_compose_inline_channels(int);
extern void anim_blend_object_list_poses(int);
extern void anim_list_compose_model_channels(int);
extern void collision_frame_groups_rebuild(void);
extern void collision_world_frame_update(void);
extern void anim_list_compose_moving_models(int);
extern void anim_list_compose_moving_inline(int);
extern void adxt_stop_secondary_cancel_mode_one(void);
extern void audio_stop_driver_and_clear_fades(void);
extern void adxt_play_track_from_index(int);
extern void audio_play_default_effect(int);
extern void result_red_drop_pair_spawn(void);
extern void result_slide_pair_spawn(void);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void camera_slot_set_timer(int, int);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern void round_stage_reset_players_and_state(void);

void selection_mode0_slots_reset(void);
void selection_mode1_slots_reset(void);
void selection_mode2_slots_reset(void);
void selection_mode4_slots_reset(void);
void selection_phase5_entry_dispatch(void);
void selection_phase6_objects_cleanup(void);
void selection_phase6_timer_init(void);
void selection_phase6_timer_tick(void);
void selection_scene_mark_finished(void);
void selection_phase6_subphase_dispatch(void);
void selection_disconnect_notice_update(void);
int selection_any_disconnected_pad_flagged(void);
int selection_single_disconnected_pad_match(void);
void selection_pad_disconnect_check(void);

void selection_scene_init_state(void)
{
    scene_state.mode[0]++;
    screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0;
    object_system_reset_all();
    audio_reset_playback_state();
    screen_fade_clear();
    game_state.difficulty = 0;
    game_state.full_bonus = 0;
    game_state.f5d = 0;
    game_state.last_option = 0;
    game_state.changed = 0;
    camera_all_slots_reset_defaults();
    audio_restore_requested_stereo_volume();
    vib_slots_clear_timers();
}

void selection_scene_set_subphase(int a)
{
    scene_state.mode[1] = a;
    scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = scene_state.mode[5] = 0;
    game_state.armed[1] = game_state.armed[2] = game_state.armed[3] = game_state.armed[4] =
        game_state.armed[5] = game_state.armed[6] = game_state.armed[7] = game_state.armed[8] =
            game_state.armed[9] = 0;
}

void selection_mode0_phase_dispatch(void)
{
    if (scene_state.mode[1] > 0)
        selection_pad_disconnect_check();
    switch (scene_state.mode[1]) {
    case 0:
        selection_mode0_slots_reset();
        break;
    case 1:
        selection_pick_frame_tick();
        break;
    case 2:
        selection_team_frame_tick();
        break;
    case 3:
        selection_frame_tick();
        break;
    case 4:
        ranking_scene_tick();
        break;
    case 5:
        selection_phase5_entry_dispatch();
        break;
    case 6:
        selection_phase6_subphase_dispatch();
        break;
    case 7:
        round_intro_sequence_tick();
        break;
    case 8:
        stage_intro_sequence_tick();
        break;
    case 9:
        selection_disconnect_notice_update();
        break;
    }
}

void selection_mode1_phase_dispatch(void)
{
    switch (scene_state.mode[1]) {
    case 0:
        selection_mode1_slots_reset();
        break;
    case 1:
        selection_scene_frame_tick();
        break;
    case 5:
        selection_phase5_entry_dispatch();
        break;
    }
}

void selection_mode2_phase_dispatch(void)
{
    switch (scene_state.mode[1]) {
    case 0:
        selection_mode2_slots_reset();
        break;
    case 1:
        selection_pick_frame_tick();
        break;
    case 2:
        selection_team_frame_tick();
        break;
    case 3:
        selection_frame_tick();
        break;
    case 4:
        ranking_scene_tick();
        break;
    case 5:
        selection_phase5_entry_dispatch();
        break;
    case 6:
        selection_phase6_subphase_dispatch();
        break;
    case 7:
        round_intro_sequence_tick();
        break;
    case 8:
        stage_intro_sequence_tick();
        break;
    case 9:
        selection_disconnect_notice_update();
        break;
    case 10:
        result_ending_run_collection();
        break;
    case 11:
        result_ending_run_records();
        break;
    }
}

void selection_mode4_phase_dispatch(void)
{
    if (scene_state.mode[1] > 0)
        selection_pad_disconnect_check();
    switch (scene_state.mode[1]) {
    case 0:
        selection_mode4_slots_reset();
        break;
    case 1:
        selection_pick_frame_tick();
        break;
    case 2:
        selection_team_frame_tick();
        break;
    case 3:
        selection_frame_tick();
        break;
    case 4:
        ranking_scene_tick();
        break;
    case 5:
        selection_phase5_entry_dispatch();
        break;
    case 6:
        selection_phase6_subphase_dispatch();
        break;
    case 7:
        round_intro_sequence_tick();
        break;
    case 8:
        stage_intro_sequence_tick();
        break;
    case 9:
        selection_disconnect_notice_update();
        break;
    }
}

void selection_active_mode_dispatch(void)
{
    switch (game_mode) {
    case 0:
        selection_mode0_phase_dispatch();
        break;
    case 1:
        selection_mode1_phase_dispatch();
        break;
    case 2:
        selection_mode2_phase_dispatch();
        break;
    case 4:
        selection_mode4_phase_dispatch();
        break;
    }
    vib_players_tick_timers();
}

void selection_exit_transition_update(void)
{
    switch (scene_state.mode[1]) {
    case 0:
        if ((game_mode == 0 || game_mode == 4 || game_mode == 2) && game_state.changed) {
            scene_state.mode[1]++;
            vmu_menu_reset_state_for_screen(2);
        } else {
            scene_state.mode[1] = 99;
        }
    case 1:
        vmu_menu_screen_update();
        break;
    default:
        scene_fade_start(1);
        break;
    }
}

void selection_scene_main_tick(void)
{
    switch (scene_state.mode[0]) {
    case 0:
        selection_scene_init_state();
    case 1:
        selection_active_mode_dispatch();
        break;
    default:
        selection_exit_transition_update();
        break;
    }
}

void selection_mode0_slots_reset(void)
{
    int i;
    scene_state.mode[1] = 1;
    scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
    for (i = 0; i < 4; i++) {
        player_selection_slots[i].pending[0] = 0;
        player_selection_slots[i].pending[1] = 0;
        player_selection_slots[i].pending[2] = 0;
        player_selection_slots[i].pending[3] = 0;
        player_selection_slots[i].score = player_selection_slots[i].request = 0;
        round_player_clear_choices(i);
    }
    game_state.flag = 0;
    game_state.changed = 0;
    object_system_reset_all();
    difficulty_rank_reset_base();
    item_availability_table_build(1);
    item_table_rebuild_categories();
}

void selection_mode1_slots_reset(void)
{
    int i;
    scene_state.mode[1] = 1;
    scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
    for (i = 0; i < 4; i++) {
        player_selection_slots[i].pending[0] = 0;
        player_selection_slots[i].pending[1] = 0;
        player_selection_slots[i].pending[2] = 0;
        player_selection_slots[i].pending[3] = 0;
        player_selection_slots[i].score = 0;
        round_player_clear_choices(i);
    }
    game_state.flag = 0;
    game_state.changed = 0;
    object_system_reset_all();
    difficulty_rank_reset_base();
    item_availability_table_build(1);
    item_table_rebuild_categories();
}

void selection_mode2_slots_reset(void)
{
    int i;
    scene_state.mode[1] = 1;
    scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
    for (i = 0; i < 4; i++) {
        player_selection_slots[i].pending[0] = 0;
        player_selection_slots[i].pending[1] = 0;
        player_selection_slots[i].pending[2] = 0;
        player_selection_slots[i].pending[3] = 0;
        player_selection_slots[i].score = player_selection_slots[i].request = 0;
        round_player_clear_choices(i);
    }
    game_state.flag = 0;
    game_state.changed = 0;
    object_system_reset_all();
    difficulty_rank_reset_base();
    item_availability_table_build(1);
    result_ending_reset_totals();
    item_table_rebuild_categories();
}

void selection_mode4_slots_reset(void)
{
    int i;
    scene_state.mode[1] = 1;
    scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
    for (i = 0; i < 4; i++) {
        player_selection_slots[i].pending[0] = 0;
        player_selection_slots[i].pending[1] = 0;
        player_selection_slots[i].pending[2] = 0;
        player_selection_slots[i].pending[3] = 0;
        player_selection_slots[i].score = player_selection_slots[i].request = 0;
        round_player_clear_choices(i);
    }
    game_state.flag = 1;
    game_state.join_mask = 3;
    object_system_reset_all();
    difficulty_rank_reset_base();
    item_availability_table_build(1);
    item_table_rebuild_categories();
}

void selection_phase5_entry_dispatch(void)
{
    switch (scene_state.mode[2]) {
    case 0:
        scene_state.mode[2]++;
        scene_state.mode[3] = 0;
        game_state.armed[0] = 0;
    default:
        round_stage_main_dispatch();
        break;
    }
}

void selection_phase6_objects_cleanup(void)
{
    player_input_frame_update();
    anim_blend_active_player_poses();
    anim_compose_all_player_channels();
    object_list_update_all(9);
    anim_list_compose_inline_channels(9);
    object_list_update_all(2);
    anim_blend_object_list_poses(2);
    anim_list_compose_model_channels(2);
    object_list_update_all(1);
    anim_list_compose_inline_channels(1);
    collision_frame_groups_rebuild();
    collision_world_frame_update();
    anim_compose_all_player_channels();
    anim_list_compose_moving_models(2);
    anim_list_compose_moving_inline(1);
    anim_list_compose_moving_inline(9);
    object_list_update_all(5);
    anim_list_compose_inline_channels(5);
    object_list_update_all(6);
    anim_list_compose_inline_channels(6);
    object_list_update_all(8);
    anim_list_compose_inline_channels(8);
}

void selection_phase6_timer_init(void)
{
    scene_state.mode[2]++;
    scene_state.timer[0] = 300;
    screen_fade_clear();
    adxt_stop_secondary_cancel_mode_one();
    audio_stop_driver_and_clear_fades();
    adxt_play_track_from_index(4);
    audio_play_default_effect(139);
    result_red_drop_pair_spawn();
}

void selection_phase6_timer_tick(void)
{
    if (scene_state.timer[0])
        scene_state.timer[0] -= 1;
    if (game_mode == 0 || game_mode == 4) {
        if (scene_state.timer[0] <= 0 && player_selection_slots[0].active <= 1 &&
            player_selection_slots[1].active <= 1 && player_selection_slots[2].active <= 1 &&
            player_selection_slots[3].active <= 1) {
            scene_state.mode[2]++;
        }
    } else {
        if (scene_state.timer[0] <= 0) {
            scene_state.mode[2]++;
        }
    }
    selection_phase6_objects_cleanup();
}

void selection_scene_mark_finished(void)
{
    scene_state.mode[0] = 99;
    scene_state.mode[1] = 0;
}

void selection_phase6_subphase_dispatch(void)
{
    switch (scene_state.mode[2]) {
    case 0:
        selection_phase6_timer_init();
        break;
    case 1:
        selection_phase6_timer_tick();
        break;
    default:
        selection_scene_mark_finished();
        break;
    }
}

int selection_is_disconnect_phase(void)
{
    if (scene_state.mode[1] == 9)
        return 1;
    return 0;
}

void selection_disconnect_notice_update(void)
{
    switch (scene_state.mode[2]) {
    case 0:
        scene_state.mode[2]++;
        scene_state.timer[0] = 120;
        result_slide_pair_spawn();
        audio_reset_playback_state();
        adxt_ramp_preset_zero_to_one(1, 0);
        adxt_play_track_from_index(2);
        audio_play_default_effect(140);
        camera_slot_set_timer(0, -1);
        camera_slot_set_timer(1, -1);
        camera_slot_set_timer(2, -1);
        camera_slot_set_timer(3, -1);
        camera_all_slots_start_shake(99, 10, 256, 1, 0);
    case 1:
        if (--scene_state.timer[0] == 0)
            scene_state.mode[2]++;
        object_list_update_all(8);
        anim_list_compose_model_channels(8);
        break;
    default:
        scene_state.mode[1] = 1;
        scene_state.mode[2] = 0;
        scene_state.mode[3] = scene_state.mode[4] = 0;
        break;
    }
}

int selection_any_disconnected_pad_flagged(void)
{
    int i;
    int res = 0;
    for (i = 0; i < 4; i++) {
        if (requested_player_mask & (1 << i)) {
            if (player_pad_inputs[i].held0 & 8)
                res = 1;
        }
    }
    return res;
}

int selection_single_disconnected_pad_match(void)
{
    int i, cnt;
    cnt = 0;
    for (i = 0; i < 4; i++) {
        if (requested_player_mask & (1 << i))
            cnt++;
    }
    if (cnt > 1)
        return 0;
    return (requested_player_mask == round_start_player_mask) ? 1 : 0;
}

void selection_pad_disconnect_check(void)
{
    if (!requested_player_mask)
        return;
    if (data_0c542254)
        return;
    if (scene_state.mode[1] == 9)
        return;
    if (active_player_mask != 0) {
        if (scene_state.mode[1] != 1) {
            selection_saved_player_mask = requested_player_mask;
            scene_state.mode[1] = 9;
            scene_state.mode[2] = 0;
        }
    } else if ((game_mode == 0 || game_mode == 4) &&
               (data_0c5429cf != 0 || selection_any_disconnected_pad_flagged() != 0) &&
               scene_state.mode[1] == 5 && game_state.armed[1] == 7 &&
               selection_single_disconnected_pad_match() != 0) {
        round_stage_reset_players_and_state();
    } else if (scene_state.mode[1] != 1) {
        selection_saved_player_mask = requested_player_mask;
        scene_state.mode[1] = 1;
        scene_state.mode[2] = 0;
    }
}
