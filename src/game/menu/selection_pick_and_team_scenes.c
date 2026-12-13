/* @unit 0c0449c4-0c0460fc @fill 00 -extra=a=400 */
#include "ps2_select.h"
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
#include "ps2_actor.h"
#include "ps2_menu.h"

typedef ModelPart SelectionPart;

typedef struct {
    unsigned char _pad_00[196];
    SelectionPart *parts[2];
} SelectionObject;


typedef struct {
    unsigned char _pad_00[20];
    signed char phase;
    unsigned char _pad_15[7];
    short timer;
    short layout;
    short count;
    unsigned char _pad_22[6];
    Vec3 position;
    unsigned char _pad_34[12];
    Vec3 scale;
} ExitObject;

typedef struct {
    char pad0[4];
    unsigned char mode[6];
    char pad10[6];
    short vals[3];
} SelectionState;


typedef struct {
    char pad0[73];
    signed char character;
    char pad74[12];
    signed char option_slot;
    char pad87[3];
    signed char state[2];
    char pad92[4];
    short wait[2];
    char pad100[29];
    signed char last_choice;
    signed char choice;
    unsigned char choice_bits;
    signed char options[20];
} SelectionSlot;


typedef struct {
    signed char id, active, enabled, mode, index;
} EntrySlot;

typedef struct {
    short unknown, timer, a, b;
} SlotCounters;
typedef struct {
    char pad0[6];
    signed char phase, pending;
    char pad8[6];
    SlotCounters counters[1];
} SlotTimerState;

typedef struct {
    int init;
    int param;
    signed char kind;
    char pad9[3];
    int model;
} StageObjectDef;

typedef struct {
    char pad0;
    signed char owner;
    signed char kind;
    char pad3;
    int param;
    char pad8[160];
    unsigned char visible;
    unsigned char lit;
    char pad170[2];
    short fade;
} StageObject;


extern GamePlayer player_table[];
extern SelectionObject *selection_object_slots[];
extern SelectionSlot player_selection_slots[];
extern SelectionState scene_state;
extern GameState game_state;
extern MenuPad player_pad_inputs[];
extern EntrySlot selection_entry_slots[8];
extern StageControl stage_control;
extern Vec3 selection_lift_offsets[];
extern Vec3 selection_lift_velocities[];
extern Vec3 selection_lift_accels[];
typedef struct {
    unsigned char slot[8][4];
} Formation;
extern const Formation *selection_lift_formations[];
extern const float *selection_lift_slot_x_offsets[];
extern const int selection_default_player_kinds[];
typedef struct {
    signed char next[16][4];
} Chart;
extern const Chart selection_pick_cursor_chart;
extern const Chart selection_pick_cursor_chart_unlock1;
extern const Chart selection_pick_cursor_chart_unlock2;
extern const float selection_pick_near_clip;
extern const float selection_pick_far_clip;
extern Vec3 selection_pick_world_position;
extern StageObjectDef selection_stage_object_defs[];
extern int selection_stage_object_count[];
extern int data_0c241c30[];
extern int common_model_bank;
extern unsigned char scene_state_mode4[];
extern unsigned char scene_state_mode5[];
extern unsigned char requested_player_mask;
extern unsigned char last_requesting_player_bit;
extern unsigned char active_player_mask;
extern unsigned char continue_player_mask;
extern signed char hidden_character_unlock_level;
extern signed char game_mode;
extern signed char data_0c5429cb;
extern signed char selection_team_present_mask;
extern signed char round_entry_phase;
extern signed char selection_team_rule;
extern int selection_pick_timer;
extern void collision_body_config_set(ExitObject *, int, int, int, int, int, int, int);
extern void audio_send_indexed_command_pair(int, int);
extern void vib_players_start_pattern_ungated(int);
extern void object_destroy_and_unlink(void *);
extern void player_hud_marker_spawn(void);
extern void camera_all_slots_apply_shake(int);
extern void vmu_player_prefs_clear(int);
extern int rand(void);
extern void audio_play_player_sound(int, int);
extern void screen_fade_clear(void);
extern void object_system_reset_all(void);
extern void resource_scene_bank_dispatch(int);
extern void audio_stop_driver_and_clear_fades(void);
extern void sound_load_primary_voice_banks(int, int, int, int, int);
extern void camera_apply_command_variant(int, int);
extern void stage_store_world_position(Vec3 *);
extern void stage_light_fog_apply_scene_mode(int, int);
extern int menu_spawn_lower_status_label(void);
extern void collision_stage_cache_build_thunk(void);
extern int model_bank_get_part_count(int, int);
extern StageObject *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(StageObject *, int, int);
extern void adxt_play_track_from_index(int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void result_clock_banner_slide_spawn(void);
extern void result_countdown_banner_models_spawn(void);
extern void vmu_slot_refresh_readiness(void);
extern unsigned char vmu_slot_state[4];
extern void player_set_present_mask(int);
extern void player_init_present_slots(void);
extern void actor_set_action(GamePlayer *, int, int);
extern void select_mode_banner_spawn(int);
void selection_frame_update_world_scene(void);
extern unsigned char player_request_seen_mask;
#define ram_retry_flag continue_player_mask
#define ram_seen_mask player_request_seen_mask
extern void screen_fade_out_start(int, int, int);
extern void result_countdown_banner_slide_spawn(void);
extern void result_countdown_digits_spawn(void);
extern void round_resolve_winning_choice(void);
void selection_player_pick_begin(int);

/* register: SHCMDL adds 0xFFFF to p's colouring weight (34 -> 65569, 0x41adc0).
 * The interferer-mean term then pushes every neighbour's priority to about -3000..-11000,
 * and that reorder gives the original callee-saved colouring (without it: cost 227). */
void selection_lift_platform_update(register ExitObject *p)
{
    int i;
    int n;
    const Formation *table;
    const float *offsets;
    GamePlayer *actor;
    unsigned char *state;

    switch (p->phase) {
    case 0:
        collision_body_config_set(p, 3, 42, 1, 64, 0, 0, 15);
        p->scale.x = 1.0f;
        p->scale.y = 1.0f;
        p->scale.z = 1.0f;
        p->position.y += 4500.0f;
        p->phase++;
        break;
    case 1:
        if ((state = scene_state_mode4)[1] != 2)
            return;
        if (state[2] != 3)
            return;
        for (i = 0; i < 4; i++) {
            selection_lift_offsets[i].x = 0.0f;
            selection_lift_offsets[i].y = 0.0f;
            selection_lift_offsets[i].z = 0.0f;
            selection_lift_velocities[i].x = 0.0f;
            selection_lift_velocities[i].y = 33.0f;
            selection_lift_velocities[i].z = 0.0f;
            selection_lift_accels[i].x = 0.0f;
            selection_lift_accels[i].y = -1.0f;
            selection_lift_accels[i].z = 0.0f;
        }
        n = -1;
        for (i = 0; i < 4; i++) {
            if (active_player_mask & (1 << i))
                n++;
        }
        p->layout = rand() % n;
        p->count = n;
        p->timer = 0;
        p->phase++;
        break;
    case 2:
        table = selection_lift_formations[p->count];
        offsets = selection_lift_slot_x_offsets[p->count];
        for (i = 0; i < 4; i++) {
            selection_lift_offsets[i].x += selection_lift_velocities[i].x;
            selection_lift_offsets[i].y += selection_lift_velocities[i].y;
            selection_lift_offsets[i].z += selection_lift_velocities[i].z;
            selection_lift_velocities[i].x += selection_lift_accels[i].x;
            selection_lift_velocities[i].y += selection_lift_accels[i].y;
            selection_lift_velocities[i].z += selection_lift_accels[i].z;
            actor = &player_table[i];
            actor->position.x =
                selection_lift_offsets[i].x +
                selection_object_slots[actor->kind]->parts[0]->position.x +
                (p->position.x + offsets[table->slot[p->layout][i]] -
                 selection_object_slots[actor->kind]->parts[0]->position.x - 100.0f) *
                    p->timer / 60.0f +
                100.0f;
            actor->position.y =
                selection_lift_offsets[i].y +
                selection_object_slots[actor->kind]->parts[0]->position.y +
                (p->position.y - selection_object_slots[actor->kind]->parts[0]->position.y) *
                    p->timer / 60.0f;
            actor->position.z =
                selection_lift_offsets[i].z +
                selection_object_slots[actor->kind]->parts[0]->position.z +
                (p->position.z - selection_object_slots[actor->kind]->parts[0]->position.z) *
                    p->timer / 60.0f;
        }
        if (++p->timer < 60)
            return;
        p->phase++;
        break;
    case 3:
        if (scene_state_mode5[0] != 3)
            return;
        p->timer = 30;
        p->phase++;
        break;
    case 4:
        if (--p->timer)
            return;
        audio_send_indexed_command_pair(9, 0);
        vib_players_start_pattern_ungated(29);
        p->timer = 147;
        p->phase++;
        break;
    case 5:
        p->position.y += -30.0f;
        for (i = 0; i < 4; i++) {
            player_table[i].position.y = p->position.y + 100.0f;
        }
        if (--p->timer)
            return;
        round_entry_phase = 1;
        player_hud_marker_spawn();
        camera_all_slots_apply_shake(data_0c241c30[0]);
        audio_send_indexed_command_pair(10, 0);
        audio_send_indexed_command_pair(11, 0);
        vib_players_start_pattern_ungated(30);
        p->phase++;
        break;
    case 6:
        break;
    default:
        object_destroy_and_unlink(p);
        return;
    }
}

void selection_player_pick_begin(int index)
{
    GamePlayer *actor = &player_table[index];

    if (requested_player_mask & (1 << index)) {
        if (continue_player_mask & (1 << index)) {
            actor->kind = player_selection_slots[index].character;
        } else {
            actor->kind = selection_default_player_kinds[index];
            vmu_player_prefs_clear(index);
        }
        selection_pick_timer = 1259;
        player_selection_slots[index].state[0]++;
        player_selection_slots[index].state[1] = 0;
    } else if (!(active_player_mask & (1 << index))) {
        actor->kind = selection_default_player_kinds[index];
    }
}

void selection_player_pick_cursor_update(int player)
{
    GamePlayer *actor = &player_table[player];
    const Chart *table;

    switch (hidden_character_unlock_level) {
    case 0:
        table = &selection_pick_cursor_chart;
        break;
    case 1:
        table = &selection_pick_cursor_chart_unlock1;
        break;
    case 2:
        table = &selection_pick_cursor_chart_unlock2;
        break;
    }
    if (player_pad_inputs[player].press0 & 0x2000) {
        actor->kind = table->next[actor->kind][0];
        audio_play_player_sound(player, 1);
    }
    if (player_pad_inputs[player].press0 & 0x1000) {
        actor->kind = table->next[actor->kind][1];
        audio_play_player_sound(player, 1);
    }
    if (player_pad_inputs[player].press0 & 0x800) {
        actor->kind = table->next[actor->kind][2];
        audio_play_player_sound(player, 1);
    }
    if (player_pad_inputs[player].press0 & 0x400) {
        actor->kind = table->next[actor->kind][3];
        audio_play_player_sound(player, 1);
    }
    if (player_selection_slots[player].wait[0]) {
        if (--player_selection_slots[player].wait[1] == 0) {
            player_selection_slots[player].wait[1] = 60;
            player_selection_slots[player].wait[0]--;
        }
    }
    if ((player_pad_inputs[player].press0 & 0x200) || (player_pad_inputs[player].press0 & 0x80) ||
        (player_pad_inputs[player].press0 & 0x100) || selection_pick_timer == 0) {
        player_selection_slots[player].state[0]++;
        player_selection_slots[player].state[1] = 0;
        game_state.prev_entry_mask = game_state.entry_mask;
        game_state.entry_mask |= 1 << player;
        player_selection_slots[player].character = player_table[player].kind;
        audio_play_player_sound(player, 2);
    }
}

void selection_player_pick_finish(int player)
{
    requested_player_mask ^= 1 << player;
    active_player_mask |= 1 << player;
    game_state.joined_mask |= 1 << player;
    game_state.toggle_mask ^= 1 << player;
}

void selection_player_pick_step(int player)
{
    switch (player_selection_slots[player].state[0]) {
    case 0:
        selection_player_pick_begin(player);
    case 1:
        selection_player_pick_cursor_update(player);
        break;
    default:
        selection_player_pick_finish(player);
        break;
    }
}

void selection_pick_scene_setup(void)
{
    int i;
    int kind;
    StageObject *object;

    game_state.entry_count = 4;
    game_state.join_mask = 15;
    screen_fade_clear();
    object_system_reset_all();
    resource_scene_bank_dispatch(4);
    audio_stop_driver_and_clear_fades();
    sound_load_primary_voice_banks(10, -1, -1, -1, -1);
    camera_apply_command_variant(32, 0);
    stage_store_world_position(&selection_pick_world_position);
    stage_light_fog_apply_scene_mode(1, 0);
    if (((kind = game_mode) == 0 || kind == 4 || kind == 2) && data_0c5429cb)
        menu_spawn_lower_status_label();
    game_state.stage = 10;
    game_state.position_set = 0;
    stage_control.camera_a = selection_pick_near_clip;
    stage_control.camera_b = selection_pick_far_clip;
    collision_stage_cache_build_thunk();
    for (i = 0; i < 4; i++) {
        if ((kind = player_table[i].kind) == 12 || kind == 13 || kind >= 16)
            player_table[i].kind = selection_default_player_kinds[i];
    }
    for (i = 0; i < selection_stage_object_count[0]; i++) {
        if ((object = object_create_with_initializer(
                 selection_stage_object_defs[i].init, 0,
                 model_bank_get_part_count(selection_stage_object_defs[i].model,
                                           common_model_bank))) != 0) {
            object->owner = -1;
            object->param = selection_stage_object_defs[i].param;
            object->kind = selection_stage_object_defs[i].kind;
            model_bank_bind_object_parts(object, selection_stage_object_defs[i].model,
                                         common_model_bank);
            object->visible = 1;
            object->fade = 15;
            object->lit = 1;
        }
    }
    game_state.entry_mask = game_state.joined_mask = 0;
    scene_state.mode[2]++;
    scene_state.mode[3] = 0;
}

void selection_pick_scene_run(void)
{
    int i;

    switch (scene_state.mode[3]) {
    case 0:
        for (i = 0; i < 4; i++)
            player_selection_slots[i].state[0] = 0;
        adxt_play_track_from_index(0);
        adxt_ramp_preset_zero_to_one(1, 0);
        scene_state.vals[0] = 120;
        scene_state.mode[3]++;
        break;
    case 1:
        if (--scene_state.vals[0])
            return;
        selection_pick_timer = 1259;
        result_clock_banner_slide_spawn();
        result_countdown_banner_models_spawn();
        audio_send_indexed_command_pair(8, 0);
        scene_state.mode[3]++;
        break;
    case 2:
        if (requested_player_mask & 1)
            selection_player_pick_step(0);
        if (requested_player_mask & 2)
            selection_player_pick_step(1);
        if (requested_player_mask & 4)
            selection_player_pick_step(2);
        if (requested_player_mask & 8)
            selection_player_pick_step(3);
        selection_pick_timer--;
        if (requested_player_mask)
            return;
        adxt_ramp_preset_one_to_zero(60, 0);
        scene_state.mode[1]++;
        scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
        break;
    case 3:
        if (--scene_state.vals[0])
            return;
        scene_state.mode[3]++;
        break;
    default:
        scene_state.mode[2]++;
        scene_state.mode[3] = 0;
        return;
    }
}

void selection_pick_scene_finish(void)
{
    scene_state.mode[1]++;
    scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
}

void selection_pick_frame_tick(void)
{
    vmu_slot_state[0] = vmu_slot_state[1] = vmu_slot_state[2] = vmu_slot_state[3] = 0;
    vmu_slot_refresh_readiness();
    switch (scene_state.mode[2]) {
    case 0:
        selection_pick_scene_setup();
    case 1:
        selection_pick_scene_run();
        break;
    default:
        selection_pick_scene_finish();
        break;
    }
    selection_frame_update_world_scene();
}

void selection_slots_step_begin(void)
{
    scene_state.vals[0] = 60;
    scene_state.mode[2]++;
}

void selection_frame_advance_slots(void)
{
    SlotTimerState *state = (SlotTimerState *)&scene_state;
    int i;

    if ((--state->counters[0].timer) == 0) {
        state->counters[0].timer = 1800;
        state->counters[0].a = (state->counters[0].b = 0);
        state->phase += 1;
        state->pending = 0;
        for (i = 0; i < 8; i++) {
            EntrySlot *slot = &selection_entry_slots[i];
            slot->id = i;
            slot->active = (i < 4) ? (1) : (0);
            slot->enabled = ((1 << i) & active_player_mask) ? (0) : (1);
            slot->mode = (i < 4) ? player_table[i].kind : (0);
            slot->index = i;
        }
    }
}

void selection_team_slots_edit(void)
{
    EntrySlot *entry_slots;
    int i;
    int player; /* never assigned in the original: the pad row below is indexed by whatever value the register holds */

    /* The comma copy places the f7f8 load after 541f3c's, in the same statement (original pool/prologue order). */
    entry_slots = selection_entry_slots, scene_state.mode[2]++;
    game_state.count = scene_state.mode[3] = 0;
    game_state.entry_count = 0;
    game_state.join_mask = 0;
    for (i = 0; i < 8; i++) {
        if (entry_slots[i].active) {
            EntrySlot *slot = &entry_slots[i];

            game_state.masks[slot->index] |= 1 << slot->id;
            game_state.entry_count++;
            game_state.join_mask |= 1 << i;
            player_table[i].kind = slot->mode;
        }
        if (i < 4)
            /* unary + keeps SHC from reusing the slot address: the original recomputes it here */
            player_table[i].busy = entry_slots[+i].enabled ? 1 : 0;
    }
    for (i = 0; i < 8; i++) {
        if (game_state.masks[i])
            game_state.count++;
    }
    for (i = 0; i < 4; i++)
        player_table[i].team = entry_slots[i].index;
    if (player_pad_inputs[player].held0 & 0x200) {
        switch (scene_state.vals[1]) {
        case 0:
            if (player_pad_inputs[player].press0 & 0xc00)
                entry_slots[scene_state.vals[2]].active ^= 1;
            break;
        case 1:
            if (player_pad_inputs[player].press0 & 0xc00)
                entry_slots[scene_state.vals[2]].enabled ^= 1;
            break;
        case 2:
            if (player_pad_inputs[player].press0 & 0x400) {
                if (++entry_slots[scene_state.vals[2]].mode > 15)
                    entry_slots[scene_state.vals[2]].mode = 0;
            } else if (player_pad_inputs[player].press0 & 0x800) {
                if (--entry_slots[scene_state.vals[2]].mode < 0)
                    entry_slots[scene_state.vals[2]].mode = 15;
            }
            break;
        case 3:
            if (player_pad_inputs[player].press0 & 0x400) {
                if (++entry_slots[scene_state.vals[2]].index > game_state.entry_count - 1)
                    entry_slots[scene_state.vals[2]].index = 0;
            } else if (player_pad_inputs[player].press0 & 0x800) {
                if (--entry_slots[scene_state.vals[2]].index < 0)
                    entry_slots[scene_state.vals[2]].index = game_state.entry_count - 1;
            }
            break;
        }
    } else {
        if (player_pad_inputs[player].press0 & 0x400) {
            if (++scene_state.vals[1] > 3)
                scene_state.vals[1] = 0;
        } else if (player_pad_inputs[player].press0 & 0x800) {
            if (--scene_state.vals[1] < 0)
                scene_state.vals[1] = 3;
        }
        if (player_pad_inputs[player].press0 & 0x2000) {
            if (--scene_state.vals[2] < 0)
                scene_state.vals[2] = 7;
        } else if (player_pad_inputs[player].press0 & 0x1000) {
            if (++scene_state.vals[2] > 7)
                scene_state.vals[2] = 0;
        }
    }
}

void selection_team_players_place(void)
{
    int i;

    player_set_present_mask(active_player_mask & selection_team_present_mask);
    resource_scene_bank_dispatch(5);
    player_init_present_slots();
    for (i = 0; i < 4; i++) {
        if (player_table[i].present) {
            actor_set_action(&player_table[i], 23, 16);
            player_table[i].position.x =
                selection_object_slots[player_table[i].kind]->parts[0]->position.x;
            player_table[i].position.y =
                selection_object_slots[player_table[i].kind]->parts[0]->position.y;
            player_table[i].position.z =
                selection_object_slots[player_table[i].kind]->parts[0]->position.z;
            player_table[i].velocity.x = 0.0f;
            player_table[i].velocity.y = 0.0f;
            player_table[i].velocity.z = 0.0f;
            player_table[i].acceleration.x = 0.0f;
            player_table[i].acceleration.y = 0.0f;
            player_table[i].acceleration.z = 0.0f;
        }
    }
    round_entry_phase = 0;
    camera_apply_command_variant(32, 11);
    scene_state.vals[0] = 90;
    scene_state.mode[2]++;
    scene_state.mode[3] = 0;
}

void selection_team_versus_mode_check(void)
{
    int i;
    int count;

    if (--scene_state.vals[0] == 0) {
        count = 0;
        for (i = 0; i < 4; i++) {
            if ((1 << i) & active_player_mask)
                count++;
        }
        if (count == 2) {
            if (game_mode == 0) {
                selection_team_rule = 0;
                select_mode_banner_spawn(0);
                scene_state.vals[0] = 1800;
                scene_state.mode[2]++;
                scene_state.mode[3] = 0;
            }
            if (game_mode == 4) {
                selection_team_rule = 1;
                scene_state.mode[2]++;
                scene_state.mode[2]++;
                scene_state.mode[3] = 0;
            }
        } else {
            scene_state.mode[2]++;
            scene_state.mode[2]++;
            scene_state.mode[3] = 0;
        }
    }
}

void selection_team_rule_choice_poll(void)
{
    int i;
    int player;
    int buttons;

    if (--scene_state.vals[0] == 0) {
        scene_state.mode[2]++;
        scene_state.mode[3] = 0;
        return;
    }
    for (i = 0; i < 4; i++) {
        if ((1 << i) & last_requesting_player_bit)
            player = i;
    }
    if (player_pad_inputs[player].press0 & 0x2000) {
        selection_team_rule = 0;
        audio_play_player_sound(player, 1);
    }
    if (player_pad_inputs[player].press0 & 0x1000) {
        selection_team_rule = 1;
        audio_play_player_sound(player, 1);
    }
    if (!(player_pad_inputs[player].held0 & 0x200) && !(player_pad_inputs[player].held0 & 0x80) &&
        !(player_pad_inputs[player].held0 & 0x100))
        return;
    audio_play_player_sound(player, 2);
    scene_state.mode[2]++;
    scene_state.mode[3] = 0;
}

void selection_team_scene_finish(void)
{
    scene_state.mode[1]++;
    scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
}

void selection_team_frame_tick(void)
{
    vmu_slot_state[0] = vmu_slot_state[1] = vmu_slot_state[2] = vmu_slot_state[3] = 0;
    vmu_slot_refresh_readiness();
    switch (scene_state.mode[2]) {
    case 0:
        selection_slots_step_begin();
    case 1:
        selection_frame_advance_slots();
        break;
    case 2:
        selection_team_slots_edit();
        break;
    case 3:
        selection_team_players_place();
        break;
    case 4:
        selection_team_versus_mode_check();
        break;
    case 5:
        selection_team_rule_choice_poll();
        break;
    default:
        selection_team_scene_finish();
        break;
    }
    selection_frame_update_world_scene();
}

void selection_frame_dispatch_player_mode(void)
{
    int count;
    int i;
    count = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & active_player_mask)
            count++;
    }

    if (count == 1) {
        game_state.score_hidden = 0;
        if (ram_retry_flag) {
            game_state.transition = 2;
            camera_apply_command_variant(32, 1);
            screen_fade_out_start(-1, 0, 90);
            game_state.retry_transition = 1;
            scene_state.vals[1] = game_state.limit;
            scene_state.mode[2]++;
            scene_state.mode[2]++;
            scene_state.mode[3] = 0;
        } else {
            game_state.transition = 1;
            adxt_play_track_from_index(1);
            adxt_ramp_preset_zero_to_one(1, 0);
            camera_apply_command_variant(32, 1);
            result_countdown_banner_slide_spawn();
            result_countdown_digits_spawn();
            scene_state.vals[0] = 1200;
            scene_state.vals[1] = game_state.limit;
            scene_state.mode[2]++;
            scene_state.mode[3] = 0;
            game_state.difficulty = 0;
            for (i = 0; i < 4; i++)
                player_selection_slots[i].choice = -1;
        }
    } else if (count == 2) {
        if (game_state.score_hidden) {
            game_state.transition = 1;
            adxt_play_track_from_index(1);
            adxt_ramp_preset_zero_to_one(1, 0);
            camera_apply_command_variant(32, 1);
            result_countdown_banner_slide_spawn();
            result_countdown_digits_spawn();
            scene_state.vals[0] = 1200;
            scene_state.vals[1] = game_state.limit;
            scene_state.mode[2]++;
            scene_state.mode[3] = 0;
        } else if (!(ram_seen_mask & active_player_mask)) {
            game_state.transition = 1;
            adxt_play_track_from_index(1);
            adxt_ramp_preset_zero_to_one(1, 0);
            camera_apply_command_variant(32, 1);
            result_countdown_banner_slide_spawn();
            result_countdown_digits_spawn();
            scene_state.vals[0] = 1200;
            scene_state.vals[1] = game_state.limit;
            scene_state.mode[2]++;
            scene_state.mode[3] = 0;
            game_state.difficulty = 0;
            for (i = 0; i < 4; i++)
                player_selection_slots[i].choice = -1;
        } else {
            ram_seen_mask |= active_player_mask;
            game_state.transition = 2;
            camera_apply_command_variant(32, 1);
            screen_fade_out_start(-1, 0, 90);
            game_state.retry_transition = 1;
            round_resolve_winning_choice();
            scene_state.vals[1] = game_state.limit;
            scene_state.mode[2]++;
            scene_state.mode[2]++;
            scene_state.mode[3] = 0;
        }
    } else if (count == 3 || count == 4) {
        game_state.score_hidden = 1;
        game_state.transition = 1;
        adxt_play_track_from_index(1);
        adxt_ramp_preset_zero_to_one(1, 0);
        camera_apply_command_variant(32, 1);
        result_countdown_banner_slide_spawn();
        result_countdown_digits_spawn();
        scene_state.vals[0] = 1200;
        scene_state.vals[1] = game_state.limit;
        scene_state.mode[2]++;
        scene_state.mode[3] = 0;
    }
    ram_retry_flag = 0;
}


extern SelectScreenObject *select_pedestal_slots[];
extern unsigned char vmu_slot_state[4];
extern float math_signed_sqrt(float);
extern int rand(void);
extern void audio_play_flat_effect(int);
extern void vmu_slot_refresh_readiness(void);
void selection_frame_poll_target_choice(void);
void selection_frame_commit_choice_delay(void);
void selection_frame_update_world_scene(void);


void selection_frame_poll_target_choice(void)
{
    int i, j, choice;

    switch (scene_state.mode[3]) {
    case 0:
        choice = -1;
        for (i = 0; i < 4; i++) {
            if (player_table[i].present) {
                for (j = 0; j < 5; j++) {
                    SelectScreenObject *t = select_pedestal_slots[j];
                    if (300.0f >
                            math_signed_sqrt((player_table[i].position.x - t->position.x) *
                                                 (player_table[i].position.x - t->position.x) +
                                             (player_table[i].position.z - t->position.z) *
                                                 (player_table[i].position.z - t->position.z)) &&
                        choice == -1) {
                        choice = j;
                        actor_set_action(&player_table[i], 23, 17);
                    }
                }
            }
        }
        if (--scene_state.vals[0] == 0)
            choice = rand() % 5;
        if (choice != -1) {
            scene_state.vals[1] = choice;
            ram_seen_mask |= active_player_mask;
            game_state.phase = 0;
            audio_play_flat_effect(203);
            camera_apply_command_variant(32, scene_state.vals[1] + 2);
            screen_fade_out_start(-1, 0, 90);
            game_state.retry_transition = 1;
            scene_state.mode[3]++;
        }
        break;
    case 1:
        if (!game_state.difficulty && !game_state.score_hidden) {
            if (scene_state.vals[1] < 2) {
                game_state.choice_bits &= ~(1 << game_state.difficulty);
                for (i = 0; i < 4; i++) {
                    if ((1 << i) & active_player_mask)
                        player_selection_slots[i].choice_bits &= ~(1 << game_state.difficulty);
                }
            } else {
                game_state.choice_bits |= 1 << game_state.difficulty;
                for (i = 0; i < 4; i++) {
                    if ((1 << i) & active_player_mask)
                        player_selection_slots[i].choice_bits |= 1 << game_state.difficulty;
                }
            }
        }
        scene_state.mode[2]++;
        scene_state.mode[3] = 0;
        break;
    }
}

void selection_frame_commit_choice_delay(void)
{
    int i;

    switch (scene_state.mode[3]) {
    case 0:
        game_state.limit = scene_state.vals[1];
        if (!game_state.score_hidden)
            game_state.last_option = game_state.limit;
        if (!game_state.score_hidden) {
            for (i = 0; i < 4; i++) {
                if (player_table[i].present) {
                    player_selection_slots[i].option_slot = game_state.difficulty;
                    player_selection_slots[i].options[player_selection_slots[i].option_slot] =
                        player_selection_slots[i].last_choice = game_state.limit;
                }
            }
        }
        scene_state.vals[2] = 90;
        scene_state.mode[3]++;
    case 1:
        if (--scene_state.vals[2] > 0)
            break;
        scene_state.mode[3]++;
        break;
    default:
        scene_state.mode[1] = 4;
        scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
        break;
    }
}

void selection_frame_tick(void)
{
    vmu_slot_state[0] = vmu_slot_state[1] = vmu_slot_state[2] = vmu_slot_state[3] = 0;
    vmu_slot_refresh_readiness();
    switch (scene_state.mode[2]) {
    case 0:
        selection_frame_dispatch_player_mode();
    case 1:
        selection_frame_poll_target_choice();
        break;
    default:
        selection_frame_commit_choice_delay();
        break;
    }
    selection_frame_update_world_scene();
}

extern void player_input_frame_update(void);
extern void object_list_update_all(int);
extern void anim_compose_all_player_channels(void);
extern void anim_list_compose_model_channels(int);
extern void anim_compose_scene_root_channels(void);
extern void collision_frame_groups_rebuild(void);
extern void collision_scan_attack_entry(void);
extern void collision_world_frame_update(void);
extern void anim_blend_active_player_poses(void);
extern void anim_blend_object_list_poses(int);

void selection_frame_update_world_scene(void)
{
    game_state.frame++;
    player_input_frame_update();
    object_list_update_all(2);
    object_list_update_all(1);
    object_list_update_all(5);
    object_list_update_all(6);
    object_list_update_all(8);
    anim_compose_all_player_channels();
    anim_list_compose_model_channels(2);
    anim_list_compose_model_channels(1);
    anim_compose_scene_root_channels();
    anim_list_compose_model_channels(5);
    anim_list_compose_model_channels(6);
    anim_list_compose_model_channels(8);
    collision_frame_groups_rebuild();
    collision_scan_attack_entry();
    collision_world_frame_update();
    anim_blend_active_player_poses();
    anim_blend_object_list_poses(2);
    anim_blend_object_list_poses(1);
    anim_blend_object_list_poses(5);
    anim_blend_object_list_poses(6);
    anim_compose_all_player_channels();
    anim_list_compose_model_channels(2);
    anim_list_compose_model_channels(1);
}
