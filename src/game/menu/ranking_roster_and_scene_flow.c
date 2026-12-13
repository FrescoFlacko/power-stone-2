/* @unit 0c0497d8-0c04a99c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_menu.h"
/* Ranking panel roster setup: seed motion rows, collect and assign character choices,
   place the boss slot for one or two human players, and test a human player's choice. */

typedef struct {
    int v[3];
} Motion;

typedef struct {
    char pad0;
    signed char index;
    signed char choice;
    char pad3[37];
    Motion motion;
    char pad52[4];
    int marker;
    char pad60[0xa8 - 60];
    signed char xa8;
    char pada9[0x3714 - 0xa9];
    signed char active;
    char pad3715[0x3719 - 0x3715];
    signed char team;
    char pad371a[0x3720 - 0x371a];
    signed char busy;
    char pad3721[0x3938 - 0x3721];
} Player;

extern Player player_table[];
extern Motion ranking_panel_player_motions[];
void actor_set_action(Player *player, signed char action, signed char arg);

void ranking_panel_seed_player_motion(void)
{
    Motion *row;
    int count = 0;
    int kind;
    int i;

    for (i = 0; i < 4; i++) {
        if (player_table[i].active)
            count++;
    }
    switch (count) {
    case 1:
        kind = 0;
        break;
    case 2:
        kind = 1;
        break;
    case 3:
        kind = 3;
        break;
    case 4:
    default:
        kind = 6;
        break;
    }
    row = &ranking_panel_player_motions[kind];
    for (i = 0; i < 4; i++) {
        if (player_table[i].active) {
            actor_set_action(&player_table[i], 29, 0);
            player_table[i].motion = *row;
            player_table[i].marker = 0x8000;
            row++;
        }
    }
}

int ranking_panel_active_choice_mask(void)
{
    int i;
    int mask = 0;
    for (i = 0; i < 4; i++) {
        if (player_table[i].active && player_table[i].choice != -1)
            mask |= 1 << player_table[i].choice;
    }
    return mask;
}

typedef struct {
    char pad0[10];
    signed char extra;
} RosterConfig;


extern RosterConfig game_settings;
extern PlayerSelectSlot player_selection_slots[];
extern int ranking_random_character_choices[];
extern GameState game_state;
extern unsigned char active_player_mask;
extern int rand(void);

void ranking_panel_assign_random_choices(void)
{
    unsigned int used = ranking_panel_active_choice_mask();
    int bit;
    int choice;
    int i;

    for (i = 0; i < 4; i++) {
        if (player_table[i].active && player_table[i].choice == -1) {
            do {
                choice = ranking_random_character_choices[rand() % (game_settings.extra + 12)];
                bit = 1 << choice;
            } while (bit & used);
            used |= bit;
            player_selection_slots[i].choice = player_table[i].choice = choice;
        }
    }
}

int ranking_panel_join_players_setup(void)
{
    int i;
    unsigned char result = 0;
    for (i = 0; i < 4; i++) {
        if (game_state.join_mask & (1 << i)) {
            player_table[i].active = 1;
            if (!(active_player_mask & (1 << i)))
                player_table[i].busy = 1;
            if (player_table[i].busy)
                player_table[i].choice = -1;
        }
    }
    ranking_panel_assign_random_choices();
    game_state.boss_kind = 0;
    result = active_player_mask;
    return result;
}

extern unsigned char round_present_player_mask;

void ranking_panel_setup_boss_roster(void)
{
    int i, count;

    game_state.boss_kind = game_state.difficulty == 2 ? 1 : 2;
    game_state.player = -1;
    game_state.limit = game_state.boss_kind == 1 ? 5 : 6;
    switch (active_player_mask) {
    case 1:
    case 2:
    case 4:
    case 8:
        count = 1;
        for (i = 0; i < 4; i++) {
            if (~active_player_mask & round_present_player_mask & (1 << i) & game_state.join_mask) {
                if (player_selection_slots[i].choice != -1) {
                    player_table[i].choice = player_selection_slots[i].choice;
                    player_table[i].active = 1;
                    player_table[i].busy = 1;
                    count++;
                } else
                    player_table[i].active = 0;
            }
        }
        for (i = 0; i < 4; i++) {
            if (player_table[i].active)
                continue;
            if (game_state.player == -1) {
                game_state.player = i;
                player_table[i].active = 1;
                player_table[i].choice = game_state.difficulty == 2 ? 12 : 13;
                player_table[i].busy = 1;
                count++;
            } else if (game_state.flag) {
                if (count >= 2)
                    player_table[i].active = 0;
                else {
                    player_selection_slots[i].choice = player_table[i].choice = -1;
                    player_table[i].active = 1;
                    player_table[i].busy = 1;
                    count++;
                }
            } else {
                if (count >= 3)
                    player_table[i].active = 0;
                else {
                    player_selection_slots[i].choice = player_table[i].choice = -1;
                    player_table[i].active = 1;
                    player_table[i].busy = 1;
                    count++;
                }
            }
        }
        ranking_panel_assign_random_choices();
        break;
    case 3:
        game_state.player = 2;
        player_table[2].active = 1;
        player_table[2].choice = game_state.difficulty == 2 ? 12 : 13;
        player_table[2].busy = 1;
        player_table[3].active = 0;
        break;
    case 12:
        game_state.player = 0;
        player_table[0].active = 1;
        player_table[0].choice = game_state.difficulty == 2 ? 12 : 13;
        player_table[0].busy = 1;
        player_table[1].active = 0;
        break;
    case 5:
        game_state.player = 1;
        player_table[1].active = 1;
        player_table[1].choice = game_state.difficulty == 2 ? 12 : 13;
        player_table[1].busy = 1;
        player_table[3].active = 0;
        break;
    case 6:
        game_state.player = 0;
        player_table[0].active = 1;
        player_table[0].choice = game_state.difficulty == 2 ? 12 : 13;
        player_table[0].busy = 1;
        player_table[3].active = 0;
        break;
    case 9:
        game_state.player = 1;
        player_table[1].active = 1;
        player_table[1].choice = game_state.difficulty == 2 ? 12 : 13;
        player_table[1].busy = 1;
        player_table[2].active = 0;
        break;
    case 10:
        game_state.player = 0;
        player_table[0].active = 1;
        player_table[0].choice = game_state.difficulty == 2 ? 12 : 13;
        player_table[0].busy = 1;
        player_table[2].active = 0;
        break;
    case 7:
    case 11:
    case 13:
    case 14:
    case 15:
    default:
        game_state.boss_kind = 0;
        for (i = 0; i < 4; i++) {
            if (game_state.join_mask & (1 << i)) {
                player_table[i].active = 1;
                if (!(active_player_mask & (1 << i))) {
                    if (player_selection_slots[i].choice == -1)
                        player_selection_slots[i].choice = player_table[i].choice = rand() % 12;
                    else
                        player_table[i].choice = player_selection_slots[i].choice;
                    player_table[i].busy = 1;
                }
            }
        }
        break;
    }
}

int ranking_panel_human_has_choice(signed char choice)
{
    int i;
    int found = 0;
    for (i = 0; i < 4; i++) {
        if (active_player_mask & (1 << i)) {
            if (player_table[i].choice == choice) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

void ranking_panel_restore_cpu_choices(void)
{
    int i;

    game_state.boss_kind = 0;
    for (i = 0; i < 4; i++) {
        if (game_state.join_mask & (1 << i)) {
            player_table[i].active = 1;
            if (!(active_player_mask & (1 << i))) {
                player_table[i].choice = -1;
                player_table[i].busy = 1;
                if (player_selection_slots[i].choice != -1 &&
                    !ranking_panel_human_has_choice(player_selection_slots[i].choice))
                    player_table[i].choice = player_selection_slots[i].choice;
            }
        }
    }
    ranking_panel_assign_random_choices();
    for (i = 0; i < 4; i++)
        player_selection_slots[i].choice = player_table[i].busy ? player_table[i].choice : -1;
}

int ranking_panel_setup_versus_roster(void)
{
    unsigned char result;

    if (game_state.difficulty == 2 || game_state.difficulty == 4)
        ranking_panel_setup_boss_roster();
    else
        ranking_panel_restore_cpu_choices();
    result = round_present_player_mask;
    return result;
}

void ranking_panel_setup_single_cpu(void)
{
    int i, last, slot;

    for (i = 0; i < 4; i++) {
        if (active_player_mask & (1 << i)) {
            player_table[i].active = 1;
            last = i;
        } else
            player_table[i].active = 0;
    }
    slot = 3 - last;
    if (game_state.difficulty == 2 || game_state.difficulty == 4) {
        game_state.boss_kind = game_state.difficulty == 2 ? 1 : 2;
        game_state.limit = game_state.boss_kind == 1 ? 5 : 6;
        player_table[slot].active = 1;
        player_table[slot].choice = game_state.boss_kind == 1 ? 12 : 13;
        game_state.player = slot;
    } else {
        game_state.boss_kind = 0;
        player_table[slot].active = 1;
        player_table[slot].choice = -1;
        if (player_selection_slots[slot].choice != -1 &&
            !ranking_panel_human_has_choice(player_selection_slots[slot].choice))
            player_table[slot].choice = player_selection_slots[slot].choice;
        ranking_panel_assign_random_choices();
    }
    player_table[slot].busy = 1;
    player_table[slot].index = player_table[slot].team = slot;
}

void ranking_panel_activate_humans(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (active_player_mask & (1 << i))
            player_table[i].active = 1;
    }
    game_state.boss_kind = 0;
}

int ranking_panel_setup_small_team(void)
{
    if (game_state.score_hidden)
        ranking_panel_activate_humans();
    else
        ranking_panel_setup_single_cpu();
    return active_player_mask;
}

extern int ranking_present_player_mask;
extern Vec3 render_joint_gravity[];
extern Vec3 ranking_joint_gravity_presets[];
void player_set_present_mask(int);
void resource_scene_bank_dispatch(int);
void player_init_present_slots(void);

void ranking_panel_build_roster(void)
{
    int mask;
    int i;

    if (game_state.transition)
        round_present_player_mask = active_player_mask;
    if (game_state.flag)
        mask = ranking_panel_setup_small_team();
    else if (game_state.score_hidden)
        mask = ranking_panel_join_players_setup();
    else
        mask = ranking_panel_setup_versus_roster();
    ranking_present_player_mask = 0;
    for (i = 0; i < 4; i++) {
        if (player_table[i].active)
            ranking_present_player_mask |= 1 << i;
    }
    player_set_present_mask(ranking_present_player_mask);
    resource_scene_bank_dispatch(6);
    player_init_present_slots();
    player_set_present_mask(mask);
    ranking_panel_seed_player_motion();
    render_joint_gravity[0] = ranking_joint_gravity_presets[0];
}

typedef struct {
    char pad0[4];
    unsigned char mode[5];
    char pad9[20 - 9];
    short timer;
} Scene;


extern Scene scene_state;
extern ScreenRenderState screen_render_state;
extern signed char game_mode;
extern signed char data_0c5429cb;
extern signed char data_0c5429ac;
extern signed char data_0c5429cf;
extern unsigned char vmu_slot_state[4];
extern int ranking_scene_music_tracks[];
extern void (*ranking_scene_intro_handlers[])(void);
void object_pool_init(void);
void round_records_reset(void);
void stage_light_fog_apply_scene_mode(int, int);
void screen_fade_in_start(int, int, int);
void camera_apply_command_variant(int, int);
void audio_reset_upper_driver_channels(void);
void audio_stop_driver_and_clear_fades(void);
void adxt_play_track_from_index(int);
void adxt_ramp_preset_zero_to_one(int, int);
void adxt_play_track_from_entry(int, int);
void ranking_panel_setup_tier_roster(void);

void ranking_scene_intro_step(void)
{
    switch (scene_state.mode[3]) {
    case 0:
        scene_state.mode[3]++;
        scene_state.timer = 33;
        object_pool_init();
        switch (game_mode) {
        default:
            ranking_panel_build_roster();
            break;
        case 2:
            ranking_panel_setup_tier_roster();
            break;
        }
        round_records_reset();
        game_state.phase = 0;
        stage_light_fog_apply_scene_mode(4, 0);
        screen_fade_in_start(-1, 0, 30);
        camera_apply_command_variant(20, rand() % 5);
        screen_render_state.color[0] = screen_render_state.color[1] = 0xff000080;
        screen_render_state.color[2] = 0xff008080;
        vmu_slot_state[0] = 0;
        vmu_slot_state[1] = 0;
        vmu_slot_state[2] = 0;
        vmu_slot_state[3] = 0;
        game_state.stage = game_state.limit;
        game_state.position_set = 0;
        ranking_scene_intro_handlers[game_state.stage]();
        audio_reset_upper_driver_channels();
        audio_stop_driver_and_clear_fades();
        if (game_state.transition != 1) {
            adxt_play_track_from_index(1);
            adxt_ramp_preset_zero_to_one(60, 0);
        }
        game_state.transition = 0;
        adxt_play_track_from_entry(ranking_scene_music_tracks[game_state.difficulty], 0);
    case 1:
        if (--scene_state.timer <= 0) {
            scene_state.mode[3]++;
            game_state.retry_transition = 0;
        }
        break;
    default:
        scene_state.mode[2]++;
        scene_state.mode[3] = 0;
        break;
    }
}

void vmu_slot_refresh_readiness(void);
void vmu_slot_apply_presence_mask(void);
int round_mode_is_seven(void);
void vmu_slot_probe_eight_devices_step(void);
void vmu_backup_system_exit(void);
void vmu_backup_system_init(void);
int round_active_player_skip_pressed(void);
void vmu_slot_advance_result_states(void);

void ranking_scene_vmu_step(void)
{
    switch (scene_state.mode[3]) {
    case 0:
        scene_state.timer = 300;
        scene_state.mode[3]++;
        scene_state.mode[4] = 0;
        break;
    case 1:
        scene_state.mode[3]++;
        scene_state.mode[4] = 0;
        break;
    case 2:
        game_state.retry_transition = 1;
        vmu_slot_refresh_readiness();
        vmu_slot_apply_presence_mask();
        scene_state.mode[3]++;
        scene_state.mode[4] = 0;
        break;
    case 3:
        if (game_mode == 0 || game_mode == 4 || game_mode == 2) {
            if (data_0c5429cb && !round_mode_is_seven())
                vmu_slot_probe_eight_devices_step();
            else {
                scene_state.mode[3]++;
                scene_state.mode[4] = 0;
            }
        } else {
            scene_state.mode[3]++;
            scene_state.mode[4] = 0;
        }
        if (--scene_state.timer > 60)
            break;
        if (vmu_slot_state[0] == 2)
            vmu_slot_state[0] = 4;
        if (vmu_slot_state[1] == 2)
            vmu_slot_state[1] = 4;
        if (vmu_slot_state[2] == 2)
            vmu_slot_state[2] = 4;
        if (vmu_slot_state[3] == 2)
            vmu_slot_state[3] = 4;
        vmu_backup_system_exit();
        vmu_backup_system_init();
        scene_state.mode[3]++;
        scene_state.mode[4] = 0;
        break;
    case 4:
        game_state.retry_transition = 0;
        if (round_active_player_skip_pressed())
            scene_state.timer = 1;
        if (--scene_state.timer <= 0)
            scene_state.mode[3]++;
        break;
    default:
        vmu_slot_advance_result_states();
        scene_state.mode[2]++;
        scene_state.mode[3] = 0;
        break;
    }
}

void screen_fade_out_start(int, int, int);
void adxt_stop_entry_channel(int);
void adxt_ramp_preset_one_to_zero(int, int);
void selection_scene_set_subphase(int);

void ranking_scene_exit_step(void)
{
    switch (scene_state.mode[3]) {
    case 0:
        scene_state.mode[3]++;
        scene_state.timer = 33;
        game_state.retry_transition = 1;
        screen_fade_out_start(-1, 0, 30);
        adxt_stop_entry_channel(ranking_scene_music_tracks[game_state.difficulty]);
        adxt_ramp_preset_one_to_zero(30, 0);
    case 1:
        if (--scene_state.timer <= 0)
            scene_state.mode[3]++;
        break;
    default:
        player_table[0].xa8 = player_table[1].xa8 = player_table[2].xa8 = player_table[3].xa8 = 0;
        object_pool_init();
        resource_scene_bank_dispatch(7);
        resource_scene_bank_dispatch(17);
        player_set_present_mask(ranking_present_player_mask);
        selection_scene_set_subphase(5);
        break;
    }
}

void player_input_frame_update(void);
void anim_blend_active_player_poses(void);
void anim_compose_all_player_channels(void);
void object_list_update_all(int);
void anim_blend_object_list_poses(int);
void anim_list_compose_model_channels(int);

void ranking_scene_update_objects(void)
{
    game_state.frame++;
    player_input_frame_update();
    anim_blend_active_player_poses();
    anim_compose_all_player_channels();
    object_list_update_all(2);
    anim_blend_object_list_poses(2);
    anim_list_compose_model_channels(2);
    object_list_update_all(1);
    anim_blend_object_list_poses(1);
    anim_list_compose_model_channels(1);
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(6);
    anim_blend_object_list_poses(6);
    anim_list_compose_model_channels(6);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

void ranking_scene_tick(void)
{
    switch (scene_state.mode[2]) {
    case 0:
        ranking_scene_intro_step();
        break;
    case 1:
        ranking_scene_vmu_step();
        break;
    default:
        ranking_scene_exit_step();
        break;
    }
    ranking_scene_update_objects();
}

typedef struct {
    signed char active;
    signed char choice;
    signed char team;
    signed char busy;
} Entry;

int ranking_panel_load_entries(Entry *entries, int mode)
{
    int mask;
    int bit;
    int i;

    active_player_mask = 0;
    game_state.player = -1;
    game_state.score_hidden = 1;
    game_state.boss_kind = 0;
    game_state.phase = 1;
    mask = 0;
    for (i = 0; i < 4; i++) {
        bit = 1 << i;
        player_table[i].active = entries[i].active;
        player_table[i].busy = entries[i].busy;
        player_table[i].choice = entries[i].choice;
        if (player_table[i].choice == 12) {
            game_state.player = i;
            player_table[i].busy = 1;
            game_state.boss_kind = 1;
        } else if (player_table[i].choice == 13) {
            game_state.player = i;
            player_table[i].busy = 1;
            game_state.boss_kind = 2;
        } else if (entries[i].active)
            active_player_mask |= bit;
        player_table[i].team = entries[i].team;
        if (player_table[i].active)
            mask |= bit;
    }
    game_state.stage = mode;
    game_state.limit = mode;
    return mask;
}

int difficulty_roll_weighted_tier(void);
extern int ranking_tier_roster_rows[][3];

void ranking_panel_setup_tier_roster(void)
{
    int count;
    int *row;
    signed char team;
    int index;
    int human;
    int i, n;

    count = difficulty_roll_weighted_tier();
    for (i = 0; i < 4; i++) {
        if (active_player_mask & (1 << i)) {
            human = i;
            break;
        }
    }
    switch (game_state.difficulty) {
    case 0:
    case 1:
    case 3:
        row = ranking_tier_roster_rows[human];
        n = 0;
        team = (human + 1) & 3;
        for (; n < count; n++) {
            index = *row++;
            player_table[index].active = 1;
            player_table[index].choice = -1;
            player_table[index].busy = 1;
            player_table[index].team = team;
            player_table[index].index = index;
        }
        ranking_panel_assign_random_choices();
        game_state.boss_kind = 0;
        break;
    case 2:
    case 4:
        game_state.boss_kind = game_state.difficulty == 2 ? 1 : 2;
        for (i = 0; i < 4; i++) {
            if (!(active_player_mask & (1 << i))) {
                player_table[i].active = 1;
                player_table[i].choice = game_state.difficulty == 2 ? 12 : 13;
                player_table[i].busy = 1;
                player_table[i].team = i;
                player_table[i].index = i;
                game_state.player = i;
                break;
            }
        }
        break;
    }
    ranking_present_player_mask = 0;
    for (i = 0; i < 4; i++) {
        if (player_table[i].active)
            ranking_present_player_mask |= 1 << i;
    }
    player_set_present_mask(ranking_present_player_mask);
    resource_scene_bank_dispatch(6);
    player_init_present_slots();
    player_set_present_mask(active_player_mask);
    ranking_panel_seed_player_motion();
    render_joint_gravity[0] = ranking_joint_gravity_presets[1];
}

extern signed char data_0c5429ac;

void ranking_panel_reset_session(int mode)
{
    int i;

    game_state.stage = game_state.limit = mode;
    game_state.score_hidden = 0;
    game_state.difficulty = 0;
    game_state.flag = 0;
    game_state.join_mask = 15;
    game_state.x167 = 0;
    data_0c5429ac = 1;
    data_0c5429cf = 1;
    for (i = 0; i < 4; i++) {
        if (active_player_mask & (1 << i)) {
            player_selection_slots[i].round = game_state.difficulty;
            player_selection_slots[i].hist[player_selection_slots[i].round] =
                player_selection_slots[i].last_choice = game_state.limit;
            player_selection_slots[i].field80 = player_selection_slots[i].timer_58 = 0;
        }
        player_selection_slots[i].choice = -1;
    }
    if (game_state.stage > 1)
        game_state.choice_bits |= 1 << game_state.difficulty;
    active_player_mask = 0;
    for (i = 0; i < 4; i++) {
        if (player_table[i].active && !player_table[i].busy) {
            active_player_mask |= 1 << i;
            player_selection_slots[i].choice_bits = game_state.choice_bits;
        }
        round_present_player_mask = active_player_mask;
        game_state.transition = 1;
    }
    scene_state.mode[1] = 4;
}
