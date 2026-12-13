/* @unit 0c0f8298-0c0f94cc @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_camera.h"

typedef struct SkyFlashObj SkyFlashObj;
struct SkyFlashObj {
    signed char active, id, variant;
    char pad3;
    void (*callback)(SkyFlashObj *);
    char pad8[12];
    signed char phase, subphase;
    char pad22[6];
    short timer, count;
    char pad32[8];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad76[92];
    signed char visible;
    unsigned char s169;
    char pad170[2];
    short fade;
    char pad174[6];
    Vec3 color;
};

typedef struct {
    int frame;
    int flags;
    Vec3 pos;
    int rot;
    int spin;
} PathKey;

typedef struct {
    unsigned char visible;
    char pad1[5];
    short mode;
    int texture;
    char pad12[108];
    int pitch_delta, yaw_delta, roll_delta;
} PathModel;

typedef struct PathObject PathObject;
struct PathObject {
    signed char type, owner, key;
    char pad3;
    void (*update)(PathObject *);
    char pad8[12];
    signed char phase;
    char pad21[7];
    short keyframe, age;
    char pad32[2];
    short deadline;
    char pad36[4];
    Vec3 pos;
    int pitch, yaw, roll;
    Vec3 scale, velocity, acceleration;
    char pad100[68];
    unsigned char visible, layer;
    char padaa[2];
    short flags;
    char padae[22];
    PathModel *models[5];
};

typedef struct FadeModel {
    char pad0[6];
    short flags;
} FadeModel;
typedef struct FadeObject {
    char pad0;
    signed char unk1;
    signed char fading_out;
    char pad3;
    void (*update)(struct FadeObject *);
    char pad8[12];
    signed char state;
    signed char step;
    char pad16[6];
    short duration;
    char pad1e[4];
    short end_frame;
    char pad24[132];
    unsigned char unk_a8;
    unsigned char unk_a9;
    char padaa[2];
    unsigned short unk_ac;
    char padae[2];
    float alpha;
    char padb4[16];
    FadeModel *model;
} FadeObject;

typedef struct CurtainEffect CurtainEffect;
typedef struct {
    char pad0[8];
    void *display;
} CurtainPart;
struct CurtainEffect {
    char pad0;
    signed char kind, variant;
    char pad3;
    void (*tick)(CurtainEffect *);
    void *owner;
    char padc[8];
    signed char phase, subphase;
    char pad16[6];
    short duration, countdown, timer;
    char pad22[6];
    Vec3 position;
    char pad34[116];
    unsigned char active, alpha;
    char padaa[2];
    unsigned short draw_flags;
    char padae[2];
    float opacity;
    Vec3 fade;
    char padc0[4];
    CurtainPart *part[3];
};

typedef struct BlinkObj {
    char pad0;
    signed char tag;
    signed char variant;
    char pad3;
    void (*tick)(struct BlinkObj *);
    char pad8[12];
    signed char state;
    signed char phase;
    char pad22[6];
    short timer;
    short wait;
    char pad32[8];
    Vec3 at40;
    char pad52[12];
    float a, b, c;
    char pad76[92];
    signed char flag;
    unsigned char flag2;
    char pad170[2];
    short flags;
    char pad174[6];
    float x, y, z;
} BlinkObj;

typedef struct {
    signed char pad[20];
    signed char phase;
    signed char pad21[7];
    short timer;
    signed char pad30[10];
    float x, y, z;
} RandomPosObject;

typedef struct {
    int wait, rise, fade;
} LightStep;


typedef struct LightObject {
    char pad0[20];
    signed char initialized, phase;
    char pad1[6];
    short timer, scratch, tick, step;
    char pad2[4];
    Vec3 position;
    char pad3[116];
    signed char visible;
    char pad4[3];
    short flags;
    char pad5[6];
    Vec3 color;
} LightObject;

typedef struct {
    char pad0[4];
    unsigned char phase[5];
    char pad9[9];
    short seq_timer[4];
    char pad20[648];
    signed char music_cycle[1];
} SceneState;

extern const short stage_ending_phase_durations[];
extern const short effect_sky_flash_first_timers[];
extern const short effect_sky_flash_repeat_timers[];
extern const Vec3 stage_transition_curtain_positions[];
extern int stage_transition_curtain_models[];
extern char result_panel_blink_timers[];
extern char result_panel_blink_offsets[];
extern int stage_ending_text_models[];
extern PathKey *stage_ending_mesh_paths[];
extern char stage_ending_light_steps[];
extern int common_model_bank;
extern CameraSlot camera_slots[];
extern SceneState scene_state;
extern unsigned char scene_state_mode7;
extern signed char debug_camera_selected;
extern unsigned int screen_clear_colors[3];
extern signed char game_settings;

extern int rand(void);
extern int resource_scene_bank_dispatch(int);
extern int model_bank_get_part_count(int, int);
extern void mesh_stream_begin_edit(int, int);
extern int mesh_stream_next_record(void);
extern void mesh_stream_read_first_vector(Vec3 *);
extern void mesh_stream_write_first_vector(Vec3 *);
extern void anim_list_compose_model_channels(int);
extern int model_bank_bind_object_parts(void *, int, int);
extern void stage_light_fog_apply_scene_mode(int, int);
extern void object_destroy_and_unlink(void *);
extern void *object_create_with_initializer(int, int, int);
extern void object_system_reset_all(void);
extern void object_list_update_all(int);
extern void camera_apply_command_variant(int, int);
extern void screen_fade_in_start(int, int, int);
extern void screen_fade_out_start(int, int, int);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void camera_all_slots_reset_defaults(void);
extern void sound_load_primary_voice_banks(int, int, int, int, int);
extern int adxt_play_track_from_entry(int, int);
extern void audio_send_indexed_command_pair(int, int);
extern void stage_spawn_round_gate(void);
extern void stage_round_gate_banner_spawn(void);
extern void stage_ending_banner_spin_spawn(void);
extern void result_panel_spawn_transition_sprite(void);
extern void result_panel_color_transition_spawn(void);
extern void sequence_spawn_text_model(int, int);
extern float math_cos_angle16(int);
extern void vec3_int_add(char *, char *, char *);
extern void vector3_add(void *, void *, void *);
extern void vector3_subtract(Vec3 *, void *, void *);
extern float vector3_normalize_and_get_length(Vec3 *);

void effect_tick_random_sky_flash(SkyFlashObj *e)
{
    float zero;
    zero = 0.0f;
    switch (e->phase) {
    case 0:
        e->phase++;
        e->subphase = 0;
        e->color.x = (e->color.y = (e->color.z = zero));
        e->timer = effect_sky_flash_first_timers[e->variant];
        e->count = 0;
    }
    switch (e->subphase) {
    case 0:
        if (--e->timer <= 0) {
            e->subphase++;
            e->color.x = (e->color.y = (e->color.z = 1.0f));
            e->position.x = ((float)((rand() % 32) - 16)) * 20.0f;
            e->position.y = ((float)(rand() % 32)) * 5.0f;
            e->position.z = (((float)(-e->variant)) * 1000.0f) + 200.0f;
            if (!(e->count & 3)) {
                if ((e->variant == 0) && (e->count & 4))
                    audio_send_indexed_command_pair(1, 0);
                else
                    audio_send_indexed_command_pair(2, 0);
            }
            e->count++;
        }
        break;
    case 1:
        e->color.x = (e->color.y = e->color.z);
        e->color.z -= 0.05f;
        if (e->color.z > 0.0f)
            break;
        e->color.x = (e->color.y = (e->color.z = zero));
        e->timer = ((rand() % 2) + 1) * effect_sky_flash_repeat_timers[e->variant];
        e->subphase = 0;
    }
    if (scene_state_mode7 >= 14)
        object_destroy_and_unlink(e);
}

void effect_spawn_random_sky_flash(int variant)
{
    SkyFlashObj *o;
    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(14, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 14, common_model_bank);
        o->visible = 1;
        o->fade = 543;
        o->s169 = 128;
        o->id = -1;
        o->callback = effect_tick_random_sky_flash;
        o->variant = variant;
        o->scale.x = (o->scale.y = (o->scale.z = 1.0f));
    }
}

void effect_update_keyframed_mesh(PathObject *e)
{
    PathModel *o = e->models[4];
    PathKey *path = stage_ending_mesh_paths[e->key];
    float d;
    Vec3 s;
    int ang;
    switch (e->phase) {
    case 0:
        e->keyframe = 0;
        e->age = 0;
        o->mode = 1;
        e->pos = path[0].pos;
        e->pitch = path[0].rot;
        e->roll = path[0].spin;
        e->phase++;
    }
    if (scene_state.phase[3] >= e->deadline) {
        object_destroy_and_unlink((char *)e);
        return;
    }
    if ((++e->age >= path[e->keyframe].frame)) {
        e->keyframe++;
        d = (float)(path[e->keyframe].frame - path[e->keyframe - 1].frame);
        if (path[e->keyframe].flags & 2) {
            o->pitch_delta = (int)((float)(path[e->keyframe].rot - e->pitch) / d);
            o->yaw_delta = 0;
            o->roll_delta = 0;
        } else {
            o->pitch_delta = (int)((float)(path[e->keyframe].rot - e->pitch) / d);
            o->yaw_delta = 0;
            o->roll_delta = (int)((float)(path[e->keyframe].spin - e->roll) / d);
        }
        if (path[e->keyframe].flags & 1) {
            e->velocity.x = (path[e->keyframe].pos.x - e->pos.x) / d;
            e->velocity.y = (path[e->keyframe].pos.y - e->pos.y) / d;
            e->velocity.z = (path[e->keyframe].pos.z - e->pos.z) / d;
            e->acceleration.x = 0.0f;
            e->acceleration.y = 0.0f;
            e->acceleration.z = 0.0f;
        } else {
            float d2 = d * d;
            float diff, speed;
            diff = path[e->keyframe].pos.x - e->pos.x;
            speed = e->velocity.x;
            e->acceleration.x = (diff - d * speed * 2.0f) / d2;
            diff = path[e->keyframe].pos.y - e->pos.y;
            speed = e->velocity.y;
            e->acceleration.y = (diff - d * speed * 2.0f) / d2;
            diff = path[e->keyframe].pos.z - e->pos.z;
            speed = e->velocity.z;
            e->acceleration.z = (diff - d * speed * 2.0f) / d2;
        }
        if (path[e->keyframe].flags & 16)
            audio_send_indexed_command_pair(0, 0);
    }
    vector3_add(&e->velocity, &e->velocity, &e->acceleration);
    vector3_add(&e->pos, &e->pos, &e->velocity);
    vec3_int_add((char *)&e->pitch, (char *)&e->pitch, (char *)&o->pitch_delta);
    if (path[e->keyframe].flags & 2)
        e->models[0]->roll_delta += path[e->keyframe].spin;
    else
        e->models[0]->roll_delta = 0;
    if (path[e->keyframe].flags & 4) {
        if (e->age & 2)
            e->pos.y += 5.0f;
        else
            e->pos.y -= 5.0f;
    } else {
        if (e->age & 64)
            e->pos.y += 0.1f;
        else
            e->pos.y -= 0.1f;
    }
    if (path[e->keyframe].flags & 8) {
        e->scale.x -= 0.003030303f;
        if (!(e->scale.x > 0.0f))
            e->scale.x = 0.0f;
        e->scale.y = e->scale.z = e->scale.x;
    }
    {
        PathModel *m3 = e->models[3];
        ang = e->age * 4096;
        mesh_stream_begin_edit(e->models[4]->texture, m3->texture);
    }
    while (!mesh_stream_next_record()) {
        mesh_stream_read_first_vector(&s);
        s.y += math_cos_angle16(ang) * s.z / 14.0f;
        mesh_stream_write_first_vector(&s);
        ang += 3640;
    }
    {
        PathModel *end = e->models[1];
        end->roll_delta = end->roll_delta + 182;
        end->visible = e->age & 1;
    }
}

void effect_spawn_keyframed_mesh(int a4, int a5)
{
    int t1;
    PathObject *o;
    t1 = model_bank_get_part_count(9, common_model_bank);
    if ((o = object_create_with_initializer(5, 0, t1)) != 0) {
        model_bank_bind_object_parts(o, 9, common_model_bank);
        o->visible = 1;
        o->flags = 0x1F;
        o->layer = 0x80;
        o->models[4]->visible = 0;
        o->scale.x = o->scale.y = o->scale.z = 1.0f;
        o->owner = -1;
        o->update = effect_update_keyframed_mesh;
        o->key = a4;
        o->deadline = a5;
    }
}

void effect_update_timed_model_fade(FadeObject *p)
{
    float max = 0.73f;

    switch (p->state) {
    case 0:
        ++p->state;
        if (p->fading_out)
            p->alpha = max;
        else
            p->alpha = 0.0f;
    }
    if (p->fading_out) {
        p->alpha -= max / p->duration;
        if (!(p->alpha > 0.0f))
            p->alpha = 0.0f;
    } else {
        p->alpha += max / p->duration;
        if (!(max > p->alpha))
            p->alpha = max;
        goto expire_check;
    }
expire_check:
    if (scene_state_mode7 >= p->end_frame)
        object_destroy_and_unlink(p);
}

void effect_spawn_timed_model_fade(int fading_out, int duration, int end_frame)
{
    FadeObject *o;
    FadeModel *model;

    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(20, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 20, common_model_bank);
        model = o->model;
        model->flags = 15;
        o->unk_a8 = 1;
        o->unk_ac = 1039;
        o->unk_a9 = 128;
        o->unk1 = -1;
        o->fading_out = fading_out;
        o->update = effect_update_timed_model_fade;
        o->duration = duration;
        o->end_frame = end_frame;
    }
}

void stage_transition_curtain_tick(CurtainEffect *effect)
{
    SceneState *transition = &scene_state;
    switch (effect->phase) {
    case 0:
        ++effect->phase;
        effect->duration = effect->countdown = transition->seq_timer[0];
        effect->position = stage_transition_curtain_positions[effect->variant];
        break;
    }
    if (effect->countdown != 0) {
        float travel;
        --effect->countdown;
        travel = 7700.0f;
        if (effect->variant == 0)
            effect->position.x += travel / effect->duration;
        else
            effect->position.x -= travel / effect->duration;
    }
    if (transition->phase[3] >= 12)
        object_destroy_and_unlink(effect);
}

void stage_transition_curtain_spawn(void)
{
    CurtainEffect *effect;
    unsigned int i;
    for (i = 0; i < 2; i++) {
        int count =
            model_bank_get_part_count(stage_transition_curtain_models[i], common_model_bank);
        if ((effect = object_create_with_initializer(5, 0, count)) != 0) {
            model_bank_bind_object_parts(effect, stage_transition_curtain_models[i],
                                         common_model_bank);
            effect->active = 1;
            effect->draw_flags = 15;
            effect->alpha = 128;
            effect->kind = -1;
            effect->tick = stage_transition_curtain_tick;
            effect->variant = i;
        }
    }
}

void effect_screen_fade_hold_tick(FadeObject *p)
{
    unsigned char *clock;

    switch (p->state) {
    case 0:
        ++p->state;
        p->alpha = 1.0f;
    }
    clock = &scene_state_mode7;
    switch (p->step) {
    case 0:
        if (*clock >= 6) {
            p->duration = 0;
            ++p->step;
        }
        break;
    case 1:
        if (--p->duration <= 0)
            ++p->step;
        break;
    case 2:
        p->alpha -= 0.00225f;
        if (!(p->alpha > 0.73f))
            ++p->step;
        break;
    case 3:
        if (*clock >= p->end_frame)
            ++p->step;
        break;
    default:
        p->alpha -= 0.012166667f;
        if (!(p->alpha > 0.0f))
            object_destroy_and_unlink(p);
        break;
    }
}

void effect_spawn_screen_fade_hold(int end_frame)
{
    FadeObject *o;
    FadeModel *model;

    if ((o = object_create_with_initializer(
             5, 0, model_bank_get_part_count(20, common_model_bank))) != 0) {
        model_bank_bind_object_parts(o, 20, common_model_bank);
        model = o->model;
        model->flags = 15;
        o->unk_a8 = 1;
        o->unk_ac = 1039;
        o->unk_a9 = 128;
        o->unk1 = -1;
        o->update = effect_screen_fade_hold_tick;
        o->end_frame = end_frame;
    }
}

void result_panel_blink_fade(BlinkObj *o)
{
    switch (o->state) {
    case 0:
        o->state++;
        o->phase = 0;
        o->x = o->y = o->z = 0.0f;
        o->timer = ((short *)result_panel_blink_timers)[o->variant];
        o->wait = 0;
    }
    switch (o->phase) {
    case 0:
        if (--o->timer > 0)
            return;
        o->phase++;
        o->x = o->y = o->z = 1.0f;
        o->at40 = ((Vec3 *)result_panel_blink_offsets)[o->variant];
        if (o->variant)
            audio_send_indexed_command_pair(1, 0);
        else
            audio_send_indexed_command_pair(2, 0);
        return;
    case 1:
        o->z -= 0.05f;
        if (!(o->z > 0.0f)) {
            object_destroy_and_unlink(o);
            return;
        }
        o->x = o->y = o->z;
        break;
    }
}

void result_panel_spawn_kind_blink(int kind)
{
    BlinkObj *obj;

    if ((obj = object_create_with_initializer(
             5, 0, model_bank_get_part_count(14, common_model_bank))) != 0) {
        int n = 1;
        model_bank_bind_object_parts(obj, 14, common_model_bank);
        obj->flag = n;
        obj->flags = 543;
        obj->flag2 = n + 127;
        obj->tag = -1;
        obj->tick = result_panel_blink_fade;
        obj->variant = kind;
        obj->a = obj->b = obj->c = 1.0f;
    }
}

void object_init_random_position_and_raise(RandomPosObject *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
        p->timer = 0;
        p->x = (float)(rand() % 128 - 64) * 32.0f;
        p->z = -1400.0f + 32.0f * (float)(rand() % 128 - 64);
        p->y = 500.0f + 32.0f * (float)(rand() % 128 - 64);
        break;
    }
    p->y += 40.0f;
}

void effect_camera_light_tick(LightObject *e)
{
    CameraSlot *cam = &camera_slots[debug_camera_selected];
    float zero = 0.0f;
    float half;
    const LightStep *steps = (const LightStep *)stage_ending_light_steps;
    Vec3 v;

    switch (e->initialized) {
    case 0:
        e->initialized++;
        e->scratch = 0;
        e->tick = 0;
        e->step = 0;
        e->phase = 0;
        e->timer = steps[e->step].wait;
        e->flags |= 0x200;
        e->color.z = zero;
        e->color.y = zero;
        e->color.x = zero;
        e->visible = 0;
        break;
    }
    vector3_subtract(&v, &cam->eye[1], &cam->look[1]);
    vector3_normalize_and_get_length(&v);
    vec3_scale_components(&v, 640.0f, 640.0f, 640.0f);
    e->position = cam->look[1];
    vector3_add(&e->position, &e->position, &v);
    e->tick++;
    half = 0.5f;
    switch (e->phase) {
    case 0:
        if (--e->timer > 0)
            return;
        e->phase++;
        e->timer = steps[e->step].rise;
        e->color.z = half;
        e->color.y = half;
        e->color.x = half;
        e->visible = 1;
        break;
    case 1:
        e->visible = e->tick & 1;
        if (--e->timer > 0)
            return;
        e->phase++;
        e->timer = steps[e->step].fade;
        e->color.z = half;
        e->color.y = half;
        e->color.x = half;
        break;
    case 2:
        e->visible = e->tick & 1;
        e->color.z -= half / (float)steps[e->step].fade;
        if (e->color.z < 0.0f)
            e->color.z = zero;
        e->color.x = e->color.y = e->color.z;
        if (--e->timer > 0)
            return;
        e->step++;
        if ((unsigned)e->step > 5) {
            object_destroy_and_unlink(e);
            break;
        }
        e->phase = 0;
        e->timer = steps[e->step].wait;
        e->color.z = zero;
        e->color.y = zero;
        e->color.x = zero;
        e->visible = 0;
        break;
    }
}

void effect_camera_light_spawn(void)
{
    char *object;
    int model = model_bank_get_part_count(29, common_model_bank);

    if ((object = object_create_with_initializer(5, 0, model)) != 0) {
        model_bank_bind_object_parts(object, 29, common_model_bank);
        *(signed char *)(object + 168) = 1;
        *(short *)(object + 172) = 33;
        *(unsigned char *)(object + 169) = 128;
        *(signed char *)(object + 1) = -1;
        *(void (**)(LightObject *))(object + 4) = effect_camera_light_tick;
    }
}

void stage_light_music_select(void)
{
    SceneState *s = &scene_state;
    ++s->music_cycle[0];
    if (game_settings == 0 && (s->music_cycle[0] & 1))
        adxt_play_track_from_entry(21, 0);
    else
        adxt_play_track_from_entry(20, 0);
}

void stage_light_scene_advance(void)
{
    unsigned char *phase;
    ++scene_state.phase[2];
    phase = scene_state.phase, phase[3] = phase[4] = 0;
    object_system_reset_all();
    screen_fade_in_start(0xFFFFFFFF, 0x0, 0x1E);
    screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = 0;
    resource_scene_bank_dispatch(0xA);
    sound_load_primary_voice_banks(0xB, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF);
    camera_all_slots_reset_defaults();
}

void stage_ending_sequence_step(void)
{
    switch (scene_state.phase[3]) {
    case 0:
        stage_light_fog_apply_scene_mode(5, 0);
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        stage_spawn_round_gate();
        stage_round_gate_banner_spawn();
        effect_spawn_screen_fade_hold(10);
        scene_state.phase[3]++;
    case 1:
        if (--scene_state.seq_timer[0] > 0)
            return;
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        sequence_spawn_text_model(stage_ending_text_models[scene_state.phase[3] - 1], 60);
        scene_state.phase[3]++;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        if (--scene_state.seq_timer[0] > 0)
            return;
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        sequence_spawn_text_model(stage_ending_text_models[scene_state.phase[3] - 1], 60);
        if (scene_state.phase[3] == 5)
            stage_light_music_select();
        scene_state.phase[3]++;
        break;
    case 9:
        if (--scene_state.seq_timer[0] > 0)
            return;
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        effect_spawn_keyframed_mesh(0, 12);
        scene_state.phase[3]++;
        break;
    case 10:
        if (--scene_state.seq_timer[0] > 0)
            return;
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        stage_transition_curtain_spawn();
        effect_spawn_timed_model_fade(0, scene_state.seq_timer[0] - 45, 12);
        scene_state.phase[3]++;
        break;
    case 11:
        if (scene_state.seq_timer[0] == 45)
            screen_fade_out_start((int)0xff000000, 0, 44);
        if (--scene_state.seq_timer[0] > 0)
            return;
        stage_light_fog_apply_scene_mode(5, 1);
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        stage_ending_banner_spin_spawn();
        effect_spawn_random_sky_flash(0);
        effect_spawn_random_sky_flash(1);
        effect_spawn_random_sky_flash(2);
        effect_spawn_keyframed_mesh(1, 14);
        screen_clear_colors[0] = screen_clear_colors[1] = screen_clear_colors[2] = (unsigned int)-1;
        screen_fade_in_start((int)0xff000000, 0, 60);
        scene_state.phase[3]++;
        break;
    case 12:
        if (--scene_state.seq_timer[0] > 0)
            return;
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        scene_state.phase[3]++;
        break;
    case 13:
        if (scene_state.seq_timer[0] == 32)
            screen_fade_out_start((int)0xff000000, 0, 30);
        if (--scene_state.seq_timer[0] > 0)
            return;
        stage_light_fog_apply_scene_mode(5, 2);
        screen_fade_in_start((int)0xff000000, 0, 30);
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        result_panel_spawn_transition_sprite();
        scene_state.phase[3]++;
        break;
    case 14:
        if (--scene_state.seq_timer[0] > 0)
            return;
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        result_panel_color_transition_spawn();
        effect_camera_light_spawn();
        scene_state.phase[3]++;
        camera_apply_command_variant(34, 2);
        break;
    case 15:
        if (--scene_state.seq_timer[0] > 0)
            return;
        scene_state.seq_timer[0] = stage_ending_phase_durations[scene_state.phase[3]];
        effect_spawn_keyframed_mesh(2, 17);
        scene_state.phase[3]++;
        break;
    case 16:
        if (scene_state.seq_timer[0] == 32)
            screen_fade_out_start(-1, 0, 30);
        if (--scene_state.seq_timer[0] > 0)
            return;
        scene_state.phase[1]++;
        scene_state.phase[2] = scene_state.phase[3] = scene_state.phase[4] = 0;
        break;
    }
}

void stage_ending_scene_update(void)
{
    switch (scene_state.phase[2]) {
    case 0:
        stage_light_scene_advance();
        break;
    }
    stage_ending_sequence_step();
    object_list_update_all(5);
    object_list_update_all(8);
    anim_list_compose_model_channels(5);
    anim_list_compose_model_channels(8);
}
