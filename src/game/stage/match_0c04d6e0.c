/* @unit 0c04cca0-0c04d76c @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_actor.h"
#include "ps2_main_state.h"
/* Stage event sequence: the controller that drives the stage parts, its orbiting and ballistic event
   objects, the indexed object set and the scatter sparks. */
typedef struct Node {
    unsigned char visible;
    char pad1[7];
    void *mesh;
    char pad0c[0x28 - 0x0c];
    Vec3 position;
    char pad34[0x6c - 0x34];
    float height;
    char pad70[0x78 - 0x70];
    int spin_x, spin_y, spin_z;
} Node;
typedef struct Controller {
    signed char kind, player, index;
    char pad3;
    void (*update)(struct Controller *);
    char pad8[0x14 - 8];
    signed char phase;
    char pad15[4];
    signed char stage_cue, cue_1a;
    char pad1b;
    short frame, sound_cue, spark_delay, ticks;
    char pad24[4];
    Vec3 position;
    char pad34[0x58 - 0x34];
    float base_d0, base_d4;
    char pad60[0xa8 - 0x60];
    unsigned char active, mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Node *parts[6];
} Controller;
typedef struct Object {
    signed char kind, player, index;
    char pad3;
    void (*update)(struct Object *);
    char pad8[8];
    Controller *owner;
    signed char phase, step;
    char pad16[6];
    short radius, angle, delay, frames;
    char pad24[4];
    Vec3 position;
    int pitch, heading, spin;
    Vec3 scale;
    Vec3 velocity;
    Vec3 centre;
    char pad64[0xa8 - 0x64];
    unsigned char active, mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Node *model, *link;
} Object;
typedef struct Spark {
    signed char kind, player, index;
    char pad3;
    void (*update)(struct Spark *);
    char pad8[8];
    void *owner;
    signed char phase, step;
    char pad16[6];
    short frame, delay;
    char pad20[8];
    Vec3 position;
    char pad34[0x40 - 0x34];
    Vec3 scale;
    char pad4c[0xa8 - 0x4c];
    unsigned char active, mode;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    void *model;
} Spark;
typedef struct MenuItem {
    char unused;
    signed char group;
    unsigned char index;
    char pad3;
    void (*update)(Object *);
    char pad8[8];
    Controller *owner;
    char pad14[0xa8 - 0x14];
    unsigned char visible;
    unsigned char opacity;
    char padaa[2];
    unsigned short scale;
    char padae[0xc4 - 0xae];
    void *model;
} MenuItem;
typedef FighterBlock ActorSlot;

extern GamePlayer player_table[];
#define player_table ((ActorSlot *)player_table) /* this unit's view */
extern SceneState scene_state;
extern unsigned char scene_state_mode8[];
extern int common_model_bank;
extern int effect_model_bank;
extern short round_intro_step_frames_tail[];
extern Vec3 stage_event_orbit_centre;
extern signed char boss_player_index;
extern int stage_event_sound_cue_frames[], stage_event_stage_cue_ticks[];
extern char stage_event_uv_scroll_script[];
int rand(void);
extern int model_bank_get_part_count(int, int);
extern void *object_create_with_initializer(int, int, int);
extern int model_bank_bind_object_parts(void *, int, int);
extern int model_bank_bind_single_part(void *, int, int, int);
extern int model_bank_bind_part_origin(void *, int, int, int);
extern void object_destroy_and_unlink(void *);
extern void vec3_transform_vector_with_matrix(Vec3 *, Vec3 *);
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern void vec3_scale_components(Vec3 *, float, float, float);
extern void player_voice_play_at(ActorSlot *, int, Vec3 *);
extern void vector3_add_in_place(Vec3 *, const Vec3 *);
extern float math_sin_angle16(int);
extern float math_cos_angle16(int);
extern void mesh_shift_uv_with_wrap(void *, char *);
extern void audio_play_positioned_effect(int, Vec3 *);
extern void audio_send_indexed_command_pair(int, int);
extern void round_intro_pose_fighters(Object *, int);
void stage_event_ballistic_object_tick(Object *);
void stage_event_orbit_spawn(Controller *);
void stage_event_orbit_tick(Object *);
void stage_event_alloc_indexed_objects(Controller *);
void stage_event_scatter_spark_tick(Spark *);
void stage_event_spawn_scatter_spark(float);
void stage_event_idle_phase_tick(Object *);

/* Sequence controller: on the first frame spawn the event objects; every frame spin the stage parts,
   emit sparks every fourth frame, schedule the sounds and cues and wobble the two raised parts. */
void stage_event_sequence_tick(Controller *p)
{
    float amplitude;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->position.z = -3000.0f;
        stage_event_orbit_spawn(p);
        stage_event_alloc_indexed_objects(p);
        p->frame = 0;
        p->base_d0 = p->parts[3]->height;
        p->base_d4 = p->parts[4]->height;
        p->sound_cue = 0;
        p->spark_delay = 0;
        p->ticks = 0;
        p->stage_cue = 0;
        p->cue_1a = 0;
    }
    mesh_shift_uv_with_wrap(p->parts[2]->mesh, stage_event_uv_scroll_script);
    p->parts[5]->spin_y += 22;
    p->parts[4]->spin_y = p->parts[5]->spin_x;
    p->parts[1]->spin_y += 36;
    if ((++p->frame & 3) == 0)
        stage_event_spawn_scatter_spark((float)p->frame / 90.0f + 2.0f);
    if (--p->spark_delay <= 0) {
        audio_play_positioned_effect(208, &p->position);
        p->spark_delay = rand() % 24 + 16;
    }
    p->ticks++;
    if (stage_event_stage_cue_ticks[p->stage_cue] < p->ticks) {
        audio_play_positioned_effect(209, &p->position);
        p->stage_cue++;
    }
    if (p->frame == stage_event_sound_cue_frames[p->sound_cue]) {
        p->sound_cue++;
        audio_send_indexed_command_pair(70, 0);
    }
    amplitude = 3.0f + 7.0f * ((float)p->frame / 300.0f);
    if (amplitude > 10.0f)
        amplitude = 10.0f;
    p->parts[3]->height = p->base_d0 + amplitude * math_sin_angle16(p->frame << 13);
    p->parts[4]->height = p->base_d4 + amplitude * math_sin_angle16(p->frame << 14);
    if (p->frame > 120) {
        p->parts[5]->spin_x += 15;
        p->parts[4]->spin_x -= 30;
    }
    if (scene_state_mode8[0] > 14)
        object_destroy_and_unlink(p);
}

void stage_event_sequence_spawn(void)
{
    Controller *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(1, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 1, common_model_bank);
        e->active = 1;
        e->flags = 15;
        e->mode = 128;
        e->player = -1;
        e->update = stage_event_sequence_tick;
    }
}

/* Ballistic event object: waits for stage cue 13, then flies from the focus part toward the stage centre, blinking. */
void stage_event_ballistic_object_tick(Object *p)
{
    round_intro_pose_fighters(p, 1);
    switch (p->phase) {
    case 0:
        p->phase++;
        p->active = 0;
        p->scale.x = p->scale.y = p->scale.z = 0.0f;
    }
    switch (p->step) {
    case 0:
        p->radius = 40;
        p->step++;
    case 1:
        if (scene_state_mode8[0] >= 13) {
            p->scale.x = p->scale.y = p->scale.z = 1.0f;
            p->position.x = 50.0f;
            p->position.y = 0.0f;
            p->position.z = 109.0f;
            vec3_transform_vector_with_matrix(&p->position, &p->owner->parts[1]->position);
            p->velocity.x = 30.0f;
            p->velocity.y = 20.0f;
            p->velocity.z = 0.0f;
            p->centre.z = (stage_event_orbit_centre.z + 2650.0f) * 2.0f / 14400.0f;
            p->centre.x = -(p->velocity.x * 2.0f) / 120.0f;
            p->centre.y = (-(p->velocity.y * 120.0f) + stage_event_orbit_centre.y + -200.0f) *
                          2.0f / 14400.0f;
            p->active = 1;
            p->step++;
        }
        break;
    default:
        if (p->heading > -3640)
            p->heading -= 546;
        vector3_add_in_place(&p->position, &p->velocity);
        vector3_add_in_place(&p->velocity, &p->centre);
        p->angle++;
        p->link->spin_z += 182;
        p->link->visible = p->angle & 1;
        if (scene_state_mode8[0] > 14)
            object_destroy_and_unlink(p);
        break;
    }
}

void stage_event_orbit_spawn(Controller *owner)
{
    Object *e;
    if ((e = object_create_with_initializer(
             1, 0, model_bank_get_part_count(11, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 11, common_model_bank);
        e->flags = 31;
        e->mode = 128;
        e->player = -1;
        e->update = stage_event_ballistic_object_tick;
        e->owner = owner;
    }
}

void stage_event_orbit_tick(Object *p)
{
    Vec3 v;
    float divisor;
    int angle;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->step = 0;
        p->frames = round_intro_step_frames_tail[(unsigned int)scene_state.style - 1] +
                    round_intro_step_frames_tail[scene_state.style] +
                    *(short *)((char *)round_intro_step_frames_tail + scene_state.style * 2 + 2);
    }
    p->frames--;
    switch (p->step) {
    case 0:
        p->step++;
    case 1:
        if (scene_state.style >= 13) {
            p->centre.x = 50.0f;
            p->centre.y = 0.0f;
            p->centre.z = 109.0f;
            vec3_transform_vector_with_matrix(&p->centre, &p->owner->parts[1]->position);
            p->position = p->centre;
            p->active = 1;
            p->radius = 0;
            p->angle = p->index * 9362;
            p->step++;
        }
        break;
    case 2:
        p->radius += 5;
        if (p->radius > 100) {
            p->radius = 100;
        }
        p->angle += 935;
        p->position.z = p->centre.z + math_cos_angle16(p->angle) * p->radius + 600.0f;
        p->position.x = p->centre.x + math_sin_angle16(p->angle) * p->radius;
        p->centre.y += 25.0f;
        p->position.y = math_sin_angle16(p->index * 9362 + p->angle) * 2.0f + p->centre.y;
        if (p->centre.y >= 1000.0f) {
            p->delay = (float)((7 - p->index) * 7) + 90.0f;
            p->step++;
        }
        break;
    case 3:
        p->angle += 935;
        p->position.z = p->centre.z + math_cos_angle16(p->angle) * p->radius + 600.0f;
        p->position.x = p->centre.x + math_sin_angle16(p->angle) * p->radius;
        p->position.y = p->centre.y + math_sin_angle16(p->index * 9362 + p->angle) * 10.0f;
        if (--p->delay < 0) {
            if (p->index == 0) {
                vector3_subtract(&v, &stage_event_orbit_centre, &p->position);
                divisor = p->frames;
                v.x /= divisor;
                v.z /= divisor;
                v.y /= divisor;
            } else {
                angle = p->index * 28086;
                v.z = math_cos_angle16(angle) * 4000.0f;
                v.x = math_sin_angle16(angle) * 4000.0f;
                v.y = -500.0f;
                vec3_scale_components(&v, 1.0f / 60.0f, 1.0f / 60.0f, 1.0f / 60.0f);
            }
            p->velocity = v;
            if (p->index == 6) {
                player_voice_play_at(&player_table[boss_player_index], 52, &p->position);
            }
            p->step++;
        }
        break;
    case 4:
        vector3_add_in_place(&p->position, &p->velocity);
        if (scene_state.style > 14) {
            object_destroy_and_unlink(p);
        }
        break;
    }
}

void stage_event_alloc_indexed_objects(Controller *owner)
{
    int i;
    MenuItem *item;
    for (i = 0; i < 7; ++i) {
        if ((item = object_create_with_initializer(5, 0, 1)) != 0) {
            model_bank_bind_single_part(item->model, i, 14, effect_model_bank);
            item->visible = 0;
            item->scale = 15;
            item->opacity = 0x80;
            item->group = -1;
            item->update = stage_event_orbit_tick;
            item->index = i;
            item->owner = owner;
        }
    }
}

void stage_event_scatter_spark_tick(Spark *p)
{
    int angle;
    float speed;
    switch (p->phase) {
    case 0:
        p->phase++;
        p->frame = 0;
        p->delay = 0;
        angle = (int)(-16384.0f + 32768.0f * ((float)(rand() % 128) / 128.0f));
        speed = 1300.0f + 200.0f * ((float)(rand() % 128) / 128.0f);
        p->position.x = 0.0f + speed * math_sin_angle16(angle);
        p->position.z = -3500.0f + speed * math_cos_angle16(angle);
        p->position.y = 200.0f + 200.0f * ((float)(rand() % 128) / 128.0f);
        break;
    }
    if (--p->delay < 0) {
        p->frame++;
        if (p->frame > 13) {
            object_destroy_and_unlink(p);
            return;
        }
        p->delay = 2;
        model_bank_bind_part_origin(p->model, p->frame, 2, common_model_bank);
    }
}

void stage_event_spawn_scatter_spark(float scale)
{
    Spark *e;
    if ((e = object_create_with_initializer(5, 0, 1)) != 0) {
        model_bank_bind_single_part(e->model, 0, 2, common_model_bank);
        e->active = 1;
        e->flags = 63;
        e->mode = 128;
        scale *= (float)(rand() % 32) / 32.0f + 1.0f;
        e->scale.x = e->scale.y = e->scale.z = scale;
        e->player = -1;
        e->update = stage_event_scatter_spark_tick;
    }
}

void stage_event_idle_phase_tick(Object *p)
{
    switch (p->phase) {
    case 0:
        ++p->phase;
    }
}

void stage_event_spawn_idle_object(void)
{
    Object *e;
    if ((e = object_create_with_initializer(
             5, 0, model_bank_get_part_count(0, common_model_bank))) != 0) {
        model_bank_bind_object_parts(e, 0, common_model_bank);
        e->active = 1;
        e->flags = 15;
        e->mode = 128;
        e->player = -1;
        e->update = stage_event_idle_phase_tick;
    }
}
