/* @unit 0c0d5838-0c0d5c10 @fill 00 */
#include "ps2_math.h"
#include "ps2_render.h"
#include "ps2_actor.h"
typedef Vec3i Int3;
typedef ModelPart Model;
typedef struct Object {
    signed char active, id, kind;
    char pad3[13];
    struct Object *owner;
    signed char phase, sub;
    char pad16[6];
    short timer, flash;
    char pad20[8];
    Vec3 position;
    Int3 rotation;
    Vec3 pad40;
    Vec3 velocity;
    float pad58, gravity;
    char pad60[4];
    char matrix[64];
    int hits;
    signed char visible, pada9;
    signed char launched, landed;
    short flags;
    char padae[18];
    int count;
    Model *parts[2];
    char padcc[0x12a - 0xcc];
    short mask_on;
    char pad12c[2];
    short mask_off;
} Object;
typedef struct Player {
    char pad0[40];
    Vec3 position;
    char pad34[352 - 52];
    float health;
    char pad164[14100 - 356];
    signed char active;
    char pad3715[14648 - 14101];
} Player;
typedef Player PlayerSlot;
extern GamePlayer player_table[];
#define player_table ((PlayerSlot *)player_table) /* this unit's view */
extern Vec3 stage_launched_item_origins[];
extern Vec3 stage_launched_item_default_velocity;
extern Vec3 stage_launched_item_kind_accels[];
extern float stage_fall_out_y;
extern void vector3_subtract(Vec3 *, Vec3 *, Vec3 *);
extern float vector3_length(Vec3 *);
extern float math_signed_sqrt(float);
extern void vector3_add_in_place(Vec3 *, Vec3 *);
extern void vector3_add(Vec3 *, Vec3 *, Vec3 *);
extern int collision_body_rising(Object *);
extern void effects_spawn_configured_burst(Vec3 *, int, int, int);
extern void audio_send_indexed_command_pair(int, Vec3 *);
extern void item_spawn_random_thrown(Vec3 *, int, int);
extern void object_destroy_and_unlink(Object *);
extern void matrix_extract_translation_vec3(void *, Vec3 *);
extern void actor_build_axis_flags(short *, Int3 *);

int stage_launch_item_toward_nearest_player(Object *o)
{
    Vec3 rel, d;
    float best, dist, h;
    int i, found;
    Player *p;
    Vec3 *pos;
    found = -1;
    best = 999999.0f;
    rel = o->position;
    rel.z -= stage_launched_item_origins[o->kind].z;
    for (i = 0; i < 4; i++) {
        p = &player_table[i];
        if (!p->active)
            continue;
        if (!(p->health > 0.0f))
            continue;
        pos = &p->position;
        if (!(pos->x > rel.x + 550.0f))
            continue;
        if (pos->z > rel.z + -450.0f && pos->z < rel.z + 450.0f) {
            vector3_subtract(&d, pos, &rel);
            dist = vector3_length(&d);
            if (best > dist) {
                best = dist;
                found = i;
            }
        }
    }
    if (found >= 0) {
        vector3_subtract(&rel, &player_table[found].position, &o->position);
        rel.y += 300.0f;
        h = -(rel.y * 2.0f) + 400.0f;
        if (!(h > 0.0f))
            h = 1e-05f;
        h = math_signed_sqrt(h) + 30.0f;
        o->velocity.x = rel.x / h;
        o->velocity.z = rel.z / h;
        o->velocity.y = 20.0f;
    } else
        o->velocity = stage_launched_item_default_velocity;
    if (0U) {
        vector3_subtract(0, 0, 0);
        vector3_subtract(0, 0, 0);
        i = player_table[0].active;
        o->hits = found + 14648;
    }
    return 0;
}

void stage_launched_item_tick(Object *o)
{
    int i;
    Model *part;
    switch (o->phase) {
    case 0:
        o->phase++;
        o->visible = 1;
        o->position = stage_launched_item_origins[o->kind];
        o->launched = 0;
        o->landed = 0;
        actor_build_axis_flags(&o->flags, &o->rotation);
        for (i = 0; i < o->count; i++) {
            part = o->parts[i];
            actor_build_axis_flags(&part->flags, &part->rotation);
        }
    case 1:
        break;
    default:
        return;
    }
    switch (o->sub) {
    case 0:
        if (o->timer & 4)
            o->visible = 0;
        else
            o->visible = 1;
        if (--o->timer <= 0) {
            o->sub++;
            o->visible = 1;
        }
        break;
    case 1:
        if (o->owner->sub == 2) {
            o->sub++;
            matrix_extract_translation_vec3(o->matrix, &o->position);
            o->hits = 0;
            o->launched = 1;
            o->landed = 1;
            stage_launch_item_toward_nearest_player(o);
            o->gravity = -1.0f;
            o->flash = 10;
        }
        break;
    case 2:
        vector3_add_in_place(&o->position, &o->velocity);
        o->velocity.y += o->gravity;
        if (o->velocity.y < 0.0f) {
            vector3_add(&o->velocity, &o->velocity, &stage_launched_item_kind_accels[o->kind]);
            o->sub++;
        }
        if (o->flash && --o->flash <= 0) {
            o->mask_on = 15;
            o->mask_off = 240;
        }
        if (collision_body_rising(o)) {
            effects_spawn_configured_burst(&o->position, 6, -1, 1);
            audio_send_indexed_command_pair(79, &o->position);
            item_spawn_random_thrown(&o->position, 0, 0);
            object_destroy_and_unlink(o);
        }
        break;
    case 3:
        vector3_add_in_place(&o->position, &o->velocity);
        o->velocity.y += o->gravity;
        if (collision_body_rising(o)) {
            effects_spawn_configured_burst(&o->position, 6, -1, 1);
            audio_send_indexed_command_pair(79, &o->position);
            item_spawn_random_thrown(&o->position, 0, 0);
            object_destroy_and_unlink(o);
        } else if (o->position.y < stage_fall_out_y)
            object_destroy_and_unlink(o);
        break;
    }
}
