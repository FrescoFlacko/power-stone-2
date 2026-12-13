/* @unit 0c0e91a0-0c0e99e4 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_main_state.h"
#include "ps2_stage.h"
#include "ps2_actor.h"

typedef struct {
    char prefix[40];
    Vec3 position;
} Basis;
extern const Vec3 stage_entrance_spawn_positions[];
extern Vec3 stage_player_start_points[];
extern StageControl stage_control;
extern GamePlayer player_table[];
extern void vector3_add(Vec3 *, const Vec3 *, const Vec3 *);
extern int rand(void);

void stage_entrance_prepare_spawn_positions(void)
{
    StageControl *stage;
    const Vec3 *table;
    unsigned copy, adjust, clear;
    unsigned limit = sizeof(stage_control.point);

    copy = 0;
    stage = &stage_control;
    clear = 0;
    table = stage_entrance_spawn_positions;
    adjust = 0;
    do {
        *(Vec3 *)((char *)stage->point + copy) = *(const Vec3 *)((const char *)table + copy);
        if (stage->controllers[0]) {
            const Vec3 *translation = &((Basis *)stage->controllers[0])->position;
            Vec3 *point = (Vec3 *)((char *)stage->point + adjust);
            vector3_add(point, point, translation);
        } else {
            Vec3 *point = (Vec3 *)((char *)stage->point + clear);
            point->z = 0.0f;
            point->y = 0.0f;
            point->x = 0.0f;
        }
        copy += sizeof(Vec3);
        clear = clear + sizeof(Vec3);
        adjust = adjust + sizeof(Vec3);
    } while (copy < limit);
}

void stage_entrance_place_player_at_point(int player, int slot)
{
    player_table[player].position = stage_player_start_points[slot];
}

void stage_entrance_shuffle_player_points(void)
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
        stage_entrance_place_player_at_point(order[i], i);
}

typedef struct SpawnDesc SpawnDesc;
typedef struct {
    SpawnDesc *list;
    int count;
} StageObjectList;

extern GameState game_state;
extern short stage_control_spawn_count;
extern signed char stage_area;
extern unsigned int stage_background_colors[][3][3];
extern const StageObjectList stage_entrance_object_lists[];
extern void stage_store_world_position(const unsigned int *);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void camera_slots_set_script_limits(int, int, int);
extern void audio_send_indexed_command_pair(int, int);
extern int stage_spawn_object_list(SpawnDesc *, short *, int);

void stage_entrance_select_world_position(int mode)
{
    game_state.position_set = mode;
    stage_control_spawn_count = 0;
    stage_store_world_position(stage_background_colors[game_state.stage][game_state.position_set]);
    stage_light_fog_apply_scene_mode(2, 0);
}

void stage_entrance_apply_player_layout(void)
{
    switch (stage_area) {
    case 0:
        stage_entrance_shuffle_player_points();
        break;
    }
}

void stage_entrance_set_camera_limits(int duration)
{
    switch (stage_area) {
    case 0:
        camera_slots_set_script_limits(0x2000, 0x1000, duration);
        break;
    case 1:
        camera_slots_set_script_limits(0x2000, 0x1000, duration);
        break;
    default:
        camera_slots_set_script_limits(0x2000, 0x1000, duration);
        break;
    }
}

void stage_entrance_start_cue(void)
{
    switch (stage_area) {
    case 0:
        audio_send_indexed_command_pair(0x59, 0);
        break;
    case 1:
        break;
    }
    stage_entrance_set_camera_limits(10);
}

#define SPAWN(i)                                                                       \
    stage_spawn_object_list(stage_entrance_object_lists[i].list, &stage_control.frame, \
                            stage_entrance_object_lists[i].count)
#define RESET() (stage_control.frame = 0)

int stage_entrance_spawn_variant_objects(int mode)
{
    int sum = 0;
    switch (mode) {
    case 0:
        sum += SPAWN(0);
        RESET();
        sum += SPAWN(3);
        RESET();
        sum += SPAWN(5);
        break;
    case 1:
        RESET();
        sum += SPAWN(1);
        RESET();
        sum += SPAWN(4);
        break;
    case 2:
        RESET();
        sum += SPAWN(2);
        break;
    case 3:
        RESET();
        sum = SPAWN(5);
        RESET();
        sum += SPAWN(3);
        RESET();
        sum += SPAWN(0);
        break;
    case 4:
        RESET();
        sum += SPAWN(5);
        RESET();
        sum += SPAWN(4);
        RESET();
        sum += SPAWN(3);
        RESET();
        sum += SPAWN(1);
        break;
    case 5:
        RESET();
        sum += SPAWN(5);
        RESET();
        sum += SPAWN(4);
        RESET();
        sum += SPAWN(2);
        break;
    }
    return sum < 0 ? -1 : 0;
}

extern int stage_entrance_phase3_timers[], stage_entrance_phase8_timers[];
extern float stage_entrance_camera_tops[];
extern char stage_entrance_camera_offset_limits[];
extern int round_is_active_stage_three(void);
extern void adxt_play_track_from_grid(int, int);
extern void stage_item_pool_add_kind_range(int, int);
extern void stage_item_pool_remove_kind_range(int, int);
extern void camera_slots_set_offset_limits(int, int, int, void *, void *);
extern void audio_fade_banked_sound(int, int, int);
extern void adxt_ramp_preset_one_to_zero(int, int);
extern void adxt_ramp_preset_zero_to_one(int, int);
extern void stage_item_pool_clear_slots(void);

void stage_entrance_tick_repeat_cue(void)
{
    StageControl *stage = &stage_control;
    if (--stage->delay <= 0 && !stage_area) {
        ((StageControl *)stage)->delay = 300;
        audio_send_indexed_command_pair(74, 0);
    }
}

void stage_entrance_tick_resource_sequence(void)
{
    StageControl *obj = &stage_control;
    switch (obj->phase) {
    case 0:
        ++obj->phase;
        obj->subphase = 0;
        obj->model_count = 0;
        obj->visible = 0;
        obj->frame = 0;
        obj->camera_a = -500.0f;
        obj->camera_b = 0.0f;
    case 1:
        stage_entrance_prepare_spawn_positions();
        stage_entrance_tick_repeat_cue();
        switch (obj->subphase) {
        case 0:
            stage_entrance_select_world_position(0);
            adxt_play_track_from_grid(game_state.stage, game_state.position_set);
            ++obj->subphase;
        case 1:
            if (stage_entrance_spawn_variant_objects(game_state.position_set)) {
                obj->subphase = 2;
                stage_entrance_apply_player_layout();
                stage_item_pool_add_kind_range(0, 7);
            }
            break;
        case 2:
            if (round_is_active_stage_three()) {
                obj->subphase = 3;
                obj->timer = stage_entrance_phase3_timers[obj->subphase - 3];
                stage_entrance_start_cue();
            }
            break;
        case 3:
        case 4:
            if (--obj->timer <= 0) {
                ++obj->subphase;
                obj->timer = stage_entrance_phase3_timers[obj->subphase - 3];
                camera_slots_set_offset_limits(8192, 4096, 10,
                                               &((Basis *)obj->controllers[0])->position,
                                               (void *)stage_entrance_camera_offset_limits);
            }
            break;
        case 5:
            obj->camera_a = ((Basis *)obj->controllers[0])->position.y - 1000.0f;
            obj->camera_b = ((Basis *)obj->controllers[0])->position.y;
            if (!(((Basis *)obj->controllers[0])->position.y < 1850.0f)) {
                ++obj->subphase;
                stage_entrance_select_world_position(1);
                adxt_play_track_from_grid(game_state.stage, game_state.position_set);
            }
            break;
        case 6:
            if (stage_entrance_spawn_variant_objects(game_state.position_set)) {
                obj->subphase = 7;
                stage_item_pool_remove_kind_range(0, 7);
                stage_item_pool_add_kind_range(9, 16);
            }
            goto update_height;
        case 7:
            obj->camera_a = ((Basis *)obj->controllers[0])->position.y - 1000.0f;
            if (!(((Basis *)obj->controllers[0])->position.y < 3350.0f)) {
                ++obj->subphase;
                obj->timer = stage_entrance_phase8_timers[obj->subphase - 8];
                stage_entrance_start_cue();
                audio_fade_banked_sound(89, 127, 120);
            }
            obj->camera_b = ((Basis *)obj->controllers[0])->position.y;
            break;
        case 8:
        case 9:
            if (--obj->timer <= 0) {
                ++obj->subphase;
                obj->step = 0;
                obj->timer = stage_entrance_phase8_timers[obj->subphase - 8];
                camera_slots_set_offset_limits(8192, 4096, 10,
                                               &((Basis *)obj->controllers[0])->position,
                                               (void *)stage_entrance_camera_offset_limits);
            }
            obj->camera_b = ((Basis *)obj->controllers[0])->position.y;
            break;
        case 10:
            obj->camera_a = ((Basis *)obj->controllers[0])->position.y - 1000.0f;
            if (!(((Basis *)obj->controllers[0])->position.y < 6500.0f)) {
                ++obj->subphase;
                stage_entrance_select_world_position(2);
            }
            switch (obj->step) {
            case 0:
                if (!(((Basis *)obj->controllers[0])->position.y < 7000.0f))
                    ++obj->step;
                break;
            }
            obj->camera_b = ((Basis *)obj->controllers[0])->position.y;
            break;
        case 11:
            if (!stage_entrance_spawn_variant_objects(game_state.position_set))
                goto update_height;
            {
                obj->subphase = 12;
                obj->step = 0;
                stage_item_pool_remove_kind_range(9, 16);
                stage_item_pool_add_kind_range(17, 22);
            }
        update_height:
            obj->camera_a = ((Basis *)obj->controllers[0])->position.y - 1000.0f;
            obj->camera_b = ((Basis *)obj->controllers[0])->position.y;
            break;
        case 12:
            obj->camera_b = ((Basis *)obj->controllers[0])->position.y;
            obj->camera_a = obj->camera_b - 1000.0f;
            if (!(obj->camera_b < 7850.0f)) {
                ++obj->subphase;
                stage_entrance_start_cue();
            }
            break;
        case 13:
            switch (obj->step) {
            case 0:
                ++obj->step;
                adxt_ramp_preset_one_to_zero(60, 0);
                obj->delay = 0;
                obj->camera_b = stage_entrance_camera_tops[game_state.position_set];
                obj->camera_a = obj->camera_b - 100.0f;
                break;
            case 1:
                if (--obj->delay <= 0) {
                    ++obj->step;
                    adxt_play_track_from_grid(game_state.stage, game_state.position_set);
                    adxt_ramp_preset_zero_to_one(1, 60);
                    obj->camera_b = stage_entrance_camera_tops[game_state.position_set];
                    obj->camera_a = obj->camera_b - 1000.0f;
                }
                break;
            }
            return;
        case 14:
            ++obj->subphase;
            stage_entrance_select_world_position(game_state.position_set);
            obj->camera_b = stage_entrance_camera_tops[game_state.position_set];
            obj->camera_a = obj->camera_b - 1000.0f;
        case 15:
            if (stage_entrance_spawn_variant_objects(game_state.position_set + 3)) {
                ++obj->subphase;
                stage_item_pool_clear_slots();
            }
            break;
        case 16:
            break;
        }
        break;
    }
}

void stage_entrance_skip_round_setup(void)
{
}
