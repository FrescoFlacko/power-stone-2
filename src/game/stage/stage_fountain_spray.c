/* @unit 0c0ea55c-0c0ea80c @fill 00 */
#include "ps2_math.h"
extern char stage_fountain_slow_uv_scroll[];
extern char stage_fountain_fast_uv_scroll[];
extern char stage_fountain_push_motion[];
extern char stage_fountain_push_motion_strong[];
/* Stage fountain: follows the scene controller's switch (sound and the two animation scripts), spawns a
   random spray particle every 10-19 frames, and its particles animate for 20 frames. */
typedef struct Model {
    signed char active;
    char pad1[5];
    short flags;
    void *link;
} Model;
typedef struct Anchor {
    char pad0[0x15];
    signed char state;
    char pad16[100 - 0x16];
    char position[1];
} Anchor;
typedef struct Obj Obj;
struct Obj {
    signed char active, player;
    char pad2[2];
    void (*callback)(Obj *);
    char pad8[20 - 8];
    signed char phase, sub;
    char pad16[5];
    signed char index;
    short life, spawn_timer, frame;
    char pad22[0x28 - 0x22];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    char pad4c[0xa4 - 0x4c];
    char *anchor;
    signed char visible, kind;
    char padaa[2];
    short flags;
    char padae[0xc4 - 0xae];
    Model *models[1];
};
typedef struct Stage {
    char pad0[0x15];
    signed char phase;
    char pad16[0x41c - 0x16];
    Anchor *anchors[4];
} Stage;
extern Stage stage_control;
extern int effect_model_bank;
extern int rand(void);
extern Obj *object_create_with_initializer(int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int model_bank_bind_part_origin(Model *, int, int, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void audio_fade_banked_sound(int, int, int);
extern void mesh_shift_uv_with_wrap(void *, char *);
extern void collision_regions_push_movable_others(Obj *, char *);
void stage_fountain_particle_animate(Obj *o);
void stage_fountain_particle_tick(Obj *o);
void stage_fountain_spawn_particle(void);

void stage_fountain_tick(Obj *o)
{
    Anchor **slot;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        o->flags = 1;
        if (o->index >= 0)
            o->anchor = stage_control.anchors[o->index]->position;
        audio_send_indexed_command_pair(88, 0);
        /* fall through */
    case 1:
        slot = &stage_control.anchors[3];
        switch (o->sub) {
        case 0:
            if ((*slot)->state) {
                o->sub++;
                audio_fade_banked_sound(88, 127, 1);
            }
            mesh_shift_uv_with_wrap(o->models[0]->link, stage_fountain_slow_uv_scroll);
            collision_regions_push_movable_others(o, stage_fountain_push_motion);
            break;
        default:
            if (!(*slot)->state) {
                o->sub = 0;
                audio_fade_banked_sound(88, 1, 1);
            }
            mesh_shift_uv_with_wrap(o->models[0]->link, stage_fountain_fast_uv_scroll);
            collision_regions_push_movable_others(o, stage_fountain_push_motion_strong);
            break;
        }
        if (--o->spawn_timer <= 0) {
            o->spawn_timer = rand() % 10 + 10;
            stage_fountain_spawn_particle();
        }
        if (stage_control.phase >= 8 && stage_control.phase <= 14)
            o->phase++;
        break;
    default:
        audio_fade_banked_sound(88, 0, 1);
        object_destroy_and_unlink(o);
        break;
    }
}

void stage_fountain_particle_animate(Obj *o)
{
    if (--o->spawn_timer <= 0) {
        o->spawn_timer = 2;
        if (++o->frame > 3)
            o->frame = 0;
        model_bank_bind_part_origin(o->models[0], o->frame, 29, effect_model_bank);
    }
}

void stage_fountain_particle_tick(Obj *o)
{
    switch (o->phase) {
    case 0:
        o->phase++;
        o->life = 20;
        /* fall through */
    case 1:
        stage_fountain_particle_animate(o);
        if (--o->life <= 0)
            o->phase++;
        break;
    default:
        object_destroy_and_unlink(o);
        break;
    }
}

void stage_fountain_spawn_particle(void)
{
    Obj *o;
    if ((o = object_create_with_initializer(5, 0, 1)) != 0) {
        o->player = -1;
        o->callback = stage_fountain_particle_tick;
        o->visible = 1;
        o->flags = 33;
        o->kind = 1;
        o->rotation.x = o->rotation.y = o->rotation.z = 0;
        o->scale.x = o->scale.y = o->scale.z = (float)(rand() % 5 + 1) * 1.0f;
        model_bank_bind_part_origin(o->models[0], 0, 29, effect_model_bank);
        o->models[0]->active = 1;
        o->models[0]->flags = 15;
        o->position.x = -(float)(rand() % 40 * 10) + -850.0f;
        o->position.y = -200.0f;
        o->position.z = 725.0f;
    }
}
