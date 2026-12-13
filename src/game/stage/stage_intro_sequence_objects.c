/* @unit 0c04d76c-0c04e8cc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_main_state.h"
#include "ps2_menu.h"
/* Section-local types carry a _sN suffix; calls across sections use K&R declarations. */
extern void resource_scene_bank_dispatch();
extern int model_bank_get_part_count();
extern void model_bank_bind_object_parts();
extern void model_bank_bind_single_part();
int stage_intro_pad_skip_pressed();
void stage_intro_split_logo_tick();
void stage_intro_split_logo_spawn();
extern void screen_fade_in_start();
extern void screen_fade_out_start();
extern void vector3_add();
extern void adxt_play_track_from_entry();
extern void adxt_ramp_secondary_to_silence();
extern void anim_blend_object_list_poses();
extern void anim_list_compose_model_channels();
extern void audio_stop_driver_and_clear_fades();
extern void camera_all_slots_reset_defaults();
extern void credits_sequence_spawn();
extern float math_cos_angle16();
extern void mesh_shift_uv_with_wrap();
extern int mesh_stream_begin_edit();
extern int mesh_stream_next_record();
extern int mesh_stream_read_first_vector();
extern int mesh_stream_write_first_vector();
extern void *object_create_with_initializer();
extern void object_destroy_and_unlink();
extern void object_list_update_all();
extern void object_system_reset_all();
void stage_event_spawn_sequence_model();
void stage_intro_banner_spawn();
void stage_intro_fade_spawn();
void stage_intro_fade_tick();
void stage_intro_keyframe_model_tick();
void stage_intro_prop_spawn();
void stage_intro_scene_light_spawn();
extern void stage_light_fog_apply_scene_mode();
extern void stage_spawn_end_state_fade();
extern void stage_spawn_event_fade_model();
extern void vec3_int_add();
extern void vib_stop_all_ports();
/* ---- section 1: s7.c ---- */
typedef struct {
    char pad0[4];
    unsigned char mode[6];
    char pad10[8];
    short timer[2];
} Scene_s1;
typedef Vec3 Vec3_s1;
typedef ModelPart Part_s1;
typedef struct Object_s1 {
    char pad00;
    signed char lifetime;
    char pad02[2];
    void (*tick)(struct Object_s1 *);
    char pad08[12];
    signed char initialized;
    signed char phase;
    char pad16[6];
    short key;
    char pad1e[0xa8 - 0x1e];
    unsigned char visible, render_flags;
    char padaa[2];
    unsigned short render_mode;
    char padae[0xc0 - 0xae];
    int part_count;
    Part_s1 *parts[16];
} Object_s1;

extern Scene_s1 scene_state;
extern short stage_intro_phase_durations[];
extern unsigned int screen_clear_colors[3];
extern unsigned char active_player_mask;
extern ControllerPadState controller_port_inputs[];
extern int common_model_bank;

void stage_intro_sequence_tick(void)
{
    if (scene_state.mode[4] > 0) {
        if (scene_state.mode[4] < 9) {
            if (stage_intro_pad_skip_pressed()) {
                scene_state.timer[0] = 31;
                scene_state.mode[4] = 9;
                adxt_ramp_secondary_to_silence(30, 0);
            }
        }
    }
    switch (scene_state.mode[4]) {
    case 0:
        vib_stop_all_ports();
        audio_stop_driver_and_clear_fades();
        object_system_reset_all();
        resource_scene_bank_dispatch(15);
        adxt_play_track_from_entry(0, 0);
        camera_all_slots_reset_defaults();
        stage_light_fog_apply_scene_mode(7, 0);
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        stage_intro_fade_spawn(1, 120);
        screen_fade_in_start(-1, 0, 5);
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0xff000000;
        stage_intro_split_logo_spawn();
        stage_intro_banner_spawn();
        stage_event_spawn_sequence_model(0, 8);
        scene_state.mode[4]++;
    case 1:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        scene_state.mode[4]++;
        credits_sequence_spawn();
        break;
    case 2:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        stage_spawn_event_fade_model();
        scene_state.mode[4]++;
        break;
    case 3:
        if (--scene_state.timer[0] <= 0) {
            scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
            scene_state.mode[4]++;
        }
        break;
    case 4:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        scene_state.mode[4]++;
        stage_light_fog_apply_scene_mode(7, 1);
        stage_intro_scene_light_spawn();
        break;
    case 5:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        scene_state.mode[4]++;
        break;
    case 6:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        stage_intro_fade_spawn(0, scene_state.timer[0] + 2);
        stage_spawn_end_state_fade((int)((float)(scene_state.timer[0] * 4) / 5.0f), 8);
        scene_state.mode[4]++;
        break;
    case 7:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        stage_intro_fade_spawn(1, scene_state.timer[0] + 2);
        scene_state.mode[4]++;
        break;
    case 8:
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        screen_fade_in_start(0xff000000, 0, 30);
        stage_intro_prop_spawn(11, 10);
        scene_state.mode[4]++;
        break;
    case 9:
        if (scene_state.timer[0] == 31)
            screen_fade_out_start(0xff000000, 0, 30);
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.timer[0] = stage_intro_phase_durations[scene_state.mode[4]];
        object_system_reset_all();
        screen_fade_in_start(0xff000000, 0, 30);
        stage_intro_prop_spawn(5, 11);
        scene_state.mode[4]++;
        break;
    case 10:
        if (scene_state.timer[0] == 31)
            screen_fade_out_start(0xff000000, 0, 30);
        if (--scene_state.timer[0] > 0)
            break;
        scene_state.mode[4]++;
        break;
    default:
        active_player_mask = 0;
        object_system_reset_all();
        scene_state.mode[1] = 6;
        scene_state.mode[2] = scene_state.mode[3] = scene_state.mode[4] = 0;
        scene_state.timer[0] = 0;
        break;
    }
    object_list_update_all(5);
    anim_blend_object_list_poses(5);
    anim_list_compose_model_channels(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(8);
}

int stage_intro_pad_skip_pressed(void)
{
    ControllerPadState *p;

    for (p = controller_port_inputs; p < controller_port_inputs + 4; p++) {
        if (p->pressed & 0x40)
            return 1;
    }
    return 0;
}

void stage_intro_split_logo_tick(Object_s1 *o)
{
    Part_s1 *p;

    switch (o->initialized) {
    case 0:
        o->initialized++;
        break;
    }
    switch (o->phase) {
    case 0:
        p = o->parts[1];
        p->position.y -= 180.0f;
        p = o->parts[0];
        p->position.y += 180.0f;
        o->phase++;
    case 1:
        if (scene_state.mode[4] >= 2) {
            o->phase++;
            o->key = 360;
        }
        break;
    case 2:
        p = o->parts[1];
        p->position.y += 0.5f;
        p = o->parts[0];
        p->position.y -= 0.5f;
        if (--o->key <= 0)
            o->phase++;
        break;
    case 3:
        if (scene_state.mode[4] >= 3)
            o->phase++;
        break;
    default:
        p = o->parts[1];
        p->position.y -= 1.0f;
        p = o->parts[0];
        p->position.y += 1.0f;
        if (scene_state.mode[4] >= 5)
            object_destroy_and_unlink(o);
        break;
    }
}

void stage_intro_split_logo_spawn(void)
{
    Object_s1 *o;
    int i;

    if ((o = object_create_with_initializer(5, 0, 2)) != 0) {
        for (i = 0; i < o->part_count; i++)
            model_bank_bind_single_part(o->parts[i], 0, i + 7, common_model_bank);
        o->visible = 1;
        o->render_mode = 15;
        o->render_flags = 128;
        o->lifetime = -1;
        o->tick = stage_intro_split_logo_tick;
    }
}
/* ---- section 2: stage_intro_banner_and_fade_objects.c ---- */
extern char stage_intro_banner_uv_script[];
typedef Vec3 Vec3_s2;
typedef Ang3 Angles_s2;
typedef struct {
    unsigned char enabled;
    char pad01[5];
    unsigned short flags;
    void *mesh;
    char pad0c[12];
    Vec3_s2 color;
    char pad24[72];
    Vec3_s2 position;
    Angles_s2 rotation;
    Vec3_s2 scale;
} Part_s2;

typedef struct Object_s2 {
    char pad00;
    signed char lifetime, kind;
    char pad03;
    void (*tick)(struct Object_s2 *);
    char pad08[12];
    signed char initialized;
    signed char phase;
    char pad16[2];
    signed char motion_phase, motion_timer, fade_timer, variant;
    short key, frame, part_index, part_timer;
    char pad24[4];
    Vec3_s2 position;
    Angles_s2 rotation;
    Vec3_s2 scale, velocity, acceleration;
    char pad64[68];
    unsigned char visible, render_flags;
    char padaa[2];
    unsigned short render_mode;
    char padae[2];
    float opacity;
    char padb4[16];
    struct {
        Part_s2 *m[16];
    } pl;
} Object_s2;

typedef struct {
    int frame;
    unsigned int flags;
    Vec3_s2 position;
    Angles_s2 rotation;
} KeyFrame_s2;

extern ScreenRenderState screen_render_state;
extern unsigned char scene_state_mode8;
extern int common_model_bank;

extern int stage_intro_banner_models[3];
void stage_intro_banner_tick(Object_s2 *object)
{
    int zero = 0;

    switch (object->initialized) {
    case 0:
        object->initialized++;
        object->phase = zero;
        object->pl.m[1]->enabled = zero;
        break;
    }
    mesh_shift_uv_with_wrap(object->pl.m[0]->mesh, stage_intro_banner_uv_script);
    object->pl.m[2]->position.x += 0.6f;
    switch (object->phase) {
    case 0:
        if (scene_state.mode[4] >= 2) {
            object->pl.m[2]->enabled = 1;
            object->pl.m[2]->flags &= 0xfbff;
            object->key = 25;
            object->pl.m[1]->enabled = zero;
            stage_intro_fade_spawn(0, 30);
            object->phase++;
        }
        break;
    case 1:
        if (--object->key <= 0) {
            object->phase++;
            object->pl.m[2]->enabled = zero;
            object->pl.m[1]->enabled = 1;
            stage_intro_fade_spawn(1, 150);
        }
        break;
    default:
        object->pl.m[1]->position.x += 0.2f;
        if (scene_state.mode[4] >= 6)
            object_destroy_and_unlink(object);
        break;
    }
}

void stage_intro_banner_spawn(void)
{
    Object_s2 *object;
    int i;
    if ((object = object_create_with_initializer(5, 0, 3)) == 0)
        return;
    for (i = 0; (unsigned int)i < 3; ++i)
        model_bank_bind_single_part(object->pl.m[i], 0, stage_intro_banner_models[i],
                                    common_model_bank);
    object->visible = 1;
    object->render_mode = 15;
    object->render_flags = 128;
    object->lifetime = -1;
    object->tick = stage_intro_banner_tick;
}

void stage_intro_fade_tick(Object_s2 *object)
{
    Part_s2 *part = object->pl.m[0];
    switch (object->initialized) {
    case 0:
        ++object->initialized;
        if (object->kind != 0)
            part->color.x = part->color.y = part->color.z = 1.0f;
        else
            part->color.x = part->color.y = part->color.z = 0.0f;
        break;
    }
    if (object->kind != 0) {
        part->color.z -= 1.0f / (float)object->key;
        if (!(part->color.z > 0.0f))
            object_destroy_and_unlink(object);
        else
            part->color.x = part->color.y = part->color.z;
    } else {
        part->color.z += 1.0f / (float)object->key;
        if (!(part->color.z < 1.0f))
            object_destroy_and_unlink(object);
        else
            part->color.x = part->color.y = part->color.z;
    }
}

void stage_intro_fade_spawn(kind, delay) int kind;
int delay;
{
    Object_s2 *object;
    Part_s2 *part;
    if ((object = object_create_with_initializer(5, 0, 1)) != 0) {
        part = object->pl.m[0];
        model_bank_bind_single_part(part, 0, 6, common_model_bank);
        part->flags = 543;
        part->scale.x = part->scale.y = 2.0f;
        object->visible = 1;
        object->render_mode = 15;
        object->render_flags = 128;
        object->lifetime = -1;
        object->kind = kind;
        object->tick = stage_intro_fade_tick;
        object->key = (short)delay;
    }
}

void stage_intro_prop_tick(Object_s2 *object)
{
    switch (object->initialized) {
    case 0:
        ++object->initialized;
        /* fall through */
    default:
        if (scene_state.mode[4] >= object->key)
            object_destroy_and_unlink(object);
        break;
    }
}

void stage_intro_prop_spawn(kind, delay) int kind;
int delay;
{
    Object_s2 *object;
    if ((object = object_create_with_initializer(
             5, 0, model_bank_get_part_count(kind, common_model_bank))) != 0) {
        model_bank_bind_object_parts(object, kind, common_model_bank);
        object->visible = 1;
        object->render_mode = 15;
        object->render_flags = 128;
        object->lifetime = -1;
        object->tick = stage_intro_prop_tick;
        object->key = (short)delay;
    }
}

void stage_intro_scene_light_tick(Object_s2 *object)
{
    ScreenRenderState *scene = &screen_render_state;
    int intensity;
    switch (object->initialized) {
    case 0:
        object->initialized++;
        object->key = 60;
        scene->color[0] = scene->color[1] = scene->color[2] = 0;
        /* fall through */
    case 1:
        scene->color[0] = ((intensity = object->key * 255 / 60) << 16) | (intensity << 8) |
                          intensity | 0xff000000;
        scene->color[1] = scene->color[2] = scene->color[0];
        if ((short)--object->key <= 0)
            object->initialized++;
        break;
    default:
        if (scene_state.mode[4] >= 8)
            object_destroy_and_unlink(object);
        break;
    }
}

void stage_intro_scene_light_spawn(void)
{
    Object_s2 *object;
    if ((object = object_create_with_initializer(
             5, 0, model_bank_get_part_count(10, common_model_bank))) != 0) {
        model_bank_bind_object_parts(object, 10, common_model_bank);
        object->visible = 1;
        object->render_mode = 15;
        object->render_flags = 128;
        object->lifetime = -1;
        object->tick = stage_intro_scene_light_tick;
    }
}

void stage_intro_calc_angle_step(int *step, int target, int current, float duration)
{
    *step = (int)((float)(target - current) / duration);
    if (*step > 32768)
        *step -= 32768;
    if (*step < -32768)
        *step += 32768;
}

extern KeyFrame_s2 *stage_intro_keyframe_tracks[];

void stage_intro_keyframe_model_tick(Object_s2 *object)
{
    Part_s2 *model;
    KeyFrame_s2 *keys;
    float duration;
    float square;
    float diff;
    float speed;
    Vec3_s2 vertex;
    Part_s2 *part;
    int angle;
    int i;

    model = object->pl.m[0];
    keys = stage_intro_keyframe_tracks[object->kind];
    switch (object->initialized) {
    case 0:
        object->key = 0;
        object->frame = 0;
        object->part_index = 7;
        object->part_timer = 0;
        object->fade_timer = 0;
        object->motion_phase = 0;
        object->motion_timer = 0;
        model->flags = 1;
        object->position = keys[0].position;
        object->rotation = keys[0].rotation;
        object->rotation = keys[0].rotation;
        object->pl.m[2]->rotation.y = 0;
        object->pl.m[12]->position.y -= 20.0f;
        object->initialized++;
    }
    if (scene_state.mode[4] >= object->variant) {
        object_destroy_and_unlink(object);
        return;
    }
    if (++object->frame >= keys[object->key].frame) {
        object->key++;
        duration = (float)(keys[object->key].frame - keys[object->key - 1].frame);
        if (keys[object->key].flags & 2) {
            model->rotation.z = keys[object->key].rotation.z;
        } else {
            stage_intro_calc_angle_step(&model->rotation.x, keys[object->key].rotation.x,
                                        object->rotation.x, duration);
            stage_intro_calc_angle_step(&model->rotation.y, keys[object->key].rotation.y,
                                        object->rotation.y, duration);
            stage_intro_calc_angle_step(&model->rotation.z, keys[object->key].rotation.z,
                                        object->rotation.z, duration);
        }
        if (keys[object->key].flags & 1) {
            object->velocity.x = (keys[object->key].position.x - object->position.x) / duration;
            object->velocity.y = (keys[object->key].position.y - object->position.y) / duration;
            object->velocity.z = (keys[object->key].position.z - object->position.z) / duration;
            object->acceleration.x = 0.0f;
            object->acceleration.y = 0.0f;
            object->acceleration.z = 0.0f;
        } else {
            square = duration * duration;
            diff = keys[object->key].position.x - object->position.x;
            speed = object->velocity.x;
            diff -= duration * speed * 2.0f;
            object->acceleration.x = diff / square;
            diff = keys[object->key].position.y - object->position.y;
            speed = object->velocity.y;
            diff -= duration * speed * 2.0f;
            object->acceleration.y = diff / square;
            diff = keys[object->key].position.z - object->position.z;
            speed = object->velocity.z;
            diff -= duration * speed * 2.0f;
            object->acceleration.z = diff / square;
        }
        if (keys[object->key].flags & 64) {
            object->visible = 0;
        } else {
            object->visible = 1;
        }
        if (keys[object->key].flags & 128) {
            object->render_mode |= 0x400;
            object->opacity = 0.0f;
        } else {
            object->render_mode &= 0xfbff;
        }
        if (keys[object->key].flags & 16) {
            part = object->pl.m[6];
            part->flags = part->flags | 0x200;
            part->color.x = 1.0f;
            part->color.y = part->color.z = part->color.x;
            for (i = 7; i <= 11; i++) {
                part = object->pl.m[i];
                part->flags = part->flags | 0x200;
                part->color.x = part->color.y = part->color.z = 1.0f;
            }
        }
        if (keys[object->key].flags & 32) {
            object->render_mode |= 0x400;
            object->opacity = 1.0f;
            object->fade_timer = (int)duration;
        }
        if (keys[object->key].flags & 512) {
            object->pl.m[2]->rotation.y = 0;
            object->pl.m[12]->position.y -= 20.0f;
        }
    }
    part = object->pl.m[0];
    vector3_add(&object->velocity, &object->velocity, &object->acceleration);
    vector3_add(&object->position, &object->position, &object->velocity);
    vec3_int_add(&object->rotation, &object->rotation, &part->rotation);
    if (keys[object->key].flags & 4) {
        if (object->frame & 2) {
            object->position.y += 5.0f;
        } else {
            object->position.y -= 5.0f;
        }
    } else {
        if (object->frame & 64) {
            object->position.y += 0.1f;
        } else {
            object->position.y -= 0.1f;
        }
    }
    if (keys[object->key].flags & 8) {
        object->scale.x -= 0.0055555557f;
        if (!(object->scale.x > 0.0f)) {
            object->scale.x = 0.0f;
        }
        object->scale.y = object->scale.z = object->scale.x;
    }
    if (keys[object->key].flags & 16) {
        part = object->pl.m[6];
        duration = (float)(keys[object->key].frame - keys[object->key - 1].frame);
        part->color.x -= 1.0f / duration;
        if (part->color.x < 0.0f) {
            part->color.x = 0.0f;
        }
        part->color.y = part->color.z = part->color.x;
    }
    if (keys[object->key].flags & 128) {
        object->opacity += 0.008333334f;
        if (object->opacity > 1.0f) {
            object->opacity = 1.0f;
        }
    }
    if (keys[object->key].flags & 32) {
        object->opacity -= 1.0f / (float)object->fade_timer;
    }
    part = object->pl.m[3];
    angle = object->frame << 12;
    mesh_stream_begin_edit(object->pl.m[4]->mesh, part->mesh);
    while (!mesh_stream_next_record()) {
        mesh_stream_read_first_vector(&vertex);
        vertex.y += math_cos_angle16(angle) * vertex.z / 14.0f;
        mesh_stream_write_first_vector(&vertex);
        angle += 3640;
    }
    part = object->pl.m[1];
    part->rotation.z += 546;
    part = object->pl.m[11];
    part->rotation.y += 728;
    object->part_timer++;
    if (object->part_timer > 2) {
        object->part_timer = 0;
        object->part_index++;
        if (object->part_index > 10) {
            object->part_index = 7;
        }
    }
    for (i = 7; i <= 10; i++) {
        if (i == object->part_index) {
            object->pl.m[i]->enabled = 1;
        } else {
            object->pl.m[i]->enabled = 0;
        }
    }
    if (keys[object->key].flags & 256) {
        switch (object->motion_phase) {
        case 0:
            object->motion_timer = 100;
            object->motion_phase++;
            /* fall through */
        case 1:
            if (--object->motion_timer <= 0) {
                object->motion_timer = 20;
                object->motion_phase++;
            }
            break;
        case 2:
            object->pl.m[2]->rotation.y += 409;
            if (--object->motion_timer <= 0) {
                object->motion_timer = 10;
                object->motion_phase++;
            }
            break;
        case 3:
            if (--object->motion_timer <= 0) {
                object->motion_timer = 30;
                object->motion_phase++;
            }
            break;
        case 4:
            object->pl.m[2]->rotation.y -= 273;
            object->pl.m[12]->position.y += 0.6667f;
            if (--object->motion_timer <= 0) {
                object->motion_timer = 15;
                object->motion_phase++;
            }
            break;
        case 5:
            object->pl.m[12]->position.y += 0.6667f;
            if (--object->motion_timer <= 0) {
                object->motion_timer = 5;
                object->motion_phase++;
            }
            break;
        case 6:
            object->pl.m[12]->position.y -= 2.0f;
            if (--object->motion_timer <= 0) {
                object->motion_phase++;
            }
            break;
        }
    }
}
/* ---- section 3: stage_event_model_fade.c ---- */
typedef struct Part_s3 {
    char enabled;
    char pad01[19];
    float opacity;
    float x_scale;
    float y_scale;
    float scale;
} Part_s3;
typedef struct Object_s3 {
    char pad00;
    signed char lifetime;
    signed char kind;
    char pad03;
    void (*tick)(struct Object_s3 *);
    char pad08[12];
    signed char initialized;
    signed char phase;
    char pad16[5];
    signed char variant;
    char pad1c[36];
    float x_scale, y_scale, z_scale;
    char pad4c[92];
    char visible;
    unsigned char render_flags;
    char padaa[2];
    short render_mode;
    char padae[22];
    Part_s3 *parts[5];
} Object_s3;

void stage_event_spawn_sequence_model(kind, variant) int kind;
int variant;
{
    Object_s3 *object;

    if ((object = object_create_with_initializer(
             5, 0, model_bank_get_part_count(9, common_model_bank))) != 0) {
        model_bank_bind_object_parts(object, 9, common_model_bank);
        object->visible = 1;
        object->render_mode = 31;
        object->render_flags = 128;
        object->parts[4]->enabled = 0;
        object->x_scale = object->y_scale = object->z_scale = 1.0f;
        object->lifetime = -1;
        object->tick = (void (*)(Object_s3 *))stage_intro_keyframe_model_tick;
        object->kind = kind;
        object->variant = variant;
    }
}

void stage_event_tick_model_fade(Object_s3 *object)
{
    Part_s3 *part = object->parts[0];
    float step;

    switch (object->initialized) {
    case 0:
        object->initialized++;
        part->opacity = 0.0f;
        break;
    }
    step = 0.0111111114f;
    switch (object->phase) {
    case 0:
        part->opacity += step;
        if (1.0f > part->opacity)
            break;
        part->opacity = 1.0f;
        goto advance;
    case 1:
        if (scene_state_mode8 < 6)
            break;
    advance:
        object->phase++;
        break;
    default:
        if (!((part->opacity = part->opacity - step) > 0.0f)) {
            object_destroy_and_unlink(object);
            return;
        }
        part->x_scale = part->y_scale = part->scale;
        break;
    }
}
