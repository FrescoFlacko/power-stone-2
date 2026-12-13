/* @unit 0c04a99c-0c04cc64 @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_menu.h"
/* unified declarations */
extern float math_cos_angle16(int);
extern float math_sin_angle16(int);
extern int model_bank_get_part_count();
extern int round_intro_skip_pressed();
extern int rand();
extern int round_intro_special_slot();
extern void *object_create_with_initializer();
extern void resource_scene_bank_dispatch();
extern void model_bank_bind_object_parts();
extern void model_bank_bind_single_part();
extern void camera_all_slots_start_shake();
extern void camera_all_slots_reset_defaults();
extern void camera_apply_command_variant();
extern void screen_fade_in_start();
extern void screen_fade_out_start();
extern void vec3_scale_components(void *, float, float, float);
extern void collision_frame_groups_rebuild();
extern void collision_world_frame_update();
extern void player_input_frame_update();
extern void boss_actor_enter_action_mode();
extern void vector3_subtract();
extern void actor_return_to_neutral();
extern void actor_set_action(void *, signed char, signed char);
extern void actor_slot_spawn_seven();
extern void adxt_play_track_from_index();
extern void adxt_ramp_preset_one_to_zero();
extern void anim_blend_active_player_poses();
extern void anim_blend_object_list_poses();
extern void anim_compose_all_player_channels();
extern void anim_compose_scene_root_channels();
extern void anim_list_compose_model_channels();
extern void audio_fade_banked_sound();
extern void audio_reset_upper_driver_channels();
extern void audio_send_indexed_command_pair();
extern void audio_stop_driver_and_clear_fades();
extern void effect_puff_sequence_spawn_raised();
extern void item_round_tick();
extern void object_aux_buffer_clear();
extern void object_destroy_and_unlink();
extern void object_list_update_all();
extern void object_pool_init();
extern void object_system_reset_all();
extern void player_link_present_list();
extern void player_voice_play_at();
extern void stage_event_sequence_spawn();
extern void stage_event_spawn_idle_object();
extern void stage_intro_debris_controller_spawn();
extern void stage_intro_marker_spawn();
extern void stage_light_fog_apply_scene_mode();
extern void stage_spawn_drifting_slots();
extern void stage_spawn_ground_effect_emitter();
extern void stage_spawn_pillar_drifters();
extern void stage_spawn_pillar_emitter();
extern void stage_spawn_pillar_markers();
extern void stage_spawn_pillar_particle();
extern void stage_spawn_projection_parts();
extern void stage_spawn_timed_event_controller();
extern void stage_spawn_twin_pillars();
extern void vib_actor_start_pattern_ungated();
extern void vib_stop_all_ports();
/* ==== section 1: round_intro_debris.c ==== */
#define Actor s1_Actor
#define Fog s1_Fog
#define Object s1_Object
#define Pad s1_Pad
#define PosePositions s1_PosePositions
#define PoseRotations s1_PoseRotations
#define Rotation s1_Rotation
#define Scene s1_Scene
#define Settings s1_Settings
/* Round-intro debris: pose the fighters on their marks and rain random debris from the sky. */
typedef struct {
    int pitch, heading, spin;
} Rotation;
typedef struct Object {
    signed char kind, player, index;
    char pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char phase, step;
    char pad16[6];
    short radius, angle, delay;
    char pad22[6];
    Vec3 position;
    Rotation rotation;
    Vec3 scale;
    Vec3 velocity;
    Vec3 acceleration;
    int mount_point;
    char pad68[0xa8 - 0x68];
    signed char active;
    unsigned char mode;
    char padaa[2];
    short flags;
} Object;
typedef struct Actor {
    signed char tag, player, kind;
    char pad3[18];
    signed char step;
    char pad16[18];
    Vec3 position;
    Rotation rotation;
    char pad40[0xa4 - 0x40];
    int *mount;
    signed char active;
    char pada9[0x3714 - 0xa9];
    signed char ready;
    signed char motion;
    char pad3716[0x3938 - 0x3716];
} Actor;
typedef struct {
    Vec3 position[2];
} PosePositions;
typedef struct {
    Rotation rotation[2];
} PoseRotations;
typedef struct Settings {
    char pad0[0x152];
    signed char picks[4][5];
    char handicap_on;
    char pad167[0x16b - 0x167];
    signed char handicap_player;
} Settings;

extern Actor player_table[];
extern GameState game_state;
#define game_state (*(Settings *)&game_state) /* this unit's view */
extern Vec3 round_intro_pose_positions[];
extern Rotation round_intro_pose_rotations[];
extern unsigned char scene_state_mode8[];
extern int common_model_bank;
/* Round-intro sequence: a skippable, timed run of steps that spawns the stage intro objects. */
/* Scene flow: mode[1] is the scene mode, mode[4] the intro step, timer[0] the step countdown. */
typedef struct Scene {
    char pad0[4];
    unsigned char mode[6];
    char pad10[8];
    short timer[2];
    char pad16[0x2a0 - 0x16];
    signed char player;
    char pad2a1[4];
    signed char skipped;
} Scene;
typedef struct Pad {
    char pad0[20];
    unsigned short pressed;
    char pad22[18];
} Pad; /* 0x40 = Start */

extern Scene scene_state;
extern unsigned char active_player_mask;
extern ControllerPadState controller_port_inputs[];
#define controller_port_inputs ((Pad *)controller_port_inputs) /* this unit's view */
extern short round_intro_step_frames[];
extern short round_intro_step_frames_tail[];
extern Vec3 round_intro_player_positions[];
typedef struct Fog {
    int color[3];
} Fog;
extern Fog screen_clear_colors;
extern signed char game_mode;


void round_intro_sequence_tick(void)
{
    int special, i, count, k;
    Actor *p;

    if (scene_state.skipped) {
        switch (scene_state.mode[4]) {
        case 0:
            audio_reset_upper_driver_channels();
            audio_stop_driver_and_clear_fades();
            object_system_reset_all();
            resource_scene_bank_dispatch(36);
            camera_all_slots_reset_defaults();
            stage_light_fog_apply_scene_mode(3, 0);
            screen_fade_in_start(-1, 0, 60);
            scene_state.timer[0] = round_intro_step_frames[scene_state.mode[4]];
            stage_event_spawn_idle_object();
            scene_state.mode[4]++;
        case 1:
            if (--scene_state.timer[0] > 0)
                break;
            scene_state.timer[0] = round_intro_step_frames[scene_state.mode[4]];
            scene_state.mode[4]++;
            break;
        case 2:
            if (round_intro_skip_pressed())
                scene_state.timer[0] = 1;
            if (--scene_state.timer[0] > 0)
                break;
            scene_state.timer[0] = round_intro_step_frames[scene_state.mode[4]];
            active_player_mask = 0;
            scene_state.mode[1] = 6;
            scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
            scene_state.timer[0] = 0;
            break;
        default:
            if (--scene_state.timer[0] <= 0) {
                active_player_mask = 0;
                object_system_reset_all();
                scene_state.mode[1] = 6;
                scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
                scene_state.timer[0] = 0;
            }
            break;
        }
        object_list_update_all(5);
        anim_blend_object_list_poses(5);
        anim_list_compose_model_channels(5);
        object_list_update_all(8);
        anim_list_compose_model_channels(8);
        return;
    }
    special = round_intro_special_slot();
    if (scene_state.mode[4] > 0)
        if (scene_state.mode[4] < 14 && round_intro_skip_pressed()) {
            scene_state.mode[4] = 14;
            scene_state.timer[0] = 31;
            screen_fade_out_start(-1, 0, 30);
            adxt_ramp_preset_one_to_zero(30, 0);
            vib_stop_all_ports();
        }
    switch (scene_state.mode[4]) {
    case 0:
        audio_reset_upper_driver_channels();
        audio_stop_driver_and_clear_fades();
        adxt_play_track_from_index(10);
        audio_send_indexed_command_pair(88, 0);
        audio_fade_banked_sound(88, 120, 240);
        camera_apply_command_variant(33, 0);
        if (special >= 0) {
            p = &player_table[special];
            p->ready = 1;
            player_link_present_list();
            boss_actor_enter_action_mode(p, 23, 0);
        }
        for (i = 0; i < 4; i++) {
            if (player_table[i].ready && i != special)
                actor_return_to_neutral(&player_table[i]);
        }
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        scene_state.mode[4]++;
    case 1:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        stage_intro_marker_spawn();
        actor_slot_spawn_seven();
        scene_state.mode[4]++;
        break;
    case 2:
        if (--scene_state.timer[0] <= 0) {
            scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
            scene_state.mode[4]++;
        }
        break;
    case 3:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        stage_intro_debris_controller_spawn();
        adxt_play_track_from_index(11);
        scene_state.mode[4]++;
        camera_all_slots_start_shake(3, 10, 0x2000, -1, 0);
        for (i = 0; i < 4; i++)
            vib_actor_start_pattern_ungated(&player_table[i], 24);
        break;
    case 4:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        for (i = 0; i < 4; i++) {
            if (player_table[i].ready && i != special)
                actor_set_action(&player_table[i], 23, 8);
        }
        scene_state.mode[4]++;
        break;
    case 5:
        if (--scene_state.timer[0] > 0)
            break;
        else {
            scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
            screen_fade_out_start(0xff000000, 0, round_intro_step_frames_tail[scene_state.mode[4]]);
            scene_state.mode[4]++;
            break;
        }
    case 6:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        screen_fade_in_start(0xff000000, 0, 30);
        if (special >= 0)
            player_table[special].ready = 0;
        object_pool_init();
        object_aux_buffer_clear();
        count = 0;
        for (i = 0; i < 4; i++) {
            if (player_table[i].ready)
                count++;
        }
        if (count == 1) {
            for (i = 0; i < 4; i++) {
                if (player_table[i].ready) {
                    actor_set_action(&player_table[i], 29, 0);
                    player_table[i].position = round_intro_player_positions[0];
                    player_table[i].rotation.heading = 0;
                    break;
                }
            }
        } else {
            k = 1;
            for (i = 0; i < 4; i++) {
                if (player_table[i].ready) {
                    actor_set_action(&player_table[i], 29, 0);
                    player_table[i].position = round_intro_player_positions[k];
                    player_table[i].rotation.heading = 0;
                    k++;
                }
            }
        }
        audio_send_indexed_command_pair(64, 0);
        resource_scene_bank_dispatch(12);
        stage_light_fog_apply_scene_mode(4, 0);
        screen_clear_colors.color[0] = screen_clear_colors.color[1] = screen_clear_colors.color[2] =
            -1;
        stage_spawn_drifting_slots();
        stage_spawn_ground_effect_emitter();
        scene_state.mode[4]++;
        camera_apply_command_variant(33, 1);
        break;
    case 7:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        screen_fade_out_start(0xff000000, 0, round_intro_step_frames_tail[scene_state.mode[4]]);
        scene_state.mode[4]++;
        break;
    case 8:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        object_pool_init();
        screen_fade_in_start(0xff000000, 0, 30);
        audio_send_indexed_command_pair(64, 0);
        resource_scene_bank_dispatch(13);
        stage_light_fog_apply_scene_mode(1, 0);
        screen_clear_colors.color[0] = screen_clear_colors.color[1] = screen_clear_colors.color[2] =
            -1;
        stage_spawn_pillar_emitter();
        stage_spawn_pillar_drifters();
        stage_spawn_pillar_markers();
        stage_spawn_twin_pillars();
        stage_spawn_timed_event_controller();
        scene_state.mode[4]++;
        break;
    case 9:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        adxt_play_track_from_index(12);
        stage_spawn_projection_parts();
        audio_fade_banked_sound(88, 0, round_intro_step_frames_tail[scene_state.mode[4]]);
        scene_state.mode[4]++;
        camera_apply_command_variant(33, 2);
        camera_all_slots_start_shake(99, 10, 256, 1, 0);
        break;
    case 10:
        if (--scene_state.timer[0] <= 0) {
            scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
            screen_fade_out_start(-1, 0, round_intro_step_frames_tail[scene_state.mode[4]]);
            scene_state.mode[4]++;
        }
        break;
    case 11:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        object_pool_init();
        screen_fade_in_start(-1, 0, 30);
        resource_scene_bank_dispatch(14);
        screen_clear_colors.color[0] = screen_clear_colors.color[1] = screen_clear_colors.color[2] =
            0xff568bc8;
        stage_light_fog_apply_scene_mode(8, 0);
        stage_event_sequence_spawn();
        camera_apply_command_variant(33, 3);
        audio_send_indexed_command_pair(70, 0);
        scene_state.mode[4]++;
        for (i = 0; i < 4; i++)
            vib_actor_start_pattern_ungated(&player_table[i], 25);
        break;
    case 12:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        scene_state.mode[4]++;
        audio_send_indexed_command_pair(71, 0);
        break;
    case 13:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        screen_fade_out_start(-1, 0, round_intro_step_frames_tail[scene_state.mode[4]]);
        scene_state.mode[4]++;
        break;
    case 14:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = round_intro_step_frames_tail[scene_state.mode[4]];
        scene_state.mode[4]++;
        break;
    default:
        switch (game_mode) {
        case 2:
            scene_state.mode[1] = 11;
            break;
        default:
            scene_state.mode[1] = 8;
            break;
        }
        scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
        return;
    }
    player_input_frame_update();
    object_list_update_all(1);
    anim_blend_object_list_poses(1);
    anim_blend_active_player_poses();
    anim_compose_all_player_channels();
    anim_list_compose_model_channels(1);
    if (scene_state.mode[4] < 7) {
        item_round_tick();
        anim_compose_scene_root_channels();
    }
    object_list_update_all(2);
    anim_blend_object_list_poses(2);
    anim_list_compose_model_channels(2);
    object_list_update_all(9);
    anim_blend_object_list_poses(9);
    anim_list_compose_model_channels(9);
    collision_frame_groups_rebuild();
    if (scene_state.mode[4] < 7)
        collision_world_frame_update();
    anim_compose_all_player_channels();
    anim_list_compose_model_channels(2);
    anim_list_compose_model_channels(1);
    anim_list_compose_model_channels(9);
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

int round_intro_skip_pressed(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (1 << i & active_player_mask) {
            if (controller_port_inputs[i].pressed & 0x40)
                return 1;
        }
    }
    return 0;
}


void round_intro_debris_fall_tick(Object *p);

int round_intro_special_slot(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        if (player_table[i].kind == 13) {
            return i;
        }
    }
    return -1;
}

void round_intro_pose_fighters(Object *e, int form)
{
    int i, n;
    Actor *a;
    Settings *settings;
    n = 0;
    for (i = 0; i < 4; i++) {
        a = &player_table[i];
        if (a->ready) {
            settings = &game_state;
            if (i != settings->handicap_player) {
                switch (n) {
                case 0:
                    if (!(a->motion == 23 && a->step == 9)) {
                        actor_set_action(a, 23, 9);
                    }
                    a->mount = &e->mount_point;
                    a->position = round_intro_pose_positions[form * 2];
                    a->rotation = (round_intro_pose_rotations + form * 2)[0];
                    n++;
                    break;
                case 1:
                    if (!(a->motion == 23 && a->step == 10)) {
                        actor_set_action(a, 23, 10);
                    }
                    a->mount = &e->mount_point;
                    a->position = (round_intro_pose_positions + 1)[form * 2];
                    a->rotation = (round_intro_pose_rotations + form * 2)[1];
                    n++;
                    break;
                default:
                    a->active = 0;
                    break;
                }
            }
        }
    }
}

void round_intro_debris_fall_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
    }
    p->velocity.y -= p->acceleration.y;
    p->position.y -= p->velocity.y;
    if ((p->position.y < -1000.0f) | (scene_state_mode8[0] >= 7)) {
        object_destroy_and_unlink(p);
    }
}

void round_intro_debris_spawn(Vec3 *origin, int which)
{
    Object *e;
    int kind;
    kind = rand() % 2 + 23;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(kind, common_model_bank))) == 0) {
        return;
    }
    model_bank_bind_object_parts(e, kind, common_model_bank);
    e->active = 1;
    e->flags = 31;
    e->mode = 128;
    e->player = -1;
    e->update = round_intro_debris_fall_tick;
    e->position = *origin;
    e->velocity.y = 0.0f;
    e->acceleration.y = -2.0f;
    e->scale.x = (rand() % 4) * 0.25f + 0.5f;
    e->scale.y = e->scale.z = e->scale.x;
    e->rotation.pitch = (rand() % 32) << 11;
    e->rotation.heading = (rand() % 32) << 11;
    e->rotation.spin = (rand() % 32) << 11;
    switch (which) {
    case 0:
        audio_send_indexed_command_pair(64, &e->position);
        break;
    case 4:
        audio_send_indexed_command_pair(65, &e->position);
        break;
    }
}

void round_intro_debris_rain_tick(Object *p)
{
    Vec3 v;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->radius = 60;
        p->angle = 30;
        p->delay = 0;
    }
    if (--p->radius <= 0) {
        p->angle *= 0.8f;
        if (p->angle < 3) {
            p->angle = 3;
        }
        p->radius = p->angle;
        v.z = (rand() % 64 - 32) * 100.0f;
        v.x = (rand() % 32) * 10.0f + 600.0f;
        if (rand() % 2 == 0) {
            v.x = -v.x;
        }
        v.y = 5000.0f;
        round_intro_debris_spawn(&v, p->delay);
        p->delay++;
        p->delay &= 7;
    }
    if (scene_state_mode8[0] >= 6) {
        object_destroy_and_unlink(p);
    }
}
#undef Actor
#undef Fog
#undef Object
#undef Pad
#undef PosePositions
#undef PoseRotations
#undef Rotation
#undef Scene
#undef Settings
/* ==== section 2: stage_intro_markers.c ==== */
#define ActorSlot s2_ActorSlot
#define Model s2_Model
#define Object s2_Object
/* Round-intro markers: a spinning centre marker and seven slots that swoop in, orbit and fly away. */
typedef struct Model {
    char pad0[124];
    int spin;
} Model;
typedef struct Object {
    signed char kind, player, index;
    char pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char phase, step;
    char pad16[6];
    short radius, angle, delay;
    char pad22[6];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    Vec3 velocity;
    Vec3 acceleration;
    char pad64[0xa8 - 0x64];
    signed char active;
    unsigned char mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *model;
} Object;
typedef FighterBlock ActorSlot;

#define player_table ((ActorSlot *)player_table)
extern unsigned char scene_state_mode8[];
extern signed char boss_player_index;
extern int effect_model_bank;

void stage_intro_marker_tick(Object *p);

void stage_intro_debris_controller_spawn(void)
{
    Object *e;
    if ((e = object_create_with_initializer(5, 0, 0)) != 0) {
        e->active = 1;
        e->flags = 15;
        e->mode = 128;
        e->player = -1;
        e->update = (void (*)(Object *))round_intro_debris_rain_tick;
    }
}

void stage_intro_marker_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->step = 0;
    }
    p->model->spin += 1820;
    switch (p->step) {
    case 0:
        p->position.x = 0.0f;
        p->position.z = 0.0f;
        p->position.y = 500.0f;
        p->radius = 60;
        p->angle = 0;
        p->delay = 0;
        p->step++;
    case 1:
        p->position.z += 10.0f;
        p->angle++;
        p->position.y = math_sin_angle16(p->angle << 9) * 50.0f + 1083.0f;
        p->delay++;
        if (p->delay == 15) {
            player_voice_play_at(&player_table[boss_player_index], 48, &p->position);
        }
        if (--p->radius <= 0) {
            p->step++;
        }
        break;
    case 2:
        p->angle++;
        p->position.y = math_sin_angle16(p->angle << 9) * 50.0f + 1083.0f;
        if (scene_state_mode8[0] >= 3) {
            object_destroy_and_unlink(p);
        }
    }
}

void stage_intro_marker_spawn(void)
{
    Object *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(e->model, 7, 14, effect_model_bank);
        e->active = 1;
        e->flags = 15;
        e->mode = 128;
        e->player = -1;
        e->update = stage_intro_marker_tick;
    }
}

void stage_intro_slot_orbit_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        p->phase++;
        p->step = 0;
    }
    switch (p->step) {
    case 0:
        p->step++;
    case 1:
        if (--p->radius <= 0) {
            p->active = 1;
            p->radius = 3000;
            p->angle = -28960;
            p->position.z = math_cos_angle16(p->angle) * p->radius + 600.0f;
            p->position.x = math_sin_angle16(p->angle) * p->radius;
            p->position.y = 1083.0f;
            if (p->index == 0) {
                player_voice_play_at(&player_table[boss_player_index], 50, &p->position);
            }
            p->step++;
        }
        break;
    case 2:
        p->angle += 935;
        p->radius -= 100;
        if (p->radius < 100) {
            p->radius = 100;
        }
        p->position.z = math_cos_angle16(p->angle) * p->radius + 600.0f;
        p->position.x = math_sin_angle16(p->angle) * p->radius;
        p->position.y = 1083.0f;
        if (scene_state_mode8[0] >= 3) {
            p->step++;
        }
        break;
    case 3:
        p->angle += 935;
        p->radius -= 5;
        p->position.z = math_cos_angle16(p->angle) * p->radius + 600.0f;
        p->position.x = math_sin_angle16(p->angle) * p->radius;
        p->position.y = 1083.0f;
        if (p->radius < 10) {
            p->radius = 10;
            p->delay = 30;
            p->step++;
        }
        break;
    case 4:
        p->angle += 935;
        p->position.z = math_cos_angle16(p->angle) * p->radius + 600.0f;
        p->position.x = math_sin_angle16(p->angle) * p->radius;
        p->position.y = 1083.0f;
        if (--p->delay > 0) {
            break;
        }
        p->velocity.y = 0.0f;
        p->acceleration.y = 1.0f;
        if (p->index == 0) {
            player_voice_play_at(&player_table[boss_player_index], 51, &p->position);
        }
        p->step++;
        break;
    case 5:
        p->angle += 1871;
        p->radius += 10;
        if (p->radius > 150) {
            p->radius = 150;
        }
        p->position.z = math_cos_angle16(p->angle) * p->radius + 600.0f;
        p->position.x = math_sin_angle16(p->angle) * p->radius;
        p->velocity.y += p->acceleration.y;
        p->position.y += p->velocity.y;
        if (p->position.y > 3083.0f) {
            object_destroy_and_unlink(p);
        }
    }
}
#undef ActorSlot
#undef Model
#undef Object
#undef player_table
/* ==== section 3: stage_pillar_effect_objects.c ==== */
#define ActorSlot s3_ActorSlot
#define Object s3_Object
#define Part s3_Part
#define Player s3_Player
/* Stage pillar scene objects: drifting slots, rising particles, markers, the twin pillars and the rising column. */
typedef ModelPart Part;
typedef struct Object {
    signed char kind, player, variant;
    char pad3;
    void (*update)(struct Object *);
    char pad8[8];
    struct Object *owner;
    signed char state, phase, cue;
    char pad17[5];
    short timer, step, count, age;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    char pad4c[4];
    float height;
    char pad54[4];
    Vec3 origin;
    char pad64[0xa8 - 0x64];
    signed char active;
    unsigned char mode;
    char padaa[2];
    short flags;
    char padae[0xb4 - 0xae];
    float alpha, alpha2, alpha3;
    int part_count;
    Part *parts[9];
} Object;
typedef struct Player {
    char pad0[200];
    Vec3 focus;
    char pad212[248 - 212];
    Vec3 eye;
    char pad260[760 - 260];
} Player;
typedef FighterBlock ActorSlot;

#define player_table ((ActorSlot *)player_table)
extern Player camera_slots[];
extern unsigned char scene_state_mode8[];
extern signed char boss_player_index;
extern int effect_model_bank;
extern int common_model_bank;
extern Vec3 stage_projection_focus_point;
extern float stage_projection_scale_keys[];
extern int stage_projection_part_models[];
extern float stage_projection_part_scales[];


void stage_emit_random_ground_effect(int side);
void stage_ground_effect_emitter_tick(Object *o);
void stage_pillar_particle_fall_tick(Object *o);
void stage_pillar_particle_emitter_tick(Object *o);
void stage_pillar_drift_tick(Object *object);
void stage_pillar_marker_orbit_tick(Object *o);
void stage_pillar_marker_tick(Object *e);
void stage_rising_column_tick(Object *e);
void stage_spawn_rising_column(Object *owner);
void stage_projection_parts_tick(Object *e);

void actor_slot_spawn_seven(void)
{
    int i;
    Object *o;
    int n = 15;
    for (i = 0; i < 7; ++i) {
        if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
            model_bank_bind_single_part(o->parts[0], i, 14, effect_model_bank);
            o->active = 0;
            o->flags = n;
            o->mode = n + 113;
            o->player = -1;
            o->update = (void (*)(Object *))stage_intro_slot_orbit_tick;
            o->variant = i;
            o->timer = 120 + (10 * i);
        }
    }
}

void actor_slot_drift_tick(Object *o)
{
    switch (o->state) {
    case 0:
        o->state++;
    case 1:
        o->position.z -= 80.0f;
        switch (o->variant & 3) {
        case 0:
            o->spin += 364;
            break;
        case 1:
            o->spin -= 364;
            break;
        case 2:
            o->spin -= 364;
            break;
        case 3:
            o->spin += 364;
            break;
        }
        break;
    default:
        object_destroy_and_unlink(o);
    }
}

void stage_spawn_drifting_slots(void)
{
    int i, key, count;
    Object *o;
    for (i = 0; i < 48; i++) {
        key = (i & 1) + 16;
        count = model_bank_get_part_count(key, common_model_bank);
        if ((o = object_create_with_initializer(5, 0, count)) != 0) {
            model_bank_bind_object_parts(o, key, common_model_bank);
            o->active = 1;
            o->flags = 15;
            o->mode = 33;
            o->player = -1;
            o->update = actor_slot_drift_tick;
            o->variant = i;
            o->position.z = 19200.0f + -((float)(i & 254) * 800.0f) / (1.0f + 1.0f);
        }
    }
}

void stage_emit_random_ground_effect(int side)
{
    Vec3 v;
    v.x = -1000.0f + 2000.0f * ((float)(rand() % 32) / 32.0f);
    v.y = 0.0f;
    v.z = -1000.0f + 2000.0f * ((float)(rand() % 32) / 32.0f);
    switch (side) {
    case 0:
        audio_send_indexed_command_pair(64, &v);
        break;
    default:
        audio_send_indexed_command_pair(65, &v);
        break;
    }
}

void stage_ground_effect_emitter_tick(Object *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->timer = 25;
        o->step = 25;
        o->count = 0;
    }
    if (--o->timer <= 0) {
        o->timer = o->step;
        o->timer += rand() % 16;
        stage_emit_random_ground_effect(o->count);
        o->count++;
        o->count &= 1;
    }
}

void stage_spawn_ground_effect_emitter(void)
{
    Object *o;
    if ((o = object_create_with_initializer(5, 0, 0)) != 0) {
        o->active = 1;
        o->flags = 15;
        o->mode = 128;
        o->player = -1;
        o->update = stage_ground_effect_emitter_tick;
    }
}

void stage_pillar_particle_fall_tick(Object *o)
{
    switch (o->state) {
    case 0:
        o->state++;
    }
    o->height -= o->origin.y;
    o->position.y -= o->height;
    if (o->position.y < -1000.0f || scene_state_mode8[0] > 11)
        object_destroy_and_unlink(o);
}

/* manual: copies the spawn vector and initializes four signed random remainders. */
void stage_spawn_pillar_particle(position) Vec3 *position;
{
    Object *o;
    int resource;
    resource = model_bank_get_part_count(0, common_model_bank);
    if ((o = object_create_with_initializer(5, 0, resource)) == 0)
        return;
    model_bank_bind_object_parts(o, 0, common_model_bank);
    o->active = 1;
    o->flags = 31;
    o->mode = 128;
    o->player = -1;
    o->update = stage_pillar_particle_fall_tick;
    o->position = *position;
    o->height = 0.0f;
    o->origin.y = -2.0f;
    o->scale.x = 0.25f + 0.125f * (float)(rand() % 4);
    o->scale.y = o->scale.z = o->scale.x;
    o->pitch = (rand() % 32) * 2048;
    o->heading = (rand() % 32) * 2048;
    o->spin = (rand() % 32) * 2048;
}

void stage_pillar_particle_emitter_tick(Object *o)
{
    int angle;
    float radius;
    Vec3 position;
    switch (o->state) {
    case 0:
        ++o->state;
        o->timer = 60;
        o->step = 20;
        o->height = 3000.0f;
    }
    if (scene_state_mode8[0] > 11) {
        object_destroy_and_unlink(o);
        return;
    }
    if (scene_state_mode8[0] >= 10)
        o->height += 45.0f;
    if (--o->timer > 0)
        return;
    o->step *= 0.8f;
    if (o->step < 3)
        o->step = 3;
    o->timer = o->step;
    angle = (rand() % 64) * 1024;
    radius = (float)(rand() % 64 + 16) * 10.0f;
    position.z = radius * math_cos_angle16(angle);
    position.x = radius * math_sin_angle16(angle);
    if (!(position.z < 0.0f))
        position.z = -position.z;
    position.y = o->height;
    /* The original BSR passes count in R5. The callee reads position in R4. */
    stage_spawn_pillar_particle(&position, o->count);
}

void stage_spawn_pillar_emitter(void)
{
    Object *object;
    int resource = model_bank_get_part_count(1, common_model_bank);
    if ((object = object_create_with_initializer(5, 0, resource)) != 0) {
        model_bank_bind_object_parts(object, 1, common_model_bank);
        object->active = 1;
        object->flags = 15;
        object->mode = 128;
        object->player = -1;
        object->update = stage_pillar_particle_emitter_tick;
    }
}

void stage_pillar_drift_tick(Object *object)
{
    int time;
    switch (object->state) {
    case 0:
        object->state++;
    }
    if (scene_state_mode8[0] > 11) {
        object_destroy_and_unlink(object);
        return;
    }
    object->timer++;
    object->position.x = math_sin_angle16(object->timer << 14);
    object->position.y -= 1.0f + 1.0f;
    object->pitch = (int)((float)(object->timer * 8) * math_sin_angle16(object->timer << 14));
    if (!object->variant)
        object->heading += 4004;
}

void stage_spawn_pillar_drifters(void)
{
    Object *o;
    int resource;
    resource = model_bank_get_part_count(7, common_model_bank);
    if ((o = object_create_with_initializer(5, 0, resource)) != 0) {
        model_bank_bind_object_parts(o, 7, common_model_bank);
        o->active = 1;
        o->flags = 15;
        o->mode = 128;
        o->player = -1;
        o->update = stage_pillar_drift_tick;
        o->variant = 0;
        o->timer = 0;
    }
    resource = model_bank_get_part_count(8, common_model_bank);
    if ((o = object_create_with_initializer(5, 0, resource)) != 0) {
        model_bank_bind_object_parts(o, 8, common_model_bank);
        o->active = 1;
        o->flags = 15;
        o->mode = 128;
        o->player = -1;
        o->update = stage_pillar_drift_tick;
        o->variant = 1;
        o->timer = 1;
    }
}

void stage_pillar_marker_orbit_tick(Object *o)
{
    float radius;
    switch (o->state) {
    case 0:
        ++o->state;
    }
    switch (o->phase) {
    case 0:
        o->timer = 60;
        o->origin = o->position;
        if (o->variant == 4) {
            ++o->phase;
            stage_spawn_rising_column(o);
        } else {
            o->phase = 99;
            o->timer = o->variant * 5;
            o->step = o->variant * 4 + 30;
            return;
        }
        /* fall through */
    case 1:
        if (scene_state.mode[4] >= 10) {
            o->timer = 60;
            ++o->phase;
        }
        break;
    case 2:
        if (--o->timer <= 0) {
            o->timer = o->variant * 5;
            ++o->phase;
        }
        break;
    default:
        ++o->timer;
        o->pitch = (int)(math_sin_angle16((int)o->timer * 2048) * 5461.0f);
        radius = math_sin_angle16(o->pitch) * 50.0f;
        o->position.z += radius * math_cos_angle16((int)o->timer * 182);
        o->position.x += radius * math_sin_angle16((int)o->timer * 182);
        o->position.y = math_sin_angle16((int)o->timer << 13) * 30.0f;
        if (o->position.y < 0.0f)
            o->position.y = -o->position.y;
        o->position.y += o->origin.y;
        if (scene_state.mode[4] >= 10) {
            if (--o->step <= 0) {
                o->step = 20;
                effect_puff_sequence_spawn_raised(&o->position);
            }
        }
        if (scene_state.mode[4] > 11)
            object_destroy_and_unlink(o);
        break;
    }
}

void stage_spawn_pillar_markers(void)
{
    int i, count, resource;
    Object *e;
    for (i = 2; i <= 6; i++) {
        resource = i;
        count = model_bank_get_part_count(resource, common_model_bank);
        if ((e = object_create_with_initializer(5, 0, count)) != 0) {
            model_bank_bind_object_parts(e, resource, common_model_bank);
            e->active = 1;
            e->flags = 15;
            e->mode = 128;
            e->player = -1;
            e->update = stage_pillar_marker_orbit_tick;
            e->variant = i;
        }
    }
}

void stage_pillar_marker_tick(Object *e)
{
    switch (e->state) {
    case 0:
        e->state++;
        e->age = 0;
    }
    e->age++;
    if (!e->variant) {
        e->heading += 0x71c;
    } else {
        e->heading -= 0x888;
        e->scale.y = math_sin_angle16(e->age << 12) + 1.0f;
    }
    switch (e->phase) {
    case 0:
        if (e->variant != 0) {
            e->phase = 3;
        } else {
            e->phase++;
            audio_send_indexed_command_pair(68, &e->position);
        }
        /* fall through */
    case 1:
        e->scale.y += 0.005f;
        if (e->scale.y >= 0.2f)
            e->phase++;
        break;
    case 2:
        e->scale.y += 0.04f;
        if (e->scale.y >= 1.0f)
            e->phase++;
        break;
    case 3:
        if (10 <= scene_state_mode8[0])
            e->phase++;
        break;
    default:
        e->alpha -= 0.025f;
        e->alpha2 = e->alpha3 = e->alpha;
        if (e->alpha <= 0.0f)
            object_destroy_and_unlink(e);
    }
}

void stage_spawn_twin_pillars(void)
{
    Object *e;
    int count;
    count = model_bank_get_part_count(9, common_model_bank);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(e, 9, common_model_bank);
        e->active = 1;
        e->flags = 543;
        e->mode = 128;
        e->alpha = e->alpha2 = e->alpha3 = 1.0f;
        e->player = -1;
        e->update = stage_pillar_marker_tick;
        e->variant = 0;
        e->scale.z = 1.0f;
        e->scale.x = 1.0f;
        e->scale.y = 0.0f;
    }
    count = model_bank_get_part_count(10, common_model_bank);
    if ((e = object_create_with_initializer(5, 0, count)) != 0) {
        model_bank_bind_object_parts(e, 10, common_model_bank);
        e->active = 1;
        e->flags = 543;
        e->mode = 128;
        e->alpha = e->alpha2 = e->alpha3 = 1.0f;
        e->player = -1;
        e->update = stage_pillar_marker_tick;
        e->variant = 1;
        e->scale.z = 1.0f;
        e->scale.x = 1.0f;
        e->scale.y = 0.0f;
    }
}

void stage_rising_column_tick(Object *e)
{
    round_intro_pose_fighters((void *)e, 0);
    switch (e->state) {
    case 0:
        e->state++;
        e->scale.x = e->scale.y = e->scale.z = 0.0f;
        break;
    }
    switch (e->phase) {
    case 0:
        if (scene_state.mode[4] >= 10) {
            e->active = 1;
            e->position = e->owner->position;
            e->position.y -= 585.0f;
            e->scale.x = e->scale.y = e->scale.z = 0.0f;
            e->timer = 30;
            e->step = 5;
            e->phase++;
        }
        break;
    case 1:
        if (--e->step == 0)
            player_voice_play_at(&player_table[boss_player_index], 53, &e->position);
        e->position.y += 45.0f;
        e->scale.x = e->scale.y = e->scale.z += 0.033333335f;
        if (--e->timer <= 0) {
            e->phase++;
            e->cue = 0;
        }
        break;
    case 2:
        e->position.y += 45.0f;
        switch (e->cue) {
        case 0:
            if (scene_state.mode[4] >= 11) {
                player_voice_play_at(&player_table[boss_player_index], 54, &e->position);
                e->timer = 0;
                e->cue++;
            }
            break;
        case 1:
            if (scene_state.timer[0] <= 10) {
                audio_send_indexed_command_pair(69, &e->position);
                e->cue++;
            }
            break;
        }
        if (scene_state.mode[4] > 11)
            object_destroy_and_unlink(e);
        break;
    }
}

void stage_spawn_rising_column(Object *owner)
{
    Object *o;
    if ((o = object_create_with_initializer(
             1, 0, model_bank_get_part_count(11, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 11, common_model_bank);
        o->active = 0;
        o->flags = 31;
        o->mode = 128;
        o->player = -1;
        o->update = stage_rising_column_tick;
        o->owner = owner;
    }
}

void stage_projection_parts_tick(Object *e)
{
    Vec3 c, b, a;
    int i;
    float scale, ratio;
    switch (e->state) {
    case 0:
        e->state++;
    }
    b = camera_slots[scene_state.player].focus;
    b.z += 20.0f;
    a = camera_slots[scene_state.player].eye;
    vector3_subtract(&c, &a, &b);
    if (c.z == 0.0f)
        c.z = 0.00001f;
    ratio = c.y / c.z;
    c.y = b.z * ratio + b.y;
    ratio = c.x / c.z;
    c.x = b.z * ratio + b.x;
    c.z = 10.0f;
    e->position = c;
    for (i = 0; i < e->part_count; i++) {
        Part *part = e->parts[i];
        vector3_subtract(&c, &stage_projection_focus_point, &e->position);
        scale = stage_projection_scale_keys[i];
        vec3_scale_components(&c, scale, scale, scale);
        part->position = c;
    }
    if (scene_state.mode[4] >= 12)
        object_destroy_and_unlink(e);
}

void stage_spawn_projection_parts(void)
{
    Object *o;
    int i;
    Part *part;
    if ((o = object_create_with_initializer(5, 0, 9)) != 0) {
        for (i = 0; i < 9u; i++) {
            part = o->parts[i];
            model_bank_bind_single_part(part, 0, stage_projection_part_models[i],
                                        common_model_bank);
            part->flags = 63;
            part->scale.x = part->scale.y = stage_projection_part_scales[i];
            part->scale.z = 1.0f;
        }
        o->active = 1;
        o->flags = 15;
        o->mode = 128;
        o->player = -1;
        o->update = stage_projection_parts_tick;
    }
}

void stage_ground_effect_ramp_tick(Object *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
    }
    switch (o->phase) {
    case 0:
        o->phase++;
        o->timer = 3;
        o->step = 20;
        o->count = 0;
    case 1:
        if (--o->timer <= 0) {
            o->step *= 1.2f;
            if (o->step > 30)
                o->step = 30;
            o->timer = o->step;
            o->timer += rand() % 32;
            stage_emit_random_ground_effect(o->count);
            o->count++;
            o->count &= 1;
        }
        if (scene_state_mode8[0] >= 10) {
            o->timer = 3;
            o->step = 30;
            o->phase++;
        }
        break;
    case 2:
        if (--o->timer <= 0) {
            o->step *= 1.2f;
            if (o->step > 50)
                o->step = 50;
            o->timer = o->step;
            o->timer += rand() % 32;
            stage_emit_random_ground_effect(o->count);
            o->count++;
            o->count &= 1;
        }
        break;
    }
}
#undef ActorSlot
#undef Object
#undef Part
#undef Player
#undef player_table
