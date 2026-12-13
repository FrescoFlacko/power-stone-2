/* @unit 0c0dc784-0c0dd0e8 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_actor.h"
typedef struct {
    char pad0[40];
    float x;
} Anchor;
typedef struct {
    char pad0[20];
    signed char mode, phase, sub, step, choice;
    char pad19[3];
    short timer;
    short subtimer;
    short index, flags;
    char pad24[0xa8 - 0x24];
    signed char enabled;
    char padA9[0xc0 - 0xa9];
    int counter;
    char padC4[0x41c - 0xc4];
    Anchor *anchor[1];
    char pad420[0x45c - 0x420];
    struct {
        char pad[21];
        signed char state;
    } * child;
    char pad460[0x620 - 0x460];
    signed char ready;
    char pad621[0x6f0 - 0x621];
    Vec3 spawn[4];
    float f720;
    float f724;
} Stage;
typedef struct {
    float x;
    int kind;
    int reps;
} PickupRow;
typedef struct {
    float *zs;
    int count;
} PickupKind;
typedef struct {
    void *list;
    int count;
} SpawnEntry;
typedef struct {
    float x;
    Vec3 pos;
    char filter[32];
} ItemRow;

extern GameState game_state;
extern Stage stage_control;
extern Anchor *stage_anchor_objects;
extern signed char stage_area;
extern short stage_control_spawn_count;
#define stage_control_spawn_count ((char *)&stage_control_spawn_count) /* this unit's view */
extern Vec3 stage_player_spawn_points[][4];
extern short stage_spawn_drop_delays[];
extern GamePlayer player_table[];
extern PickupRow stage_pickup_rows[];
extern PickupKind stage_pickup_row_kinds[];
extern int stage_pickup_row_kind_counts[];
extern float stage_segment_bound_720[];
extern float stage_segment_bound_724[];
extern int stage_segment_phase_durations[];
extern unsigned int stage_background_colors[][3][3];
extern SpawnEntry stage_segment_object_lists[];
extern ItemRow stage_segment_item_drops[];

extern int rand(void);
extern void actor_set_action(GamePlayer *, int, int);
extern void stage_item195_pickup_spawn(Vec3 *);
extern void adxt_play_track_from_grid(int, int);
extern void stage_store_world_position(const unsigned int *);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_slots_set_script_limits(int, int, int);
extern void camera_apply_actor_reference_preset(Anchor *);
extern int stage_spawn_object_list(void *, char *, int);
extern void stage_item_pool_add_kind_range(int, int);
extern int round_is_active_stage_three(void);
extern void audio_send_indexed_command_pair(int, int);
extern void audio_fade_banked_sound(int, int, int);
extern void vib_players_start_pattern(int);
extern void camera_apply_command_variant(int, int);
extern void player_audio_trigger_round_cues(void);
extern void stage_item_pool_clear_slots(void);
extern void camera_all_slots_start_shake(int, int, int, int, int);
extern int item_table_pick_filtered_id(char *);
extern int item_spawn_by_type(int, int, int, Vec3 *, int);
extern void camera_broadcast_current_view_preset(void);

void stage_init_player_spawn_points(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        stage_control.spawn[i] = stage_player_spawn_points[game_state.position_set][i];
        if (game_state.position_set == 1 && stage_control.anchor[0])
            stage_control.spawn[i].x += stage_control.anchor[0]->x;
    }
}

void stage_place_players_at_spawns(int launch)
{
    int order[4], i, a, b, t;
    GamePlayer *p;
    for (i = 0; i < 4; i++)
        order[i] = i;
    for (i = 0; i < 10; i++) {
        a = rand() % 4;
        b = rand() % 4;
        t = order[a];
        order[a] = order[b];
        order[b] = t;
    }
    for (i = 0; i < 4; i++) {
        player_table[order[i]].position = stage_control.spawn[i];
    }
    if (launch == 1)
        for (i = 0; i < 4; i++) {
            p = &player_table[order[i]];
            if (p->present) {
                p->position.y += 1600.0f;
                p->position.x -= 1200.0f;
                actor_set_action(p, 23, 13);
                p->timer = stage_spawn_drop_delays[i];
                p->velocity.y = 0.0f;
                p->acceleration.y = -2.0f;
            }
        }
}

int stage_find_fallen_player_index(void)
{
    int i;
    for (i = 0; i < 4; i++)
        if (-1500.0f > player_table[i].position.y)
            return i;
    return -1;
}

typedef struct {
    char pad0[21];
    signed char phase, sub, step;
    char pad18[6];
    short subtimer;
    char pad20[0x41c - 0x20];
    Anchor *anchor;
    char pad420[0x720 - 0x420];
    float f720, f724;
} StageState;
void stage_spawn_next_pickup_row(void)
{
    PickupRow *const table = stage_pickup_rows;
    StageState *const state = (StageState *)&stage_control;
    int repetitions, kind, count, i;
    register int j;
    Vec3 position;
    PickupRow *entry = &table[state->step];
    struct {
        PickupRow *p;
    } row;
    if (state->anchor->x < entry->x - 2500.0f)
        return;
    repetitions = entry->reps;
    if (repetitions < 0)
        repetitions = -repetitions;
    row.p = entry;
    kind = entry->kind;
    count = stage_pickup_row_kinds[kind].count;
    for (i = 0; i < count; i++) {
        position.y = -9950.0f;
        position.x = table[state->step].x;
        position.z = stage_pickup_row_kinds[table[state->step].kind].zs[i];
        for (j = 0; j < repetitions; j++) {
            stage_item195_pickup_spawn(&position);
            position.y += 100.0f;
            if (kind == 4) {
                if (j & 1)
                    position.z += 50.0f;
                else
                    position.z -= 50.0f;
            }
        }
    }
    state->step++;
}

void stage_apply_segment_mode(int mode)
{
    game_state.position_set = mode;
    stage_control.f720 = stage_segment_bound_720[mode];
    stage_control.f724 = stage_segment_bound_724[mode];
    stage_control.subtimer = 0;
    if (stage_control.phase != 14)
        adxt_play_track_from_grid(game_state.stage, game_state.position_set);
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
}

void stage_place_players_for_mode(void)
{
    stage_place_players_at_spawns(stage_area);
}

void stage_apply_segment_camera(int arg)
{
    signed char flag = game_state.flag;
    switch (game_state.position_set) {
    case 0:
        if (flag)
            camera_slots_set_script_limits(0x2000, 0x1000, arg);
        else
            camera_slots_set_script_limits(0x2000, 0x1000, arg);
        break;
    case 1:
        camera_apply_actor_reference_preset(stage_control.anchor[0]);
        break;
    case 2:
        if (flag)
            camera_slots_set_script_limits(0x2000, 0xe38, arg);
        else
            camera_slots_set_script_limits(0x2000, 0xe38, arg);
        break;
    }
}

void stage_apply_default_camera_transition(void)
{
    stage_apply_segment_camera(10);
}

int stage_spawn_segment_object_list(void)
{
    int ret = stage_spawn_object_list(stage_segment_object_lists[stage_area].list,
                                      stage_control_spawn_count,
                                      stage_segment_object_lists[stage_area].count);
    if (ret < 0)
        return -1;
    return 0;
}

void stage_tick_segment_progression(void)
{
    int i;
    switch (stage_control.mode) {
    case 0:
        stage_control.mode++;
        stage_control.counter = 0;
        stage_control.enabled = 0;
        stage_control.phase = 0;
    case 1:
        stage_init_player_spawn_points();
        switch (stage_control.phase) {
        case 0:
            stage_apply_segment_mode(0);
            stage_control.phase++;
        case 1:
            if (!stage_spawn_segment_object_list())
                return;
            stage_control.phase++;
            stage_control.timer = stage_segment_phase_durations[stage_control.phase];
            stage_place_players_for_mode();
            stage_item_pool_add_kind_range(0, 5);
            break;
        case 2:
            if (!round_is_active_stage_three())
                return;
            stage_control.phase++;
            stage_control.timer = stage_segment_phase_durations[stage_control.phase];
            stage_apply_default_camera_transition();
            break;
        case 3:
            if (stage_control.timer > 0)
                stage_control.timer--;
            if (stage_control.child->state != 7)
                return;
            stage_control.phase++;
            stage_control.timer = stage_segment_phase_durations[stage_control.phase];
            audio_send_indexed_command_pair(88, 0);
            audio_fade_banked_sound(88, 127, 180);
            break;
        case 4:
            if (--stage_control.timer <= 0) {
                stage_control.phase++;
                stage_control.timer = stage_segment_phase_durations[stage_control.phase];
                audio_fade_banked_sound(88, 50, 120);
            }
            if (game_state.frame % 15 == 0)
                vib_players_start_pattern(34);
            break;
        case 5:
        case 6:
            if (game_state.frame % 25 == 0)
                vib_players_start_pattern(34);
            if (stage_find_fallen_player_index() < 0)
                return;
            game_state.phase = 0;
            stage_control.ready = 1;
            stage_apply_segment_mode(1);
            stage_control.phase = 7;
            audio_fade_banked_sound(88, 0, 1);
            camera_apply_command_variant(25, 5);
            player_audio_trigger_round_cues();
            break;
        case 7:
            if (!stage_spawn_segment_object_list())
                return;
            stage_control.phase++;
            stage_control.sub = 0;
            stage_control.step = 0;
            stage_control.timer = stage_segment_phase_durations[stage_control.phase];
            stage_init_player_spawn_points();
            stage_place_players_for_mode();
            audio_fade_banked_sound(88, 127, 300);
            stage_item_pool_clear_slots();
            stage_control.index = 0;
            stage_control.flags = 0;
            player_audio_trigger_round_cues();
            break;
        case 8:
            switch (stage_control.sub) {
            case 0:
                if (--stage_control.timer <= 30) {
                    game_state.phase = 2;
                    stage_control.sub++;
                    camera_all_slots_start_shake(99, 10, 256, 1, 0);
                }
                if (stage_control.timer == stage_segment_phase_durations[stage_control.phase] - 40)
                    camera_all_slots_start_shake(3, 10, 8192, -1, 0);
                break;
            default:
                if (--stage_control.timer <= 0) {
                    stage_control.phase = 9;
                    stage_control.timer = stage_segment_phase_durations[stage_control.phase];
                    audio_fade_banked_sound(88, 64, 180);
                }
                break;
            }
        case 9:
            if (stage_control.anchor[0]->x >= stage_segment_item_drops[stage_control.index].x) {
                i = item_table_pick_filtered_id(
                    stage_segment_item_drops[stage_control.index].filter);
                item_spawn_by_type(i, 0, 0, &stage_segment_item_drops[stage_control.index].pos, -1);
                stage_control.index++;
            }
            stage_spawn_next_pickup_row();
            if (stage_control.anchor[0]->x >= 4000.0f) {
                stage_control.phase = 10;
                stage_control.sub = 0;
            }
            break;
        case 10:
            switch (stage_control.sub) {
            case 0:
                if (stage_control.anchor[0]->x < 4800.0f)
                    return;
                stage_control.sub++;
                camera_broadcast_current_view_preset();
                break;
            case 1:
                if (stage_control.anchor[0]->x < 5900.0f)
                    return;
                stage_control.phase = 11;
                stage_control.timer = stage_segment_phase_durations[stage_control.phase];
                audio_fade_banked_sound(88, 0, 120);
                break;
            }
            break;
        case 11:
            if (--stage_control.timer > 0 || !round_is_active_stage_three())
                return;
            stage_control.ready = 1;
            stage_control.phase = 12;
            stage_apply_segment_mode(2);
            camera_apply_command_variant(25, 6);
            game_state.phase = 0;
            player_audio_trigger_round_cues();
            break;
        case 12:
            if (!stage_spawn_segment_object_list())
                return;
            stage_control.phase++;
            stage_control.timer = stage_segment_phase_durations[stage_control.phase];
            stage_place_players_for_mode();
            game_state.phase = 2;
            stage_item_pool_add_kind_range(6, 11);
            for (i = 0; i < 4; i++) {
                GamePlayer *p = &player_table[i];
                if (p->present) {
                    if ((stage_control.flags & (1 << i)) == 0)
                        actor_set_action(p, 23, 11);
                    else
                        actor_set_action(p, 23, 12);
                }
            }
            player_audio_trigger_round_cues();
            stage_control.choice = game_state.frame & 3;
            break;
        case 13:
            break;
        case 14:
            stage_apply_segment_mode(game_state.position_set);
            stage_control.phase = 15;
        case 15:
            if (!stage_spawn_segment_object_list())
                return;
            stage_control.phase = 16;
            stage_item_pool_clear_slots();
            break;
        case 16:
            break;
        }
        break;
    }
}

void stage_two_item_setup_noop(void)
{
}
