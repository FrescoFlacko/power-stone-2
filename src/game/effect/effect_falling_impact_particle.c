/* @unit 0c14d1dc-0c14d5ac @fill 00 -extra=a=400 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef ModelPart Model;
typedef struct Obj Obj;
struct Obj {
    signed char active, id, variant;
    char pad3;
    union {
        void (*callback)(Obj *);
        struct {
            char pad4[2];
            short flags;
        } model;
    } head;
    char pad8[8];
    Obj *owner;
    signed char phase, subphase;
    char pad16[2];
    signed char target;
    char pad19[3];
    short timer, frame, delay, index;
    char pad24[4];
    Vec3 position;
    Ang3 rotation;
    Vec3 scale;
    Vec3 velocity, origin;
    char pad100[8];
    Vec3 model_position, model_rotation, model_scale;
    char pad90[20];
    void *attachment;
    signed char enabled, kind;
    char padaa[2];
    short flags;
    char padae[2];
    float alpha, red, green, blue;
    int model_count;
    Model *models[16];
    char pad260[38];
    short mask;
    char pad300[2];
    short collision;
    char pad304[5];
    signed char sound;
    char pad310[50];
    float ground_y;
};


typedef struct {
    int yaw;
    char pad4[0x3938 - 4];
} PlayerYaw;
extern PlayerYaw player_table_yaw[];
extern GamePlayer player_table[];
extern int rand(void);
extern void player_voice_play(GamePlayer *, int);
extern Obj *object_create_with_initializer(int, int, int);
extern int effect_model_bank;
extern int model_bank_bind_single_part(Model *, int, int, int);
extern void object_destroy_and_unlink(Obj *);
extern int collision_region_find_by_kind(Obj *, int), collision_body_rising(Obj *),
    effect_spawn_at_position(int, Vec3 *);
extern void smoke_puff_spawn_oriented_ring(Vec3 *, float, float, float, float, float);
extern void player_env_cue_play_bank0(int, int),
    collision_body_config_set(Obj *, int, int, int, int, int, int, int),
    actor_select_player_animation(Obj *, int);
void effect_tick_falling_impact_particle(Obj *e)
{
    Vec3 position;
    switch (e->phase) {
    case 0:
        e->position.y += e->velocity.y;
        e->velocity.y += e->origin.y;
        if (e->velocity.x + 300.0f > e->position.y)
            e->collision = 240;
        if (collision_region_find_by_kind(e, 2) != 0) {
            position = e->position;
            effect_spawn_at_position(1, &position);
            e->phase = 2;
            break;
        }
        if (--e->timer <= 0 || collision_body_rising(e) != 0) {
            e->velocity.y = 0.0f;
            position = e->position;
            position.y = e->ground_y;
            smoke_puff_spawn_oriented_ring(&position, .9f, .83f, .63f, 4.0f, 2.0f);
            e->timer = 6;
            e->collision = 0;
            e->mask = 0;
            player_env_cue_play_bank0(e->id, e->sound);
            e->phase++;
        }
        break;
    case 1:
        e->scale.y *= .9f;
        e->scale.x *= 1.1f;
        e->scale.z *= 1.1f;
        e->position.y -= .5f;
        if (--e->timer <= 0)
            e->phase++;
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
void effect_spawn_falling_impact_particle(Obj *owner, Vec3 *position)
{
    Obj *e;
    if ((e = object_create_with_initializer(1, 0, 1)) == 0)
        return;
    model_bank_bind_single_part(e->models[0], 3, 71, effect_model_bank);
    e->models[0]->active = 1;
    e->models[0]->flags = 15;
    e->id = owner->id;
    e->enabled = 1;
    e->flags = 31;
    e->kind = 33;
    e->head.callback = effect_tick_falling_impact_particle;
    e->owner = owner;
    e->rotation.y = player_table_yaw[e->id].yaw;
    e->scale.x = e->scale.y = e->scale.z = 1.8f;
    e->position = *position;
    e->velocity.x = e->position.y + -1200.0f;
    e->velocity.y = -15.0f;
    e->origin.y = -.8f;
    e->timer = 100;
    collision_body_config_set(e, 1, 50, 0, 256, ~(1 << e->id), 0, 240);
    e->collision = 0;
    actor_select_player_animation(e, 97);
}
void effect_tick_falling_impact_emitter(Obj *e)
{
    Vec3 position;
    int target;
    if (((GamePlayer *)e->owner)->action != 26)
        e->phase = 1;
    switch (e->phase) {
    case 0:
        if (--e->frame <= 0) {
            if ((target = e->target) != -1)
                position = player_table[target].position;
            else
                position = player_table[e->id].aim;
            position.y += 1200.0f;
            position.x += (float)(rand() % 300) - 150.0f;
            position.z += (float)(rand() % 300) - 150.0f;
            effect_spawn_falling_impact_particle(e, &position);
            e->frame = 7;
            if (e->timer % 2)
                player_voice_play(&player_table[e->id], 35);
            if (++e->timer >= 12)
                e->phase++;
        }
        break;
    default:
        object_destroy_and_unlink(e);
        break;
    }
}
