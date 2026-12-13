/* @unit 0c0d60a8-0c0d6d98 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_stage_camera.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
typedef Ang3 Angles;
typedef struct {
    char pad[40];
    Vec3 position;
    Angles rotation;
    char pad40[0xa8 - 0x40];
    signed char visible;
    char pada9[0x160 - 0xa9];
    float health;
    char pad164[0x3714 - 0x164];
    signed char active;
    char tail[14648 - 0x3715];
} PlayerSlot;

extern unsigned char stage_slot_claim_ids[];
extern unsigned char stage_slot_claims[];
extern signed char stage_area;
extern StageControl stage_control;
extern GameState game_state;
extern Vec3 stage_layout_spawn_points[][4];
extern PlayerSlot player_table[];
extern int rand(void);

int stage_slot_is_unclaimed(int n)
{
    if (stage_slot_claims[stage_slot_claim_ids[n]] == 0)
        return 1;
    return 0;
}

int stage_slot_try_claim(int n)
{
    const unsigned char *ids = stage_slot_claim_ids;
    register unsigned char *marks = stage_slot_claims;

    ids += n;
    if (marks[*ids] != 0)
        return 0;
    marks[*ids] = 1;
    return 1;
}

int stage_slot_is_claimed(int n)
{
    if (stage_slot_claims[stage_slot_claim_ids[n]] != 0)
        return 1;
    return 0;
}

void stage_slot_release_claim(int n)
{
    stage_slot_claims[stage_slot_claim_ids[n]] = 0;
}

void stage_layout_load_spawn_points(void)
{
    int i;
    for (i = 0; i < 4; ++i)
        stage_control.point[i] = stage_layout_spawn_points[game_state.position_set][i];
}

void stage_layout_place_player_at_spawn(int player, int slot)
{
    player_table[player].position = stage_layout_spawn_points[stage_area][slot];
}

void stage_layout_shuffle_player_spawns(void)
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
        stage_layout_place_player_at_spawn(order[i], i);
}

typedef struct SpawnDesc SpawnDesc;
typedef struct {
    SpawnDesc *desc;
    int count;
} StageObjectList;

extern const float stage_layout_camera_scale_x[];
extern const float stage_layout_camera_scale_y[];
extern unsigned int stage_background_colors[][3][3];
extern const CameraRequest *const stage_layout_camera_requests[];
extern const StageObjectList stage_layout_variant_object_lists[];
extern short stage_control_spawn_count;

extern void adxt_play_track_from_grid(int, int);
extern void stage_store_world_position(const unsigned int *);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_all_slots_apply_request(const CameraRequest *);
extern void camera_slots_set_script_limits(int, int, int);
extern int stage_spawn_object_list(SpawnDesc *, short *, int);

void stage_layout_select_world_variant(int mode)
{
    game_state.position_set = mode;
    stage_control.camera_a = stage_layout_camera_scale_x[mode];
    stage_control.camera_b = stage_layout_camera_scale_y[mode];
    stage_control.frame = 0;
    stage_layout_load_spawn_points();
    if (stage_control.subphase != 11)
        adxt_play_track_from_grid(game_state.stage, game_state.position_set);
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
}

void stage_layout_reshuffle_player_spawns(void)
{
    stage_layout_shuffle_player_spawns();
}

void stage_layout_apply_camera_preset(int value)
{
    switch (stage_area) {
    case 0:
        camera_slots_set_script_limits(0x2000, 0x1555, value);
        break;
    case 1:
        camera_all_slots_apply_request(stage_layout_camera_requests[0]);
        break;
    default:
        camera_slots_set_script_limits(0x2000, 0x1555, value);
        break;
    }
}

void stage_layout_apply_default_camera(void)
{
    stage_layout_apply_camera_preset(10);
}

int stage_layout_spawn_variant_objects(void)
{
    int status;
    status = stage_spawn_object_list(stage_layout_variant_object_lists[stage_area].desc,
                                     &stage_control_spawn_count,
                                     stage_layout_variant_object_lists[stage_area].count);
    if (status < 0)
        return -1;
    return 0;
}

typedef struct {
    float u, v;
} UvPair;
typedef struct {
    char pad00[28];
    void **mesh;
} MeshEntry;
typedef struct {
    char pad00[16];
    MeshEntry entries[160];
} ModelBank;

extern int common_model_bank;
#define common_model_bank ((ModelBank *)common_model_bank) /* this unit's view */
extern UvPair stage_layout_uv_table_a[];
extern UvPair stage_layout_uv_table_b[];
extern UvPair stage_layout_uv_table_c[];
extern int stage_layout_player_assigned[4];
extern PlayerSlot *stage_layout_players[4];
extern int stage_layout_player_count;
extern int stage_layout_player_target;
extern int stage_backdrop_uv_timers[3];
extern int stage_backdrop_uv_frames[3];
extern const int stage_area_round_times[];
extern const CameraRequest *const stage_layout_timer_camera_requests[];
extern Vec3 stage_layout_effect_origin_a, stage_layout_effect_origin_b,
    stage_layout_effect_origin_c, stage_layout_effect_origin_d;
extern Vec3 stage_layout_effect_motion, stage_layout_effect_targets[],
    stage_layout_effect_far_target;
extern signed char round_entry_phase;
extern signed char game_mode;

extern int mesh_stream_begin_edit(void *, void *);
extern int mesh_stream_next_record(void);
extern void mesh_stream_write_uv_pair(float *, float *);
extern int round_is_active_stage_three(void);
extern void camera_apply_command_variant(int, int);
extern void actor_set_action(PlayerSlot *, int, int);
extern void adxt_play_track_from_entry(int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void audio_fade_banked_sound(int, int, int);
extern void audio_send_indexed_command_pair(int, int);
extern void debris_spawn_column_piece(int);
extern void effect_pair_vectors_spawn(int, Vec3 *, Vec3 *, Vec3 *, int);
extern void object_create_default_transform(void);
extern void player_audio_trigger_round_cues(void);
extern void stage_item_pool_add_kind_range(int, int);
extern void stage_item_pool_clear_slots(void);
extern void stage_item_pool_remove_kind_range(int, int);

void stage_layout_apply_mesh_uv_tables(void)
{
    ModelBank *bank = common_model_bank;
    MeshEntry *entry;
    void **mesh;
    void *key;
    int i;

    entry = &bank->entries[33];
    mesh = entry->mesh + 45;
    mesh_stream_begin_edit(*mesh, *mesh);
    for (i = 0; mesh_stream_next_record() == 0; i++)
        mesh_stream_write_uv_pair(&stage_layout_uv_table_a[i].u, &stage_layout_uv_table_a[i].v);
    entry = &bank->entries[34];
    mesh = entry->mesh;
    mesh_stream_begin_edit(*mesh, *mesh);
    for (i = 0; mesh_stream_next_record() == 0; i++)
        mesh_stream_write_uv_pair(&stage_layout_uv_table_b[i].u, &stage_layout_uv_table_b[i].v);
    entry = &bank->entries[148];
    mesh = entry->mesh;
    mesh_stream_begin_edit(*mesh, *mesh);
    for (i = 0; mesh_stream_next_record() == 0; i++)
        mesh_stream_write_uv_pair(&stage_layout_uv_table_c[i].u, &stage_layout_uv_table_c[i].v);
}

void stage_layout_update_sequence(void)
{
    int i, n;
    PlayerSlot *player;
    PlayerSlot *saved;
    Vec3 *motion, *target;
    float height, limit, y, ground, neg300, neg1200, neg50, base_x;

    switch (stage_control.phase) {
    case 0:
        ++stage_control.phase;
        stage_control.model_count = 0;
        stage_control.visible = 0;
        stage_control.subphase = 0;
    case 1:
        break;
    default:
        return;
    }
    switch (height = 1000.0f, stage_control.subphase) {
    case 0:
        stage_layout_select_world_variant(0);
        stage_layout_apply_mesh_uv_tables();
        stage_backdrop_uv_timers[0] = stage_backdrop_uv_timers[1] = stage_backdrop_uv_timers[2] = 1;
        stage_backdrop_uv_frames[0] = stage_backdrop_uv_frames[1] = stage_backdrop_uv_frames[2] = 0;
        ++stage_control.subphase;
    case 1:
        if (!stage_layout_spawn_variant_objects())
            return;
        stage_layout_reshuffle_player_spawns();
        stage_item_pool_add_kind_range(0, 4);
        stage_control.timer = 0;
        ++stage_control.subphase;
        break;
    case 2:
        if (!round_is_active_stage_three())
            return;
        stage_layout_apply_default_camera();
        stage_control.timer = stage_area_round_times[stage_area];
        ++stage_control.subphase;
        break;
    case 3:
        if (stage_control.timer == 900)
            camera_all_slots_apply_request(stage_layout_timer_camera_requests[0]);
        if (--stage_control.timer <= 780) {
            effect_pair_vectors_spawn(1, &stage_layout_effect_origin_a,
                                      motion = &stage_layout_effect_motion,
                                      target = stage_layout_effect_targets, 1200);
            effect_pair_vectors_spawn(1, &stage_layout_effect_origin_b, motion, target, 1200);
            effect_pair_vectors_spawn(1, &stage_layout_effect_origin_c, motion,
                                      &stage_layout_effect_far_target, 2400);
            stage_control.delay = 0;
            ++stage_control.subphase;
            break;
        }
        return;
    case 4:
        if (stage_control.timer % 20 == 0) {
            debris_spawn_column_piece(stage_control.delay++);
            if (rand() % 2 == 0)
                audio_send_indexed_command_pair(66, 0);
        }
        if (--stage_control.timer <= 120) {
            audio_send_indexed_command_pair(88, 0);
            audio_fade_banked_sound(88, 127, 180);
            ++stage_control.subphase;
            break;
        }
        return;
    case 5:
        if (stage_control.timer % 20 == 0) {
            debris_spawn_column_piece(stage_control.delay++);
            if (rand() % 2 == 0)
                audio_send_indexed_command_pair(66, 0);
        }
        if (--stage_control.timer <= 0) {
            audio_fade_banked_sound(88, 50, 120);
            stage_item_pool_remove_kind_range(0, 4);
            stage_layout_select_world_variant(1);
            ++stage_control.subphase;
            break;
        }
        return;
    case 6:
        if (!stage_layout_spawn_variant_objects())
            return;
        stage_layout_apply_default_camera();
        stage_item_pool_add_kind_range(5, 6);
        adxt_play_track_from_entry(5, 0);
        stage_layout_player_assigned[0] = stage_layout_player_assigned[1] =
            stage_layout_player_assigned[2] = stage_layout_player_assigned[3] = -1;
        stage_layout_player_count = 0;
        if (game_mode == 4)
            stage_layout_player_target = 1;
        else
            stage_layout_player_target = 2;
        stage_control.timer = stage_area_round_times[stage_area];
        stage_control.frame = 0;
        stage_control.index = 0;
        ++stage_control.subphase;
        break;
    case 7:
        if (stage_control.index++ > 900) {
            stage_control.camera_b += 1.75f;
            if (stage_control.camera_b > 4500.0f)
                stage_control.camera_b = 4500.0f;
            stage_control.camera_a = stage_control.camera_b + -1000.0f;
            base_x = 600.0f;
            for (i = 0; i < 4; i++) {
                y = stage_control.camera_b;
                if (y > 3500.0f) {
                    y += -3500.0f;
                    stage_control.point[i].x = base_x + 1.5f * y;
                }
                stage_control.point[i].y = stage_control.camera_b + 1000.0f;
            }
        }
        if (stage_control.index == 1320)
            stage_item_pool_add_kind_range(7, 11);
        if (stage_control.timer % 20 == 0) {
            if (stage_control.delay < 60) {
                debris_spawn_column_piece(stage_control.delay++);
                if (rand() % 2 == 0)
                    audio_send_indexed_command_pair(66, 0);
            }
        }
        if (stage_control.timer == 900)
            effect_pair_vectors_spawn(0, &stage_layout_effect_origin_d,
                                      &stage_layout_effect_targets[1],
                                      &stage_layout_effect_targets[0], 900);
        if (stage_control.timer < 300) {
            if (stage_layout_player_count < stage_layout_player_target) {
                for (i = 0, limit = 50.0f; i < 4; i++) {
                    if (stage_layout_player_assigned[i] == -1) {
                        player = &player_table[i];
                        if (player->active && player->health > 0.0f &&
                            player->position.x > 2150.0f && player->position.x < 2300.0f &&
                            player->position.y > 4500.0f && player->position.y < 4550.0f &&
                            player->position.z > -50.0f && player->position.z < limit) {
                            actor_set_action(saved = &player_table[i], 23, 15);
                            stage_layout_players[stage_layout_player_count] = saved;
                            stage_layout_player_assigned[i] = i;
                            ++stage_layout_player_count;
                        }
                    }
                }
            }
        }
        if (stage_control.timer == 60)
            adxt_ramp_preset_one_to_zero(60, 0);
        if (--stage_control.timer > 0)
            return;
        if (!round_is_active_stage_three())
            return;
        n = stage_layout_player_count;
        for (i = 0; i < 4; i++) {
            if (stage_layout_player_assigned[i] == -1) {
                stage_layout_players[n] = &player_table[i];
                stage_layout_player_assigned[i] = i;
                n++;
            }
        }
        round_entry_phase = 0;
        audio_fade_banked_sound(88, 0, 1);
        stage_control.busy = 1;
        stage_item_pool_remove_kind_range(5, 11);
        stage_layout_select_world_variant(2);
        ++stage_control.subphase;
        break;
    case 8:
        if (!stage_layout_spawn_variant_objects())
            break;
        stage_layout_reshuffle_player_spawns();
        stage_layout_apply_default_camera();
        stage_item_pool_add_kind_range(12, 15);
        adxt_ramp_preset_zero_to_one(1, 0);
        neg300 = -300.0f;
        if (stage_layout_players[0]->active && stage_layout_players[0]->health > 0.0f) {
            actor_set_action(stage_layout_players[0], 23, 11);
            stage_layout_players[0]->visible = 1;
            stage_layout_players[0]->position.x = neg300;
            stage_layout_players[0]->position.y = height;
            stage_layout_players[0]->position.z = 300.0f;
        }
        if (stage_layout_players[1]->active && stage_layout_players[1]->health > 0.0f) {
            actor_set_action(stage_layout_players[1], 23, 11);
            stage_layout_players[1]->visible = 1;
            stage_layout_players[1]->position.x = 300.0f;
            stage_layout_players[1]->position.y = height;
            stage_layout_players[1]->position.z = neg300;
        }
        if (stage_layout_players[2]->active && stage_layout_players[2]->health > 0.0f) {
            actor_set_action(stage_layout_players[2], 23, 11);
            stage_layout_players[2]->visible = 1;
            stage_layout_players[2]->position.x = 300.0f;
            stage_layout_players[2]->position.y = height;
            stage_layout_players[2]->position.z = 300.0f;
        }
        if (stage_layout_players[3]->active && stage_layout_players[3]->health > 0.0f) {
            actor_set_action(stage_layout_players[3], 23, 11);
            stage_layout_players[3]->visible = 1;
            stage_layout_players[3]->position.x = neg300;
            stage_layout_players[3]->position.y = height;
            stage_layout_players[3]->position.z = neg300;
        }
        round_entry_phase = 2;
        player_audio_trigger_round_cues();
        stage_control.timer = stage_area_round_times[stage_area];
        stage_control.frame = 0;
        stage_control.delay = 0;
        stage_control.index = 0;
        ++stage_control.subphase;
        camera_apply_command_variant(25, 4);
        return;
    case 9:
        ground = 0.0f;
        --stage_control.timer;
        ++stage_control.frame;
        n = stage_control.frame;
        if (stage_layout_player_count > 0) {
            neg1200 = -1200.0f;
            neg50 = -50.0f;
            if (n == 35) {
                if (stage_layout_players[0]->active && stage_layout_players[0]->health > 0.0f) {
                    stage_layout_players[0]->visible = 1;
                    stage_layout_players[0]->position.x = neg1200;
                    stage_layout_players[0]->position.y = ground;
                    stage_layout_players[0]->position.z = neg50;
                    stage_layout_players[0]->rotation.y = 0x4000;
                    actor_set_action(stage_layout_players[0], 23, 3);
                    stage_slot_try_claim(5);
                }
            } else if (n < 35) {
                if (stage_layout_players[0]->active && stage_layout_players[0]->health > 0.0f) {
                    stage_layout_players[0]->visible = 0;
                    stage_layout_players[0]->position.x = neg1200;
                    stage_layout_players[0]->position.y = height;
                    stage_layout_players[0]->position.z = neg50;
                }
            }
        }
        n = stage_control.frame;
        if (stage_layout_player_count > 1) {
            if (n == 80) {
                if (stage_layout_players[1]->active && stage_layout_players[1]->health > 0.0f) {
                    stage_layout_players[1]->visible = 1;
                    stage_layout_players[1]->position.x = 470.0f;
                    stage_layout_players[1]->position.y = ground;
                    stage_layout_players[1]->position.z = -770.0f;
                    stage_layout_players[1]->rotation.y = 0x8000;
                    actor_set_action(stage_layout_players[1], 23, 2);
                    stage_slot_try_claim(3);
                }
            } else if (n < 80) {
                if (stage_layout_players[1]->active && stage_layout_players[1]->health > 0.0f) {
                    stage_layout_players[1]->visible = 0;
                    stage_layout_players[1]->position.x = 470.0f;
                    stage_layout_players[1]->position.y = height;
                    stage_layout_players[1]->position.z = -770.0f;
                }
            }
        }
        if (stage_control.frame == 160)
            stage_control.subphase = 10;
        break;
    case 10:
        break;
    case 11:
        stage_layout_select_world_variant(stage_area);
        if (stage_area == 1) {
            stage_control.camera_b = 2500.0f;
            stage_control.camera_a = stage_control.camera_b + -1000.0f;
            object_create_default_transform();
        }
        ++stage_control.subphase;
    case 12:
        if (stage_layout_spawn_variant_objects()) {
            ++stage_control.subphase;
            stage_item_pool_clear_slots();
        }
        return;
    case 13:
        return;
    }
}

void stage_layout_sequence_noop(void)
{
}
