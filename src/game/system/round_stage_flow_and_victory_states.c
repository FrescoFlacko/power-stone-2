/* @unit 0c03fd58-0c043498 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage.h"
/* unified declarations */
extern int camera_slot_set_timer();
extern int audio_play_default_effect(int);
extern int math_atan2_angle16(float, float);
extern int result_spawn_panel_banner_pairs();
extern int round_ffa_win_check();
extern int round_mode_is_seven();
extern int round_ordinary_team_win_check();
extern int round_team_win_check();
extern void round_active_battle_tick();
extern void round_finish_enter();
extern void round_finish_dispatch();
extern void round_victory_phase_dispatch();
extern void round_stage_select_dispatch();
extern void round_gameover_dispatch();
extern void round_fadeout_exit_scene_tick();
extern void round_pause_menu_open();
extern void round_abort_dispatch();
extern void round_enter_scene_six();
extern void camera_all_slots_apply_request();
extern void camera_all_slots_reset_defaults();
extern void camera_apply_command_variant();
extern void screen_fade_in_start();
extern void collision_frame_groups_rebuild();
extern void collision_world_frame_update();
extern void boss_actor_enter_action_mode();
extern void player_hud_marker_spawn();
extern void hud_spawn_match_overlays();
extern void effect_screen_banner_zoom_spawn();
extern void vector3_add_in_place();
extern void actor_hit_ko_self_by_index();
extern void actor_set_action();
extern void adxt_play_track_from_entry();
extern void adxt_play_track_from_index();
extern void adxt_ramp_preset_one_to_two();
extern void adxt_ramp_preset_one_to_zero();
extern void adxt_ramp_preset_two_to_zero();
extern void adxt_stop_active_stream();
extern void adxt_stop_entry_channel();
extern void anim_blend_active_player_poses();
extern void anim_blend_object_list_poses();
extern void anim_compose_all_player_channels();
extern void anim_compose_scene_root_channels();
extern void anim_list_compose_inline_channels();
extern void anim_list_compose_model_channels();
extern void anim_list_compose_moving_inline();
extern void anim_list_compose_moving_models();
extern void audio_fade_banked_sound(int, int, int);
extern void audio_play_flat_effect();
extern void audio_reset_playback_state();
extern void camera_broadcast_pullback_preset();
extern void collision_scan_attack_entry();
extern void difficulty_rank_step_plus_four();
extern void item_apply_saved_loadouts();
extern void item_round_setup();
extern void item_round_tick();
extern void matrix_load_extension_identity();
extern void matrix_rotate_xz_by_angle();
extern void matrix_transform_point_xyz();
extern void object_aux_buffer_clear();
extern void object_list_update_all();
extern void object_pool_init();
extern void pause_menu_begin();
extern void perf_profile_begin_sample();
extern void perf_profile_end_sample();
extern void player_enter_action_substate();
extern void player_input_frame_update();
extern void player_link_present_list();
extern void player_round_start_reset();
extern void player_spawn_all_part_construct_effects();
extern void player_voice_play();
extern void player_voice_play_all_24();
extern void result_continue_digit_spawn();
extern void result_ending_reset_new_items();
extern void result_rank_banners_spawn();
extern void result_rows_spawn();
extern void result_spawn_caption_pairs();
extern void result_stage_clear_banners_spawn();
extern void result_time_text_draw();
extern void round_clear_inactive_player_mask();
extern void round_elapsed_frames_tick();
extern void round_mask_active_players_check_empty();
extern void round_phase_advance_tick();
extern void round_phase_fighter_intro_tick();
extern void round_phase_load_and_init();
extern void round_phase_stage_intro_tick();
extern void round_records_reset();
extern void round_stage_mode_tick();
extern void score_table_increment_round_counter();
extern void sound_load_alternate_voice_banks();
extern void sound_load_primary_voice_banks();
extern void stage_camera_slots_set_stage();
extern void stage_six_slots_spawn_all();
extern void stage_spawn_descending_models();
extern void collision_stage_cache_build_thunk();
extern void ui_slide_banner_set_spawn();
/* ==== section 1: round_stage_flow_and_setup.c ==== */
#define Fighter s1_Fighter
#define GameMode s1_GameMode
#define PadState s1_PadState
#define Player s1_Player
#define PlayerEntry s1_PlayerEntry
#define Round s1_Round
#define SessionState s1_SessionState
#define Slot s1_Slot
#define StageState s1_StageState
#define StageView s1_StageView
#define Vec s1_Vec
typedef Vec3 Vec;

typedef struct StageView {
    unsigned char kind;
    char pad1[3];
    Vec from;
    Vec to;
    float depth;
    float width;
    float side;
    int angle;
} StageView;

typedef struct {
    char pad0[76];
    signed char f4c;
    char pad4d;
    signed char f4e;
    char pad4f[86 - 79];
    signed char rank;
    char pad57;
    short f58;
    char pad5a[124 - 90];
    int state;
    signed char source;
    signed char choice;
    signed char f82;
    signed char flags;
    signed char choices[5];
    char pad89[152 - 137];
} PlayerEntry;

typedef struct Round {
    signed char init;
    signed char stage_id;
    signed char sub;
    signed char f3;
    signed char f4;
    signed char f5;
    signed char f6;
    signed char f7;
    signed char f8;
    signed char f9;
    char pad0a[6];
    int timer[2];
    int count;
    char pad1c[48 - 28];
    int f30;
    char pad34[4];
    short timer2[2];
    char pad3c;
    signed char f3d;
    signed char f3e;
    signed char stage;
    char pad40;
    signed char winner_mask[1];
    signed char f42;
    signed char f43;
    signed char view;
    char pad45[0x5a - 0x45];
    signed char f5a[2];
    signed char f5c;
    char pad5d[101 - 93];
    signed char f65;
    signed char mode;
    char pad67;
    int frame_count;
    signed char f6c;
    char pad6d[0x128 - 0x6d];
    signed char f128;
    char pad129;
    short f12a;
    char pad12c[0x134 - 0x12c];
    signed char f134;
    char pad135[0x144 - 0x135];
    signed char f144[8];
    char pad14c[0x151 - 0x14c];
    signed char f151;
    char pad152[0x166 - 0x152];
    signed char option;
    signed char f167;
    signed char f168;
    signed char flag169;
    char pad16a;
    signed char f16b;
    char pad16c[2];
    signed char f16e;
    char pad16f[0x17f - 0x16f];
    signed char f17f;
    signed char f180;
    char pad181;
    short f182;
} StageState;

typedef struct {
    unsigned short buttons;
    char pad2[38];
} PadState;

extern unsigned char scene_state_mode1[];
typedef struct {
    signed char mode;
} GameMode;
extern GameMode game_mode;
extern PlayerEntry player_selection_slots[4];
extern int round_saved_player_mask;
extern unsigned char active_player_mask;
extern StageState game_state;

extern StageView stage_camera_view_presets[][3];
extern StageView stage_camera_presets[][2];
extern signed char current_stage;
extern PadState result_pad_states[];


int round_stage_compute_view_point(int view, Vec *out)
{
    StageView *s = &stage_camera_view_presets[game_state.stage][game_state.view];
    int angle;
    Vec delta;
    Vec d;

    if (s->kind) {
        d.x = s->to.x - s->from.x;
        d.z = s->to.z - s->from.z;
        if (d.z == 0.0f)
            d.z = 0.000001f;
        angle = math_atan2_angle16(d.x, d.z);
    } else {
        angle = s->angle;
    }
    switch (view) {
    case 0:
        delta.x = 0.0f;
        delta.y = 0.0f;
        delta.z = -s->depth;
        break;
    case 1:
        delta.x = -s->side;
        delta.y = 0.0f;
        delta.z = -s->depth;
        break;
    case 2:
        delta.x = s->side;
        delta.y = 0.0f;
        delta.z = -s->depth;
        break;
    case 3:
        delta.x = 0.0f;
        delta.y = 0.0f;
        delta.z = 0.0f;
        break;
    case 4:
        delta.x = -(s->width * 1.2f);
        delta.y = 0.0f;
        delta.z = 0.0f;
        break;
    case 5:
        delta.x = s->width * 1.2f;
        delta.y = 0.0f;
        delta.z = 0.0f;
        break;
    case 6:
        delta.x = 0.0f;
        delta.y = 0.0f;
        delta.z = 0.0f;
        break;
    case 7:
        delta.x = -(s->width * 1.3f);
        delta.y = 0.0f;
        delta.z = 40.0f;
        break;
    case 8:
        delta.x = s->width * 1.3f;
        delta.y = 0.0f;
        delta.z = 40.0f;
        break;
    case 9:
        delta.x = -(s->width * 1.4f);
        delta.y = 0.0f;
        delta.z = 40.0f;
        break;
    case 10:
        delta.x = -(s->width * 1.2f);
        delta.y = 0.0f;
        delta.z = 0.0f;
        break;
    case 11:
        delta.x = s->width * 1.2f;
        delta.y = 0.0f;
        delta.z = 0.0f;
        break;
    case 12:
        delta.x = s->width * 1.4f;
        delta.y = 0.0f;
        delta.z = 40.0f;
        break;
    case 50:
        delta.x = 0.0f;
        delta.y = 0.0f;
        delta.z = -100.0f;
        break;
    }
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(angle);
    matrix_transform_point_xyz(&delta, out);
    vector3_add_in_place(out, &s->from);
    return angle;
}

int round_stage_compute_spawn_point(int side, Vec *out)
{
    StageView *s;
    int angle;
    Vec v;

    switch (side) {
    case 0:
        s = &stage_camera_presets[current_stage][0];
        angle = s->angle;
        v.x = -s->depth;
        v.y = 0.0f;
        v.z = 0.0f;
        break;
    case 1:
        s = &stage_camera_presets[current_stage][0];
        angle = s->angle;
        v.x = s->depth;
        v.y = 0.0f;
        v.z = 0.0f;
        break;
    case 2:
        s = &stage_camera_presets[current_stage][1];
        angle = s->angle;
        v.x = -s->depth;
        v.y = 0.0f;
        v.z = 0.0f;
        break;
    case 3:
        s = &stage_camera_presets[current_stage][1];
        angle = s->angle;
        v.x = s->depth;
        v.y = 0.0f;
        v.z = 0.0f;
        break;
    }
    matrix_load_extension_identity();
    matrix_rotate_xz_by_angle(angle);
    matrix_transform_point_xyz(&v, out);
    vector3_add_in_place(out, &s->from);
    return angle;
}

int round_active_player_skip_pressed(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if ((active_player_mask & (1 << i)) && (result_pad_states[i].buttons & 64))
            return 1;
    }
    return 0;
}

int round_remaining_player_skip_pressed(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if ((round_saved_player_mask & (1 << i)) && (result_pad_states[i].buttons & 64))
            return 1;
    }
    return 0;
}

void round_stage_main_dispatch(void)
{
    StageState *m = &game_state;
    StageState *p = &game_state;
    switch (p->init) {
    case 0:
        p->init++;
        {
            unsigned int a = (unsigned int)m;
            StageState *q = (StageState *)a;
            q->stage_id = q->sub = q->f3 = q->f4 = q->f5 = q->f6 = q->f7 = q->f8 = q->f9 = 0;
        }
        break;
    }
    switch (m->stage_id) {
    case 0:
        round_phase_load_and_init();
        break;
    case 1:
        round_phase_stage_intro_tick();
        break;
    case 2:
        round_phase_fighter_intro_tick();
        break;
    case 3:
        round_active_battle_tick();
        break;
    case 4:
        round_finish_dispatch();
        break;
    case 5:
        round_victory_phase_dispatch();
        break;
    case 6:
        round_stage_select_dispatch();
        break;
    case 7:
        round_gameover_dispatch();
        break;
    case 8:
        round_pause_menu_open();
        break;
    case 9:
        round_abort_dispatch();
        break;
    case 10:
        round_fadeout_exit_scene_tick();
        break;
    default:
        round_enter_scene_six();
        break;
    }
    round_clear_inactive_player_mask();
    if (m->stage_id)
        round_stage_mode_tick();
}


void round_clear_inactive_player_mask(void)
{
    int i;
    if (scene_state_mode1[0] == 2 && (game_mode.mode == 0 || game_mode.mode == 4)) {
        for (i = 0; i < 4; i++) {
            if ((player_selection_slots[i].state < 2 || player_selection_slots[i].state > 3) &&
                ((active_player_mask & (1 << i)) == 0)) {
                round_saved_player_mask &= ~(1 << i);
            }
        }
    }
}
void round_stage_mode_tick(void)
{
    switch (game_state.mode) {
    case 0:
        game_state.frame_count++;
        perf_profile_begin_sample(4);
        player_input_frame_update();
        perf_profile_end_sample();
        anim_blend_active_player_poses();
        anim_compose_all_player_channels();
        perf_profile_begin_sample(2);
        item_round_tick();
        object_list_update_all(9);
        anim_list_compose_inline_channels(9);
        object_list_update_all(2);
        anim_blend_object_list_poses(2);
        anim_list_compose_model_channels(2);
        object_list_update_all(1);
        anim_list_compose_inline_channels(1);
        perf_profile_end_sample();
        perf_profile_begin_sample(5);
        collision_frame_groups_rebuild();
        perf_profile_end_sample();
        if (game_state.stage_id == 3 || game_state.stage_id == 6) {
            collision_scan_attack_entry();
        }
        collision_world_frame_update();
        perf_profile_begin_sample(2);
        anim_compose_all_player_channels();
        anim_list_compose_moving_models(2);
        anim_list_compose_moving_inline(1);
        anim_list_compose_moving_inline(9);
        perf_profile_end_sample();
        perf_profile_begin_sample(6);
        object_list_update_all(5);
        anim_list_compose_inline_channels(5);
        perf_profile_end_sample();
        object_list_update_all(6);
        anim_list_compose_inline_channels(6);
        perf_profile_begin_sample(5);
        object_list_update_all(8);
        perf_profile_end_sample();
        perf_profile_begin_sample(2);
        anim_list_compose_inline_channels(8);
        perf_profile_end_sample();
        object_list_update_all(7);
        anim_list_compose_inline_channels(7);
        break;
    case 1:
        object_list_update_all(6);
        anim_list_compose_inline_channels(6);
        object_list_update_all(8);
        anim_list_compose_inline_channels(8);
        object_list_update_all(7);
        anim_list_compose_inline_channels(7);
        break;
    case 2:
        game_state.frame_count++;
        player_input_frame_update();
        object_list_update_all(6);
        collision_world_frame_update();
        anim_blend_active_player_poses();
        anim_blend_object_list_poses(6);
        anim_compose_all_player_channels();
        anim_compose_scene_root_channels();
        anim_list_compose_model_channels(2);
        anim_list_compose_model_channels(1);
        anim_list_compose_model_channels(9);
        anim_list_compose_model_channels(5);
        anim_list_compose_model_channels(6);
        if (game_state.stage_id == 3 || game_state.stage_id == 6) {
            collision_scan_attack_entry();
        }
        break;
    }
}
/* Full per-player record (same storage as Player above). */
typedef struct Fighter {
    char pad0[2];
    signed char character;
    char pad3[40 - 3];
    Vec pos;
    char pad34[4];
    int angle;
    char pad3c[0xa8 - 0x3c];
    signed char fa8;
    char pada9[0x160 - 0xa9];
    float hp;
    char pad164[0x17c - 0x164];
    float f17c;
    char pad180[0x3714 - 0x180];
    signed char present;
    char pad3715[0x3720 - 0x3715];
    signed char f3720;
    char pad3721[0x3756 - 0x3721];
    signed char f3756;
    char pad3757[0x3938 - 0x3757];
} Fighter;
typedef Fighter Player;
typedef StageState Round;
extern Player player_table[4];

void round_stage_characters_load(void)
{
    object_aux_buffer_clear();
    object_pool_init();
    audio_reset_playback_state();
    if (!game_state.flag169 && game_state.option == 2)
        sound_load_alternate_voice_banks(game_state.stage,
                                         !player_table[0].present ? -1 : player_table[0].character,
                                         !player_table[1].present ? -1 : player_table[1].character,
                                         !player_table[2].present ? -1 : player_table[2].character,
                                         !player_table[3].present ? -1 : player_table[3].character);
    else
        sound_load_primary_voice_banks(game_state.stage,
                                       !player_table[0].present ? -1 : player_table[0].character,
                                       !player_table[1].present ? -1 : player_table[1].character,
                                       !player_table[2].present ? -1 : player_table[2].character,
                                       !player_table[3].present ? -1 : player_table[3].character);
}

void round_players_setup(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (player_table[i].present)
            player_round_start_reset(i);
    }
    item_round_setup(current_stage);
    camera_all_slots_reset_defaults();
    collision_stage_cache_build_thunk();
}


typedef struct Slot {
    char pad0[24];
    short f18;
    short f1a;
    short f1c;
    char pad1e[2];
    unsigned int score;
    unsigned int total;
    char pad28[70 - 40];
    signed char f46;
    char pad47[78 - 71];
    signed char f4e;
    signed char f4f;
    signed char f50[5];
    char pad55[152 - 85];
} Slot;

typedef struct {
    char pad0[12];
    signed char mode;
} SessionState;

#define fighters player_table
#define slots ((Slot *)player_selection_slots)
extern int round_reset_player_mask;
extern int round_start_player_mask;
extern SessionState game_settings;
extern int round_stage_timer_frames[];
extern signed char net_entry_kind;


void round_stage_state_reset(void)
{
    int i;
    int mode;

    game_state.f12a = game_state.mode = game_state.f128 = 0;
    round_records_reset();
    game_state.f43 = 0;
    game_state.winner_mask[0] = 0;
    game_state.f42 = 0;
    game_state.f65 = 0;
    game_state.f3d = 0;
    game_state.view = 0;
    game_state.f180 = 0;
    for (i = 0; i < 8; i++)
        game_state.f144[i] = 0;
    game_state.timer2[0] = round_stage_timer_frames[game_state.stage];
    game_state.timer2[1] = 60;
    game_state.f182 = 0;
    game_state.f30 = 0;
    round_reset_player_mask = 0;
    for (i = 0; i < 4; i++) {
        Slot *s = &slots[i];
        s->f4f = 0;
        s->f50[0] = s->f50[1] = s->f50[2] = s->f50[3] = s->f50[4] = 0;
        s->f1c = s->f1a = s->f18 = 0;
        s->f4e = s->f46 = 0;
        if (fighters[i].present) {
            round_reset_player_mask |= 1 << i;
            fighters[i].fa8 = 1;
        }
    }
    round_start_player_mask = round_saved_player_mask = active_player_mask;
    if (game_settings.mode == 2)
        result_ending_reset_new_items();
    item_apply_saved_loadouts();
    mode = game_settings.mode;
    if (mode == 0 || mode == 4) {
        for (i = 0; i < 4; i++) {
            if (active_player_mask & (1 << i)) {
                Slot *s = &slots[i];
                s->score = s->total - s->total % 100 + s->score % 100;
            }
        }
    }
    if (scene_state_mode1[0] == 2) {
        switch (game_settings.mode) {
        case 0:
            pause_menu_begin(0);
            break;
        case 1:
            pause_menu_begin(1);
            break;
        case 2:
            pause_menu_begin(3);
            break;
        case 4:
            pause_menu_begin(3);
            break;
        }
    }
}

void round_phase_load_and_init(void)
{
    game_state.stage_id++;
    game_state.sub = 0;
    round_stage_characters_load();
    round_players_setup();
    round_stage_state_reset();
}

void round_place_fighters_standard(void)
{
    int count = 0;
    int pos;
    int i;

    for (i = 0; i < 4; i++)
        if (fighters[i].present)
            count++;
    if (count <= 2) {
        pos = 0;
        for (i = 0; i < 4; i++)
            if (fighters[i].present) {
                fighters[i].angle = round_stage_compute_spawn_point(pos, &fighters[i].pos);
                pos += 2;
            }
    } else if (round_mode_is_seven() && !net_entry_kind) {
        fighters[0].angle = round_stage_compute_spawn_point(0, &fighters[0].pos);
        fighters[1].angle = round_stage_compute_spawn_point(2, &fighters[1].pos);
        fighters[2].angle = round_stage_compute_spawn_point(1, &fighters[2].pos);
        fighters[3].angle = round_stage_compute_spawn_point(3, &fighters[3].pos);
    } else {
        for (i = 0; i < 4; i++)
            fighters[i].angle = round_stage_compute_spawn_point(i, &fighters[i].pos);
    }
}


void round_place_fighters_option_mode(void)
{
    int pos = 0;
    int i;
    register Fighter *p;

    for (i = 0; i < 4; i++) {
        p = &fighters[i];
        if (p->present) {
            if (p->character == 12) {
                p->angle = 0;
                p->pos.x = p->pos.y = p->pos.z = 0.0f;
                player_enter_action_substate(p, 19, 0);
                player_voice_play(p, 16);
            } else if (fighters[i].character == 13) {
                fighters[i].angle = 0;
                fighters[i].pos.x = fighters[i].pos.y = fighters[i].pos.z = 0.0f;
            } else {
                fighters[i].angle = round_stage_compute_spawn_point(pos, &fighters[i].pos);
                pos++;
            }
        }
    }
}

extern int round_option_intro_frames[];
extern int round_stage_intro_frames[];
extern int stage_intro_tracks[];

void round_phase_stage_intro_tick(void)
{
    int i;

    switch (game_state.sub) {
    case 0:
        game_state.sub++;
        game_state.timer[1] = 30;
        game_state.f5c = 0, screen_fade_in_start(-1, 0, 2);
        if (game_state.option) {
            camera_apply_command_variant(5, game_state.option + 9);
            game_state.timer[0] = round_option_intro_frames[game_state.option];
            round_place_fighters_option_mode();
        } else {
            camera_apply_command_variant(5, game_state.stage);
            game_state.timer[0] = round_stage_intro_frames[game_state.stage];
            round_place_fighters_standard();
        }
        for (i = 0; i < 4; i++) {
            fighters[i].pos.y -= 10.0f;
            fighters[i].f17c = 1.0f;
            continue;
        }
    case 1:
        if (game_settings.pad0[0] == 0) {
            if (game_state.timer[1] != 0) {
                if (--game_state.timer[1] <= 0) {
                    if (game_state.stage <= 6)
                        adxt_play_track_from_entry(stage_intro_tracks[game_state.stage], 0);
                }
            }
            if (round_active_player_skip_pressed()) {
                game_state.timer[0] = 1;
                if (game_state.stage <= 6)
                    adxt_stop_entry_channel(stage_intro_tracks[game_state.stage]);
            }
        } else {
            if (game_state.timer[1] != 0) {
                if (--game_state.timer[1] <= 0) {
                    if (game_state.stage <= 6) {
                        if (!(game_state.stage == 5 && game_mode.mode == 1))
                            adxt_play_track_from_entry(stage_intro_tracks[game_state.stage], 0);
                    }
                }
            }
            if (round_active_player_skip_pressed()) {
                game_state.timer[0] = 1;
                if (game_state.stage <= 6) {
                    if (!(game_state.stage == 5 && game_mode.mode == 1))
                        adxt_stop_entry_channel(stage_intro_tracks[game_state.stage]);
                }
            }
        }
        if (--game_state.timer[0] <= 0)
            game_state.sub++;
        break;
    default:
        game_state.stage_id++;
        game_state.sub = 0;
        break;
    }
}

extern signed char round_intro_action_variants[][4];
extern signed char round_intro_option2_action_variants[][4];
extern void (*stage_fighter_intro_handlers[])(int);

#define PICK(k)                                                                                   \
    game_state.timer[1] = k;                                                                      \
    if (fighters[game_state.timer[1]].present && fighters[game_state.timer[1]].character != 12 && \
        fighters[game_state.timer[1]].character != 13) {                                          \
        stage_camera_slots_set_stage(game_state.timer[1]);                                        \
        if (game_state.option == 2)                                                               \
            actor_set_action(                                                                     \
                &fighters[game_state.timer[1]], 19,                                               \
                round_intro_option2_action_variants[fighters[game_state.timer[1]].character]      \
                                                   [game_state.timer[1]]);                        \
        else                                                                                      \
            actor_set_action(&fighters[game_state.timer[1]], 19,                                  \
                             round_intro_action_variants[fighters[game_state.timer[1]].character] \
                                                        [game_state.timer[1]]);                   \
        player_voice_play(&fighters[game_state.timer[1]], 19);                                    \
    }

void round_phase_fighter_intro_tick(void)
{
    Fighter *p;
    int i;

    switch (game_state.sub) {
    case 0:
        game_state.sub++;
        if (game_state.option) {
            game_state.timer[0] = 0;
            game_state.timer[1] = 0;
            game_state.count = 0;
            for (i = 0; i < 4; i++) {
                if (fighters[i].present && fighters[i].character != 12 &&
                    fighters[i].character != 13)
                    game_state.timer[0] += 120;
                else
                    continue;
            }
        } else {
            game_state.timer[0] = 30;
            game_state.timer[1] = 0;
            game_state.count = 0;
            for (i = 0; i < 4; i++) {
                if (!fighters[i].present)
                    continue;
                else
                    game_state.timer[0] += 120;
            }
        }
        break;
    case 1:
        if (round_mode_is_seven() && net_entry_kind == 0) {
            switch (game_state.count) {
            case 0:
                PICK(0) break;
            case 120:
                PICK(2) break;
            case 240:
                PICK(1) break;
            case 360:
                PICK(3) break;
            default:
                break;
            }
        } else {
            switch (game_state.count) {
            case 0:
            case 120:
            case 240:
            case 360:
                if (game_state.timer[1] < 4) {
                    while (!(fighters[game_state.timer[1]].present &&
                             fighters[game_state.timer[1]].character != 12 &&
                             fighters[game_state.timer[1]].character != 13))
                        game_state.timer[1]++;
                    if (game_state.timer[1] < 4) {
                        stage_camera_slots_set_stage(game_state.timer[1]);
                        if (game_state.option == 2)
                            actor_set_action(
                                &fighters[game_state.timer[1]], 19,
                                round_intro_option2_action_variants
                                    [fighters[game_state.timer[1]].character][game_state.timer[1]]);
                        else
                            actor_set_action(
                                &fighters[game_state.timer[1]], 19,
                                round_intro_action_variants[fighters[game_state.timer[1]].character]
                                                           [game_state.timer[1]]);
                        player_voice_play(&fighters[game_state.timer[1]], 19);
                        game_state.timer[1]++;
                    }
                }
            }
        }
        game_state.count++;
        if (round_active_player_skip_pressed()) {
            game_state.timer[0] = 1;
            player_voice_play_all_24();
        }
        if (--game_state.timer[0] <= 0)
            game_state.sub++;
        break;
    case 2:
        game_state.sub++;
        game_state.timer[0] = 90;
        audio_play_default_effect(128);
        game_state.f134 = 0;
        stage_fighter_intro_handlers[game_state.stage](0);
        p = fighters;
        for (i = 0; i < 4; i++) {
            if (player_table[i].present && player_table[i].character != 12 &&
                player_table[i].character != 13)
                actor_set_action(&p[i], 0, 0);
        }
        if (scene_state_mode1[0] != 1) {
            hud_spawn_match_overlays();
            if (!game_state.f17f)
                player_hud_marker_spawn();
            if (!round_mode_is_seven() && game_mode.mode == 0)
                effect_screen_banner_zoom_spawn(game_state.option ? 1 : 0);
        }
        if (game_state.option == 1)
            player_spawn_all_part_construct_effects(&fighters[game_state.f16b]);
        break;
    case 3:
        if (--game_state.timer[0] < 0) {
            game_state.sub++;
            game_state.timer[0] = 90;
            game_state.f3d = 1;
            stage_fighter_intro_handlers[game_state.stage](10);
        }
        break;
    case 4:
        if (--game_state.timer[0] < 0) {
            game_state.sub++;
            game_state.timer[0] = 60;
            result_spawn_caption_pairs();
            audio_play_default_effect(129);
        }
        break;
    case 5:
        if (--game_state.timer[0] < 0)
            game_state.sub++;
        break;
    default:
        game_state.stage_id++;
        game_state.sub = 0;
        game_state.f3d = 2;
        break;
    }
}

extern unsigned char round_surviving_player_mask[];

void round_mask_active_players_check_empty(void)
{
    int i;
    active_player_mask &= round_surviving_player_mask[0] & 15;
    if (active_player_mask == 0) {
        for (i = 0; i < 4; i++)
            slots[i].f4e = 1;
    }
}
#undef Fighter
#undef GameMode
#undef PICK
#undef PadState
#undef Player
#undef PlayerEntry
#undef Round
#undef SessionState
#undef Slot
#undef StageState
#undef StageView
#undef Vec
#undef fighters
#undef slots
/* ==== section 2: round_timer_and_win_checks.c ==== */
#define GameSave s2_GameSave
#define Player s2_Player
#define RoundInfo s2_RoundInfo
typedef struct {
    char pad0[2];
    signed char mode_byte;
    char pad3[48 - 3];
    int frame_count;
    char pad34[4];
    short timer[2];
    char pad3c;
    signed char timer_state;
    char pad3e[65 - 62];
    unsigned char winner_mask[1];
    char pad42[0x166 - 0x42];
    signed char boss_flag;
    char pad167[0x16b - 0x167];
    signed char boss_idx;
    char pad16c[0x182 - 0x16c];
    short elapsed_frames;
} RoundInfo;

typedef struct {
    char pad0[2];
    signed char state;
    char pad3[0x160 - 3];
    float hp;
    char pad164[0x3714 - 0x164];
    signed char active;
    char pad3715[0x3719 - 0x3715];
    signed char team;
    char pad371a[0x3938 - 0x371a];
} Player;

typedef struct {
    signed char pad0;
    signed char flag1;
    char pad2[0x48 - 2];
    int mask;
    char pad4c[0x1bc - 0x4c];
    unsigned int counter;
    char pad1c0[2];
    signed char f1c2;
    signed char f1c3;
    signed char f1c4;
} GameSave;

#define game_state (*(RoundInfo *)&game_state)
#define game_mode (game_mode.mode)
extern GameSave game_save_data;
#define player_table ((Player *)player_table)
#define active_player_mask (*(unsigned char *)&active_player_mask)


int round_timer_tick(int reload_sub)
{
    int res = 0;

    if (!round_mode_is_seven() && game_mode != 2 && !game_save_data.flag1) {
        game_state.timer[1] = 60;
        game_state.timer[1] = 60;
    }
    if (game_state.timer_state == 2) {
        if (--game_state.timer[1] <= 0) {
            game_state.timer[1] = reload_sub;
            res = 1;
            if (--game_state.timer[0] < 0) {
                res = 2;
            }
        }
        score_table_increment_round_counter();
    }
    game_state.frame_count++;
    return res;
}

void round_elapsed_frames_tick(void)
{
    if (game_state.elapsed_frames < 10000) {
        game_state.elapsed_frames++;
    }
    if (game_state.elapsed_frames == 3600 || game_state.elapsed_frames == 7200) {
        difficulty_rank_step_plus_four();
    }
}

int round_ffa_win_check(void)
{
    int i;
    int count = 0;
    int mask = 0;

    for (i = 0; i < 4; i++) {
        if (player_table[i].active && player_table[i].state != 12 && player_table[i].state != 13) {
            if (player_table[i].hp > 0.0f) {
                count++;
                mask |= 1 << i;
            }
        }
    }
    if (game_state.boss_flag) {
        if (!(active_player_mask & mask)) {
            game_state.winner_mask[0] |= 1 << game_state.boss_idx;
            return 1;
        }
        if (player_table[game_state.boss_idx].hp <= 0.0f) {
            game_state.winner_mask[0] |= mask;
            return 1;
        }
    } else {
        if (game_state.timer[0] <= 0 && game_state.mode_byte == 99) {
            game_state.winner_mask[0] |= 32;
            return 1;
        }
        if (count <= 2 || !(active_player_mask & mask)) {
            game_state.winner_mask[0] |= mask;
            return 1;
        }
    }
    return 0;
}

int round_team_win_check(void)
{
    int i;
    int alive = 0;
    int count = 0;
    int teams = 0;

    for (i = 0; i < 4; i++) {
        if (player_table[i].active && player_table[i].state != 12 && player_table[i].state != 13) {
            if (player_table[i].hp > 0.0f) {
                alive |= 1 << i;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (alive & (1 << i)) {
            teams |= 1 << player_table[i].team;
        }
    }
    for (i = 0; i < 4; i++) {
        if (teams & (1 << i)) {
            count++;
        }
    }
    if (game_state.boss_flag) {
        if (!(active_player_mask & alive)) {
            game_state.winner_mask[0] |= 1 << game_state.boss_idx;
            return 1;
        }
        if (player_table[game_state.boss_idx].hp <= 0.0f) {
            game_state.winner_mask[0] |= alive;
            return 1;
        }
    } else {
        if (game_state.timer[0] <= 0 && game_state.mode_byte == 99) {
            game_state.winner_mask[0] |= 32;
            return 1;
        }
        if (count <= 1) {
            game_state.winner_mask[0] |= alive;
            return 1;
        }
    }
    return 0;
}

int round_ordinary_team_win_check(void)
{
    int i;
    unsigned char *winner;
    int alive = 0;
    int ordinary = 0;
    int count = 0;
    int teams = 0;

    for (i = 0; i < 4; i++) {
        if (player_table[i].active) {
            if (player_table[i].hp > 0.0f) {
                alive |= 1 << i;
                if (!player_table[i].pad371a[6])
                    ordinary++;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (alive & (1 << i))
            teams |= 1 << player_table[i].team;
    }
    for (i = 0; i < 4; i++) {
        if (teams & (1 << i))
            count++;
    }
    winner = game_state.winner_mask;
    if (game_state.boss_flag) {
        if (ordinary) {
            if (player_table[game_state.boss_idx].hp > 0.0f)
                goto pending;
        }
    } else {
        if (game_state.timer[0] <= 0 && game_state.mode_byte == 99) {
            *winner |= 32;
            return 1;
        }
        if (ordinary) {
            if (count <= 1)
                goto winner_found;
            goto pending;
        }
    }
winner_found:
    *winner |= alive;
    return 1;
pending:
    return 0;
}
#undef GameSave
#undef Player
#undef RoundInfo
#undef active_player_mask
#undef player_table
#undef game_state
#undef game_mode
/* ==== section 3: _s3.c ==== */
#define Entry s3_Entry
#define Fighter s3_Fighter
#define RoundState s3_RoundState
typedef struct RoundState {
    signed char init, round_no, phase, subphase, f4;
    char pad05[7];
    int timer;
    char pad10[8];
    int timer2;
    char pad1c[28];
    short clock[2];
    char pad3c;
    signed char clock_state;
    char pad3e;
    signed char stage;
    char pad40;
    signed char flags[2];
    char pad43;
    signed char view;
    char pad45[23];
    signed char f5c;
    char pad5d[9];
    signed char blink;
    char pad67[0x166 - 0x67];
    signed char option;
    char pad167[4];
    signed char boss_idx;
} RoundState;
typedef struct Fighter {
    char pad0[2];
    signed char state;
    char pad3[37];
    Vec3 position;
    int pitch, heading;
    char pad3c[0x160 - 0x3c];
    float hp;
    char pad164[0x3714 - 0x164];
    signed char active;
    signed char kind;
    char pad3716[4];
    signed char voice;
    char pad371b[0x3938 - 0x371b];
} Fighter;
typedef struct {
    char pad0[32];
    int score;
    int saved_score;
    char pad28[28];
    short wins;
    char pad46[152 - 70];
} Entry;
#define game_mode (game_mode.mode)
#define FIGHTERS ((Fighter *)player_table)
#define active_player_mask (*(unsigned char *)&active_player_mask)
#define scene_state_mode1 (*(unsigned char *)&scene_state_mode1)
#define player_selection_slots ((Entry *)player_selection_slots)

void round_active_battle_tick(void)
{
    RoundState *r;
    int won;
    int i;

    round_elapsed_frames_tick();
    if (round_mode_is_seven()) {
        won = round_ordinary_team_win_check();
    } else {
        switch (game_mode) {
        case 0:
            won = round_ffa_win_check();
            break;
        default:
            won = round_team_win_check();
            break;
        }
    }
    if (game_mode != 1) {
        for (i = 0; i < 4; i++) {
            if (FIGHTERS[i].kind == 41)
                active_player_mask &= ~(1 << i);
        }
    }
    r = (RoundState *)&game_state;
    if (won && scene_state_mode1 != 1) {
        r->round_no++;
        r->f4 = r->subphase = r->phase = 0;
        r->f5c = 1;
        r->clock_state = 0;
        round_mask_active_players_check_empty();
        for (i = 0; i < 4; i++) {
            if (r->flags[0] & (1 << i)) {
                if (FIGHTERS[i].state != 12 && FIGHTERS[i].state != 13) {
                    if (player_selection_slots[i].wins < 99)
                        player_selection_slots[i].wins++;
                }
            }
        }
        i = game_mode;
        if (i == 0 || i == 4) {
            for (i = 0; i < 4; i++) {
                if (active_player_mask & (1 << i))
                    player_selection_slots[i].saved_score = player_selection_slots[i].score;
            }
        }
        r->flags[1] = r->flags[0] & 15;
    } else {
        int *timer = &r->timer;
        switch (r->phase) {
        case 0:
            if (round_timer_tick(60) == 2) {
                r->phase++;
                result_rank_banners_spawn();
                audio_play_default_effect(137);
                result_continue_digit_spawn();
                r->clock[0] = 9;
                r->clock[1] = 90;
            }
            break;
        case 1:
            if (r->clock[0] == 0 && r->clock[1] == 30)
                adxt_ramp_preset_one_to_zero(30, 0);
            if (round_timer_tick(90) == 2) {
                if (r->option) {
                    r->phase = 99;
                } else {
                    r->phase++;
                    result_stage_clear_banners_spawn();
                    adxt_play_track_from_entry(26, 0);
                    r->blink = 1;
                    r->timer = 120;
                    stage_spawn_descending_models();
                }
            }
            break;
        case 2:
            if (--*timer <= 0) {
                r->phase++;
                r->clock[0] = 9;
                r->clock[1] = 90;
                r->blink = 0;
                result_continue_digit_spawn();
                adxt_play_track_from_entry(27, 0);
                adxt_play_track_from_index(15);
                for (i = 0; i < 4; i++)
                    actor_hit_ko_self_by_index(&player_table[i], 15);
            } else if (r->timer == 118) {
                camera_broadcast_pullback_preset();
            }
            break;
        case 3:
            i = round_timer_tick(90);
            if (i == 1)
                audio_play_flat_effect(204);
            if (i == 2) {
                audio_play_flat_effect(204);
                r->phase++;
                ui_slide_banner_set_spawn();
                stage_spawn_descending_models();
                r->blink = 1;
                r->timer = 120;
            }
            break;
        case 4:
            if (--*timer <= 0) {
                r->phase = 99;
                r->blink = 0;
                for (i = 0; i < 4; i++)
                    actor_hit_ko_self_by_index(&player_table[i], 16);
            } else {
                register int *t = &r->timer;
                if (*t == 118)
                    camera_broadcast_pullback_preset();
                else if (*t == 110)
                    audio_play_default_effect(136);
            }
            break;
        }
    }
    if (game_mode == 2)
        result_time_text_draw();
}

void round_finish_enter(void)
{
    RoundState *r = (RoundState *)&game_state;
    int *timer;
    int wait;
    r->phase++;
    r->subphase = 0;
    adxt_stop_active_stream(0);
    wait = 60;
    timer = &r->timer;
    switch (r->flags[0] & 0xf0) {
    case 0x00:
    case 0x30:
    case 0x10:
        *timer = wait;
        r->blink = 1;
        camera_slot_set_timer(0, -1);
        camera_slot_set_timer(1, -1);
        camera_slot_set_timer(2, -1);
        camera_slot_set_timer(3, -1);
        adxt_ramp_preset_one_to_two(1, 0);
        break;
    case 0x20:
    case 0x40:
        *timer = 0;
        break;
    }
}
#undef Entry
#undef FIGHTERS
#undef Fighter
#undef RoundState
#undef active_player_mask
#undef player_selection_slots
#undef scene_state_mode1
#undef game_mode
/* ==== section 4: round_state_transition.c ==== */
#define Round s4_Round
typedef struct Round {
    char pad00[2];
    signed char phase, subphase;
    char pad04[8];
    int timer;
    char pad10[49];
    unsigned char flags : 8;
    char pad42[36];
    signed char pending;
    char pad67[255];
    signed char option;
} Round;
#define game_state (*(Round *)&game_state)
void round_phase_advance_tick(void)
{
    Round *state = &game_state;
    int *timer = &state->timer;
    switch (state->subphase) {
    case 0:
        if (--*timer > 0)
            break;
        ++state->subphase;
        {
            int (*announce)(int) = audio_play_default_effect;
            switch (state->flags & 0xf0) {
            case 0:
            case 0x30:
                state->timer = 90;
                result_spawn_panel_banner_pairs();
                audio_play_flat_effect(213);
                if (state->option)
                    announce(131);
                else
                    announce(130);
                break;
            case 0x10:
                state->timer = 90;
                result_rows_spawn();
                audio_play_flat_effect(213);
                announce(132);
                break;
            case 0x20:
            case 0x40:
                state->timer = 90;
                break;
            }
        }
        break;
    default:
        if (--*timer > 0)
            break;
        ++state->phase;
        state->subphase = 0;
        state->pending = 0;
        camera_slot_set_timer(0, 0);
        camera_slot_set_timer(1, 0);
        camera_slot_set_timer(2, 0);
        camera_slot_set_timer(3, 0);
        {
            int *next_timer = &state->timer;
            switch (state->flags & 0xf0) {
            case 0x20:
            case 0x40:
                *next_timer = 0;
                break;
            default:
                *next_timer = 120;
                break;
            }
        }
    }
}
#undef Round
#undef game_state
/* ==== section 5: _s5.c ==== */
#define Entry s5_Entry
#define Fighter s5_Fighter
#define RoundState s5_RoundState
typedef struct RoundState {
    signed char init, round_no, phase, subphase, f4;
    char pad05[7];
    int timer;
    char pad10[8];
    int timer2;
    char pad1c[28];
    short clock[2];
    char pad3c;
    signed char clock_state;
    char pad3e;
    signed char stage;
    char pad40;
    signed char flags[2];
    char pad43;
    signed char view;
    char pad45[23];
    signed char f5c;
    char pad5d[9];
    signed char blink;
    char pad67[0x166 - 0x67];
    signed char option;
    char pad167[4];
    signed char boss_idx;
} RoundState;
typedef struct Fighter {
    char pad0[2];
    signed char state;
    char pad3[37];
    Vec3 position;
    int pitch, heading;
    char pad3c[0x160 - 0x3c];
    float hp;
    char pad164[0x3714 - 0x164];
    signed char active;
    signed char kind;
    char pad3716[4];
    signed char voice;
    char pad371b[0x3938 - 0x371b];
} Fighter;
typedef struct {
    char pad0[32];
    int score;
    int saved_score;
    char pad28[28];
    short wins;
    char pad46[152 - 70];
} Entry;
#define player_table ((Fighter *)player_table)
#define active_player_mask (*(unsigned char *)&active_player_mask)
#define round_surviving_player_mask (*(signed char *)&round_surviving_player_mask)
extern signed char boss_player_index;
extern signed char boss_battle_kind;
extern signed char stage_area;
#define current_stage (*(signed char *)&current_stage)
extern signed char round_victory_action_variants[][4];
extern void *round_camera_requests[];

void round_finish_flash_tick(void)
{
    RoundState *r = (RoundState *)&game_state;
    int mode;
    switch (r->subphase) {
    case 0:
        mode = r->flags[0] & 0xf0;
        if (mode != 0x20 && mode != 0x40)
            r->blink = (r->timer & 3) ? 1 : 0;
        if (--r->timer <= 0) {
            r->subphase++;
            r->blink = 0;
            r->timer = 60;
        }
        camera_slot_set_timer(0, r->blink ? -1 : 0);
        camera_slot_set_timer(1, r->blink ? -1 : 0);
        camera_slot_set_timer(2, r->blink ? -1 : 0);
        camera_slot_set_timer(3, r->blink ? -1 : 0);
        break;
    default:
        if (--r->timer <= 0) {
            r->phase++;
            r->subphase = 0;
        }
        break;
    }
}

void round_finish_fadeout_tick(void)
{
    RoundState *r = (RoundState *)&game_state;
    signed char *step = &r->subphase;
    switch (*step) {
    case 0:
        (*step)++;
        r->timer2 = 60;
        switch (r->flags[0] & 0xf0) {
        case 0x20:
        case 0x40:
            adxt_ramp_preset_one_to_zero(60, 0);
            break;
        default:
            adxt_ramp_preset_two_to_zero(60, 0);
            break;
        }
    case 1:
        if (--r->timer2 <= 0) {
            r->round_no++;
            r->phase = 0;
            r->subphase = 0;
        }
        break;
    }
}

void round_finish_dispatch(void)
{
    switch (((signed char *)&game_state)[2]) {
    case 0:
        round_finish_enter();
        break;
    case 1:
        round_phase_advance_tick();
        break;
    case 2:
        round_finish_flash_tick();
        break;
    default:
        round_finish_fadeout_tick();
        break;
    }
}

void round_victory_pose_winners(void)
{
    RoundState *r = (RoundState *)&game_state;
    Fighter *p;
    float best_hp = 0.0f;
    int best;
    int i;
    for (i = 0; i < 4; i++) {
        if (r->flags[0] & (1 << i)) {
            p = &player_table[i];
            if (!(best_hp > p->hp)) {
                best_hp = p->hp;
                best = i;
            }
            actor_set_action(p, 20, round_victory_action_variants[p->state][i]);
        }
    }
    if (player_table[best].voice)
        player_voice_play(&player_table[best], 21);
    else
        player_voice_play(&player_table[best], 18);
    camera_all_slots_apply_request(round_camera_requests[0]);
}

void round_victory_place_fighters(int count, int mask)
{
    Vec3 at;
    int angle;
    int view;
    int i;
    switch (count) {
    case 1:
        for (i = 0; i < 4; i++) {
            if (mask & (1 << i)) {
                angle = round_stage_compute_view_point(3, (void *)&at);
                player_table[i].position = at;
                player_table[i].heading = angle;
            }
        }
        break;
    case 2:
        i = 0;
        view = 4;
        for (; i < 4; i++) {
            if (mask & (1 << i)) {
                angle = round_stage_compute_view_point(view, (void *)&at);
                player_table[i].position = at;
                player_table[i].heading = angle;
                view++;
            }
        }
        break;
    case 3:
        for (i = 0, view = 6; i < 4; i++) {
            if (mask & (1 << i)) {
                angle = round_stage_compute_view_point(view, (void *)&at);
                player_table[i].position = at;
                player_table[i].heading = angle;
                view++;
            }
        }
        break;
    default:
        for (i = 0; i < 4; i++) {
            angle = round_stage_compute_view_point(i + 9, (void *)&at);
            player_table[i].position = at;
            player_table[i].heading = angle;
        }
        break;
    }
}

void round_victory_setup(void)
{
    int mask = 0;
    int count = 0;
    int i;
    int state;
    if (!(round_surviving_player_mask & 15)) {
        for (i = 0; i < 4; i++) {
            if (player_table[i].active) {
                state = player_table[i].state;
                if (state != 12 && state != 13) {
                    actor_set_action(&player_table[i], 20, 3);
                    mask |= 1 << i;
                }
                count++;
            }
        }
        round_victory_place_fighters(count, mask);
        camera_all_slots_apply_request(round_camera_requests[0]);
        return;
    }
    switch (boss_battle_kind) {
    case 0:
    default:
        round_victory_pose_winners();
        break;
    case 1:
        if (!active_player_mask) {
            player_enter_action_substate(&player_table[boss_player_index], 20, 0);
            camera_apply_command_variant(25, 9);
        } else {
            round_victory_pose_winners();
        }
        break;
    case 2:
        if (!active_player_mask) {
            if (stage_area == 0) {
                boss_actor_enter_action_mode(&player_table[boss_player_index], 20, 0);
                stage_six_slots_spawn_all(1);
                camera_apply_command_variant(25, 10);
            } else {
                boss_actor_enter_action_mode(&player_table[boss_player_index], 20, 0);
                camera_apply_command_variant(25, 11);
            }
        } else {
            round_victory_pose_winners();
        }
        break;
    }
    for (i = 0; i < 4; i++) {
    top:
        if (round_surviving_player_mask & (1 << i)) {
            count++;
            mask |= 1 << i;
        } else {
            player_table[i].active = 0;
        }
    }
    player_link_present_list();
    round_victory_place_fighters(count, mask);
}

void round_stage_fade_banked_sound(void)
{
    register void (*fade)(int, int, int) = audio_fade_banked_sound;
    switch (current_stage) {
    case 1:
        fade(88, 0, 1);
        break;
    case 2:
        fade(88, 0, 1);
        break;
    case 3:
        fade(88, 0, 1);
        break;
    }
}
#undef Entry
#undef Fighter
#undef RoundState
#undef active_player_mask
#undef player_table
#undef current_stage
#undef round_surviving_player_mask
/* ==== section 7: stage_mode_phase_init.c ==== */
#define World s7_World
#define Object s7_Object
typedef struct {
    char pad0[0x3f];
    signed char mode;
    char pad40[4];
    signed char stage;
} World;
typedef struct {
    char pad0[0x15];
    signed char phase;
    char pad16[0x720 - 0x16];
    float height, next;
} Object;
extern StageControl stage_control;
#define stage_control ((char *)&stage_control) /* this unit's view */
void stage_mode_phase_init(void)
{
    World *world;
    Object *object;
    object_pool_init();
    world = (World *)&game_state;
    object = (Object *)stage_control;
    switch (world->mode) {
    case 0:
        object->phase = 13;
        break;
    case 1:
        object->phase = 11;
        if (world->stage == 1) {
            object->next = 2500.0f;
            object->height = object->next - 1000.0f;
        }
        break;
    case 2:
        object->phase = 14;
        break;
    case 3:
        object->phase = 21;
        break;
    case 4:
        object->phase = 14;
        switch (world->stage) {
        case 0:
            object->next = 0.0f;
            break;
        case 1:
            object->next = 3500.0f;
            break;
        case 2:
            object->next = 8000.0f;
            break;
        }
        object->height = object->next - 1000.0f;
        break;
    case 5:
        object->phase = 4;
        break;
    case 6:
        object->phase = 7;
        break;
    case 7:
    case 8:
    case 9:
        object->phase = 4;
        break;
    }
}
#undef World
#undef Object
/* ==== section 6: round_result_states.c ==== */
#define Round s6_Round
#define Slot s6_Slot
#define Save s6_Save
#define Flags s6_Flags
typedef struct {
    signed char active;
    char pad1[0x3938 - 1];
} FighterTail;
typedef struct Slot {
    char pad0[2];
    signed char f2;
    char pad3[0x14 - 3];
    signed char f14;
    char pad15[0x28 - 0x15];
    s1_Vec pos;
    char pad34[0x38 - 0x34];
    int f38;
} Slot;
typedef struct Save {
    char pad0[0x48];
    int mask;
    char pad4c[0x1c2 - 0x4c];
    signed char f1c2;
    signed char f1c3;
    signed char f1c4;
} Save;
typedef struct Flags {
    char pad0[4];
    signed char f4;
    signed char f5;
    signed char f6;
    signed char f7;
    signed char f8;
    char pad9[0x2a5 - 9];
    signed char f2a5;
} Flags;
#define round_surviving_player_mask (((signed char *)round_surviving_player_mask)[0])
#define game_mode (game_mode.mode)
extern Flags scene_state;
extern signed char round_exit_to_title_flag;
extern signed char hidden_character_unlock_level;
extern signed char save_unlocks_dirty;
extern signed char clear_time_reward_flag;
extern signed char round_stage_select_effect_kind;
extern signed char data_0c5429ac;
extern unsigned char round_present_player_mask;
extern int data_0c542208;
extern Slot *round_stage_select_choices[2];
extern FighterTail player_table_present[];
extern char result_text_buffer[];
extern char round_continue_ok_text[], round_continue_prompt_text[];
extern void audio_reset_upper_driver_channels();
extern void adxt_stop_secondary_cancel_mode_one();
extern void adxt_ramp_preset_zero_to_one();
extern void result_awards_spawn();
extern void result_banner_set_spawn();
extern void result_banner_pair_spawn_set();
extern void camera_all_slots_start_shake();
extern void player_voice_play_all_24();
extern void score_table_commit_round_totals();
extern void round_resolve_winning_choice();
extern int stage_spawn_elevated_effect();
extern int rand();
extern void item_rank_bonus_box_spawn();
extern void result_gameover_banners_spawn();
extern void camera_broadcast_target_preset();
extern void screen_fade_out_start(int, signed char, int);
extern void difficulty_rank_clamp_bounds();
extern void difficulty_rank_clamp_and_scale();
extern void result_blue_sweep_pair_spawn();
extern void result_color_banner_spawn();
extern void stage_camera_broadcast_active_player_preset();
extern int runtime_sprintf(char *, const char *, ...);
extern void mode_text_queue_at_cell();
extern void round_reset_players_clear_flag();
extern void pause_menu_begin();
extern void pause_menu_enter_state();
extern void audio_stop_driver_and_clear_fades();
void round_record_cleared_character_unlocks(void);
void round_victory_exit_mode1(void);
void round_victory_exit_mode2(void);
void round_victory_exit_default(void);
void round_victory_exit_dispatch(void);
void round_stage_select_spawn_fixed_slot(void);
void round_stage_select_spawn_choices(void);
void round_stage_select_enter(void);
void round_stage_select_wait_tick(void);
void round_stage_select_confirm_tick(void);
void round_present_fighters_refill_hp(void);
void round_gameover_place_losers(void);
void round_gameover_enter(void);
void round_gameover_continue_tick(void);
void round_abort_advance_subphase(void);
void round_abort_sequence_tick(void);

void round_victory_banner_and_audio_init(void)
{
    int i;
    signed char *p = &game_state.f3;
    switch (*p) {
    case 0:
        (*p)++;
        round_stage_fade_banked_sound();
        audio_reset_upper_driver_channels();
        adxt_stop_secondary_cancel_mode_one();
        adxt_ramp_preset_zero_to_one(1, 0);
        if (game_state.option == 1 && !active_player_mask)
            adxt_play_track_from_index(17);
        else if (game_state.option == 2 && !active_player_mask)
            adxt_play_track_from_index(16);
        else
            adxt_play_track_from_index(7);
        if ((game_state.winner_mask[0] & 0xf0) == 16) {
            game_state.timer[0] = 240;
            break;
        }
        game_state.timer[0] = 240;
        switch (game_state.winner_mask[0] & 15) {
        case 0:
            stage_mode_phase_init();
            item_apply_saved_loadouts();
            result_awards_spawn();
            audio_play_default_effect(133);
            break;
        default:
            stage_mode_phase_init();
            switch (game_state.winner_mask[0] & 0xf0) {
            case 0:
            case 32:
                result_banner_set_spawn();
                if (active_player_mask) {
                    if (round_mode_is_seven() && !net_entry_kind) {
                        active_player_mask = round_saved_player_mask;
                        for (i = 0; i < 4; i++)
                            if (active_player_mask & (1 << i))
                                player_table[i].present = 1;
                        game_state.winner_mask[0] |= active_player_mask;
                    }
                    audio_play_default_effect(134);
                } else if (game_state.option) {
                    player_voice_play(&player_table[game_state.f16b], 31);
                    if (game_state.option == 2)
                        game_state.timer[0] = 420;
                } else {
                    audio_play_default_effect(134);
                }
                item_apply_saved_loadouts();
                break;
            case 48:
            case 64:
                result_banner_pair_spawn_set();
                if (active_player_mask) {
                    if (round_mode_is_seven() && !net_entry_kind) {
                        active_player_mask = round_saved_player_mask;
                        for (i = 0; i < 4; i++)
                            if (active_player_mask & (1 << i))
                                player_table[i].present = 1;
                        game_state.winner_mask[0] |= active_player_mask;
                    }
                    audio_play_default_effect(135);
                } else if (game_state.option) {
                    player_voice_play(&player_table[game_state.f16b], 31);
                    if (game_state.option == 2)
                        game_state.timer[0] = 420;
                } else {
                    audio_play_default_effect(135);
                }
                item_apply_saved_loadouts();
                break;
            }
            break;
        }
        break;
    }
    game_state.sub++;
    game_state.f3 = 0;
    round_victory_setup();
    camera_all_slots_start_shake(99, 10, 256, 1, 0);
}

void round_victory_banner_wait_tick(void)
{
    if (game_state.flag169) {
        if (round_active_player_skip_pressed()) {
            game_state.timer[0] = 1;
            player_voice_play_all_24();
        }
    } else if (round_remaining_player_skip_pressed()) {
        game_state.timer[0] = 1;
        player_voice_play_all_24();
    }
    if (--game_state.timer[0] <= 0)
        game_state.sub++;
}

void round_record_cleared_character_unlocks(void)
{
    int mask;
    int i;
    int n;
    int c4, c2, c3;
    mask = game_save_data.mask;
    c4 = game_save_data.f1c4;
    c2 = game_save_data.f1c2;
    c3 = game_save_data.f1c3;
    n = 0;
    for (i = 0; i < 16; i++)
        if (mask & (1 << i))
            n = n + 1;
    if (n >= 12)
        return;
    for (i = 0; i < 4; i = i + 1) {
        if (active_player_mask & (1 << i)) {
            if (player_table[i].character != 12 && player_table[i].character != 13)
                game_save_data.mask |= 1 << player_table[i].character;
        }
    }
    n = 0;
    for (i = 0; i < 16; i++)
        if (game_save_data.mask & (1 << i))
            n++;
    game_save_data.f1c4 = 1;
    if (n >= 1)
        game_save_data.f1c4 = 2;
    if (n >= 2)
        game_save_data.f1c4 = 3;
    if (n >= 3)
        game_save_data.f1c4 = 4;
    if (n >= 4)
        game_save_data.f1c4 = 5;
    if (n >= 5)
        game_save_data.f1c4 = 6;
    if (n >= 6)
        game_save_data.f1c4 = 7;
    if (n >= 7)
        game_save_data.f1c4 = 8;
    if (n >= 8)
        game_save_data.f1c2 = 1;
    if (n >= 9)
        game_save_data.f1c2 = 2;
    if (n >= 7)
        game_save_data.f1c3 = 1;
    if (n >= 8)
        game_save_data.f1c3 = 2;
    if (n >= 9)
        game_save_data.f1c3 = 3;
    if (n >= 10)
        game_save_data.f1c3 = 4;
    if (n >= 11)
        game_save_data.f1c3 = 5;
    if (n >= 12)
        game_save_data.f1c3 = 6;
    if (c4 > game_save_data.f1c4)
        game_save_data.f1c4 = c4;
    if (c2 > game_save_data.f1c2)
        game_save_data.f1c2 = c2;
    hidden_character_unlock_level = game_save_data.f1c2;
    if (c3 > game_save_data.f1c3)
        game_save_data.f1c3 = c3;
    if (mask != game_save_data.mask || c4 != game_save_data.f1c4 || c2 != game_save_data.f1c2 ||
        c3 != game_save_data.f1c3)
        save_unlocks_dirty = 1;
}

void round_victory_exit_mode1(void)
{
    game_state.stage_id = round_mode_is_seven() ? 10 : 8;
    game_state.sub = 0;
    game_state.f3 = 0;
}

void round_victory_exit_mode2(void)
{
    signed char *p;
    if (p = &game_state.stage_id, !active_player_mask) {
        if (!game_state.f3e)
            *p = 7;
        else
            *p = 9;
    } else if (game_state.option == 2) {
        score_table_commit_round_totals();
        scene_state.f5 = 7;
        scene_state.f6 = 0;
        game_state.f6c = 1;
        return;
    } else {
        *p = 6;
    }
    game_state.sub = 0;
    game_state.f3 = 0;
}

void round_victory_exit_default(void)
{
    signed char *p = &game_state.stage_id;
    if (round_exit_to_title_flag || !active_player_mask) {
        *p = 7;
    } else if (scene_state.f2a5) {
        if (!game_state.flag169 && game_state.f3e == 3) {
            scene_state.f5 = 7;
            scene_state.f6 = 0;
            game_state.f6c = 1;
        } else {
            *p = 6;
        }
    } else if (game_state.option == 2) {
        if (round_mode_is_seven()) {
            game_state.stage_id = 10;
            game_state.sub = 0;
            game_state.f3 = 0;
        } else {
            round_record_cleared_character_unlocks();
            scene_state.f5 = 7;
            scene_state.f6 = 0;
            game_state.f6c = 1;
        }
    } else {
        *p = 6;
    }
    game_state.sub = 0;
    game_state.f3 = 0;
}

void round_victory_exit_dispatch(void)
{
    clear_time_reward_flag = 0;
    switch (game_mode) {
    case 1:
        round_victory_exit_mode1();
        break;
    case 2:
        round_victory_exit_mode2();
        break;
    default:
        round_victory_exit_default();
        break;
    }
}

void round_victory_phase_dispatch(void)
{
    switch (((signed char *)&game_state)[2]) {
    case 0:
        round_victory_banner_and_audio_init();
        break;
    case 1:
        round_victory_banner_wait_tick();
        break;
    default:
        round_victory_exit_dispatch();
        break;
    }
}

void round_stage_select_spawn_fixed_slot(void)
{
    s1_Vec pos;
    int angle;
    round_resolve_winning_choice();
    angle = round_stage_compute_view_point(0, &pos);
    round_stage_select_choices[0] =
        (Slot *)stage_spawn_elevated_effect(round_stage_select_effect_kind, angle, &pos);
    round_stage_select_choices[1] = 0;
}

void round_stage_select_spawn_choices(void)
{
    s1_Vec pos;
    int i;
    int n;
    int k;
    int type;
    int angle;
    Slot **p;
    game_state.f167 = 0;
    for (i = 0; i < 4; i++) {
        if (active_player_mask & (1 << i)) {
            s1_PlayerEntry *e = &player_selection_slots[i];
            e->f58 |= 1 << game_state.stage;
            e->source |= 1 << game_state.stage;
            game_state.f167 |= e->source;
        }
    }
    if (game_state.f3e == 1 || game_state.f3e == 3) {
        type = game_state.f3e == 1 ? 5 : 6;
        angle = round_stage_compute_view_point(0, &pos);
        round_stage_select_choices[0] = (Slot *)stage_spawn_elevated_effect(type, angle, &pos);
        round_stage_select_choices[1] = (Slot *)0;
        game_state.f167 |= 1 << type;
    } else {
        n = 0;
        for (i = 0; i < 5; i++)
            if (game_state.f167 & (1 << i))
                n++;
        if (n > 3) {
            for (p = round_stage_select_choices, i = 1; i < 3; i++, p++) {
                k = rand() % 5;
                game_state.f167 |= 1 << k;
                angle = round_stage_compute_view_point(i, &pos);
                *p = (Slot *)stage_spawn_elevated_effect(k, angle, &pos);
            }
        } else {
            for (p = round_stage_select_choices, i = 1; i < 3; i = i + 1, p = p + 1) {
                do {
                    k = rand() % 5;
                } while (game_state.f167 & (1 << k));
                game_state.f167 |= 1 << k;
                angle = round_stage_compute_view_point(i, &pos);
                *p = (Slot *)stage_spawn_elevated_effect(k, angle, &pos);
            }
        }
    }
}

void round_stage_select_enter(void)
{
    int i;
    signed char *p = &game_state.f3;
    switch (*p) {
    case 0:
        (*p)++;
        for (i = 0; i < 4; i++)
            if (player_table[i].present)
                actor_set_action(&player_table[i], 0, 0);
        camera_all_slots_apply_request(round_camera_requests[1]);
        game_state.f3d = 2;
        if (game_state.flag169)
            round_stage_select_spawn_fixed_slot();
        else
            round_stage_select_spawn_choices();
        result_gameover_banners_spawn();
        round_present_player_mask = 0;
        for (i = 0; i < 4; i++)
            if (player_table[i].present)
                round_present_player_mask |= 1 << i;
        break;
    default:
        game_state.sub++;
        game_state.f3 = 0;
    }
}

void round_stage_select_wait_tick(void)
{
    int i;
    switch (game_state.f3) {
    case 0:
        game_state.f3++;
        game_state.timer[0] = 600;
        item_rank_bonus_box_spawn();
    case 1:
        game_state.timer[0]--;
        if (!round_stage_select_choices[1]) {
            if (round_stage_select_choices[0]->f14 == 2 || game_state.timer[0] <= 0) {
                game_state.f3++;
                game_state.f151 = 0;
                game_state.f168 = round_stage_select_choices[0]->f2;
            }
        } else if (round_stage_select_choices[0]->f14 == 2 &&
                   round_stage_select_choices[1]->f14 == 2) {
            round_stage_select_choices[1]->f14 = 3;
            game_state.f3++;
            game_state.f151 = 0;
            game_state.f168 = round_stage_select_choices[0]->f2;
        } else if (round_stage_select_choices[0]->f14 == 2) {
            round_stage_select_choices[1]->f14 = 3;
            game_state.f3++;
            game_state.f151 = 0;
            game_state.f168 = round_stage_select_choices[0]->f2;
        } else if (round_stage_select_choices[1]->f14 == 2) {
            round_stage_select_choices[0]->f14 = 3;
            game_state.f3++;
            game_state.f151 = 1;
            game_state.f168 = round_stage_select_choices[1]->f2;
        } else if (game_state.timer[0] <= 0) {
            round_stage_select_choices[0]->f14 = 2;
            round_stage_select_choices[1]->f14 = 3;
            game_state.f3++;
            game_state.f151 = 0;
            game_state.f168 = round_stage_select_choices[0]->f2;
        }
        break;
    default:
        game_state.sub++;
        game_state.f3 = 0;
        if (!game_state.flag169) {
            game_state.f3e++;
            if (game_state.f3e < 0)
                game_state.f3e = 0;
            if (game_state.f3e > 4)
                game_state.f3e = 4;
            game_state.f16e |= game_state.f151 << game_state.f3e;
            for (i = 0; i < 4; i++) {
                if (player_table_present[i].active) {
                    player_selection_slots[i].rank = game_state.f3e;
                    player_selection_slots[i].source = game_state.f167;
                    player_selection_slots[i].choices[game_state.f3e] =
                        player_selection_slots[i].choice = game_state.f168;
                    player_selection_slots[i].flags = game_state.f16e;
                } else if (player_table[i].f3720) {
                    player_selection_slots[i].f82 = -1;
                }
            }
        }
        game_state.flag169 = 0;
        break;
    }
}

void round_stage_select_confirm_tick(void)
{
    signed char *q;
    switch (game_state.f3) {
    case 0:
        game_state.f3++;
        game_state.timer[0] = 60;
    case 1:
        if (round_active_player_skip_pressed())
            game_state.timer[0] = 1;
        if (--game_state.timer[0] <= 0)
            game_state.f3++;
        break;
    case 2:
        game_state.f3++;
        camera_broadcast_target_preset(&round_stage_select_choices[game_state.f151]->pos,
                                       round_stage_select_choices[game_state.f151]->f38);
        game_state.timer[0] = 33;
        game_state.f5c = 1;
        screen_fade_out_start(-1, 0, 30);
        adxt_ramp_preset_one_to_zero(30, 0);
    case 3:
        if (--game_state.timer[0] <= 0)
            game_state.f3++;
        break;
    default:
        q = &scene_state.f5;
        switch (game_mode) {
        case 2:
            *q = 10;
            break;
        default:
            *q = 4;
            break;
        }
        scene_state.f6 = 0;
        scene_state.f7 = 0;
        scene_state.f8 = 0;
        game_state.init = 0;
        game_state.stage_id = 0;
        difficulty_rank_clamp_bounds();
        break;
    }
}

void round_present_fighters_refill_hp(void)
{
    int i;
    for (i = 0; i < 4; i++)
        if (player_table[i].present)
            player_table[i].hp = 1000.0f;
}

void round_stage_select_dispatch(void)
{
    round_present_fighters_refill_hp();
    switch (((signed char *)&game_state)[2]) {
    case 0:
        round_stage_select_enter();
        break;
    case 1:
        round_stage_select_wait_tick();
        break;
    default:
        round_stage_select_confirm_tick();
        break;
    }
}

void round_gameover_place_losers(void)
{
    int n = 0;
    int i;
    int bit;
    for (i = 0; i < 4; i++) {
        if ((bit = (1 << i)) & (unsigned)(~round_surviving_player_mask & round_saved_player_mask)) {
            player_table[i].present = 1;
            actor_set_action(&player_table[i], 20, 2);
            n++;
        } else {
            player_table[i].f3756 = 1;
            player_table[i].present = 0;
        }
    }
    player_link_present_list();
    round_victory_place_fighters(n, round_saved_player_mask);
}

void round_gameover_enter(void)
{
    int i;
    signed char *p;
    player_selection_slots[0].f4e = 0;
    player_selection_slots[1].f4e = 0;
    player_selection_slots[2].f4e = 0;
    player_selection_slots[3].f4e = 0;
    game_state.f5c = 0;
    audio_reset_playback_state();
    difficulty_rank_clamp_and_scale();
    if (round_exit_to_title_flag) {
        active_player_mask = 0;
    } else {
        stage_mode_phase_init();
        round_gameover_place_losers();
        item_apply_saved_loadouts();
    }
    if (p = &game_state.sub, data_0c5429ac) {
        (*p)++;
        game_state.f3 = 0;
        adxt_play_track_from_index(3);
        audio_play_default_effect(138);
        result_blue_sweep_pair_spawn();
        result_color_banner_spawn();
        camera_all_slots_apply_request(round_camera_requests[2]);
    } else {
        *p = 2;
        stage_camera_broadcast_active_player_preset();
    }
    if (round_mode_is_seven()) {
        game_state.f5a[1] = 90;
        game_state.f5a[0] = 10;
        for (i = 0; i < 4; i++)
            if (round_saved_player_mask & (1 << i))
                player_selection_slots[i].f4c = 0;
    }
}

void round_gameover_continue_tick(void)
{
    int i;
    int n;
    int all;
    if (round_mode_is_seven()) {
        if (--game_state.f5a[1] <= 0) {
            game_state.f5a[1] = 90;
            if (--game_state.f5a[0] < 0) {
                game_state.sub++;
                game_state.f3 = 0;
            }
        }
        all = 1;
        n = 0;
        for (i = 0; i < 4; i++) {
            if (round_saved_player_mask & (1 << i)) {
                if (result_pad_states[i].buttons & 0x8000)
                    player_selection_slots[i].f4c = 1;
                all &= player_selection_slots[i].f4c;
                if (player_selection_slots[i].f4c)
                    runtime_sprintf(result_text_buffer, round_continue_ok_text);
                else
                    runtime_sprintf(result_text_buffer, round_continue_prompt_text);
                mode_text_queue_at_cell((float)(n == 0 ? 3 : 26), 20.0f, result_text_buffer);
                n++;
            }
        }
        if (all)
            round_reset_players_clear_flag();
    } else {
        if (game_state.f5a[0] <= 0 && game_state.f5a[1] <= 0) {
            game_state.sub++;
            game_state.f3 = 0;
        }
    }
}

void round_gameover_dispatch(void)
{
    switch (game_state.sub) {
    case 0:
        round_gameover_enter();
    case 1:
        round_gameover_continue_tick();
        break;
    default:
        game_state.stage_id = round_mode_is_seven() ? 10 : 99;
        game_state.sub = 0;
        game_state.f3 = 0;
        game_state.f4 = 0;
        break;
    }
}

void round_fadeout_exit_scene_tick(void)
{
    signed char *p = &game_state.sub;
    switch (*p) {
    case 0:
        (*p)++;
        game_state.timer[1] = 33;
        screen_fade_out_start(-1, 0, 30);
    }
    if (--game_state.timer[1] <= 0) {
        scene_state.f4++;
        scene_state.f5 = 0;
    }
}

void round_pause_menu_open(void)
{
    pause_menu_begin(2);
    pause_menu_enter_state(0, round_saved_player_mask);
    audio_reset_playback_state();
}

void round_abort_advance_subphase(void)
{
    game_state.sub++;
    game_state.f3 = 0;
    game_state.timer[1] = 0;
}

void round_abort_sequence_tick(void)
{
    signed char *p = &game_state.f3;
    int *t;
    switch (t = &game_state.count, *p) {
    case 0:
        (*p)++;
        game_state.f4 = 0;
        game_state.count = 120;
        audio_stop_driver_and_clear_fades();
        stage_mode_phase_init();
        round_gameover_place_losers();
        stage_camera_broadcast_active_player_preset();
        break;
    case 1:
        if (--*t <= 0) {
            game_state.f3++;
            game_state.count = 63;
            screen_fade_out_start(-1, 0, 60);
        }
        break;
    case 2:
        if (--*t <= 0)
            game_state.f3++;
        break;
    default:
        game_state.sub++;
        game_state.f3 = 0;
        break;
    }
}

void round_abort_dispatch(void)
{
    switch (game_state.sub) {
    case 0:
        round_abort_advance_subphase();
    case 1:
        round_abort_sequence_tick();
        break;
    default:
        scene_state.f5 = 11;
        scene_state.f6 = 0;
        scene_state.f7 = 0;
        scene_state.f8 = 0;
        game_state.init = 0;
        game_state.stage_id = 0;
        break;
    }
}

void round_enter_scene_six(void)
{
    scene_state.f5 = 6;
    scene_state.f6 = 0;
    game_state.init = 0;
    game_state.stage_id = 0;
}

int round_is_active_stage_three(void)
{
    if (game_state.init == 1 && game_state.stage_id == 3)
        return 1;
    return 0;
}

int round_is_active_stage_four(void)
{
    if (game_state.init == 1 && game_state.stage_id == 4)
        return 1;
    return 0;
}

int round_is_stage_three_battle_sub(void)
{
    if (game_state.init == 1 && game_state.stage_id == 3 && game_state.sub >= 2 &&
        game_state.sub <= 3)
        return 1;
    return 0;
}
#undef Round
#undef Slot
#undef Save
#undef Flags
#undef round_surviving_player_mask
#undef game_mode
/* ==== section 8: round_choice_resolution.c ==== */


#define mode init
#define submode stage_id
#define event sub
#define result_code f3e
#define result_choice f168
#define result_flags f16e
#define started f5
#define finished f6
extern unsigned char requested_player_mask;

extern void player_set_present_mask(int);
extern void player_init_present_slots(void);

int round_mode_is_mode1_sub6(void)
{
    if (game_state.mode == 1 && game_state.submode == 6)
        return 1;
    return 0;
}

int round_mode_is_mode1_sub3_ev99(void)
{
    if (game_state.mode == 1 && game_state.submode == 3 && game_state.event == 99)
        return 1;
    return 0;
}

void round_player_clear_choices(signed char player)
{
    player_selection_slots[player].rank = -1;
    player_selection_slots[player].choices[0] = player_selection_slots[player].choices[1] =
        player_selection_slots[player].choices[2] = player_selection_slots[player].choices[3] =
            player_selection_slots[player].choices[4] = -1;
}

void round_resolve_winning_choice(void)
{
    int i, count = 0, best = -1, mask = 0;
    int winner;

    for (i = 0; i < 4; i++) {
        if (active_player_mask & (1 << i)) {
            if (best <= player_selection_slots[i].rank)
                best = player_selection_slots[i].rank;
        }
    }

    if (best < 0) {
        game_state.result_code = 0;
        game_state.result_choice = rand() % 5;
        game_state.result_flags |= (game_state.result_choice > 2) ? 1 : 0;
        for (i = 0; i < 4; i++) {
            if (active_player_mask & (1 << i)) {
                player_selection_slots[i].rank = game_state.result_code;
                player_selection_slots[i].choices[player_selection_slots[i].rank] =
                    player_selection_slots[i].choice = game_state.result_choice;
                player_selection_slots[i].flags = game_state.result_flags;
            }
        }
    } else {
        for (i = 0; i < 4; i++) {
            if (active_player_mask & (1 << i)) {
                if (best == player_selection_slots[i].rank) {
                    mask |= (1 << i);
                    count++;
                }
            }
        }

        if (count == 1) {
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    winner = i;
                    break;
                }
            }
        } else {
            int value = -1;
            int different = 0;
            for (i = 0; i < 4; i++) {
                if (mask & (1 << i)) {
                    if (value == -1) {
                        value = player_selection_slots[i].choices[best];
                    } else if (value != player_selection_slots[i].choices[best]) {
                        different = 1;
                        break;
                    }
                }
            }
            if (!different) {
                for (i = 0; i < 4; i++) {
                    if (mask & (1 << i)) {
                        winner = i;
                        break;
                    }
                }
            } else {
                if (round_saved_player_mask & mask) {
                    for (i = 0; i < 4; i++) {
                        if ((1 << i) & round_saved_player_mask & mask) {
                            winner = i;
                            break;
                        }
                    }
                } else {
                    for (i = 0; i < 4; i++) {
                        if (mask & (1 << i)) {
                            winner = i;
                            break;
                        }
                    }
                }
            }
        }

        game_state.result_code = player_selection_slots[winner].rank;
        game_state.result_choice = player_selection_slots[winner].choice;
        game_state.result_flags = player_selection_slots[winner].flags;
        for (i = 0; i < 4; i++) {
            if ((active_player_mask & (1 << i)) && i != winner) {
                player_selection_slots[i].rank = game_state.result_code;
                player_selection_slots[i].choices[player_selection_slots[i].rank] =
                    player_selection_slots[i].choice = game_state.result_choice;
                player_selection_slots[i].flags = game_state.result_flags;
                player_selection_slots[i].source = player_selection_slots[winner].source;
                player_selection_slots[i].choices[0] = player_selection_slots[winner].choices[0];
                player_selection_slots[i].choices[1] = player_selection_slots[winner].choices[1];
                player_selection_slots[i].choices[2] = player_selection_slots[winner].choices[2];
                player_selection_slots[i].choices[3] = player_selection_slots[winner].choices[3];
                player_selection_slots[i].choices[4] = player_selection_slots[winner].choices[4];
            }
        }
    }
}

void round_flags_mark_started(void)
{
    scene_state.started = 1;
    scene_state.finished = 0;
}

void round_reset_players_from_mask(void)
{
    *(signed char *)&game_state = 0;
    active_player_mask = round_saved_player_mask;
    player_set_present_mask(round_reset_player_mask);
    player_init_present_slots();
    screen_fade_out_start(-1, 0, 1);
}

void round_reset_players_clear_flag(void)
{
    *(signed char *)&game_state = 0;
    active_player_mask = round_saved_player_mask;
    requested_player_mask = 0;
    player_set_present_mask(round_reset_player_mask);
    player_init_present_slots();
    screen_fade_out_start(-1, 0, 1);
}
#undef mode
#undef submode
#undef event
#undef result_code
#undef result_choice
#undef result_flags
#undef started
#undef finished
/* ==== section 9: round_stage_setup_queries.c ==== */
extern unsigned char continue_player_mask;
#define round_surviving_player_mask ((signed char *)round_surviving_player_mask)
extern int data_0c542390;
#define game_mode (game_mode.mode)
extern signed char selection_team_rule;
extern void player_set_present_mask(int);
extern void player_init_present_slots(void);

void round_stage_reset_players_and_state(void)
{
    *(signed char *)&game_state = 0;
    active_player_mask = requested_player_mask;
    continue_player_mask = requested_player_mask = 0;
    player_set_present_mask(round_reset_player_mask);
    player_init_present_slots();
    screen_fade_out_start(-1, 0, 1);
}

int round_mode_is_seven(void)
{
    return scene_state_mode1[0] == 7 ? 1 : 0;
}

int round_stage_slot_low_nibble(void)
{
    return round_surviving_player_mask[0] & 15;
}

int round_stage_flag_select_value(void)
{
    int r;
    return (r = net_entry_kind) == 0 ? 0 : data_0c542390;
}

int round_stage_selection_enabled(void)
{
    int selected = 1;
    switch (game_mode) {
    case 0:
        selected = 1;
        break;
    case 1:
        selected = 0;
        break;
    case 2:
        selected = 1;
        break;
    case 4:
        selected = 1;
        break;
    }
    if (selection_team_rule != 0)
        selected = 0;
    return selected;
}

void round_frame_counter_clamp(void)
{
    game_save_data.counter++;
    if (game_save_data.counter > 0x014bd2a4u)
        game_save_data.counter = 0x014bd2a4u;
}
