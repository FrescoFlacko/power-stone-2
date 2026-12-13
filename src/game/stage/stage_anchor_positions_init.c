/* @unit 0c0e2cdc-0c0e33cc @fill 00 -extra=a=400 */
#include "ps2_stage_props.h"
#include "ps2_math.h"
#include "ps2_object.h"
#include "ps2_main_state.h"
typedef Vec3 Vector;
typedef ObjectPosition Obj;
typedef struct {
    char pad0[20];
    signed char state;
    signed char phase;
    signed char area;
    signed char prev_area;
    char pad24[4];
    short timer;
    short h30;
    char pad32[1020];
    Obj *objects[181];
    Vector anchors[4];
    float camera_a;
    float camera_b;
} Stage;
typedef struct {
    void *list;
    int limit;
} SpawnList;
typedef struct {
    char pad0[28];
    int **mesh;
} Model;
typedef struct {
    char pad0[16];
    Model models[65];
} ModelBank;
extern Stage stage_control;
extern GameState game_state;
extern signed char stage_area;
extern Vector stage_anchor_position_sets[][4];
extern int stage_anchor_area_sets[];
extern int stage_anchor_set_refs[][4];
extern const StageAreaPair stage_area_pair_table[];
extern int stage_anchor_object_indices[];
extern unsigned int stage_background_colors[][3][3];
extern SpawnList stage_anchor_round_object_lists[];
extern short stage_control_spawn_count;
extern int common_model_bank;
#define common_model_bank ((ModelBank *)common_model_bank) /* this unit's view */
typedef struct {
    char data[0x1bc];
} MeshScript;
extern MeshScript stage_anchor_uv_scroll_script;
extern unsigned int game_frame_counter;
extern char stage_anchor_uv_vertex_flags[];
extern int stage_anchor_uv_vertex_count;
extern short stage_anchor_intro_phase_times[];
extern void *stage_anchor_intro_camera_requests[];
extern void vector3_add(void *, void *, Vector *);
extern void stage_store_world_position(const unsigned int *);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_slots_set_script_limits(int, int, int);
extern int stage_spawn_object_list(void *list, short *count, int limit);
extern void mesh_shift_uv_with_wrap(void *, void *);
extern int mesh_stream_begin_edit(void *, void *);
extern int mesh_stream_next_record(void);
extern int mesh_stream_read_uv_pair(float *, float *);
extern int mesh_stream_write_uv_pair(float *, float *);
extern int rand(void);
extern void adxt_play_track_from_grid(int, int);
extern void audio_send_indexed_command_pair(int, int);
extern int round_is_active_stage_three(void);
extern void audio_fade_banked_sound(int, int, int);
extern void stage_three_drifting_prop_spawn(void);
extern void camera_all_slots_apply_request(void *);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void adxt_play_track_from_entry(int, int);
extern void stage_item_pool_clear_slots(void);

void stage_init_anchor_positions(void)
{
    long j;
    unsigned int off;
    int set, *refs, n;
    Obj *o;
    switch (stage_area) {
    case 0:
        set = stage_anchor_area_sets[stage_control.area];
        j = 0;
        refs = stage_anchor_set_refs[set];
        for (off = 0; off < 48u; off += 12) {
            *(Vector *)((char *)stage_control.anchors + off) =
                *(Vector *)((char *)stage_anchor_position_sets[set] + off);
            {
                int ref = *refs++;
                n = stage_anchor_object_indices[stage_area_pair_table[stage_control.area].ids[ref]];
            }
            o = stage_control.objects[n];
            if (o)
                vector3_add((char *)stage_control.anchors + j, (char *)stage_control.anchors + j,
                            &o->position);
            j = j + 12;
        }
        break;
    default:
        for (j = 0; j < 4u; j++)
            stage_control.anchors[j] = stage_anchor_position_sets[3][j];
        break;
    }
}

void stage_select_start_slot(signed char slot)
{
    game_state.position_set = slot;
    stage_control.h30 = 0;
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
}

void stage_anchor_post_init_noop(void)
{
}

void stage_anchor_start_camera_turn(int duration)
{
    switch (stage_area) {
    case 0:
        camera_slots_set_script_limits(0x2000, 0x1555, duration);
        break;
    case 2:
        camera_slots_set_script_limits(0x2000, 0x1555, duration);
        break;
    default:
        camera_slots_set_script_limits(0x2000, 0x1555, duration);
        break;
    }
}

void stage_anchor_start_short_camera_turn(void)
{
    stage_anchor_start_camera_turn(10);
}

int stage_anchor_spawn_round_objects(void)
{
    int r = stage_spawn_object_list(stage_anchor_round_object_lists[stage_area].list,
                                    &stage_control_spawn_count,
                                    stage_anchor_round_object_lists[stage_area].limit);
    if (r < 0)
        return -1;
    return 0;
}

int stage_anchor_scroll_mesh_uvs(void)
{
    ModelBank *root = common_model_bank;
    Model *model;
    int **mesh;
    int quarter;
    float uv[2], base;
    int i;

    model = &root->models[41];
    mesh = model->mesh;
    mesh_shift_uv_with_wrap(*mesh, &stage_anchor_uv_scroll_script);
    model = &root->models[40];
    mesh = model->mesh;
    mesh_shift_uv_with_wrap(*mesh, &stage_anchor_uv_scroll_script);
    model = &root->models[39];
    mesh = model->mesh;
    mesh_shift_uv_with_wrap(*mesh, &stage_anchor_uv_scroll_script);
    i = 0;
    model = &root->models[64];
    mesh = model->mesh;
    quarter = game_frame_counter >> 1 & 3;
    mesh_stream_begin_edit(*mesh, *mesh);
    base = (float)quarter * 0.25f;
    while (mesh_stream_next_record() == 0) {
        mesh_stream_read_uv_pair(&uv[0], &uv[1]);
        if (stage_anchor_uv_vertex_flags[i] == 0)
            uv[0] = base + 0.0078125f;
        else
            uv[0] = base + 0.2421875f;
        mesh_stream_write_uv_pair(&uv[0], &uv[1]);
        ++i;
        if (i >= stage_anchor_uv_vertex_count)
            break;
    }
    return 0;
}

void stage_anchor_intro_tick(void)
{
    const StageAreaPair *choice;

    switch (stage_control.state) {
    case 0:
        stage_control.state++;
        stage_control.phase = 0;
        stage_control.area = rand() % 128 & 7;
        if (stage_control.area > 5)
            stage_control.area -= 5;
        stage_control.prev_area = stage_control.area;
        stage_control.timer = stage_anchor_intro_phase_times[0];
        stage_control.camera_b = 0.0f;
        stage_control.camera_a = -2000.0f;
    case 1:
        break;
    default:
        return;
    }
    stage_anchor_scroll_mesh_uvs();
    switch (stage_control.phase) {
    case 0:
        stage_select_start_slot(0);
        stage_control.phase++;
        adxt_play_track_from_grid(game_state.stage, game_state.position_set);
        audio_send_indexed_command_pair(88, 0);
    case 1:
        if (stage_anchor_spawn_round_objects()) {
            stage_control.phase = 2;
            stage_anchor_post_init_noop();
            stage_init_anchor_positions();
        }
        break;
    case 2:
        if (round_is_active_stage_three()) {
            stage_control.phase++;
            stage_anchor_start_short_camera_turn();
            audio_fade_banked_sound(88, 64, 120);
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        stage_control.timer--;
        if ((unsigned char)stage_control.timer == 0)
            stage_three_drifting_prop_spawn();
        if (stage_control.area >= 6) {
            if (!(stage_control.timer & 127))
                audio_send_indexed_command_pair(67, 0);
        }
        if (stage_control.timer <= 0) {
            int phase;
            stage_control.phase++;
            if ((phase = stage_control.phase) == 6 || phase == 14) {
                choice = &stage_area_pair_table[stage_control.area];
                if (stage_control.prev_area == choice->ids[2])
                    stage_control.area = choice->ids[3];
                else
                    stage_control.area = choice->ids[2];
                stage_control.prev_area = stage_control.area;
            }
            phase = stage_control.phase;
            if (phase == 4 || phase == 12) {
                stage_control.prev_area = stage_control.area;
                stage_control.area =
                    stage_area_pair_table[stage_control.area].ids[(unsigned)(rand() % 2 + 2)];
                stage_init_anchor_positions();
            }
            if (stage_control.phase == 16) {
                stage_control.prev_area = stage_control.area;
                stage_control.area = stage_area_pair_table[stage_control.area].ids[3];
            }
            if (stage_control.phase == 17)
                stage_select_start_slot(1);
            phase = stage_control.phase;
            if (phase == 3 || phase == 4 || phase == 7 || phase == 9 || phase == 12 ||
                phase == 15 || phase == 16)
                stage_init_anchor_positions();
            stage_control.timer = stage_anchor_intro_phase_times[stage_control.phase - 3] -
                                  stage_anchor_intro_phase_times[stage_control.phase - 4];
        }
        {
            int phase = stage_control.phase;
            if (phase == 3 || phase == 8 || phase == 10)
                stage_init_anchor_positions();
        }
        break;
    case 17:
        if (stage_anchor_spawn_round_objects()) {
            stage_control.phase = 18;
            stage_control.timer = stage_anchor_intro_phase_times[stage_control.phase - 3] -
                                  stage_anchor_intro_phase_times[stage_control.phase - 4];
            camera_all_slots_apply_request(stage_anchor_intro_camera_requests[0]);
        }
        break;
    case 18:
        stage_control.timer--;
        if ((float)stage_control.timer <= 400.0f) {
            stage_control.phase++;
            adxt_ramp_preset_one_to_zero(400, 0);
            if (round_is_active_stage_three())
                adxt_play_track_from_entry(11, 0);
        }
        break;
    case 19:
        stage_control.timer--;
        if (stage_control.timer <= 0) {
            stage_control.phase++;
            stage_anchor_start_short_camera_turn();
            audio_fade_banked_sound(88, 0, 1);
            adxt_play_track_from_grid(game_state.stage, game_state.position_set);
            stage_init_anchor_positions();
        }
        break;
    case 20:
        break;
    case 21:
        stage_select_start_slot(2);
        stage_control.phase = 22;
        audio_fade_banked_sound(88, 0, 1);
    case 22:
        if (stage_anchor_spawn_round_objects()) {
            stage_control.phase = 23;
            stage_item_pool_clear_slots();
            stage_init_anchor_positions();
        }
        break;
    case 23:
        break;
    }
}

void stage_anchor_hook_noop(void)
{
}
